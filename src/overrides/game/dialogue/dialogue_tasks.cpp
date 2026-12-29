// dialogue: funciones limpias que llaman a otras del juego (corrutinas con Guest, como las de core_engine_tasks.cpp). Lo
// incluye overrides.cpp; el despacho (start con el marco del original), is_clean y los retornos en kCleanReturns estan alla.
// Registros: v0, v1 y f0 quedan como en el original. Los argumentos que el original pone antes de llamar se ponen igual; los
// que no toca quedan como los dejo la llamada anterior (o quien llamo). Los destinos sin nombre van por su direccion.
// l43 (2026-12-14, pc2); l54-l58 (2026-12-15, pc2).

namespace {

// FUN_00142A20: llama a text_window_update_00140D50 con los registros como llegaron; devuelve lo que devuelve esa
// llamada.
Task call_text_window_update_142a20(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(fn::text_window_update_00140D50, 0x00142A30u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00142BE0: llama a notify_0014B9A0 con los registros como llegaron; devuelve lo que devuelve esa llamada.
Task dialogue_forward_to_notify_call_00142BE0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(fn::notify_0014B9A0, 0x00142BF0u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00142C80: llama a sprite_task_update_rearm_when_finished_0014B8E0 con los registros como llegaron; devuelve lo que devuelve esa llamada.
Task dialogue_forward_registers_variant_a_00142C80(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(fn::sprite_task_update_rearm_when_finished_0014B8E0, 0x00142C90u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00142CA0: llama a clear_word_at_144_0014C610 con los registros como llegaron; devuelve lo que devuelve esa llamada.
Task forward_to_clear_word_at_144_00142CA0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(fn::clear_word_at_144_0014C610, 0x00142CB0u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0018A670: llama a show_window_00140CE0 con los registros como llegaron; devuelve lo que devuelve esa llamada.
Task dialogue_window_forward_show_a_0018A670(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(fn::show_window_00140CE0, 0x0018A680u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0018A720: llama a dialogue_glyphs_call_method24_each_00143CA0 con a0 + 16 y el resto de los registros como llegaron; devuelve lo que devuelve
// esa llamada.
Task forward_plus16_0018A720(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(fn::dialogue_glyphs_call_method24_each_00143CA0, 0x0018A730u, u32(g.arg(0)) + 16u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0018A740: llama a show_window_00140CE0 con los registros como llegaron; devuelve lo que devuelve esa llamada.
Task dialogue_window_forward_show_b_0018A740(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(fn::show_window_00140CE0, 0x0018A750u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0018A800: llama a dialogue_glyphs_call_method24_each_00143CA0 con a0 + 16 y el resto de los registros como llegaron; devuelve lo que devuelve
// esa llamada.
Task forward_plus16_0018A800(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(fn::dialogue_glyphs_call_method24_each_00143CA0, 0x0018A810u, u32(g.arg(0)) + 16u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0018A820: llama a show_window_00140CE0 con los registros como llegaron; devuelve lo que devuelve esa llamada.
Task dialogue_window_forward_show_c_0018A820(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(fn::show_window_00140CE0, 0x0018A830u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0015B510: lee la palabra +20 de a0 (queda en v0) y llama a sprite_set_color_and_q_0031E220 con esa palabra + 160 en a0 y el resto de
// los registros como llegaron; devuelve lo que devuelve esa llamada.
Task forward_field20_0015B510(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t field = g.read32(u32(g.arg(0)) + 20u);
    li(c, v0, field);
    g.cycles(5);
    co_await g.invoke(fn::sprite_set_color_and_q_0031E220, 0x0015B524u, field + 160u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// scene_command_12_clear_text_001C35E0: llama a call_owner_method176_001BB7B0 con los registros como llegaron y devuelve 0.
Task scene_command_12_clear_text_001C35E0(Guest &g) {
    g.cycles(4);
    co_await g.invoke(fn::call_owner_method176_001BB7B0, 0x001C35F0u);
    g.cycles(4);
    co_return 0u;
}

// FUN_00140CE0: marca la ventana de texto como activa (+772 = 1) y llama a dialogue_glyphs_call_method44_each_00143DE0 con a0 + 16.
Task show_window_140ce0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t window = u32(g.arg(0));
    li(c, v0, 1u);
    g.write8(window + ventana_texto::activa, 1u);
    g.cycles(6);
    co_await g.invoke(fn::dialogue_glyphs_call_method44_each_00143DE0, 0x00140CF8u, window + 16u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00142C00: devuelve 1 si task_finish_state_after_2_frames_0013EE30(*(a0 + 12)) devuelve 1, si no 0.
Task is_state_one_142c00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    g.cycles(4);
    co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00142C10u, g.read32(object + 12u));
    c.r[v0].d[0] = c.r[v0].d[0] == 1ull ? 1ull : 0ull;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0015CB70: como is_state_one_00142C00 pero sobre el objeto de +96: devuelve 1 si task_finish_state_after_2_frames_0013EE30(*(*(a0 + 96) + 12)) es 1.
Task is_state_one_15cb70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    const std::uint32_t inner = g.read32(object + 96u);
    li(c, v0, inner);
    g.cycles(5);
    co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x0015CB84u, g.read32(inner + 12u));
    c.r[v0].d[0] = c.r[v0].d[0] == 1ull ? 1ull : 0ull;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00169890: llama al metodo +144 de la tabla de a0 con los registros como llegaron.
Task dialogue_forward_to_method144_00169890(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    const std::uint32_t target = g.read32(g.read32(object) + 144u);
    g.cycles(6);
    co_await g.invoke(target, 0x001698A8u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0018A760: llama al metodo +388 de la tabla virtual (+768) de a0 con los registros como llegaron.
Task dialogue_window_forward_to_method388_0018A760(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t window = u32(g.arg(0));
    const std::uint32_t target = g.read32(g.read32(window + ventana_texto::tabla_virtual) + 388u);
    g.cycles(6);
    co_await g.invoke(target, 0x0018A778u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_001408C0: pone estado = 50 y activa = 1 en la ventana de texto y llama a dialogue_glyphs_call_method44_each_00143DE0 con a0 + 16.
Task restart_window_1408c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t window = u32(g.arg(0));
    g.write16(window + ventana_texto::estado, estado_ventana_texto::en_reposo);
    li(c, v0, 1u);
    g.write8(window + ventana_texto::activa, 1u);
    g.cycles(8);
    co_await g.invoke(fn::dialogue_glyphs_call_method44_each_00143DE0, 0x001408E0u, window + 16u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00142970: guarda f12 en +16 y llama al metodo +20 de la tabla de *(a0 + 96) con los registros como llegaron.
Task set_value_142970(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    g.write32(object + 16u, c.f[12]);
    const std::uint32_t target = g.read32(g.read32(object + 96u) + 20u);
    g.cycles(7);
    co_await g.invoke(target, 0x0014298Cu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00169860: llama al metodo +144 de la tabla de a0 con f12 = *(0x00511710) (v0 queda en 0x00510000).
Task dialogue_call_method144_with_global_float_00169860(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    li(c, v0, 0x00510000u);
    const std::uint32_t target = g.read32(g.read32(object) + 144u);
    g.cycles(7);
    c.f[12] = g.read32(0x00510000u + 5904u);
    co_await g.invoke(target, 0x0016987Cu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00169B10: guarda f12 en +20 y llama al metodo +104 de la tabla de a0 con los registros como llegaron.
Task set_value_169b10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    g.write32(object + 20u, c.f[12]);
    const std::uint32_t target = g.read32(g.read32(object) + 104u);
    g.cycles(7);
    co_await g.invoke(target, 0x00169B2Cu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_001BB850: llama a dialogue_sprite_create_and_set_uvs_0016B410 con *(a0 + 160) y pone +1050 = 1; devuelve 1.
Task mark_1bb850(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    g.cycles(6);
    co_await g.invoke(fn::dialogue_sprite_create_and_set_uvs_0016B410, 0x001BB868u, g.read32(self + 160u));
    li(c, v0, 1u);
    g.write8(self + 1050u, 1u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00331A90: llama a set_state_2_then_methods_0025A0F0 con a0 + 812 y pone el modo +928 = 2 (v1 = 2).
Task set_mode2_331a90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    g.cycles(6);
    co_await g.invoke(fn::set_state_2_then_methods_0025A0F0, 0x00331AA8u, self + 812u);
    li(c, v1, 2u);
    g.write16(self + 928u, 2u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001BB880: llama al metodo +92 de la tabla de *(*(a0 + 160) + 40) con a0 = *(a0 + 160); devuelve 1.
Task scene_page_call_method92_001BB880(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t inner = g.read32(u32(g.arg(0)) + 160u);
    const std::uint32_t target = g.read32(g.read32(inner + 40u) + 92u);
    g.cycles(7);
    co_await g.invoke(target, 0x001BB89Cu, inner);
    li(c, v0, 1u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00140D10: llama a dialogue_glyphs_apply_value_and_visibility_00143EA0 con a0 + 16, apaga activa y llama a dialogue_glyphs_set_visibility_00143BB0 con a0 + 16 y el byte +773.
Task hide_window_140d10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t window = u32(g.arg(0));
    g.cycles(6);
    co_await g.invoke(fn::dialogue_glyphs_apply_value_and_visibility_00143EA0, 0x00140D28u, window + 16u);
    g.write8(window + ventana_texto::activa, 0u);
    const std::uint32_t value = g.read8(window + 773u);
    g.cycles(4);
    co_await g.invoke(fn::dialogue_glyphs_set_visibility_00143BB0, 0x00140D38u, window + 16u, value);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0015CC00: guarda a1 en +184 del objeto de +96 y llama al metodo +36 de la tabla de *(objeto + 8) con a0 = objeto.
Task set_entry_15cc00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    const std::uint32_t inner = g.read32(object + 96u);
    li(c, v0, inner);
    g.write32(inner + 184u, u32(g.arg(1)));
    const std::uint32_t again = g.read32(object + 96u);
    const std::uint32_t target = g.read32(g.read32(again + 8u) + 36u);
    g.cycles(9);
    co_await g.invoke(target, 0x0015CC24u, again);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00169B50: guarda *(a0 + 4) + f12 en +12 (queda en f0) y llama al metodo +108 de la tabla de a0.
Task add_offset_169b50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    c.f[0] = fp::ee::add(c.fcr31, g.read32(object + 4u), c.f[12]);
    g.write32(object + 12u, c.f[0]);
    const std::uint32_t target = g.read32(g.read32(object) + 108u);
    g.cycles(9);
    co_await g.invoke(target, 0x00169B74u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00169B90: guarda *(a0 + 8) + f12 en +16 (queda en f0) y llama al metodo +112 de la tabla de a0.
Task add_offset_169b90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    c.f[0] = fp::ee::add(c.fcr31, g.read32(object + 8u), c.f[12]);
    g.write32(object + 16u, c.f[0]);
    const std::uint32_t target = g.read32(g.read32(object) + 112u);
    g.cycles(9);
    co_await g.invoke(target, 0x00169BB4u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00331A50: llama a set_104_to_4_then_method_152_0025A0A0 con a0 + 812, a show_window_00140CE0 con a0 y pone el modo +928 = 4 (v1 = 4).
Task set_mode4_331a50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = u32(self);
    g.cycles(6);
    co_await g.invoke(fn::set_104_to_4_then_method_152_0025A0A0, 0x00331A68u, object + ventana_texto_dialogo::interfaz_animacion);
    g.cycles(2);
    co_await g.invoke(fn::show_window_00140CE0, 0x00331A70u, self);
    li(c, v1, 4u);
    g.write16(object + ventana_texto_dialogo::estado_ventana, 4u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00189600: toma el objeto *(a0 + 184 + 4 * (int16) a1) y llama al metodo +180 de su tabla virtual (+768) con
// a0 = objeto y a1 = a2.
Task call_slot_189600(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = u32(g.arg(0));
    const std::int16_t index = i16(g.arg(1));
    const std::uint32_t slot = (u32(i32(index)) << 2) + base;
    li(c, v0, slot);
    const std::uint32_t object = g.read32(slot + 184u);
    const std::uint32_t target = g.read32(g.read32(object + 768u) + 180u);
    g.cycles(11);
    c.r[a1].d[0] = c.r[a2].d[0];
    co_await g.invoke(target, 0x0018962Cu, object);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_001BB8B0: llama al metodo +88 de la tabla de *(*(a0 + 160) + 40) con a0 = *(a0 + 160) y pone +1052 = 1; devuelve 1.
Task scene_page_call_method88_set_shown_001BB8B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint32_t inner = g.read32(self + 160u);
    const std::uint32_t target = g.read32(g.read32(inner + 40u) + 88u);
    g.cycles(9);
    co_await g.invoke(target, 0x001BB8D4u, inner);
    li(c, v0, 1u);
    g.write8(self + 1052u, 1u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0016BED0: con n = *(*(gp - 28648) + 40) llama al metodo +16 de la tabla de *(a0 + 96 * n + 280) con
// a0 = a0 + 96 * n + 272 (v0 = a0 + 96 * n, v1 = n).
Task call_entry_16bed0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t base = u32(g.arg(0));
    const std::uint32_t global = g.read32(c.r[gp].w[0] - gp_::puntero_gestor_de_pantalla);
    const std::uint32_t count = g.read32(global + 40u);
    li(c, v1, count);
    const std::uint32_t entry = base + count * 96u;
    li(c, v0, entry);
    const std::uint32_t target = g.read32(g.read32(entry + 280u) + 16u);
    g.cycles(12);
    co_await g.invoke(target, 0x0016BF00u, entry + 272u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// Cuerpo comun de hide_with_owner_0018A690 y FUN_0018A7C0: a1 = *(get_game_001363C0() + 8), + 672 si no es 0, y llama a hide_window_00140D10
// con a0.
Task hide_with_owner(Guest &g, std::uint32_t first_back, std::uint32_t second_back) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(5);
    co_await g.invoke(fn::get_game_001363C0, first_back);
    li(c, a1, g.read32(c.r[v0].w[0] + 8u));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, c.r[a1].w[0] + 672u);
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(fn::hide_window_00140D10, second_back, self);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0018A690: ver hide_with_owner.
Task hide_with_owner_18a690(Guest &g) { return hide_with_owner(g, 0x0018A6A4u, 0x0018A6BCu); }

// FUN_0018A7C0: ver hide_with_owner.
Task hide_with_owner_18a7c0(Guest &g) { return hide_with_owner(g, 0x0018A7D4u, 0x0018A7ECu); }

// FUN_0018A6D0: copia +816/+820 a +48/+52 (f0 queda con el segundo) y llama a sprite_set_depth_0014C5F0 con a0 + 16 y
// f12 = *(a0 + 832); despues a dialogue_glyphs_refresh_active_entries_00143210 con a0 + 16.
Task copy_position_18a6d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    c.f[0] = g.read32(self + 816u);
    g.write32(self + 48u, c.f[0]);
    c.f[0] = g.read32(self + 820u);
    g.write32(self + 52u, c.f[0]);
    c.f[12] = g.read32(self + 832u);
    g.cycles(11);
    co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x0018A6FCu, self + 16u);
    g.cycles(2);
    co_await g.invoke(fn::dialogue_glyphs_refresh_active_entries_00143210, 0x0018A704u, self + 16u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_001BFE70: guarda f12/f13/f14 en +172/+176/+180 y f12 en +212 del objeto de +28; luego llama al metodo +36 de la
// tabla de *(objeto + 8) con a0 = objeto.
Task set_position_1bfe70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    g.write32(self + 172u, c.f[12]);
    g.write32(self + 176u, c.f[13]);
    g.write32(self + 180u, c.f[14]);
    const std::uint32_t inner = g.read32(self + 28u);
    li(c, v0, inner);
    g.write32(inner + 212u, c.f[12]);
    const std::uint32_t again = g.read32(self + 28u);
    const std::uint32_t target = g.read32(g.read32(again + 8u) + 36u);
    g.cycles(12);
    co_await g.invoke(target, 0x001BFEA0u, again);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00142330: si el tiempo (+632) no es menor que el limite (+432) lo baja al limite; luego llama a text_window_clear_416_advance_420_001442C0 con
// a0 + 16.
Task clamp_time_142330(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t window = u32(g.arg(0));
    const std::uint32_t fp1 = g.read32(window + 432u);
    c.f[0] = g.read32(window + ventana_texto::tiempo);
    fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
    g.cycles(7);
    if (!(c.fcr31 & kFpuCondition)) {
        g.cycles(2);
        g.write32(window + ventana_texto::tiempo, fp1);
        co_await g.loop(0x0014234Cu);
    }
    g.cycles(2);
    co_await g.invoke(fn::text_window_clear_416_advance_420_001442C0, 0x00142354u, window + 16u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// scene_command_1F_001C1D10: llama al metodo +12 de la tabla de *(a1 + 8) con a0 = a1; si a0 no era 0 apaga su byte
// +156; devuelve 0.
Task scene_command_1F_001C1D10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t command = g.arg(1);
    const std::uint32_t target = g.read32(g.read32(u32(command) + 8u) + 12u);
    g.cycles(8);
    co_await g.invoke(target, 0x001C1D30u, command);
    g.cycles(2);
    if (self != 0ull) {
        g.write8(u32(self) + 156u, 0u);
        g.cycles(1);
    }
    c.r[v0].d[0] = 0ull;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00331B90: llama a set_active_00140C90, despues a dialogue_get_value_by_type_at_106_0025A140 con a0 + 812, y al metodo +100 de la tabla de
// *(resultado + 36) con a0 = resultado y a1 = el a1 de entrada.
Task dialogue_window_activate_call_method100_00331B90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint64_t value = g.arg(1);
    g.cycles(7);
    co_await g.invoke(fn::set_active_00140C90, 0x00331BACu);
    g.cycles(2);
    co_await g.invoke(fn::dialogue_get_value_by_type_at_106_0025A140, 0x00331BB4u, self + 812u);
    const std::uint64_t result = c.r[v0].d[0];
    const std::uint32_t target = g.read32(g.read32(u32(result) + 36u) + 100u);
    g.cycles(5);
    co_await g.invoke(target, 0x00331BC8u, result, value);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00143900: con r = get_text_entry_by_remapped_index_0025CB30(*get_game_001363C0(), 4) llama a dialogue_text_create_texture_and_sprites_00143960(a0, r, 0x0040D3B0, a1).
Task dialogue_forward_text_with_game_lookup_00143900(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t value = g.arg(1);
    g.cycles(7);
    co_await g.invoke(fn::get_game_001363C0, 0x0014391Cu);
    const std::uint32_t first = g.read32(c.r[v0].w[0]);
    g.cycles(3);
    co_await g.invoke(fn::get_text_entry_by_remapped_index_0025CB30, 0x00143928u, first, 4u);
    g.cycles(6);
    co_await g.invoke(fn::dialogue_text_create_texture_and_sprites_00143960, 0x00143940u, self, c.r[v0].d[0], 0x0040D3B0u, value);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001BB7B0: si los bytes +272 y +280 de a0 son distintos de cero, llama al metodo +176 de la tabla
// de +768 de *(a0 + 252) con a0 = *(a0 + 252).
Task call_owner_method176_1bb7b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    c.r[v1].d[0] = g.read8(self + 272u);
    g.cycles(5);
    if (c.r[v1].d[0] != 0ull) {
        c.r[v1].d[0] = g.read8(self + 280u);
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            const std::uint32_t owner = g.read32(self + 252u);
            const std::uint32_t target = g.read32(g.read32(owner + 768u) + 176u);
            g.cycles(5);
            co_await g.invoke(target, 0x001BB7E4u, owner);
        }
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_001C1D50: comando de escena 0x1E: llama al metodo +12 de la tabla de +8 del argumento (a1) y, si a0
// no es nulo, pone 1 en el byte +156 de a0. Devuelve 0.
Task scene_command_1E_001C1D50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t argument = g.arg(1);
    const std::uint32_t target = g.read32(g.read32(u32(argument) + 8u) + 12u);
    g.cycles(8);
    co_await g.invoke(target, 0x001C1D70u, argument);
    g.cycles(2);
    if (self != 0ull) {
        li(c, v0, 1u);
        g.write8(u32(self) + 156u, 1u);
        g.cycles(2);
    }
    c.r[v0].d[0] = 0ull;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00169FB0: si el bit 0 del byte +40 de a0 esta prendido, llama al metodo +148 de la tabla de a0 y
// vuelve a la etiqueta 0x00169FD0.
Task dialogue_call_method148_if_flag_bit0_00169FB0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    li(c, v1, 1u);
    c.r[a1].d[0] = (g.read8(object + 40u) & 1u) != 0u ? 1ull : 0ull;
    g.cycles(8);
    if (c.r[a1].d[0] == c.r[v1].d[0]) {
        const std::uint32_t target = g.read32(g.read32(object) + 148u);
        g.cycles(4);
        co_await g.invoke(target, 0x00169FE8u);
        g.cycles(2);
        co_await g.loop(0x00169FD0u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00140C90: guarda a1 en activa (+772) de la ventana de texto y llama a dialogue_glyphs_set_visibility_00143BB0 con a0 + 16 y
// a1 = 1 si quedo activa, o a1 = byte +773 si no.
Task set_active_140c90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t window64 = g.arg(0);
    const std::uint32_t window = u32(window64);
    g.write8(window + ventana_de_texto_activa::activa, c.r[a1].w[0]);
    c.r[v0].d[0] = g.read8(window + ventana_de_texto_activa::activa);
    g.cycles(6);
    c.r[v1].d[0] = window64;
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(3);
        co_await g.invoke(fn::dialogue_glyphs_set_visibility_00143BB0, 0x00140CB4u, window + ventana_de_texto_activa::glifos, 1u);
        g.cycles(2);
    } else {
        const std::uint32_t mode = g.read8(window + ventana_de_texto_activa::visibles_al_desactivar);
        g.cycles(3);
        co_await g.invoke(fn::dialogue_glyphs_set_visibility_00143BB0, 0x00140CC8u, window + ventana_de_texto_activa::glifos, mode);
        g.cycles(1);
    }
    g.cycles(2);
    co_return c.r[v0].d[0];
}

// FUN_001698D0: guarda f14 en +44 y 0 en +48, en el byte +40 prende el bit 0 y apaga los bits 2 y 1, y
// llama al metodo +32 de la tabla de a0.
Task set_flags_1698d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    g.write32(object + 44u, c.f[14]);
    g.write32(object + 48u, 0u);
    c.r[v0].d[0] = g.read8(object + 40u) | 1u;
    g.write8(object + 40u, c.r[v0].w[0]);
    c.r[v0].d[0] = g.read8(object + 40u) & 251u;
    g.write8(object + 40u, c.r[v0].w[0]);
    c.r[v0].d[0] = g.read8(object + 40u) & 253u;
    g.write8(object + 40u, c.r[v0].w[0]);
    const std::uint32_t target = g.read32(g.read32(object) + 32u);
    g.cycles(17);
    co_await g.invoke(target, 0x00169914u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// Comandos de escena 0x21 y 0x0B: el metodo +12 de la tabla de +8 del argumento (a1) da un indice; si la
// entrada *(a0 + 1312 + 4 * indice) no es nula se la pasa a la funcion dada. Devuelve 0.
Task scene_slot_command(Guest &g, std::uint32_t first_back, std::uint32_t function, std::uint32_t second_back) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint64_t argument = g.arg(1);
    const std::uint32_t target = g.read32(g.read32(u32(argument) + 8u) + 12u);
    g.cycles(8);
    co_await g.invoke(target, first_back, argument);
    li(c, v0, (c.r[v0].w[0] << 2) + self);
    li(c, a0, g.read32(c.r[v0].w[0] + 1312u));
    g.cycles(5);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(function, second_back);
    }
    c.r[v0].d[0] = 0ull;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001C1C30: comando de escena 0x21, ver scene_slot_command (llama a FUN_001C01A0).
Task scene_command_21_001C1C30(Guest &g) { return scene_slot_command(g, 0x001C1C50u, 0x001C01A0u, 0x001C1C6Cu); }

// FUN_001C3D40: comando de escena 0x0B, ver scene_slot_command (llama a scene_image_set_fields_384_388_001C01C0).
Task scene_command_0B_free_image_001C3D40(Guest &g) { return scene_slot_command(g, 0x001C3D60u, 0x001C01C0u, 0x001C3D7Cu); }

// FUN_00332260: llama a dialogue_window_free_owned_buffers_00140BF0(a0) y a clear_members_0025AAB0(a0 + 812), pone 0 en el short +928 y, si
// *(a0 + 932) no es nulo, llama a su metodo +8 de la tabla de +8 con a1 = 1; despues pone 0 en +932.
Task release_332260(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    g.cycles(5);
    co_await g.invoke(fn::dialogue_window_free_owned_buffers_00140BF0, 0x00332274u);
    g.cycles(2);
    co_await g.invoke(fn::clear_members_0025AAB0, 0x0033227Cu, self + 812u);
    g.write16(self + 928u, 0u);
    li(c, a0, g.read32(self + 932u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t child = c.r[a0].w[0];
        const std::uint32_t target = g.read32(g.read32(child + 8u) + 8u);
        g.cycles(4);
        co_await g.invoke(target, 0x0033229Cu, child, 1u);
    }
    g.write32(self + 932u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0015C360: si *(a0 + 96) no es nulo llama a su metodo +8 de la tabla de +8 con a1 = 1 y pone 0 en +96;
// despues llama a destroy_new_array_00101F90(*(a0 + 100), 0x00149580) y pone 0 en +100.
Task release_15c360(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    li(c, a0, g.read32(self + 96u));
    g.cycles(7);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t child = c.r[a0].w[0];
        const std::uint32_t target = g.read32(g.read32(child + 8u) + 8u);
        g.cycles(4);
        co_await g.invoke(target, 0x0015C38Cu, child, 1u);
    }
    g.write32(self + 96u, 0u);
    const std::uint32_t buffer = g.read32(self + 100u);
    g.cycles(5);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x0015C3A0u, buffer, 0x00149580u);
    g.write32(self + 100u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001BE240: destructor: si a0 no es nulo pone la tabla 0x004BFBF0 en +8 y, si (int16)a1 > 0, libera
// a0 con operator_delete_00100400. Devuelve a0.
Task destroy_1be240(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(6);
    if (self != 0ull) {
        c.r[v0].d[0] = u64(i64(c.r[a1].d[0] << 48) >> 48);
        li(c, v1, dato::tv_comando_guion_base);
        g.cycles(6);
        g.write32(u32(self) + 8u, c.r[v1].w[0]);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001BE278u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Comandos de escena 0x23 y 0x22: f12 = 1.0 o, si hay argumento (a1), lo que devuelva su metodo +16 de la
// tabla de +8; despues llama a la funcion dada con a0. Devuelve 0.
// MOD-HOOK: volumen de voz (orden 0x23) y de musica (orden 0x22) en escenas: f12 = argumento del guion, 1.0 si no trae ninguno.
// MOD-HOOK: cambiar ese 1.0 o multiplicar f12 antes de llamar sube o baja todas las escenas.
Task scene_volume_command(Guest &g, std::uint32_t first_back, std::uint32_t function, std::uint32_t second_back) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t argument = g.arg(1);
    li(c, v0, f32(1.0f));
    c.f[0] = c.r[v0].w[0];
    g.cycles(7);
    if (argument != 0ull) {
        const std::uint32_t target = g.read32(g.read32(u32(argument) + 8u) + 16u);
        g.cycles(4);
        co_await g.invoke(target, first_back, argument);
    }
    g.cycles(3);
    c.f[12] = c.f[0];
    co_await g.invoke(function, second_back, self);
    c.r[v0].d[0] = 0ull;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001C1B90: comando de escena 0x23 (volumen de voz), ver scene_volume_command (FUN_001BB780).
Task scene_command_23_voice_volume_001C1B90(Guest &g) { return scene_volume_command(g, 0x001C1BBCu, 0x001BB780u, 0x001C1BC8u); }

// FUN_001C1BE0: comando de escena 0x22 (volumen de musica), ver scene_volume_command (FUN_001BB790).
Task scene_command_22_music_volume_001C1BE0(Guest &g) { return scene_volume_command(g, 0x001C1C0Cu, 0x001BB790u, 0x001C1C18u); }

// FUN_00142C30: devuelve 1 si task_finish_state_after_2_frames_0013EE30(*(a0 + 12)) devuelve 3 o 0, si no 0.
Task is_state_0_or_3_142c30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    g.cycles(6);
    co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00142C48u, g.read32(object + 12u));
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

// FUN_001BFDC0: guarda f12 en +348; en el objeto de +28 copia tres floats de gp-32240/-32236/-32232 a
// +260/+264/+268, guarda f12 en +272 y llama a su metodo +36 de la tabla de +8.
Task set_scale_1bfdc0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint32_t gp_base = c.r[gp].w[0];
    g.write32(self + 348u, c.f[12]);
    c.f[0] = g.read32(gp_base - 32240u);
    li(c, v0, g.read32(self + 28u));
    g.write32(c.r[v0].w[0] + 260u, c.f[0]);
    c.f[0] = g.read32(gp_base - 32236u);
    li(c, v0, g.read32(self + 28u));
    g.write32(c.r[v0].w[0] + 264u, c.f[0]);
    c.f[0] = g.read32(gp_base - 32232u);
    li(c, v0, g.read32(self + 28u));
    g.write32(c.r[v0].w[0] + 268u, c.f[0]);
    li(c, v0, g.read32(self + 28u));
    g.write32(c.r[v0].w[0] + 272u, c.f[12]);
    const std::uint32_t child = g.read32(self + 28u);
    const std::uint32_t target = g.read32(g.read32(child + 8u) + 36u);
    g.cycles(19);
    co_await g.invoke(target, 0x001BFE0Cu, child);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_001C09E0: destructor: si a0 no es nulo llama a scene_node_data_destroy_001C0710(a0) y, si (int16)a1 > 0, libera a0 con
// operator_delete_00100400. Devuelve a0.
Task destroy_1c09e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flag = g.arg(1);
    g.cycles(7);
    if (self != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::scene_node_data_destroy_001C0710, 0x001C0A04u);
        c.r[v0].d[0] = u64(i64(flag << 48) >> 48);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001C0A1Cu, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00144250: suma *(a0 + 416) + *(a0 + 448) + f0 de dialogue_char_width_lookup_001442E0 y devuelve 0 si es menor que
// *(a0 + 164) / 2, si no 1.
Task is_past_half_144250(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    std::uint32_t fp1 = g.read32(object + 416u);
    c.f[0] = g.read32(object + 448u);
    const std::uint32_t limit = g.read32(object + 164u);
    g.cycles(9);
    const std::uint32_t partial = fp::ee::add(c.fcr31, fp1, c.f[0]);
    co_await g.invoke(fn::dialogue_char_width_lookup_001442E0, 0x00144274u);
    fp1 = fp::ee::add(c.fcr31, partial, c.f[0]);
    li(c, v1, f32(2.0f));
    li(c, v0, 1u);
    c.f[0] = c.r[v1].w[0];
    c.f[0] = fp::ee::div(c.fcr31, limit, c.f[0]);
    fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
    g.cycles(11);
    if (c.fcr31 & kFpuCondition) {
        c.r[v0].d[0] = 0ull;
        g.cycles(1);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0015BC60: destructor: si a0 no es nulo pone la tabla 0x004BAA38 en +40, llama a release_members_0015BAD0(a0) y,
// si (int16)a1 > 0, libera a0 con operator_delete_00100400. Devuelve a0.
Task destroy_15bc60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flag = g.arg(1);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004BAA38u);
        g.cycles(4);
        g.write32(u32(self) + 40u, c.r[v0].w[0]);
        co_await g.invoke(fn::release_members_0015BAD0, 0x0015BC8Cu);
        c.r[v0].d[0] = u64(i64(flag << 48) >> 48);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0015BCA4u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0016B0C0: si *(a0 + 240) no es nulo y su metodo +40 de la tabla de +80 devuelve 0, devuelve 0; si no
// devuelve scene_check_all_components_ready_001AFBF0(a0 + 44).
Task check_child_16b0c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    li(c, a0, g.read32(self + 240u));
    g.cycles(7);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t child = c.r[a0].w[0];
        const std::uint32_t target = g.read32(g.read32(child + 80u) + 40u);
        g.cycles(4);
        co_await g.invoke(target, 0x0016B0ECu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            c.r[v0].d[0] = 0ull;
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(2);
    co_await g.invoke(fn::scene_check_all_components_ready_001AFBF0, 0x0016B104u, self + 44u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0016B9F0: si *(a0 + 252) no es nulo y su metodo +48 de la tabla de +192 devuelve distinto de 0,
// devuelve 1; si no devuelve scene_check_busy_members_and_entries_001B1F60(a0 + 44).
Task check_child_16b9f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    li(c, a0, g.read32(self + 252u));
    g.cycles(7);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t child = c.r[a0].w[0];
        const std::uint32_t target = g.read32(g.read32(child + 192u) + 48u);
        g.cycles(4);
        co_await g.invoke(target, 0x0016BA1Cu);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, 1u);
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
    }
    g.cycles(2);
    co_await g.invoke(fn::scene_check_busy_members_and_entries_001B1F60, 0x0016BA34u, self + 44u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_001BB7F0: si los bytes +272 y +280 de a0 son distintos de cero, llama a text_window_show_line_00142380(*(a0 + 252),
// a1, 1) y despues al metodo +364 de la tabla de +768 de *(a0 + 252).
Task call_owner_method364_1bb7f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    c.r[v1].d[0] = g.read8(self + 272u);
    g.cycles(6);
    if (c.r[v1].d[0] != 0ull) {
        c.r[v1].d[0] = g.read8(self + 280u);
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(3);
            li(c, a2, 1u);
            co_await g.invoke(fn::text_window_show_line_00142380, 0x001BB820u, g.read32(self + 252u));
            const std::uint32_t owner = g.read32(self + 252u);
            const std::uint32_t target = g.read32(g.read32(owner + 768u) + 364u);
            g.cycles(5);
            co_await g.invoke(target, 0x001BB834u, owner);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// Comandos de escena 0x24 y 0x11: si hay argumento (a1) y *(a1 + 4) no es nulo, toma el valor de su metodo
// +12 de la tabla de +8 (si no 0); llama a la funcion dada con a0 y ese valor (con la mascara dada).
// Devuelve 0.
Task scene_value_command(Guest &g, std::uint32_t first_back, std::uint64_t mask, std::uint32_t function,
                         std::uint32_t second_back) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    c.r[v0].d[0] = 0ull;
    g.cycles(6);
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, g.read32(c.r[a1].w[0] + 4u));
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[a1].d[0] != 0ull) {
        const std::uint64_t value = c.r[a1].d[0];
        const std::uint32_t target = g.read32(g.read32(u32(value) + 8u) + 12u);
        g.cycles(4);
        co_await g.invoke(target, first_back, value);
    }
    g.cycles(3);
    co_await g.invoke(function, second_back, self, c.r[v0].d[0] & mask);
    c.r[v0].d[0] = 0ull;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001C1B30: comando de escena 0x24 (cortar efecto de sonido), ver scene_value_command (scene_sound_effect_stop_by_id_001BA540).
Task scene_command_24_stop_sound_effect_001C1B30(Guest &g) {
    return scene_value_command(g, 0x001C1B64u, ~0ull, 0x001BA540u, 0x001C1B70u);
}

// FUN_001C3600: comando de escena 0x11 (mostrar linea de texto), ver scene_value_command (call_owner_method364_001BB7F0 con
// el valor & 0xFFFF).
Task scene_command_11_show_text_line_001C3600(Guest &g) {
    return scene_value_command(g, 0x001C3634u, 0xFFFFull, 0x001BB7F0u, 0x001C3640u);
}

// FUN_001BF2E0: si a1 no es nulo guarda scene_file_slot_request_load_001C0F30(a1) en +396 y, si no es -1, pone 1 en el byte +392 y
// devuelve 1; en los otros casos devuelve 0.
Task set_handle_1bf2e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint64_t argument = g.arg(1);
    g.cycles(5);
    if (argument == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
    } else {
        g.cycles(2);
        co_await g.invoke(fn::scene_file_slot_request_load_001C0F30, 0x001BF304u, argument);
        g.write32(self + 396u, c.r[v0].w[0]);
        li(c, v1, g.read32(self + 396u));
        li(c, v0, 0xFFFFFFFFu);
        g.cycles(5);
        if (c.r[v1].d[0] == c.r[v0].d[0]) {
            g.cycles(2);
            c.r[v0].d[0] = 0ull;
        } else {
            li(c, v0, 1u);
            g.write8(self + 392u, 1u);
            g.cycles(2);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0015CA00: destructor: si a0 no es nulo pone la tabla 0x004BAA70 en +80, llama a su metodo +24 y, si
// (int16)a1 > 0, libera a0 con operator_delete_00100400. Devuelve a0.
Task destroy_15ca00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flag = g.arg(1);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, dato::tv_sprite_dialogo);
        g.write32(u32(self) + sprite_dialogo::tabla_virtual, c.r[v0].w[0]);
        const std::uint32_t target = g.read32(g.read32(u32(self) + sprite_dialogo::tabla_virtual) + 24u);
        g.cycles(7);
        co_await g.invoke(target, 0x0015CA38u);
        c.r[v0].d[0] = u64(i64(flag << 48) >> 48);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0015CA50u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00189B90: destructor: si a0 no es nulo pone la tabla 0x004BD320 en +0, llama a su metodo +12 y, si
// (int16)a1 > 0, libera a0 con operator_delete_00100400. Devuelve a0.
Task destroy_189b90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flag = g.arg(1);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, dato::tv_dibujo_ventana_dialogo);
        g.write32(u32(self), c.r[v0].w[0]);
        const std::uint32_t target = g.read32(g.read32(u32(self)) + 12u);
        g.cycles(7);
        co_await g.invoke(target, 0x00189BC8u);
        c.r[v0].d[0] = u64(i64(flag << 48) >> 48);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00189BE0u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Destructores con base: si a0 no es nulo pone la tabla dada en +8, despues la tabla base 0x004BFBF0 en +8
// y, si (int16)a1 > 0, libera a0 con operator_delete_00100400. Devuelve a0.
Task destroy_with_base(Guest &g, std::uint32_t table, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(6);
    if (self != 0ull) {
        li(c, v0, table);
        g.cycles(4);
        g.write32(u32(self) + 8u, c.r[v0].w[0]);
        li(c, v0, dato::tv_comando_guion_base);
        g.write32(u32(self) + 8u, c.r[v0].w[0]);
        g.cycles(3);
        c.r[v0].d[0] = u64(i64(c.r[a1].d[0] << 48) >> 48);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, back, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001D9830: ver destroy_with_base (tabla 0x004BFC20).
Task destroy_1d9830(Guest &g) { return destroy_with_base(g, 0x004BFC20u, 0x001D987Cu); }

// FUN_001D98A0: ver destroy_with_base (tabla 0x004BFC40).
Task destroy_1d98a0(Guest &g) { return destroy_with_base(g, 0x004BFC40u, 0x001D98ECu); }

// FUN_001D9910: ver destroy_with_base (tabla 0x004BFC60).
Task destroy_1d9910(Guest &g) { return destroy_with_base(g, 0x004BFC60u, 0x001D995Cu); }

// FUN_001D9980: ver destroy_with_base (tabla 0x004BFC80).
Task destroy_1d9980(Guest &g) { return destroy_with_base(g, 0x004BFC80u, 0x001D99CCu); }

// FUN_00144960: libera los recursos de a0: llama al metodo +8 de la tabla de +60 de *(a0 + 476) con a1 = 1,
// libera *(a0 + 480) con destroy_new_array_00101F90 (a1 = 0x0014C0B0) y *(a0 + 484) - 16 con operator_delete_array_00100380, y limpia
// +476, +480, +484, +468 y el byte +464.
Task release_144960(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    li(c, a0, g.read32(self + 476u));
    g.cycles(7);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t child = c.r[a0].w[0];
        const std::uint32_t target = g.read32(g.read32(child + 60u) + 8u);
        g.cycles(4);
        co_await g.invoke(target, 0x0014498Cu, child, 1u);
    }
    g.write32(self + 476u, 0u);
    const std::uint32_t buffer = g.read32(self + 480u);
    g.cycles(5);
    co_await g.invoke(fn::destroy_new_array_00101F90, 0x001449A0u, buffer, 0x0014C0B0u);
    g.write32(self + 480u, 0u);
    li(c, v1, g.read32(self + 484u));
    g.cycles(4);
    if (c.r[v1].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x001449B8u, c.r[v1].w[0] - 16u);
    }
    g.write32(self + 484u, 0u);
    g.write32(self + 468u, 0u);
    g.write8(self + 464u, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0016A250: llama a los metodos +64, +68, +72, +76 y +80 de la tabla de a0 con a0 y despues al metodo
// +8 de la tabla de *(a0 + 100) con a0 + 4.
Task call_methods_0016A250(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    static constexpr std::uint32_t kOffsets[5] = {64u, 68u, 72u, 76u, 80u};
    static constexpr std::uint32_t kBacks[5] = {0x0016A26Cu, 0x0016A27Cu, 0x0016A28Cu, 0x0016A29Cu, 0x0016A2ACu};
    for (int i = 0; i < 5; ++i) {
        const std::uint32_t target = g.read32(g.read32(self) + kOffsets[i]);
        g.cycles(i == 0 ? 7 : 4);
        co_await g.invoke(target, kBacks[i], self64);
    }
    const std::uint32_t target = g.read32(g.read32(self + 100u) + 8u);
    g.cycles(4);
    co_await g.invoke(target, 0x0016A2BCu, self + 4u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_001BA750: crea un objeto de 72 bytes (operator_new_00100590 + sound_bank_construct_001CCFA0), lo guarda en +728 de a0, llama a
// su metodo +12 (tabla en +68) con a1 = 8 y despues a stream_object_setup_001CCB90 con a1 y a2 = -1.
Task create_sound_bank_1ba750(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint64_t name = g.arg(1);
    g.cycles(9);
    co_await g.invoke(fn::operator_new_00100590, 0x001BA774u, 72u);
    g.cycles(2);
    const std::uint64_t object = c.r[v0].d[0];
    if (object != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::sound_bank_construct_001CCFA0, 0x001BA784u, object);
    }
    g.write32(self + 728u, u32(object));
    std::uint32_t bank = g.read32(self + 728u);
    const std::uint32_t target = g.read32(g.read32(bank + 68u) + 12u);
    g.cycles(6);
    co_await g.invoke(target, 0x001BA79Cu, bank, 8u);
    bank = g.read32(self + 728u);
    g.cycles(4);
    co_await g.invoke(fn::stream_object_setup_001CCB90, 0x001BA7ACu, bank, name, 0xFFFFFFFFu);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001BE640: pide el archivo de textos (file_id_by_name_00154A70 con a1 = 2769) en archivo (+220) del reproductor,
// guarda el puntero cargado en textos (+276) y lo registra con el metodo +20 de la tabla de +236. Devuelve 1.
Task scene_player_load_text_001BE640(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t player = u32(g.arg(0));
    const std::uint64_t name = g.arg(1);
    g.cycles(7);
    co_await g.invoke(fn::file_id_by_name_00154A70, 0x001BE65Cu, name, 2769u);
    std::uint32_t target = g.read32(g.read32(player + 236u) + 12u);
    g.cycles(5);
    co_await g.invoke(target, 0x001BE670u, player + reproductor_escena::archivo, c.r[v0].d[0]);
    target = g.read32(g.read32(player + 236u) + 32u);
    g.cycles(4);
    co_await g.invoke(target, 0x001BE680u, player + reproductor_escena::archivo);
    g.cycles(2);
    co_await g.invoke(fn::operator_new_array_00100480, 0x001BE688u, c.r[v0].d[0]);
    g.write32(player + reproductor_escena::textos, c.r[v0].w[0]);
    target = g.read32(g.read32(player + 236u) + 20u);
    const std::uint32_t texts = g.read32(player + reproductor_escena::textos);
    g.cycles(8);
    co_await g.invoke(target, 0x001BE6A8u, player + reproductor_escena::archivo, texts, 0ull, 0ull);
    li(c, v0, 1u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00142380: muestra la linea a1 en la ventana de texto. Si a2 no es cero, primero llama al metodo +116
// de la tabla de +24 con a0 + 16, limpia +432 y +436 y pasa por la etiqueta 0x0014239C. Apaga el bit 0 de
// banderas (+504), llama al metodo +180 de tabla_virtual (+768) con a1 y pone tiempo (+632) en 0.
Task text_window_show_line_00142380(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t window64 = g.arg(0);
    const std::uint32_t window = u32(window64);
    const std::uint64_t line = g.arg(1);
    g.cycles(7);
    if (c.r[a2].d[0] != 0ull) {
        const std::uint32_t target = g.read32(g.read32(window + ventana_texto::tabla_virtual_glifos) + 116u);
        g.cycles(4);
        co_await g.invoke(target, 0x001423D4u, window + ventana_texto::glifos);
        g.write32(window + ventana_texto::posicion_x, 0u);
        g.cycles(3);
        g.write32(window + ventana_texto::posicion_y, 0u);
        co_await g.loop(0x0014239Cu);
    }
    c.r[v0].d[0] = g.read8(window + ventana_texto::banderas) & 254u;
    g.write8(window + ventana_texto::banderas, c.r[v0].w[0]);
    const std::uint32_t target = g.read32(g.read32(window + ventana_texto::tabla_virtual) + 180u);
    g.cycles(8);
    co_await g.invoke(target, 0x001423BCu, window64, line);
    g.cycles(2);
    g.write32(window + ventana_texto::tiempo, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0016B120: llama al metodo +44 de la tabla de +8 de *(a0 + 244), a camera_view_detach_and_deactivate_0015E800 con *(a0 + 248) si no
// es nulo, al metodo +60 de la tabla de +192 de *(a0 + 252) con a1 = *(a0 + 256) si no es nulo, a
// reset_state_0015B530 con a0 y a scene_start_components_if_ready_001AFD70 con a0 + 44 y a1 = 0.
Task release_16b120(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    std::uint32_t child = g.read32(self + 244u);
    std::uint32_t target = g.read32(g.read32(child + 8u) + 44u);
    g.cycles(9);
    co_await g.invoke(target, 0x0016B144u, child);
    li(c, a0, g.read32(self + 248u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::camera_view_detach_and_deactivate_0015E800, 0x0016B158u);
    }
    li(c, a0, g.read32(self + 252u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        child = c.r[a0].w[0];
        target = g.read32(g.read32(child + 192u) + 60u);
        g.cycles(4);
        co_await g.invoke(target, 0x0016B174u, child, g.read32(self + 256u));
    }
    g.cycles(2);
    co_await g.invoke(fn::reset_state_0015B530, 0x0016B17Cu, self64);
    g.cycles(3);
    co_await g.invoke(fn::scene_start_components_if_ready_001AFD70, 0x0016B188u, self + 44u, 0ull);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00331BE0: si dialogue_glyphs_call_method24_each_00143CA0(a0 + 16) y el metodo +96 de la tabla de +36 de dialogue_get_value_by_type_at_106_0025A140(a0 + 812) no
// devuelven 0, devuelve el metodo +132 de la tabla de +8 de *(a0 + 932). Si no, devuelve 0.
Task check_ready_331be0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    g.cycles(6);
    co_await g.invoke(fn::dialogue_glyphs_call_method24_each_00143CA0, 0x00331BF8u, self + 16u);
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
    } else {
        g.cycles(2);
        co_await g.invoke(fn::dialogue_get_value_by_type_at_106_0025A140, 0x00331C10u, self + 812u);
        const std::uint64_t object = c.r[v0].d[0];
        const std::uint32_t target = g.read32(g.read32(u32(object) + 36u) + 96u);
        g.cycles(4);
        co_await g.invoke(target, 0x00331C20u, object);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(2);
            c.r[v0].d[0] = 0ull;
        } else {
            const std::uint32_t child = g.read32(self + 932u);
            const std::uint32_t next = g.read32(g.read32(child + 8u) + 132u);
            g.cycles(5);
            co_await g.invoke(next, 0x00331C44u, child);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0016BE40: constructor: llama a scene_object_construct_clear_fields_0015BCC0 con a0 y a construct_001B6880 con a0 + 44, pone las tablas
// 0x004BB100 en +40 y 0x004BB10C en +236 y limpia +240..+272 y +288..+316. Devuelve a0.
Task construct_16be40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    g.cycles(5);
    co_await g.invoke(fn::scene_object_construct_clear_fields_0015BCC0, 0x0016BE54u, self64);
    g.cycles(2);
    co_await g.invoke(fn::construct_001B6880, 0x0016BE5Cu, self + tarea_de_escena::escena);
    li(c, v0, 0x004BB100u);
    li(c, v1, dato::tv_tarea_de_escena);
    g.write32(self + tarea_de_escena::tabla_virtual, c.r[v0].w[0]);
    g.write32(self + 236u, c.r[v1].w[0]);
    c.r[v0].d[0] = self64;
    for (std::uint32_t offset = 240u; offset <= 272u; offset += 4u) g.write32(self + offset, 0u);
    for (std::uint32_t offset = 288u; offset <= 316u; offset += 4u) g.write32(self + offset, 0u);
    g.cycles(28);
    co_return c.r[v0].d[0];
}

// FUN_00331D20: llama a hide_window_00140D10, al metodo +88 de la tabla de +36 de dialogue_get_value_by_type_at_106_0025A140(a0 + 812) con a1, y
// al metodo +112 de la tabla de +8 de *(a0 + 932) con a1 = *(get_game_001363C0() + 8) + 672 (o 0); despues
// set_child_flag_clear_field_424_00142DF0(*(a0 + 932), 0).
Task set_value_331d20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint64_t value = g.arg(1);
    g.cycles(7);
    co_await g.invoke(fn::hide_window_00140D10, 0x00331D3Cu);
    g.cycles(2);
    co_await g.invoke(fn::dialogue_get_value_by_type_at_106_0025A140, 0x00331D44u, self + 812u);
    const std::uint64_t object = c.r[v0].d[0];
    const std::uint32_t target = g.read32(g.read32(u32(object) + 36u) + 88u);
    g.cycles(5);
    co_await g.invoke(target, 0x00331D58u, object, value);
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x00331D60u);
    li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
    g.cycles(3);
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
        g.cycles(1);
    }
    std::uint32_t child = g.read32(self + 932u);
    const std::uint32_t next = g.read32(g.read32(child + 8u) + 112u);
    g.cycles(5);
    co_await g.invoke(next, 0x00331D84u, child, c.r[a1].d[0]);
    child = g.read32(self + 932u);
    g.cycles(3);
    co_await g.invoke(fn::set_child_flag_clear_field_424_00142DF0, 0x00331D90u, child, 0ull);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0016B700: si *(a0 + 252) no es nulo llama a su metodo +32 (tabla en +192), a scene_cast_merge_slots_by_id_byte_001B69B0 con
// *(a0 + 168) y su +124, a su metodo +20 con a1 = 1 y limpia +252. Despues scene_release_entry_tables_and_slots_001B5700(a0 + 44) y apaga el
// bit 11 del halfword +320.
Task release_child_16b700(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    li(c, a0, g.read32(self + 252u));
    g.cycles(7);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t child = c.r[a0].w[0];
        std::uint32_t target = g.read32(g.read32(child + 192u) + 32u);
        g.cycles(4);
        co_await g.invoke(target, 0x0016B72Cu, child);
        li(c, v0, g.read32(self + 252u));
        const std::uint32_t handle = g.read32(c.r[v0].w[0] + 124u);
        g.cycles(4);
        co_await g.invoke(fn::scene_cast_merge_slots_by_id_byte_001B69B0, 0x0016B73Cu, g.read32(self + 168u), handle);
        li(c, a0, g.read32(self + 252u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            child = c.r[a0].w[0];
            target = g.read32(g.read32(child + 192u) + 20u);
            g.cycles(4);
            co_await g.invoke(target, 0x0016B758u, child, 1u);
        }
        g.write32(self + 252u, 0u);
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(fn::scene_release_entry_tables_and_slots_001B5700, 0x0016B764u, self + 44u);
    c.r[v1].d[0] = g.read16(self + 320u) & 63487u;
    g.write16(self + 320u, c.r[v1].w[0]);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0015C950: llama al metodo +8 de la tabla de +80, despues al metodo +12 con a1, a2 = sp + 76 y
// a3 = sp + 72, donde sp + 72 = (float)-(int16)a1[1] y sp + 76 = (float)-(int16)a1[0], y por ultimo al
// metodo +16 con a1 = a2 original.
Task move_by_offset_15c950(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    const std::uint64_t offset64 = g.arg(1);
    const std::uint32_t offset = u32(offset64);
    const std::uint64_t extra = g.arg(2);
    std::uint32_t target = g.read32(g.read32(self + 80u) + 8u);
    g.cycles(11);
    co_await g.invoke(target, 0x0015C97Cu);
    const std::uint32_t frame = c.r[sp].w[0];
    c.r[v0].sd[0] = i16(g.read16(offset + 2u));
    li(c, v0, 0u - c.r[v0].w[0]);
    c.f[0] = fp::cvt_s_w(c.r[v0].w[0]);
    g.write32(frame + 72u, c.f[0]);
    c.r[v0].sd[0] = i16(g.read16(offset));
    li(c, v0, 0u - c.r[v0].w[0]);
    c.f[0] = fp::cvt_s_w(c.r[v0].w[0]);
    g.write32(frame + 76u, c.f[0]);
    target = g.read32(g.read32(self + 80u) + 12u);
    g.cycles(19);
    co_await g.invoke(target, 0x0015C9C8u, self64, offset64, frame + 76u, frame + 72u);
    target = g.read32(g.read32(self + 80u) + 16u);
    g.cycles(5);
    co_await g.invoke(target, 0x0015C9DCu, self64, extra);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Mueve un par de floats: end += value - pos y pos = value. Deja el nuevo end en f0.
void shift_float_pair(Guest &g, std::uint32_t object, std::uint32_t pos, std::uint32_t end, std::uint32_t value) {
    Cpu &c = *g.c;
    const std::uint32_t old_end = g.read32(object + end);
    c.f[0] = g.read32(object + pos);
    c.f[0] = fp::ee::sub(c.fcr31, old_end, c.f[0]);
    c.f[0] = fp::ee::add(c.fcr31, value, c.f[0]);
    g.write32(object + end, c.f[0]);
    g.write32(object + pos, value);
}

// FUN_001699D0: mueve los pares (+4, +12) y (+24, +32) a f12 y (+8, +16) y (+28, +36) al viejo +8, y
// llama al metodo +96 de la tabla de a0.
Task move_to_1699d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint32_t y = g.read32(self + 8u);
    shift_float_pair(g, self, 4u, 12u, c.f[12]);
    shift_float_pair(g, self, 8u, 16u, y);
    shift_float_pair(g, self, 24u, 32u, c.f[12]);
    shift_float_pair(g, self, 28u, 36u, y);
    const std::uint32_t target = g.read32(g.read32(self) + 96u);
    g.cycles(31);
    co_await g.invoke(target, 0x00169A4Cu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00142830: mueve los pares (+0, +8) y (+20, +28) a f12 y (+4, +12) y (+24, +32) al viejo +4, y
// llama al metodo +12 de la tabla de +96.
Task move_to_142830(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint32_t y = g.read32(self + 4u);
    shift_float_pair(g, self, 0u, 8u, c.f[12]);
    shift_float_pair(g, self, 4u, 12u, y);
    shift_float_pair(g, self, 20u, 28u, c.f[12]);
    shift_float_pair(g, self, 24u, 32u, y);
    const std::uint32_t target = g.read32(g.read32(self + 96u) + 12u);
    g.cycles(31);
    co_await g.invoke(target, 0x001428ACu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_001428D0: deja x (+0) como esta (mueve los pares (+0, +8) y (+20, +28) a +0) y mueve (+4, +12) y
// (+24, +32) a f12; llama al metodo +16 de la tabla de +96.
Task move_y_to_1428d0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    shift_float_pair(g, self, 0u, 8u, g.read32(self));
    shift_float_pair(g, self, 4u, 12u, c.f[12]);
    shift_float_pair(g, self, 20u, 28u, g.read32(self));
    shift_float_pair(g, self, 24u, 32u, c.f[12]);
    const std::uint32_t target = g.read32(g.read32(self + 96u) + 16u);
    g.cycles(32);
    co_await g.invoke(target, 0x00142950u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00169A70: deja x (+4) como esta (mueve los pares (+4, +12) y (+24, +32) a +4) y mueve (+8, +16) y
// (+28, +36) a f12; llama al metodo +100 de la tabla de a0.
Task move_y_to_169a70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    shift_float_pair(g, self, 4u, 12u, g.read32(self + 4u));
    shift_float_pair(g, self, 8u, 16u, c.f[12]);
    shift_float_pair(g, self, 24u, 32u, g.read32(self + 4u));
    shift_float_pair(g, self, 28u, 36u, c.f[12]);
    const std::uint32_t target = g.read32(g.read32(self) + 100u);
    g.cycles(32);
    co_await g.invoke(target, 0x00169AF0u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_001BA390: si la ranura *(a0 + 840 + 4 * halfword(a0 + 836)) no es -1, guarda f12 en sp + 44 y, si la
// ranura no es negativa, llama a update_fade_001CF3B0 con *(*(a0 + 828) + 4) + 40 * ranura y a1 = sp + 44. Despues
// pone la ranura en -1.
Task clear_slot_1ba390(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    li(c, v1, 0xFFFFFFFFu);
    li(c, a0, g.read32((g.read16(self + 836u) << 2) + self + 840u));
    g.cycles(11);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        const std::uint32_t frame = c.r[sp].w[0];
        g.write32(frame + 44u, c.f[12]);
        li(c, a0, g.read32((g.read16(self + 836u) << 2) + self + 840u));
        g.cycles(7);
        li(c, v1, g.read32(self + 828u));
        if (c.r[a0].sd[0] >= 0) {
            li(c, v0, g.read32(c.r[v1].w[0] + 4u));
            li(c, a1, frame + 44u);
            li(c, v1, ((c.r[a0].w[0] << 2) + c.r[a0].w[0]) << 3);
            g.cycles(7);
            co_await g.invoke(fn::update_fade_001CF3B0, 0x001BA3F4u, c.r[v0].w[0] + c.r[v1].w[0], frame + 44u);
        }
    }
    li(c, v1, (g.read16(self + 836u) << 2) + self);
    li(c, a0, 0xFFFFFFFFu);
    g.write32(c.r[v1].w[0] + 840u, c.r[a0].w[0]);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// Comandos de escena 0x28 y 0x29: si a2 es 0, llama al metodo +16 de la tabla de +8 del argumento (a1) y,
// si a0 no es nulo, llama a get_float_at_112_001D9460(a0), guarda f0 en +720, f0 + 0.5 en +724 y el modo en +712.
// Devuelve 0.
Task scene_fade_command(Guest &g, std::uint32_t first_back, std::uint32_t second_back, std::uint32_t mode) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t argument = g.arg(1);
    g.cycles(5);
    if (c.r[a2].d[0] == 0ull) {
        g.cycles(2);
        if (argument != 0ull) {
            const std::uint32_t target = g.read32(g.read32(u32(argument) + 8u) + 16u);
            g.cycles(4);
            co_await g.invoke(target, first_back, argument);
        }
        g.cycles(2);
        if (self != 0ull) {
            const std::uint32_t object = u32(self);
            g.cycles(2);
            co_await g.invoke(fn::get_float_at_112_001D9460, second_back, self);
            li(c, v0, f32(0.5f));
            const std::uint32_t half = c.r[v0].w[0];
            g.write32(object + 720u, c.f[0]);
            c.f[0] = fp::ee::add(c.fcr31, half, c.f[0]);
            li(c, v0, mode);
            g.write32(object + 724u, c.f[0]);
            g.write32(object + 712u, c.r[v0].w[0]);
            g.cycles(8);
        }
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
    } else {
        c.r[v0].d[0] = 0ull;
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_001C1650: comando de escena 0x29 (ver scene_fade_command, modo 5).
Task scene_command_29_001C1650(Guest &g) { return scene_fade_command(g, 0x001C167Cu, 0x001C168Cu, 5u); }

// FUN_001C16D0: comando de escena 0x28 (ver scene_fade_command, modo 3).
Task scene_command_28_001C16D0(Guest &g) { return scene_fade_command(g, 0x001C16FCu, 0x001C170Cu, 3u); }

// FUN_001C3560: comando de escena 0x13: si a1 no es nulo llama a su metodo +20 (tabla en +8); si +728 de a0
// sigue vacio y a2 es 1, pide el banco (file_id_by_name_00154A70 con a1 = 3291) y lo crea con create_sound_bank_001BA750. Devuelve 0.
Task scene_command_13_load_sound_bank_001C3560(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t argument = g.arg(1);
    const std::uint64_t mode = g.arg(2);
    g.cycles(7);
    if (argument != 0ull) {
        const std::uint32_t target = g.read32(g.read32(u32(argument) + 8u) + 20u);
        g.cycles(4);
        co_await g.invoke(target, 0x001C358Cu, argument);
        li(c, v1, g.read32(u32(self) + 728u));
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            c.r[v0].d[0] = 0ull;
            g.cycles(7);
            co_return c.r[v0].d[0];
        }
        li(c, v1, 1u);
        g.cycles(3);
        if (mode == c.r[v1].d[0]) {
            g.cycles(3);
            co_await g.invoke(fn::file_id_by_name_00154A70, 0x001C35B8u, c.r[v0].d[0], 3291u);
            g.cycles(3);
            co_await g.invoke(fn::create_sound_bank_001BA750, 0x001C35C4u, self, c.r[v0].d[0]);
        }
    }
    c.r[v0].d[0] = 0ull;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001C1C80: comando de escena 0x20: llama al metodo +12 (tabla en +8) del argumento (a1), que devuelve
// el indice; toma el nodo *(*(a1 + 4) + 4) y si no es nulo llama a su metodo +12. Si la ranura
// *(a0 + 1312 + 4 * indice) no es nula llama a scene_image_set_382_flag_380_001C01B0 con ella y a1 = v0. Devuelve 0.
Task scene_command_20_001C1C80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint64_t argument = g.arg(1);
    std::uint32_t target = g.read32(g.read32(u32(argument) + 8u) + 12u);
    g.cycles(11);
    co_await g.invoke(target, 0x001C1CACu, argument);
    std::uint64_t node = word(g.read32(u32(argument) + 4u));
    const std::uint64_t index = c.r[v0].d[0];
    g.cycles(4);
    c.r[v0].d[0] = 0ull;
    if (node != 0ull) {
        node = word(g.read32(u32(node) + 4u));
        g.cycles(1);
    }
    g.cycles(2);
    if (node != 0ull) {
        target = g.read32(g.read32(u32(node) + 8u) + 12u);
        g.cycles(4);
        co_await g.invoke(target, 0x001C1CD8u, node);
    }
    li(c, v1, (u32(index) << 2) + self);
    li(c, a0, g.read32(c.r[v1].w[0] + 1312u));
    g.cycles(5);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::scene_image_set_382_flag_380_001C01B0, 0x001C1CF4u, c.r[a0].d[0], c.r[v0].d[0]);
    }
    c.r[v0].d[0] = 0ull;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0015CA70: constructor: pone la tabla 0x004BAAE0 en +80, el byte +0 en 1 y el +1 en 0, limpia +4 y
// arma cuatro bloques de 16 bytes (+16..+76) con 1.0 en la ultima palabra; llama al metodo +20 de la tabla
// y despues pone la tabla 0x004BAA70 y limpia +96 y +100. Devuelve a0.
Task construct_15ca70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    li(c, v0, 0x004BAAE0u);
    li(c, v1, 1u);
    g.write32(self + sprite_dialogo::tabla_virtual, c.r[v0].w[0]);
    g.write8(self, c.r[v1].w[0]);
    li(c, v0, f32(1.0f));
    g.write8(self + 1u, 0u);
    g.write32(self + sprite_dialogo::avance_fundido, 0u);
    for (std::uint32_t offset = 16u; offset <= 76u; offset += 4u) {
        g.write32(self + offset, (offset % 16u) == 12u ? c.r[v0].w[0] : 0u);
    }
    const std::uint32_t target = g.read32(g.read32(self + sprite_dialogo::tabla_virtual) + 20u);
    g.cycles(31);
    co_await g.invoke(target, 0x0015CAECu, self64);
    li(c, v1, dato::tv_sprite_dialogo);
    c.r[v0].d[0] = self64;
    g.write32(self + sprite_dialogo::tabla_virtual, c.r[v1].w[0]);
    g.write32(self + sprite_dialogo::sprite_base, 0u);
    g.write32(self + sprite_dialogo::lista_vertices, 0u);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_00331DB0: toma dos veces el vector del metodo +148 (tabla en +868) de a0 + 812, arma en sp + 64 el
// vector (a1[0] + v[0], a1[1] + v[1], a1[2] + 0.1, 1.0), llama a sprite_set_position_0014C5C0(a0 + 16, sp + 64) y despues a
// part_method_by_mode_0025A490(a0 + 812, a1).
Task set_position_331db0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint64_t point64 = g.arg(1);
    const std::uint32_t point = u32(point64);
    li(c, v0, f32(0.1f));
    std::uint32_t fp1 = g.read32(point + 8u);
    std::uint32_t target = g.read32(g.read32(self + 868u) + 148u);
    c.f[0] = c.r[v0].w[0];
    g.cycles(17);
    const std::uint32_t z = fp::ee::add(c.fcr31, c.f[0], fp1);
    co_await g.invoke(target, 0x00331DF4u, self + 812u);
    target = g.read32(g.read32(self + 868u) + 148u);
    fp1 = g.read32(point + 4u);
    c.f[0] = g.read32(c.r[v0].w[0] + 4u);
    g.cycles(7);
    const std::uint32_t y = fp::ee::add(c.fcr31, fp1, c.f[0]);
    co_await g.invoke(target, 0x00331E10u, self + 812u);
    const std::uint32_t frame = c.r[sp].w[0];
    c.f[0] = g.read32(c.r[v0].w[0]);
    fp1 = g.read32(point);
    li(c, v0, f32(1.0f));
    c.f[0] = fp::ee::add(c.fcr31, fp1, c.f[0]);
    g.write32(frame + 76u, c.r[v0].w[0]);
    g.write32(frame + 64u, c.f[0]);
    g.write32(frame + 68u, y);
    g.cycles(11);
    g.write32(frame + 72u, z);
    co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x00331E3Cu, self + 16u, frame + 64u);
    g.cycles(3);
    co_await g.invoke(fn::part_method_by_mode_0025A490, 0x00331E48u, self + 812u, point64);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0015B720: si *a0 no es nulo y el byte +32 de a0 es 0, reinicia el objeto *a0: set_float_at_0_0015F040,
// set_float_at_4_0015F030 y set_float_at_8_0015F020 con 0.0 y set_float_at_12_0015F010 con 1.0 (a0 = objeto + 48) y su metodo +44 (tabla en
// +80); despues pone el byte +32 en 1. Si *a0 es nulo solo deja el byte como esta.
Task reset_child_15b720(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint64_t child = word(g.read32(self));
    g.cycles(7);
    if (child != 0ull) {
        g.cycles(2);
        c.r[v1].d[0] = g.read8(self + 32u);
    } else {
        li(c, v1, 1u);
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(2);
        if (child != 0ull) {
            const std::uint32_t base = u32(child) + 48u;
            c.f[12] = 0u;
            g.cycles(3);
            co_await g.invoke(fn::set_float_at_0_0015F040, 0x0015B764u, base);
            c.f[12] = 0u;
            g.cycles(3);
            co_await g.invoke(fn::set_float_at_4_0015F030, 0x0015B770u, base);
            c.f[12] = 0u;
            g.cycles(3);
            co_await g.invoke(fn::set_float_at_8_0015F020, 0x0015B77Cu, base);
            li(c, v0, f32(1.0f));
            c.f[12] = c.r[v0].w[0];
            g.cycles(4);
            co_await g.invoke(fn::set_float_at_12_0015F010, 0x0015B78Cu, base);
            const std::uint32_t target = g.read32(g.read32(u32(child) + 80u) + 44u);
            g.cycles(4);
            co_await g.invoke(target, 0x0015B79Cu, child);
        }
        li(c, v1, 1u);
        g.write8(self + 32u, c.r[v1].w[0]);
        g.cycles(2);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001D9770: constructor: llama a task_construct_00136ED0 con a1 = 1536, pone las tablas 0x004BFCA0 (+56),
// 0x004BFCA8 (+20), 0x004BFCB4 (+36) y 0x004BFCF0 (+72), 1.0 en +80, a1 en +104, 1 en el byte +108 y limpia
// el resto de los campos. Devuelve a0.
Task construct_1d9770(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    const std::uint64_t value = g.arg(1);
    g.cycles(8);
    co_await g.invoke(fn::task_construct_00136ED0, 0x001D9790u, self64, 1536u);
    li(c, v0, dato::tv_base_subobjeto_con_matriz);
    g.write32(self + reproductor_escena::tabla_virtual_partes, c.r[v0].w[0]);
    g.write32(self + 60u, 0u);
    g.write32(self + 64u, 0u);
    li(c, v1, dato::tv_objeto_con_partes);
    g.write32(self + 68u, 0u);
    g.write32(self + reproductor_escena::tabla_virtual_partes, c.r[v1].w[0]);
    li(c, v0, f32(1.0f));
    g.write32(self + 76u, 0u);
    li(c, a3, 0x004BFCA0u);
    g.write32(self + 80u, c.r[v0].w[0]);
    li(c, a2, 0x004BFCA8u);
    g.write32(self + 84u, 0u);
    li(c, a1, dato::tv_tarea_con_hijo);
    g.write32(self + 88u, 0u);
    li(c, a0, 0x004BFCF0u);
    g.write32(self + 100u, 0u);
    li(c, v1, 1u);
    g.write32(self + 96u, 0u);
    c.r[v0].d[0] = self64;
    g.write8(self + 92u, 0u);
    g.write32(self + reproductor_escena::tabla_virtual, c.r[a3].w[0]);
    g.write32(self + reproductor_escena::tabla_virtual_base_comun, c.r[a2].w[0]);
    g.write32(self + reproductor_escena::tabla_virtual_hija, c.r[a1].w[0]);
    g.write32(self + reproductor_escena::tabla_virtual_partes, c.r[a0].w[0]);
    g.write32(self + 104u, u32(value));
    g.write32(self + 120u, 0u);
    g.write8(self + reproductor_escena::activo, c.r[v1].w[0]);
    g.write8(self + 116u, 0u);
    g.cycles(40);
    co_return c.r[v0].d[0];
}

// FUN_001C0930: destructor: si a0 no es nulo pone las tablas 0x004BF660 (+8) y 0x004BF694 (+16 de *(a0 +
// 12)), guarda en +20 de *(a0 + 12) la distancia hasta a0 + 284 y llama a destruct_0014A220 con a1 = 0; si a1 no
// es 0 pone 0x004B99F0 en +300 y llama al metodo +12 de la tabla de +16 de a0 + 284; si (int16)a1 > 0
// libera a0 con operator_delete_00100400. Devuelve a0.
Task destroy_1c0930(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    const std::uint64_t flag = g.arg(1);
    g.cycles(7);
    if (self64 != 0ull) {
        li(c, v0, dato::tv_imagen_escena);
        li(c, a2, 0x004BF694u);
        g.write32(self + 8u, c.r[v0].w[0]);
        c.r[a1].d[0] = 0ull;
        li(c, v1, g.read32(self + 12u));
        li(c, v0, self + 284u);
        g.write32(c.r[v1].w[0] + 16u, c.r[a2].w[0]);
        li(c, v1, g.read32(self + 12u));
        li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
        g.cycles(13);
        g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
        co_await g.invoke(fn::destruct_0014A220, 0x001C0980u);
        g.cycles(2);
        if (flag != 0ull) {
            li(c, a0, self + 284u);
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                li(c, v0, dato::tv_objeto_base_desmontable);
                g.write32(self + imagen_escena::tabla_virtual_base, c.r[v0].w[0]);
                const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 16u) + 12u);
                g.cycles(7);
                co_await g.invoke(target, 0x001C09B0u);
            }
        }
        c.r[v0].d[0] = u64(i64(flag << 48) >> 48);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001C09C8u, self64);
        }
    }
    c.r[v0].d[0] = self64;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001BE6C0: si los bytes +272 y +280 de a0 no son cero, llama al metodo +348 de tabla_virtual de
// *(a0 + 252) con a1 = copia en sp + 32 del vector +256 y a2 = *(a0 + 276); pone *(0x004654C8) - 1.0 en
// +832 del duenio, llama al metodo +104 de la tabla de +812 con +812 y al metodo +388 de tabla_virtual.
Task refresh_owner_1be6c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    c.r[v1].d[0] = g.read8(self + 272u);
    g.cycles(6);
    if (c.r[v1].d[0] != 0ull) {
        c.r[v1].d[0] = g.read8(self + 280u);
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            const std::uint32_t frame = c.r[sp].w[0];
            const std::uint32_t w = g.read32(self + 268u);
            const std::uint32_t z = g.read32(self + 264u);
            const std::uint32_t y = g.read32(self + 260u);
            c.f[0] = g.read32(self + 256u);
            g.write32(frame + 32u, c.f[0]);
            g.write32(frame + 36u, y);
            g.write32(frame + 40u, z);
            g.write32(frame + 44u, w);
            std::uint32_t owner = g.read32(self + 252u);
            li(c, a2, g.read32(self + 276u));
            std::uint32_t target = g.read32(g.read32(owner + 768u) + 348u);
            g.cycles(14);
            co_await g.invoke(target, 0x001BE71Cu, owner, frame + 32u, c.r[a2].d[0]);
            li(c, v1, g.read32(self + 252u));
            const std::uint32_t limit = g.read32(0x00460000u + 21704u);
            li(c, v0, f32(1.0f));
            c.f[0] = c.r[v0].w[0];
            c.f[0] = fp::ee::sub(c.fcr31, limit, c.f[0]);
            owner = c.r[v1].w[0];
            g.write32(owner + 832u, c.f[0]);
            target = g.read32(g.read32(owner + 812u) + 104u);
            g.cycles(12);
            co_await g.invoke(target, 0x001BE74Cu, owner + 812u);
            owner = g.read32(self + 252u);
            target = g.read32(g.read32(owner + 768u) + 388u);
            g.cycles(5);
            co_await g.invoke(target, 0x001BE760u, owner);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_001C2F10: comando de escena 0x19 (cortar musica). De la lista de argumentos (*(a1 + 4)) toma un tiempo
// flotante (metodo +16 de la tabla de +8, 1.0 si falta) y un modo (metodo +12, 0 si falta). Con modo 1 pone
// 2 en +832; si no, llama a clear_slot_001BA390 con f12 = tiempo. Devuelve 0.
Task scene_command_19_stop_music_001C2F10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t player = g.arg(0);
    li(c, v0, f32(1.0f));
    std::uint32_t time = c.r[v0].w[0];
    std::uint64_t node = word(g.read32(u32(g.arg(1)) + 4u));
    std::uint64_t mode = 0ull;
    g.cycles(12);
    if (node != 0ull) {
        const std::uint32_t target = g.read32(g.read32(u32(node) + 8u) + 16u);
        g.cycles(4);
        co_await g.invoke(target, 0x001C2F50u, node);
        node = word(g.read32(u32(node) + 4u));
        time = c.f[0];
        g.cycles(2);
    }
    g.cycles(2);
    if (node != 0ull) {
        const std::uint32_t target = g.read32(g.read32(u32(node) + 8u) + 12u);
        g.cycles(4);
        co_await g.invoke(target, 0x001C2F70u, node);
        mode = c.r[v0].d[0];
        g.cycles(1);
    }
    li(c, v0, 1u);
    g.cycles(3);
    if (mode != 1ull) {
        g.cycles(3);
        c.f[12] = time;
        co_await g.invoke(fn::clear_slot_001BA390, 0x001C2F9Cu, player);
        g.cycles(2);
        co_await g.loop(0x001C2F88u);
    } else {
        li(c, v0, 2u);
        g.write32(u32(player) + 832u, c.r[v0].w[0]);
        g.cycles(2);
    }
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00189F40: si el bit 0x80 del byte +505 esta apagado, calcula +48 = ((+960 - +952) / 2 + +816 -
// text_get_float_at_632_00142370()) - 2 * +464; si esta prendido copia +816 en +48. Copia +820 en +52 y llama a sprite_set_depth_0014C5F0
// (f12 = +832) y a dialogue_glyphs_refresh_active_entries_00143210 con a0 + 16.
Task layout_text_box_189f40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    c.r[v0].d[0] = (g.read8(self + 505u) & 128u) != 0u ? 0ull : 1ull;
    g.cycles(14);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, f32(2.0f));
        const std::uint32_t right = g.read32(self + 960u);
        const std::uint32_t base = g.read32(self + 816u);
        const std::uint32_t margin = g.read32(self + 464u);
        const std::uint32_t two = c.r[v0].w[0];
        const std::uint32_t left = g.read32(self + 952u);
        g.cycles(7);
        co_await g.invoke(fn::text_get_float_at_632_00142370, 0x00189FC0u);
        const std::uint32_t width = fp::ee::sub(c.fcr31, right, left);
        li(c, v0, f32(2.0f));
        std::uint32_t center = fp::ee::div(c.fcr31, width, c.r[v0].w[0]);
        center = fp::ee::add(c.fcr31, base, center);
        c.f[0] = fp::ee::sub(c.fcr31, center, c.f[0]);
        c.facc = fp::ee::add(c.fcr31, 0u, c.f[0]);
        c.f[0] = fp::ee::msub(c.fcr31, c.facc, two, margin);
        g.cycles(11);
        g.write32(self + 48u, c.f[0]);
        co_await g.loop(0x00189F80u);
    } else {
        c.f[0] = g.read32(self + 816u);
        g.write32(self + 48u, c.f[0]);
        g.cycles(2);
    }
    c.f[0] = g.read32(self + 820u);
    g.write32(self + 52u, c.f[0]);
    c.f[12] = g.read32(self + 832u);
    g.cycles(5);
    co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x00189F94u, self + 16u);
    g.cycles(2);
    co_await g.invoke(fn::dialogue_glyphs_refresh_active_entries_00143210, 0x00189F9Cu, self + 16u);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_001C3490: comando de escena 0x14 (efecto de sonido). Toma hasta tres valores de la lista de argumentos
// (*(a1 + 4), metodo +12 de la tabla de +8): sonido (0), volumen (127) y balance (64), y llama a
// scene_sound_effect_play_coroutine_001BA5C0 con ellos. Devuelve 0.
// MOD-HOOK: efecto de sonido de una escena (orden 0x14): argumentos del guion = sonido (0), volumen (127 si falta) y balance (64 si falta).
Task scene_command_14_play_sound_effect_001C3490(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t player = g.arg(0);
    std::uint64_t node = g.arg(1);
    std::uint64_t values[3] = {0ull, word(127u), word(64u)};
    static constexpr std::uint32_t kBacks[3] = {0x001C34E0u, 0x001C3500u, 0x001C3520u};
    g.cycles(13);
    if (node != 0ull) {
        node = word(g.read32(u32(node) + 4u));
        g.cycles(1);
    }
    for (int i = 0; i < 3; ++i) {
        g.cycles(2);
        if (node != 0ull) {
            const std::uint32_t target = g.read32(g.read32(u32(node) + 8u) + 12u);
            g.cycles(4);
            co_await g.invoke(target, kBacks[i], node);
            if (i < 2) {
                node = word(g.read32(u32(node) + 4u));
                values[i] = c.r[v0].d[0];
                g.cycles(2);
            } else {
                values[i] = c.r[v0].d[0];
                g.cycles(1);
            }
        }
    }
    g.cycles(5);
    co_await g.invoke(fn::scene_sound_effect_play_coroutine_001BA5C0, 0x001C3538u, player, values[0], values[1], values[2]);
    c.r[v0].d[0] = 0ull;
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_001449E0: inicializa la ventana de texto a0. Si (int16) a1 no es 0, guarda a0 + 488 en +12 y la
// prepara con construct_object_clear_fields_set_table_0013EF40. Llama a text_window_construct_with_sprite_00153AC0 con a1 = 0, pone las tablas 0x004B9D30 (+8), 0x004B9DBC
// (+16 de *(+12)), 0x004B9D60 (+216) y 0x004B9D74 (+220), el desplazamiento a0 + 488 - *(+12) en +20 de
// *(+12), 1.0 en +428 y limpia los demas campos. Devuelve a0.
Task text_window_init_1449e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    c.r[v0].d[0] = u64(i64(i16(c.r[a1].w[0])));
    g.cycles(9);
    if (c.r[v0].d[0] != 0ull) {
        g.write32(self + ventana_de_texto_4b9d30::puntero_base_virtual, self + ventana_de_texto_4b9d30::miembro_incrustado);
        g.cycles(3);
        co_await g.invoke(fn::construct_object_clear_fields_set_table_0013EF40, 0x00144A9Cu, self + ventana_de_texto_4b9d30::miembro_incrustado);
        g.cycles(2);
        c.r[a0].d[0] = self64;
        co_await g.loop(0x00144A08u);
    } else {
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(fn::text_window_construct_with_sprite_00153AC0, 0x00144A10u, self64, 0ull);
    g.write32(self + ventana_de_texto_4b9d30::tabla_virtual, dato::tv_ventana_de_texto_4b9d30);
    li(c, a3, g.read32(self + ventana_de_texto_4b9d30::puntero_base_virtual));
    li(c, t0, 0x004B9DBCu);
    li(c, a2, dato::tv_ventana_de_texto_4b9d30_en_216);
    li(c, a1, dato::tv_ventana_de_texto_4b9d30_en_220);
    li(c, v1, f32(1.0f));
    c.r[v0].d[0] = self64;
    g.write32(c.r[a3].w[0] + 16u, c.r[t0].w[0]);
    g.write32(self + ventana_de_texto_4b9d30::tabla_virtual_secundaria, c.r[a2].w[0]);
    g.write32(self + ventana_de_texto_4b9d30::tabla_virtual_terciaria, c.r[a1].w[0]);
    li(c, a1, g.read32(self + ventana_de_texto_4b9d30::puntero_base_virtual));
    li(c, a0, self + ventana_de_texto_4b9d30::miembro_incrustado - c.r[a1].w[0]);
    g.write32(c.r[a1].w[0] + 20u, c.r[a0].w[0]);
    g.write8(self + 408u, 0u);
    g.write32(self + 416u, 0u);
    g.write32(self + 420u, 0u);
    g.write32(self + 424u, 0u);
    g.write32(self + 428u, c.r[v1].w[0]);
    g.write32(self + 456u, 0u);
    g.write32(self + 460u, 0u);
    g.write8(self + 464u, 0u);
    g.write32(self + 468u, 0u);
    g.write32(self + 476u, 0u);
    g.write32(self + 480u, 0u);
    g.write32(self + 484u, 0u);
    g.cycles(37);
    co_return c.r[v0].d[0];
}

// FUN_0016BA60: prende el bit 0x800 de +320. Si a1 no es 0 llama a scene_build_tables_and_sprites_001B20F0 con a0 + 44. Si a2 no es 0
// crea un objeto de 196 bytes (operator_new_00100590, construct_001B6880 y scene_clear_fields_112_to_180_001B5680), le copia +128, +156, +160 y
// +164 de a0, lo guarda en +252, pone *(a0 + 248) + 784 en su +80, scene_cast_clone_compacting_slots_001B6C60(*(a0 + 168)) en su +124,
// 1 en su byte +185 y llama a su metodo +44 (tabla en +192) con a1 = a2.
Task create_child_16ba60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint64_t value = g.arg(2);
    c.r[v1].d[0] = u64(g.read16(self + 320u) | 2048u);
    g.write16(self + 320u, c.r[v1].w[0]);
    g.cycles(11);
    if (c.r[a1].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::scene_build_tables_and_sprites_001B20F0, 0x0016BA94u, self + 44u);
    }
    g.cycles(2);
    if (value != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::operator_new_00100590, 0x0016BAA4u, 196u);
        g.cycles(2);
        const std::uint64_t object64 = c.r[v0].d[0];
        const std::uint32_t object = u32(object64);
        if (object64 != 0ull) {
            g.cycles(2);
            co_await g.invoke(fn::construct_001B6880, 0x0016BAB4u, object64);
        }
        g.cycles(2);
        co_await g.invoke(fn::scene_clear_fields_112_to_180_001B5680, 0x0016BABCu, object64);
        g.write32(object + 84u, g.read32(self + 128u));
        g.write32(object + 112u, g.read32(self + 156u));
        g.write32(object + 116u, g.read32(self + 160u));
        li(c, v0, g.read32(self + 164u));
        g.write32(object + 120u, c.r[v0].w[0]);
        g.write32(self + 252u, object);
        li(c, v1, g.read32(self + 248u) + 784u);
        li(c, v0, g.read32(self + 252u));
        g.write32(c.r[v0].w[0] + 80u, c.r[v1].w[0]);
        g.cycles(15);
        co_await g.invoke(fn::scene_cast_clone_compacting_slots_001B6C60, 0x0016BAF8u, g.read32(self + 168u));
        std::uint32_t child = g.read32(self + 252u);
        li(c, v1, 1u);
        g.write32(child + 124u, c.r[v0].w[0]);
        g.write8(child + 185u, c.r[v1].w[0]);
        child = g.read32(self + 252u);
        const std::uint32_t target = g.read32(g.read32(child + 192u) + 44u);
        g.cycles(9);
        co_await g.invoke(target, 0x0016BB1Cu, child, value);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001C2FC0: comando de escena 0x18 (tocar musica). De la lista de argumentos (*(a1 + 4)) toma un nombre
// (metodo +20, pedido con file_id_by_name_00154A70 y a1 = 48), un modo (metodo +12, 0 si falta) y un tiempo flotante
// (metodo +16, 0 si falta), llama a scene_music_crossfade_to_new_track_001BA420 con a1 = &archivo, a2 = (modo != 0) y f12 = tiempo, y guarda
// el modo en +832. Devuelve 0.
// MOD-HOOK: musica de una escena (orden 0x18): nombre de la pista (pasa a id con file_id_by_name_00154A70), modo (0 si falta) y fundido en segundos.
// MOD-HOOK: cambiar el id que se pasa a scene_music_crossfade_to_new_track_001BA420 cambia que musica suena; el modo se guarda en reproductor+832.
Task scene_command_18_play_music_001C2FC0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t player = g.arg(0);
    const std::uint32_t file = c.r[sp].w[0] + 108u;
    std::uint64_t mode = 0ull;
    std::uint64_t looped = 0ull;
    std::uint32_t time = 0u;
    g.write32(file, 0u);
    std::uint64_t node = word(g.read32(u32(g.arg(1)) + 4u));
    g.cycles(14);
    if (node != 0ull) {
        const std::uint32_t target = g.read32(g.read32(u32(node) + 8u) + 20u);
        g.cycles(4);
        co_await g.invoke(target, 0x001C3008u, node);
        g.cycles(3);
        co_await g.invoke(fn::file_id_by_name_00154A70, 0x001C3014u, c.r[v0].d[0], 48u);
        g.write32(file, c.r[v0].w[0]);
        node = word(g.read32(u32(node) + 4u));
        g.cycles(2);
    }
    g.cycles(2);
    if (node != 0ull) {
        const std::uint32_t target = g.read32(g.read32(u32(node) + 8u) + 12u);
        g.cycles(4);
        co_await g.invoke(target, 0x001C3034u, node);
        node = word(g.read32(u32(node) + 4u));
        mode = c.r[v0].d[0];
        looped = mode != 0ull ? 1ull : 0ull;
        g.cycles(3);
    }
    g.cycles(2);
    if (node != 0ull) {
        const std::uint32_t target = g.read32(g.read32(u32(node) + 8u) + 16u);
        g.cycles(4);
        co_await g.invoke(target, 0x001C3058u, node);
        time = c.f[0];
        g.cycles(1);
    }
    c.f[12] = time;
    g.cycles(5);
    co_await g.invoke(fn::scene_music_crossfade_to_new_track_001BA420, 0x001C3070u, player, file, looped);
    g.write32(u32(player) + 832u, u32(mode));
    c.r[v0].d[0] = 0ull;
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// Convierte a flotante el valor de 16 bits sin signo en "at" (en v0) como el original: si no es negativo con
// cvt.s.w; si no, la mitad (con el bit bajo) convertida y duplicada. Devuelve el flotante (f1 del original).
std::uint32_t u16_to_float(Guest &g, std::uint32_t at) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = g.read16(at);
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = c.r[v0].w[0];
        g.cycles(3);
        return fp::cvt_s_w(c.f[0]);
    }
    li(c, v1, c.r[v0].w[0] >> 1);
    c.r[v0].d[0] &= 1ull;
    c.r[v1].d[0] |= c.r[v0].d[0];
    c.f[0] = c.r[v1].w[0];
    std::uint32_t value = fp::cvt_s_w(c.f[0]);
    value = fp::ee::add(c.fcr31, value, value);
    g.cycles(7);
    return value;
}

// Pone +204 y +208 de *(a0 + 28) en el ancho (+370) y alto (+372) por las escalas +276 y +280.
void apply_image_scale(Guest &g, std::uint32_t self, int first_cycles) {
    Cpu &c = *g.c;
    g.cycles(first_cycles);
    std::uint32_t factor = u16_to_float(g, self + 370u);
    c.f[0] = g.read32(self + 276u);
    li(c, v0, g.read32(self + 28u));
    c.f[0] = fp::ee::mul(c.fcr31, factor, c.f[0]);
    g.write32(c.r[v0].w[0] + 204u, c.f[0]);
    g.cycles(7);
    factor = u16_to_float(g, self + 372u);
    c.f[0] = g.read32(self + 280u);
    li(c, v0, g.read32(self + 28u));
    c.f[0] = fp::ee::mul(c.fcr31, factor, c.f[0]);
    g.write32(c.r[v0].w[0] + 208u, c.f[0]);
}

// FUN_001BFF50: guarda a1 en +220 y la posicion (f12, f13) en +204/+208 y en +192/+196 de *(a0 + 28), aplica
// la escala (ver apply_image_scale) y llama al metodo +36 (tabla en +8) de *(a0 + 28).
Task image_set_position_1bff50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    g.write32(self + 220u, c.r[a1].w[0]);
    g.write32(self + 204u, c.f[12]);
    g.write32(self + 208u, c.f[13]);
    g.write32(g.read32(self + 28u) + 192u, c.f[12]);
    g.write32(g.read32(self + 28u) + 196u, c.f[13]);
    apply_image_scale(g, self, 12);
    const std::uint32_t sprite = g.read32(self + 28u);
    const std::uint32_t target = g.read32(g.read32(sprite + 8u) + 36u);
    g.cycles(9);
    co_await g.invoke(target, 0x001C0010u, sprite);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_001C00C0: guarda a1 en +220 y la escala (f12, f13) en +276/+280, copia la posicion +204/+208 en
// +192/+196 de *(a0 + 28), aplica la escala (ver apply_image_scale) y llama al metodo +36 (tabla en +8) de
// *(a0 + 28).
Task image_set_scale_1c00c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    g.write32(self + 220u, c.r[a1].w[0]);
    g.write32(self + 276u, c.f[12]);
    g.write32(self + 280u, c.f[13]);
    const std::uint32_t y = g.read32(self + 208u);
    c.f[0] = g.read32(self + 204u);
    g.write32(g.read32(self + 28u) + 192u, c.f[0]);
    g.write32(g.read32(self + 28u) + 196u, y);
    apply_image_scale(g, self, 14);
    const std::uint32_t sprite = g.read32(self + 28u);
    const std::uint32_t target = g.read32(g.read32(sprite + 8u) + 36u);
    g.cycles(9);
    co_await g.invoke(target, 0x001C0188u, sprite);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0016BB40: llama a apply_entry_001B5320 con a0 + 44. Si *a2 no es 0 y es distinto de *a1, llama a file_name_by_id_00154760,
// crea un objeto de 196 bytes como create_child_0016BA60 y llama a su metodo +40 (tabla en +192) con a1 = a2.
Task replace_child_16bb40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint64_t current = g.arg(1);
    const std::uint64_t value = g.arg(2);
    g.cycles(10);
    co_await g.invoke(fn::apply_entry_001B5320, 0x0016BB68u, self + 44u);
    li(c, a0, g.read32(u32(value)));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        li(c, v1, g.read32(u32(current)));
        g.cycles(3);
        if (c.r[v1].d[0] != c.r[a0].d[0]) {
            g.cycles(2);
            co_await g.invoke(fn::file_name_by_id_00154760, 0x0016BB88u);
            g.cycles(2);
            co_await g.invoke(fn::operator_new_00100590, 0x0016BB90u, 196u);
            g.cycles(2);
            const std::uint64_t object64 = c.r[v0].d[0];
            const std::uint32_t object = u32(object64);
            if (object64 != 0ull) {
                g.cycles(2);
                co_await g.invoke(fn::construct_001B6880, 0x0016BBA0u, object64);
            }
            g.cycles(2);
            co_await g.invoke(fn::scene_clear_fields_112_to_180_001B5680, 0x0016BBA8u, object64);
            g.write32(object + 84u, g.read32(self + 128u));
            g.write32(object + 112u, g.read32(self + 156u));
            g.write32(object + 116u, g.read32(self + 160u));
            li(c, v0, g.read32(self + 164u));
            g.write32(object + 120u, c.r[v0].w[0]);
            g.write32(self + 252u, object);
            li(c, v1, g.read32(self + 248u) + 784u);
            li(c, v0, g.read32(self + 252u));
            g.write32(c.r[v0].w[0] + 80u, c.r[v1].w[0]);
            g.cycles(15);
            co_await g.invoke(fn::scene_cast_clone_compacting_slots_001B6C60, 0x0016BBE4u, g.read32(self + 168u));
            std::uint32_t child = g.read32(self + 252u);
            li(c, v1, 1u);
            g.write32(child + 124u, c.r[v0].w[0]);
            g.write8(child + 185u, c.r[v1].w[0]);
            child = g.read32(self + 252u);
            const std::uint32_t target = g.read32(g.read32(child + 192u) + 40u);
            g.cycles(9);
            co_await g.invoke(target, 0x0016BC08u, child, value);
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001C0DB0: libera el sonido a0 de la tabla de *(gp - 29060) (entradas de 20 bytes). Si la entrada tiene
// objeto y su metodo +24 (tabla en +16) da 0, llama a file_name_by_id_00154760 con +8, al metodo +28, al metodo +8 con
// a1 = 1 y limpia la entrada. Devuelve +12 de la entrada si +4 es positivo; si no (o si a0 < 0) devuelve 0.
Task release_sound_slot_1c0db0(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(5);
    if (c.r[a0].sd[0] >= 0) {
        const std::uint32_t index = c.r[a0].w[0];
        li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_tabla_ranuras_de_escena));
        li(c, v1, index * 5u);
        const std::uint32_t offset = c.r[v1].w[0] << 2;
        const std::uint32_t slot = c.r[v0].w[0] + offset;
        li(c, a0, g.read32(slot));
        g.cycles(8);
        if (c.r[a0].d[0] != 0ull) {
            std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 16u) + 24u);
            g.cycles(4);
            co_await g.invoke(target, 0x001C0DF4u);
            g.cycles(2);
            if (c.r[v0].d[0] == 0ull) {
                g.cycles(2);
                co_await g.invoke(fn::file_name_by_id_00154760, 0x001C0E04u, g.read32(slot + 8u));
                li(c, a0, g.read32(slot));
                target = g.read32(g.read32(c.r[a0].w[0] + 16u) + 28u);
                g.cycles(5);
                co_await g.invoke(target, 0x001C0E18u);
                li(c, a0, g.read32(slot));
                g.cycles(3);
                if (c.r[a0].d[0] != 0ull) {
                    target = g.read32(g.read32(c.r[a0].w[0] + 16u) + 8u);
                    g.cycles(4);
                    co_await g.invoke(target, 0x001C0E34u, c.r[a0].w[0], 1u);
                }
                g.write32(slot, 0u);
                g.cycles(1);
            }
        }
        li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_tabla_ranuras_de_escena));
        li(c, v1, offset + c.r[v0].w[0]);
        li(c, v0, g.read32(c.r[v1].w[0] + 4u));
        g.cycles(5);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            li(c, v0, g.read32(c.r[v1].w[0] + 12u));
        } else {
            c.r[v0].d[0] = 0ull;
            g.cycles(1);
        }
        g.cycles(2);
    } else {
        c.r[v0].d[0] = 0ull;
        g.cycles(2);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00140580: destructor de la ventana de texto. Si a0 no es nulo vuelve a poner sus tablas (0x004B9D30,
// 0x004B9DBC, 0x004B9D60 y 0x004B9D74), llama a su metodo +24 (tabla en +8) y a text_window_destroy_with_sprite_00153970 con a1 = 0;
// si a1 no es 0 pone la tabla 0x004B99F0 en +504 y llama al metodo +12 (tabla en +16) de a0 + 488; si
// (int16) a1 > 0 libera a0 con operator_delete_00100400. Devuelve a0.
Task text_window_destroy_140580(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self64 != 0ull) {
        li(c, v0, dato::tv_ventana_de_texto_4b9d30);
        g.write32(self + ventana_de_texto_4b9d30::tabla_virtual, c.r[v0].w[0]);
        li(c, a2, g.read32(self + ventana_de_texto_4b9d30::puntero_base_virtual));
        li(c, a3, 0x004B9DBCu);
        li(c, a1, dato::tv_ventana_de_texto_4b9d30_en_216);
        li(c, v1, dato::tv_ventana_de_texto_4b9d30_en_220);
        g.write32(c.r[a2].w[0] + 16u, c.r[a3].w[0]);
        g.write32(self + ventana_de_texto_4b9d30::tabla_virtual_secundaria, c.r[a1].w[0]);
        g.write32(self + ventana_de_texto_4b9d30::tabla_virtual_terciaria, c.r[v1].w[0]);
        li(c, v1, g.read32(self + ventana_de_texto_4b9d30::puntero_base_virtual));
        li(c, v0, self + ventana_de_texto_4b9d30::miembro_incrustado - c.r[v1].w[0]);
        g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
        const std::uint32_t target = g.read32(g.read32(self + ventana_de_texto_4b9d30::tabla_virtual) + 24u);
        g.cycles(21);
        co_await g.invoke(target, 0x001405F0u);
        g.cycles(3);
        co_await g.invoke(fn::text_window_destroy_with_sprite_00153970, 0x001405FCu, self64, 0ull);
        g.cycles(2);
        if (flags != 0ull) {
            li(c, a0, self + ventana_de_texto_4b9d30::miembro_incrustado);
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                li(c, v0, dato::tv_objeto_base_desmontable);
                g.write32(self + ventana_de_texto_4b9d30::tabla_virtual_miembro, c.r[v0].w[0]);
                const std::uint32_t method = g.read32(g.read32(self + ventana_de_texto_4b9d30::tabla_virtual_miembro) + 12u);
                g.cycles(7);
                co_await g.invoke(method, 0x0014062Cu);
            }
        }
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00140644u, self64);
        }
    }
    c.r[v0].d[0] = self64;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0018A4B0: destructor (tablas 0x004BD3C0 en +768, 0x004BD3C8 en +24, 0x004BD558, 0x004BD3F8,
// 0x004BD40C y 0x004BD480). Si a0 no es nulo llama a text_window_destruct_00140930 con a1 = 0; si a1 no es 0 pone la tabla
// 0x004B99F0 en +964 y llama al metodo +12 (tabla en +16) de a0 + 948; si (int16) a1 > 0 libera a0 con
// operator_delete_00100400. Devuelve a0.
Task text_box_destroy_18a4b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self64 != 0ull) {
        li(c, v1, 0x004BD3C0u);
        g.write32(self + ventana_dialogo_compuesta::tabla_virtual_cuarta, c.r[v1].w[0]);
        li(c, v0, 0x004BD3C8u);
        g.write32(self + ventana_dialogo_compuesta::tabla_virtual, c.r[v0].w[0]);
        li(c, t0, g.read32(self + ventana_dialogo_compuesta::puntero_base_virtual));
        li(c, t1, 0x004BD558u);
        li(c, a3, 0x004BD3F8u);
        li(c, a2, dato::tv_ventana_dialogo_compuesta);
        li(c, v1, 0x004BD480u);
        c.r[a1].d[0] = 0ull;
        g.write32(c.r[t0].w[0] + 16u, c.r[t1].w[0]);
        g.write32(self + ventana_dialogo_compuesta::tabla_virtual_secundaria, c.r[a3].w[0]);
        g.write32(self + ventana_dialogo_compuesta::tabla_virtual_tercera, c.r[a2].w[0]);
        g.write32(self + ventana_dialogo_compuesta::tabla_virtual_quinta, c.r[v1].w[0]);
        li(c, v1, g.read32(self + ventana_dialogo_compuesta::puntero_base_virtual));
        li(c, v0, self + ventana_dialogo_compuesta::base_desmontable - c.r[v1].w[0]);
        g.cycles(25);
        g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
        co_await g.invoke(fn::text_window_destruct_00140930, 0x0018A530u);
        g.cycles(2);
        if (flags != 0ull) {
            li(c, a0, self + ventana_dialogo_compuesta::base_desmontable);
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                li(c, v0, dato::tv_objeto_base_desmontable);
                g.write32(self + ventana_dialogo_compuesta::tabla_base_desmontable, c.r[v0].w[0]);
                const std::uint32_t method = g.read32(g.read32(self + ventana_dialogo_compuesta::tabla_base_desmontable) + 12u);
                g.cycles(7);
                co_await g.invoke(method, 0x0018A560u);
            }
        }
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0018A578u, self64);
        }
    }
    c.r[v0].d[0] = self64;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0016B900: destructor (tablas 0x004BB180 en +8, 0x004BB1F4, 0x004BB1B0 y 0x004BB1C4). Si a0 no es nulo
// llama a destroy_array_00102030 con a0 + 272, a1 = 0x00327CF0, a2 = 96 y a3 = 2, y a destruct_0014AC40 con a1 = 0; si a1
// no es 0 pone la tabla 0x004B99F0 en +480 y llama al metodo +12 (tabla en +16) de a0 + 464; si (int16)
// a1 > 0 libera a0 con operator_delete_00100400. Devuelve a0.
Task destroy_16b900(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    const std::uint64_t flags = g.arg(1);
    g.cycles(7);
    if (self64 != 0ull) {
        li(c, v0, dato::tv_objeto_con_base_virtual);
        g.write32(self + objeto_con_base_virtual::tabla_virtual, c.r[v0].w[0]);
        li(c, t1, g.read32(self + objeto_con_base_virtual::puntero_base_virtual));
        li(c, t2, 0x004BB1F4u);
        li(c, t0, 0x004BB1B0u);
        li(c, v1, 0x004BB1C4u);
        g.write32(c.r[t1].w[0] + 16u, c.r[t2].w[0]);
        g.write32(self + objeto_con_base_virtual::tabla_virtual_secundaria, c.r[t0].w[0]);
        g.write32(self + objeto_con_base_virtual::tabla_virtual_tercera, c.r[v1].w[0]);
        li(c, v1, g.read32(self + objeto_con_base_virtual::puntero_base_virtual));
        li(c, v0, self + objeto_con_base_virtual::base_desmontable - c.r[v1].w[0]);
        g.cycles(23);
        g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
        co_await g.invoke(fn::destroy_array_00102030, 0x0016B978u, self + objeto_con_base_virtual::arreglo_dos_elementos, 0x00327CF0u, 96u, 2u);
        g.cycles(3);
        co_await g.invoke(fn::destruct_0014AC40, 0x0016B984u, self64, 0ull);
        g.cycles(2);
        if (flags != 0ull) {
            li(c, a0, self + objeto_con_base_virtual::base_desmontable);
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                li(c, v0, dato::tv_objeto_base_desmontable);
                g.write32(self + objeto_con_base_virtual::tabla_base_desmontable, c.r[v0].w[0]);
                const std::uint32_t method = g.read32(g.read32(self + objeto_con_base_virtual::tabla_base_desmontable) + 12u);
                g.cycles(7);
                co_await g.invoke(method, 0x0016B9B4u);
            }
        }
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0016B9CCu, self64);
        }
    }
    c.r[v0].d[0] = self64;
    g.cycles(6);
    co_return c.r[v0].d[0];
}


// Comando de escena 0x17: obtiene el indice de imagen con el metodo +12 del primer argumento y lee hasta
// tres flotantes opcionales de la lista (alfa final, alfa inicial y duracion; por defecto 1.0). Si la
// imagen del indice existe en a0 + 1312 llama a scene_image_start_span_from_348_001BFD90 con f12, f13 y f14. Devuelve 0.
Task scene_command_17_fade_image_alpha_001C30A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t player = u32(g.arg(0));
    const std::uint64_t list64 = g.arg(1);
    std::uint32_t fa = c.f[20];
    std::uint32_t fb = c.f[21];
    std::uint32_t fc = c.f[22];
    {
        const std::uint32_t method = g.read32(g.read32(u32(list64) + 8u) + 12u);
        g.cycles(14);
        co_await g.invoke(method, 0x001C30D8u, list64);
    }
    std::uint64_t node = word(g.read32(u32(list64) + 4u));
    const std::uint32_t index = c.r[v0].w[0];
    li(c, v0, f32(1.0f));
    fa = 0x3F800000u;
    g.cycles(6);
    static constexpr std::uint32_t kBacks[3] = {0x001C3100u, 0x001C3120u, 0x001C3140u};
    for (int i = 0; i < 3; ++i) {
        if (i != 0) g.cycles(2);
        if (node == 0ull) continue;
        const std::uint32_t n = u32(node);
        const std::uint32_t method = g.read32(g.read32(n + 8u) + 16u);
        g.cycles(4);
        co_await g.invoke(method, kBacks[i], node);
        if (i == 0) {
            node = word(g.read32(n + 4u));
            fc = c.f[0];
            g.cycles(2);
        } else if (i == 1) {
            node = word(g.read32(n + 4u));
            fb = c.f[0];
            g.cycles(2);
        } else {
            fa = c.f[0];
            g.cycles(1);
        }
    }
    li(c, v0, (index << 2) + player);
    li(c, a0, g.read32(c.r[v0].w[0] + 1312u));
    g.cycles(5);
    if (c.r[a0].d[0] != 0ull) {
        c.f[12] = fa;
        c.f[13] = fc;
        c.f[14] = fb;
        g.cycles(4);
        co_await g.invoke(fn::scene_image_start_span_from_348_001BFD90, 0x001C3168u);
    }
    c.r[v0].d[0] = 0ull;
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_0016B810: libera los recursos del objeto. Usa el objeto global de get_game_001363C0 (metodo +52 de la
// tabla en +176 de su +8 y camera_view_toggle_sprite_parts_0015E850 con a1 = 1), el metodo +104 de la tabla en +40, release_001B5550 con
// a0 + 44 y release_members_0015BAD0; despues destruye con a1 = 1 los hijos en +244, +240, +248 y +256 y los pone a 0.
Task release_resources_16b810(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    g.cycles(5);
    co_await g.invoke(fn::get_game_001363C0, 0x0016B824u);
    li(c, a0, g.read32(c.r[v0].w[0] + juego::camara_principal));
    {
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + camara::tabla_virtual) + 52u);
        g.cycles(5);
        co_await g.invoke(method, 0x0016B838u);
    }
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x0016B840u);
    li(c, a0, g.read32(c.r[v0].w[0] + juego::camara_principal));
    li(c, a1, 1u);
    g.cycles(3);
    co_await g.invoke(fn::camera_view_toggle_sprite_parts_0015E850, 0x0016B84Cu);
    {
        const std::uint32_t method = g.read32(g.read32(self + tarea_de_escena::tabla_virtual) + 104u);
        g.cycles(4);
        co_await g.invoke(method, 0x0016B85Cu, self64);
    }
    g.cycles(2);
    co_await g.invoke(fn::release_001B5550, 0x0016B864u, self + tarea_de_escena::escena);
    g.cycles(2);
    co_await g.invoke(fn::release_members_0015BAD0, 0x0016B86Cu, self64);
    struct Child { std::uint32_t field, table, method, back; int check; };
    static constexpr Child kChildren[4] = {
        {244u, 8u, 8u, 0x0016B888u, 3},
        {240u, 80u, 108u, 0x0016B8A8u, 4},
        {248u, 176u, 8u, 0x0016B8C8u, 4},
        {256u, 144u, 8u, 0x0016B8E8u, 4},
    };
    for (const Child &k : kChildren) {
        li(c, a0, g.read32(self + k.field));
        g.cycles(k.check);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + k.table) + k.method);
            li(c, a1, 1u);
            g.cycles(4);
            co_await g.invoke(method, k.back);
        }
        g.write32(self + k.field, 0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Comando de escena 0x0F: si a2 no es 0 ni 2 y el byte a0 + 280 es 0, toma el nombre con el metodo +20 del
// primer argumento, lo copia a sp + 32 (libc_strcpy_00127440) y busca '\\' con string_find_character_by_quadwords_00127168. Arma en sp + 288 la
// ruta (con el prefijo 0x00467F48 si no hay '\\') mas el sufijo 0x00467F40 y la carga con scene_player_load_text_001BE640.
// Devuelve 0.
Task scene_command_0F_load_text_001C3780(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint64_t list64 = g.arg(1);
    const std::uint64_t mode = g.arg(2);
    const std::uint32_t sp0 = c.r[sp].w[0];
    g.cycles(5);
    if (mode != 0ull) {
        li(c, v0, 2u);
        g.cycles(3);
        if (mode != 2ull) {
            c.r[v0].d[0] = g.read8(u32(self64) + 280u);
            g.cycles(3);
            if (c.r[v0].d[0] == 0ull) {
                {
                    const std::uint32_t method = g.read32(g.read32(u32(list64) + 8u) + 20u);
                    g.cycles(4);
                    co_await g.invoke(method, 0x001C37BCu, list64);
                }
                g.cycles(3);
                co_await g.invoke(fn::libc_strcpy_00127440, 0x001C37C8u, sp0 + 32u, c.r[v0].d[0]);
                g.cycles(3);
                co_await g.invoke(fn::string_find_character_by_quadwords_00127168, 0x001C37D4u, sp0 + 32u, 92u);
                g.cycles(2);
                if (c.r[v0].d[0] == 0ull) {
                    g.cycles(4);
                    co_await g.invoke(fn::libc_strcpy_00127440, 0x001C3824u, sp0 + 288u, 0x00467F48u);
                    g.cycles(3);
                    co_await g.invoke(fn::string_length_quadword_scan_00127038, 0x001C3830u, sp0 + 288u, sp0 + 32u);
                    g.cycles(4);
                    co_await g.invoke(fn::string_length_quadword_scan_00127038, 0x001C3840u, sp0 + 288u, 0x00467F40u);
                    g.cycles(2);
                    c.r[a0].d[0] = self64;
                    co_await g.loop(0x001C37FCu);
                } else {
                    g.cycles(3);
                    co_await g.invoke(fn::libc_strcpy_00127440, 0x001C37E8u, sp0 + 288u, sp0 + 32u);
                    g.cycles(4);
                    co_await g.invoke(fn::string_length_quadword_scan_00127038, 0x001C37F8u, sp0 + 288u, 0x00467F40u);
                    c.r[a0].d[0] = self64;
                    g.cycles(1);
                }
                g.cycles(2);
                co_await g.invoke(fn::scene_player_load_text_001BE640, 0x001C3804u, self64, sp0 + 288u);
                g.cycles(2);
                c.r[v0].d[0] = 0ull;
                g.cycles(4);
                co_return c.r[v0].d[0];
            }
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_003322B0: constructor. Si (int16) a1 no es 0 guarda a0 + 940 en +28 y lo inicializa con construct_object_clear_fields_set_table_0013EF40;
// llama a text_window_construct_00140A90 con a1 = 0 y a construct_0025AB30 con a0 + 812, y luego pone las tablas 0x004CD4xx en +768,
// +24, +232, +236, +868, +832, +848, +884 y en *(+28) + 16, el desplazamiento de +940 en *(+28) + 20, limpia
// +928 y +932 y pone el byte +936 a 1. Devuelve a0.
Task construct_3322b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    const std::uint64_t flags = g.arg(1);
    c.r[v0].d[0] = u64(i64(i16(flags)));
    g.cycles(9);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, self + ventana_de_dialogo::objeto_base_virtual);
        g.cycles(3);
        g.write32(self + ventana_de_dialogo::puntero_base_virtual, c.r[a0].w[0]);
        co_await g.invoke(fn::construct_object_clear_fields_set_table_0013EF40, 0x0033238Cu);
        g.cycles(2);
        c.r[a0].d[0] = self64;
        co_await g.loop(0x003322D8u);
    } else {
        c.r[a0].d[0] = self64;
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(fn::text_window_construct_00140A90, 0x003322E0u, self64, 0ull);
    g.cycles(2);
    co_await g.invoke(fn::construct_0025AB30, 0x003322E8u, self + ventana_de_dialogo::interfaz_animacion);
    li(c, v1, 0x004CD420u);
    li(c, v0, 0x004CD428u);
    g.write32(self + ventana_de_dialogo::tabla_virtual, c.r[v1].w[0]);
    g.write32(self + ventana_de_dialogo::tabla_virtual_24, c.r[v0].w[0]);
    li(c, t3, g.read32(self + ventana_de_dialogo::puntero_base_virtual));
    li(c, t2, 0x004CD458u);
    li(c, t1, dato::tv_ventana_de_dialogo);
    li(c, t0, 0x004CD4E0u);
    li(c, a3, 0x004CD4E8u);
    li(c, a2, 0x004CD4F4u);
    li(c, a1, dato::tv_ventana_texto_dialogo);
    g.write32(c.r[t3].w[0] + 16u, 0x004CD59Cu);
    g.write32(self + ventana_de_dialogo::tabla_virtual_232, c.r[t2].w[0]);
    g.write32(self + ventana_de_dialogo::tabla_virtual_236, c.r[t1].w[0]);
    g.write32(self + ventana_de_dialogo::tabla_virtual_868, c.r[t0].w[0]);
    g.write32(self + ventana_de_dialogo::tabla_virtual_832, c.r[a3].w[0]);
    g.write32(self + ventana_de_dialogo::tabla_virtual_848, c.r[a2].w[0]);
    g.write32(self + ventana_de_dialogo::tabla_virtual_884, c.r[a1].w[0]);
    li(c, v1, 1u);
    c.r[v0].d[0] = self64;
    li(c, a1, g.read32(self + ventana_de_dialogo::puntero_base_virtual));
    li(c, a0, self + ventana_de_dialogo::objeto_base_virtual - c.r[a1].w[0]);
    g.write32(c.r[a1].w[0] + 20u, c.r[a0].w[0]);
    g.write16(self + ventana_de_dialogo::estado_ventana, 0u);
    g.write32(self + ventana_de_dialogo::icono_animado, 0u);
    g.cycles(38);
    g.write8(self + 936u, 1u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00144450: suma las posiciones de a0 (+416 + +448 y +420 + +440 + +436), pide al objeto a1 (tabla en +16)
// el valor +36 y las medidas +24 y +20, convierte a entero y llama a expand_4bit_pixels_into_text_buffer_00153260 con a0, ese valor, x, y,
// 2 * ancho, alto y a2 en t2. Al final llama al metodo +20 de a1. Devuelve lo que deja esa ultima llamada.
Task draw_scaled_144450(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    const std::uint64_t obj64 = g.arg(1);
    const std::uint32_t obj = u32(obj64);
    const std::uint64_t extra = g.arg(2);
    const std::uint32_t f4 = g.read32(self + 420u);
    std::uint32_t f3 = g.read32(self + 440u);
    const std::uint32_t f2 = g.read32(self + 436u);
    const std::uint32_t f1 = g.read32(self + 416u);
    c.f[0] = g.read32(self + 448u);
    f3 = fp::ee::add(c.fcr31, f4, f3);
    const std::uint32_t top = fp::ee::add(c.fcr31, f2, f3);
    const std::uint32_t left = fp::ee::add(c.fcr31, f1, c.f[0]);
    c.r[a0].d[0] = obj64;
    g.cycles(26);
    co_await g.invoke(g.read32(g.read32(obj + 16u) + 36u), 0x001444B8u);
    const std::uint64_t value = c.r[v0].d[0];
    c.f[0] = fp::cvt_w_s(left);
    const std::uint64_t x = word(c.f[0]);
    g.cycles(7);
    co_await g.invoke(g.read32(g.read32(obj + 16u) + 24u), 0x001444D4u, obj64);
    c.f[0] = fp::ee::sub(c.fcr31, top, c.f[0]);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    const std::uint64_t y = word(c.f[0]);
    g.cycles(7);
    co_await g.invoke(g.read32(g.read32(obj + 16u) + 20u), 0x001444F0u, obj64);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, v0, c.f[0]);
    const std::uint64_t width2 = word(c.r[v0].w[0] << 1);
    g.cycles(7);
    co_await g.invoke(g.read32(g.read32(obj + 16u) + 24u), 0x0014450Cu, obj64);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    c.r[t0].d[0] = width2;
    li(c, t1, c.f[0]);
    c.r[t2].d[0] = extra;
    g.cycles(9);
    co_await g.invoke(fn::expand_4bit_pixels_into_text_buffer_00153260, 0x00144530u, self64, value, x, y);
    g.cycles(4);
    co_await g.invoke(g.read32(g.read32(obj + 16u) + 20u), 0x00144540u, obj64);
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// FUN_001447B0: deja a0 en su estado inicial (byte +408 a 0, posiciones a 0, medidas +440..+452 a 8.0 y
// +436 a 36.0), arma en sp + 64 una descripcion con la tabla 0x004B9B30 y copias de los bloques de a1
// (dialogue_copy_vec4_return_self_00142630 y dialogue_copy_byte_return_self_00142620) y la pasa a text_window_setup_from_child_getters_001534D0 con a0 y a2. Devuelve lo que devuelve esa llamada.
Task text_window_setup_1447b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    const std::uint32_t src = u32(g.arg(1));
    const std::uint64_t extra = g.arg(2);
    const std::uint32_t sp0 = c.r[sp].w[0];
    li(c, v0, dato::tv_ventana_dialogo);
    li(c, v1, f32(36.0f));
    g.write8(self + 408u, 0u);
    g.write32(self + 416u, 0u);
    li(c, a2, f32(8.0f));
    g.write32(self + 420u, 0u);
    g.write32(self + 440u, c.r[a2].w[0]);
    g.write32(self + 444u, c.r[a2].w[0]);
    g.write32(self + 448u, c.r[a2].w[0]);
    g.write32(self + 452u, c.r[a2].w[0]);
    g.write32(self + 432u, 0u);
    g.write32(self + 436u, c.r[v1].w[0]);
    g.write32(self + 456u, 0u);
    g.write32(self + 460u, 0u);
    g.write32(sp0 + 160u, c.r[v0].w[0]);
    g.cycles(26);
    co_await g.invoke(fn::dialogue_copy_vec4_return_self_00142630, 0x00144818u, sp0 + 64u);
    c.f[0] = g.read32(src + 16u);
    g.write32(sp0 + 80u, c.f[0]);
    g.cycles(5);
    co_await g.invoke(fn::dialogue_copy_vec4_return_self_00142630, 0x0014482Cu, sp0 + 84u, src + 20u);
    g.cycles(3);
    co_await g.invoke(fn::dialogue_copy_byte_return_self_00142620, 0x00144838u, sp0 + 100u, src + 36u);
    g.write32(sp0 + 104u, g.read32(src + 40u));
    c.r[v0].d[0] = u64(i64(i16(g.read16(src + 38u))));
    g.write16(sp0 + 102u, c.r[v0].w[0]);
    for (std::uint32_t off = 44u; off <= 64u; off += 4u) g.write32(sp0 + 64u + off, g.read32(src + off));
    c.f[0] = g.read32(src + 68u);
    g.write32(sp0 + 132u, c.f[0]);
    g.cycles(21);
    co_await g.invoke(fn::dialogue_copy_vec4_return_self_00142630, 0x0014488Cu, sp0 + 136u, src + 72u);
    c.f[0] = g.read32(src + 92u);
    g.write32(sp0 + 152u, g.read32(src + 88u));
    g.write32(sp0 + 156u, c.f[0]);
    g.cycles(8);
    co_await g.invoke(fn::text_window_setup_from_child_getters_001534D0, 0x001448ACu, self64, sp0 + 64u, extra);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0015BAD0: pone a 0 la palabra gp - 29108, llama a delete_member_48_0025CA60 con la primera palabra del objeto de
// get_game_001363C0 y destruye con a1 = 1 los miembros +36, +8, +12, +24, +28, +16 y +20 de a0 (cada uno con su
// tabla), poniendolos a 0.
Task release_members_0015BAD0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    g.cycles(6);
    g.write32(c.r[gp].w[0] - gp_::puntero_camara, 0u);
    co_await g.invoke(fn::get_game_001363C0, 0x0015BAE8u);
    g.cycles(2);
    co_await g.invoke(fn::delete_member_48_0025CA60, 0x0015BAF0u, g.read32(c.r[v0].w[0]));
    struct Member { std::uint32_t field, table, back; int check; };
    static constexpr Member kMembers[7] = {
        {36u, 12u, 0x0015BB0Cu, 3},
        {8u, 144u, 0x0015BB2Cu, 4},
        {12u, 144u, 0x0015BB4Cu, 4},
        {24u, 4u, 0x0015BB6Cu, 4},
        {28u, 4u, 0x0015BB8Cu, 4},
        {16u, 176u, 0x0015BBACu, 4},
        {20u, 8u, 0x0015BBCCu, 4},
    };
    for (const Member &m : kMembers) {
        li(c, a0, g.read32(self + m.field));
        g.cycles(m.check);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + m.table) + 8u);
            li(c, a1, 1u);
            g.cycles(4);
            co_await g.invoke(method, m.back);
        }
        g.write32(self + m.field, 0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0015B530: si *a0 existe llama a su metodo +36 (tabla en +80) y lo pone a 0. Si +16 existe llama al
// metodo +44 de +20 (tabla en +8), a camera_view_detach_and_deactivate_0015E800 con +16 y a release_member_and_detach_0015EA50 con +24 y +28. Despues, si el byte
// +32 esta en 0 y *a0 existe, reinicia su bloque +48 (set_float_at_0_0015F040/30/20 con 0.0 y set_float_at_12_0015F010 con 1.0) y
// llama a su metodo +44; en ese caso pone el byte +32 a 1.
Task reset_state_15b530(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    li(c, a0, g.read32(self));
    g.cycles(8);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 80u) + 36u);
        g.cycles(4);
        co_await g.invoke(method, 0x0015B560u);
        g.write32(self, 0u);
        g.cycles(1);
    }
    li(c, v1, g.read32(self + 16u));
    g.cycles(3);
    std::uint64_t owner = 0ull;
    if (c.r[v1].d[0] != 0ull) {
        li(c, a0, g.read32(self + 20u));
        const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 8u) + 44u);
        g.cycles(5);
        co_await g.invoke(method, 0x0015B600u);
        g.cycles(2);
        co_await g.invoke(fn::camera_view_detach_and_deactivate_0015E800, 0x0015B608u, g.read32(self + 16u));
        g.cycles(2);
        co_await g.invoke(fn::release_member_and_detach_0015EA50, 0x0015B610u, g.read32(self + 24u));
        g.cycles(2);
        co_await g.invoke(fn::release_member_and_detach_0015EA50, 0x0015B618u, g.read32(self + 28u));
        g.cycles(2);
        owner = word(g.read32(self));
        co_await g.loop(0x0015B574u);
    } else {
        owner = word(g.read32(self));
        g.cycles(1);
    }
    g.cycles(2);
    if (owner != 0ull) {
        g.cycles(2);
        c.r[v1].d[0] = g.read8(self + 32u);
    } else {
        li(c, v1, 1u);
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(2);
        if (owner != 0ull) {
            const std::uint32_t block = u32(owner) + 48u;
            static constexpr std::uint32_t kSetters[3][2] = {
                {0x0015F040u, 0x0015B5A4u}, {0x0015F030u, 0x0015B5B0u}, {0x0015F020u, 0x0015B5BCu}};
            for (const auto &s : kSetters) {
                c.f[12] = 0u;
                g.cycles(3);
                co_await g.invoke(s[0], s[1], block);
            }
            li(c, v0, f32(1.0f));
            c.f[12] = f32(1.0f);
            g.cycles(4);
            co_await g.invoke(fn::set_float_at_12_0015F010, 0x0015B5CCu, block);
            const std::uint32_t method = g.read32(g.read32(u32(owner) + 80u) + 44u);
            g.cycles(4);
            co_await g.invoke(method, 0x0015B5DCu, owner);
        }
        li(c, v1, 1u);
        g.write8(self + 32u, 1u);
        g.cycles(4);
    } else {
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_001D8E90: lee del cursor *a0 dos enteros de 32 bits en big endian (numerador y denominador), pide 16
// bytes con operator_new_00100590 y, si los obtiene, guarda en ellos el tipo 194, la tabla 0x004BFC40 (antes
// 0x004BFBF0) y el cociente en flotante en +12. Devuelve el bloque.
Task read_ratio_1d8e90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t cursor = u32(g.arg(0));
    std::uint32_t words[2] = {0u, 0u};
    for (int k = 0; k < 2; ++k) {
        std::uint32_t acc = 0u;
        for (int b = 0; b < 4; ++b) {
            const std::uint32_t at = g.read32(cursor);
            g.write32(cursor, at + 1u);
            const std::uint32_t byte = g.read8(at);
            if (b < 3) {
                acc = (acc + byte) << 8;
            } else {
                acc += byte;
                if (k == 1) {
                    li(c, a1, at);
                    li(c, v0, acc - byte);
                    c.r[v1].d[0] = byte;
                }
            }
        }
        words[k] = acc;
    }
    li(c, a0, 16u);
    g.cycles(50);
    co_await g.invoke(fn::operator_new_00100590, 0x001D8F58u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        const std::uint32_t block = c.r[v0].w[0];
        const std::uint32_t num = fp::cvt_s_w(words[0]);
        g.write32(block + 8u, dato::tv_comando_guion_base);
        g.write32(block, 0u);
        g.write32(block + 4u, 0u);
        g.write32(block + 8u, 0x004BFC40u);
        li(c, v1, 194u);
        c.f[0] = fp::cvt_s_w(words[1]);
        c.f[0] = fp::ee::div(c.fcr31, num, c.f[0]);
        g.write32(block + 12u, c.f[0]);
        g.cycles(18);
        g.write32(block, c.r[v1].w[0]);
        co_await g.loop(0x001D8F60u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Comando de escena 0x10: si el byte a0 + 272 es 0 lee hasta cuatro flotantes de la lista (x, y, ancho y
// alto; por defecto 0.0), guarda el rectangulo x, y, x + ancho, y + alto en +256..+268, pone el byte +272 a 1
// y llama a refresh_owner_001BE6C0. Devuelve 0.
Task scene_command_10_text_rect_001C3660(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    std::uint64_t node = g.arg(1);
    c.r[v0].d[0] = g.read8(self + 272u);
    std::uint32_t vals[4] = {0u, 0u, 0u, 0u};
    g.cycles(17);
    if (c.r[v0].d[0] == 0ull) {
        static constexpr std::uint32_t kBacks[4] = {0x001C36BCu, 0x001C36DCu, 0x001C36FCu, 0x001C371Cu};
        for (int i = 0; i < 4; ++i) {
            g.cycles(2);
            if (node == 0ull) continue;
            const std::uint32_t n = u32(node);
            const std::uint32_t method = g.read32(g.read32(n + 8u) + 16u);
            g.cycles(4);
            co_await g.invoke(method, kBacks[i], node);
            vals[i] = c.f[0];
            if (i < 3) {
                node = word(g.read32(n + 4u));
                g.cycles(2);
            } else {
                g.cycles(1);
            }
        }
        const std::uint32_t right = fp::ee::add(c.fcr31, vals[0], vals[2]);
        li(c, v0, 1u);
        g.write32(self + 256u, vals[0]);
        g.write32(self + 260u, vals[1]);
        c.f[0] = fp::ee::add(c.fcr31, vals[1], vals[3]);
        g.write32(self + 264u, right);
        g.write32(self + 268u, c.f[0]);
        g.cycles(10);
        g.write8(self + 272u, 1u);
        co_await g.invoke(fn::refresh_owner_001BE6C0, 0x001C3748u, self64);
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
    } else {
        c.r[v0].d[0] = 0ull;
        g.cycles(1);
    }
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00144AC0: guarda a2 en el byte +12 y a1 en la media palabra +8, pide el indice con el metodo +8 (tabla en
// +16) y lo guarda en +10. Con la tabla de imagenes del objeto de get_game_001363C0 busca la entrada del indice y
// guarda su ancho / 2 y su alto en flotante en +0 y +4, y la direccion de sus datos en +20.
Task text_glyph_select_144ac0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint32_t sp0 = c.r[sp].w[0];
    g.write8(self + 12u, c.r[a2].w[0]);
    g.write16(self + 8u, c.r[a1].w[0]);
    {
        const std::uint32_t method = g.read32(g.read32(self + 16u) + 8u);
        g.cycles(10);
        co_await g.invoke(method, 0x00144AE8u);
    }
    g.write16(self + 10u, c.r[v0].w[0]);
    const std::uint32_t index = u32(i16(g.read16(self + 10u)));
    g.cycles(3);
    co_await g.invoke(fn::get_game_001363C0, 0x00144AF4u);
    const std::uint32_t table = g.read32(c.r[v0].w[0]);
    c.f[0] = g.read32(table + 4u);
    const std::uint32_t f1 = g.read32(table);
    g.write32(sp0 + 60u, c.f[0]);
    const std::uint32_t images = g.read32(sp0 + 60u);
    const std::uint32_t entry = g.read32(g.read32(images + 20u) + (index << 2));
    li(c, a0, entry);
    li(c, a1, g.read32(images + 24u) + entry);
    const std::uint32_t entry_at = c.r[a1].w[0];
    li(c, v1, u32(i32(g.read16(entry_at + 36u)) >> 1));
    c.f[0] = fp::cvt_s_w(c.r[v1].w[0]);
    g.write32(self, c.f[0]);
    c.r[v1].d[0] = g.read16(entry_at + 38u);
    g.cycles(20);
    g.write32(sp0 + 56u, f1);
    if (c.r[v1].sd[0] >= 0) {
        g.cycles(3);
        c.f[0] = fp::cvt_s_w(c.r[v1].w[0]);
    } else {
        li(c, a0, c.r[v1].w[0] >> 1);
        c.r[v1].d[0] &= 1ull;
        c.r[a0].d[0] |= c.r[v1].d[0];
        c.f[0] = fp::cvt_s_w(c.r[a0].w[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        g.cycles(7);
    }
    g.write32(self + 4u, c.f[0]);
    li(c, v1, entry_at + (g.read16(entry_at + 28u) + 8u) + 8u);
    g.write32(self + 20u, c.r[v1].w[0]);
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_0015CD50: avanza un fundido. Si el byte +1 no es 0 y el valor +4 es menor que 1.0, le suma 0.04 por el
// paso de tiempo de 0x00511710, pide la posicion actual con el metodo +52 (tabla en +80) en sp + 48 e
// interpola hacia el destino +16..+24 con ese valor; manda el resultado (con w = 1.0) al metodo +48. Si ya
// llego a 1.0 lo deja en 1.0 y apaga el byte +1.
Task fade_step_15cd50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    const std::uint32_t sp0 = c.r[sp].w[0];
    c.r[v1].d[0] = g.read8(self + 1u);
    g.cycles(7);
    if (c.r[v1].d[0] != 0ull) {
        const std::uint32_t current = g.read32(self + sprite_dialogo::avance_fundido);
        li(c, v1, f32(1.0f));
        c.f[0] = f32(1.0f);
        fpu_compare(c, fp::key(current) < fp::key(c.f[0]));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) == 0) {
            g.write32(self + sprite_dialogo::avance_fundido, c.f[0]);
            g.cycles(3);
            g.write8(self + 1u, 0u);
        } else {
            li(c, v0, 0x00510000u);
            li(c, v1, f32(0.04f));
            const std::uint32_t step = g.read32(dato::paso_tiempo_combate);
            c.f[0] = 0u;
            c.facc = fp::ee::add(c.fcr31, c.f[0], current);
            const std::uint32_t t = fp::ee::madd(c.fcr31, c.facc, 0x3D23D70Au, step);
            g.write32(self + sprite_dialogo::avance_fundido, t);
            {
                const std::uint32_t method = g.read32(g.read32(self + sprite_dialogo::tabla_virtual) + 52u);
                g.cycles(15);
                co_await g.invoke(method, 0x0015CDD0u, sp0 + 48u, self64);
            }
            li(c, v1, sp0 + 48u);
            li(c, v0, f32(1.0f));
            const std::uint32_t pz = g.read32(sp0 + 56u);
            c.r[a0].d[0] = self64;
            std::uint32_t z = g.read32(self + sprite_dialogo::posicion_destino_z);
            const std::uint32_t py = g.read32(sp0 + 52u);
            c.f[0] = g.read32(self + sprite_dialogo::posicion_destino_y);
            const std::uint32_t px = g.read32(sp0 + 48u);
            c.facc = fp::ee::add(c.fcr31, 0u, pz);
            z = fp::ee::sub(c.fcr31, z, pz);
            z = fp::ee::madd(c.fcr31, c.facc, t, z);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], py);
            c.facc = fp::ee::add(c.fcr31, 0u, py);
            const std::uint32_t y = fp::ee::madd(c.fcr31, c.facc, t, c.f[0]);
            c.f[0] = g.read32(self + sprite_dialogo::posicion_destino_x);
            c.facc = fp::ee::add(c.fcr31, 0u, px);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], px);
            g.write32(sp0 + 76u, c.r[v0].w[0]);
            c.f[0] = fp::ee::madd(c.fcr31, c.facc, t, c.f[0]);
            g.write32(sp0 + 68u, y);
            g.write32(sp0 + 72u, z);
            g.write32(sp0 + 64u, c.f[0]);
            {
                const std::uint32_t method = g.read32(g.read32(self + sprite_dialogo::tabla_virtual) + 48u);
                li(c, a1, sp0 + 64u);
                g.cycles(27);
                co_await g.invoke(method, 0x0015CE3Cu);
            }
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00142CC0: avanza la fase flotante de +424 en 0x3D088889 * f12 (vuelve a 0 al llegar a 1.0), llama a
// sprite_set_position_0014C5C0 con a1 = a0 + 432 y toma el cuadro (fase / 0.25, como entero de 16 bits) de la tabla de pares de
// flotantes en 0x40D540: copia el par en +172/+176, les suma 24 en +180/+184, pone 24.0 en +164/+168 y llama al
// metodo +36 de la tabla de +8. Devuelve lo que devuelve ese metodo.
Task animate_frame_00142CC0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = u32(self);
    li(c, v1, 0x3D088889u);
    li(c, v0, f32(1.0f));
    std::uint32_t phase = g.read32(base + ventana_dialogo_sprites::fase_animacion);
    c.f[0] = c.r[v0].w[0];
    c.facc = fp::ee::add(c.fcr31, 0u, phase);
    phase = fp::ee::madd(c.fcr31, c.facc, c.r[v1].w[0], c.f[12]);
    fpu_compare(c, fp::key(phase) < fp::key(c.f[0]));
    g.cycles(17);
    const bool wrap = !(c.fcr31 & kFpuCondition);
    g.write32(base + ventana_dialogo_sprites::fase_animacion, phase);
    if (wrap) {
        g.cycles(2);
        g.write32(base + ventana_dialogo_sprites::fase_animacion, 0u);
        co_await g.loop(0x00142D04u);
    }
    g.cycles(3);
    co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x00142D10u, self, base + ventana_dialogo_sprites::posicion_x);
    std::uint32_t step = g.read32(base + ventana_dialogo_sprites::fase_animacion);
    li(c, v1, f32(0.25f));
    li(c, v0, 0x4F000000u);
    c.f[0] = c.r[v0].w[0];
    step = fp::ee::div(c.fcr31, step, c.r[v1].w[0]);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(step));
    g.cycles(12);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(step);
        set32(c.r[v1], c.f[0]);
        g.cycles(4);
        c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, step, c.f[0]);
        li(c, v0, 0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        set32(c.r[v1], c.f[0]);
        c.r[v1].d[0] = (c.r[v1].d[0] | c.r[v0].d[0]) & 65535ull;
        g.cycles(7);
    }
    const std::uint32_t offset = u32(c.r[v1].d[0] & 65535ull) << 3;
    set32(c.r[a1], offset);
    set32(c.r[a0], (0x00410000u - 10944u) + offset);
    set32(c.r[v1], (0x00410000u - 10940u) + offset);
    li(c, v0, f32(24.0f));
    const std::uint32_t u = g.read32(c.r[a0].w[0]);
    const std::uint32_t v = g.read32(c.r[v1].w[0]);
    g.write32(base + ventana_dialogo_sprites::u_inicial, u);
    g.write32(base + ventana_dialogo_sprites::v_inicial, v);
    c.f[0] = fp::ee::add(c.fcr31, c.r[v0].w[0], g.read32(base + ventana_dialogo_sprites::u_inicial));
    g.write32(base + ventana_dialogo_sprites::u_final, c.f[0]);
    c.f[0] = fp::ee::add(c.fcr31, c.r[v0].w[0], g.read32(base + ventana_dialogo_sprites::v_inicial));
    g.write32(base + ventana_dialogo_sprites::v_final, c.f[0]);
    g.write32(base + 164u, c.r[v0].w[0]);
    g.write32(base + 168u, c.r[v0].w[0]);
    const std::uint32_t target = g.read32(g.read32(base + ventana_dialogo_sprites::tabla_virtual) + 36u);
    g.cycles(26);
    co_await g.invoke(target, 0x00142DD4u, self);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001BED40: constructor del reproductor de escenas. Llama a construct_001D9770 con los registros como llegaron, pone las
// tablas virtuales (+56, +20, +36, +72), copia dos std::int16_t y un flotante de gp-32268/-32264/-32260 en
// +180/+182/+184, llena +192..+199 con 128 y construye la peticion de archivo (file_request_construct_00154D40 con a0 + archivo). Despues
// limpia el guion, llena +244..+251 con 128, pone la tabla de +676 y tres grupos {0, 0, 0, 1.0} en +304..+348, llama a
// sprite_quad_construct_with_vertex_block_0014AD90 con (a0 + 352, 1), limpia +656..+680 y capas y llama a scene_player_init_default_state_001BEAE0 con a0. Devuelve a0.
Task scene_player_construct_001BED40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = u32(self);
    g.cycles(6);
    co_await g.invoke(fn::construct_001D9770, 0x001BED58u);
    li(c, v0, 0x004C0000u - 2608u);
    li(c, v1, 0x004C0000u - 2600u);
    g.write32(base + reproductor_escena::tabla_virtual, c.r[v0].w[0]);
    set32(c.r[a0], base + reproductor_escena::archivo);
    g.write32(base + reproductor_escena::tabla_virtual_base_comun, c.r[v1].w[0]);
    li(c, v0, 0x004C0000u - 2588u);
    g.write32(base + reproductor_escena::tabla_virtual_hija, c.r[v0].w[0]);
    li(c, v1, 0x004C0000u - 2528u);
    g.write32(base + reproductor_escena::tabla_virtual_partes, c.r[v1].w[0]);
    li(c, v0, 128u);
    const std::uint32_t gp_base = c.r[gp].w[0];
    c.r[v1].sd[0] = i16(g.read16(gp_base - 32268u));
    g.write16(base + 180u, u16(c.r[v1].w[0]));
    c.r[v1].sd[0] = i16(g.read16(gp_base - 32264u));
    g.write16(base + 182u, u16(c.r[v1].w[0]));
    c.f[0] = g.read32(gp_base - 32260u);
    g.write32(base + 184u, c.f[0]);
    for (std::uint32_t i = 192u; i < 200u; ++i) g.write8(base + i, 128u);
    g.cycles(29);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x001BEDCCu);
    g.write32(base + reproductor_escena::guion, 0u);
    li(c, a2, 128u);
    li(c, v1, 0x004C0000u - 11504u);
    li(c, v0, f32(1.0f));
    for (std::uint32_t i = 244u; i < 252u; ++i) g.write8(base + i, 128u);
    for (std::uint32_t i = 256u; i < 272u; i += 4u) g.write32(base + i, 0u);
    g.write32(base + 676u, c.r[v1].w[0]);
    for (std::uint32_t i = 304u; i < 352u; i += 16u) {
        g.write32(base + i, 0u);
        g.write32(base + i + 4u, 0u);
        g.write32(base + i + 8u, 0u);
        g.write32(base + i + 12u, c.r[v0].w[0]);
    }
    g.cycles(34);
    co_await g.invoke(fn::sprite_quad_construct_with_vertex_block_0014AD90, 0x001BEE54u, base + 352u, 1u);
    g.write32(base + 656u, 0u);
    g.write32(base + 660u, 0u);
    g.write32(base + 664u, 0u);
    g.write32(base + 668u, 0u);
    g.write8(base + 672u, 0u);
    g.write32(base + reproductor_escena::capas, 0u);
    g.cycles(8);
    co_await g.invoke(fn::scene_player_init_default_state_001BEAE0, 0x001BEE74u, self);
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0018A370: constructor de la caja de texto. Si el std::int16_t de a1 no es 0, pone +28 = a0 + 972 y llama a
// construct_object_clear_fields_set_table_0013EF40 con a0 + 972. Llama a text_window_construct_00140A90 con (a0, 0) y a text_box_construct_clear_fields_0018A590 con a0 + 812, y pone dos veces las tablas
// virtuales (+768, +24, +16 del bloque de +28, +232, +236, +812) con el desplazamiento del bloque en su +20 (primero a0 +
// 948, despues a0 + 972). Limpia +952..+968 y devuelve a0.
Task text_box_construct_18a370(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = u32(self);
    c.r[v0].d[0] = u64(i64(g.arg(1) << 48) >> 48);
    g.cycles(10);
    if (c.r[v0].d[0] != 0ull) {
        set32(c.r[a0], base + ventana_dialogo_compuesta::subobjeto_base_virtual);
        g.cycles(3);
        g.write32(base + ventana_dialogo_compuesta::puntero_base_virtual, c.r[a0].w[0]);
        co_await g.invoke(fn::construct_object_clear_fields_set_table_0013EF40, 0x0018A490u);
        g.cycles(2);
        co_await g.loop(0x0018A39Cu);
    } else {
        g.cycles(1);
    }
    g.cycles(3);
    co_await g.invoke(fn::text_window_construct_00140A90, 0x0018A3A8u, self, 0ull);
    g.cycles(2);
    co_await g.invoke(fn::text_box_construct_clear_fields_0018A590, 0x0018A3B0u, base + ventana_dialogo_compuesta::tabla_virtual_quinta);
    g.write32(base + ventana_dialogo_compuesta::tabla_virtual_cuarta, 0x004C0000u - 11328u);
    g.write32(base + ventana_dialogo_compuesta::tabla_virtual, 0x004C0000u - 11320u);
    g.write32(g.read32(base + ventana_dialogo_compuesta::puntero_base_virtual) + 16u, 0x004C0000u - 10920u);
    g.write32(base + ventana_dialogo_compuesta::tabla_virtual_secundaria, 0x004C0000u - 11272u);
    g.write32(base + ventana_dialogo_compuesta::tabla_virtual_tercera, 0x004C0000u - 11252u);
    g.write32(base + ventana_dialogo_compuesta::tabla_virtual_quinta, 0x004C0000u - 11136u);
    set32(c.r[t3], g.read32(base + ventana_dialogo_compuesta::puntero_base_virtual));
    set32(c.r[t2], (base + ventana_dialogo_compuesta::base_desmontable) - c.r[t3].w[0]);
    g.write32(c.r[t3].w[0] + 20u, c.r[t2].w[0]);
    li(c, t1, 0x004C0000u - 10880u);
    li(c, t0, 0x004C0000u - 10472u);
    li(c, a2, 0x004C0000u - 10824u);
    li(c, a1, 0x004C0000u - 10804u);
    g.write32(base + ventana_dialogo_compuesta::tabla_virtual_cuarta, c.r[t1].w[0]);
    g.write32(base + ventana_dialogo_compuesta::tabla_virtual, 0x004C0000u - 10872u);
    set32(c.r[a3], g.read32(base + ventana_dialogo_compuesta::puntero_base_virtual));
    g.write32(c.r[a3].w[0] + 16u, c.r[t0].w[0]);
    g.write32(base + ventana_dialogo_compuesta::tabla_virtual_secundaria, c.r[a2].w[0]);
    g.write32(base + ventana_dialogo_compuesta::tabla_virtual_tercera, c.r[a1].w[0]);
    g.write32(base + ventana_dialogo_compuesta::tabla_virtual_quinta, 0x004C0000u - 10688u);
    set32(c.r[a0], g.read32(base + ventana_dialogo_compuesta::puntero_base_virtual));
    set32(c.r[v1], (base + ventana_dialogo_compuesta::subobjeto_base_virtual) - c.r[a0].w[0]);
    g.write32(c.r[a0].w[0] + 20u, c.r[v1].w[0]);
    g.write32(base + 952u, 0u);
    g.write32(base + 956u, 0u);
    g.write32(base + 960u, 0u);
    g.write32(base + ventana_dialogo_compuesta::tabla_base_desmontable, 0u);
    g.write8(base + 968u, 0u);
    c.r[v0].d[0] = self;
    g.cycles(59);
    co_return c.r[v0].d[0];
}

// Pone las tablas virtuales de un nivel de la ventana de texto (+24, +16 del bloque de +28, +232, +236) y el
// desplazamiento entre el bloque y a0 + 'inner' en el +20 del bloque. Deja v0, v1, a1, a2 y a3 como el original.
void text_window_set_vtables(Guest &g, std::uint32_t window, std::uint32_t at24, std::uint32_t at16, std::uint32_t at232,
                             std::uint32_t at236, std::uint32_t inner) {
    Cpu &c = *g.c;
    g.write32(window + 24u, at24);
    set32(c.r[a2], g.read32(window + 28u));
    li(c, a3, at16);
    li(c, a1, at232);
    g.write32(c.r[a2].w[0] + 16u, c.r[a3].w[0]);
    g.write32(window + 232u, c.r[a1].w[0]);
    g.write32(window + 236u, at236);
    set32(c.r[v1], g.read32(window + 28u));
    set32(c.r[v0], (window + inner) - c.r[v1].w[0]);
    g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
}

// FUN_00140930: destructor de la ventana de texto. Si a0 no es 0 pone las tablas virtuales de la clase y llama al
// metodo +160 de tabla_virtual; si a0 + 16 no es 0 pone las de la base, llama al metodo +24 de la tabla de +24 y a
// text_window_destroy_with_sprite_00153970 con (a0 + 16, 0). Con a1 distinto de 0, si a0 + 812 no es 0 pone +828 y llama al metodo +12 de su tabla
// +16; si el std::int16_t de a1 es positivo libera a0 con operator_delete_00100400. Devuelve a0.
Task text_window_destruct_00140930(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v1, 0x004C0000u - 25712u);
        g.write32(base + ventana_texto::tabla_virtual, c.r[v1].w[0]);
        text_window_set_vtables(g, base, 0x004C0000u - 25704u, 0x004C0000u - 25520u, 0x004C0000u - 25656u,
                                0x004C0000u - 25636u, 812u);
        const std::uint32_t target = g.read32(g.read32(base + ventana_texto::tabla_virtual) + 160u);
        g.cycles(24);
        co_await g.invoke(target, 0x001409ACu);
        set32(c.r[a0], base + ventana_texto::glifos);
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            text_window_set_vtables(g, base, 0x004C0000u - 25296u, 0x004C0000u - 25156u, 0x004C0000u - 25248u,
                                    0x004C0000u - 25228u, ventana_texto::banderas);
            const std::uint32_t method = g.read32(g.read32(base + ventana_texto::tabla_virtual_glifos) + 24u);
            g.cycles(21);
            co_await g.invoke(method, 0x00140A5Cu);
            g.cycles(3);
            co_await g.invoke(fn::text_window_destroy_with_sprite_00153970, 0x00140A68u, base + ventana_texto::glifos, 0ull);
            g.cycles(2);
            co_await g.loop(0x001409B8u);
        }
        g.cycles(2);
        if (flags != 0ull) {
            set32(c.r[a0], base + 812u);
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                li(c, v0, 0x004C0000u - 26128u);
                g.write32(base + 828u, c.r[v0].w[0]);
                const std::uint32_t method = g.read32(g.read32(base + 812u + 16u) + 12u);
                g.cycles(7);
                co_await g.invoke(method, 0x001409E8u);
            }
        }
        c.r[v0].d[0] = u64(i64(flags << 48) >> 48);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00140A00u, self);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001C19F0: comando de escena 0x26. Toma hasta tres valores de la lista de argumentos (*(a1 + 4), metodo +12 de la
// tabla de +8; -1 si faltan): imagen, x e y. Si el reproductor y su +160 no son 0 busca la imagen en la tabla de +168
// de ese bloque con scene_find_nth_entry_with_886_001B8170 (entrada +4 + 4 * indice) y, si existe, llama a model_select_768_byte_record_from_table_00155C90 con el tercer valor y a
// model_select_64_byte_entry_from_table_00155BE0 con el segundo (como std::uint16_t). Devuelve 0.
Task scene_command_26_001C19F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t player = g.arg(0);
    std::uint64_t node = g.arg(1);
    std::uint64_t values[3] = {word(0u - 1u), word(0u - 1u), word(0u - 1u)};
    static constexpr std::uint32_t kBacks[3] = {0x001C1A40u, 0x001C1A60u, 0x001C1A80u};
    g.cycles(13);
    if (node != 0ull) {
        node = word(g.read32(u32(node) + 4u));
        g.cycles(1);
    }
    for (int i = 0; i < 3; ++i) {
        g.cycles(2);
        if (node != 0ull) {
            const std::uint32_t target = g.read32(g.read32(u32(node) + 8u) + 12u);
            g.cycles(4);
            co_await g.invoke(target, kBacks[i], node);
            if (i < 2) {
                node = word(g.read32(u32(node) + 4u));
                values[i] = c.r[v0].d[0];
                g.cycles(2);
            } else {
                values[i] = c.r[v0].d[0];
                g.cycles(1);
            }
        }
    }
    g.cycles(2);
    if (player != 0ull) {
        set32(c.r[v0], g.read32(u32(player) + 160u));
        g.cycles(3);
        if (c.r[v0].d[0] != 0ull) {
            c.r[a1].d[0] = values[0] & 65535ull;
            std::uint64_t image = word(g.read32(c.r[v0].w[0] + 168u));
            g.cycles(4);
            if (image == 0ull) {
                g.cycles(2);
                co_await g.loop(0x001C1AD0u);
            } else {
                g.cycles(2);
                co_await g.invoke(fn::scene_find_nth_entry_with_886_001B8170, 0x001C1AB0u, image);
                li(c, v1, 0u - 1u);
                g.cycles(3);
                if (c.r[v0].d[0] == c.r[v1].d[0]) {
                    g.cycles(2);
                    image = 0ull;
                } else {
                    set32(c.r[v0], (c.r[v0].w[0] << 2) + u32(image));
                    image = word(g.read32(c.r[v0].w[0] + 4u));
                    g.cycles(3);
                }
            }
            g.cycles(2);
            if (image != 0ull) {
                c.r[a1].d[0] = values[2] & 65535ull;
                g.cycles(3);
                co_await g.invoke(fn::model_select_768_byte_record_from_table_00155C90, 0x001C1AE4u, image);
                c.r[a1].d[0] = values[1] & 65535ull;
                g.cycles(3);
                co_await g.invoke(fn::model_select_64_byte_entry_from_table_00155BE0, 0x001C1AF0u, image);
            }
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00189DC0: paso de la caja de texto. Llama a text_window_update_00140D50 (conserva f12), a dialogue_call_method148_if_flag_bit0_00169FB0 con a0 + 812 y al
// metodo +388 de tabla_virtual. Despues mira el estado std::uint16_t de +940: 40 no hace nada, 30 llama al metodo
// +368, 22 llama al metodo +380 si el bit 0 de banderas esta puesto, 21 pide el objeto de get_game_001363C0 (a1 = su +8
// mas 672 si no es 0), llama a hide_window_00140D10 y avanza el estado, 20 solo avanza el estado y 10 llama a set_short_at_604_to_6000_00140900,
// al metodo +372 y a show_window_00140CE0. Devuelve v0 tal como lo dejo la ultima llamada.
Task text_box_step_189dc0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t base = u32(self);
    const std::uint32_t keep12 = c.f[12];
    g.cycles(7);
    co_await g.invoke(fn::text_window_update_00140D50, 0x00189DDCu);
    c.f[12] = keep12;
    g.cycles(3);
    co_await g.invoke(fn::dialogue_call_method148_if_flag_bit0_00169FB0, 0x00189DE8u, base + ventana_dialogo::rectangulo_hijo);
    std::uint32_t target = g.read32(g.read32(base + ventana_dialogo::tabla_virtual) + 388u);
    g.cycles(4);
    co_await g.invoke(target, 0x00189DF8u, self);
    c.r[a0].d[0] = g.read16(base + ventana_dialogo::estado);
    static constexpr std::uint32_t kStates[6] = {40u, 30u, 22u, 21u, 20u, 10u};
    int which = -1;
    for (int i = 0; i < 6; ++i) {
        set32(c.r[v1], kStates[i]);
        g.cycles(i == 0 ? 4 : 3);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            which = i;
            break;
        }
    }
    if (which < 0) {
        g.cycles(2);
        if (c.r[a0].d[0] == 0ull) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    if (which == 1) {
        target = g.read32(g.read32(base + ventana_dialogo::tabla_virtual) + 368u);
        g.cycles(4);
        co_await g.invoke(target, 0x00189EF8u, self);
    } else if (which == 2) {
        c.r[v1].d[0] = (g.read8(base + ventana_dialogo::banderas) & 1u) != 0u ? 1ull : 0ull;
        g.cycles(5);
        if (c.r[v1].d[0] != 0ull) {
            target = g.read32(g.read32(base + ventana_dialogo::tabla_virtual) + 380u);
            g.cycles(4);
            co_await g.invoke(target, 0x00189EE0u, self);
            g.cycles(2);
        }
    } else if (which == 3) {
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x00189E94u);
        set32(c.r[a1], g.read32(c.r[v0].w[0] + juego::camara_principal));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            set32(c.r[a1], c.r[a1].w[0] + camara::gestor_tareas);
            g.cycles(1);
        }
        g.cycles(2);
        co_await g.invoke(fn::hide_window_00140D10, 0x00189EACu, self);
        c.r[v1].d[0] = g.read16(base + ventana_dialogo::estado);
        set32(c.r[v1], c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(base + ventana_dialogo::estado, u16(c.r[v1].w[0]));
    } else if (which == 4) {
        c.r[v1].d[0] = g.read16(base + ventana_dialogo::estado);
        set32(c.r[v1], c.r[v1].w[0] + 1u);
        g.cycles(4);
        g.write16(base + ventana_dialogo::estado, u16(c.r[v1].w[0]));
    } else if (which == 5) {
        g.cycles(2);
        co_await g.invoke(fn::set_short_at_604_to_6000_00140900, 0x00189E5Cu, self);
        target = g.read32(g.read32(base + ventana_dialogo::tabla_virtual) + 372u);
        g.cycles(4);
        co_await g.invoke(target, 0x00189E6Cu, self);
        g.cycles(2);
        co_await g.invoke(fn::show_window_00140CE0, 0x00189E74u, self);
        g.cycles(2);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_003320F0: destructor de la caja de texto derivada. Si a0 no es 0 pone las tablas virtuales de la clase (+768,
// +24, +16 del bloque de +28, +232, +236, +868, +832, +848, +884 y el desplazamiento a a0 + 940) y llama al metodo +160
// de tabla_virtual. Si a0 + 812 no es 0 pone las tablas del miembro y llama a clear_members_0025AAB0 y a destruct_0025ACE0 con
// (a0 + 812, 0). Luego destruye la base con text_window_destruct_00140930 (a1 = 0); con a1 distinto de 0 pone +956 y llama al metodo +12
// de la tabla de +956, y si el std::int16_t de a1 es positivo libera a0 con operator_delete_00100400. Devuelve a0.
Task text_box_destruct_3320f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t base = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v1, 0x004D0000u - 11232u);
        g.write32(base + ventana_de_dialogo::tabla_virtual, c.r[v1].w[0]);
        li(c, v0, 0x004D0000u - 11224u);
        g.write32(base + ventana_de_dialogo::tabla_virtual_24, c.r[v0].w[0]);
        set32(c.r[t2], g.read32(base + ventana_de_dialogo::puntero_base_virtual));
        li(c, t3, 0x004D0000u - 10852u);
        li(c, t1, 0x004D0000u - 11176u);
        li(c, t0, 0x004D0000u - 11156u);
        li(c, a3, 0x004D0000u - 11040u);
        li(c, a2, 0x004D0000u - 11032u);
        li(c, a1, 0x004D0000u - 11020u);
        g.write32(c.r[t2].w[0] + 16u, c.r[t3].w[0]);
        li(c, v1, 0x004D0000u - 10960u);
        g.write32(base + ventana_de_dialogo::tabla_virtual_232, c.r[t1].w[0]);
        g.write32(base + ventana_de_dialogo::tabla_virtual_236, c.r[t0].w[0]);
        g.write32(base + ventana_de_dialogo::tabla_virtual_868, c.r[a3].w[0]);
        g.write32(base + ventana_de_dialogo::tabla_virtual_832, c.r[a2].w[0]);
        g.write32(base + ventana_de_dialogo::tabla_virtual_848, c.r[a1].w[0]);
        g.write32(base + ventana_de_dialogo::tabla_virtual_884, c.r[v1].w[0]);
        set32(c.r[v1], g.read32(base + ventana_de_dialogo::puntero_base_virtual));
        set32(c.r[v0], (base + ventana_de_dialogo::objeto_base_virtual) - c.r[v1].w[0]);
        g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
        const std::uint32_t target = g.read32(g.read32(base + ventana_de_dialogo::tabla_virtual) + 160u);
        g.cycles(36);
        co_await g.invoke(target, 0x0033219Cu);
        set32(c.r[a0], base + ventana_de_dialogo::interfaz_animacion);
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            li(c, v1, 0x004D0000u - 25616u);
            li(c, v0, 0x004D0000u - 25608u);
            g.write32(base + ventana_de_dialogo::tabla_virtual_868, c.r[v1].w[0]);
            g.write32(base + ventana_de_dialogo::tabla_virtual_832, c.r[v0].w[0]);
            li(c, v1, 0x004D0000u - 25596u);
            li(c, v0, 0x004D0000u - 25536u);
            g.write32(base + ventana_de_dialogo::tabla_virtual_848, c.r[v1].w[0]);
            g.write32(base + ventana_de_dialogo::tabla_virtual_884, c.r[v0].w[0]);
            g.cycles(13);
            co_await g.invoke(fn::clear_members_0025AAB0, 0x00332238u);
            g.cycles(3);
            co_await g.invoke(fn::destruct_0025ACE0, 0x00332244u, base + ventana_de_dialogo::interfaz_animacion, 0ull);
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.loop(0x003321ACu);
        } else {
            c.r[a0].d[0] = self;
            g.cycles(1);
        }
        g.cycles(2);
        co_await g.invoke(fn::text_window_destruct_00140930, 0x003321B4u, self, 0ull);
        g.cycles(2);
        if (flags != 0ull) {
            set32(c.r[a0], base + ventana_de_dialogo::objeto_base_virtual);
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                li(c, v0, 0x004C0000u - 26128u);
                g.write32(base + ventana_de_dialogo::tabla_virtual_956, c.r[v0].w[0]);
                const std::uint32_t method = g.read32(g.read32(base + ventana_de_dialogo::tabla_virtual_956) + 12u);
                g.cycles(7);
                co_await g.invoke(method, 0x003321E4u);
            }
        }
        c.r[v0].d[0] = u64(i64(flags << 48) >> 48);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x003321FCu, self);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001C3860: comando de escena 0x0E (rotar imagen). El primer argumento (metodo +12) es el indice de la imagen y los
// cinco siguientes (metodo +16, flotantes) son desde, hasta, x, y y z; desde y hasta conservan f24/f23 si faltan y los
// demas valen 0. Si la imagen de +1312 + 4 * indice existe y hasta - desde > 0 llama a scene_image_rotation_start_lerp_001BFE20 con f12..f16 =
// x, y, z, desde, hasta; si no, llama a set_position_001BFE70 con f12..f14 = x, y, z. Devuelve 0.
Task scene_command_0E_rotate_image_001C3860(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t player = g.arg(0);
    std::uint64_t node = g.arg(1);
    std::uint32_t target = g.read32(g.read32(u32(node) + 8u) + 12u);
    g.cycles(16);
    co_await g.invoke(target, 0x001C38A0u, node);
    node = word(g.read32(u32(node) + 4u));
    const std::uint64_t index = c.r[v0].d[0];
    std::uint32_t values[5] = {c.f[24], c.f[23], 0u, 0u, 0u};
    static constexpr std::uint32_t kBacks[5] = {0x001C38C8u, 0x001C38E8u, 0x001C3908u, 0x001C3928u, 0x001C3948u};
    g.cycles(6);
    for (int i = 0; i < 5; ++i) {
        if (i > 0) g.cycles(2);
        if (node != 0ull) {
            target = g.read32(g.read32(u32(node) + 8u) + 16u);
            g.cycles(4);
            co_await g.invoke(target, kBacks[i], node);
            if (i < 4) {
                node = word(g.read32(u32(node) + 4u));
                values[i] = c.f[0];
                g.cycles(2);
            } else {
                values[i] = c.f[0];
                g.cycles(1);
            }
        }
    }
    set32(c.r[v0], (u32(index) << 2) + u32(player));
    set32(c.r[a0], g.read32(c.r[v0].w[0] + 1312u));
    g.cycles(5);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t span = fp::ee::sub(c.fcr31, values[1], values[0]);
        c.f[0] = 0u;
        fpu_compare(c, fp::key(span) <= fp::key(c.f[0]));
        g.cycles(6);
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.f[12] = values[2];
            c.f[13] = values[3];
            c.f[14] = values[4];
            c.f[15] = values[0];
            c.f[16] = values[1];
            g.cycles(6);
            co_await g.invoke(fn::scene_image_rotation_start_lerp_001BFE20, 0x001C3990u);
            g.cycles(2);
            c.r[v0].d[0] = 0ull;
            g.cycles(11);
            co_return c.r[v0].d[0];
        }
        c.f[12] = values[2];
        c.f[13] = values[3];
        c.f[14] = values[4];
        g.cycles(4);
        co_await g.invoke(fn::set_position_001BFE70, 0x001C39A8u);
    }
    g.cycles(1);
    c.r[v0].d[0] = 0ull;
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_001C46B0: comando de escena 0x05. El primer argumento (metodo +12) es el indice de la capa y los cinco siguientes
// (metodo +16, flotantes) son desde, hasta y tres valores (0 si faltan; desde y hasta conservan f24/f23). Si la capa de
// +1616 + 4 * indice existe copia su +196 en +200, guarda los tres valores en +204/+188/+192, llama a get_float_at_112_001D9460 con
// a0, y guarda el f0 devuelto / 1000 en +208, hasta - desde en +212 y 1 en el byte +184. Devuelve 0.
Task scene_command_05_001C46B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t player = g.arg(0);
    std::uint64_t node = g.arg(1);
    std::uint32_t target = g.read32(g.read32(u32(node) + 8u) + 12u);
    g.cycles(16);
    co_await g.invoke(target, 0x001C46F0u, node);
    node = word(g.read32(u32(node) + 4u));
    const std::uint64_t index = c.r[v0].d[0];
    std::uint32_t values[5] = {c.f[24], c.f[23], 0u, 0u, 0u};
    static constexpr std::uint32_t kBacks[5] = {0x001C4718u, 0x001C4738u, 0x001C4758u, 0x001C4778u, 0x001C4798u};
    g.cycles(6);
    for (int i = 0; i < 5; ++i) {
        if (i > 0) g.cycles(2);
        if (node != 0ull) {
            target = g.read32(g.read32(u32(node) + 8u) + 16u);
            g.cycles(4);
            co_await g.invoke(target, kBacks[i], node);
            if (i < 4) {
                node = word(g.read32(u32(node) + 4u));
                values[i] = c.f[0];
                g.cycles(2);
            } else {
                values[i] = c.f[0];
                g.cycles(1);
            }
        }
    }
    set32(c.r[v0], (u32(index) << 2) + u32(player));
    const std::uint32_t slot = c.r[v0].w[0] + 1616u;
    set32(c.r[v0], g.read32(slot));
    g.cycles(6);
    if (c.r[v0].d[0] != 0ull) {
        c.f[0] = g.read32(c.r[v0].w[0] + 196u);
        c.r[a0].d[0] = player;
        g.write32(c.r[v0].w[0] + 200u, c.f[0]);
        set32(c.r[v0], g.read32(slot));
        g.write32(c.r[v0].w[0] + 204u, values[2]);
        set32(c.r[v0], g.read32(slot));
        g.write32(c.r[v0].w[0] + 188u, values[3]);
        set32(c.r[v0], g.read32(slot));
        g.cycles(10);
        g.write32(c.r[v0].w[0] + 192u, values[4]);
        co_await g.invoke(fn::get_float_at_112_001D9460, 0x001C47E4u);
        li(c, a0, f32(1000.0f));
        set32(c.r[v0], g.read32(slot));
        set32(c.r[v1], 1u);
        const std::uint32_t span = fp::ee::sub(c.fcr31, values[1], values[0]);
        c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.r[a0].w[0]);
        g.write32(c.r[v0].w[0] + 208u, c.f[0]);
        set32(c.r[v0], g.read32(slot));
        g.write32(c.r[v0].w[0] + 212u, span);
        set32(c.r[v0], g.read32(slot));
        g.cycles(12);
        g.write8(c.r[v0].w[0] + 184u, 1u);
        co_await g.loop(0x001C47B4u);
    }
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_001C40D0: comando de escena 0x08 (colocar imagen). El primer argumento (metodo +12) es el indice de la imagen;
// siguen x e y (0 si faltan), escala x e y (1.0 si faltan), un modo entero (metodo +12, 0 si falta) y la opacidad (1.0).
// Si la imagen de +1312 + 4 * indice existe llama a image_set_scale_001C00C0 con (a1 = 0, f12/f13 = escala), a set_scale_001BFDC0 con
// f12 = opacidad y a image_set_position_001BFF50 con (a1 = modo, f12/f13 = x, y). Devuelve 0.
Task scene_command_08_place_image_001C40D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t player = g.arg(0);
    std::uint64_t node = g.arg(1);
    std::uint32_t target = g.read32(g.read32(u32(node) + 8u) + 12u);
    g.cycles(17);
    co_await g.invoke(target, 0x001C4114u, node);
    node = word(g.read32(u32(node) + 4u));
    const std::uint64_t index = c.r[v0].d[0];
    li(c, v0, f32(1.0f));
    std::uint64_t mode = 0ull;
    std::uint32_t values[6] = {0u, 0u, 0x3F800000u, 0x3F800000u, 0u, 0x3F800000u};
    static constexpr std::uint32_t kBacks[6] = {0x001C414Cu, 0x001C416Cu, 0x001C418Cu,
                                                0x001C41ACu, 0x001C41CCu, 0x001C41ECu};
    g.cycles(10);
    for (int i = 0; i < 6; ++i) {
        if (i > 0) g.cycles(2);
        if (node != 0ull) {
            target = g.read32(g.read32(u32(node) + 8u) + (i == 4 ? 12u : 16u));
            g.cycles(4);
            co_await g.invoke(target, kBacks[i], node);
            if (i < 5) node = word(g.read32(u32(node) + 4u));
            if (i == 4) mode = c.r[v0].d[0];
            else values[i] = c.f[0];
            g.cycles(i < 5 ? 2 : 1);
        }
    }
    set32(c.r[v0], (u32(index) << 2) + u32(player));
    set32(c.r[a0], g.read32(c.r[v0].w[0] + 1312u));
    const std::uint32_t slot = c.r[v0].w[0] + 1312u;
    g.cycles(5);
    if (c.r[a0].d[0] != 0ull) {
        c.f[12] = values[2];
        c.r[a1].d[0] = 0ull;
        c.f[13] = values[3];
        g.cycles(4);
        co_await g.invoke(fn::image_set_scale_001C00C0, 0x001C4214u);
        set32(c.r[a0], g.read32(slot));
        c.f[12] = values[5];
        g.cycles(3);
        co_await g.invoke(fn::set_scale_001BFDC0, 0x001C4220u);
        set32(c.r[a0], g.read32(slot));
        c.f[12] = values[0];
        c.f[13] = values[1];
        c.r[a1].d[0] = mode;
        g.cycles(5);
        co_await g.invoke(fn::image_set_position_001BFF50, 0x001C4234u);
    }
    c.r[v0].d[0] = 0ull;
    g.cycles(13);
    co_return c.r[v0].d[0];
}

// FUN_001C4840: comando de escena 0x04. El primer argumento (metodo +12) es el indice de la capa; siguen desde y hasta
// (metodo +16, conservan f23/f22 si faltan), una escala (1.0 si falta), un valor (0 si falta) y un entero (metodo +12,
// 0 si falta). Si la capa de +1616 + 4 * indice existe guarda la escala en +164, el valor en +168 y (100 - 100 * 0.5 *
// valor) / 10 en +172, llama a get_float_at_112_001D9460 con a0 y guarda el f0 devuelto / 1000 en +176, hasta - desde en +180 y el
// entero en +496. Devuelve 0.
Task scene_command_04_001C4840(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t player = g.arg(0);
    std::uint64_t node = g.arg(1);
    std::uint32_t target = g.read32(g.read32(u32(node) + 8u) + 12u);
    g.cycles(16);
    co_await g.invoke(target, 0x001C4880u, node);
    node = word(g.read32(u32(node) + 4u));
    const std::uint64_t index = c.r[v0].d[0];
    li(c, v0, f32(1.0f));
    std::uint64_t mode = 0ull;
    std::uint32_t values[4] = {c.f[23], c.f[22], 0x3F800000u, 0u};
    static constexpr std::uint32_t kBacks[5] = {0x001C48ACu, 0x001C48CCu, 0x001C48ECu, 0x001C490Cu, 0x001C492Cu};
    g.cycles(7);
    for (int i = 0; i < 5; ++i) {
        if (i > 0) g.cycles(2);
        if (node != 0ull) {
            target = g.read32(g.read32(u32(node) + 8u) + (i == 4 ? 12u : 16u));
            g.cycles(4);
            co_await g.invoke(target, kBacks[i], node);
            if (i < 4) {
                node = word(g.read32(u32(node) + 4u));
                values[i] = c.f[0];
                g.cycles(2);
            } else {
                mode = c.r[v0].d[0];
                g.cycles(1);
            }
        }
    }
    set32(c.r[v0], (u32(index) << 2) + u32(player));
    const std::uint32_t slot = c.r[v0].w[0] + 1616u;
    set32(c.r[v0], g.read32(slot));
    g.cycles(6);
    if (c.r[v0].d[0] != 0ull) {
        g.write32(c.r[v0].w[0] + 164u, values[2]);
        c.r[a0].d[0] = player;
        set32(c.r[v1], g.read32(slot));
        const std::uint32_t hundred = 0x42C80000u;
        const std::uint32_t half_value = fp::ee::mul(c.fcr31, 0x3F000000u, values[3]);
        li(c, v0, f32(10.0f));
        c.f[0] = c.r[v0].w[0];
        c.facc = fp::ee::add(c.fcr31, 0u, hundred);
        const std::uint32_t scaled = fp::ee::msub(c.fcr31, c.facc, hundred, half_value);
        c.f[0] = fp::ee::div(c.fcr31, scaled, c.f[0]);
        g.write32(c.r[v1].w[0] + 168u, values[3]);
        set32(c.r[v0], g.read32(slot));
        g.cycles(22);
        g.write32(c.r[v0].w[0] + 172u, c.f[0]);
        co_await g.invoke(fn::get_float_at_112_001D9460, 0x001C49A0u);
        li(c, v1, f32(1000.0f));
        set32(c.r[v0], g.read32(slot));
        const std::uint32_t span = fp::ee::sub(c.fcr31, values[1], values[0]);
        c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.r[v1].w[0]);
        g.write32(c.r[v0].w[0] + 176u, c.f[0]);
        set32(c.r[v0], g.read32(slot));
        g.write32(c.r[v0].w[0] + 180u, span);
        set32(c.r[v0], g.read32(slot));
        g.write32(c.r[v0].w[0] + 496u, u32(mode));
        g.cycles(10);
    }
    c.r[v0].d[0] = 0ull;
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// FUN_001C3B90: comando de escena 0x0C (mover imagen). El primer argumento (metodo +12) es el indice de la imagen; siguen
// desde y hasta (metodo +16, conservan f24/f23 si faltan), x, y y un tercer valor (0 si faltan) y un modo entero (metodo
// +12, 0 si falta). Si la imagen de +1312 + 4 * indice existe y hasta - desde > 0 llama a scene_image_compute_move_rates_001BFEB0 con a1 = modo y
// f12..f16 = x, y, desde, hasta, tercer valor; si no, llama a image_set_position_001BFF50 con a1 = modo y f12/f13 = x, y. Devuelve 0.
Task scene_command_0C_move_image_001C3B90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t player = g.arg(0);
    std::uint64_t node = g.arg(1);
    std::uint32_t target = g.read32(g.read32(u32(node) + 8u) + 12u);
    g.cycles(17);
    co_await g.invoke(target, 0x001C3BD4u, node);
    node = word(g.read32(u32(node) + 4u));
    const std::uint64_t index = c.r[v0].d[0];
    std::uint64_t mode = 0ull;
    std::uint32_t values[5] = {c.f[24], c.f[23], 0u, 0u, 0u};
    static constexpr std::uint32_t kBacks[6] = {0x001C3C00u, 0x001C3C20u, 0x001C3C40u,
                                                0x001C3C60u, 0x001C3C80u, 0x001C3CA0u};
    g.cycles(7);
    for (int i = 0; i < 6; ++i) {
        if (i > 0) g.cycles(2);
        if (node != 0ull) {
            target = g.read32(g.read32(u32(node) + 8u) + (i == 5 ? 12u : 16u));
            g.cycles(4);
            co_await g.invoke(target, kBacks[i], node);
            if (i < 5) {
                node = word(g.read32(u32(node) + 4u));
                values[i] = c.f[0];
                g.cycles(2);
            } else {
                mode = c.r[v0].d[0];
                g.cycles(1);
            }
        }
    }
    set32(c.r[v0], (u32(index) << 2) + u32(player));
    set32(c.r[a0], g.read32(c.r[v0].w[0] + 1312u));
    g.cycles(5);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t span = fp::ee::sub(c.fcr31, values[1], values[0]);
        c.f[0] = 0u;
        fpu_compare(c, fp::key(span) <= fp::key(c.f[0]));
        g.cycles(6);
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.f[12] = values[2];
            c.r[a1].d[0] = mode;
            c.f[13] = values[3];
            c.f[14] = values[0];
            c.f[15] = values[1];
            c.f[16] = values[4];
            g.cycles(7);
            co_await g.invoke(fn::scene_image_compute_move_rates_001BFEB0, 0x001C3CECu);
            g.cycles(2);
            c.r[v0].d[0] = 0ull;
            g.cycles(12);
            co_return c.r[v0].d[0];
        }
        c.f[12] = values[2];
        c.r[a1].d[0] = mode;
        c.f[13] = values[3];
        g.cycles(4);
        co_await g.invoke(fn::image_set_position_001BFF50, 0x001C3D04u);
    }
    g.cycles(1);
    c.r[v0].d[0] = 0ull;
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// FUN_001C39E0: comando de escena 0x0D (escalar imagen). Igual que el 0x0C pero x e y valen 1.0 si faltan y llama a
// scene_image_compute_scale_rates_001C0020 (con f12..f16) o a image_set_scale_001C00C0 (con f12/f13). Devuelve 0.
Task scene_command_0D_scale_image_001C39E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t player = g.arg(0);
    std::uint64_t node = g.arg(1);
    std::uint32_t target = g.read32(g.read32(u32(node) + 8u) + 12u);
    g.cycles(17);
    co_await g.invoke(target, 0x001C3A24u, node);
    node = word(g.read32(u32(node) + 4u));
    const std::uint64_t index = c.r[v0].d[0];
    li(c, v0, f32(1.0f));
    std::uint64_t mode = 0ull;
    std::uint32_t values[5] = {c.f[24], c.f[23], 0x3F800000u, 0x3F800000u, 0u};
    static constexpr std::uint32_t kBacks[6] = {0x001C3A54u, 0x001C3A74u, 0x001C3A94u,
                                                0x001C3AB4u, 0x001C3AD4u, 0x001C3AF4u};
    g.cycles(8);
    for (int i = 0; i < 6; ++i) {
        if (i > 0) g.cycles(2);
        if (node != 0ull) {
            target = g.read32(g.read32(u32(node) + 8u) + (i == 5 ? 12u : 16u));
            g.cycles(4);
            co_await g.invoke(target, kBacks[i], node);
            if (i < 5) {
                node = word(g.read32(u32(node) + 4u));
                values[i] = c.f[0];
                g.cycles(2);
            } else {
                mode = c.r[v0].d[0];
                g.cycles(1);
            }
        }
    }
    set32(c.r[v0], (u32(index) << 2) + u32(player));
    set32(c.r[a0], g.read32(c.r[v0].w[0] + 1312u));
    g.cycles(5);
    if (c.r[a0].d[0] != 0ull) {
        const std::uint32_t span = fp::ee::sub(c.fcr31, values[1], values[0]);
        c.f[0] = 0u;
        fpu_compare(c, fp::key(span) <= fp::key(c.f[0]));
        g.cycles(6);
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.f[12] = values[2];
            c.r[a1].d[0] = mode;
            c.f[13] = values[3];
            c.f[14] = values[0];
            c.f[15] = values[1];
            c.f[16] = values[4];
            g.cycles(7);
            co_await g.invoke(fn::scene_image_compute_scale_rates_001C0020, 0x001C3B40u);
            g.cycles(2);
            c.r[v0].d[0] = 0ull;
            g.cycles(12);
            co_return c.r[v0].d[0];
        }
        c.f[12] = values[2];
        c.r[a1].d[0] = mode;
        c.f[13] = values[3];
        g.cycles(4);
        co_await g.invoke(fn::image_set_scale_001C00C0, 0x001C3B58u);
    }
    g.cycles(1);
    c.r[v0].d[0] = 0ull;
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// FUN_001BDFE0: libera una lista enlazada de nodos de escena (siguiente en +0). Para cada nodo, si +16 tiene un objeto
// llama a su metodo +8 con a1 = 1 y pone +16 en 0. Recorre hasta seis nodos y desde el sexto se llama a si misma con
// (siguiente, 1); luego pone +0 en 0 y libera con operator_delete_00100400 cada nodo menos el primero, del ultimo al segundo. Al
// primero le pone +0 en 0 y lo libera solo si el std::int16_t de a1 es positivo. Devuelve a0.
Task scene_node_list_free_1bdfe0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t head = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    g.cycles(12);
    if (head != 0ull) {
        static constexpr std::uint32_t kReleaseBacks[6] = {0x001BE02Cu, 0x001BE058u, 0x001BE084u,
                                                           0x001BE0B0u, 0x001BE0DCu, 0x001BE108u};
        static constexpr std::uint32_t kFreeBacks[6] = {0u, 0x001BE154u, 0x001BE148u,
                                                        0x001BE13Cu, 0x001BE130u, 0x001BE124u};
        std::uint64_t nodes[6] = {head, 0ull, 0ull, 0ull, 0ull, 0ull};
        int depth = 0;
        for (;;) {
            const std::uint32_t n = u32(nodes[depth]);
            set32(c.r[a0], g.read32(n + 16u));
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 8u) + 8u);
                set32(c.r[a1], 1u);
                g.cycles(4);
                co_await g.invoke(target, kReleaseBacks[depth]);
            }
            g.write32(n + 16u, 0u);
            if (depth == 5) {
                set32(c.r[a0], g.read32(n));
                set32(c.r[a1], 1u);
                g.cycles(4);
                co_await g.invoke(fn::scene_node_list_free_001BDFE0, 0x001BE118u);
                break;
            }
            const std::uint64_t next = word(g.read32(n));
            g.cycles(4);
            if (next == 0ull) break;
            nodes[++depth] = next;
        }
        for (; depth >= 1; --depth) {
            g.cycles(3);
            g.write32(u32(nodes[depth]), 0u);
            co_await g.invoke(fn::operator_delete_00100400, kFreeBacks[depth], nodes[depth]);
        }
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(4);
        g.write32(u32(head), 0u);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001BE16Cu, head);
        }
    }
    c.r[v0].d[0] = head;
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_001C3D90: comando de escena 0x0A (mostrar imagen). El primer argumento (metodo +12) es el indice de la imagen; se
// salta el segundo y siguen un modo entero (metodo +12) y x, y (metodo +16, 0 si faltan). Si la imagen de +1312 + 4 *
// indice existe y ni x ni y valen -1 llama a image_set_position_001BFF50 con a1 = 0 y f12/f13 = x, y. Con modo distinto de 0 mira el
// tipo de +216 de la imagen: 1 o 2 usan el puntero de +248 del objeto de +160 del reproductor (+672), 0, 3 o 4 el de +28
// (+64), y otro tipo no hace nada; con modo 0 usa el puntero de +8 de lo que devuelve get_game_001363C0 (+672). En todos los
// casos llama a scene_image_compute_screen_rect_001C01E0 con la imagen y ese puntero (0 si es nulo). Devuelve 0.
Task scene_command_0A_show_image_001C3D90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t player = g.arg(0);
    std::uint64_t node = g.arg(1);
    std::uint32_t target = g.read32(g.read32(u32(node) + 8u) + 12u);
    g.cycles(14);
    co_await g.invoke(target, 0x001C3DC8u, node);
    node = word(g.read32(u32(node) + 4u));
    const std::uint64_t index = c.r[v0].d[0];
    std::uint64_t mode = 0ull;
    std::uint32_t x = 0u;
    std::uint32_t y = 0u;
    g.cycles(6);
    if (node != 0ull) {
        node = word(g.read32(u32(node) + 4u));
        g.cycles(1);
    }
    g.cycles(2);
    if (node != 0ull) {
        target = g.read32(g.read32(u32(node) + 8u) + 12u);
        g.cycles(4);
        co_await g.invoke(target, 0x001C3DFCu, node);
        node = word(g.read32(u32(node) + 4u));
        mode = c.r[v0].d[0];
        g.cycles(2);
    }
    g.cycles(2);
    if (node != 0ull) {
        target = g.read32(g.read32(u32(node) + 8u) + 16u);
        g.cycles(4);
        co_await g.invoke(target, 0x001C3E1Cu, node);
        node = word(g.read32(u32(node) + 4u));
        x = c.f[0];
        g.cycles(2);
    }
    g.cycles(2);
    if (node != 0ull) {
        target = g.read32(g.read32(u32(node) + 8u) + 16u);
        g.cycles(4);
        co_await g.invoke(target, 0x001C3E3Cu, node);
        y = c.f[0];
        g.cycles(1);
    }
    set32(c.r[v0], (u32(index) << 2) + u32(player));
    const std::uint32_t slot = c.r[v0].w[0] + 1312u;
    set32(c.r[a0], g.read32(slot));
    g.cycles(5);
    if (c.r[a0].d[0] != 0ull) {
        li(c, v0, f32(-1.0f));
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(c.f[0]) == fp::key(x));
        g.cycles(6);
        if ((c.fcr31 & kFpuCondition) == 0) {
            fpu_compare(c, fp::key(c.f[0]) == fp::key(y));
            g.cycles(3);
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[12] = x;
                c.r[a1].d[0] = 0ull;
                c.f[13] = y;
                g.cycles(4);
                co_await g.invoke(fn::image_set_position_001BFF50, 0x001C3E88u);
            }
        }
        g.cycles(2);
        if (mode != 0ull) {
            set32(c.r[a0], g.read32(slot));
            set32(c.r[v0], 2u);
            set32(c.r[v1], g.read32(c.r[a0].w[0] + 216u));
            g.cycles(5);
            bool wide = c.r[v1].d[0] == 2ull;
            if (!wide) {
                set32(c.r[v0], 1u);
                g.cycles(3);
                wide = c.r[v1].d[0] == 1ull;
            }
            if (!wide) {
                set32(c.r[v0], 4u);
                g.cycles(3);
                if (c.r[v1].d[0] != 4ull) {
                    set32(c.r[v0], 3u);
                    g.cycles(3);
                    if (c.r[v1].d[0] != 3ull) {
                        g.cycles(2);
                        if (c.r[v1].d[0] != 0ull) {
                            g.cycles(2);
                            c.r[v0].d[0] = 0ull;
                            g.cycles(9);
                            co_return c.r[v0].d[0];
                        }
                    }
                }
                set32(c.r[v0], g.read32(u32(player) + 160u));
                set32(c.r[a1], g.read32(c.r[v0].w[0] + 28u));
                g.cycles(4);
                if (c.r[a1].d[0] != 0ull) {
                    set32(c.r[a1], c.r[a1].w[0] + 64u);
                    g.cycles(1);
                }
                g.cycles(2);
                co_await g.invoke(fn::scene_image_compute_screen_rect_001C01E0, 0x001C3EF4u);
                g.cycles(3);
                c.r[v0].d[0] = 0ull;
                g.cycles(9);
                co_return c.r[v0].d[0];
            }
            set32(c.r[v0], g.read32(u32(player) + 160u));
            set32(c.r[a1], g.read32(c.r[v0].w[0] + 248u));
            g.cycles(4);
            if (c.r[a1].d[0] != 0ull) {
                set32(c.r[a1], c.r[a1].w[0] + 672u);
                g.cycles(1);
            }
            g.cycles(2);
            co_await g.invoke(fn::scene_image_compute_screen_rect_001C01E0, 0x001C3F18u);
            g.cycles(2);
        } else {
            g.cycles(2);
            co_await g.invoke(fn::get_game_001363C0, 0x001C3F28u);
            set32(c.r[a1], g.read32(c.r[v0].w[0] + juego::camara_principal));
            g.cycles(3);
            if (c.r[a1].d[0] != 0ull) {
                set32(c.r[a1], c.r[a1].w[0] + camara::gestor_tareas);
                g.cycles(1);
            }
            g.cycles(2);
            set32(c.r[a0], g.read32(slot));
            co_await g.invoke(fn::scene_image_compute_screen_rect_001C01E0, 0x001C3F40u);
        }
    }
    g.cycles(1);
    c.r[v0].d[0] = 0ull;
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// Lee un entero de 4 bytes en orden grande desde el cursor de lectura del guion (en cursor_addr), avanzandolo cada byte,
// y deja v0, v1, a0 y a1 como el codigo original antes de pedir el nodo de 16 bytes. Devuelve el entero leido.
static std::uint32_t scene_script_read_be32(Guest &g, Cpu &c, std::uint32_t cursor_addr) {
    set32(c.r[v1], g.read32(cursor_addr));
    set32(c.r[a0], 16u);
    g.write32(cursor_addr, c.r[v1].w[0] + 1u);
    set32(c.r[v0], g.read8(c.r[v1].w[0]) << 8);
    for (int i = 0; i < 3; ++i) {
        set32(c.r[a1], g.read32(cursor_addr));
        g.write32(cursor_addr, c.r[a1].w[0] + 1u);
        c.r[v1].d[0] = g.read8(c.r[a1].w[0]);
        if (i < 2) set32(c.r[v0], (c.r[v1].w[0] + c.r[v0].w[0]) << 8);
    }
    return c.r[v1].w[0] + c.r[v0].w[0];
}

// FUN_001D9090: lee un argumento del guion de escena. a0 apunta al cursor y a1 es el contexto. Segun el codigo de byte:
// 0xE1 llama a scene_script_read_command_001D8D50, 0xC2 a read_ratio_001D8E90, 0xC4 y 0xC1 leen un entero de 4 bytes y crean un nodo de 16 bytes
// (vtabla 0x004C0000 - 896 o - 992) con el entero en +12, y 0xC3 crea un nodo de 20 bytes (vtabla - 928) con el
// contexto en +16 y el valor de scene_script_intern_argument_string_001D92E0 en +12, y luego avanza el cursor hasta pasar el texto que mide
// libc_strlen_00127558. Cualquier otro codigo devuelve 0; si no, devuelve el nodo (o lo que devuelva la funcion llamada).
Task scene_script_read_argument_001D9090(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t cursor = u32(g.arg(0));
    const std::uint64_t context = g.arg(1);
    set32(c.r[v0], 225u);
    set32(c.r[a2], g.read32(cursor));
    set32(c.r[v1], c.r[a2].w[0] + 1u);
    g.write32(cursor, c.r[v1].w[0]);
    c.r[v1].d[0] = g.read8(c.r[a2].w[0]);
    g.cycles(13);
    if (c.r[v1].d[0] == 225ull) {
        g.cycles(2);
        co_await g.invoke(fn::scene_script_read_command_001D8D50, 0x001D92B8u);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    set32(c.r[v0], 196u);
    g.cycles(3);
    if (c.r[v1].d[0] == 196ull) {
        const std::uint32_t value = scene_script_read_be32(g, c, cursor);
        g.cycles(24);
        co_await g.invoke(fn::operator_new_00100590, 0x001D9274u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            li(c, v1, 0x004C0000u - 1040u);
            li(c, a0, 0x004C0000u - 896u);
            g.write32(c.r[v0].w[0] + 8u, c.r[v1].w[0]);
            g.write32(c.r[v0].w[0], 0u);
            set32(c.r[v1], 196u);
            g.write32(c.r[v0].w[0] + 4u, 0u);
            g.write32(c.r[v0].w[0] + 8u, c.r[a0].w[0]);
            g.write32(c.r[v0].w[0] + 12u, value);
            g.write32(c.r[v0].w[0], c.r[v1].w[0]);
            g.cycles(13);
        }
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    set32(c.r[v0], 195u);
    g.cycles(3);
    if (c.r[v1].d[0] == 195ull) {
        g.cycles(2);
        set32(c.r[a0], 20u);
        co_await g.invoke(fn::operator_new_00100590, 0x001D91B0u);
        g.cycles(2);
        const std::uint64_t made = c.r[v0].d[0];
        if (made != 0ull) {
            const std::uint32_t node = u32(made);
            set32(c.r[a1], g.read32(cursor));
            li(c, a0, 0x004C0000u - 1040u);
            li(c, v1, 0x004C0000u - 928u);
            set32(c.r[v0], 195u);
            g.write32(node + 8u, c.r[a0].w[0]);
            g.write32(node, 0u);
            g.write32(node + 4u, 0u);
            g.write32(node + 8u, c.r[v1].w[0]);
            g.write32(node + 16u, u32(context));
            g.write32(node, c.r[v0].w[0]);
            g.cycles(14);
            set32(c.r[a0], g.read32(node + 16u));
            co_await g.invoke(fn::scene_script_intern_argument_string_001D92E0, 0x001D91F0u);
            g.write32(node + 12u, c.r[v0].w[0]);
            g.cycles(1);
        }
        g.cycles(2);
        set32(c.r[a0], g.read32(cursor));
        co_await g.invoke(fn::libc_strlen_00127558, 0x001D91FCu);
        set32(c.r[v1], g.read32(cursor));
        set32(c.r[a0], c.r[v0].w[0] + 1u);
        c.r[v0].d[0] = made;
        set32(c.r[v1], c.r[v1].w[0] + c.r[a0].w[0]);
        g.cycles(6);
        g.write32(cursor, c.r[v1].w[0]);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    set32(c.r[v0], 194u);
    g.cycles(3);
    if (c.r[v1].d[0] == 194ull) {
        g.cycles(2);
        co_await g.invoke(fn::read_ratio_001D8E90, 0x001D91A0u);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    set32(c.r[v0], 193u);
    g.cycles(3);
    if (c.r[v1].d[0] != 193ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t value = scene_script_read_be32(g, c, cursor);
    g.cycles(24);
    co_await g.invoke(fn::operator_new_00100590, 0x001D915Cu);
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, v1, 0x004C0000u - 1040u);
    li(c, a0, 0x004C0000u - 992u);
    g.write32(c.r[v0].w[0] + 8u, c.r[v1].w[0]);
    g.write32(c.r[v0].w[0], 0u);
    set32(c.r[v1], 193u);
    g.write32(c.r[v0].w[0] + 4u, 0u);
    g.write32(c.r[v0].w[0] + 8u, c.r[a0].w[0]);
    g.write32(c.r[v0].w[0] + 12u, value);
    g.write32(c.r[v0].w[0], c.r[v1].w[0]);
    g.cycles(18);
    co_return c.r[v0].d[0];
}

// FUN_0016BC20: crea las capas de la pantalla de dialogo de a0. Toma el ancho y alto de pantalla (video_mode_screen_height_003526C0 y
// get_screen_width_512_float_003526F0, a entero) como rectangulo {0, 0, alto, ancho} en sp+64; crea un objeto de 928 bytes (camera_construct_0015E9E0 con
// el valor de gp-28672 y 16384) en +248 y le pasa el rectangulo (camera_view_create_frame_sprite_0015E640); crea en +256 un objeto de 496 bytes
// (layer_owner_construct_with_three_lists_0031A290, pointer_array_construct_with_capacity_00321E50, set_table_then_calls_0031C550, set_pointer_236_update_flag_0031A180) y lo engancha con pointer_array_insert_at_index_00321C40; rellena +104/+124/+128,
// borra +276/+278/+320, crea en +244 otro objeto de 496 bytes (construct_object_clear_fields_set_table_0013EF40, sprite_quad_construct_with_vertex_block_0014AD90, construct_array_001020B0) y termina
// con sprite_layers_set_depth_and_refresh_0015AA70(+244, 1).
Task dialogue_layers_create_16bc20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self64 = g.arg(0);
    const std::uint32_t self = u32(self64);
    const std::uint32_t frame = c.r[sp].w[0];
    g.cycles(7);
    co_await g.invoke(fn::video_mode_screen_height_003526C0, 0x0016BC3Cu);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    const std::uint32_t width = c.f[0];
    g.cycles(4);
    co_await g.invoke(fn::get_screen_width_512_float_003526F0, 0x0016BC4Cu);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    set32(c.r[a0], 928u);
    g.write32(frame + 76u, width);
    g.write32(frame + 64u, 0u);
    g.write32(frame + 68u, 0u);
    set32(c.r[v0], c.f[0]);
    g.cycles(8);
    g.write32(frame + 72u, c.r[v0].w[0]);
    co_await g.invoke(fn::operator_new_00100590, 0x0016BC6Cu);
    g.cycles(2);
    std::uint64_t made = c.r[v0].d[0];
    if (made != 0ull) {
        set32(c.r[a1], g.read32(c.r[gp].w[0] - gp_::puntero_contexto_grafico));
        c.r[a0].d[0] = made;
        g.cycles(4);
        set32(c.r[a2], 16384u);
        co_await g.invoke(fn::camera_construct_0015E9E0, 0x0016BC84u);
    }
    g.write32(self + tarea_de_escena::camara_adicional, u32(made));
    set32(c.r[a0], g.read32(self + tarea_de_escena::camara_adicional));
    g.cycles(4);
    set32(c.r[a1], frame + 64u);
    co_await g.invoke(fn::camera_view_create_frame_sprite_0015E640, 0x0016BC94u);
    set32(c.r[v0], g.read32(self + tarea_de_escena::camara_adicional));
    set32(c.r[a0], 496u);
    set32(c.r[v0], g.read32(c.r[v0].w[0] + 236u));
    g.write8(c.r[v0].w[0] + 324u, 0u);
    set32(c.r[v0], g.read32(self + tarea_de_escena::camara_adicional));
    g.cycles(7);
    g.write8(c.r[v0].w[0] + 228u, 0u);
    co_await g.invoke(fn::operator_new_00100590, 0x0016BCB0u);
    g.cycles(2);
    made = c.r[v0].d[0];
    if (made != 0ull) {
        const std::uint32_t obj = u32(made);
        set32(c.r[a1], 32u);
        c.r[a0].d[0] = made;
        set32(c.r[a2], 64u);
        g.cycles(5);
        c.r[a3].d[0] = c.r[a1].d[0];
        co_await g.invoke(fn::layer_owner_construct_with_three_lists_0031A290, 0x0016BD54u);
        const std::uint32_t inner = obj + 240u;
        set32(c.r[a1], 16u);
        set32(c.r[a0], inner + 4u);
        c.r[a2].d[0] = 0ull;
        g.cycles(6);
        g.write32(obj + 240u, c.r[a0].w[0]);
        co_await g.invoke(fn::pointer_array_construct_with_capacity_00321E50, 0x0016BD6Cu);
        g.cycles(2);
        set32(c.r[a0], inner + 32u);
        co_await g.invoke(fn::set_table_then_calls_0031C550, 0x0016BD74u);
        li(c, v0, 0x004C0000u);
        g.write32(inner + 240u, inner);
        set32(c.r[v0], c.r[v0].w[0] - 27056u);  // dato tv_camara_vista
        c.r[a0].d[0] = made;
        g.write32(obj + 144u, c.r[v0].w[0]);
        g.cycles(7);
        set32(c.r[a1], obj + 272u);
        co_await g.invoke(fn::set_pointer_236_update_flag_0031A180, 0x0016BD90u);
        g.cycles(2);
        g.write32(self + tarea_de_escena::capa_adicional, obj);
        co_await g.loop(0x0016BCBCu);
    } else {
        g.write32(self + tarea_de_escena::capa_adicional, 0u);
        g.cycles(1);
    }
    set32(c.r[v0], g.read32(self + tarea_de_escena::camara_adicional));
    set32(c.r[a0], g.read32(c.r[v0].w[0] + 560u));
    set32(c.r[a2], g.read32(c.r[a0].w[0] + 16u));
    g.cycles(5);
    set32(c.r[a1], g.read32(self + tarea_de_escena::capa_adicional));
    co_await g.invoke(fn::pointer_array_insert_at_index_00321C40, 0x0016BCD0u);
    g.cycles(2);
    co_await g.invoke(fn::dialogue_layers_create_cameras_and_sprites_0015B7D0, 0x0016BCD8u, self64);
    g.cycles(2);
    co_await g.invoke(fn::scene_clear_fields_112_to_180_001B5680, 0x0016BCE0u, word(self + tarea_de_escena::escena));
    g.write32(self + 128u, g.read32(self + tarea_de_escena::par_de_texturas));
    set32(c.r[v0], g.read32(self + tarea_de_escena::camara_escena) + 784u);
    g.write32(self + 124u, c.r[v0].w[0]);
    set32(c.r[v0], g.read32(self + tarea_de_escena::capa_segunda));
    g.cycles(8);
    g.write32(self + 104u, c.r[v0].w[0]);
    co_await g.invoke(fn::get_game_001363C0, 0x0016BD00u);
    set32(c.r[a0], g.read32(c.r[v0].w[0] + juego::camara_principal));
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::camera_view_toggle_sprite_parts_0015E850, 0x0016BD0Cu);
    g.write16(self + 320u, 0u);
    set32(c.r[a0], 496u);
    g.write16(self + 278u, 0u);
    g.cycles(5);
    g.write16(self + tarea_de_escena::paso_actual, 0u);
    co_await g.invoke(fn::operator_new_00100590, 0x0016BD20u);
    g.cycles(2);
    made = c.r[v0].d[0];
    if (made != 0ull) {
        const std::uint32_t obj = u32(made);
        set32(c.r[a0], obj + 464u);
        g.cycles(4);
        g.write32(obj + 12u, c.r[a0].w[0]);
        co_await g.invoke(fn::construct_object_clear_fields_set_table_0013EF40, 0x0016BDA8u);
        c.r[a0].d[0] = made;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::sprite_quad_construct_with_vertex_block_0014AD90, 0x0016BDB4u);
        li(c, v0, 0x004C0000u - 20096u);
        li(c, t3, 0x004C0000u - 19980u);
        li(c, t1, 0x004C0000u - 20048u);
        li(c, v1, 0x004C0000u - 20028u);
        li(c, a1, 0x00320000u + 32080u);
        li(c, a2, 0x00320000u + 31984u);
        g.write32(obj + 8u, c.r[v0].w[0]);
        set32(c.r[t2], g.read32(obj + 12u));
        set32(c.r[a0], obj + 272u);
        set32(c.r[a3], 96u);
        set32(c.r[t0], 2u);
        g.write32(c.r[t2].w[0] + 16u, c.r[t3].w[0]);
        g.write32(obj + 168u, c.r[t1].w[0]);
        g.write32(obj + 172u, c.r[v1].w[0]);
        set32(c.r[v1], g.read32(obj + 12u));
        set32(c.r[v0], obj + 464u - c.r[v1].w[0]);
        g.cycles(25);
        g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
        co_await g.invoke(fn::construct_array_001020B0, 0x0016BE18u);
        g.cycles(2);
        g.write32(self + tarea_de_escena::sprite_capas, obj);
        co_await g.loop(0x0016BD2Cu);
    } else {
        g.write32(self + tarea_de_escena::sprite_capas, 0u);
        g.cycles(1);
    }
    set32(c.r[a0], g.read32(self + tarea_de_escena::sprite_capas));
    g.cycles(3);
    set32(c.r[a1], 1u);
    co_await g.invoke(fn::sprite_layers_set_depth_and_refresh_0015AA70, 0x0016BD38u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// lote l140.

struct SlotsDialogoParams {
    std::uint32_t primera_llamada;
    std::uint32_t retorno_primera;
    std::uint32_t retorno_tabla;
    std::uint32_t direccion_bucle;
};

// Cuerpo comun de dialogue_shared_slots_run_variant_a_001436F0, dialogue_shared_slots_run_variant_b_001437A0 y dialogue_shared_slots_run_variant_c_00143850: a0 = objeto. Llama a la primera funcion; si el byte en
// objeto+464 no es 0, para cada indice menor que el 16 bits en objeto+472 pone en 0 el byte en
// (palabra en objeto+484)+48*indice y llama por tabla:
// (palabra en (palabra en (palabra en objeto+480)+384*indice+12)+16)+28 con a1 = 1.
Task slots_dialogo_comun(Guest &g, SlotsDialogoParams p) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(8);
    { co_await g.invoke(p.primera_llamada, p.retorno_primera); }
    c.r[v1].d[0] = g.read8(u32(objeto) + 464u);
    g.cycles(3);
    if (c.r[v1].d[0] != 0ull) {
        c.r[v1].d[0] = g.read16(u32(objeto) + 472u);
        const bool hay_ranuras = 0ll < c.r[v1].sd[0];
        g.cycles(4);
        std::int32_t indice = 0;
        if (hay_ranuras) {
            std::uint32_t desplaz_bytes = 0;
            std::uint32_t desplaz_tabla = 0;
            g.cycles(2);
            bool repetir;
            do {
                li(c, v0, g.read32(u32(objeto) + 484u));
                li(c, v0, c.r[v0].w[0] + desplaz_bytes);
                g.write8(c.r[v0].w[0], u8(0u));
                li(c, v0, g.read32(u32(objeto) + 480u));
                li(c, v0, c.r[v0].w[0] + desplaz_tabla);
                li(c, a0, g.read32(c.r[v0].w[0] + 12u));
                std::uint32_t destino = g.read32(c.r[a0].w[0] + 16u);
                destino = g.read32(destino + 28u);
                g.cycles(10);
                { li(c, a1, 1u); co_await g.invoke(destino, p.retorno_tabla); }
                c.r[v1].d[0] = g.read16(u32(objeto) + 472u);
                indice = indice + 1;
                desplaz_bytes = desplaz_bytes + 48u;
                c.r[v1].d[0] = indice < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(6);
                repetir = c.r[v1].d[0] != 0ull;
                desplaz_tabla = desplaz_tabla + 384u;
                if (repetir) { co_await g.loop(p.direccion_bucle); }
            } while (repetir);
            g.cycles(1);
        }
    }
    g.cycles(7);
    { co_return c.r[v0].d[0]; }
}

// dialogue_shared_slots_run_variant_a_001436F0: usa slots_dialogo_comun con primera llamada clear_text_buffer_rectangle_00153160.
Task dialogue_shared_slots_run_variant_a_001436F0(Guest &g) {
    return slots_dialogo_comun(g, {0x00153160u, 0x00143710u, 0x0014375Cu, 0x00143734u});
}

// dialogue_shared_slots_run_variant_b_001437A0: usa slots_dialogo_comun con primera llamada sprite_call_method_124_int_coords_00153120.
Task dialogue_shared_slots_run_variant_b_001437A0(Guest &g) {
    return slots_dialogo_comun(g, {0x00153120u, 0x001437C0u, 0x0014380Cu, 0x001437E4u});
}

// dialogue_shared_slots_run_variant_c_00143850: usa slots_dialogo_comun con primera llamada clear_text_pixel_buffer_001530B0.
Task dialogue_shared_slots_run_variant_c_00143850(Guest &g) {
    return slots_dialogo_comun(g, {0x001530B0u, 0x00143870u, 0x001438BCu, 0x00143894u});
}

// dialogue_sprite_write_field176_0015BD00 / dialogue_sprite_write_field172_0015BDE0: a0 = objeto, a1 = puntero a una palabra. Escribe esa palabra en (palabra en objeto+96)+N
// (N = 176 la primera, 172 la segunda) y llama por tabla (palabra en (palabra en objeto+96)+8 -> +36). Para i = 0..3
// llama sprite_get_rotated_entry_width_scaled_0014A570 y sprite_get_rotated_entry_height_scaled_0014A4D0 con a1 = i y guarda los resultados convertidos a entero como 16 bits en sp+64+4*i
// y sp+66+4*i. Escribe en sp+88 y sp+92 las palabras de objeto+36 y objeto+32 con el signo invertido y llama por tabla
// (palabra en objeto+80 -> +12) con a1 = sp+64, a2 = sp+92, a3 = sp+88.
struct Dialogo15BD00Params {
    std::uint32_t desplazamiento;
    std::uint32_t retorno_tabla_1;
    std::uint32_t retorno_a570;
    std::uint32_t retorno_a4d0;
    std::uint32_t retorno_tabla_2;
    std::uint32_t direccion_bucle;
};

static Task dialogo_15BD00_comun(Guest &g, Dialogo15BD00Params p) {
    Cpu &c = *g.c;
    std::uint32_t temp9 = c.r[t9].w[0];
    c.f[0] = g.read32(c.r[a1].w[0]);
    li(c, v0, g.read32(c.r[a0].w[0] + 96u));
    const std::uint64_t objeto = c.r[a0].d[0];
    g.write32(c.r[v0].w[0] + p.desplazamiento, c.f[0]);
    li(c, a0, g.read32(c.r[a0].w[0] + 96u));
    temp9 = g.read32(c.r[a0].w[0] + 8u);
    temp9 = g.read32(temp9 + 36u);
    g.cycles(14);
    { const std::uint32_t t = temp9; co_await g.invoke(t, p.retorno_tabla_1); }
    std::uint64_t indice = 0ull;
    std::uint32_t destino = c.r[sp].w[0] + 64u;
    g.cycles(2);
    bool repetir;
    do {
        li(c, a0, g.read32(u32(objeto) + 96u));
        g.cycles(3);
        { c.r[a1].d[0] = indice & 65535ull; co_await g.invoke(fn::sprite_get_rotated_entry_width_scaled_0014A570, p.retorno_a570); }
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v0, c.f[0]);
        g.write16(destino, u16(c.r[v0].w[0]));
        li(c, a0, g.read32(u32(objeto) + 96u));
        g.cycles(7);
        { c.r[a1].d[0] = indice & 65535ull; co_await g.invoke(fn::sprite_get_rotated_entry_height_scaled_0014A4D0, p.retorno_a4d0); }
        c.f[0] = fp::cvt_w_s(c.f[0]);
        indice = word(u32(indice) + 1u);
        c.r[v0].d[0] = i64(indice) < 4ll ? 1ull : 0ull;
        li(c, v1, c.f[0]);
        g.write16(destino + 2u, u16(c.r[v1].w[0]));
        g.cycles(8);
        repetir = c.r[v0].d[0] != 0ull;
        destino = destino + 4u;
        if (repetir) { co_await g.loop(p.direccion_bucle); }
    } while (repetir);
    c.f[0] = g.read32(u32(objeto) + 36u);
    c.r[a0].d[0] = objeto;
    li(c, a1, c.r[sp].w[0] + 64u);
    li(c, a2, c.r[sp].w[0] + 92u);
    c.f[0] = c.f[0] ^ fp::kSign;
    g.write32(c.r[sp].w[0] + 88u, c.f[0]);
    c.f[0] = g.read32(u32(objeto) + 32u);
    c.f[0] = c.f[0] ^ fp::kSign;
    g.write32(c.r[sp].w[0] + 92u, c.f[0]);
    temp9 = g.read32(u32(objeto) + 80u);
    temp9 = g.read32(temp9 + 12u);
    g.cycles(13);
    { const std::uint32_t t = temp9; li(c, a3, c.r[sp].w[0] + 88u); co_await g.invoke(t, p.retorno_tabla_2); }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

Task dialogue_sprite_write_field176_0015BD00(Guest &g) {
    return dialogo_15BD00_comun(g, Dialogo15BD00Params{
        176u, 0x0015BD38u, 0x0015BD4Cu, 0x0015BD68u, 0x0015BDBCu, 0x0015BD40u});
}

// dialogue_sprite_write_field172_0015BDE0: igual que dialogue_sprite_write_field176_0015BD00 pero escribe la palabra en (palabra en objeto+96)+172.
Task dialogue_sprite_write_field172_0015BDE0(Guest &g) {
    return dialogo_15BD00_comun(g, Dialogo15BD00Params{
        172u, 0x0015BE18u, 0x0015BE2Cu, 0x0015BE48u, 0x0015BE9Cu, 0x0015BE20u});
}

// call_members_method176_00189540: dos iteraciones; en cada una lee palabra en puntero+184, luego tabla en +768 y funcion en +176 y la
// llama.
Task call_members_method176_00189540(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino;
    std::uint32_t puntero = c.r[a0].w[0];
    std::int32_t indice = 0;
    g.cycles(6);
    bool repetir;
    do {
        li(c, a0, g.read32(puntero + 184u));
        destino = g.read32(c.r[a0].w[0] + 768u);
        destino = g.read32(destino + 176u);
        g.cycles(5);
        co_await g.invoke(destino, 0x0018956Cu);
        indice = indice + 1;
        c.r[v1].d[0] = indice < 2 ? 1ull : 0ull;
        g.cycles(4);
        repetir = c.r[v1].d[0] != 0ull;
        puntero = puntero + 4u;
        if (repetir) { co_await g.loop(0x00189558u); }
    } while (repetir);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// call_members_method156_00189B30: a0 = objeto. Para 2 punteros consecutivos desde objeto+176: escribe 0 en +176, y si la palabra en +184
// no es 0 llama por tabla (palabra en puntero+768 -> +156) con a1 = 1; despues escribe 0 en +184.
Task call_members_method156_00189B30(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t temp9 = c.r[t9].w[0];
    std::uint64_t indice = 0ull;
    std::uint64_t cursor = c.r[a0].d[0];
    g.cycles(6);
    bool repetir;
    do {
        g.write32(u32(cursor) + 176u, 0u);
        li(c, a0, g.read32(u32(cursor) + 184u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            temp9 = g.read32(c.r[a0].w[0] + 768u);
            temp9 = g.read32(temp9 + 156u);
            g.cycles(4);
            { const std::uint32_t t = temp9; li(c, a1, 1u); co_await g.invoke(t, 0x00189B68u); }
        }
        indice = word(u32(indice) + 1u);
        g.write32(u32(cursor) + 184u, 0u);
        c.r[v1].d[0] = i64(indice) < 2ll ? 1ull : 0ull;
        g.cycles(5);
        repetir = c.r[v1].d[0] != 0ull;
        cursor = word(u32(cursor) + 4u);
        if (repetir) { co_await g.loop(0x00189B48u); }
    } while (repetir);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// dialogue_window_call_method172_both_slots_00189590: a0 = objeto. Para 2 ranuras (avanzando 4 bytes en objeto) llama get_game_001363C0, usa a1 = palabra en
// resultado+8 (mas 672 si no es 0) y llama por tabla: (palabra en (palabra en objeto+184)+768)+172.
Task dialogue_window_call_method172_both_slots_00189590(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[a0].d[0];
    std::int32_t indice = 0;
    g.cycles(6);
    bool repetir;
    do {
        g.cycles(2);
        { co_await g.invoke(fn::get_game_001363C0, 0x001895B0u); }
        li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
            g.cycles(1);
        }
        li(c, a0, g.read32(u32(objeto) + 184u));
        std::uint32_t destino = g.read32(c.r[a0].w[0] + 768u);
        destino = g.read32(destino + 172u);
        g.cycles(5);
        { co_await g.invoke(destino, 0x001895D4u); }
        indice = indice + 1;
        c.r[v1].d[0] = indice < 2 ? 1ull : 0ull;
        g.cycles(4);
        repetir = c.r[v1].d[0] != 0ull;
        objeto = word(u32(objeto) + 4u);
        if (repetir) { co_await g.loop(0x001895A8u); }
    } while (repetir);
    g.cycles(5);
    { co_return c.r[v0].d[0]; }
}

// dialogue_window_check_both_slots_loaded_001894D0: a0 = objeto. Para 2 ranuras (indice 0 y 1, avanzando 4 bytes en objeto) llama task_finish_state_after_2_frames_0013EE30 con la
// palabra en (palabra en objeto+184)+28; si el resultado no es 1 pone el indicador en 0.
// Retorna el indicador (empieza en 1).
Task dialogue_window_check_both_slots_loaded_001894D0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[a0].d[0];
    std::uint64_t todos_uno = 1;
    std::int32_t indice = 0;
    g.cycles(8);
    bool repetir;
    do {
        li(c, v0, g.read32(u32(objeto) + 184u));
        g.cycles(3);
        { li(c, a0, g.read32(c.r[v0].w[0] + 28u)); co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x001894FCu); }
        c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
        c.r[v0].d[0] = c.r[v0].d[0] < 1ull ? 1ull : 0ull;
        g.cycles(4);
        if (c.r[v0].d[0] == 0ull) {
            todos_uno = 0;
            g.cycles(1);
        }
        indice = indice + 1;
        c.r[v0].d[0] = indice < 2 ? 1ull : 0ull;
        g.cycles(4);
        repetir = c.r[v0].d[0] != 0ull;
        objeto = word(u32(objeto) + 4u);
        if (repetir) { co_await g.loop(0x001894F0u); }
    } while (repetir);
    c.r[v0].d[0] = todos_uno;
    g.cycles(7);
    { co_return c.r[v0].d[0]; }
}

// dialogue_window_check_both_slots_method132_00189450: a0 = objeto. Recorre 2 punteros consecutivos (objeto+184 y +188 si avanza); por cada uno llama por
// tabla (palabra en puntero+184 -> +24 -> +132) con a0 = (palabra en puntero+184)+16. Si el byte devuelto (v0 & 255) es 0 el resultado
// pasa a 0. Retorna el resultado (inicialmente 1).
Task dialogue_window_check_both_slots_method132_00189450(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t temp9 = c.r[t9].w[0];
    std::uint64_t resultado = 1ull;
    std::uint64_t indice = 0ull;
    std::uint64_t cursor = c.r[a0].d[0];
    g.cycles(8);
    bool repetir;
    do {
        li(c, v0, g.read32(u32(cursor) + 184u));
        temp9 = g.read32(c.r[v0].w[0] + 24u);
        temp9 = g.read32(temp9 + 132u);
        g.cycles(5);
        { const std::uint32_t t = temp9; li(c, a0, c.r[v0].w[0] + 16u); co_await g.invoke(t, 0x00189484u); }
        c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
        g.cycles(3);
        if (c.r[v0].d[0] == 0ull) {
            resultado = 0ull;
            g.cycles(2);
        }
        indice = word(u32(indice) + 1u);
        c.r[v0].d[0] = i64(indice) < 2ll ? 1ull : 0ull;
        g.cycles(4);
        repetir = c.r[v0].d[0] != 0ull;
        cursor = word(u32(cursor) + 4u);
        if (repetir) { co_await g.loop(0x00189470u); }
    } while (repetir);
    c.r[v0].d[0] = resultado;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// dialogue_window_flush_both_text_slots_001897E0: a0 = objeto. Para 2 ranuras (avanzando 4 bytes en objeto): llama set_short_at_604_to_6000_00140900 con la palabra en
// objeto+184;
// mientras el bit 0 del byte en (palabra en objeto+184)+504 sea 0 llama por tabla (palabra en (esa palabra)+768)+184;
// luego llama text_get_float_at_632_00142370 y guarda f0 en objeto+192.
Task dialogue_window_flush_both_text_slots_001897E0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[a0].d[0];
    std::int32_t indice = 0;
    g.cycles(6);
    bool repetir;
    do {
        g.cycles(2);
        { li(c, a0, g.read32(u32(objeto) + 184u)); co_await g.invoke(fn::set_short_at_604_to_6000_00140900, 0x00189800u); }
        li(c, a0, g.read32(u32(objeto) + 184u));
        g.cycles(1);
        for (;;) {
            c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 504u);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
            g.cycles(5);
            if (c.r[v0].d[0] != 0ull) break;
            std::uint32_t destino = g.read32(c.r[a0].w[0] + 768u);
            destino = g.read32(destino + 184u);
            g.cycles(4);
            { co_await g.invoke(destino, 0x00189828u); }
            g.cycles(2);
            li(c, a0, g.read32(u32(objeto) + 184u));
            co_await g.loop(0x00189804u);
        }
        g.cycles(2);
        { co_await g.invoke(fn::text_get_float_at_632_00142370, 0x00189838u); }
        indice = indice + 1;
        g.write32(u32(objeto) + 192u, c.f[0]);
        c.r[v1].d[0] = indice < 2 ? 1ull : 0ull;
        g.cycles(5);
        repetir = c.r[v1].d[0] != 0ull;
        objeto = word(u32(objeto) + 4u);
        if (repetir) { co_await g.loop(0x001897F8u); }
    } while (repetir);
    g.cycles(5);
    { co_return c.r[v0].d[0]; }
}

// scene_sound_effect_stop_by_id_001BA540: busca entre 8 entradas de paso 12 (palabra en a2+740 igual a a1) y llama a stop_entry_001CC730 con a2=250.
Task scene_sound_effect_stop_by_id_001BA540(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t ranura;
    li(c, a3, g.read32(c.r[a0].w[0] + 728u));
    g.cycles(6);
    if (c.r[a3].d[0] != 0ull) {
        c.r[t0].d[0] = 0ull;
        c.r[a2].d[0] = c.r[a0].d[0];
        g.cycles(2);
        for (;;) {
            li(c, v1, g.read32(c.r[a2].w[0] + 740u));
            g.cycles(3);
            if (c.r[v1].d[0] == c.r[a1].d[0]) {
                li(c, v0, c.r[t0].w[0] << 1);
                li(c, a2, 250u);
                li(c, v0, c.r[v0].w[0] + c.r[t0].w[0]);
                li(c, v0, c.r[v0].w[0] << 2);
                li(c, v0, c.r[v0].w[0] + c.r[a0].w[0]);
                li(c, a1, g.read32(c.r[v0].w[0] + 732u));
                c.r[a0].d[0] = c.r[a3].d[0];
                g.cycles(9);
                ranura = c.r[v0].w[0] + 732u;
                co_await g.invoke(fn::stop_entry_001CC730, 0x001BA590u);
                li(c, v1, 0u - 1u);
                g.cycles(3);
                g.write32(ranura, c.r[v1].w[0]);
            } else {
                li(c, t0, c.r[t0].w[0] + 1u);
                c.r[v1].d[0] = c.r[t0].sd[0] < 8ll ? 1ull : 0ull;
                g.cycles(4);
                const bool sigue = c.r[v1].d[0] != 0ull;
                li(c, a2, c.r[a2].w[0] + 12u);
                if (sigue) { co_await g.loop(0x001BA560u); continue; }
                g.cycles(1);
            }
            break;
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// dialogue_window_free_owned_buffers_00140BF0: libera con operator_delete_00100400 los punteros en objeto+508 (bufer_propio), +608 y cuatro en objeto+792..804.
Task dialogue_window_free_owned_buffers_00140BF0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t objeto = c.r[a0].w[0];
    li(c, a0, g.read32(objeto + ventana_dialogo_buferes::bufer_propio));
    g.cycles(9);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_00100400, 0x00140C1Cu);
    }
    g.write32(objeto + ventana_dialogo_buferes::bufer_propio, 0u);
    g.cycles(3);
    li(c, a0, g.read32(objeto + ventana_dialogo_buferes::bufer_secundario));
    co_await g.invoke(fn::operator_delete_00100400, 0x00140C28u);
    g.write32(objeto + ventana_dialogo_buferes::bufer_secundario, 0u);
    std::uint32_t puntero = objeto;
    std::int32_t indice = 0;
    g.cycles(3);
    bool repetir;
    do {
        g.cycles(2);
        li(c, a0, g.read32(puntero + 792u));
        co_await g.invoke(fn::operator_delete_00100400, 0x00140C3Cu);
        indice = indice + 1;
        g.write32(puntero + 792u, 0u);
        c.r[v1].d[0] = indice < 4 ? 1ull : 0ull;
        g.cycles(5);
        repetir = c.r[v1].d[0] != 0ull;
        puntero = puntero + 4u;
        if (repetir) { co_await g.loop(0x00140C34u); }
    } while (repetir);
    g.write32(objeto + 516u, 0u);
    g.write32(objeto + 520u, 0u);
    g.write32(objeto + 524u, 0u);
    g.write32(objeto + 528u, 0u);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// dialogue_sprite_translate_vertices_0015CC50: a0 = objeto, a1 y a2 = punteros a dos palabras (suma en x e y). Lee la palabra en gp-32556 (cantidad);
// si es mayor que 0 recorre i = 0..cantidad-1: con la tabla en (palabra en objeto+96)+188 suma la palabra de a1 a la
// palabra en entrada(i*8)+0 y la de a2 a la palabra en entrada(i*8)+4. Despues llama por tabla (palabra en
// (palabra en objeto+96)+8 -> +36) con a0 = palabra en objeto+96.
Task dialogue_sprite_translate_vertices_0015CC50(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t asm_tmp;
    std::uint32_t temp9 = c.r[t9].w[0];
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::cantidad_vertices_sprite_dialogo));
    asm_tmp = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    g.cycles(6);
    c.r[a3].d[0] = 0ull;
    if (asm_tmp != 0ull) {
        const std::uint32_t suma_x = g.read32(c.r[a1].w[0]);
        const std::uint32_t suma_y = g.read32(c.r[a2].w[0]);
        g.cycles(2);
        bool repetir;
        do {
            li(c, v0, g.read32(c.r[a0].w[0] + 96u));
            c.r[v1].d[0] = c.r[a3].d[0] & 65535ull;
            li(c, v1, c.r[v1].w[0] << 3);
            li(c, a3, c.r[a3].w[0] + 1u);
            li(c, v0, g.read32(c.r[v0].w[0] + 188u));
            li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
            c.f[0] = g.read32(c.r[v0].w[0]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], suma_x);
            g.write32(c.r[v0].w[0], c.f[0]);
            li(c, v0, g.read32(c.r[a0].w[0] + 96u));
            li(c, v0, g.read32(c.r[v0].w[0] + 188u));
            li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
            c.f[0] = g.read32(c.r[v0].w[0] + 4u);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], suma_y);
            g.write32(c.r[v0].w[0] + 4u, c.f[0]);
            li(c, v0, g.read32(c.r[gp].w[0] - gp_::cantidad_vertices_sprite_dialogo));
            c.r[v0].d[0] = c.r[a3].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(19);
            repetir = c.r[v0].d[0] != 0ull;
            if (repetir) { co_await g.loop(0x0015CC70u); }
        } while (repetir);
        g.cycles(1);
    }
    li(c, a0, g.read32(c.r[a0].w[0] + 96u));
    temp9 = g.read32(c.r[a0].w[0] + 8u);
    temp9 = g.read32(temp9 + 36u);
    g.cycles(5);
    { const std::uint32_t t = temp9; co_await g.invoke(t, 0x0015CCD4u); }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// dialogue_glyphs_refresh_active_entries_00143210: a0 = objeto. Llama sprite_update_alpha_rect_and_color_0014BBD0; si el byte en objeto+464 (glifos_creados) no
// es 0 y el 16 bits en objeto+472 (cantidad_glifos) es mayor que 0, recorre i = 0..cuenta-1 (desplazamiento de 48 bytes por entrada en la tabla de la palabra
// en objeto+484 (entradas_glifos)): si el
// byte de la entrada no es 0 llama dialogue_glyph_set_position_and_quad_001433B0 con a0 = objeto y a1 = i & 65535.
Task dialogue_glyphs_refresh_active_entries_00143210(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t asm_tmp;
    const std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(7);
    { co_await g.invoke(fn::sprite_update_alpha_rect_and_color_0014BBD0, 0x0014322Cu); }
    c.r[v1].d[0] = g.read8(u32(objeto) + glifos_dialogo_posicion::glifos_creados);
    g.cycles(3);
    if (c.r[v1].d[0] != 0ull) {
        std::uint64_t indice = 0ull;
        std::uint64_t desplazamiento;
        c.r[v1].d[0] = g.read16(u32(objeto) + glifos_dialogo_posicion::cantidad_glifos);
        asm_tmp = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
        g.cycles(4);
        if (asm_tmp != 0ull) {
            desplazamiento = 0ull;
            g.cycles(1);
            bool repetir;
            do {
                li(c, v1, g.read32(u32(objeto) + glifos_dialogo_posicion::entradas_glifos));
                li(c, v1, c.r[v1].w[0] + u32(desplazamiento));
                c.r[v1].d[0] = g.read8(c.r[v1].w[0]);
                g.cycles(5);
                if (c.r[v1].d[0] != 0ull) {
                    c.r[a1].d[0] = indice & 65535ull;
                    g.cycles(3);
                    { c.r[a0].d[0] = objeto; co_await g.invoke(fn::dialogue_glyph_set_position_and_quad_001433B0, 0x0014328Cu); }
                    g.cycles(2);
                    { co_await g.loop(0x00143260u); }
                }
                c.r[v1].d[0] = g.read16(u32(objeto) + glifos_dialogo_posicion::cantidad_glifos);
                indice = word(u32(indice) + 1u);
                c.r[v1].d[0] = i64(indice) < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(5);
                repetir = c.r[v1].d[0] != 0ull;
                desplazamiento = word(u32(desplazamiento) + 48u);
                if (repetir) { co_await g.loop(0x0014324Cu); }
            } while (repetir);
            g.cycles(1);
        }
        g.cycles(2);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// op_vec3_pair_to_rotation_quaternion_00144DA0: a0 = destino (objeto), a1 y a2 = punteros a los vectores que se pasan a las llamadas.
// Llama vec3_cross_00323CF0 con a0 = sp+64 y guarda v0 (128 bits) en sp+80; llama vec3_dot_00323DD0 con a0 = a1, a1 =
// a2.
// Con el resultado f0 calcula sqrt((1.0 + f0) * 2.0) y escribe en objeto+0, +4, +8 las palabras de sp+80, +84, +88
// divididas por ese valor, y en objeto+12 el valor dividido por 2.0. Retorna v0 de la primera llamada.
Task op_vec3_pair_to_rotation_quaternion_00144DA0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t vector_1 = c.r[a1].d[0];
    const std::uint64_t vector_2 = c.r[a2].d[0];
    g.cycles(10);
    { li(c, a0, c.r[sp].w[0] + 64u); co_await g.invoke(fn::vec3_cross_00323CF0, 0x00144DC8u); }
    ld128(align16(c.r[sp].w[0] + 64u), c.r[v0]);
    c.r[a0].d[0] = vector_1;
    c.r[a1].d[0] = vector_2;
    g.cycles(5);
    { st128(align16(c.r[sp].w[0] + 80u), c.r[v0]); co_await g.invoke(fn::vec3_dot_00323DD0, 0x00144DDCu); }
    c.r[v1].sd[0] = i32(f32(1.0f));
    c.r[a0].sd[0] = i32(f32(2.0f));
    const std::uint32_t uno = c.r[v1].w[0];
    const std::uint32_t dos = c.r[a0].w[0];
    c.f[0] = fp::ee::add(c.fcr31, uno, c.f[0]);
    c.f[0] = fp::ee::mul(c.fcr31, dos, c.f[0]);
    c.f[0] = fp::ee::sqrt(c.fcr31, c.f[0]);
    std::uint32_t comp_z = g.read32(c.r[sp].w[0] + 88u);
    std::uint32_t comp_y = g.read32(c.r[sp].w[0] + 84u);
    std::uint32_t comp_x = g.read32(c.r[sp].w[0] + 80u);
    comp_z = fp::ee::div(c.fcr31, comp_z, c.f[0]);
    comp_x = fp::ee::div(c.fcr31, comp_x, c.f[0]);
    comp_y = fp::ee::div(c.fcr31, comp_y, c.f[0]);
    g.write32(u32(objeto), comp_x);
    g.write32(u32(objeto) + 4u, comp_y);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], dos);
    g.write32(u32(objeto) + 8u, comp_z);
    g.write32(u32(objeto) + 12u, c.f[0]);
    g.cycles(25);
    co_return c.r[v0].d[0];
}

// scene_linked_list_destroy_001BE1A0: recorre la lista enlazada en objeto+20 (siguiente en +4) llamando a la funcion de la tabla de +8 con
// a1=1; luego, si arg1 (16 bits con signo) > 0, libera con operator_delete_00100400.
Task scene_linked_list_destroy_001BE1A0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino;
    std::uint64_t proximo = c.r[s0].d[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    g.cycles(8);
    if (objeto != 0ull) {
        c.r[v0].sd[0] = i32(0x004C0000u);
        li(c, v0, c.r[v0].w[0] - 2496u);  // dato tv_lista_enlazada_escena
        g.write32(u32(objeto) + lista_enlazada_escena::tabla_virtual, c.r[v0].w[0]);
        li(c, a0, g.read32(u32(objeto) + lista_enlazada_escena::primer_nodo));
        g.cycles(6);
        if (c.r[a0].d[0] != 0ull) {
            bool repetir;
            do {
                g.cycles(2);
                const bool vacio = c.r[a0].d[0] == 0ull;
                proximo = word(g.read32(c.r[a0].w[0] + 4u));
                if (!vacio) {
                    destino = g.read32(c.r[a0].w[0] + 8u);
                    destino = g.read32(destino + 8u);
                    g.cycles(4);
                    li(c, a1, 1u);
                    co_await g.invoke(destino, 0x001BE1F0u);
                }
                g.cycles(2);
                repetir = proximo != 0ull;
                c.r[a0].d[0] = proximo;
                if (repetir) { co_await g.loop(0x001BE1D8u); }
            } while (repetir);
        }
        g.cycles(2);
        if (objeto != 0ull) {
            c.r[v0].sd[0] = i32(0x004C0000u);
            li(c, v0, c.r[v0].w[0] - 1040u);  // dato tv_comando_guion_base
            g.write32(u32(objeto) + lista_enlazada_escena::tabla_virtual, c.r[v0].w[0]);
            g.cycles(3);
        }
        c.r[v0].d[0] = arg1 << 48;
        c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 48);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = objeto;
            co_await g.invoke(fn::operator_delete_00100400, 0x001BE224u);
        }
    }
    c.r[v0].d[0] = objeto;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// destruct_001D96D0: pone vtabla en objeto+1036, limpia 32 bloques de 32 bytes desde objeto+12, libera con
// operator_delete_array_00100380 la palabra en objeto+0 y, si arg1 (16 bits con signo) > 0, con
// operator_delete_00100400.
Task destruct_001D96D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    g.cycles(7);
    if (objeto != 0ull) {
        c.r[v0].sd[0] = i32(0x004C0000u);
        c.r[a0].d[0] = 0ull;
        li(c, v0, c.r[v0].w[0] - 1016u);
        c.r[v1].d[0] = objeto;
        g.write32(u32(objeto) + 1036u, c.r[v0].w[0]);
        g.cycles(5);
        bool repetir;
        do {
            g.write32(c.r[v1].w[0] + 12u, 0u);
            li(c, a0, c.r[a0].w[0] + 8u);
            g.write32(c.r[v1].w[0] + 16u, 0u);
            c.r[v0].d[0] = c.r[a0].sd[0] < 256ll ? 1ull : 0ull;
            g.write32(c.r[v1].w[0] + 20u, 0u);
            g.write32(c.r[v1].w[0] + 24u, 0u);
            g.write32(c.r[v1].w[0] + 28u, 0u);
            g.write32(c.r[v1].w[0] + 32u, 0u);
            g.write32(c.r[v1].w[0] + 36u, 0u);
            g.write32(c.r[v1].w[0] + 40u, 0u);
            g.cycles(12);
            repetir = c.r[v0].d[0] != 0ull;
            li(c, v1, c.r[v1].w[0] + 32u);
            if (repetir) { co_await g.loop(0x001D9700u); }
        } while (repetir);
        g.cycles(2);
        li(c, a0, g.read32(u32(objeto)));
        co_await g.invoke(fn::operator_delete_array_00100380, 0x001D9738u);
        c.r[v0].d[0] = arg1 << 48;
        g.write32(u32(objeto), 0u);
        g.write32(u32(objeto) + 4u, 0u);
        c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 48);
        g.cycles(6);
        const bool sin_borrar = c.r[v0].sd[0] <= 0;
        g.write32(u32(objeto) + 8u, 0u);
        if (!sin_borrar) {
            g.cycles(2);
            c.r[a0].d[0] = objeto;
            co_await g.invoke(fn::operator_delete_00100400, 0x001D9758u);
        }
    }
    c.r[v0].d[0] = objeto;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// dialogue_sprite_set_position_and_vertices_0015C790: a0 = objeto, a1 = puntero a pares de enteros con signo de 16 bits. Convierte a float los dos
// enteros de a1+0 y a1+2 y los escribe en objeto+32 (posicion_x) y objeto+36. Sea n la palabra en gp-32556. Si n > 0, para cada
// indice a3 de 0 a n-1 (a1 avanza 4 bytes por vuelta) convierte a float los enteros con signo de 16 bits en a1+0 y
// a1+2 y los escribe en (palabra en (palabra en objeto+96)+160)+8*indice y +4. Despues llama por tabla (palabra en
// (palabra en (palabra en objeto+96)+8)+36) con a0 = palabra en objeto+96. Retorna v0.
Task dialogue_sprite_set_position_and_vertices_0015C790(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].sd[0] = i16(g.read16(c.r[a1].w[0]));
    c.r[v1].sd[0] = i16(g.read16(c.r[a1].w[0] + 2u));
    c.f[0] = c.r[v0].w[0];
    const std::uint32_t entero_b = c.r[v1].w[0];
    c.f[0] = fp::cvt_s_w(c.f[0]);
    const std::uint32_t float_b = fp::cvt_s_w(entero_b);
    g.write32(c.r[a0].w[0] + sprite_dialogo::posicion_x, c.f[0]);
    g.write32(c.r[a0].w[0] + sprite_dialogo::posicion_y, float_b);
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::cantidad_vertices_sprite_dialogo));
    const bool hay_elementos = 0ll < c.r[v0].sd[0];
    g.cycles(15);
    c.r[a3].d[0] = 0ull;
    if (hay_elementos) {
        bool repetir;
        do {
            c.r[v0].d[0] = c.r[a3].d[0] & 65535ull;
            c.r[v1].sd[0] = i16(g.read16(c.r[a1].w[0]));
            li(c, a2, c.r[v0].w[0] << 3);
            li(c, a3, c.r[a3].w[0] + 1u);
            li(c, v0, g.read32(c.r[a0].w[0] + 96u));
            c.f[0] = c.r[v1].w[0];
            li(c, v0, g.read32(c.r[v0].w[0] + 160u));
            c.f[0] = fp::cvt_s_w(c.f[0]);
            li(c, v0, c.r[v0].w[0] + c.r[a2].w[0]);
            g.write32(c.r[v0].w[0], c.f[0]);
            c.r[v1].sd[0] = i16(g.read16(c.r[a1].w[0] + 2u));
            li(c, v0, g.read32(c.r[a0].w[0] + 96u));
            c.f[0] = c.r[v1].w[0];
            li(c, v0, g.read32(c.r[v0].w[0] + 160u));
            c.f[0] = fp::cvt_s_w(c.f[0]);
            li(c, v0, c.r[v0].w[0] + c.r[a2].w[0]);
            g.write32(c.r[v0].w[0] + 4u, c.f[0]);
            li(c, v0, g.read32(c.r[gp].w[0] - gp_::cantidad_vertices_sprite_dialogo));
            c.r[v0].d[0] = c.r[a3].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(21);
            repetir = c.r[v0].d[0] != 0ull;
            li(c, a1, c.r[a1].w[0] + 4u);
            if (repetir) { co_await g.loop(0x0015C7CCu); }
        } while (repetir);
    }
    li(c, a0, g.read32(c.r[a0].w[0] + 96u));
    std::uint32_t destino = g.read32(c.r[a0].w[0] + 8u);
    destino = g.read32(destino + 36u);
    g.cycles(5);
    { co_await g.invoke(destino, 0x0015C834u); }
    g.cycles(3);
    { co_return c.r[v0].d[0]; }
}

// scene_file_slot_release_reference_001C0D00: a0 = indice (si es menor que 0 retorna). Calcula entrada = palabra en gp-29060 + indice*20; lee la
// palabra en entrada+4 (contador). Si no es 0 la decrementa y la escribe; si queda mayor que 0 no libera. Si queda en 0
// o
// menos: si la palabra en entrada+0 no es 0 llama por tabla (palabra en objeto+16 -> +8) con a1 = 1; escribe 0 en
// entrada+0,
// +8, 16 bits en +16 y +4; llama operator_delete_array_00100380 con la palabra en entrada+12, escribe 0 en entrada+12 y
// deja v1 = 1. Si v1 no es 0 decrementa la palabra en gp-29056.
Task scene_file_slot_release_reference_001C0D00(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t temp9 = c.r[t9].w[0];
    g.cycles(4);
    if (c.r[a0].sd[0] >= 0) {
        li(c, v1, g.read32(c.r[gp].w[0] - gp_::puntero_tabla_ranuras_de_escena));
        li(c, a1, c.r[a0].w[0] << 2);
        li(c, a0, c.r[a1].w[0] + c.r[a0].w[0]);
        li(c, a0, c.r[a0].w[0] << 2);
        const std::uint32_t entrada = c.r[v1].w[0] + c.r[a0].w[0];
        li(c, v1, g.read32(entrada + 4u));
        g.cycles(8);
        bool liberada = false;
        if (c.r[v1].d[0] != 0ull) {
            li(c, v1, c.r[v1].w[0] - 1u);
            g.cycles(3);
            const bool sigue_en_uso = c.r[v1].sd[0] > 0;
            g.write32(entrada + 4u, c.r[v1].w[0]);
            if (sigue_en_uso) {
                co_await g.loop(0x001C0D30u);
            } else {
                li(c, a0, g.read32(entrada));
                g.cycles(3);
                if (c.r[a0].d[0] != 0ull) {
                    temp9 = g.read32(c.r[a0].w[0] + 16u);
                    temp9 = g.read32(temp9 + 8u);
                    g.cycles(4);
                    { const std::uint32_t t = temp9; li(c, a1, 1u); co_await g.invoke(t, 0x001C0D6Cu); }
                }
                g.write32(entrada, 0u);
                g.write32(entrada + 8u, 0u);
                g.write16(entrada + 16u, u16(0u));
                g.write32(entrada + 4u, 0u);
                g.cycles(6);
                { li(c, a0, g.read32(entrada + 12u)); co_await g.invoke(fn::operator_delete_array_00100380, 0x001C0D84u); }
                g.write32(entrada + 12u, 0u);
                g.cycles(3);
                { c.r[v1].d[0] = 1ull; co_await g.loop(0x001C0D34u); }
                liberada = true;
            }
        }
        if (!liberada) {
            c.r[v1].d[0] = 0ull;
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[v1].d[0] != 0ull) {
            li(c, v1, g.read32(c.r[gp].w[0] - gp_::contador_ranuras_archivo_escena));
            li(c, v1, c.r[v1].w[0] - 1u);
            g.cycles(4);
            g.write32(c.r[gp].w[0] - gp_::contador_ranuras_archivo_escena, c.r[v1].w[0]);
            co_await g.loop(0x001C0D3Cu);
        }
        g.cycles(2);
        g.cycles(3);
        co_return c.r[v0].d[0];
    }
    g.cycles(1);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// scene_file_slot_check_or_load_001C0E80: a0 = indice con signo. Si es negativo retorna 0. Si no, toma la entrada en
// (palabra en gp-29060)+20*indice y su objeto = palabra en entrada+0; si el objeto no es 0 llama por tabla
// (palabra en (palabra en objeto+16)+24); si v0 no es 0 retorna 1. Si v0 es 0 llama file_name_by_id_00154760 con
// a0 = palabra en entrada+8, llama por tabla (palabra en (palabra en objeto+16)+28) con a0 = objeto y, si la palabra en
// entrada+0 no es 0, llama por tabla (palabra en (palabra en esa palabra+16)+8) con a1 = 1; escribe 0 en entrada+0.
// Si el objeto es 0 o tras escribir retorna 0.
Task scene_file_slot_check_or_load_001C0E80(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    if (c.r[a0].sd[0] < 0) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        g.cycles(1);
        g.cycles(3);
        { co_return c.r[v0].d[0]; }
    }
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::puntero_tabla_ranuras_de_escena));
    li(c, v1, c.r[a0].w[0] << 2);
    li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
    li(c, v1, c.r[v1].w[0] << 2);
    const std::uint32_t entrada = c.r[v0].w[0] + c.r[v1].w[0];
    li(c, a0, g.read32(entrada));
    g.cycles(8);
    if (c.r[a0].d[0] != 0ull) {
        std::uint32_t destino = g.read32(c.r[a0].w[0] + 16u);
        destino = g.read32(destino + 24u);
        g.cycles(4);
        { co_await g.invoke(destino, 0x001C0EC0u); }
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].d[0] = 1ull;
            g.cycles(1);
            g.cycles(2);
            g.cycles(3);
            { co_return c.r[v0].d[0]; }
        }
        g.cycles(2);
        { li(c, a0, g.read32(entrada + 8u)); co_await g.invoke(fn::file_name_by_id_00154760, 0x001C0EE4u); }
        li(c, a0, g.read32(entrada));
        destino = g.read32(c.r[a0].w[0] + 16u);
        destino = g.read32(destino + 28u);
        g.cycles(5);
        { co_await g.invoke(destino, 0x001C0EF8u); }
        li(c, a0, g.read32(entrada));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            destino = g.read32(c.r[a0].w[0] + 16u);
            destino = g.read32(destino + 8u);
            g.cycles(4);
            { li(c, a1, 1u); co_await g.invoke(destino, 0x001C0F14u); }
        }
        g.write32(entrada, 0u);
        g.cycles(1);
    }
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
    co_await g.loop(0x001C0ECCu);
    g.cycles(2);
    g.cycles(3);
    { co_return c.r[v0].d[0]; }
}

// dialogue_glyphs_call_method44_each_00143DE0: llama a sprite_task_update_rearm_when_finished_0014B8E0; si el byte en objeto+464 (hay_glifos) no es 0 llama a
// la funcion de tabla +44 de cada elemento de 384 bytes (cantidad: media palabra en objeto+472 (cantidad_glifos), base: palabra en
// objeto+480 (arreglo_glifos)); luego usa la palabra en objeto+12.
Task dialogue_glyphs_call_method44_each_00143DE0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino;
    const std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(7);
    co_await g.invoke(fn::sprite_task_update_rearm_when_finished_0014B8E0, 0x00143DFCu);
    c.r[v0].d[0] = g.read8(u32(objeto) + glifos_dialogo_avance::hay_glifos);
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = g.read16(u32(objeto) + glifos_dialogo_avance::cantidad_glifos);
        const bool hay = 0ll < c.r[v0].sd[0];
        g.cycles(4);
        if (hay) {
            std::uint32_t desplazamiento = 0u;
            std::int32_t contador = 0;
            g.cycles(1);
            bool repetir;
            do {
                li(c, v0, g.read32(u32(objeto) + glifos_dialogo_avance::arreglo_glifos));
                li(c, a0, c.r[v0].w[0] + desplazamiento);
                destino = g.read32(c.r[a0].w[0] + 8u);
                destino = g.read32(destino + 44u);
                g.cycles(6);
                co_await g.invoke(destino, 0x00143E34u);
                c.r[v0].d[0] = g.read16(u32(objeto) + glifos_dialogo_avance::cantidad_glifos);
                contador = contador + 1;
                c.r[v0].d[0] = i64(contador) < c.r[v0].sd[0] ? 1ull : 0ull;
                g.cycles(5);
                repetir = c.r[v0].d[0] != 0ull;
                desplazamiento = desplazamiento + 384u;
                if (repetir) { co_await g.loop(0x00143E1Cu); }
            } while (repetir);
        }
    }
    const std::uint64_t entidad = word(g.read32(u32(objeto) + glifos_dialogo_avance::puntero_base_virtual));
    g.cycles(3);
    c.r[a0].d[0] = entidad;
    co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00143E54u);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, v0, 2u);
        g.cycles(3);
        g.write32(u32(entidad), c.r[v0].w[0]);
        co_await g.invoke(fn::get_game_001363C0, 0x00143E74u);
        li(c, v1, g.read32(c.r[v0].w[0] + 36u));
        g.cycles(3);
        g.write32(u32(entidad) + 12u, c.r[v1].w[0]);
        co_await g.loop(0x00143E60u);
    }
    g.cycles(2);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// dialogue_window_show_when_ready_00331C60: llama a task_finish_state_after_2_frames_0013EE30 con la palabra en objeto+28 (puntero_base_virtual) y, segun el
// resultado, a show_window_00140CE0; luego usa dialogue_get_value_by_type_at_106_0025A140 con objeto+812 (interfaz_animacion) y recorre la tabla de la palabra
// en objeto+932 (icono_animado) mientras la funcion de +128 devuelva distinto de 0.
Task dialogue_window_show_when_ready_00331C60(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino;
    const std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(6);
    li(c, a0, g.read32(c.r[a0].w[0] + ventana_de_dialogo::puntero_base_virtual));
    co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00331C78u);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        li(c, a0, u32(objeto) + ventana_de_dialogo::interfaz_animacion);
        g.cycles(1);
    } else {
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(fn::show_window_00140CE0, 0x00331C8Cu);
        g.cycles(2);
        li(c, a0, u32(objeto) + ventana_de_dialogo::interfaz_animacion);
    }
    g.cycles(2);
    co_await g.invoke(fn::dialogue_get_value_by_type_at_106_0025A140, 0x00331CDCu);
    g.cycles(2);
    li(c, a0, c.r[v0].w[0] + 48u);
    co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00331CE4u);
    li(c, v1, 1u);
    g.cycles(3);
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        co_await g.loop(0x00331CACu);
    } else {
        g.cycles(2);
        co_await g.loop(0x00331C94u);
        g.cycles(2);
        li(c, a0, u32(objeto) + ventana_de_dialogo::interfaz_animacion);
        co_await g.invoke(fn::dialogue_get_value_by_type_at_106_0025A140, 0x00331C9Cu);
        destino = g.read32(c.r[v0].w[0] + 36u);
        destino = g.read32(destino + 92u);
        g.cycles(4);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(destino, 0x00331CACu);
    }
    li(c, a0, g.read32(u32(objeto) + ventana_de_dialogo::icono_animado));
    destino = g.read32(c.r[a0].w[0] + 8u);
    destino = g.read32(destino + 128u);
    g.cycles(5);
    co_await g.invoke(destino, 0x00331CC0u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, g.read32(u32(objeto) + ventana_de_dialogo::icono_animado));
        destino = g.read32(c.r[a0].w[0] + 8u);
        destino = g.read32(destino + 44u);
        g.cycles(5);
        co_await g.invoke(destino, 0x00331D0Cu);
        g.cycles(2);
        co_await g.loop(0x00331CC8u);
    }
    g.cycles(2);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// dialogue_sprite_scale_vertices_from_first_0015C520: a0 = objeto, a1 = puntero a datos. Sea n la palabra en gp-32556. Si n > 0: lee dos enteros con signo
// de 16 bits en a1+0 (x) y a1+2 (y), los pasa a float, y toma la palabra en a1+4 como factor. Para cada indice de 0 a
// n-1, con desp = 8*indice, A = palabra en (palabra en objeto+96)+160 y B = palabra en (palabra en objeto+96)+188:
// escribe en B+desp la suma (0+x) + factor*((palabra en A+desp) - (palabra en A)) y en B+desp+4 la suma (0+y) +
// factor*((palabra en A+desp+4) - (palabra en A+4)). Despues llama por tabla
// (palabra en (palabra en (palabra en objeto+96)+8)+36) con a0 = palabra en objeto+96. Retorna v0.
Task dialogue_sprite_scale_vertices_from_first_0015C520(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::cantidad_vertices_sprite_dialogo));
    const bool hay_elementos = 0ll < c.r[v0].sd[0];
    g.cycles(6);
    c.r[a3].d[0] = 0ull;
    if (hay_elementos) {
        c.r[v1].sd[0] = i16(g.read16(c.r[a1].w[0] + 2u));
        const std::uint32_t factor = g.read32(c.r[a1].w[0] + 4u);
        c.r[v0].sd[0] = i16(g.read16(c.r[a1].w[0]));
        const std::uint32_t cero = 0u;
        c.f[0] = c.r[v0].w[0];
        const std::uint32_t y_float = fp::cvt_s_w(c.r[v1].w[0]);
        const std::uint32_t x_float = fp::cvt_s_w(c.f[0]);
        g.cycles(9);
        bool repetir;
        do {
            li(c, v1, g.read32(c.r[a0].w[0] + 96u));
            c.r[v0].d[0] = c.r[a3].d[0] & 65535ull;
            li(c, a1, c.r[v0].w[0] << 3);
            li(c, a3, c.r[a3].w[0] + 1u);
            c.facc = fp::ee::add(c.fcr31, cero, y_float);
            li(c, a2, g.read32(c.r[v1].w[0] + 160u));
            li(c, v0, g.read32(c.r[v1].w[0] + 188u));
            const std::uint32_t a2_mas4 = g.read32(c.r[a2].w[0] + 4u);
            li(c, v1, c.r[a2].w[0] + c.r[a1].w[0]);
            li(c, v0, c.r[v0].w[0] + c.r[a1].w[0]);
            const std::uint32_t v1_mas4 = g.read32(c.r[v1].w[0] + 4u);
            const std::uint32_t v1_cero = g.read32(c.r[v1].w[0]);
            c.f[0] = g.read32(c.r[a2].w[0]);
            const std::uint32_t dif_mas4 = fp::ee::sub(c.fcr31, v1_mas4, a2_mas4);
            c.f[0] = fp::ee::sub(c.fcr31, v1_cero, c.f[0]);
            const std::uint32_t resultado_mas4 = fp::ee::madd(c.fcr31, c.facc, factor, dif_mas4);
            c.facc = fp::ee::add(c.fcr31, cero, x_float);
            c.f[0] = fp::ee::madd(c.fcr31, c.facc, factor, c.f[0]);
            g.write32(c.r[v0].w[0], c.f[0]);
            li(c, v0, g.read32(c.r[a0].w[0] + 96u));
            li(c, v0, g.read32(c.r[v0].w[0] + 188u));
            li(c, v0, c.r[v0].w[0] + c.r[a1].w[0]);
            g.write32(c.r[v0].w[0] + 4u, resultado_mas4);
            li(c, v0, g.read32(c.r[gp].w[0] - gp_::cantidad_vertices_sprite_dialogo));
            c.r[v0].d[0] = c.r[a3].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(27);
            repetir = c.r[v0].d[0] != 0ull;
            if (repetir) { co_await g.loop(0x0015C55Cu); }
        } while (repetir);
    }
    li(c, a0, g.read32(c.r[a0].w[0] + 96u));
    std::uint32_t destino = g.read32(c.r[a0].w[0] + 8u);
    destino = g.read32(destino + 36u);
    g.cycles(5);
    { co_await g.invoke(destino, 0x0015C5DCu); }
    g.cycles(3);
    { co_return c.r[v0].d[0]; }
}

// advance_child_until_done_or_waiting_0015B640: usa la palabra en objeto+0 y llama a funciones de la tabla de +80 (offsets 40, 28, 104, 36);
// devuelve 1 o 0.
Task advance_child_until_done_or_waiting_0015B640(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino;
    const std::uint64_t objeto = c.r[a0].d[0];
    li(c, a0, g.read32(c.r[a0].w[0]));
    g.cycles(7);
    bool cerrar = c.r[a0].d[0] == 0ull;
    if (!cerrar) {
        destino = g.read32(c.r[a0].w[0] + 80u);
        destino = g.read32(destino + 40u);
        g.cycles(4);
        co_await g.invoke(destino, 0x0015B66Cu);
        g.cycles(2);
        cerrar = c.r[v0].d[0] != 0ull;
    }
    if (cerrar) {
        g.write32(u32(objeto), 0u);
        li(c, v0, 1u);
        g.cycles(4);
        g.write8(u32(objeto) + 32u, u8(0u));
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(u32(objeto)));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = g.read8(u32(objeto) + 32u);
    } else {
        li(c, v0, 1u);
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        destino = g.read32(c.r[a0].w[0] + 80u);
        destino = g.read32(destino + 28u);
        g.cycles(4);
        co_await g.invoke(destino, 0x0015B6BCu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            co_await g.loop(0x0015B694u);
        } else {
            li(c, a0, g.read32(u32(objeto)));
            destino = g.read32(c.r[a0].w[0] + 80u);
            destino = g.read32(destino + 104u);
            g.cycles(5);
            co_await g.invoke(destino, 0x0015B6D8u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.write8(u32(objeto) + 32u, u8(0u));
                g.cycles(3);
                li(c, v0, 1u);
                g.cycles(4);
                co_return c.r[v0].d[0];
            }
            li(c, a0, g.read32(u32(objeto)));
            destino = g.read32(c.r[a0].w[0] + 80u);
            destino = g.read32(destino + 36u);
            g.cycles(5);
            co_await g.invoke(destino, 0x0015B700u);
            g.cycles(2);
            co_await g.loop(0x0015B694u);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// dialogue_glyphs_set_visibility_00143BB0: a0 = objeto, a1 = valor. Escribe el byte de a1 en (palabra en objeto+12)+8. Si el byte en objeto+464 (hay_glifos) es
// 0
// o el 16 bits en objeto+472 (cantidad_glifos) no es mayor que 0, retorna. Si no recorre i = 0..cuenta-1 (48 bytes por entrada en la
// tabla
// de la palabra en objeto+484 (entradas_glifos), 384 bytes por entrada en la de objeto+480 (arreglo_glifos)): si el byte de la entrada es 0 o (a1 & 255)
// no
// es 0 llama por tabla (palabra en (entrada+12) -> +16 -> +28) con a1 = 1; si no, con a1 = 0.
Task dialogue_glyphs_set_visibility_00143BB0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t asm_tmp;
    std::uint32_t temp9 = c.r[t9].w[0];
    li(c, v1, g.read32(c.r[a0].w[0] + glifos_dialogo_visibles::puntero_base_virtual));
    g.write8(c.r[v1].w[0] + 8u, u8(c.r[a1].w[0]));
    c.r[v1].d[0] = g.read8(c.r[a0].w[0] + glifos_dialogo_visibles::hay_glifos);
    g.cycles(12);
    const bool sin_entradas = c.r[v1].d[0] == 0ull;
    const std::uint64_t objeto = c.r[a0].d[0];
    if (sin_entradas) {
        g.cycles(2);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    c.r[v1].d[0] = g.read16(u32(objeto) + glifos_dialogo_visibles::cantidad_glifos);
    asm_tmp = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    g.cycles(4);
    std::uint64_t indice = 0ull;
    if (asm_tmp == 0ull) {
        g.cycles(2);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    const std::uint64_t valor_bajo = c.r[a1].d[0] & 255ull;
    std::uint64_t desplazamiento_48 = 0ull;
    std::uint64_t desplazamiento_384 = 0ull;
    g.cycles(3);
    bool repetir;
    do {
        li(c, v0, g.read32(u32(objeto) + glifos_dialogo_visibles::entradas_glifos));
        li(c, v0, c.r[v0].w[0] + u32(desplazamiento_48));
        c.r[v0].d[0] = g.read8(c.r[v0].w[0]);
        g.cycles(5);
        bool rama_uno = c.r[v0].d[0] == 0ull;
        if (!rama_uno) {
            g.cycles(2);
            rama_uno = valor_bajo != 0ull;
        }
        if (!rama_uno) {
            li(c, v0, g.read32(u32(objeto) + glifos_dialogo_visibles::arreglo_glifos));
            li(c, v0, c.r[v0].w[0] + u32(desplazamiento_384));
            li(c, a0, g.read32(c.r[v0].w[0] + 12u));
            temp9 = g.read32(c.r[a0].w[0] + 16u);
            temp9 = g.read32(temp9 + 28u);
            g.cycles(7);
            { const std::uint32_t t = temp9; c.r[a1].d[0] = 0ull; co_await g.invoke(t, 0x00143C34u); }
            g.cycles(1);
        } else {
            li(c, v0, g.read32(u32(objeto) + glifos_dialogo_visibles::arreglo_glifos));
            li(c, v0, c.r[v0].w[0] + u32(desplazamiento_384));
            li(c, a0, g.read32(c.r[v0].w[0] + 12u));
            temp9 = g.read32(c.r[a0].w[0] + 16u);
            temp9 = g.read32(temp9 + 28u);
            g.cycles(7);
            { const std::uint32_t t = temp9; li(c, a1, 1u); co_await g.invoke(t, 0x00143C74u); }
            g.cycles(2);
            co_await g.loop(0x00143C38u);
        }
        c.r[v1].d[0] = g.read16(u32(objeto) + glifos_dialogo_visibles::cantidad_glifos);
        indice = word(u32(indice) + 1u);
        desplazamiento_48 = word(u32(desplazamiento_48) + 48u);
        c.r[v1].d[0] = i64(indice) < c.r[v1].sd[0] ? 1ull : 0ull;
        g.cycles(6);
        repetir = c.r[v1].d[0] != 0ull;
        desplazamiento_384 = word(u32(desplazamiento_384) + 384u);
        if (repetir) { co_await g.loop(0x00143BFCu); }
    } while (repetir);
    g.cycles(2);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// destruct_001D95E0: escribe vtablas en objeto+20/+36/+56/+72, llama a la tabla de la palabra en objeto+120 (offset 1036,
// +8) con a1=1, a task_destruct_00136DC0 con a1=0 y, si arg1 (16 bits con signo) > 0, a operator_delete_00100400.
Task destruct_001D95E0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino;
    const std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(7);
    const std::uint64_t arg1 = c.r[a1].d[0];
    if (objeto != 0ull) {
        c.r[v1].sd[0] = i32(0x004C0000u);
        c.r[v0].sd[0] = i32(0x004C0000u);
        li(c, v1, c.r[v1].w[0] - 864u);
        li(c, v0, c.r[v0].w[0] - 856u);
        g.write32(u32(objeto) + tarea_con_hijo::tabla_virtual_tercera, c.r[v1].w[0]);
        c.r[v1].sd[0] = i32(0x004C0000u);
        g.write32(u32(objeto) + tarea_con_hijo::tabla_virtual_secundaria, c.r[v0].w[0]);
        li(c, v1, c.r[v1].w[0] - 844u);  // dato tv_tarea_con_hijo
        c.r[v0].sd[0] = i32(0x004C0000u);
        li(c, v0, c.r[v0].w[0] - 784u);
        g.write32(u32(objeto) + tarea_con_hijo::tabla_virtual, c.r[v1].w[0]);
        g.write32(u32(objeto) + tarea_con_hijo::tabla_virtual_cuarta, c.r[v0].w[0]);
        li(c, a0, g.read32(u32(objeto) + tarea_con_hijo::objeto_hijo));
        g.cycles(15);
        if (c.r[a0].d[0] != 0ull) {
            destino = g.read32(c.r[a0].w[0] + 1036u);
            destino = g.read32(destino + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(destino, 0x001D9648u);
        }
        li(c, a0, u32(objeto) + 60u);
        g.cycles(3);
        const bool hay_bloque = c.r[a0].d[0] != 0ull;
        g.write32(u32(objeto) + tarea_con_hijo::objeto_hijo, 0u);
        if (hay_bloque) {
            c.r[v0].sd[0] = i32(0x004C0000u);
            li(c, v0, c.r[v0].w[0] - 26048u);  // dato tv_objeto_con_partes
            g.write32(u32(objeto) + tarea_con_hijo::tabla_virtual_cuarta, c.r[v0].w[0]);
            destino = g.read32(c.r[a0].w[0] + 12u);
            destino = g.read32(destino + 20u);
            g.cycles(7);
            co_await g.invoke(destino, 0x001D969Cu);
            li(c, v0, u32(objeto) + 60u);
            g.cycles(3);
            if (c.r[v0].d[0] == 0ull) {
                co_await g.loop(0x001D9654u);
            } else {
                c.r[v0].sd[0] = i32(0x004C0000u);
                li(c, v0, c.r[v0].w[0] - 26080u);  // dato tv_base_subobjeto_con_matriz
                g.cycles(4);
                g.write32(u32(objeto) + tarea_con_hijo::tabla_virtual_cuarta, c.r[v0].w[0]);
                co_await g.loop(0x001D9654u);
            }
        }
        c.r[a0].d[0] = objeto;
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(fn::task_destruct_00136DC0, 0x001D9660u);
        c.r[v0].d[0] = arg1 << 48;
        c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 48);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = objeto;
            co_await g.invoke(fn::operator_delete_00100400, 0x001D9678u);
        }
    }
    g.cycles(2);
    c.r[v0].d[0] = objeto;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// dialogue_glyph_alloc_free_entry_001432B0: a0 = objeto, a1 = valor. Busca en la tabla de la palabra en objeto+484 (48 bytes por entrada, tantas
// como el 16 bits en objeto+472) la primera entrada con byte 0 y guarda su indice en t0 (-1 si no hay). Si lo encuentra
// marca la entrada (byte 1), escribe en +16 y +20 sumas de palabras del objeto, en +32 el 16 bits de a1 y llama
// dialogue_glyph_set_position_and_quad_001433B0 con a1 = indice & 65535. Retorna el 16 bits leido en la tabla de la palabra en objeto+468.
Task dialogue_glyph_alloc_free_entry_001432B0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t resultado = 0ull;
    li(c, t0, 0u - 1u);
    c.r[a3].d[0] = 0ull;
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + 472u);
    const bool hay_entradas = 0ll < c.r[v1].sd[0];
    g.cycles(9);
    if (hay_entradas) {
        li(c, a2, g.read32(c.r[a0].w[0] + 484u));
        g.cycles(1);
        bool repetir;
        do {
            repetir = false;
            c.r[v0].d[0] = g.read8(c.r[a2].w[0]);
            g.cycles(3);
            if (c.r[v0].d[0] == 0ull) {
                c.r[t0].d[0] = c.r[a3].d[0] << 48;
                g.cycles(3);
                c.r[t0].d[0] = u64(c.r[t0].sd[0] >> 48);
            } else {
                li(c, a3, c.r[a3].w[0] + 1u);
                c.r[v0].d[0] = c.r[a3].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(4);
                repetir = c.r[v0].d[0] != 0ull;
                li(c, a2, c.r[a2].w[0] + 48u);
                if (repetir) { co_await g.loop(0x001432D8u); }
            }
        } while (repetir);
    }
    c.r[v1].d[0] = c.r[t0].d[0] << 48;
    c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 48);
    li(c, v0, 0u - 1u);
    g.cycles(5);
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, c.r[v1].w[0] << 1);
        li(c, a2, g.read32(c.r[a0].w[0] + 484u));
        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
        li(c, a3, c.r[v0].w[0] << 4);
        li(c, v1, 1u);
        c.r[v0].sd[0] = i32(f32(2.0f));
        c.f[0] = c.r[v0].w[0];
        li(c, v0, c.r[a2].w[0] + c.r[a3].w[0]);
        g.write8(c.r[v0].w[0], u8(c.r[v1].w[0]));
        std::uint32_t suma_a = g.read32(c.r[a0].w[0] + 416u);
        std::uint32_t suma_b = g.read32(c.r[a0].w[0] + 448u);
        suma_b = fp::ee::add(c.fcr31, suma_a, suma_b);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[0], suma_b);
        g.write32(c.r[v0].w[0] + 16u, c.f[0]);
        suma_a = g.read32(c.r[a0].w[0] + 420u);
        suma_b = g.read32(c.r[a0].w[0] + 440u);
        c.f[0] = g.read32(c.r[a0].w[0] + 436u);
        suma_b = fp::ee::add(c.fcr31, suma_a, suma_b);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], suma_b);
        g.write32(c.r[v0].w[0] + 20u, c.f[0]);
        g.write16(c.r[v0].w[0] + 32u, u16(c.r[a1].w[0]));
        c.r[v1].d[0] = g.read16(c.r[v0].w[0] + 32u);
        li(c, v0, g.read32(c.r[a0].w[0] + 468u));
        li(c, v1, c.r[v1].w[0] << 4);
        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
        resultado = g.read16(c.r[v0].w[0] + 4u);
        g.cycles(28);
        { c.r[a1].d[0] = c.r[t0].d[0] & 65535ull; co_await g.invoke(fn::dialogue_glyph_set_position_and_quad_001433B0, 0x0014338Cu); }
        g.cycles(2);
        co_await g.loop(0x00143314u);
    }
    g.cycles(2);
    c.r[v0].d[0] = resultado;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// scene_script_find_entry_then_run_001BD630: llama a scene_script_apply_state_commands_until_stop_001BD730 con las palabras en objeto+132 y +136 como a1; si a1 original es 0, antes busca
// en las listas (siguiente en +0, palabra en +16 y luego +12 comparada con constantes de
// 0x001C0000+19760/13792/6944).
Task scene_script_find_entry_then_run_001BD630(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(5);
    const bool con_arg = c.r[a1].d[0] != 0ull;
    const std::uint64_t objeto = c.r[a0].d[0];
    if (con_arg) {
        g.cycles(2);
        li(c, a1, g.read32(u32(objeto) + 132u));
        co_await g.invoke(fn::scene_script_apply_state_commands_until_stop_001BD730, 0x001BD708u);
        li(c, a1, g.read32(u32(objeto) + 136u));
        g.cycles(3);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(fn::scene_script_apply_state_commands_until_stop_001BD730, 0x001BD714u);
        g.cycles(2);
        co_await g.loop(0x001BD6F8u);
    } else {
        li(c, a1, g.read32(u32(objeto) + 132u));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            c.r[v0].sd[0] = i32(0x001C0000u);
            li(c, v0, c.r[v0].w[0] + 19760u);
            g.cycles(2);
            for (;;) {
                li(c, v1, g.read32(c.r[a1].w[0] + 16u));
                li(c, v1, g.read32(c.r[v1].w[0] + 12u));
                g.cycles(4);
                if (c.r[v1].d[0] == c.r[v0].d[0]) {
                    g.cycles(2);
                    li(c, a1, g.read32(c.r[a1].w[0]));
                } else {
                    li(c, a1, g.read32(c.r[a1].w[0]));
                    g.cycles(3);
                    if (c.r[a1].d[0] != 0ull) { co_await g.loop(0x001BD658u); continue; }
                    g.cycles(1);
                }
                break;
            }
        }
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(fn::scene_script_apply_state_commands_until_stop_001BD730, 0x001BD688u);
        li(c, a1, g.read32(u32(objeto) + 136u));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            c.r[a3].d[0] = g.read8(u32(objeto) + 281u);
            c.r[a0].sd[0] = i32(0x001C0000u);
            c.r[v0].sd[0] = i32(0x001C0000u);
            li(c, a0, c.r[a0].w[0] + 13792u);
            li(c, v0, c.r[v0].w[0] + 6944u);
            g.cycles(5);
            bool encontrado = false;
            bool repetir;
            do {
                g.cycles(2);
                const bool a3_cero = c.r[a3].d[0] == 0ull;
                li(c, a2, g.read32(c.r[a1].w[0] + 16u));
                bool coincide = false;
                if (!a3_cero) {
                    li(c, v1, g.read32(c.r[a2].w[0] + 12u));
                    g.cycles(3);
                    if (c.r[v1].d[0] == c.r[a0].d[0]) {
                        coincide = true;
                    } else {
                        g.cycles(1);
                    }
                }
                if (!coincide) {
                    g.cycles(2);
                    if (c.r[a3].d[0] == 0ull) {
                        li(c, v1, g.read32(c.r[a2].w[0] + 12u));
                        g.cycles(3);
                        if (c.r[v1].d[0] == c.r[v0].d[0]) {
                            g.cycles(1);
                            coincide = true;
                        }
                    }
                }
                if (coincide) {
                    g.cycles(2);
                    li(c, a1, g.read32(c.r[a1].w[0]));
                    encontrado = true;
                    repetir = false;
                } else {
                    li(c, a1, g.read32(c.r[a1].w[0]));
                    g.cycles(3);
                    repetir = c.r[a1].d[0] != 0ull;
                    if (repetir) { co_await g.loop(0x001BD6A8u); }
                }
            } while (repetir);
            if (!encontrado) { g.cycles(1); }
        }
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(fn::scene_script_apply_state_commands_until_stop_001BD730, 0x001BD6F8u);
    }
    g.cycles(2);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// dialogue_sprite_set_uvs_from_pairs_0015C840: a0 = objeto, a1 = destino, a2 = puntero a pares de medias palabras con signo (x, y). Por cada par
// (cuenta en la palabra gp-32556) convierte x e y a flotante y los escribe en (objeto[+96]+188)[+8*i] y +4 de esa
// direccion. Despues llama por tabla (objeto+80 -> +8) con a0 = objeto, a1 = destino; escribe en sp+56 la negacion
// convertida a flotante del halfword en destino+2 y en sp+60 la del halfword en destino+0, y llama por tabla
// (objeto+80 -> +12) con a0 = objeto, a1 = destino, a2 = sp+60, a3 = sp+56. Retorna v0 de esa llamada.
Task dialogue_sprite_set_uvs_from_pairs_0015C840(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t asm_tmp = c.r[at].d[0];
    std::uint32_t temp9 = c.r[t9].w[0];
    std::uint64_t arg1 = c.r[s0].d[0];
    std::uint64_t objeto = c.r[s1].d[0];
    objeto = c.r[a0].d[0];
    g.cycles(7);
    arg1 = c.r[a1].d[0];
    if (c.r[a2].d[0] == 0ull) {
        g.cycles(2);
        c.r[a2].d[0] = arg1;
        co_await g.loop(0x0015C85Cu);
    }
    li(c, v0, g.read32(c.r[gp].w[0] - gp_::cantidad_vertices_sprite_dialogo));
    asm_tmp = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    g.cycles(4);
    c.r[a1].d[0] = 0ull;
    if (asm_tmp != 0ull) {
        bool otro_par;
        do {
            c.r[v0].d[0] = c.r[a1].d[0] & 65535ull;
            c.r[v1].sd[0] = i16(g.read16(c.r[a2].w[0]));
            li(c, a0, c.r[v0].w[0] << 3);
            li(c, a1, c.r[a1].w[0] + 1u);
            li(c, v0, g.read32(u32(objeto) + 96u));
            c.f[0] = c.r[v1].w[0];
            li(c, v0, g.read32(c.r[v0].w[0] + 188u));
            c.f[0] = fp::cvt_s_w(c.f[0]);
            li(c, v0, c.r[v0].w[0] + c.r[a0].w[0]);
            g.write32(c.r[v0].w[0], c.f[0]);
            c.r[v1].sd[0] = i16(g.read16(c.r[a2].w[0] + 2u));
            li(c, v0, g.read32(u32(objeto) + 96u));
            c.f[0] = c.r[v1].w[0];
            li(c, v0, g.read32(c.r[v0].w[0] + 188u));
            c.f[0] = fp::cvt_s_w(c.f[0]);
            li(c, v0, c.r[v0].w[0] + c.r[a0].w[0]);
            g.write32(c.r[v0].w[0] + 4u, c.f[0]);
            li(c, v0, g.read32(c.r[gp].w[0] - gp_::cantidad_vertices_sprite_dialogo));
            c.r[v0].d[0] = c.r[a1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            g.cycles(21);
            otro_par = c.r[v0].d[0] != 0ull;
            li(c, a2, c.r[a2].w[0] + 4u);
            if (otro_par) { co_await g.loop(0x0015C86Cu); }
        } while (otro_par);
        g.cycles(2);
        temp9 = g.read32(u32(objeto) + 80u);
    } else {
        temp9 = g.read32(u32(objeto) + 80u);
        g.cycles(1);
    }
    c.r[a0].d[0] = objeto;
    temp9 = g.read32(temp9 + 8u);
    g.cycles(4);
    { const std::uint32_t t = temp9; c.r[a1].d[0] = arg1; co_await g.invoke(t, 0x0015C8E4u); }
    c.r[v0].sd[0] = i16(g.read16(u32(arg1) + 2u));
    c.r[a0].d[0] = objeto;
    c.r[a1].d[0] = arg1;
    li(c, a2, c.r[sp].w[0] + 60u);
    li(c, v0, 0u - c.r[v0].w[0]);
    c.f[0] = c.r[v0].w[0];
    c.f[0] = fp::cvt_s_w(c.f[0]);
    g.write32(c.r[sp].w[0] + 56u, c.f[0]);
    c.r[v0].sd[0] = i16(g.read16(u32(arg1)));
    li(c, v0, 0u - c.r[v0].w[0]);
    c.f[0] = c.r[v0].w[0];
    c.f[0] = fp::cvt_s_w(c.f[0]);
    g.write32(c.r[sp].w[0] + 60u, c.f[0]);
    temp9 = g.read32(u32(objeto) + 80u);
    temp9 = g.read32(temp9 + 12u);
    g.cycles(19);
    { const std::uint32_t t = temp9; li(c, a3, c.r[sp].w[0] + 56u); co_await g.invoke(t, 0x0015C930u); }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// dialogue_sprite_offset_blocks_set_depth_0015C140: resta a1[0] y a1[1] a las palabras en objeto+32/+36 y las guarda en el bloque de objeto+96 (sprite_base);
// llama a sprite_set_depth_0014C5F0 y a la tabla +36; luego repite por cada bloque de 208 bytes (cantidad: palabra en
// gp-32556).
Task dialogue_sprite_offset_blocks_set_depth_0015C140(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino;
    std::uint32_t fp1;
    std::uint32_t fp2;
    c.r[v0].sd[0] = i32(f32(2048.0f));
    fp2 = g.read32(c.r[a1].w[0]);
    fp1 = g.read32(c.r[a1].w[0] + 4u);
    c.f[12] = c.r[v0].w[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    c.f[0] = g.read32(c.r[a0].w[0] + sprite_dialogo::posicion_x);
    li(c, v1, g.read32(c.r[a0].w[0] + sprite_dialogo::sprite_base));
    c.f[0] = fp::ee::sub(c.fcr31, fp2, c.f[0]);
    g.write32(c.r[v1].w[0] + 32u, c.f[0]);
    c.f[0] = g.read32(c.r[a0].w[0] + sprite_dialogo::posicion_y);
    li(c, v0, g.read32(c.r[a0].w[0] + sprite_dialogo::sprite_base));
    c.f[0] = fp::ee::sub(c.fcr31, fp1, c.f[0]);
    g.write32(c.r[v0].w[0] + 36u, c.f[0]);
    li(c, a0, g.read32(c.r[a0].w[0] + sprite_dialogo::sprite_base));
    g.cycles(22);
    const std::uint64_t arg1 = c.r[a1].d[0];
    co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x0015C198u);
    li(c, a0, g.read32(u32(objeto) + sprite_dialogo::sprite_base));
    destino = g.read32(c.r[a0].w[0] + 8u);
    destino = g.read32(destino + 36u);
    g.cycles(5);
    co_await g.invoke(destino, 0x0015C1ACu);
    li(c, v1, g.read32(c.r[gp].w[0] - gp_::cantidad_vertices_sprite_dialogo));
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    g.cycles(4);
    if (c.r[v1].d[0] != 0ull) {
        std::uint32_t desplazamiento = 0u;
        std::int32_t contador = 0;
        g.cycles(1);
        bool repetir;
        do {
            li(c, v1, g.read32(u32(objeto) + sprite_dialogo::lista_vertices));
            c.r[v0].sd[0] = i32(f32(2032.0f));
            fp1 = g.read32(u32(arg1));
            c.f[12] = c.r[v0].w[0];
            c.f[0] = g.read32(u32(arg1) + 4u);
            li(c, v0, c.r[v1].w[0] + desplazamiento);
            g.write32(c.r[v0].w[0] + 32u, fp1);
            li(c, v0, g.read32(u32(objeto) + sprite_dialogo::lista_vertices));
            li(c, v0, c.r[v0].w[0] + desplazamiento);
            g.write32(c.r[v0].w[0] + 36u, c.f[0]);
            li(c, v0, g.read32(u32(objeto) + sprite_dialogo::lista_vertices));
            g.cycles(13);
            li(c, a0, c.r[v0].w[0] + desplazamiento);
            co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x0015C1FCu);
            li(c, v0, g.read32(u32(objeto) + sprite_dialogo::lista_vertices));
            li(c, a0, c.r[v0].w[0] + desplazamiento);
            destino = g.read32(c.r[a0].w[0] + 8u);
            destino = g.read32(destino + 36u);
            g.cycles(6);
            co_await g.invoke(destino, 0x0015C214u);
            li(c, v1, g.read32(c.r[gp].w[0] - gp_::cantidad_vertices_sprite_dialogo));
            contador = contador + 1;
            c.r[v1].d[0] = i64(contador) < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(5);
            repetir = c.r[v1].d[0] != 0ull;
            desplazamiento = desplazamiento + 208u;
            if (repetir) { co_await g.loop(0x0015C1C8u); }
        } while (repetir);
        g.cycles(2);
        co_await g.loop(0x0015C1BCu);
    }
    g.cycles(2);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// scene_script_intern_argument_string_001D92E0: a0 = objeto, a1 = argumento. Llama libc_strlen_00127558 con a0 = argumento y guarda v0 como longitud.
// Recorre hasta 256 entradas de 4 bytes empezando en objeto+0 (indice desde 0, palabra en entrada+12): mientras
// encontrado sea 0 y la palabra en entrada+12 no sea 0, llama string_compare_null_terminated_001272F8 con a0 = argumento y a1 = esa palabra; si v0
// es 0 guarda esa palabra en encontrado. Si la palabra en entrada+12 es 0 guarda el indice en indice_libre (empieza en
// 0xFFFFFFFF) y termina el recorrido. Si encontrado es 0: llama libc_strcpy_00127440 con a0 = palabra en objeto+4 y
// a1 = argumento; escribe la palabra en objeto+4 en objeto+12+4*indice_libre; guarda en encontrado la palabra en
// objeto+4; suma longitud+1 a la palabra en objeto+8 y a la palabra en objeto+4. Retorna encontrado.
Task scene_script_intern_argument_string_001D92E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t argumento = c.r[a1].d[0];
    c.r[a0].d[0] = argumento;
    std::uint64_t encontrado = 0;
    g.cycles(14);
    { co_await g.invoke(fn::libc_strlen_00127558, 0x001D9318u); }
    const std::uint64_t longitud = c.r[v0].d[0];
    std::uint64_t indice_libre = word(0u - 1u);
    std::uint64_t indice = 0;
    std::uint64_t entrada = objeto;
    g.cycles(4);
    for (;;) {
        const bool dentro = i64(indice) < 256ll;
        g.cycles(3);
        if (dentro) {
            g.cycles(2);
            if (encontrado == 0ull) {
                li(c, a1, g.read32(u32(entrada) + 12u));
                g.cycles(3);
                if (c.r[a1].d[0] != 0ull) {
                    g.cycles(2);
                    { c.r[a0].d[0] = argumento; co_await g.invoke(fn::string_compare_null_terminated_001272F8, 0x001D9350u); }
                    g.cycles(2);
                    if (c.r[v0].d[0] == 0ull) {
                        encontrado = word(g.read32(u32(entrada) + 12u));
                        g.cycles(2);
                    }
                    entrada = word(u32(entrada) + 4u);
                    g.cycles(3);
                    indice = word(u32(indice) + 1u);
                    co_await g.loop(0x001D9328u);
                    continue;
                }
                indice_libre = indice;
                g.cycles(1);
            }
        }
        break;
    }
    g.cycles(2);
    if (encontrado == 0ull) {
        li(c, a0, g.read32(u32(objeto) + 4u));
        g.cycles(3);
        { c.r[a1].d[0] = argumento; co_await g.invoke(fn::libc_strcpy_00127440, 0x001D9390u); }
        li(c, a0, g.read32(u32(objeto) + 4u));
        li(c, v0, u32(indice_libre) << 2);
        li(c, v0, c.r[v0].w[0] + u32(objeto));
        li(c, v1, u32(longitud) + 1u);
        g.write32(c.r[v0].w[0] + 12u, c.r[a0].w[0]);
        li(c, v0, g.read32(u32(objeto) + 8u));
        encontrado = word(g.read32(u32(objeto) + 4u));
        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
        g.write32(u32(objeto) + 8u, c.r[v0].w[0]);
        li(c, v0, g.read32(u32(objeto) + 4u));
        li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
        g.cycles(13);
        g.write32(u32(objeto) + 4u, c.r[v0].w[0]);
        co_await g.loop(0x001D937Cu);
    }
    g.cycles(2);
    c.r[v0].d[0] = encontrado;
    g.cycles(10);
    { co_return c.r[v0].d[0]; }
}

// scene_player_reset_task_and_buffers_001D94D0: a0 = objeto. Pone en 0 las palabras en objeto+76, +84, +88, +96, +100 y el byte en objeto+92, y en
// objeto+80 escribe 0x3F800000. Llama por tabla (palabra en (palabra en 0x005116F8+12)+12) con a1 = objeto+60.
// Escribe 0 en objeto+112. Si la palabra en objeto+104 es 0 llama maybe_task_get_current_global_pointer_00137920 y luego call_137400_then_method_72_001373A0 (a0 = v0,
// a1 = objeto); si no, llama task_add_child_00137320 con a1 = objeto. Reserva 1040 bytes con operator_new_00100590 y,
// si v0 no es 0, escribe 0x004BFC08 en +1036 y 0 en +0. Guarda v0 en objeto+120 y recorre 32 filas de 32 bytes desde la
// palabra en objeto+120 poniendo en 0 las palabras en +12..+40 de cada fila. Reserva 8192 bytes con
// operator_new_array_00100480, guarda v0 en +0 de esa palabra, copia esa palabra en +4 y escribe 0 en +8.
// Retorna v0.
Task scene_player_reset_task_and_buffers_001D94D0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[a0].d[0];
    const std::uint32_t objeto32 = c.r[a0].w[0];
    li(c, v0, f32(1.0f));
    g.write32(objeto32 + 76u, 0u);
    g.write32(objeto32 + 80u, c.r[v0].w[0]);
    g.write32(objeto32 + 84u, 0u);
    g.write32(objeto32 + 88u, 0u);
    g.write32(objeto32 + 100u, 0u);
    g.write32(objeto32 + 96u, 0u);
    g.write8(objeto32 + 92u, u8(0u));
    li(c, a0, dato::nodo_tiempo_combate);
    std::uint32_t destino = g.read32(c.r[a0].w[0] + 12u);
    destino = g.read32(destino + 12u);
    g.cycles(18);
    { li(c, a1, u32(objeto) + 60u); co_await g.invoke(destino, 0x001D9518u); }
    g.write32(u32(objeto) + 112u, 0u);
    li(c, a0, g.read32(u32(objeto) + 104u));
    g.cycles(4);
    if (c.r[a0].d[0] == 0ull) {
        g.cycles(2);
        { co_await g.invoke(fn::maybe_task_get_current_global_pointer_00137920, 0x001D95A4u); }
        c.r[a0].d[0] = c.r[v0].d[0];
        g.cycles(3);
        { c.r[a1].d[0] = objeto; co_await g.invoke(fn::call_137400_then_method_72_001373A0, 0x001D95B0u); }
        g.cycles(2);
        co_await g.loop(0x001D9530u);
    } else {
        g.cycles(2);
        { c.r[a1].d[0] = objeto; co_await g.invoke(fn::task_add_child_00137320, 0x001D9530u); }
    }
    g.cycles(2);
    { li(c, a0, 1040u); co_await g.invoke(fn::operator_new_00100590, 0x001D9538u); }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, 0x004BFC08u);
        g.write32(c.r[v0].w[0] + 1036u, c.r[v1].w[0]);
        g.cycles(5);
        g.write32(c.r[v0].w[0], 0u);
        co_await g.loop(0x001D9540u);
    }
    g.write32(u32(objeto) + 120u, c.r[v0].w[0]);
    c.r[a0].d[0] = 0ull;
    objeto = word(g.read32(u32(objeto) + 120u));
    c.r[v1].d[0] = objeto;
    g.cycles(4);
    bool repetir;
    do {
        const std::uint32_t fila = c.r[v1].w[0];
        g.write32(fila + 12u, 0u);
        li(c, a0, c.r[a0].w[0] + 8u);
        g.write32(fila + 16u, 0u);
        c.r[v0].d[0] = c.r[a0].sd[0] < 256ll ? 1ull : 0ull;
        g.write32(fila + 20u, 0u);
        g.write32(fila + 24u, 0u);
        g.write32(fila + 28u, 0u);
        g.write32(fila + 32u, 0u);
        g.write32(fila + 36u, 0u);
        g.write32(fila + 40u, 0u);
        g.cycles(12);
        repetir = c.r[v0].d[0] != 0ull;
        li(c, v1, fila + 32u);
        if (repetir) { co_await g.loop(0x001D9550u); }
    } while (repetir);
    g.cycles(2);
    { li(c, a0, 8192u); co_await g.invoke(fn::operator_new_array_00100480, 0x001D9588u); }
    g.write32(u32(objeto), c.r[v0].w[0]);
    li(c, v1, g.read32(u32(objeto)));
    g.write32(u32(objeto) + 4u, c.r[v1].w[0]);
    g.cycles(5);
    g.write32(u32(objeto) + 8u, 0u);
    g.cycles(4);
    { co_return c.r[v0].d[0]; }
}

// dialogue_char_table_binary_search_offset_00144BA0: a0 = objeto, a1 = valor de entrada. Llama por tabla (palabra en (palabra en objeto+16 (tabla_virtual))+32)
// con a0 = objeto; si v0 no es 0 usa la tabla en 0x0040D120, si es 0 la tabla en 0x0040B9C0. Busca por biseccion la clave
// (16 bits bajos de a1) entre las entradas de 4 bytes (16 bits en +0 y en +2); si coincide t0 = 16 bits con signo en
// entrada+2, si no t0 = 0. Llama otra vez por la misma tabla con a0 = objeto; si v0 es 0 retorna t0 con signo de
// 16 bits; si no, suma a eso el 16 bits con signo en 0x0040B9C0 y retorna la suma reducida a 16 bits con signo.
Task dialogue_char_table_binary_search_offset_00144BA0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    std::uint64_t resultado = c.r[a1].d[0];
    std::uint32_t destino = g.read32(c.r[a0].w[0] + tabla_de_caracteres::tabla_virtual);
    destino = g.read32(destino + 32u);
    g.cycles(9);
    { co_await g.invoke(destino, 0x00144BC4u); }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(3);
        li(c, a1, 0x0040D120u);
    } else {
        li(c, a1, dato::tabla_caracteres_dialogo);
        g.cycles(2);
    }
    const std::uint32_t tabla = c.r[a1].w[0];
    std::uint64_t bajo = g.read16(tabla);
    const std::uint64_t clave = resultado & 65535ull;
    std::uint64_t alto = 1;
    c.r[a2].d[0] = bajo;
    c.r[a0].d[0] = clave;
    c.r[t0].d[0] = 0ull;
    c.r[a3].d[0] = alto;
    g.cycles(4);
    bool repetir;
    do {
        const std::uint32_t suma =
            u32(bajo & 65535ull) + u32(alto & 65535ull);
        const std::uint32_t medio = u32(i32(suma) >> 1) & 65535u;
        const std::uint64_t entrada = g.read16(tabla + (medio << 2));
        g.cycles(11);
        if (entrada < clave) {
            alto = (medio + 1u) & 65535u;
            g.cycles(3);
        } else {
            bajo = medio;
            g.cycles(2);
        }
        c.r[a2].d[0] = bajo;
        c.r[a3].d[0] = alto;
        c.r[v1].d[0] = alto & 65535ull;
        c.r[v0].d[0] = c.r[v1].sd[0] < i64(bajo & 65535ull) ? 1ull : 0ull;
        g.cycles(5);
        repetir = c.r[v0].d[0] != 0ull;
        if (repetir) { co_await g.loop(0x00144BF0u); }
    } while (repetir);
    li(c, v0, c.r[v1].w[0] << 2);
    li(c, v1, c.r[a1].w[0] + c.r[v0].w[0]);
    c.r[v0].d[0] = g.read16(c.r[v1].w[0]);
    g.cycles(5);
    if (c.r[a0].d[0] == c.r[v0].d[0]) {
        g.cycles(2);
        c.r[t0].sd[0] = i16(g.read16(c.r[v1].w[0] + 2u));
    }
    std::uint32_t destino2 = g.read32(u32(objeto) + tabla_de_caracteres::tabla_virtual);
    resultado = c.r[t0].d[0] << 48;
    c.r[a0].d[0] = objeto;
    destino2 = g.read32(destino2 + 32u);
    g.cycles(6);
    resultado = u64(i64(resultado) >> 48);
    { co_await g.invoke(destino2, 0x00144C90u); }
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        co_await g.loop(0x00144C70u);
        g.cycles(2);
    } else {
        g.cycles(2);
        li(c, v0, 0x00410000u);
        co_await g.loop(0x00144C60u);
        c.r[v0].sd[0] = i16(g.read16(c.r[v0].w[0] - 17984u));  // dato tabla_caracteres_dialogo
        li(c, v0, u32(resultado) + c.r[v0].w[0]);
        resultado = c.r[v0].d[0] << 48;
        resultado = u64(i64(resultado) >> 48);
        g.cycles(4);
        g.cycles(2);
    }
    c.r[v0].d[0] = resultado;
    g.cycles(5);
    { co_return c.r[v0].d[0]; }
}

// scene_voice_play_on_alternate_channel_001BA270: a0 = objeto, a1 = puntero a una palabra. Alterna el 16 bits en objeto+838 (suma 1 y & 1) y lee la
// palabra
// del vector en objeto+848+4*indice; si no es -1 y es >= 0 llama update_fade_001CF3B0 con a1 = sp+60 sobre la entrada de la
// tabla
// (palabra en objeto+828)+4 (40 bytes por entrada). Luego llama file_id_variant_00154200 y
// stream_player_play_file_001CEAA0
// con la palabra en objeto+828, guarda el resultado en objeto+848+4*indice y si es >= 0 llama
// stream_player_set_volume_001CE8B0 y stream_fade_001CF5B0 con a1 = 0.
// MOD-HOOK: toca la voz de una escena: *a1 = id de archivo, que file_id_variant_00154200 cambia segun la voz elegida (gp-28964, tabla 0x4662D0).
// MOD-HOOK: usa dos canales alternados (objeto+838); la voz anterior se funde y el volumen sale de objeto+860.
Task scene_voice_play_on_alternate_channel_001BA270(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, 0u - 1u);
    const std::uint64_t objeto = c.r[a0].d[0];
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + 838u);
    li(c, v1, c.r[v1].w[0] + 1u);
    c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
    g.write16(c.r[a0].w[0] + 838u, u16(c.r[v1].w[0]));
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + 838u);
    li(c, v1, c.r[v1].w[0] << 2);
    li(c, v1, c.r[v1].w[0] + u32(objeto));
    li(c, v1, g.read32(c.r[v1].w[0] + 848u));
    g.cycles(16);
    const bool distinto = c.r[v1].d[0] != c.r[v0].d[0];
    const std::uint64_t puntero = c.r[a1].d[0];
    bool a0_leido = false;
    if (distinto) {
        g.write32(c.r[sp].w[0] + 60u, 0u);
        c.r[v1].d[0] = g.read16(u32(objeto) + 838u);
        li(c, v1, c.r[v1].w[0] << 2);
        li(c, v1, c.r[v1].w[0] + u32(objeto));
        li(c, a0, g.read32(c.r[v1].w[0] + 848u));
        g.cycles(7);
        const bool negativo = c.r[a0].sd[0] < 0;
        li(c, v0, g.read32(u32(objeto) + 828u));
        if (negativo) {
            co_await g.loop(0x001BA2B0u);
        } else {
            li(c, v0, g.read32(c.r[v0].w[0] + 4u));
            li(c, v1, c.r[a0].w[0] << 2);
            li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
            li(c, a1, c.r[sp].w[0] + 60u);
            li(c, v1, c.r[v1].w[0] << 3);
            g.cycles(7);
            { li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]); co_await g.invoke(fn::update_fade_001CF3B0, 0x001BA340u); }
            g.cycles(2);
            { li(c, a0, g.read32(u32(puntero))); co_await g.loop(0x001BA2B4u); }
            a0_leido = true;
        }
    }
    if (!a0_leido) {
        li(c, a0, g.read32(u32(puntero)));
        g.cycles(1);
    }
    c.r[a1].sd[0] = i32(0x00460000u);
    c.r[a2].d[0] = g.read16(c.r[gp].w[0] - gp_::idioma_voces);
    g.cycles(4);
    { li(c, a1, c.r[a1].w[0] + 25296u); co_await g.invoke(fn::file_id_variant_00154200, 0x001BA2C4u); }
    li(c, a0, g.read32(u32(objeto) + 828u));
    g.cycles(3);
    { c.r[a1].d[0] = c.r[v0].d[0]; co_await g.invoke(fn::stream_player_play_file_001CEAA0, 0x001BA2D0u); }
    c.r[v1].d[0] = g.read16(u32(objeto) + 838u);
    li(c, v1, c.r[v1].w[0] << 2);
    li(c, v1, c.r[v1].w[0] + u32(objeto));
    g.write32(c.r[v1].w[0] + 848u, c.r[v0].w[0]);
    c.r[v1].d[0] = g.read16(u32(objeto) + 838u);
    c.f[12] = g.read32(u32(objeto) + 860u);
    const std::uint64_t palabra_828 = word(g.read32(u32(objeto) + 828u));
    li(c, v1, c.r[v1].w[0] << 2);
    li(c, v1, c.r[v1].w[0] + u32(objeto));
    const std::uint64_t palabra_848 = word(g.read32(c.r[v1].w[0] + 848u));
    g.cycles(12);
    if (i64(palabra_848) >= 0) {
        c.r[a0].d[0] = palabra_828;
        g.cycles(3);
        { c.r[a1].d[0] = palabra_848; co_await g.invoke(fn::stream_player_set_volume_001CE8B0, 0x001BA354u); }
        li(c, v0, g.read32(u32(palabra_828) + 4u));
        li(c, v1, u32(palabra_848) << 2);
        li(c, v1, c.r[v1].w[0] + u32(palabra_848));
        c.r[a1].d[0] = 0ull;
        li(c, v1, c.r[v1].w[0] << 3);
        c.f[12] = 0u;
        g.cycles(8);
        { li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]); co_await g.invoke(fn::stream_fade_001CF5B0, 0x001BA374u); }
        g.cycles(2);
        co_await g.loop(0x001BA300u);
    }
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// scene_player_check_all_entries_idle_001BBD80: lee palabras en (objeto+1024 (lista_nodos_activos))->+20 y ((objeto+1024)->+16)->+8, llama a
// entries_idle_001CE750 con la palabra en objeto+828 y recorre la lista (siguiente en +8) llamando a la tabla +24; luego usa las palabras en
// objeto+160/+252/+364.
Task scene_player_check_all_entries_idle_001BBD80(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino;
    const std::uint64_t objeto = c.r[a0].d[0];
    li(c, v0, g.read32(c.r[a0].w[0] + reproductor_escena_2::lista_nodos_activos));
    std::uint64_t actual = word(g.read32(c.r[v0].w[0] + 20u));
    li(c, v0, g.read32(c.r[v0].w[0] + 16u));
    std::uint64_t limite = word(g.read32(c.r[v0].w[0] + 8u));
    g.cycles(12);
    li(c, a0, g.read32(c.r[a0].w[0] + 828u));
    co_await g.invoke(fn::entries_idle_001CE750, 0x001BBDB0u);
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    actual = actual << 32;
    c.r[v0].d[0] = limite << 32;
    actual = u64(i64(actual) >> 32);
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
    g.cycles(6);
    if (actual != c.r[v0].d[0]) {
        bool repetir;
        do {
            c.r[v0].d[0] = actual << 32;
            c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
            li(c, v0, g.read32(c.r[v0].w[0] + 16u));
            li(c, v0, g.read32(c.r[v0].w[0] + 28u));
            li(c, a0, g.read32(c.r[v0].w[0] + 12u));
            destino = g.read32(c.r[a0].w[0] + 16u);
            destino = g.read32(destino + 24u);
            g.cycles(9);
            co_await g.invoke(destino, 0x001BBDF4u);
            g.cycles(2);
            if (c.r[v0].d[0] == 0ull) {
                g.cycles(2);
                c.r[v0].d[0] = 0ull;
                g.cycles(6);
                co_return c.r[v0].d[0];
            }
            c.r[v1].d[0] = actual << 32;
            c.r[v0].d[0] = limite << 32;
            c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
            c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
            actual = word(g.read32(c.r[v1].w[0] + 8u));
            g.cycles(7);
            repetir = actual != c.r[v0].d[0];
            if (repetir) { co_await g.loop(0x001BBDD0u); }
        } while (repetir);
    }
    li(c, a0, g.read32(u32(objeto) + 160u));
    destino = g.read32(c.r[a0].w[0] + 40u);
    destino = g.read32(destino + 112u);
    g.cycles(5);
    co_await g.invoke(destino, 0x001BBE34u);
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(u32(objeto) + 252u));
    destino = g.read32(c.r[a0].w[0] + 768u);
    destino = g.read32(destino + 404u);
    g.cycles(5);
    co_await g.invoke(destino, 0x001BBE60u);
    g.cycles(2);
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
    } else {
        li(c, a0, g.read32(u32(objeto) + 364u));
        destino = g.read32(c.r[a0].w[0] + 16u);
        destino = g.read32(destino + 24u);
        g.cycles(5);
        co_await g.invoke(destino, 0x001BBE84u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// scene_music_crossfade_to_new_track_001BA420: a0 = objeto, a1 = puntero, a2 = tercer argumento. Pone en la media palabra en objeto+836 el valor
// (esa media palabra + 1) & 1. Si la palabra en objeto+840+4*(media palabra en objeto+836) no es -1: escribe 0 en
// sp+92 y, si la palabra en esa posicion no es negativa, llama update_fade_001CF3B0 con a0 = (palabra en (palabra en
// objeto+828)+4)+40*palabra, a1 = sp+92. Llama stream_player_play_file_001CEAA0 con a0 = palabra en objeto+828 y a1
// = palabra en (palabra en a1) y guarda v0 en objeto+840+4*(media palabra en objeto+836). Pone f12 = palabra en
// objeto+856 (el valor de f12 al llegar al primer if se guarda aparte). Si la palabra en objeto+840+4*(media
// palabra en objeto+836) no es negativa llama stream_set_volume_scaled_001CE930 (a0 = palabra en objeto+828, a1 = esa palabra) y luego
// stream_fade_001CF5B0 con a0 = (palabra en (palabra en objeto+828)+4)+40*palabra, a1 = a2, f12 = valor de f12 de la
// entrada. Retorna v0.
Task scene_music_crossfade_to_new_track_001BA420(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t arg2 = c.r[a2].d[0];
    const std::uint64_t puntero = c.r[a1].d[0];
    std::uint64_t objeto = c.r[a0].d[0];
    li(c, v0, 0u - 1u);
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + 836u);
    li(c, v1, c.r[v1].w[0] + 1u);
    c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
    g.write16(c.r[a0].w[0] + 836u, u16(c.r[v1].w[0]));
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + 836u);
    li(c, v1, c.r[v1].w[0] << 2);
    li(c, v1, c.r[v1].w[0] + u32(objeto));
    li(c, v1, g.read32(c.r[v1].w[0] + 840u));
    g.cycles(20);
    const std::uint32_t f12_entrada = c.f[12];
    bool omitir_lectura = false;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        g.write32(c.r[sp].w[0] + 92u, 0u);
        c.r[v1].d[0] = g.read16(u32(objeto) + 836u);
        li(c, v1, c.r[v1].w[0] << 2);
        li(c, v1, c.r[v1].w[0] + u32(objeto));
        li(c, a0, g.read32(c.r[v1].w[0] + 840u));
        g.cycles(7);
        li(c, v0, g.read32(u32(objeto) + 828u));
        if (c.r[a0].sd[0] < 0) {
            co_await g.loop(0x001BA470u);
        } else {
            li(c, v0, g.read32(c.r[v0].w[0] + 4u));
            li(c, v1, c.r[a0].w[0] << 2);
            li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
            li(c, a1, c.r[sp].w[0] + 92u);
            li(c, v1, c.r[v1].w[0] << 3);
            g.cycles(7);
            { li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]); co_await g.invoke(fn::update_fade_001CF3B0, 0x001BA4ECu); }
            g.cycles(2);
            li(c, a0, g.read32(u32(objeto) + 828u));
            co_await g.loop(0x001BA474u);
            omitir_lectura = true;
        }
    }
    if (!omitir_lectura) {
        li(c, a0, g.read32(u32(objeto) + 828u));
        g.cycles(1);
    }
    g.cycles(2);
    { li(c, a1, g.read32(u32(puntero))); co_await g.invoke(fn::stream_player_play_file_001CEAA0, 0x001BA47Cu); }
    c.r[v1].d[0] = g.read16(u32(objeto) + 836u);
    li(c, v1, c.r[v1].w[0] << 2);
    li(c, v1, c.r[v1].w[0] + u32(objeto));
    g.write32(c.r[v1].w[0] + 840u, c.r[v0].w[0]);
    c.r[v1].d[0] = g.read16(u32(objeto) + 836u);
    c.f[12] = g.read32(u32(objeto) + 856u);
    const std::uint64_t cola = word(g.read32(u32(objeto) + 828u));
    li(c, v1, c.r[v1].w[0] << 2);
    li(c, v1, c.r[v1].w[0] + u32(objeto));
    const std::uint64_t ranura = word(g.read32(c.r[v1].w[0] + 840u));
    g.cycles(12);
    if (i64(ranura) >= 0) {
        c.r[a0].d[0] = cola;
        g.cycles(3);
        { c.r[a1].d[0] = ranura; co_await g.invoke(fn::stream_set_volume_scaled_001CE930, 0x001BA500u); }
        li(c, v0, g.read32(u32(cola) + 4u));
        li(c, v1, u32(ranura) << 2);
        li(c, v1, c.r[v1].w[0] + u32(ranura));
        c.r[a1].d[0] = arg2;
        li(c, v1, c.r[v1].w[0] << 3);
        c.f[12] = f12_entrada;
        g.cycles(8);
        { li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]); co_await g.invoke(fn::stream_fade_001CF5B0, 0x001BA520u); }
        g.cycles(2);
        co_await g.loop(0x001BA4ACu);
    }
    g.cycles(2);
    g.cycles(6);
    { co_return c.r[v0].d[0]; }
}

// scene_player_dispatch_state_sweep_files_001BA7D0: a0 = objeto. Segun la palabra en objeto+1816 (estado): 1 llama scene_player_run_script_coroutine_001BADE0,
// 2 llama scene_player_update_fade_and_teardown_001BA8F0, 0 llama scene_player_load_start_close_step_001BAB70, 3 no llama; con otro valor salta a leer
// la palabra en gp-29056 sin ciclo extra. Si esa palabra no es 0 recorre 24 entradas de 20 bytes desde la palabra en gp-29060: si la palabra en entrada+0 no es
// 0 llama por tabla (palabra -> +16 -> +24); si devuelve 0 llama file_name_by_id_00154760 con la palabra en entrada+8, por tabla (+16 ->
// +28)
// y, si la palabra en entrada+0 sigue sin ser 0, por tabla (+16 -> +8) con a1 = 1; escribe 0 en entrada+0.
Task scene_player_dispatch_state_sweep_files_001BA7D0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t temp9 = c.r[t9].w[0];
    li(c, v1, estado_reproductor::inactivo);
    li(c, a1, g.read32(c.r[a0].w[0] + reproductor_escena_2::estado));
    g.cycles(9);
    bool v1_leido = false;
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        li(c, v1, estado_reproductor::fundido_salida);
        g.cycles(3);
        if (c.r[a1].d[0] != c.r[v1].d[0]) {
            li(c, v1, estado_reproductor::ejecutar_guion);
            g.cycles(3);
            if (c.r[a1].d[0] != c.r[v1].d[0]) {
                g.cycles(2);
                if (c.r[a1].d[0] != estado_reproductor::preparar_escena) {
                    g.cycles(2);
                    li(c, v1, g.read32(c.r[gp].w[0] - gp_::contador_ranuras_archivo_escena));
                    v1_leido = true;
                } else {
                    g.cycles(2);
                    { co_await g.invoke(fn::scene_player_load_start_close_step_001BAB70, 0x001BA824u); }
                    g.cycles(2);
                }
            } else {
                g.cycles(2);
                { co_await g.invoke(fn::scene_player_run_script_coroutine_001BADE0, 0x001BA834u); }
                g.cycles(2);
            }
        } else {
            g.cycles(2);
            { co_await g.invoke(fn::scene_player_update_fade_and_teardown_001BA8F0, 0x001BA844u); }
        }
    }
    if (!v1_leido) {
        li(c, v1, g.read32(c.r[gp].w[0] - gp_::contador_ranuras_archivo_escena));
        g.cycles(1);
    }
    g.cycles(2);
    if (c.r[v1].d[0] != 0ull) {
        std::uint64_t indice = 0ull;
        std::uint64_t desplazamiento = 0ull;
        g.cycles(2);
        bool repetir;
        do {
            li(c, v1, g.read32(c.r[gp].w[0] - gp_::puntero_tabla_ranuras_de_escena));
            const std::uint32_t entrada = c.r[v1].w[0] + u32(desplazamiento);
            li(c, a0, g.read32(entrada));
            g.cycles(5);
            if (c.r[a0].d[0] != 0ull) {
                temp9 = g.read32(c.r[a0].w[0] + 16u);
                temp9 = g.read32(temp9 + 24u);
                g.cycles(4);
                { const std::uint32_t t = temp9; co_await g.invoke(t, 0x001BA87Cu); }
                g.cycles(2);
                if (c.r[v0].d[0] == 0ull) {
                    g.cycles(2);
                    { li(c, a0, g.read32(entrada + 8u)); co_await g.invoke(fn::file_name_by_id_00154760, 0x001BA88Cu); }
                    li(c, a0, g.read32(entrada));
                    temp9 = g.read32(c.r[a0].w[0] + 16u);
                    temp9 = g.read32(temp9 + 28u);
                    g.cycles(5);
                    { const std::uint32_t t = temp9; co_await g.invoke(t, 0x001BA8A0u); }
                    li(c, a0, g.read32(entrada));
                    g.cycles(3);
                    if (c.r[a0].d[0] != 0ull) {
                        temp9 = g.read32(c.r[a0].w[0] + 16u);
                        temp9 = g.read32(temp9 + 8u);
                        g.cycles(4);
                        { const std::uint32_t t = temp9; li(c, a1, 1u); co_await g.invoke(t, 0x001BA8BCu); }
                        g.cycles(1);
                    }
                    g.write32(entrada, 0u);
                    g.cycles(2);
                }
            }
            indice = word(u32(indice) + 1u);
            c.r[v1].d[0] = i64(indice) < 24ll ? 1ull : 0ull;
            g.cycles(4);
            repetir = c.r[v1].d[0] != 0ull;
            desplazamiento = word(u32(desplazamiento) + 20u);
            if (repetir) { co_await g.loop(0x001BA858u); }
        } while (repetir);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// destruct_001402F0: escribe vtablas y desplazamientos en objeto+8/+216/+220 y en el bloque de la palabra en objeto+12
// (offsets 16 y 20), dos veces; llama a la tabla +24, a text_window_destroy_with_sprite_00153970 con a1=0 y, si arg1 (16 bits con signo) > 0, a
// operator_delete_00100400.
Task destruct_001402F0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino;
    const std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(7);
    const std::uint64_t arg1 = c.r[a1].d[0];
    if (objeto == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = objeto;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    c.r[v0].sd[0] = i32(0x004C0000u);
    c.r[a3].sd[0] = i32(0x004C0000u);
    li(c, v0, c.r[v0].w[0] - 25984u);  // dato tv_ventana_de_texto_4b9a80
    c.r[a1].sd[0] = i32(0x004C0000u);
    g.write32(u32(objeto) + ventana_de_texto_4b9a80::tabla_virtual, c.r[v0].w[0]);
    c.r[v1].sd[0] = i32(0x004C0000u);
    li(c, a2, g.read32(u32(objeto) + ventana_de_texto_4b9a80::puntero_base_virtual));
    li(c, a3, c.r[a3].w[0] - 25844u);
    li(c, a1, c.r[a1].w[0] - 25936u);  // dato tv_ventana_de_texto_4b9a80_en_216
    li(c, v1, c.r[v1].w[0] - 25916u);  // dato tv_ventana_de_texto_4b9a80_en_220
    li(c, v0, u32(objeto) + ventana_de_texto_4b9a80::base_virtual);
    g.write32(c.r[a2].w[0] + 16u, c.r[a3].w[0]);
    g.write32(u32(objeto) + ventana_de_texto_4b9a80::tabla_virtual_secundaria, c.r[a1].w[0]);
    g.write32(u32(objeto) + ventana_de_texto_4b9a80::tabla_virtual_terciaria, c.r[v1].w[0]);
    li(c, v1, g.read32(u32(objeto) + ventana_de_texto_4b9a80::puntero_base_virtual));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.cycles(18);
    g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
    c.r[v0].sd[0] = i32(0x004C0000u);
    c.r[a3].sd[0] = i32(0x004C0000u);
    li(c, v0, c.r[v0].w[0] - 25296u);  // dato tv_ventana_de_texto_4b9d30
    c.r[a1].sd[0] = i32(0x004C0000u);
    g.write32(u32(objeto) + ventana_de_texto_4b9a80::tabla_virtual, c.r[v0].w[0]);
    c.r[v1].sd[0] = i32(0x004C0000u);
    li(c, a2, g.read32(u32(objeto) + ventana_de_texto_4b9a80::puntero_base_virtual));
    li(c, a3, c.r[a3].w[0] - 25156u);
    li(c, a1, c.r[a1].w[0] - 25248u);  // dato tv_ventana_de_texto_4b9d30_en_216
    li(c, v1, c.r[v1].w[0] - 25228u);  // dato tv_ventana_de_texto_4b9d30_en_220
    li(c, v0, u32(objeto) + 488u);
    g.write32(c.r[a2].w[0] + 16u, c.r[a3].w[0]);
    g.write32(u32(objeto) + ventana_de_texto_4b9a80::tabla_virtual_secundaria, c.r[a1].w[0]);
    g.write32(u32(objeto) + ventana_de_texto_4b9a80::tabla_virtual_terciaria, c.r[v1].w[0]);
    li(c, v1, g.read32(u32(objeto) + ventana_de_texto_4b9a80::puntero_base_virtual));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
    destino = g.read32(c.r[a0].w[0] + 8u);
    destino = g.read32(destino + 24u);
    g.cycles(21);
    co_await g.invoke(destino, 0x001403A8u);
    c.r[a0].d[0] = objeto;
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::text_window_destroy_with_sprite_00153970, 0x001403B4u);
    g.cycles(2);
    g.cycles(2);
    if (arg1 == 0ull) {
        co_await g.loop(0x001403E0u);
    } else {
        g.cycles(2);
        li(c, a0, u32(objeto) + ventana_de_texto_4b9a80::base_virtual);
        co_await g.loop(0x001403BCu);
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            c.r[v0].sd[0] = i32(0x004C0000u);
            li(c, v0, c.r[v0].w[0] - 26128u);  // dato tv_objeto_base_desmontable
            g.write32(u32(objeto) + ventana_de_texto_4b9a80::tabla_virtual_miembro, c.r[v0].w[0]);
            destino = g.read32(c.r[a0].w[0] + 16u);
            destino = g.read32(destino + 12u);
            g.cycles(7);
            co_await g.invoke(destino, 0x001403E0u);
        }
    }
    c.r[v0].d[0] = arg1 << 48;
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 48);
    g.cycles(4);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        c.r[a0].d[0] = objeto;
        co_await g.invoke(fn::operator_delete_00100400, 0x001403F8u);
    }
    g.cycles(2);
    c.r[v0].d[0] = objeto;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// dialogue_glyphs_call_method24_each_00143CA0: llama dos veces a task_finish_state_after_2_frames_0013EE30 con la palabra en objeto+12 (se acepta resultado 3 o
// 0); si el byte en objeto+464 (hay_glifos) no es 0 llama a la tabla +24 de cada elemento de 384 bytes (cantidad: media palabra en
// +472).
Task dialogue_glyphs_call_method24_each_00143CA0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino;
    const std::uint64_t objeto = c.r[a0].d[0];
    std::uint64_t resultado = 1ull;
    li(c, a0, g.read32(c.r[a0].w[0] + glifos_dialogo_consulta::puntero_base_virtual));
    g.cycles(12);
    std::uint64_t valor = 0ull;
    co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00143CD0u);
    li(c, v1, 3u);
    g.cycles(3);
    bool salta = false;
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            salta = true;
        }
    }
    if (!salta) {
        valor = 1ull;
        g.cycles(1);
    }
    g.cycles(2);
    if (valor == 0ull) {
        resultado = 0ull;
        g.cycles(1);
    }
    li(c, a0, g.read32(u32(objeto) + glifos_dialogo_consulta::puntero_base_virtual));
    g.cycles(3);
    valor = 0ull;
    co_await g.invoke(fn::task_finish_state_after_2_frames_0013EE30, 0x00143D08u);
    li(c, v1, 3u);
    g.cycles(3);
    salta = false;
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            salta = true;
        }
    }
    if (!salta) {
        valor = 1ull;
        g.cycles(1);
    }
    g.cycles(2);
    if (valor == 0ull) {
        resultado = 0ull;
        g.cycles(1);
    }
    c.r[v0].d[0] = g.read8(u32(objeto) + glifos_dialogo_consulta::hay_glifos);
    g.cycles(3);
    bool todos = true;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = g.read16(u32(objeto) + glifos_dialogo_consulta::cantidad_glifos);
        const bool hay = 0ll < c.r[v0].sd[0];
        g.cycles(4);
        if (hay) {
            std::uint32_t desplazamiento = 0u;
            std::int32_t contador = 0;
            g.cycles(1);
            bool repetir;
            do {
                li(c, v0, g.read32(u32(objeto) + glifos_dialogo_consulta::arreglo_glifos));
                li(c, v0, c.r[v0].w[0] + desplazamiento);
                li(c, a0, g.read32(c.r[v0].w[0] + 12u));
                destino = g.read32(c.r[a0].w[0] + 16u);
                destino = g.read32(destino + 24u);
                g.cycles(7);
                co_await g.invoke(destino, 0x00143D70u);
                g.cycles(2);
                if (c.r[v0].d[0] == 0ull) {
                    todos = false;
                    g.cycles(2);
                }
                c.r[v0].d[0] = g.read16(u32(objeto) + glifos_dialogo_consulta::cantidad_glifos);
                contador = contador + 1;
                c.r[v0].d[0] = i64(contador) < c.r[v0].sd[0] ? 1ull : 0ull;
                g.cycles(5);
                repetir = c.r[v0].d[0] != 0ull;
                desplazamiento = desplazamiento + 384u;
                if (repetir) { co_await g.loop(0x00143D54u); }
            } while (repetir);
            g.cycles(2);
        }
    }
    g.cycles(2);
    if (todos) {
        co_await g.loop(0x00143D9Cu);
    } else {
        g.cycles(2);
        resultado = 0ull;
        co_await g.loop(0x00143D9Cu);
    }
    g.cycles(2);
    c.r[v0].d[0] = resultado;
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// dialogue_char_width_lookup_001442E0: a0 = objeto, a1 = clave. Elige la tabla en 0x410000-12000 si el bit 0 del byte en objeto+408 es 1, y en
// 0x410000-17984 si es 0. Hace una busqueda binaria de la clave (a1 & 65535) sobre las entradas de 4 bytes (16 bits
// clave,
// 16 bits valor con signo) de la tabla; si la encuentra toma el valor, si no 0. Con la tabla de -12000 suma el 16 bits
// con signo en 0x410000-17984. Llama get_game_001363C0 y calcula con las palabras en (palabra de get_game)+0 y +4 y las
// tablas de la palabra en +20 y +24 un valor flotante en f0 (cvt_s_w del 16 bits en +36 desplazado 1).
// MOD-HOOK: letra (a1, 16 bits) -> glifo por busqueda binaria en la tabla 0x40B9C0 (0x40D120 si el bit 0 de a0+408 esta puesto).
// MOD-HOOK: f0 = mitad del u16 +36 del registro del glifo (ancho usado en el texto); tocar aca cambia letras y separacion.
Task dialogue_char_width_lookup_001442E0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t asm_tmp;
    c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 408u);
    c.r[a3].d[0] = c.r[v0].d[0] & 1ull;
    g.cycles(7);
    if (c.r[a3].d[0] != 0ull) {
        c.r[a2].sd[0] = i32(0x00410000u);
        g.cycles(3);
        li(c, a2, c.r[a2].w[0] - 12000u);
    } else {
        c.r[a2].sd[0] = i32(0x00410000u);
        li(c, a2, c.r[a2].w[0] - 17984u);  // dato tabla_caracteres_dialogo
        g.cycles(2);
    }
    c.r[a0].d[0] = c.r[a1].d[0] & 65535ull;
    c.r[t1].d[0] = 0ull;
    c.r[a1].d[0] = g.read16(c.r[a2].w[0]);
    c.r[t0].d[0] = 1ull;
    g.cycles(4);
    bool repetir;
    do {
        c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[t0].d[0] & 65535ull;
        li(c, v0, c.r[v1].w[0] + c.r[v0].w[0]);
        li(c, v0, u32(i32(c.r[v0].w[0]) >> 1));
        c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
        li(c, v0, c.r[v1].w[0] << 2);
        li(c, v0, c.r[a2].w[0] + c.r[v0].w[0]);
        c.r[v0].d[0] = g.read16(c.r[v0].w[0]);
        asm_tmp = c.r[v0].sd[0] < c.r[a0].sd[0] ? 1ull : 0ull;
        g.cycles(11);
        if (asm_tmp != 0ull) {
            li(c, v0, c.r[v1].w[0] + 1u);
            g.cycles(3);
            c.r[t0].d[0] = c.r[v0].d[0] & 65535ull;
        } else {
            c.r[a1].d[0] = c.r[v1].d[0];
            g.cycles(2);
        }
        c.r[v1].d[0] = c.r[t0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[a1].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
        g.cycles(5);
        repetir = c.r[v0].d[0] != 0ull;
        if (repetir) { co_await g.loop(0x00144320u); }
    } while (repetir);
    li(c, v0, c.r[v1].w[0] << 2);
    li(c, v1, c.r[a2].w[0] + c.r[v0].w[0]);
    c.r[v0].d[0] = g.read16(c.r[v1].w[0]);
    g.cycles(5);
    if (c.r[a0].d[0] == c.r[v0].d[0]) {
        c.r[t1].sd[0] = i16(g.read16(c.r[v1].w[0] + 2u));
        g.cycles(1);
    }
    std::uint64_t valor = c.r[t1].d[0] << 48;
    c.r[v0].d[0] = 0ull < c.r[a3].d[0] ? 1ull : 0ull;
    g.cycles(4);
    const bool sin_suma = c.r[v0].d[0] == 0ull;
    valor = u64(i64(valor) >> 48);
    if (!sin_suma) {
        c.r[v0].sd[0] = i32(0x00410000u);
        c.r[v0].sd[0] = i16(g.read16(c.r[v0].w[0] - 17984u));  // dato tabla_caracteres_dialogo
        li(c, v0, u32(valor) + c.r[v0].w[0]);
        valor = c.r[v0].d[0] << 48;
        valor = u64(i64(valor) >> 48);
        g.cycles(5);
    }
    g.cycles(2);
    { co_await g.invoke(fn::get_game_001363C0, 0x001443B8u); }
    li(c, v1, g.read32(c.r[v0].w[0]));
    c.f[0] = g.read32(c.r[v1].w[0] + 4u);
    c.r[v0].d[0] = valor << 48;
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 48);
    const std::uint32_t palabra_v1 = g.read32(c.r[v1].w[0]);
    li(c, a0, c.r[v0].w[0] << 2);
    g.write32(c.r[sp].w[0] + 44u, c.f[0]);
    li(c, v0, g.read32(c.r[sp].w[0] + 44u));
    g.write32(c.r[sp].w[0] + 40u, palabra_v1);
    li(c, v1, g.read32(c.r[v0].w[0] + 20u));
    li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
    li(c, v0, g.read32(c.r[v0].w[0] + 24u));
    li(c, v1, g.read32(c.r[v1].w[0]));
    li(c, v0, c.r[v0].w[0] + c.r[v1].w[0]);
    c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 36u);
    li(c, v0, u32(i32(c.r[v0].w[0]) >> 1));
    c.f[0] = c.r[v0].w[0];
    c.f[0] = fp::cvt_s_w(c.f[0]);
    g.cycles(23);
    co_return c.r[v0].d[0];
}

// dialogue_glyphs_apply_value_and_visibility_00143EA0: a0 = objeto, a1 = valor. Llama notify_0014B9A0. Si el byte en objeto+464 (hay_glifos) no es 0 y el 16
// bits con signo en objeto+472 (cantidad) es mayor que 0: recorre cantidad elementos de 384 bytes desde la palabra en objeto+480 (arreglo_glifos) y llama
// por tabla (palabra en (palabra en elemento+8)+112) con a0 = elemento y a1 = valor. Despues, si el byte en objeto+464
// sigue sin ser 0 y cantidad es mayor que 0, recorre de nuevo los elementos de 384 bytes (junto con bytes de 48 en 48
// desde la palabra en objeto+484 (entradas_glifos)): llama por tabla (palabra en (palabra en (palabra en elemento+12)+16)+28) con
// a0 = palabra en elemento+12 y a1 = 0 si el byte es distinto de 0, o a1 = 1 si es 0. Al final escribe 0 en el byte
// (palabra en objeto+12)+8 y 1 en la palabra en objeto+12. Retorna v0.
Task dialogue_glyphs_apply_value_and_visibility_00143EA0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    std::uint64_t desplazamiento = c.r[s1].d[0];
    std::uint64_t indice = c.r[s2].d[0];
    std::uint64_t valor = c.r[a1].d[0];
    g.cycles(9);
    co_await g.invoke(fn::notify_0014B9A0, 0x00143EC4u);
    c.r[v1].d[0] = g.read8(u32(objeto) + glifos_dialogo_visibles::hay_glifos);
    g.cycles(3);
    if (c.r[v1].d[0] != 0ull) {
        c.r[a0].d[0] = g.read16(u32(objeto) + glifos_dialogo_visibles::cantidad_glifos);
        c.r[v1].d[0] = 0ll < c.r[a0].sd[0] ? 1ull : 0ull;
        g.cycles(4);
        const bool hay_cantidad = c.r[v1].d[0] != 0ull;
        indice = 0ull;
        if (hay_cantidad) {
            desplazamiento = 0ull;
            g.cycles(1);
            bool repetir_a;
            do {
                li(c, v0, g.read32(u32(objeto) + glifos_dialogo_visibles::arreglo_glifos));
                li(c, a0, c.r[v0].w[0] + u32(desplazamiento));
                metodo = g.read32(c.r[a0].w[0] + 8u);
                metodo = g.read32(metodo + 112u);
                g.cycles(6);
                { const std::uint32_t destino = metodo; c.r[a1].d[0] = valor; co_await g.invoke(destino, 0x00143FA0u); }
                c.r[a0].d[0] = g.read16(u32(objeto) + glifos_dialogo_visibles::cantidad_glifos);
                indice = word(u32(indice) + 1u);
                c.r[v1].d[0] = i64(indice) < c.r[a0].sd[0] ? 1ull : 0ull;
                g.cycles(5);
                repetir_a = c.r[v1].d[0] != 0ull;
                desplazamiento = word(u32(desplazamiento) + 384u);
                if (repetir_a) { co_await g.loop(0x00143F88u); }
            } while (repetir_a);
            g.cycles(2);
            c.r[v1].d[0] = g.read8(u32(objeto) + glifos_dialogo_visibles::hay_glifos);
            co_await g.loop(0x00143EE4u);
        } else {
            c.r[v1].d[0] = g.read8(u32(objeto) + glifos_dialogo_visibles::hay_glifos);
            g.cycles(1);
        }
        g.cycles(2);
        if (c.r[v1].d[0] != 0ull) {
            const bool hay_cantidad_b = 0ll < c.r[a0].sd[0];
            g.cycles(3);
            std::uint64_t contador = 0ull;
            if (hay_cantidad_b) {
                indice = 0ull;
                desplazamiento = 0ull;
                g.cycles(2);
                bool repetir_b;
                do {
                    li(c, v0, g.read32(u32(objeto) + glifos_dialogo_visibles::entradas_glifos));
                    li(c, v0, c.r[v0].w[0] + u32(indice));
                    c.r[v0].d[0] = g.read8(c.r[v0].w[0]);
                    g.cycles(5);
                    if (c.r[v0].d[0] != 0ull) {
                        li(c, v0, g.read32(u32(objeto) + glifos_dialogo_visibles::arreglo_glifos));
                        li(c, v0, c.r[v0].w[0] + u32(desplazamiento));
                        li(c, a0, g.read32(c.r[v0].w[0] + 12u));
                        metodo = g.read32(c.r[a0].w[0] + 16u);
                        metodo = g.read32(metodo + 28u);
                        g.cycles(7);
                        { const std::uint32_t destino = metodo; c.r[a1].d[0] = 0ull; co_await g.invoke(destino, 0x00143F30u); }
                        g.cycles(2);
                    } else {
                        li(c, v0, g.read32(u32(objeto) + glifos_dialogo_visibles::arreglo_glifos));
                        li(c, v0, c.r[v0].w[0] + u32(desplazamiento));
                        li(c, a0, g.read32(c.r[v0].w[0] + 12u));
                        metodo = g.read32(c.r[a0].w[0] + 16u);
                        metodo = g.read32(metodo + 28u);
                        g.cycles(7);
                        { const std::uint32_t destino = metodo; li(c, a1, 1u); co_await g.invoke(destino, 0x00143F54u); }
                        g.cycles(1);
                    }
                    c.r[v1].d[0] = g.read16(u32(objeto) + glifos_dialogo_visibles::cantidad_glifos);
                    contador = word(u32(contador) + 1u);
                    indice = word(u32(indice) + 48u);
                    c.r[v1].d[0] = i64(contador) < c.r[v1].sd[0] ? 1ull : 0ull;
                    g.cycles(6);
                    repetir_b = c.r[v1].d[0] != 0ull;
                    desplazamiento = word(u32(desplazamiento) + 384u);
                    if (repetir_b) { co_await g.loop(0x00143F00u); }
                } while (repetir_b);
            }
        }
    }
    li(c, a0, g.read32(u32(objeto) + glifos_dialogo_visibles::puntero_base_virtual));
    li(c, v1, 1u);
    g.write8(c.r[a0].w[0] + 8u, u8(0u));
    g.cycles(5);
    g.write32(c.r[a0].w[0], c.r[v1].w[0]);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// scene_script_read_command_001D8D50: a0 = objeto, a1 = argumento. Lee 4 bytes consecutivos desde la palabra en
// objeto+0 (avanzando esa palabra 1 byte por lectura): b0..b3. Toma la palabra en 0x003E0020+4*((b0<<8)+b1) y la
// guarda como parametro_a, y parametro_b = b3+(b2<<8). Mientras scene_script_read_argument_001D9090(objeto, argumento) devuelva v0 distinto
// de 0 encadena: la primera vez guarda v0 en primero, y en cada vuelta, si ultimo no es 0, escribe v0 en
// ultimo+4; ultimo = v0. Luego reserva 24 bytes con operator_new_00100590 y, si v0 no es 0, inicializa el bloque:
// +8 = 0x004BFBF0, +0 = 0, +4 = 0, +8 = 0x004BF640, +12 = parametro_a, +16 = parametro_b, +20 = primero y al final
// +0 = 225.
Task scene_script_read_command_001D8D50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t argumento = c.r[a1].d[0];
    const std::uint32_t cursor_objeto = c.r[a0].w[0];
    std::uint64_t primero = 0;
    std::uint64_t ultimo = 0;
    const std::uint32_t cursor0 = g.read32(cursor_objeto);
    g.write32(cursor_objeto, cursor0 + 1u);
    const std::uint32_t byte0 = g.read8(cursor0);
    const std::uint32_t cursor1 = g.read32(cursor_objeto);
    g.write32(cursor_objeto, cursor1 + 1u);
    const std::uint32_t byte1 = g.read8(cursor1);
    const std::uint32_t cursor2 = g.read32(cursor_objeto);
    g.write32(cursor_objeto, cursor2 + 1u);
    const std::uint32_t byte2 = g.read8(cursor2);
    const std::uint32_t cursor3 = g.read32(cursor_objeto);
    g.write32(cursor_objeto, cursor3 + 1u);
    const std::uint32_t byte3 = g.read8(cursor3);
    const std::uint32_t entrada = dato::tabla_ordenes_guion + (((byte1 + (byte0 << 8)) << 2));
    const std::uint32_t parametro_a = g.read32(entrada);
    const std::uint32_t parametro_b = byte3 + (byte2 << 8);
    li(c, v0, entrada);
    li(c, v1, byte2 << 8);
    li(c, a2, cursor3);
    g.cycles(37);
    for (;;) {
        c.r[a0].d[0] = objeto;
        g.cycles(3);
        { c.r[a1].d[0] = argumento; co_await g.invoke(fn::scene_script_read_argument_001D9090, 0x001D8DF0u); }
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) break;
        g.cycles(2);
        if (primero == 0ull) {
            g.cycles(2);
            primero = c.r[v0].d[0];
            co_await g.loop(0x001D8E00u);
        }
        g.cycles(2);
        if (ultimo != 0ull) {
            g.write32(u32(ultimo) + 4u, c.r[v0].w[0]);
            g.cycles(2);
        }
        g.cycles(2);
        ultimo = c.r[v0].d[0];
        co_await g.loop(0x001D8DE4u);
    }
    g.cycles(2);
    { li(c, a0, 24u); co_await g.invoke(fn::operator_new_00100590, 0x001D8E28u); }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        const std::uint32_t bloque = c.r[v0].w[0];
        li(c, v1, dato::tv_comando_guion_base);
        li(c, a0, dato::tv_lista_enlazada_escena);
        g.write32(bloque + 8u, c.r[v1].w[0]);
        g.write32(bloque, 0u);
        li(c, v1, 225u);
        g.write32(bloque + 4u, 0u);
        g.write32(bloque + 8u, c.r[a0].w[0]);
        g.write32(bloque + 12u, parametro_a);
        g.write32(bloque + 16u, parametro_b);
        g.write32(bloque + 20u, u32(primero));
        g.cycles(14);
        g.write32(bloque, c.r[v1].w[0]);
        co_await g.loop(0x001D8E30u);
    }
    g.cycles(2);
    g.cycles(8);
    { co_return c.r[v0].d[0]; }
}

// scene_command_09_001C3F70: a0 = objeto, a1 = nodo. Llama por tabla (nodo+8 -> +12) con a0 = nodo y guarda v0 como
// primer valor. Con la palabra en nodo+4 repite la llamada (+8 -> +12) para el segundo valor, y otra vez para obtener
// una cantidad (limitada a 32). Despues, mientras haya nodos, llama por tabla (+8 -> +16) y escribe f0 en sp+128 + 4*i.
// Si la palabra en objeto+4*primer valor+1312 no es 0 llama scene_image_load_floats_times_1000_001C03C0 con a1 = sp+128 y a2 = cantidad. Si la palabra
// en objeto+4*primer valor+1312 no es 0 llama set_half_34_if_within_36_001C0390 con a1 = segundo valor. Retorna 0.
Task scene_command_09_001C3F70(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t asm_tmp = c.r[at].d[0];
    std::uint32_t temp9 = c.r[t9].w[0];
    std::uint64_t primer_valor = c.r[s0].d[0];
    std::uint32_t destino = c.r[s1].w[0];
    std::uint64_t indice = c.r[s2].d[0];
    std::uint64_t cantidad = c.r[s3].d[0];
    std::uint64_t nodo = c.r[s4].d[0];
    std::uint64_t objeto = c.r[s5].d[0];
    std::uint64_t segundo_valor = c.r[s6].d[0];
    objeto = c.r[a0].d[0];
    nodo = c.r[a1].d[0];
    temp9 = g.read32(c.r[a1].w[0] + 8u);
    temp9 = g.read32(temp9 + 12u);
    g.cycles(15);
    { const std::uint32_t t = temp9; c.r[a0].d[0] = nodo; co_await g.invoke(t, 0x001C3FACu); }
    nodo = word(g.read32(u32(nodo) + 4u));
    primer_valor = c.r[v0].d[0];
    cantidad = 0ull;
    g.cycles(5);
    segundo_valor = 0ull;
    if (nodo != 0ull) {
        temp9 = g.read32(u32(nodo) + 8u);
        temp9 = g.read32(temp9 + 12u);
        g.cycles(4);
        { const std::uint32_t t = temp9; c.r[a0].d[0] = nodo; co_await g.invoke(t, 0x001C3FD0u); }
        nodo = word(g.read32(u32(nodo) + 4u));
        segundo_valor = c.r[v0].d[0];
        g.cycles(2);
    }
    g.cycles(2);
    if (nodo != 0ull) {
        temp9 = g.read32(u32(nodo) + 8u);
        temp9 = g.read32(temp9 + 12u);
        g.cycles(4);
        { const std::uint32_t t = temp9; c.r[a0].d[0] = nodo; co_await g.invoke(t, 0x001C3FF0u); }
        nodo = word(g.read32(u32(nodo) + 4u));
        g.cycles(3);
        cantidad = c.r[v0].d[0];
    }
    asm_tmp = i64(cantidad) < 33ll ? 1ull : 0ull;
    g.cycles(3);
    if (asm_tmp != 0ull) {
        co_await g.loop(0x001C3FFCu);
    } else {
        g.cycles(2);
        cantidad = word(32u);
        co_await g.loop(0x001C3FFCu);
    }
    g.cycles(2);
    if (i64(cantidad) > 0) {
        indice = 0ull;
        destino = c.r[sp].w[0] + 128u;
        g.cycles(2);
        for (;;) {
            asm_tmp = i64(indice) < i64(cantidad) ? 1ull : 0ull;
            g.cycles(3);
            if (asm_tmp == 0ull) { break; }
            g.cycles(2);
            if (nodo == 0ull) { break; }
            temp9 = g.read32(u32(nodo) + 8u);
            temp9 = g.read32(temp9 + 16u);
            g.cycles(4);
            { const std::uint32_t t = temp9; c.r[a0].d[0] = nodo; co_await g.invoke(t, 0x001C4030u); }
            g.write32(destino, c.f[0]);
            indice = word(u32(indice) + 1u);
            nodo = word(g.read32(u32(nodo) + 4u));
            g.cycles(5);
            destino = destino + 4u;
            co_await g.loop(0x001C400Cu);
        }
        li(c, v0, u32(primer_valor) << 2);
        li(c, v0, c.r[v0].w[0] + u32(objeto));
        li(c, a0, g.read32(c.r[v0].w[0] + 1312u));
        g.cycles(5);
        if (c.r[a0].d[0] != 0ull) {
            c.r[a2].d[0] = cantidad & 65535ull;
            g.cycles(3);
            { li(c, a1, c.r[sp].w[0] + 128u); co_await g.invoke(fn::scene_image_load_floats_times_1000_001C03C0, 0x001C407Cu); }
        }
    }
    li(c, v0, u32(primer_valor) << 2);
    li(c, v0, c.r[v0].w[0] + u32(objeto));
    li(c, a0, g.read32(c.r[v0].w[0] + 1312u));
    g.cycles(5);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        { c.r[a1].d[0] = segundo_valor & 65535ull; co_await g.invoke(fn::set_half_34_if_within_36_001C0390, 0x001C4098u); }
    }
    c.r[v0].d[0] = 0ull;
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// text_window_construct_00140A90: si arg1 (16 bits con signo) != 0 llama a construct_object_clear_fields_set_table_0013EF40 con ventana+812; luego llama a
// text_window_init_001449E0 con a1=0, escribe vtablas y pone a cero los campos de ventana+504..804.
Task text_window_construct_00140A90(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].d[0] = c.r[a1].d[0] << 48;
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 48);
    g.cycles(9);
    const bool con_bloque = c.r[v0].d[0] != 0ull;
    const std::uint64_t ventana = c.r[a0].d[0];
    if (con_bloque) {
        li(c, a0, u32(ventana) + 812u);
        g.cycles(3);
        g.write32(u32(ventana) + 28u, c.r[a0].w[0]);
        co_await g.invoke(fn::construct_object_clear_fields_set_table_0013EF40, 0x00140BC8u);
        g.cycles(2);
        li(c, a0, u32(ventana) + ventana_texto::glifos);
        co_await g.loop(0x00140AB8u);
    } else {
        li(c, a0, u32(ventana) + ventana_texto::glifos);
        g.cycles(1);
    }
    g.cycles(2);
    c.r[a1].d[0] = 0ull;
    co_await g.invoke(fn::text_window_init_001449E0, 0x00140AC0u);
    c.r[v1].sd[0] = i32(0x004C0000u);
    c.r[v0].sd[0] = i32(0x004C0000u);
    li(c, v1, c.r[v1].w[0] - 25712u);
    c.r[a2].sd[0] = i32(0x004C0000u);
    g.write32(u32(ventana) + ventana_texto::tabla_virtual, c.r[v1].w[0]);
    li(c, v0, c.r[v0].w[0] - 25704u);
    g.write32(u32(ventana) + ventana_texto::tabla_virtual_glifos, c.r[v0].w[0]);
    c.r[a0].sd[0] = i32(0x004C0000u);
    li(c, a1, g.read32(u32(ventana) + 28u));
    li(c, a2, c.r[a2].w[0] - 25520u);
    c.r[v1].sd[0] = i32(0x004C0000u);
    li(c, a0, c.r[a0].w[0] - 25656u);
    li(c, v1, c.r[v1].w[0] - 25636u);  // dato tv_ventana_dialogo_buferes
    li(c, v0, u32(ventana) + 812u);
    c.r[t1].d[0] = 0ull;
    c.r[t0].d[0] = ventana;
    c.r[a3].d[0] = ventana;
    g.write32(c.r[a1].w[0] + 16u, c.r[a2].w[0]);
    g.write32(u32(ventana) + 232u, c.r[a0].w[0]);
    g.write32(u32(ventana) + 236u, c.r[v1].w[0]);
    li(c, v1, g.read32(u32(ventana) + 28u));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
    g.write8(u32(ventana) + ventana_texto::banderas, u8(0u));
    g.write8(u32(ventana) + ventana_texto::banderas_extra, u8(0u));
    g.write32(u32(ventana) + ventana_texto::cursor_texto, 0u);
    g.write32(u32(ventana) + ventana_texto::tabla_lineas, 0u);
    g.write32(u32(ventana) + ventana_texto::puntero_posicion_marcada, 0u);
    g.write32(u32(ventana) + 640u, 0u);
    g.write32(u32(ventana) + 652u, 0u);
    g.write32(u32(ventana) + 656u, 0u);
    g.write32(u32(ventana) + 660u, 0u);
    g.write32(u32(ventana) + 664u, 0u);
    g.write16(u32(ventana) + ventana_texto::contador_cuadros, u16(0u));
    g.write32(u32(ventana) + ventana_texto::tiempo_espera, 0u);
    g.write16(u32(ventana) + 540u, u16(0u));
    g.write16(u32(ventana) + ventana_texto::cantidad_entradas, u16(0u));
    g.write16(u32(ventana) + ventana_texto::paso_estado, u16(paso_ventana::espera_inicial));
    g.cycles(38);
    bool repetir;
    do {
        g.write32(c.r[t0].w[0] + 544u, 0u);
        li(c, t1, c.r[t1].w[0] + 5u);
        g.write16(c.r[a3].w[0] + 584u, u16(0u));
        c.r[v0].d[0] = c.r[t1].sd[0] < 10ll ? 1ull : 0ull;
        g.write32(c.r[t0].w[0] + 548u, 0u);
        g.write16(c.r[a3].w[0] + 586u, u16(0u));
        g.write32(c.r[t0].w[0] + 552u, 0u);
        g.write16(c.r[a3].w[0] + 588u, u16(0u));
        g.write32(c.r[t0].w[0] + 556u, 0u);
        g.write16(c.r[a3].w[0] + 590u, u16(0u));
        g.write32(c.r[t0].w[0] + 560u, 0u);
        g.write16(c.r[a3].w[0] + 592u, u16(0u));
        li(c, t0, c.r[t0].w[0] + 20u);
        g.cycles(15);
        repetir = c.r[v0].d[0] != 0ull;
        li(c, a3, c.r[a3].w[0] + 10u);
        if (repetir) { co_await g.loop(0x00140B58u); }
    } while (repetir);
    g.write32(u32(ventana) + 792u, 0u);
    c.r[v0].d[0] = ventana;
    g.write32(u32(ventana) + 796u, 0u);
    g.write32(u32(ventana) + 800u, 0u);
    g.write32(u32(ventana) + 804u, 0u);
    g.write32(u32(ventana) + 516u, 0u);
    g.write32(u32(ventana) + 520u, 0u);
    g.write32(u32(ventana) + 524u, 0u);
    g.cycles(10);
    g.write32(u32(ventana) + 528u, 0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// scene_player_free_all_nodes_001BBAD0: a0 = objeto. Si la palabra en objeto+252 no es 0 llama por tabla (palabra en (palabra en
// objeto+768)+156) con a1 = 1; la pone en 0. Si la palabra en objeto+160 no es 0 llama por tabla (palabra en (palabra en
// (palabra en objeto+160)+40)+8) con a1 = 1; la pone en 0. Con lista = palabra en objeto+1024 (lista_nodos_activos) recorre los nodos desde la palabra en
// lista+20 hasta la palabra en (palabra en lista+16)+8: para cada nodo, si la palabra en nodo+16 (dato) no es 0 llama
// scene_node_data_destroy_001C0710 y operator_delete_00100400 con a0 = dato; pone en 0 la palabra en nodo+16, y si la palabra en lista+4 no
// es 0 desenlaza el nodo (la palabra en nodo+8 va a la palabra en nodo+4 y viceversa), escribe 0 en el byte en nodo+0 y
// resta 1 a la palabra en lista+4. Luego llama unlink_tree_node_reparent_children_001BBC30 con a0 = a1 = objeto+60 (lista_nodos), llama por tabla (palabra en
// (palabra en objeto+360)+24) con a0 = objeto+352, escribe 0 en el byte en objeto+672, llama
// operator_delete_array_00100380 con la palabra en objeto+276 (textos_escena) y con la palabra en objeto+240 (bufer_guion) y las pone en 0. Retorna
// v0.
Task scene_player_free_all_nodes_001BBAD0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint64_t nodo = c.r[s0].d[0];
    std::uint64_t nodo_fin = c.r[s1].d[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    std::uint64_t dato = c.r[s3].d[0];
    li(c, a0, g.read32(c.r[a0].w[0] + 252u));
    g.cycles(10);
    if (c.r[a0].d[0] != 0ull) {
        metodo = g.read32(c.r[a0].w[0] + 768u);
        metodo = g.read32(metodo + 156u);
        g.cycles(4);
        { const std::uint32_t destino = metodo; li(c, a1, 1u); co_await g.invoke(destino, 0x001BBB08u); }
    }
    g.write32(u32(objeto) + 252u, 0u);
    li(c, a0, g.read32(u32(objeto) + 160u));
    g.cycles(4);
    if (c.r[a0].d[0] != 0ull) {
        metodo = g.read32(c.r[a0].w[0] + 40u);
        metodo = g.read32(metodo + 8u);
        g.cycles(4);
        { const std::uint32_t destino = metodo; li(c, a1, 1u); co_await g.invoke(destino, 0x001BBB28u); }
    }
    g.write32(u32(objeto) + 160u, 0u);
    li(c, v1, g.read32(u32(objeto) + reproductor_escena_2::lista_nodos_activos));
    li(c, v0, g.read32(c.r[v1].w[0] + 16u));
    nodo = word(g.read32(c.r[v1].w[0] + 20u));
    nodo_fin = word(g.read32(c.r[v0].w[0] + 8u));
    g.cycles(7);
    if (nodo != nodo_fin) {
        bool repetir;
        do {
            c.r[v0].d[0] = nodo << 32;
            c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
            dato = word(g.read32(c.r[v0].w[0] + 16u));
            g.cycles(5);
            if (dato != 0ull) {
                g.cycles(2);
                { c.r[a0].d[0] = dato; co_await g.invoke(fn::scene_node_data_destroy_001C0710, 0x001BBB60u); }
                g.cycles(2);
                { c.r[a0].d[0] = dato; co_await g.invoke(fn::operator_delete_00100400, 0x001BBB68u); }
            }
            c.r[a1].d[0] = nodo << 32;
            c.r[a1].d[0] = u64(c.r[a1].sd[0] >> 32);
            g.write32(c.r[a1].w[0] + 16u, 0u);
            li(c, a0, g.read32(u32(objeto) + reproductor_escena_2::lista_nodos_activos));
            li(c, v0, g.read32(c.r[a0].w[0] + 4u));
            g.cycles(7);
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
                co_await g.loop(0x001BBB88u);
            } else {
                g.cycles(1);
            }
            c.r[v0].d[0] = nodo << 32;
            c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
            nodo = word(g.read32(c.r[v0].w[0] + 8u));
            c.r[v0].d[0] = nodo_fin << 32;
            c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
            g.cycles(7);
            repetir = nodo != c.r[v0].d[0];
            if (repetir) { co_await g.loop(0x001BBB44u); }
        } while (repetir);
        g.cycles(1);
    }
    li(c, a0, u32(objeto) + reproductor_escena_2::lista_nodos);
    g.cycles(3);
    { c.r[a1].d[0] = c.r[a0].d[0]; co_await g.invoke(fn::unlink_tree_node_reparent_children_001BBC30, 0x001BBBB4u); }
    metodo = g.read32(u32(objeto) + 360u);
    metodo = g.read32(metodo + 24u);
    g.cycles(4);
    { const std::uint32_t destino = metodo; li(c, a0, u32(objeto) + 352u); co_await g.invoke(destino, 0x001BBBC4u); }
    g.write8(u32(objeto) + 672u, u8(0u));
    g.cycles(3);
    { li(c, a0, g.read32(u32(objeto) + reproductor_escena_2::textos_escena)); co_await g.invoke(fn::operator_delete_array_00100380, 0x001BBBD0u); }
    g.write32(u32(objeto) + reproductor_escena_2::textos_escena, 0u);
    g.cycles(3);
    { li(c, a0, g.read32(u32(objeto) + reproductor_escena_2::bufer_guion)); co_await g.invoke(fn::operator_delete_array_00100380, 0x001BBBDCu); }
    g.cycles(2);
    g.write32(u32(objeto) + reproductor_escena_2::bufer_guion, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// scene_command_06_close_page_001C4540: a0 = objeto, a1 = otro objeto. Llama por tabla (palabra en (palabra en
// a1+8)+12) con a0 = a1 y guarda v0 en indice_pagina; escribe 1 en objeto+1034 y 0 en objeto+1036, llama scene_close_page_empty_hook_001BB7A0
// con a0 = objeto y reset_child_0015B720 con a0 = palabra en objeto+160. Con entrada = objeto + indice_pagina*4 + 1616 lee la palabra en
// entrada (pagina); si es 0 retorna 0. Si los floats en pagina+140 y pagina+144 no son iguales a los de pagina+132 y
// pagina+136: copia pagina+140 a pagina+132 y pagina+144 a pagina+136, arma 4 palabras en la pila (sp+96..sp+108),
// llama por tabla (palabra en (palabra en elemento+80)+48) con a1 = sp+96 y por tabla (palabra en (palabra en
// elemento+80)+72) con a0 = sp+80 y a1 = elemento, copia 4 floats de sp+80 a (palabra en objeto+160)+260 y llama
// scene_player_empty_hook_0016B3D0. Luego escribe -1 en objeto+1808 e indice_pagina en objeto+1812 y, si los 16 bits en (palabra en
// entrada)+100 tienen el bit 0x8000, escribe 1 en objeto+1044. Retorna 0.
Task scene_command_06_close_page_001C4540(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint32_t flt_nuevo_a = c.f[1];
    std::uint32_t flt_nuevo_b = c.f[2];
    std::uint32_t flt_nuevo_c = c.f[3];
    std::uint64_t indice_pagina = c.r[s0].d[0];
    std::uint32_t entrada = c.r[s1].w[0];
    std::uint64_t elemento = c.r[s2].d[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    metodo = g.read32(c.r[a1].w[0] + 8u);
    metodo = g.read32(metodo + 12u);
    g.cycles(11);
    { const std::uint32_t destino = metodo; c.r[a0].d[0] = c.r[a1].d[0]; co_await g.invoke(destino, 0x001C456Cu); }
    indice_pagina = c.r[v0].d[0];
    c.r[a0].d[0] = objeto;
    li(c, v0, 1u);
    g.write8(u32(objeto) + 1034u, u8(c.r[v0].w[0]));
    g.cycles(6);
    { g.write32(u32(objeto) + 1036u, 0u); co_await g.invoke(fn::scene_close_page_empty_hook_001BB7A0, 0x001C4584u); }
    g.cycles(2);
    { li(c, a0, g.read32(u32(objeto) + 160u)); co_await g.invoke(fn::reset_child_0015B720, 0x001C458Cu); }
    li(c, v0, u32(indice_pagina) << 2);
    li(c, v0, c.r[v0].w[0] + u32(objeto));
    li(c, a0, g.read32(c.r[v0].w[0] + 1616u));
    g.cycles(5);
    const bool sin_pagina = c.r[a0].d[0] == 0ull;
    entrada = c.r[v0].w[0] + 1616u;
    if (sin_pagina) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, v1, g.read32(u32(objeto) + 160u));
    flt_nuevo_b = g.read32(c.r[a0].w[0] + 140u);
    c.f[0] = g.read32(c.r[a0].w[0] + 132u);
    elemento = word(g.read32(c.r[v1].w[0] + 240u));
    fpu_compare(c, fp::key(flt_nuevo_b) == fp::key(c.f[0]));
    g.cycles(7);
    bool cambia_pagina = !(c.fcr31 & kFpuCondition);
    li(c, v0, c.r[a0].w[0] + 132u);
    if (!cambia_pagina) {
        flt_nuevo_a = g.read32(c.r[a0].w[0] + 144u);
        c.f[0] = g.read32(c.r[a0].w[0] + 136u);
        fpu_compare(c, fp::key(flt_nuevo_a) == fp::key(c.f[0]));
        g.cycles(5);
        cambia_pagina = !(c.fcr31 & kFpuCondition);
    }
    if (cambia_pagina) {
        g.write32(c.r[v0].w[0], flt_nuevo_b);
        c.r[a0].d[0] = elemento;
        li(c, v1, g.read32(entrada));
        c.r[v0].sd[0] = i32(f32(1.0f));
        c.f[0] = g.read32(c.r[v1].w[0] + 144u);
        g.write32(c.r[v1].w[0] + 136u, c.f[0]);
        li(c, v1, g.read32(entrada));
        flt_nuevo_a = g.read32(c.r[v1].w[0] + 136u);
        c.f[0] = g.read32(c.r[v1].w[0] + 132u);
        g.write32(c.r[sp].w[0] + 96u, c.f[0]);
        g.write32(c.r[sp].w[0] + 108u, c.r[v0].w[0]);
        g.write32(c.r[sp].w[0] + 100u, flt_nuevo_a);
        g.write32(c.r[sp].w[0] + 104u, 0u);
        metodo = g.read32(u32(elemento) + 80u);
        metodo = g.read32(metodo + 48u);
        g.cycles(17);
        { const std::uint32_t destino = metodo; li(c, a1, c.r[sp].w[0] + 96u); co_await g.invoke(destino, 0x001C4644u); }
        metodo = g.read32(u32(elemento) + 80u);
        li(c, a0, c.r[sp].w[0] + 80u);
        metodo = g.read32(metodo + 72u);
        g.cycles(5);
        { const std::uint32_t destino = metodo; c.r[a1].d[0] = elemento; co_await g.invoke(destino, 0x001C4658u); }
        li(c, a0, g.read32(u32(objeto) + 160u));
        flt_nuevo_c = g.read32(c.r[sp].w[0] + 92u);
        flt_nuevo_b = g.read32(c.r[sp].w[0] + 88u);
        flt_nuevo_a = g.read32(c.r[sp].w[0] + 84u);
        c.f[0] = g.read32(c.r[sp].w[0] + 80u);
        g.write32(c.r[a0].w[0] + 260u, c.f[0]);
        g.write32(c.r[a0].w[0] + 264u, flt_nuevo_a);
        g.write32(c.r[a0].w[0] + 268u, flt_nuevo_b);
        g.cycles(10);
        { g.write32(c.r[a0].w[0] + 272u, flt_nuevo_c); co_await g.invoke(fn::scene_player_empty_hook_0016B3D0, 0x001C4680u); }
        g.cycles(2);
        li(c, v0, 0u - 1u);
        co_await g.loop(0x001C45D4u);
    } else {
        li(c, v0, 0u - 1u);
        g.cycles(1);
    }
    g.write32(u32(objeto) + 1808u, c.r[v0].w[0]);
    g.write32(u32(objeto) + 1812u, u32(indice_pagina));
    li(c, v0, g.read32(entrada));
    c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 100u);
    c.r[v0].d[0] = c.r[v0].d[0] & 32768ull;
    g.cycles(7);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, 1u);
        g.write32(u32(objeto) + 1044u, c.r[v0].w[0]);
        g.cycles(2);
    }
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// destruct_0018A200: a0 = objeto, a1 = indicador. Si el objeto es nulo retorna 0 sin hacer nada. Si no, escribe en el objeto
// los punteros de tablas en +768, +24, +232, +236 y +812 y en (objeto+28)+16 y +20, y llama por tabla
// (+768 -> +160). Repite la escritura con otras constantes y llama text_window_destruct_00140930 con a0 = objeto,
// a1 = 0. Si el indicador es distinto de 0, con a0 = objeto+972 no nulo escribe en +988 y llama por tabla
// (+16 -> +12). Si el halfword bajo del indicador es mayor que 0 llama operator_delete_00100400. Retorna el objeto.
Task destruct_0018A200(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t temp9 = c.r[t9].w[0];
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
    c.r[v1].sd[0] = i32(0x004C0000u);
    c.r[v0].sd[0] = i32(0x004C0000u);
    li(c, v1, c.r[v1].w[0] - 10880u);
    c.r[t0].sd[0] = i32(0x004C0000u);
    g.write32(u32(objeto) + 768u, c.r[v1].w[0]);
    li(c, v0, c.r[v0].w[0] - 10872u);
    g.write32(u32(objeto) + 24u, c.r[v0].w[0]);
    c.r[a2].sd[0] = i32(0x004C0000u);
    li(c, a3, g.read32(u32(objeto) + 28u));
    li(c, t0, c.r[t0].w[0] - 10472u);
    c.r[a1].sd[0] = i32(0x004C0000u);
    c.r[v1].sd[0] = i32(0x004C0000u);
    li(c, a2, c.r[a2].w[0] - 10824u);
    li(c, a1, c.r[a1].w[0] - 10804u);
    li(c, v1, c.r[v1].w[0] - 10688u);  // dato tv_ventana_dialogo_4bd640
    li(c, v0, u32(objeto) + 972u);
    g.write32(c.r[a3].w[0] + 16u, c.r[t0].w[0]);
    g.write32(u32(objeto) + 232u, c.r[a2].w[0]);
    g.write32(u32(objeto) + 236u, c.r[a1].w[0]);
    g.write32(u32(objeto) + 812u, c.r[v1].w[0]);
    li(c, v1, g.read32(u32(objeto) + 28u));
    li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
    g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]);
    temp9 = g.read32(c.r[a0].w[0] + 768u);
    temp9 = g.read32(temp9 + 160u);
    g.cycles(27);
    { const std::uint32_t t = temp9; co_await g.invoke(t, 0x0018A288u); }
    g.cycles(2);
    if (objeto != 0ull) {
        c.r[v1].sd[0] = i32(0x004C0000u);
        c.r[v0].sd[0] = i32(0x004C0000u);
        li(c, v1, c.r[v1].w[0] - 11328u);
        c.r[t1].sd[0] = i32(0x004C0000u);
        g.write32(u32(objeto) + 768u, c.r[v1].w[0]);
        li(c, v0, c.r[v0].w[0] - 11320u);
        g.write32(u32(objeto) + 24u, c.r[v0].w[0]);
        c.r[a3].sd[0] = i32(0x004C0000u);
        li(c, t0, g.read32(u32(objeto) + 28u));
        li(c, t1, c.r[t1].w[0] - 10920u);
        c.r[a2].sd[0] = i32(0x004C0000u);
        c.r[v1].sd[0] = i32(0x004C0000u);
        li(c, a3, c.r[a3].w[0] - 11272u);
        li(c, a2, c.r[a2].w[0] - 11252u);  // dato tv_ventana_dialogo_compuesta
        li(c, v1, c.r[v1].w[0] - 11136u);
        li(c, v0, u32(objeto) + 948u);
        c.r[a0].d[0] = objeto;
        c.r[a1].d[0] = 0ull;
        g.write32(c.r[t0].w[0] + 16u, c.r[t1].w[0]);
        g.write32(u32(objeto) + 232u, c.r[a3].w[0]);
        g.write32(u32(objeto) + 236u, c.r[a2].w[0]);
        g.write32(u32(objeto) + 812u, c.r[v1].w[0]);
        li(c, v1, g.read32(u32(objeto) + 28u));
        li(c, v0, c.r[v0].w[0] - c.r[v1].w[0]);
        g.cycles(26);
        { g.write32(c.r[v1].w[0] + 20u, c.r[v0].w[0]); co_await g.invoke(fn::text_window_destruct_00140930, 0x0018A2F8u); }
        g.cycles(2);
    }
    g.cycles(2);
    if (arg1 == 0ull) {
        co_await g.loop(0x0018A324u);
    } else {
        g.cycles(2);
        li(c, a0, u32(objeto) + 972u);
        co_await g.loop(0x0018A300u);
        g.cycles(2);
        if (c.r[a0].d[0] != 0ull) {
            c.r[v0].sd[0] = i32(0x004C0000u);
            li(c, v0, c.r[v0].w[0] - 26128u);  // dato tv_objeto_base_desmontable
            g.write32(u32(objeto) + 988u, c.r[v0].w[0]);
            temp9 = g.read32(c.r[a0].w[0] + 16u);
            temp9 = g.read32(temp9 + 12u);
            g.cycles(7);
            { const std::uint32_t t = temp9; co_await g.invoke(t, 0x0018A324u); }
        }
    }
    c.r[v0].d[0] = arg1 << 48;
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 48);
    g.cycles(4);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(2);
        { c.r[a0].d[0] = objeto; co_await g.invoke(fn::operator_delete_00100400, 0x0018A33Cu); }
    }
    g.cycles(2);
    c.r[v0].d[0] = objeto;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// scene_node_list_update_and_prune_001BBEA0: a0 = objeto. Toma la palabra en objeto+1024, sus palabras +16 y +20, y recorre nodos hasta que
// el nodo actual sea igual a la palabra en (+16)+8. Por cada nodo llama scene_node_animate_position_scale_frames_001BF340 con a0 = palabra en nodo+16
// y a1 = objeto, y lee el byte en nodo[+16]+384. Si no es 0 decrementa la palabra en +388 y llama por tabla
// (+28 -> +8 -> +44, o +28 -> +12 -> +16 -> +24 tras poner +388 a 0). Si el nodo debe liberarse llama
// scene_node_data_destroy_001C0710 y operator_delete_00100400 con la palabra en nodo+16, la pone a 0 y desengancha el nodo.
Task scene_node_list_update_and_prune_001BBEA0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t temp9 = c.r[t9].w[0];
    std::uint64_t nodo = c.r[s0].d[0];
    std::uint64_t nodo_final = c.r[s1].d[0];
    std::uint64_t objeto = c.r[s2].d[0];
    std::uint64_t datos_nodo = c.r[s3].d[0];
    objeto = c.r[a0].d[0];
    li(c, a0, g.read32(c.r[a0].w[0] + reproductor_escena_2::lista_nodos_activos));
    li(c, v1, g.read32(c.r[a0].w[0] + 16u));
    nodo = word(g.read32(c.r[a0].w[0] + 20u));
    nodo_final = word(g.read32(c.r[v1].w[0] + 8u));
    g.cycles(13);
    if (nodo == nodo_final) {
        g.cycles(2);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    for (;;) {
        c.r[v0].d[0] = nodo << 32;
        c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
        li(c, a0, g.read32(c.r[v0].w[0] + 16u));
        g.cycles(5);
        { c.r[a1].d[0] = objeto; co_await g.invoke(fn::scene_node_animate_position_scale_frames_001BF340, 0x001BBEE8u); }
        c.r[v1].d[0] = nodo << 32;
        c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
        li(c, a0, g.read32(c.r[v1].w[0] + 16u));
        c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 384u);
        g.cycles(6);
        bool ir_bf00 = c.r[v1].d[0] == 0ull;
        bool ir_bf08 = false;
        if (!ir_bf00) {
            li(c, v1, g.read32(c.r[a0].w[0] + 388u));
            li(c, v1, c.r[v1].w[0] - 1u);
            g.cycles(4);
            const bool llego_a_cero = c.r[v1].d[0] == 0ull;
            g.write32(c.r[a0].w[0] + 388u, c.r[v1].w[0]);
            if (!llego_a_cero) {
                li(c, v1, g.read32(c.r[a0].w[0] + 388u));
                g.cycles(3);
                if (c.r[v1].sd[0] >= 0) {
                    co_await g.loop(0x001BBF00u);
                    ir_bf00 = true;
                } else {
                    g.write32(c.r[a0].w[0] + 388u, 0u);
                    li(c, v0, g.read32(c.r[a0].w[0] + 28u));
                    li(c, a0, g.read32(c.r[v0].w[0] + 12u));
                    temp9 = g.read32(c.r[a0].w[0] + 16u);
                    temp9 = g.read32(temp9 + 24u);
                    g.cycles(7);
                    { const std::uint32_t t = temp9; co_await g.invoke(t, 0x001BBFE0u); }
                    g.cycles(2);
                    c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
                    co_await g.loop(0x001BBF08u);
                    ir_bf08 = true;
                }
            }
            if (!ir_bf00 && !ir_bf08) {
                li(c, a0, g.read32(c.r[a0].w[0] + 28u));
                temp9 = g.read32(c.r[a0].w[0] + 8u);
                temp9 = g.read32(temp9 + 44u);
                g.cycles(5);
                { const std::uint32_t t = temp9; co_await g.invoke(t, 0x001BBFFCu); }
                g.cycles(2);
                co_await g.loop(0x001BBF00u);
                ir_bf00 = true;
            }
        }
        if (!ir_bf08) {
            c.r[v1].d[0] = 0ull;
            g.cycles(2);
        }
        g.cycles(2);
        if (c.r[v1].d[0] != 0ull) {
            c.r[v1].d[0] = nodo << 32;
            c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
            datos_nodo = word(g.read32(c.r[v1].w[0] + 16u));
            g.cycles(5);
            if (datos_nodo != 0ull) {
                g.cycles(2);
                { c.r[a0].d[0] = datos_nodo; co_await g.invoke(fn::scene_node_data_destroy_001C0710, 0x001BBF2Cu); }
                g.cycles(2);
                { c.r[a0].d[0] = datos_nodo; co_await g.invoke(fn::operator_delete_00100400, 0x001BBF34u); }
                g.cycles(1);
            }
            c.r[a2].d[0] = nodo << 32;
            c.r[a2].d[0] = u64(c.r[a2].sd[0] >> 32);
            g.write32(c.r[a2].w[0] + 16u, 0u);
            li(c, a1, g.read32(u32(objeto) + 1024u));
            li(c, v1, g.read32(c.r[a1].w[0] + 4u));
            g.cycles(7);
            if (c.r[v1].d[0] != 0ull) {
                li(c, a0, g.read32(c.r[a2].w[0] + 8u));
                li(c, v1, g.read32(c.r[a2].w[0] + 4u));
                g.write32(c.r[v1].w[0] + 8u, c.r[a0].w[0]);
                li(c, a0, g.read32(c.r[a2].w[0] + 4u));
                li(c, v1, g.read32(c.r[a2].w[0] + 8u));
                g.write32(c.r[v1].w[0] + 4u, c.r[a0].w[0]);
                g.write8(c.r[a2].w[0], u8(0u));
                li(c, v1, g.read32(c.r[a1].w[0] + 4u));
                li(c, v1, c.r[v1].w[0] - 1u);
                g.write32(c.r[a1].w[0] + 4u, c.r[v1].w[0]);
                g.cycles(11);
            }
        }
        c.r[v1].d[0] = nodo << 32;
        c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
        nodo = word(g.read32(c.r[v1].w[0] + 8u));
        c.r[v1].d[0] = nodo_final << 32;
        c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
        g.cycles(7);
        if (nodo != c.r[v1].d[0]) {
            co_await g.loop(0x001BBED4u);
            continue;
        }
        break;
    }
    g.cycles(1);
    g.cycles(2);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// dialogue_sprite_build_quad_vertices_0015C5F0: a0 = objeto, a1 = tabla de pares de 16 bits con signo, a2 y a3 = punteros a float (base_x y base_y).
// Lee la cantidad en la palabra en gp-32556; si es mayor que 0 recorre ese numero de elementos de 208 bytes desde la
// palabra en objeto+100 (lista_vertices). Para cada elemento y para j = 0..3: lee un par de 16 bits de la tabla (indice (j & 1) + numero
// si numero es par, (j & -2) + (numero >> 1) si es impar), los convierte a float y les suma base_x y base_y; si numero
// es impar suma 1.0 a x cuando j & 1 no es 0 y lo resta si es 0; suma 2.0 a y cuando j & 2 no es 0 y lo resta si es
// 0; guarda x en (palabra en elemento+160)+8*j e y en +4. Despues pone c.f[12] = 0x44FE0000, llama
// sprite_set_depth_0014C5F0 con a0 = elemento y llama por tabla (palabra en (palabra en elemento+8)+36) con
// a0 = elemento. Retorna v0.
Task dialogue_sprite_build_quad_vertices_0015C5F0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint64_t pares = c.r[a1].d[0];
    std::uint64_t suma_x = c.r[a2].d[0];
    std::uint64_t suma_y = c.r[a3].d[0];
    li(c, v1, g.read32(c.r[gp].w[0] - gp_::cantidad_vertices_sprite_dialogo));
    std::uint64_t elemento = word(g.read32(c.r[a0].w[0] + sprite_dialogo::lista_vertices));
    const bool hay_elementos = 0ll < c.r[v1].sd[0];
    g.cycles(15);
    {
        std::uint64_t numero = 0ull;
        if (hay_elementos) {
            bool repetir_elemento;
            do {
                c.r[a2].sd[0] = i32(f32(1.0f));
                c.r[a1].d[0] = 0ull;
                const std::uint32_t uno = c.r[a2].w[0];
                c.r[a0].d[0] = numero & 1ull;
                const std::uint32_t base_x = g.read32(u32(suma_x));
                li(c, v1, u32(i32(u32(numero)) >> 1));
                c.r[a2].sd[0] = i32(f32(2.0f));
                li(c, v0, 0u - 2u);
                const std::uint32_t base_y = g.read32(u32(suma_y));
                c.f[0] = c.r[a2].w[0];
                g.cycles(11);
                bool repetir_esquina;
                do {
                    std::uint32_t coord_x;
                    std::uint32_t coord_y;
                    g.cycles(2);
                    if (c.r[a0].d[0] == 0ull) {
                        // numero par: indice = (a1 & 1) + numero
                        c.r[a2].d[0] = c.r[a1].d[0] & 1ull;
                        li(c, a2, c.r[a2].w[0] + u32(numero));
                        li(c, a2, c.r[a2].w[0] << 2);
                        li(c, a2, u32(pares) + c.r[a2].w[0]);
                        c.r[a3].sd[0] = i16(g.read16(c.r[a2].w[0]));
                        c.r[a2].sd[0] = i16(g.read16(c.r[a2].w[0] + 2u));
                        coord_x = c.r[a3].w[0];
                        coord_x = fp::cvt_s_w(coord_x);
                        coord_y = c.r[a2].w[0];
                        coord_x = fp::ee::add(c.fcr31, base_x, coord_x);
                        coord_y = fp::cvt_s_w(coord_y);
                        g.cycles(15);
                        coord_y = fp::ee::add(c.fcr31, base_y, coord_y);
                    } else {
                        // numero impar: indice = (a1 & -2) + (numero >> 1)
                        c.r[a2].d[0] = c.r[a1].d[0] & c.r[v0].d[0];
                        li(c, a3, c.r[a2].w[0] + c.r[v1].w[0]);
                        li(c, a3, c.r[a3].w[0] << 2);
                        c.r[a2].d[0] = c.r[a1].d[0] & 1ull;
                        li(c, a3, u32(pares) + c.r[a3].w[0]);
                        c.r[t0].sd[0] = i16(g.read16(c.r[a3].w[0]));
                        c.r[a3].sd[0] = i16(g.read16(c.r[a3].w[0] + 2u));
                        coord_x = c.r[t0].w[0];
                        coord_x = fp::cvt_s_w(coord_x);
                        coord_y = c.r[a3].w[0];
                        coord_x = fp::ee::add(c.fcr31, base_x, coord_x);
                        coord_y = fp::cvt_s_w(coord_y);
                        g.cycles(16);
                        const bool bit0_activo = c.r[a2].d[0] != 0ull;
                        coord_y = fp::ee::add(c.fcr31, base_y, coord_y);
                        if (!bit0_activo) {
                            g.cycles(2);
                            coord_x = fp::ee::sub(c.fcr31, coord_x, uno);
                        } else {
                            coord_x = fp::ee::add(c.fcr31, coord_x, uno);
                            g.cycles(2);
                        }
                    }
                    c.r[a2].d[0] = c.r[a1].d[0] & 2ull;
                    g.cycles(3);
                    if (c.r[a2].d[0] == 0ull) {
                        g.cycles(2);
                        coord_y = fp::ee::sub(c.fcr31, coord_y, c.f[0]);
                    } else {
                        coord_y = fp::ee::add(c.fcr31, coord_y, c.f[0]);
                        g.cycles(2);
                    }
                    li(c, a3, g.read32(u32(elemento) + 160u));
                    c.r[a2].d[0] = c.r[a1].d[0] & 65535ull;
                    li(c, t0, c.r[a2].w[0] << 3);
                    li(c, a1, c.r[a1].w[0] + 1u);
                    c.r[a2].d[0] = c.r[a1].sd[0] < 4ll ? 1ull : 0ull;
                    li(c, a3, c.r[a3].w[0] + c.r[t0].w[0]);
                    g.write32(c.r[a3].w[0], coord_x);
                    li(c, a3, g.read32(u32(elemento) + 160u));
                    li(c, a3, c.r[a3].w[0] + c.r[t0].w[0]);
                    g.cycles(11);
                    repetir_esquina = c.r[a2].d[0] != 0ull;
                    g.write32(c.r[a3].w[0] + 4u, coord_y);
                    if (repetir_esquina) { co_await g.loop(0x0015C658u); }
                } while (repetir_esquina);
                c.r[v0].sd[0] = i32(f32(2032.0f));
                c.f[12] = c.r[v0].w[0];
                g.cycles(4);
                { c.r[a0].d[0] = elemento; co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x0015C74Cu); }
                metodo = g.read32(u32(elemento) + 8u);
                metodo = g.read32(metodo + 36u);
                g.cycles(4);
                { const std::uint32_t destino = metodo; c.r[a0].d[0] = elemento; co_await g.invoke(destino, 0x0015C75Cu); }
                li(c, v1, g.read32(c.r[gp].w[0] - gp_::cantidad_vertices_sprite_dialogo));
                numero = word(u32(numero) + 1u);
                c.r[v1].d[0] = i64(numero) < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(5);
                repetir_elemento = c.r[v1].d[0] != 0ull;
                elemento = word(u32(elemento) + 208u);
                if (repetir_elemento) { co_await g.loop(0x0015C62Cu); }
            } while (repetir_elemento);
        }
    }
    g.cycles(8);
    { co_return c.r[v0].d[0]; }
}

// scene_image_compute_screen_rect_001C01E0: llama a la tabla +48 de la palabra en objeto+28 (a0), a get_float_at_112_001D9460, y calcula con mmi::div/mult y
// conversiones a float los valores que escribe en la palabra de objeto+28 (+244..256); al final llama a la tabla +36.
Task scene_image_compute_screen_rect_001C01E0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino;
    std::uint32_t fp1;
    std::uint32_t fp2;
    std::uint32_t fp20;
    g.cycles(6);
    const bool sin_arg = c.r[a1].d[0] == 0ull;
    const std::uint64_t objeto = c.r[a0].d[0];
    bool a0_cargado = false;
    if (sin_arg) {
        g.cycles(2);
        co_await g.invoke(fn::get_game_001363C0, 0x001C0338u);
        li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
        g.cycles(3);
        if (c.r[a1].d[0] == 0ull) {
            co_await g.loop(0x001C01F8u);
        } else {
            li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
            g.cycles(3);
            li(c, a0, g.read32(u32(objeto) + 28u));
            co_await g.loop(0x001C01FCu);
            a0_cargado = true;
        }
    }
    if (!a0_cargado) {
        li(c, a0, g.read32(u32(objeto) + 28u));
        g.cycles(1);
    }
    destino = g.read32(c.r[a0].w[0] + 8u);
    destino = g.read32(destino + 48u);
    g.cycles(4);
    co_await g.invoke(destino, 0x001C020Cu);
    c.r[v0].d[0] = g.read8(u32(objeto) + 379u);
    g.cycles(3);
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = g.read16(u32(objeto) + 34u);
        li(c, v0, c.r[v0].w[0] << 2);
        li(c, v0, c.r[v0].w[0] + u32(objeto));
        fp20 = g.read32(c.r[v0].w[0] + 40u);
        g.cycles(6);
        li(c, a0, g.read32(u32(objeto)));
        co_await g.invoke(fn::get_float_at_112_001D9460, 0x001C0368u);
        c.f[0] = fp::ee::add(c.fcr31, fp20, c.f[0]);
        g.cycles(3);
        g.write32(u32(objeto) + 168u, c.f[0]);
        co_await g.loop(0x001C0218u);
    }
    c.r[a2].d[0] = g.read16(u32(objeto) + 370u);
    c.r[v0].d[0] = g.read16(u32(objeto) + 374u);
    c.r[v1].d[0] = g.read16(u32(objeto) + 34u);
    mmi::div(c, 0, c.r[v0].w[0], c.r[a2].w[0]);
    c.r[v0].d[0] = g.read16(u32(objeto) + 32u);
    c.r[a0].d[0] = c.lo.d[0];
    c.r[a1].d[0] = c.r[a0].d[0] & 65535ull;
    li(c, v0, c.r[v1].w[0] + c.r[v0].w[0]);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    mmi::div(c, 0, c.r[v1].w[0], c.r[a1].w[0]);
    c.r[v0].d[0] = c.hi.d[0];
    mmi::mult(c, 0, c.r[a2].w[0], c.r[v0].w[0]);
    c.r[v0].d[0] = c.lo.d[0];
    c.r[a0].d[0] = g.read16(u32(objeto) + 372u);
    mmi::div(c, 0, c.r[v1].w[0], c.r[a1].w[0]);
    c.f[0] = c.r[v0].w[0];
    fp1 = fp::cvt_s_w(c.f[0]);
    c.r[v0].d[0] = c.lo.d[0];
    mmi::mult(c, 0, c.r[a0].w[0], c.r[v0].w[0]);
    c.r[v1].d[0] = c.lo.d[0];
    li(c, v0, g.read32(u32(objeto) + 28u));
    c.f[0] = c.r[v1].w[0];
    fp2 = fp::cvt_s_w(c.f[0]);
    g.write32(c.r[v0].w[0] + 244u, fp1);
    li(c, v0, g.read32(u32(objeto) + 28u));
    g.cycles(28);
    const bool a2_positivo = c.r[a2].sd[0] >= 0;
    g.write32(c.r[v0].w[0] + 252u, fp2);
    if (a2_positivo) {
        c.f[0] = c.r[a2].w[0];
        g.cycles(3);
        c.f[0] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, c.r[a2].w[0] >> 1);
        c.r[v0].d[0] = c.r[a2].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        g.cycles(3);
        c.f[0] = c.r[v1].w[0];
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        g.cycles(4);
    }
    fp1 = fp::ee::add(c.fcr31, fp1, c.f[0]);
    c.r[v1].sd[0] = i32(f32(1.0f));
    li(c, v0, g.read32(u32(objeto) + 28u));
    c.f[0] = c.r[v1].w[0];
    c.f[0] = fp::ee::sub(c.fcr31, fp1, c.f[0]);
    g.cycles(8);
    const bool a0_positivo = c.r[a0].sd[0] >= 0;
    g.write32(c.r[v0].w[0] + 248u, c.f[0]);
    if (a0_positivo) {
        c.f[0] = c.r[a0].w[0];
        g.cycles(3);
        c.f[0] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, c.r[a0].w[0] >> 1);
        c.r[v0].d[0] = c.r[a0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = c.r[v1].w[0];
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        g.cycles(7);
    }
    fp1 = fp::ee::add(c.fcr31, fp2, c.f[0]);
    c.r[v1].sd[0] = i32(f32(1.0f));
    li(c, v0, g.read32(u32(objeto) + 28u));
    c.f[0] = c.r[v1].w[0];
    c.f[0] = fp::ee::sub(c.fcr31, fp1, c.f[0]);
    g.write32(c.r[v0].w[0] + 256u, c.f[0]);
    li(c, a0, g.read32(u32(objeto) + 28u));
    destino = g.read32(c.r[a0].w[0] + 8u);
    destino = g.read32(destino + 36u);
    g.cycles(12);
    co_await g.invoke(destino, 0x001C0328u);
    g.cycles(2);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// scene_node_list_dismiss_and_free_001BB8F0: a0 = objeto, a1 = indicador. Toma la palabra en objeto+1024 y sus palabras +16 y +20, y recorre
// nodos hasta que el nodo actual sea igual a la palabra en (+16)+8. Por cada nodo lee el byte en nodo[+16]+384.
// Si no es 0 decrementa la palabra en +388 y llama por tabla (+28 -> +8 -> +44, o +28 -> +12 -> +16 -> +24 tras
// poner +388 a 0). Si el nodo debe liberarse llama scene_node_data_destroy_001C0710 y operator_delete_00100400 con la palabra en
// nodo+16, la pone a 0 y desengancha el nodo. Si no, y el indicador no es 0 o el byte en nodo[+16]+392 es 0,
// llama por tabla (+28 -> +8 -> +44) y escribe 1 en +384 y 2 en +388.
Task scene_node_list_dismiss_and_free_001BB8F0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t temp9 = c.r[t9].w[0];
    std::uint64_t nodo = c.r[s0].d[0];
    std::uint64_t nodo_final = c.r[s1].d[0];
    std::uint64_t arg1 = c.r[s2].d[0];
    std::uint64_t objeto = c.r[s3].d[0];
    std::uint64_t datos_nodo = c.r[s4].d[0];
    objeto = c.r[a0].d[0];
    li(c, a0, g.read32(c.r[a0].w[0] + reproductor_escena_2::lista_nodos_activos));
    li(c, v1, g.read32(c.r[a0].w[0] + 16u));
    nodo = word(g.read32(c.r[a0].w[0] + 20u));
    nodo_final = word(g.read32(c.r[v1].w[0] + 8u));
    g.cycles(14);
    arg1 = c.r[a1].d[0];
    if (nodo == nodo_final) {
        g.cycles(2);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    for (;;) {
        c.r[v1].d[0] = nodo << 32;
        c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
        li(c, a0, g.read32(c.r[v1].w[0] + 16u));
        c.r[v1].d[0] = g.read8(c.r[a0].w[0] + 384u);
        g.cycles(6);
        bool ir_b940 = c.r[v1].d[0] == 0ull;
        bool ir_b948 = false;
        if (!ir_b940) {
            li(c, v1, g.read32(c.r[a0].w[0] + 388u));
            li(c, v1, c.r[v1].w[0] - 1u);
            g.cycles(4);
            const bool llego_a_cero = c.r[v1].d[0] == 0ull;
            g.write32(c.r[a0].w[0] + 388u, c.r[v1].w[0]);
            if (!llego_a_cero) {
                li(c, v1, g.read32(c.r[a0].w[0] + 388u));
                g.cycles(3);
                if (c.r[v1].sd[0] >= 0) {
                    co_await g.loop(0x001BB940u);
                    ir_b940 = true;
                } else {
                    g.write32(c.r[a0].w[0] + 388u, 0u);
                    li(c, v0, g.read32(c.r[a0].w[0] + 28u));
                    li(c, a0, g.read32(c.r[v0].w[0] + 12u));
                    temp9 = g.read32(c.r[a0].w[0] + 16u);
                    temp9 = g.read32(temp9 + 24u);
                    g.cycles(7);
                    { const std::uint32_t t = temp9; co_await g.invoke(t, 0x001BBA40u); }
                    g.cycles(2);
                    c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
                    co_await g.loop(0x001BB948u);
                    ir_b948 = true;
                }
            }
            if (!ir_b940 && !ir_b948) {
                li(c, a0, g.read32(c.r[a0].w[0] + 28u));
                temp9 = g.read32(c.r[a0].w[0] + 8u);
                temp9 = g.read32(temp9 + 44u);
                g.cycles(5);
                { const std::uint32_t t = temp9; co_await g.invoke(t, 0x001BBA5Cu); }
                g.cycles(2);
                co_await g.loop(0x001BB940u);
                ir_b940 = true;
            }
        }
        if (!ir_b948) {
            c.r[v1].d[0] = 0ull;
            g.cycles(2);
        }
        g.cycles(2);
        bool ir_ba68 = false;
        if (c.r[v1].d[0] != 0ull) {
            c.r[v1].d[0] = nodo << 32;
            c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
            datos_nodo = word(g.read32(c.r[v1].w[0] + 16u));
            g.cycles(5);
            if (datos_nodo != 0ull) {
                g.cycles(2);
                { c.r[a0].d[0] = datos_nodo; co_await g.invoke(fn::scene_node_data_destroy_001C0710, 0x001BB96Cu); }
                g.cycles(2);
                { c.r[a0].d[0] = datos_nodo; co_await g.invoke(fn::operator_delete_00100400, 0x001BB974u); }
                g.cycles(1);
            }
            c.r[a2].d[0] = nodo << 32;
            c.r[a2].d[0] = u64(c.r[a2].sd[0] >> 32);
            g.write32(c.r[a2].w[0] + 16u, 0u);
            li(c, a1, g.read32(u32(objeto) + 1024u));
            li(c, v1, g.read32(c.r[a1].w[0] + 4u));
            g.cycles(7);
            if (c.r[v1].d[0] != 0ull) {
                li(c, a0, g.read32(c.r[a2].w[0] + 8u));
                li(c, v1, g.read32(c.r[a2].w[0] + 4u));
                g.write32(c.r[v1].w[0] + 8u, c.r[a0].w[0]);
                li(c, a0, g.read32(c.r[a2].w[0] + 4u));
                li(c, v1, g.read32(c.r[a2].w[0] + 8u));
                g.write32(c.r[v1].w[0] + 4u, c.r[a0].w[0]);
                g.write8(c.r[a2].w[0], u8(0u));
                li(c, v1, g.read32(c.r[a1].w[0] + 4u));
                li(c, v1, c.r[v1].w[0] - 1u);
                g.cycles(11);
                g.write32(c.r[a1].w[0] + 4u, c.r[v1].w[0]);
            }
        } else {
            g.cycles(2);
            ir_ba68 = arg1 != 0ull;
            if (!ir_ba68) {
                c.r[v1].d[0] = nodo << 32;
                c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
                li(c, v1, g.read32(c.r[v1].w[0] + 16u));
                c.r[v1].d[0] = g.read8(c.r[v1].w[0] + 392u);
                g.cycles(6);
                ir_ba68 = c.r[v1].d[0] == 0ull;
            }
        }
        if (ir_ba68) {
            c.r[v0].d[0] = nodo << 32;
            c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
            li(c, v0, g.read32(c.r[v0].w[0] + 16u));
            li(c, a0, g.read32(c.r[v0].w[0] + 28u));
            temp9 = g.read32(c.r[a0].w[0] + 8u);
            temp9 = g.read32(temp9 + 44u);
            g.cycles(8);
            { const std::uint32_t t = temp9; co_await g.invoke(t, 0x001BBA88u); }
            c.r[v1].d[0] = nodo << 32;
            li(c, a0, 1u);
            c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
            li(c, a1, g.read32(c.r[v1].w[0] + 16u));
            li(c, v1, 2u);
            g.write8(c.r[a1].w[0] + 384u, u8(c.r[a0].w[0]));
            g.cycles(8);
            g.write32(c.r[a1].w[0] + 388u, c.r[v1].w[0]);
            co_await g.loop(0x001BB9E0u);
        }
        c.r[v1].d[0] = nodo << 32;
        c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
        nodo = word(g.read32(c.r[v1].w[0] + 8u));
        c.r[v1].d[0] = nodo_final << 32;
        c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
        g.cycles(7);
        if (nodo != c.r[v1].d[0]) {
            co_await g.loop(0x001BB928u);
            continue;
        }
        break;
    }
    g.cycles(1);
    g.cycles(2);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// dialogue_window_init_fields_and_lines_0018A010: inicializa campos de objeto+812..968 con la tabla +368 y llamadas a call_methods_0016A250, dialogue_move_two_point_pairs_0016A1E0,
// dialogue_copy_vec4_return_self_00142630, dialogue_copy_byte_return_self_00142620 y dialogue_window_setup_from_line_table_00142430.
Task dialogue_window_init_fields_and_lines_0018A010(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino;
    std::uint32_t fp1;
    std::uint32_t fp2;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    g.write8(c.r[a0].w[0] + 968u, u8(0u));
    g.write32(c.r[a0].w[0] + 948u, 0u);
    destino = g.read32(c.r[a0].w[0] + ventana_dialogo::tabla_virtual);
    destino = g.read32(destino + 368u);
    g.cycles(13);
    const std::uint64_t arg2 = c.r[a2].d[0];
    co_await g.invoke(destino, 0x0018A044u);
    g.cycles(2);
    li(c, a0, u32(objeto) + ventana_dialogo::rectangulo_hijo);
    co_await g.invoke(fn::call_methods_0016A250, 0x0018A04Cu);
    c.f[12] = g.read32(u32(arg1));
    c.f[13] = g.read32(u32(arg1) + 4u);
    g.cycles(4);
    li(c, a0, u32(objeto) + ventana_dialogo::rectangulo_hijo);
    co_await g.invoke(fn::dialogue_move_two_point_pairs_0016A1E0, 0x0018A05Cu);
    c.r[v0].d[0] = word(0x4B7FFFFFu);
    g.write32(u32(objeto) + ventana_dialogo::profundidad, c.r[v0].w[0]);
    destino = g.read32(u32(objeto) + ventana_dialogo::rectangulo_hijo);
    destino = g.read32(destino + 104u);
    g.cycles(7);
    li(c, a0, u32(objeto) + ventana_dialogo::rectangulo_hijo);
    co_await g.invoke(destino, 0x0018A078u);
    fp2 = g.read32(u32(arg1) + 8u);
    fp1 = g.read32(u32(arg1));
    c.f[0] = g.read32(u32(objeto) + ventana_dialogo::posicion_x);
    fp1 = fp::ee::sub(c.fcr31, fp2, fp1);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], fp1);
    g.write32(u32(objeto) + ventana_dialogo::posicion_fin_x, c.f[0]);
    destino = g.read32(u32(objeto) + ventana_dialogo::rectangulo_hijo);
    destino = g.read32(destino + 108u);
    g.cycles(10);
    li(c, a0, u32(objeto) + ventana_dialogo::rectangulo_hijo);
    co_await g.invoke(destino, 0x0018A0A0u);
    fp2 = g.read32(u32(arg1) + 12u);
    fp1 = g.read32(u32(arg1) + 4u);
    c.f[0] = g.read32(u32(objeto) + ventana_dialogo::posicion_y);
    fp1 = fp::ee::sub(c.fcr31, fp2, fp1);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], fp1);
    g.write32(u32(objeto) + ventana_dialogo::posicion_fin_y, c.f[0]);
    destino = g.read32(u32(objeto) + ventana_dialogo::rectangulo_hijo);
    destino = g.read32(destino + 112u);
    g.cycles(10);
    li(c, a0, u32(objeto) + ventana_dialogo::rectangulo_hijo);
    co_await g.invoke(destino, 0x0018A0C8u);
    destino = g.read32(u32(objeto) + ventana_dialogo::rectangulo_hijo);
    li(c, a0, u32(objeto) + ventana_dialogo::rectangulo_hijo);
    destino = g.read32(destino + 28u);
    g.cycles(5);
    li(c, a1, 2u);
    co_await g.invoke(destino, 0x0018A0DCu);
    g.write32(u32(objeto) + 952u, 0u);
    c.r[v0].sd[0] = i32(0x004C0000u);
    li(c, v1, g.read32(c.r[gp].w[0] - gp_::puntero_contexto_grafico));
    li(c, v0, c.r[v0].w[0] - 25808u);  // dato tv_ventana_dialogo
    li(c, a0, c.r[sp].w[0] + 64u);
    li(c, a1, u32(objeto) + ventana_dialogo::posicion_x);
    c.f[0] = g.read32(c.r[v1].w[0] + 56u);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    g.write32(u32(objeto) + 960u, c.f[0]);
    g.write32(u32(objeto) + 944u, u32(arg2));
    g.cycles(12);
    g.write32(c.r[sp].w[0] + 160u, c.r[v0].w[0]);
    co_await g.invoke(fn::dialogue_copy_vec4_return_self_00142630, 0x0018A10Cu);
    c.f[0] = g.read32(u32(objeto) + ventana_dialogo::profundidad);
    li(c, a0, c.r[sp].w[0] + 84u);
    li(c, a1, u32(objeto) + 836u);
    g.cycles(5);
    g.write32(c.r[sp].w[0] + 80u, c.f[0]);
    co_await g.invoke(fn::dialogue_copy_vec4_return_self_00142630, 0x0018A120u);
    li(c, a0, c.r[sp].w[0] + 100u);
    g.cycles(3);
    li(c, a1, u32(objeto) + 852u);
    co_await g.invoke(fn::dialogue_copy_byte_return_self_00142620, 0x0018A12Cu);
    c.r[v0].sd[0] = i16(g.read16(u32(objeto) + 854u));
    li(c, a0, c.r[sp].w[0] + 136u);
    li(c, a1, u32(objeto) + 888u);
    g.write16(c.r[sp].w[0] + 102u, u16(c.r[v0].w[0]));
    c.f[0] = g.read32(u32(objeto) + 856u);
    g.write32(c.r[sp].w[0] + 104u, c.f[0]);
    c.f[0] = g.read32(u32(objeto) + 860u);
    g.write32(c.r[sp].w[0] + 108u, c.f[0]);
    c.f[0] = g.read32(u32(objeto) + 864u);
    g.write32(c.r[sp].w[0] + 112u, c.f[0]);
    c.f[0] = g.read32(u32(objeto) + 868u);
    g.write32(c.r[sp].w[0] + 116u, c.f[0]);
    c.f[0] = g.read32(u32(objeto) + 872u);
    g.write32(c.r[sp].w[0] + 120u, c.f[0]);
    c.f[0] = g.read32(u32(objeto) + 876u);
    g.write32(c.r[sp].w[0] + 124u, c.f[0]);
    fp1 = g.read32(u32(objeto) + 880u);
    c.f[0] = g.read32(u32(objeto) + 884u);
    g.write32(c.r[sp].w[0] + 128u, fp1);
    g.cycles(21);
    g.write32(c.r[sp].w[0] + 132u, c.f[0]);
    co_await g.invoke(fn::dialogue_copy_vec4_return_self_00142630, 0x0018A180u);
    c.f[0] = g.read32(u32(objeto) + 904u);
    c.r[a0].d[0] = objeto;
    li(c, a1, c.r[sp].w[0] + 64u);
    g.write32(c.r[sp].w[0] + 152u, c.f[0]);
    c.f[0] = g.read32(u32(objeto) + 908u);
    g.write32(c.r[sp].w[0] + 156u, c.f[0]);
    li(c, a2, g.read32(u32(objeto) + 944u));
    g.cycles(9);
    c.r[a3].d[0] = 0ull;
    co_await g.invoke(fn::dialogue_window_setup_from_line_table_00142430, 0x0018A1A4u);
    fp1 = g.read32(u32(arg1) + 12u);
    c.f[0] = g.read32(u32(arg1) + 4u);
    c.f[0] = fp::ee::sub(c.fcr31, fp1, c.f[0]);
    g.write32(u32(objeto) + 184u, c.f[0]);
    c.r[v0].d[0] = g.read8(u32(objeto) + ventana_dialogo::banderas_byte_alto);
    c.r[v0].d[0] = c.r[v0].d[0] | 1ull;
    g.write8(u32(objeto) + ventana_dialogo::banderas_byte_alto, u8(c.r[v0].w[0]));
    destino = g.read32(u32(objeto) + ventana_dialogo::tabla_virtual);
    destino = g.read32(destino + 388u);
    g.cycles(11);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(destino, 0x0018A1D0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// dialogue_window_setup_from_line_table_00142430: a0 = ventana, a1 = origen, a2 = tabla_lineas, a3 = parametro a3. Pone en 0 banderas y otros campos
// de la ventana (bytes, 16 bits y palabras entre +505 y +810; 20 en ventana+540 y -1 en ventana+810). Crea con
// operator_new_00100590 (8 bytes) un objeto (palabra en +0 y 16 bits en +4 en 0) y lo guarda en cursor_texto. Copia a
// la pila (sp+80..sp+172) con dialogue_copy_vec4_return_self_00142630, dialogue_copy_vec4_return_self_00142630, dialogue_copy_byte_return_self_00142620 y dialogue_copy_vec4_return_self_00142630 campos leidos de origen
// (+16..+92) y llama text_window_setup_001447B0 con a0 = ventana+16, a1 = sp+80 y a2 = parametro a3. Escribe 50 en ventana+estado;
// si tabla_lineas no es 0 la guarda en ventana+tabla_lineas y en la palabra en cursor_texto, y llama por tabla
// (palabra en (palabra en ventana+tabla_virtual)+180) con a0 = ventana y a1 = 0. Crea un objeto de 16 bytes (4
// palabras en 0) y lo guarda en ventana+608; 4 veces (paso 4 en ventana) pone en 0 la palabra en +776 y guarda en +792
// el arreglo de 16 bytes creado con operator_new_array_00100480. Escribe 0 en ventana+644 y 1 en ventana+activa y
// ventana+773. Retorna v0.
Task dialogue_window_setup_from_line_table_00142430(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint64_t ventana = c.r[a0].d[0];
    std::uint64_t origen = c.r[a1].d[0];
    std::uint64_t tabla_lineas = c.r[a2].d[0];
    std::uint64_t parametro_a3 = c.r[a3].d[0];
    li(c, v1, 20u);
    li(c, v0, 0u - 1u);
    const std::uint32_t base = c.r[a0].w[0];
    g.write8(base + ventana_texto::banderas, u8(0u));
    g.write8(base + ventana_texto::banderas_extra, u8(0u));
    c.r[a1].d[0] = g.read8(base + ventana_texto::banderas_extra);
    c.r[a1].d[0] = c.r[a1].d[0] & 253ull;
    g.write8(base + ventana_texto::banderas_extra, u8(c.r[a1].w[0]));
    g.write32(base + 636u, 0u);
    g.write32(base + ventana_texto::tiempo, 0u);
    g.write16(base + ventana_texto::contador_cuadros, u16(0u));
    g.write16(base + ventana_texto::estado, u16(0u));
    g.write16(base + ventana_texto::paso_estado, u16(paso_ventana::espera_inicial));
    g.write16(base + 540u, u16(c.r[v1].w[0]));
    g.write16(base + ventana_texto::cantidad_entradas, u16(0u));
    g.write16(base + ventana_texto::opcion_elegida, u16(0u));
    g.write32(base + ventana_texto::cajas_opciones, 0u);
    g.write16(base + ventana_texto::indice_mando, u16(c.r[v0].w[0]));
    g.cycles(29);
    { li(c, a0, 8u); co_await g.invoke(fn::operator_new_00100590, 0x001424A4u); }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.write32(c.r[v0].w[0], 0u);
        g.cycles(3);
        g.write16(c.r[v0].w[0] + 4u, u16(0u));
        co_await g.loop(0x001424ACu);
    }
    const std::uint32_t ventana32 = u32(ventana);
    const std::uint32_t origen32 = u32(origen);
    g.write32(ventana32 + ventana_texto::cursor_texto, c.r[v0].w[0]);
    li(c, a0, c.r[sp].w[0] + 80u);
    c.r[v0].sd[0] = i32(0x004C0000u);
    c.r[a1].d[0] = origen;
    li(c, v0, c.r[v0].w[0] - 25808u);  // dato tv_ventana_dialogo
    g.cycles(7);
    { g.write32(c.r[sp].w[0] + 176u, c.r[v0].w[0]); co_await g.invoke(fn::dialogue_copy_vec4_return_self_00142630, 0x001424C8u); }
    c.f[0] = g.read32(origen32 + 16u);
    li(c, a0, c.r[sp].w[0] + 100u);
    li(c, a1, origen32 + 20u);
    g.cycles(5);
    { g.write32(c.r[sp].w[0] + 96u, c.f[0]); co_await g.invoke(fn::dialogue_copy_vec4_return_self_00142630, 0x001424DCu); }
    li(c, a0, c.r[sp].w[0] + 116u);
    g.cycles(3);
    { li(c, a1, origen32 + 36u); co_await g.invoke(fn::dialogue_copy_byte_return_self_00142620, 0x001424E8u); }
    c.f[0] = g.read32(origen32 + 40u);
    c.r[v0].sd[0] = i16(g.read16(origen32 + 38u));
    const std::uint32_t palabra_44 = g.read32(origen32 + 44u);
    li(c, a0, c.r[sp].w[0] + 152u);
    const std::uint32_t palabra_48 = g.read32(origen32 + 48u);
    li(c, a1, origen32 + 72u);
    const std::uint32_t palabra_52 = g.read32(origen32 + 52u);
    const std::uint32_t palabra_56 = g.read32(origen32 + 56u);
    const std::uint32_t palabra_60 = g.read32(origen32 + 60u);
    g.write32(c.r[sp].w[0] + 120u, c.f[0]);
    g.write16(c.r[sp].w[0] + 118u, u16(c.r[v0].w[0]));
    const std::uint32_t palabra_64 = g.read32(origen32 + 64u);
    c.f[0] = g.read32(origen32 + 68u);
    g.write32(c.r[sp].w[0] + 124u, palabra_44);
    g.write32(c.r[sp].w[0] + 128u, palabra_48);
    g.write32(c.r[sp].w[0] + 132u, palabra_52);
    g.write32(c.r[sp].w[0] + 136u, palabra_56);
    g.write32(c.r[sp].w[0] + 140u, palabra_60);
    g.write32(c.r[sp].w[0] + 144u, palabra_64);
    g.cycles(21);
    { g.write32(c.r[sp].w[0] + 148u, c.f[0]); co_await g.invoke(fn::dialogue_copy_vec4_return_self_00142630, 0x0014253Cu); }
    const std::uint32_t palabra_88 = g.read32(origen32 + 88u);
    c.r[a2].d[0] = parametro_a3;
    c.f[0] = g.read32(origen32 + 92u);
    li(c, a0, ventana32 + ventana_texto::glifos);
    li(c, a1, c.r[sp].w[0] + 80u);
    g.write32(c.r[sp].w[0] + 168u, palabra_88);
    g.cycles(8);
    { g.write32(c.r[sp].w[0] + 172u, c.f[0]); co_await g.invoke(fn::text_window_setup_001447B0, 0x0014255Cu); }
    li(c, v0, estado_ventana_texto::en_reposo);
    g.cycles(3);
    {
        const bool sin_lineas = tabla_lineas == 0ull;
        g.write16(ventana32 + ventana_texto::estado, u16(c.r[v0].w[0]));
        if (!sin_lineas) {
            g.write32(ventana32 + ventana_texto::tabla_lineas, u32(tabla_lineas));
            c.r[a0].d[0] = ventana;
            li(c, v0, g.read32(ventana32 + ventana_texto::cursor_texto));
            g.write32(c.r[v0].w[0], u32(tabla_lineas));
            metodo = g.read32(ventana32 + ventana_texto::tabla_virtual);
            metodo = g.read32(metodo + 180u);
            g.cycles(8);
            { const std::uint32_t destino = metodo; c.r[a1].d[0] = 0ull; co_await g.invoke(destino, 0x00142588u); }
        }
    }
    g.cycles(2);
    { li(c, a0, 16u); co_await g.invoke(fn::operator_new_00100590, 0x00142590u); }
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.write32(c.r[v0].w[0], 0u);
        g.write32(c.r[v0].w[0] + 4u, 0u);
        g.write32(c.r[v0].w[0] + 8u, 0u);
        g.cycles(5);
        g.write32(c.r[v0].w[0] + 12u, 0u);
        co_await g.loop(0x00142598u);
    }
    g.write32(ventana32 + ventana_texto::puntero_posicion_marcada, c.r[v0].w[0]);
    std::uint64_t indice = 0ull;
    std::uint64_t entrada = ventana;
    g.cycles(3);
    bool repetir;
    do {
        li(c, a0, 16u);
        g.cycles(3);
        { g.write32(u32(entrada) + 776u, 0u); co_await g.invoke(fn::operator_new_array_00100480, 0x001425B0u); }
        indice = word(u32(indice) + 1u);
        g.write32(u32(entrada) + 792u, c.r[v0].w[0]);
        c.r[v1].d[0] = i64(indice) < 4ll ? 1ull : 0ull;
        g.cycles(5);
        repetir = c.r[v1].d[0] != 0ull;
        entrada = word(u32(entrada) + 4u);
        if (repetir) { co_await g.loop(0x001425A4u); }
    } while (repetir);
    g.write32(ventana32 + ventana_texto::parametro_escalado, 0u);
    li(c, v1, 1u);
    g.write8(ventana32 + ventana_texto::activa, u8(c.r[v1].w[0]));
    g.cycles(5);
    g.write8(ventana32 + ventana_texto::visibilidad_glifos, u8(c.r[v1].w[0]));
    g.cycles(7);
    { co_return c.r[v0].d[0]; }
}

// dialogue_char_table_search_and_measure_00144570: busca con a1 (16 bits) en una tabla de pares de 16 bits (a2 menos 12000 o menos 17984 segun el byte en
// a0+408 &1), llama a get_game_001363C0 y a expand_4bit_pixels_into_text_buffer_00153260 (retaddr 0x144784); devuelve v0.
Task dialogue_char_table_search_and_measure_00144570(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint32_t fp3 = c.f[3];
    std::uint32_t fp4 = c.f[4];
    std::uint32_t fp5 = c.f[5];
    std::uint32_t fp6 = c.f[6];
    std::uint64_t entrada;
    const std::uint64_t objeto = c.r[a0].d[0];
    c.r[v0].d[0] = g.read8(c.r[a0].w[0] + 408u);
    c.r[a3].d[0] = c.r[v0].d[0] & 1ull;
    g.cycles(10);
    const std::uint64_t arg2 = c.r[a2].d[0];
    if (c.r[a3].d[0] != 0ull) {
        c.r[a2].sd[0] = i32(0x00410000u);
        g.cycles(3);
        li(c, a2, c.r[a2].w[0] - 12000u);
    } else {
        c.r[a2].sd[0] = i32(0x00410000u);
        li(c, a2, c.r[a2].w[0] - 17984u);  // dato tabla_caracteres_dialogo
        g.cycles(2);
    }
    c.r[a0].d[0] = c.r[a1].d[0] & 65535ull;
    c.r[t1].d[0] = 0ull;
    c.r[a1].d[0] = g.read16(c.r[a2].w[0]);
    c.r[t0].d[0] = 1ull;
    g.cycles(4);
    bool again;
    do {
        c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[t0].d[0] & 65535ull;
        li(c, v0, c.r[v1].w[0] + c.r[v0].w[0]);
        li(c, v0, u32(i32(c.r[v0].w[0]) >> 1));
        c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
        li(c, v0, c.r[v1].w[0] << 2);
        li(c, v0, c.r[a2].w[0] + c.r[v0].w[0]);
        c.r[v0].d[0] = g.read16(c.r[v0].w[0]);
        const bool menor = c.r[v0].sd[0] < c.r[a0].sd[0];
        g.cycles(11);
        if (menor) {
            li(c, v0, c.r[v1].w[0] + 1u);
            g.cycles(3);
            c.r[t0].d[0] = c.r[v0].d[0] & 65535ull;
        } else {
            c.r[a1].d[0] = c.r[v1].d[0];
            g.cycles(2);
        }
        c.r[v1].d[0] = c.r[t0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[a1].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v0].d[0] != 0ull;
        if (again) { co_await g.loop(0x001445BCu); }
    } while (again);
    li(c, v0, c.r[v1].w[0] << 2);
    li(c, v1, c.r[a2].w[0] + c.r[v0].w[0]);
    c.r[v0].d[0] = g.read16(c.r[v1].w[0]);
    g.cycles(5);
    if (c.r[a0].d[0] == c.r[v0].d[0]) {
        c.r[t1].sd[0] = i16(g.read16(c.r[v1].w[0] + 2u));
        g.cycles(1);
    }
    std::uint64_t desp = c.r[t1].d[0] << 48;
    c.r[v0].d[0] = 0ull < c.r[a3].d[0] ? 1ull : 0ull;
    g.cycles(4);
    desp = u64(i64(desp) >> 48);
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].sd[0] = i32(0x00410000u);
        c.r[v0].sd[0] = i16(g.read16(c.r[v0].w[0] - 17984u));  // dato tabla_caracteres_dialogo
        li(c, v0, u32(desp) + c.r[v0].w[0]);
        desp = c.r[v0].d[0] << 48;
        desp = u64(i64(desp) >> 48);
        g.cycles(5);
    }
    g.cycles(2);
    co_await g.invoke(fn::get_game_001363C0, 0x00144658u);
    li(c, v1, g.read32(c.r[v0].w[0]));
    fp2 = g.read32(u32(objeto) + 420u);
    fp1 = g.read32(u32(objeto) + 440u);
    fp4 = g.read32(u32(objeto) + 416u);
    fp3 = g.read32(u32(objeto) + 448u);
    c.f[0] = g.read32(u32(objeto) + 436u);
    fp5 = g.read32(c.r[v1].w[0] + 4u);
    c.r[v0].d[0] = desp << 48;
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 48);
    fp6 = g.read32(c.r[v1].w[0]);
    li(c, a0, c.r[v0].w[0] << 2);
    fp1 = fp::ee::add(c.fcr31, fp2, fp1);
    g.write32(c.r[sp].w[0] + 76u, fp5);
    li(c, v0, g.read32(c.r[sp].w[0] + 76u));
    fp3 = fp::ee::add(c.fcr31, fp4, fp3);
    fp1 = fp::ee::add(c.fcr31, c.f[0], fp1);
    li(c, v1, g.read32(c.r[v0].w[0] + 20u));
    c.f[0] = fp::cvt_w_s(fp3);
    li(c, v1, c.r[v1].w[0] + c.r[a0].w[0]);
    li(c, v0, g.read32(c.r[v0].w[0] + 24u));
    li(c, v1, g.read32(c.r[v1].w[0]));
    li(c, a2, c.f[0]);
    g.write32(c.r[sp].w[0] + 72u, fp6);
    entrada = word(c.r[v0].w[0] + c.r[v1].w[0]);
    c.r[v0].d[0] = g.read16(u32(entrada) + 28u);
    c.r[t1].d[0] = g.read16(u32(entrada) + 38u);
    c.r[a0].d[0] = g.read16(u32(entrada) + 36u);
    li(c, v0, c.r[v0].w[0] + 8u);
    li(c, v0, u32(entrada) + c.r[v0].w[0]);
    g.cycles(31);
    const bool t1_neg = c.r[t1].sd[0] < 0;
    li(c, a1, c.r[v0].w[0] + 8u);
    if (!t1_neg) {
        c.f[0] = c.r[t1].w[0];
        g.cycles(3);
        c.f[0] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, c.r[t1].w[0] >> 1);
        c.r[v0].d[0] = c.r[t1].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = c.r[v1].w[0];
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        g.cycles(7);
    }
    c.f[0] = fp::ee::sub(c.fcr31, fp1, c.f[0]);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, a3, c.f[0]);
    g.cycles(5);
    if (c.r[a0].sd[0] >= 0) {
        c.f[0] = c.r[a0].w[0];
        g.cycles(3);
        c.f[0] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, c.r[a0].w[0] >> 1);
        c.r[v0].d[0] = c.r[a0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = c.r[v1].w[0];
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        g.cycles(7);
    }
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, t0, c.f[0]);
    g.cycles(4);
    if (c.r[t1].sd[0] >= 0) {
        c.f[0] = c.r[t1].w[0];
        g.cycles(3);
        c.f[0] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, c.r[t1].w[0] >> 1);
        c.r[v0].d[0] = c.r[t1].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = c.r[v1].w[0];
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        g.cycles(7);
    }
    c.f[0] = fp::cvt_w_s(c.f[0]);
    c.r[a0].d[0] = objeto;
    li(c, t1, c.f[0]);
    g.cycles(5);
    c.r[t2].d[0] = arg2;
    co_await g.invoke(fn::expand_4bit_pixels_into_text_buffer_00153260, 0x00144784u);
    c.r[v0].d[0] = g.read16(u32(entrada) + 36u);
    li(c, v0, u32(i32(c.r[v0].w[0]) >> 1));
    c.f[0] = c.r[v0].w[0];
    c.f[0] = fp::cvt_s_w(c.f[0]);
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// dialogue_text_layout_from_code_list_00143FE0: a0 = objeto, a1 = puntero a una lista de 16 bits con signo, a2 = valor. Si la palabra en objeto+460 es
// menor que la palabra en objeto+436 la sustituye. Guarda la palabra en objeto+416 y recorre la lista: termina con -1,
// 255
// o 12; 1 llama por tabla (palabra en objeto+8 -> +128) y suma objeto+436 a objeto+460; 21 y 0 no hacen nada; 22 toma
// el
// siguiente elemento como a2; 200 llama dialogue_glyph_alloc_free_entry_001432B0 con el siguiente elemento y suma a objeto+416 un valor dividido
// por 2.0;
// 19 escribe en objeto+416 el siguiente elemento convertido a flotante; otro valor llama dialogue_char_table_search_and_measure_00144570 con a1 = valor
// & 65535 y a2 = a2 y suma el resultado (mas objeto+432 si el bit 0 del byte en objeto+408 es 0) a objeto+416. Al final
// compara 2.0*(objeto+416 - valor guardado) con la palabra en objeto+456 y la sustituye si es menor.
Task dialogue_text_layout_from_code_list_00143FE0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t temp9 = c.r[t9].w[0];
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t lista = c.r[a1].d[0];
    g.cycles(8);
    fp1 = g.read32(c.r[a0].w[0] + 436u);
    c.f[0] = g.read32(c.r[a0].w[0] + 460u);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(fp1));
    g.cycles(6);
    const bool menor_460 = (c.fcr31 & kFpuCondition) != 0;
    std::uint64_t valor_a2 = c.r[a2].d[0];
    if (menor_460) {
        g.cycles(2);
        g.write32(u32(objeto) + 460u, fp1);
        co_await g.loop(0x00144018u);
    }
    const std::uint32_t fp20 = g.read32(u32(objeto) + 416u);
    std::uint64_t posicion = 0ull;
    g.cycles(2);
    for (;;) {
        li(c, a0, u32(posicion) << 1);
        li(c, v1, 0u - 1u);
        li(c, a0, u32(lista) + c.r[a0].w[0]);
        c.r[a0].sd[0] = i16(g.read16(c.r[a0].w[0]));
        g.cycles(6);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            break;
        }
        li(c, v1, 255u);
        g.cycles(3);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            break;
        }
        li(c, v1, 12u);
        g.cycles(3);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            break;
        }
        li(c, v1, 1u);
        g.cycles(3);
        bool ir_al_final_con_bucle = false;
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            temp9 = g.read32(u32(objeto) + 8u);
            temp9 = g.read32(temp9 + 128u);
            g.cycles(4);
            { const std::uint32_t t = temp9; c.r[a0].d[0] = objeto; co_await g.invoke(t, 0x001440F8u); }
            fp1 = g.read32(u32(objeto) + 436u);
            c.f[0] = g.read32(u32(objeto) + 460u);
            c.f[0] = fp::ee::add(c.fcr31, fp1, c.f[0]);
            g.cycles(5);
            g.write32(u32(objeto) + 460u, c.f[0]);
            ir_al_final_con_bucle = true;
        } else {
            li(c, v1, 21u);
            g.cycles(3);
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                g.cycles(2);
                if (c.r[a0].d[0] != 0ull) {
                    li(c, v1, 22u);
                    g.cycles(3);
                    if (c.r[a0].d[0] == c.r[v1].d[0]) {
                        posicion = word(u32(posicion) + 2u);
                        li(c, v1, u32(posicion) << 1);
                        li(c, v1, u32(lista) + c.r[v1].w[0]);
                        g.cycles(5);
                        valor_a2 = u64(i16(g.read16(c.r[v1].w[0])));
                        ir_al_final_con_bucle = true;
                    } else {
                        li(c, v1, 200u);
                        g.cycles(3);
                        if (c.r[a0].d[0] == c.r[v1].d[0]) {
                            posicion = word(u32(posicion) + 2u);
                            li(c, v0, u32(posicion) << 1);
                            li(c, v0, u32(lista) + c.r[v0].w[0]);
                            c.r[a1].d[0] = g.read16(c.r[v0].w[0]);
                            g.cycles(6);
                            { c.r[a0].d[0] = objeto; co_await g.invoke(fn::dialogue_glyph_alloc_free_entry_001432B0, 0x00144138u); }
                            c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
                            g.cycles(3);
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
                            c.r[v1].sd[0] = i32(f32(2.0f));
                            fp1 = c.r[v1].w[0];
                            c.f[0] = g.read32(u32(objeto) + 416u);
                            fp1 = fp::ee::div(c.fcr31, fp2, fp1);
                            c.f[0] = fp::ee::add(c.fcr31, fp1, c.f[0]);
                            g.cycles(8);
                            g.write32(u32(objeto) + 416u, c.f[0]);
                            ir_al_final_con_bucle = true;
                        } else {
                            li(c, v1, 19u);
                            g.cycles(3);
                            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                                c.r[a1].d[0] = c.r[a0].d[0] & 65535ull;
                                c.r[a2].d[0] = valor_a2;
                                g.cycles(4);
                                { c.r[a0].d[0] = objeto; co_await g.invoke(fn::dialogue_char_table_search_and_measure_00144570, 0x0014419Cu); }
                                c.r[v1].d[0] = g.read8(u32(objeto) + 408u);
                                c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
                                g.cycles(4);
                                if (c.r[v1].d[0] != 0ull) {
                                    fp1 = 0u;
                                    g.cycles(3);
                                    fp1 = fp::ee::add(c.fcr31, c.f[0], fp1);
                                } else {
                                    fp1 = g.read32(u32(objeto) + 432u);
                                    fp1 = fp::ee::add(c.fcr31, c.f[0], fp1);
                                    g.cycles(2);
                                }
                                c.f[0] = g.read32(u32(objeto) + 416u);
                                c.f[0] = fp::ee::add(c.fcr31, c.f[0], fp1);
                                g.cycles(4);
                                g.write32(u32(objeto) + 416u, c.f[0]);
                                ir_al_final_con_bucle = true;
                            } else {
                                posicion = word(u32(posicion) + 2u);
                                li(c, v1, u32(posicion) << 1);
                                li(c, v1, u32(lista) + c.r[v1].w[0]);
                                c.r[v1].d[0] = g.read16(c.r[v1].w[0]);
                                g.cycles(6);
                                if (c.r[v1].sd[0] >= 0) {
                                    c.f[0] = c.r[v1].w[0];
                                    g.cycles(3);
                                    c.f[0] = fp::cvt_s_w(c.f[0]);
                                } else {
                                    li(c, a0, c.r[v1].w[0] >> 1);
                                    c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
                                    c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
                                    c.f[0] = c.r[a0].w[0];
                                    c.f[0] = fp::cvt_s_w(c.f[0]);
                                    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                                    g.cycles(7);
                                }
                                g.write32(u32(objeto) + 416u, c.f[0]);
                                g.cycles(1);
                            }
                        }
                    }
                }
            }
        }
        if (ir_al_final_con_bucle) {
            co_await g.loop(0x001440D8u);
        }
        g.cycles(2);
        posicion = word(u32(posicion) + 1u);
        co_await g.loop(0x00144020u);
    }
    fp2 = g.read32(u32(objeto) + 416u);
    c.r[v1].sd[0] = i32(f32(2.0f));
    fp1 = c.r[v1].w[0];
    c.f[0] = g.read32(u32(objeto) + 456u);
    fp2 = fp::ee::sub(c.fcr31, fp2, fp20);
    fp1 = fp::ee::mul(c.fcr31, fp1, fp2);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(fp1));
    g.cycles(9);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.cycles(2);
        g.write32(u32(objeto) + 456u, fp1);
        co_await g.loop(0x001441F4u);
    }
    g.cycles(2);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// scene_player_init_default_state_001BEAE0: a0 = escena. Escribe valores iniciales en escena (bytes, palabras y 16 bits entre +132 y +1816, con
// 1.0 en volumen_musica y volumen_voz y -1 en varias palabras). Crea con operator_new_00100590 (32 bytes) un objeto;
// si lo obtiene escribe 0 (16 bits) en objeto+24 y 0 en objeto+28, crea con operator_new_array_00100480 (1296 bytes) y
// si lo obtiene llama construct_new_array_001022A0 con a1 = 0x001C0000-4816, a2 = 0, a3 = 20, t0 = 64; guarda el
// arreglo en objeto+8, escribe 64 en objeto+0 y 0 en objeto+4 y recorre la cantidad leida en objeto+0 poniendo 0 en el
// byte en +0 y las palabras en +4 y +8 de cada elemento de 20 bytes; escribe 1 en el byte objeto+12 y la direccion
// objeto+12 en objeto+20 y objeto+16. Guarda el objeto en escena+capas. Luego pone en 0 8 pasos (de 32 bytes) de 8
// palabras en +1056 y 8 en +1312, 6 pasos de 8 palabras desde +1616, -1 en varias palabras, 4 en escena+1816 y 0
// (16 bits) en escena+0. Retorna v0 tal como queda tras la ultima llamada.
Task scene_player_init_default_state_001BEAE0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t arreglo = c.r[s0].d[0];
    std::uint64_t objeto_capas = c.r[s1].d[0];
    std::uint64_t escena = c.r[s2].d[0];
    li(c, v0, 1u);
    li(c, v1, 0u - 1u);
    escena = c.r[a0].d[0];
    const std::uint32_t base = c.r[a0].w[0];
    g.write8(base + 281u, u8(c.r[v0].w[0]));
    g.write32(base + 1812u, c.r[v1].w[0]);
    c.r[v0].sd[0] = i32(f32(1.0f));
    g.write32(base + 148u, c.r[v1].w[0]);
    g.write8(base + 156u, u8(0u));
    g.write32(base + 160u, 0u);
    g.write32(base + 728u, 0u);
    g.write32(base + 828u, 0u);
    g.write16(base + 836u, u16(0u));
    g.write32(base + reproductor_escena::volumen_musica, c.r[v0].w[0]);
    g.write16(base + 838u, u16(0u));
    g.write32(base + reproductor_escena::volumen_voz, c.r[v0].w[0]);
    g.write32(base + 840u, c.r[v1].w[0]);
    g.write32(base + 848u, c.r[v1].w[0]);
    g.write32(base + 864u, c.r[v1].w[0]);
    g.write32(base + 844u, c.r[v1].w[0]);
    g.write32(base + 852u, c.r[v1].w[0]);
    g.write32(base + 868u, c.r[v1].w[0]);
    g.cycles(29);
    { li(c, a0, 32u); co_await g.invoke(fn::operator_new_00100590, 0x001BEB54u); }
    g.cycles(2);
    objeto_capas = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        const std::uint32_t objeto = u32(objeto_capas);
        g.write16(objeto + 24u, u16(0u));
        li(c, a0, 1296u);
        g.cycles(5);
        { g.write32(objeto + 28u, 0u); co_await g.invoke(fn::operator_new_array_00100480, 0x001BEC80u); }
        g.cycles(2);
        arreglo = c.r[v0].d[0];
        if (c.r[v0].d[0] != 0ull) {
            c.r[a1].sd[0] = i32(0x001C0000u);
            c.r[a0].d[0] = arreglo;
            li(c, a1, c.r[a1].w[0] - 4816u);
            c.r[a2].d[0] = 0ull;
            li(c, a3, 20u);
            g.cycles(8);
            { li(c, t0, 64u); co_await g.invoke(fn::construct_new_array_001022A0, 0x001BECECu); }
            g.cycles(2);
            arreglo = c.r[v0].d[0];
            co_await g.loop(0x001BEC88u);
        }
        g.write32(objeto + 8u, u32(arreglo));
        li(c, v1, 64u);
        g.write32(objeto, c.r[v1].w[0]);
        g.write32(objeto + 4u, 0u);
        li(c, v1, g.read32(objeto));
        li(c, a1, g.read32(objeto + 8u));
        g.cycles(8);
        {
            const bool sin_elementos = c.r[v1].d[0] == 0ull;
            li(c, a0, c.r[v1].w[0] - 1u);
            if (!sin_elementos) {
                // a1 recorre los elementos de 20 bytes; a0 cuenta hacia atras; v1 = a0 anterior
                bool repetir_elementos;
                do {
                    g.write8(c.r[a1].w[0], u8(0u));
                    c.r[v1].d[0] = c.r[a0].d[0];
                    g.write32(c.r[a1].w[0] + 4u, 0u);
                    li(c, a0, c.r[a0].w[0] - 1u);
                    g.write32(c.r[a1].w[0] + 8u, 0u);
                    g.cycles(7);
                    repetir_elementos = c.r[v1].d[0] != 0ull;
                    li(c, a1, c.r[a1].w[0] + 20u);
                    if (repetir_elementos) { co_await g.loop(0x001BECA8u); }
                } while (repetir_elementos);
                g.cycles(2);
                li(c, a0, 1u);
            } else {
                li(c, a0, 1u);
                g.cycles(1);
            }
        }
        li(c, v1, objeto + 12u);
        g.write8(objeto + 12u, u8(c.r[a0].w[0]));
        g.write32(objeto + 20u, c.r[v1].w[0]);
        g.cycles(5);
        { g.write32(objeto + 16u, c.r[v1].w[0]); co_await g.loop(0x001BEB5Cu); }
    }
    const std::uint32_t escena32 = u32(escena);
    g.write32(escena32 + reproductor_escena::capas, u32(objeto_capas));
    c.r[a1].d[0] = 0ull;
    g.write32(escena32 + reproductor_escena::linea_mensajes, 0u);
    c.r[a0].d[0] = escena;
    g.write32(escena32 + reproductor_escena::linea_visual, 0u);
    g.write32(escena32 + 136u, 0u);
    g.write32(escena32 + 132u, 0u);
    g.cycles(7);
    bool repetir_a;
    do {
        // 16 palabras en 0: escena+1056+4k y escena+1312+4k (k = 0..7) alternando; a0 avanza 32, a1 de 8 en 8 hasta 64
        const std::uint32_t grupo = c.r[a0].w[0];
        li(c, a1, c.r[a1].w[0] + 8u);
        c.r[v1].d[0] = c.r[a1].sd[0] < 64ll ? 1ull : 0ull;
        for (std::uint32_t k = 0; k < 8u; ++k) {
            g.write32(grupo + 1056u + 4u * k, 0u);
            g.write32(grupo + 1312u + 4u * k, 0u);
        }
        g.cycles(20);
        repetir_a = c.r[v1].d[0] != 0ull;
        li(c, a0, c.r[a0].w[0] + 32u);
        if (repetir_a) { co_await g.loop(0x001BEB78u); }
    } while (repetir_a);
    c.r[a1].d[0] = 0ull;
    c.r[a0].d[0] = escena;
    g.cycles(2);
    bool repetir_b;
    do {
        // 8 palabras en 0 desde a0+1616; a0 avanza 32, a1 de 8 en 8 hasta 48
        const std::uint32_t grupo = c.r[a0].w[0];
        li(c, a1, c.r[a1].w[0] + 8u);
        c.r[v1].d[0] = c.r[a1].sd[0] < 48ll ? 1ull : 0ull;
        for (std::uint32_t k = 0; k < 8u; ++k) {
            g.write32(grupo + 1616u + 4u * k, 0u);
        }
        g.cycles(12);
        repetir_b = c.r[v1].d[0] != 0ull;
        li(c, a0, c.r[a0].w[0] + 32u);
        if (repetir_b) { co_await g.loop(0x001BEBD0u); }
    } while (repetir_b);
    li(c, a0, 0u - 1u);
    li(c, v1, 4u);
    g.write32(escena32 + reproductor_escena::efectos, c.r[a0].w[0]);
    g.write32(escena32 + 744u, c.r[a0].w[0]);
    g.write32(escena32 + 756u, c.r[a0].w[0]);
    g.write32(escena32 + 768u, c.r[a0].w[0]);
    g.write32(escena32 + 780u, c.r[a0].w[0]);
    g.write32(escena32 + 792u, c.r[a0].w[0]);
    g.write32(escena32 + 804u, c.r[a0].w[0]);
    g.write32(escena32 + 816u, c.r[a0].w[0]);
    g.write8(escena32 + 272u, u8(0u));
    g.write8(escena32 + 280u, u8(0u));
    g.write8(escena32 + 1048u, u8(0u));
    g.write8(escena32 + 1049u, u8(0u));
    g.write8(escena32 + 1050u, u8(0u));
    g.write8(escena32 + 1052u, u8(0u));
    g.write32(escena32 + 704u, 0u);
    g.write32(escena32 + 688u, 0u);
    g.write32(escena32 + 692u, 0u);
    g.write8(escena32 + 708u, u8(0u));
    g.write8(escena32 + 709u, u8(0u));
    g.write32(escena32 + 712u, 0u);
    g.write32(escena32 + reproductor_escena::textos, 0u);
    g.write32(escena32 + 1816u, c.r[v1].w[0]);
    g.write16(escena32, u16(0u));
    g.cycles(27);
    g.write32(escena32 + 1028u, c.r[a0].w[0]);
    g.cycles(7);
    { co_return c.r[v0].d[0]; }
}

// scene_player_alloc_record_array_001C1130: reserva 496 bytes con operator_new_array_00100480 (y pone en cero la palabra en gp-29056).
// Si la reserva no es nula, la pasa a construct_new_array_001022A0 con a1 = 0x1C1390, a2 = 0, a3 = 20, t0 = 24 y guarda
// el resultado. Lo guarda en la palabra gp-29060. Despues recorre 3 entradas de 160 bytes desde esa direccion y
// pone en cero 40 campos (palabras y medias palabras) de cada una. Retorna v0 de la ultima llamada.
struct Dialogo1C1130Campo {
    std::uint32_t desplazamiento;
    bool media_palabra;
};

static const Dialogo1C1130Campo kDialogo1C1130Campos[40] = {
    {0u, false}, {4u, false}, {16u, true}, {8u, false}, {12u, false}, {20u, false},
    {24u, false}, {36u, true}, {28u, false}, {32u, false}, {40u, false}, {44u, false},
    {56u, true}, {48u, false}, {52u, false}, {60u, false}, {64u, false}, {76u, true},
    {68u, false}, {72u, false}, {80u, false}, {84u, false}, {96u, true}, {88u, false},
    {92u, false}, {100u, false}, {104u, false}, {116u, true}, {108u, false}, {112u, false},
    {120u, false}, {124u, false}, {136u, true}, {128u, false}, {132u, false}, {140u, false},
    {144u, false}, {156u, true}, {148u, false}, {152u, false},
};

// Reserva la tabla de 24 ranuras de archivo de 20 bytes, guarda el puntero en puntero_tabla_ranuras_de_escena, pone el contador de ranuras en 0 y
// limpia los campos +0, +4, +8, +12 y +16 de cada entrada.
Task scene_player_alloc_record_array_001C1130(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[s0].d[0];
    li(c, a0, 496u);
    g.cycles(6);
    { g.write32(c.r[gp].w[0] - gp_::contador_ranuras_archivo_escena, 0u); co_await g.invoke(fn::operator_new_array_00100480, 0x001C1148u); }
    g.cycles(2);
    objeto = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        c.r[a1].sd[0] = i32(0x001C0000u);
        c.r[a0].d[0] = objeto;
        li(c, a1, c.r[a1].w[0] + 5008u);
        c.r[a2].d[0] = 0ull;
        li(c, a3, 20u);
        g.cycles(7);
        { li(c, t0, 24u); co_await g.invoke(fn::construct_new_array_001022A0, 0x001C1370u); }
        g.cycles(2);
        objeto = c.r[v0].d[0];
        co_await g.loop(0x001C1150u);
    }
    g.write32(c.r[gp].w[0] - gp_::puntero_tabla_ranuras_de_escena, u32(objeto));
    c.r[a0].d[0] = 0ull;
    c.r[v1].d[0] = 0ull;
    g.cycles(3);
    bool otra_entrada;
    do {
        li(c, a0, c.r[a0].w[0] + 8u);
        c.r[a1].d[0] = c.r[a0].sd[0] < 24ll ? 1ull : 0ull;
        for (const Dialogo1C1130Campo &campo : kDialogo1C1130Campos) {
            li(c, a2, g.read32(c.r[gp].w[0] - gp_::puntero_tabla_ranuras_de_escena));
            li(c, a2, c.r[a2].w[0] + c.r[v1].w[0]);
            if (campo.media_palabra) {
                g.write16(c.r[a2].w[0] + campo.desplazamiento, u16(0u));
            } else {
                g.write32(c.r[a2].w[0] + campo.desplazamiento, 0u);
            }
        }
        g.cycles(124);
        otra_entrada = c.r[a1].d[0] != 0ull;
        li(c, v1, c.r[v1].w[0] + 160u);
        if (otra_entrada) { co_await g.loop(0x001C115Cu); }
    } while (otra_entrada);
    g.cycles(2);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// scene_player_update_fade_and_teardown_001BA8F0: a0 = objeto. Llama scene_player_advance_timer_field_112_001D9470 y lee el halfword en objeto+0 (estado). Si es 2 (rama final de la
// tabla de cuatro): llama scene_player_check_all_entries_idle_001BBD80 con a0 = objeto y, si v0 no es 0, call_136980_if_set_then_136cf0_00136940, libera la palabra en objeto+688
// con scene_node_data_destroy_001C0710 y operator_delete_00100400, la pone a 0, llama get_game_001363C0 y set_bit_in_global_flag_word_00139280. Si es 1: llama
// screen_fade_update_00188AC0 y screen_fade_is_done_00188A10 con a0 = objeto+288, y si ya termino llama por tabla,
// release_0016B120, recorre los nodos de objeto+1024 (byte en nodo[+16]+392 a 0 y llamada por tabla), llama scene_node_list_dismiss_and_free_001BB8F0
// con
// a1 = 0 y suma 1 al halfword en objeto+0. Si es 0: llama get_game_001363C0, screen_fade_start_00188F20 y update_fade_001CF3B0 por cada
// entrada de la lista en objeto[+828], y voice_slots_clear_001CC6B0 si la palabra en objeto+728 no es 0; suma 1 al halfword en
// objeto+0.
Task scene_player_update_fade_and_teardown_001BA8F0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t temp9 = c.r[t9].w[0];
    std::uint64_t objeto = c.r[s0].d[0];
    std::uint64_t nodo = c.r[s1].d[0];
    std::uint64_t fin_lista = c.r[s2].d[0];
    std::uint64_t cantidad = c.r[s1].d[0];
    std::uint64_t entradas = c.r[s2].d[0];
    std::uint64_t desplazamiento = c.r[s3].d[0];
    std::uint64_t indice = c.r[s4].d[0];
    std::uint64_t hijo = c.r[s1].d[0];
    g.cycles(9);
    { objeto = c.r[a0].d[0]; co_await g.invoke(fn::scene_player_advance_timer_field_112_001D9470, 0x001BA914u); }
    c.r[a0].d[0] = g.read16(u32(objeto));
    li(c, v1, 2u);
    g.cycles(4);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 1u);
        g.cycles(3);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            c.r[v0].sd[0] = i32(0x00510000u);
            c.f[12] = g.read32(c.r[v0].w[0] + 5904u);  // dato paso_tiempo_combate
            g.cycles(4);
            { li(c, a0, u32(objeto) + 288u); co_await g.invoke(fn::screen_fade_update_00188AC0, 0x001BAA04u); }
            g.cycles(2);
            { li(c, a0, u32(objeto) + 288u); co_await g.invoke(fn::screen_fade_is_done_00188A10, 0x001BAA0Cu); }
            g.cycles(2);
            if (c.r[v0].d[0] == 0ull) {
                g.cycles(1);
                g.cycles(7);
                { co_return c.r[v0].d[0]; }
            }
            temp9 = g.read32(u32(objeto) + 676u);
            temp9 = g.read32(temp9 + 12u);
            g.cycles(4);
            {
                const std::uint32_t t = temp9;
                li(c, a0, u32(objeto) + 288u);
                co_await g.invoke(t, 0x001BAA24u);
            }
            g.cycles(2);
            {
                li(c, a0, g.read32(u32(objeto) + 160u));
                co_await g.invoke(fn::release_0016B120, 0x001BAA2Cu);
            }
            li(c, a0, g.read32(u32(objeto) + 252u));
            temp9 = g.read32(c.r[a0].w[0] + 768u);
            temp9 = g.read32(temp9 + 176u);
            g.cycles(5);
            { const std::uint32_t t = temp9; co_await g.invoke(t, 0x001BAA40u); }
            li(c, v1, g.read32(u32(objeto) + 1024u));
            li(c, v0, g.read32(c.r[v1].w[0] + 16u));
            nodo = word(g.read32(c.r[v1].w[0] + 20u));
            fin_lista = word(g.read32(c.r[v0].w[0] + 8u));
            g.cycles(6);
            const bool lista_vacia = nodo == fin_lista;
            if (!lista_vacia) {
                bool otro_nodo;
                do {
                    c.r[v1].d[0] = nodo << 32;
                    c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
                    li(c, v0, g.read32(c.r[v1].w[0] + 16u));
                    g.write8(c.r[v0].w[0] + 392u, u8(0u));
                    li(c, v0, g.read32(c.r[v1].w[0] + 16u));
                    li(c, a0, g.read32(c.r[v0].w[0] + 28u));
                    temp9 = g.read32(c.r[a0].w[0] + 8u);
                    temp9 = g.read32(temp9 + 44u);
                    g.cycles(10);
                    { const std::uint32_t t = temp9; co_await g.invoke(t, 0x001BAA80u); }
                    c.r[v1].d[0] = nodo << 32;
                    c.r[v0].d[0] = fin_lista << 32;
                    c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
                    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
                    nodo = word(g.read32(c.r[v1].w[0] + 8u));
                    g.cycles(7);
                    otro_nodo = nodo != c.r[v0].d[0];
                    if (otro_nodo) { co_await g.loop(0x001BAA58u); }
                } while (otro_nodo);
                g.cycles(2);
            }
            temp9 = g.read32(u32(objeto) + 676u);
            if (lista_vacia) { g.cycles(1); }
            temp9 = g.read32(temp9 + 12u);
            g.cycles(3);
            {
                const std::uint32_t t = temp9;
                li(c, a0, u32(objeto) + 288u);
                co_await g.invoke(t, 0x001BAB34u);
            }
            c.r[a0].d[0] = objeto;
            g.cycles(3);
            { c.r[a1].d[0] = 0ull; co_await g.invoke(fn::scene_node_list_dismiss_and_free_001BB8F0, 0x001BAB40u); }
            c.r[v1].d[0] = g.read16(u32(objeto));
            li(c, v1, c.r[v1].w[0] + 1u);
            g.cycles(4);
            g.write16(u32(objeto), u16(c.r[v1].w[0]));
            co_await g.loop(0x001BAAF0u);
        } else {
            g.cycles(2);
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(2);
            } else {
                li(c, v0, g.read32(u32(objeto) + 688u));
                g.cycles(3);
                if (c.r[v0].d[0] != 0ull) {
                    g.write8(c.r[v0].w[0] + 392u, u8(0u));
                    li(c, v0, g.read32(u32(objeto) + 688u));
                    li(c, a0, g.read32(c.r[v0].w[0] + 28u));
                    temp9 = g.read32(c.r[a0].w[0] + 8u);
                    temp9 = g.read32(temp9 + 44u);
                    g.cycles(7);
                    { const std::uint32_t t = temp9; co_await g.invoke(t, 0x001BA968u); }
                    li(c, a0, g.read32(u32(objeto) + 688u));
                    li(c, v1, 1u);
                    li(c, v0, 2u);
                    g.write8(c.r[a0].w[0] + 384u, u8(c.r[v1].w[0]));
                    g.write32(c.r[a0].w[0] + 388u, c.r[v0].w[0]);
                    g.cycles(5);
                }
                g.cycles(2);
                { co_await g.invoke(fn::get_game_001363C0, 0x001BA984u); }
                li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
                g.cycles(3);
                if (c.r[a1].d[0] != 0ull) {
                    li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
                    g.cycles(1);
                }
                c.r[v0].d[0] = word(0x3DA3D70Au);
                c.f[12] = c.r[v0].w[0];
                g.cycles(5);
                { li(c, a0, u32(objeto) + 288u); co_await g.invoke(fn::screen_fade_start_00188F20, 0x001BA9A8u); }
                c.r[v1].sd[0] = i32(f32(0.5f));
                g.write32(c.r[sp].w[0] + 108u, c.r[v1].w[0]);
                c.r[v1].sd[0] = i32(0x00470000u);
                entradas = word(g.read32(u32(objeto) + 828u));
                cantidad = word(g.read32(c.r[v1].w[0] - 31088u));  // dato cantidad_entradas_fundido
                c.r[v1].sd[0] = i32(0x00470000u);
                li(c, v1, g.read32(c.r[v1].w[0] - 31088u));  // dato cantidad_entradas_fundido
                c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(10);
                indice = 0ull;
                if (c.r[v1].d[0] != 0ull) {
                    desplazamiento = 0ull;
                    g.cycles(1);
                    bool otra_entrada;
                    do {
                        li(c, v0, g.read32(u32(entradas) + 4u));
                        li(c, a1, c.r[sp].w[0] + 108u);
                        g.cycles(4);
                        {
                            li(c, a0, c.r[v0].w[0] + u32(desplazamiento));
                            co_await g.invoke(fn::update_fade_001CF3B0, 0x001BAB0Cu);
                        }
                        indice = word(u32(indice) + 1u);
                        c.r[v1].d[0] = i64(indice) <
                            i64(cantidad) ? 1ull : 0ull;
                        g.cycles(4);
                        otra_entrada = c.r[v1].d[0] != 0ull;
                        desplazamiento = word(u32(desplazamiento) + 40u);
                        if (otra_entrada) { co_await g.loop(0x001BAAFCu); }
                    } while (otra_entrada);
                    g.cycles(2);
                    li(c, a0, g.read32(u32(objeto) + 728u));
                    co_await g.loop(0x001BA9D4u);
                } else {
                    li(c, a0, g.read32(u32(objeto) + 728u));
                    g.cycles(1);
                }
                g.cycles(2);
                if (c.r[a0].d[0] != 0ull) {
                    g.cycles(2);
                    { li(c, a1, 250u); co_await g.invoke(fn::voice_slots_clear_001CC6B0, 0x001BA9E4u); }
                }
                c.r[v1].d[0] = g.read16(u32(objeto));
                li(c, v1, c.r[v1].w[0] + 1u);
                g.cycles(4);
                g.write16(u32(objeto), u16(c.r[v1].w[0]));
            }
        }
    } else {
        g.cycles(2);
        { c.r[a0].d[0] = objeto; co_await g.invoke(fn::scene_player_check_all_entries_idle_001BBD80, 0x001BAAACu); }
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(1);
            g.cycles(7);
            { co_return c.r[v0].d[0]; }
        }
        g.cycles(2);
        { c.r[a0].d[0] = objeto; co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x001BAABCu); }
        hijo = word(g.read32(u32(objeto) + 688u));
        g.cycles(3);
        if (hijo != 0ull) {
            g.cycles(2);
            { c.r[a0].d[0] = hijo; co_await g.invoke(fn::scene_node_data_destroy_001C0710, 0x001BAAD0u); }
            g.cycles(2);
            { c.r[a0].d[0] = hijo; co_await g.invoke(fn::operator_delete_00100400, 0x001BAAD8u); }
        }
        g.cycles(2);
        { g.write32(u32(objeto) + 688u, 0u); co_await g.invoke(fn::get_game_001363C0, 0x001BAAE0u); }
        g.write8(c.r[v0].w[0] + juego::carga_en_curso, u8(0u));
        c.r[a0].d[0] = 0ull;
        g.cycles(4);
        {
            g.write8(u32(objeto) + 108u, u8(0u));
            co_await g.invoke(fn::set_bit_in_global_flag_word_00139280, 0x001BAAF0u);
        }
    }
    g.cycles(2);
    g.cycles(7);
    { co_return c.r[v0].d[0]; }
}

// dialogue_text_window_create_and_layout_00331E70: llama a menu_construct_sprites_coroutine_0025A670, part_method_by_mode_0025A490, part_method_by_mode_0025A3D0, part_method_by_mode_0025A220 y dialogue_get_value_by_type_at_106_0025A140 con ventana+812, opera
// con floats leidos de a1/a2, y llama a object_init_fields_and_allocate_slots_00142660, operator_new_00100590 con 480, dialogue_window_construct_sprite_and_texture_00143140, get_game_001363C0,
// get_text_entry_by_remapped_index_0025CB30, object_store_vec4_and_setup_slot_00142E40 y set_child_flag_clear_field_424_00142DF0.
Task dialogue_text_window_create_and_layout_00331E70(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino;
    std::uint32_t fp1;
    std::uint32_t fp2;
    std::uint32_t fp3;
    std::uint32_t fp4;
    std::uint32_t fp5;
    std::uint32_t fp6;
    std::uint32_t fp20;
    std::uint32_t fp21;
    std::uint32_t fp22;
    std::uint32_t fp23;
    const std::uint64_t ventana = c.r[a0].d[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    c.r[a1].d[0] = c.r[a3].d[0];
    const std::uint64_t arg_t2 = c.r[t2].d[0];
    const std::uint64_t arg_t1 = c.r[t1].d[0];
    c.r[a2].d[0] = c.r[t0].d[0];
    li(c, a0, u32(ventana) + 812u);
    c.r[a3].d[0] = arg_t2;
    g.cycles(21);
    co_await g.invoke(fn::menu_construct_sprites_coroutine_0025A670, 0x00331EC4u);
    li(c, a0, u32(ventana) + 812u);
    g.cycles(3);
    c.r[a1].d[0] = arg1;
    co_await g.invoke(fn::part_method_by_mode_0025A490, 0x00331ED0u);
    li(c, a0, u32(ventana) + 812u);
    g.cycles(3);
    c.r[a1].d[0] = arg2;
    co_await g.invoke(fn::part_method_by_mode_0025A3D0, 0x00331EDCu);
    c.r[v0].sd[0] = i32(f32(1.0f));
    c.f[12] = c.r[v0].w[0];
    g.cycles(4);
    li(c, a0, u32(ventana) + 812u);
    co_await g.invoke(fn::part_method_by_mode_0025A220, 0x00331EECu);
    g.cycles(2);
    li(c, a0, u32(ventana) + 812u);
    co_await g.invoke(fn::dialogue_get_value_by_type_at_106_0025A140, 0x00331EF4u);
    destino = g.read32(c.r[v0].w[0] + 36u);
    c.r[a0].d[0] = c.r[v0].d[0];
    destino = g.read32(destino + 104u);
    g.cycles(5);
    li(c, a1, 1u);
    co_await g.invoke(destino, 0x00331F08u);
    destino = g.read32(u32(ventana) + 868u);
    c.r[a1].sd[0] = i32(0x00480000u);
    li(c, a0, u32(ventana) + 812u);
    destino = g.read32(destino + 144u);
    g.cycles(6);
    li(c, a1, c.r[a1].w[0] - 28384u);
    co_await g.invoke(destino, 0x00331F20u);
    destino = g.read32(u32(ventana) + 868u);
    destino = g.read32(destino + 148u);
    g.cycles(4);
    li(c, a0, u32(ventana) + 812u);
    co_await g.invoke(destino, 0x00331F30u);
    fp3 = g.read32(c.r[v0].w[0]);
    destino = g.read32(u32(ventana) + 868u);
    fp1 = g.read32(u32(arg2));
    li(c, a0, u32(ventana) + 812u);
    c.f[0] = 0u;
    c.r[v0].sd[0] = i32(f32(2.0f));
    destino = g.read32(destino + 148u);
    fp2 = c.r[v0].w[0];
    c.facc = fp::ee::add(c.fcr31, c.f[0], fp1);
    fp1 = fp::ee::msub(c.fcr31, c.facc, fp2, fp3);
    g.cycles(12);
    fp20 = fp::ee::add(c.fcr31, c.f[0], fp1);
    co_await g.invoke(destino, 0x00331F60u);
    fp5 = g.read32(c.r[v0].w[0] + 4u);
    destino = g.read32(u32(ventana) + 868u);
    fp3 = g.read32(u32(arg2) + 4u);
    li(c, a0, u32(ventana) + 812u);
    fp2 = 0u;
    fp1 = g.read32(u32(arg1) + 8u);
    c.r[v0].sd[0] = i32(f32(2.0f));
    destino = g.read32(destino + 148u);
    fp4 = c.r[v0].w[0];
    c.facc = fp::ee::add(c.fcr31, fp2, fp3);
    c.r[v0].d[0] = word(0x3DCCCCCDu);
    c.f[0] = c.r[v0].w[0];
    fp3 = fp::ee::msub(c.fcr31, c.facc, fp4, fp5);
    fp21 = fp::ee::add(c.fcr31, fp2, fp3);
    g.cycles(17);
    fp22 = fp::ee::add(c.fcr31, c.f[0], fp1);
    co_await g.invoke(destino, 0x00331FA4u);
    destino = g.read32(u32(ventana) + 868u);
    fp1 = g.read32(u32(arg1) + 4u);
    c.f[0] = g.read32(c.r[v0].w[0] + 4u);
    li(c, a0, u32(ventana) + 812u);
    destino = g.read32(destino + 148u);
    g.cycles(7);
    fp23 = fp::ee::add(c.fcr31, fp1, c.f[0]);
    co_await g.invoke(destino, 0x00331FC0u);
    c.f[0] = g.read32(c.r[v0].w[0]);
    c.r[a3].d[0] = arg_t1;
    fp1 = g.read32(u32(arg1));
    c.r[a0].d[0] = ventana;
    g.write32(c.r[sp].w[0] + 164u, fp23);
    li(c, a1, c.r[sp].w[0] + 144u);
    g.write32(c.r[sp].w[0] + 168u, fp22);
    li(c, a2, c.r[sp].w[0] + 128u);
    c.r[t0].d[0] = arg_t2;
    c.r[v0].sd[0] = i32(f32(1.0f));
    g.write32(c.r[sp].w[0] + 144u, 0u);
    c.f[0] = fp::ee::add(c.fcr31, fp1, c.f[0]);
    g.write32(c.r[sp].w[0] + 172u, c.r[v0].w[0]);
    g.write32(c.r[sp].w[0] + 156u, c.r[v0].w[0]);
    g.write32(c.r[sp].w[0] + 148u, 0u);
    g.write32(c.r[sp].w[0] + 152u, 0u);
    g.write32(c.r[sp].w[0] + 160u, c.f[0]);
    g.write32(c.r[sp].w[0] + 128u, 0u);
    ld128(align16(c.r[sp].w[0] + 160u), c.r[v0]);
    g.write32(c.r[sp].w[0] + 136u, fp20);
    g.write32(c.r[sp].w[0] + 140u, fp21);
    g.write32(c.r[sp].w[0] + 132u, 0u);
    g.cycles(24);
    st128(align16(c.r[sp].w[0] + 144u), c.r[v0]);
    co_await g.invoke(fn::object_init_fields_and_allocate_slots_00142660, 0x00332020u);
    li(c, v0, 1u);
    li(c, a0, 480u);
    g.cycles(4);
    g.write16(u32(ventana) + 928u, u16(c.r[v0].w[0]));
    co_await g.invoke(fn::operator_new_00100590, 0x00332030u);
    g.cycles(2);
    const std::uint64_t nuevo = c.r[v0].d[0];
    if (nuevo != 0ull) {
        c.r[a0].d[0] = nuevo;
        g.cycles(3);
        li(c, a1, 1u);
        co_await g.invoke(fn::dialogue_window_construct_sprite_and_texture_00143140, 0x00332044u);
    }
    g.write32(u32(ventana) + 932u, u32(nuevo));
    c.r[v0].sd[0] = i32(f32(1.0f));
    fp4 = g.read32(u32(arg1) + 4u);
    g.write32(c.r[sp].w[0] + 124u, c.r[v0].w[0]);
    fp3 = g.read32(u32(arg2) + 4u);
    fp1 = g.read32(u32(arg1));
    c.f[0] = g.read32(u32(arg2));
    fp6 = g.read32(u32(arg1) + 8u);
    fp5 = c.r[v0].w[0];
    c.r[v0].sd[0] = i32(f32(48.0f));
    fp3 = fp::ee::add(c.fcr31, fp4, fp3);
    fp5 = fp::ee::add(c.fcr31, fp5, fp6);
    c.f[0] = fp::ee::add(c.fcr31, fp1, c.f[0]);
    fp2 = c.r[v0].w[0];
    g.write32(c.r[sp].w[0] + 120u, fp5);
    fp1 = fp::ee::sub(c.fcr31, fp3, fp2);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], fp2);
    g.write32(c.r[sp].w[0] + 116u, fp1);
    g.cycles(20);
    g.write32(c.r[sp].w[0] + 112u, c.f[0]);
    co_await g.invoke(fn::get_game_001363C0, 0x00332094u);
    li(c, a0, g.read32(c.r[v0].w[0]));
    g.cycles(3);
    li(c, a1, 4u);
    co_await g.invoke(fn::get_text_entry_by_remapped_index_0025CB30, 0x003320A0u);
    li(c, a0, g.read32(u32(ventana) + 932u));
    c.r[a1].d[0] = c.r[v0].d[0];
    c.r[a3].d[0] = arg_t2;
    g.cycles(5);
    li(c, a2, c.r[sp].w[0] + 112u);
    co_await g.invoke(fn::object_store_vec4_and_setup_slot_00142E40, 0x003320B4u);
    li(c, a0, g.read32(u32(ventana) + 932u));
    g.cycles(3);
    li(c, a1, 1u);
    co_await g.invoke(fn::set_child_flag_clear_field_424_00142DF0, 0x003320C0u);
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// Parte comun de scene_player_reset_001BE3B0: fp1 = fp2 * fp1 (multiplicacion EE) y la compara con c.f[0] (<=);
// convierte fp1 a entero con cvt_w_s (si c.f[0] <= fp1 resta c.f[0] antes y pone el bit 0x80000000 en el resultado),
// deja v1 = resultado & 255 y lo escribe como byte en la direccion destino. ciclos = ciclos antes del salto.
static void escena_reset_float_a_byte(Guest &g, Cpu &c, std::uint32_t fp1, std::uint32_t fp2, std::uint32_t destino,
                                      int ciclos) {
    fp1 = fp::ee::mul(c.fcr31, fp2, fp1);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(fp1));
    g.cycles(ciclos);
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(fp1);
        li(c, v1, c.f[0]);
        g.cycles(4);
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, fp1, c.f[0]);
        c.r[v0].sd[0] = i32(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        g.cycles(7);
    }
    g.write8(destino, u8(c.r[v1].w[0]));
}

// Segundo a cuarto canal de scene_player_reset_001BE3B0: v0 = escala (bits float), fp1 = palabra en escena+off_origen,
// fp2 = escala, v0 = 0x4F000000 y c.f[0] = 0x4F000000; luego escena_reset_float_a_byte con 11 ciclos y byte en
// escena+off_destino.
static void escena_reset_canal(Guest &g, Cpu &c, std::uint32_t escena, std::uint32_t escala, std::uint32_t off_origen,
                               std::uint32_t off_destino) {
    c.r[v0].sd[0] = i32(escala);
    const std::uint32_t fp1 = g.read32(escena + off_origen);
    const std::uint32_t fp2 = c.r[v0].w[0];
    c.r[v0].sd[0] = i32(0x4F000000u);
    c.f[0] = c.r[v0].w[0];
    escena_reset_float_a_byte(g, c, fp1, fp2, escena + off_destino, 11);
}

// scene_player_reset_001BE3B0: a0 = escena. Llama scene_player_reset_task_and_buffers_001D94D0; escribe 12 palabras en escena+1568..1612 y 4 bytes
// en escena+248..251; convierte las 4 palabras de escena+1568..1580 a bytes en escena+244..247; crea con
// operator_new_00100590 objetos de 1008 y 336 bytes (text_box_construct_0018A370 y construct_0016BE40), guarda punteros en escena+252 y
// escena+160, llama dialogue_layers_create_0016BC20, get_game_001363C0 (dos veces) y object_init_rect_from_global_00189070; pone en 0 6 grupos de 8 palabras desde
// escena+1616 (paso 32 bytes), llama scene_player_alloc_record_array_001C1130 y escribe 3 en escena+1816 y 0 (16 bits) en escena+0.
Task scene_player_reset_001BE3B0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t escena = c.r[s0].d[0];
    std::uint64_t objeto_nuevo = c.r[s1].d[0];
    g.cycles(6);
    { escena = c.r[a0].d[0]; co_await g.invoke(fn::scene_player_reset_task_and_buffers_001D94D0, 0x001BE3C8u); }
    const std::uint32_t base = u32(escena);
    c.r[a1].sd[0] = i32(f32(1.0f));
    c.r[v0].sd[0] = i32(0x3E4C0000u);
    g.write32(base + 1584u, c.r[a1].w[0]);
    c.r[a0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.2f
    g.write32(base + 1588u, c.r[a1].w[0]);
    c.r[v0].sd[0] = i32(f32(255.0f));
    g.write32(base + 1592u, c.r[a1].w[0]);
    const std::uint32_t escala_255 = c.r[v0].w[0];
    g.write32(base + 1596u, c.r[a1].w[0]);
    li(c, v1, 128u);
    g.write32(base + 1568u, c.r[a0].w[0]);
    c.r[v0].sd[0] = i32(0x4F000000u);
    g.write32(base + 1572u, c.r[a0].w[0]);
    c.f[0] = c.r[v0].w[0];
    g.write32(base + 1576u, c.r[a0].w[0]);
    g.write32(base + 1580u, c.r[a1].w[0]);
    g.write32(base + 1600u, c.r[a1].w[0]);
    g.write32(base + 1604u, c.r[a1].w[0]);
    g.write32(base + 1608u, c.r[a1].w[0]);
    g.write32(base + 1612u, c.r[a1].w[0]);
    g.write8(base + 248u, u8(0u));
    g.write8(base + 249u, u8(0u));
    g.write8(base + 250u, u8(0u));
    g.write8(base + 251u, u8(c.r[v1].w[0]));
    escena_reset_float_a_byte(g, c, g.read32(base + 1568u), escala_255, base + 244u, 29);
    escena_reset_canal(g, c, base, 0x437F0000u, 1572u, 245u);
    escena_reset_canal(g, c, base, 0x437F0000u, 1576u, 246u);
    escena_reset_canal(g, c, base, 0x43000000u, 1580u, 247u);
    g.cycles(3);
    { li(c, a0, 1008u); co_await g.invoke(fn::operator_new_00100590, 0x001BE57Cu); }
    g.cycles(2);
    objeto_nuevo = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = objeto_nuevo;
        g.cycles(3);
        { li(c, a1, 1u); co_await g.invoke(fn::text_box_construct_0018A370, 0x001BE590u); }
    }
    li(c, a0, 336u);
    g.cycles(3);
    { g.write32(base + 252u, u32(objeto_nuevo)); co_await g.invoke(fn::operator_new_00100590, 0x001BE59Cu); }
    g.cycles(2);
    objeto_nuevo = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        { c.r[a0].d[0] = objeto_nuevo; co_await g.invoke(fn::construct_0016BE40, 0x001BE5ACu); }
    }
    g.write32(base + 160u, u32(objeto_nuevo));
    g.cycles(3);
    { li(c, a0, g.read32(base + 160u)); co_await g.invoke(fn::dialogue_layers_create_0016BC20, 0x001BE5B8u); }
    li(c, v0, g.read32(base + 160u));
    li(c, v0, g.read32(c.r[v0].w[0] + 36u));
    g.cycles(4);
    { g.write32(base + 140u, c.r[v0].w[0]); co_await g.invoke(fn::get_game_001363C0, 0x001BE5C8u); }
    g.cycles(2);
    { co_await g.invoke(fn::get_game_001363C0, 0x001BE5D0u); }
    li(c, v0, g.read32(c.r[v0].w[0] + juego::reproductor_flujos));
    li(c, a0, base + 288u);
    g.cycles(4);
    { g.write32(base + 828u, c.r[v0].w[0]); co_await g.invoke(fn::object_init_rect_from_global_00189070, 0x001BE5E0u); }
    c.r[a0].d[0] = 0ull;
    c.r[v1].d[0] = escena;
    g.cycles(2);
    bool repetir;
    do {
        // 8 palabras en 0 desde v1+1616 (a0 cuenta de 8 en 8 hasta 48, v1 avanza 32)
        for (std::uint32_t palabra = 0; palabra < 8u; ++palabra) {
            g.write32(c.r[v1].w[0] + 1616u + 4u * palabra, 0u);
        }
        li(c, a0, c.r[a0].w[0] + 8u);
        c.r[v0].d[0] = c.r[a0].sd[0] < 48ll ? 1ull : 0ull;
        g.cycles(12);
        repetir = c.r[v0].d[0] != 0ull;
        li(c, v1, c.r[v1].w[0] + 32u);
        if (repetir) { co_await g.loop(0x001BE5E8u); }
    } while (repetir);
    g.cycles(2);
    { co_await g.invoke(fn::scene_player_alloc_record_array_001C1130, 0x001BE620u); }
    li(c, v1, 3u);
    g.write32(base + 1816u, c.r[v1].w[0]);
    g.write16(base, u16(0u));
    g.cycles(8);
    { co_return c.r[v0].d[0]; }
}

// scene_command_27_001C1750: a0 = objeto, a1 = nodo, a2 = valor. Llama por tabla (nodo+8 -> +20) con a0 = nodo y pasa
// v0 a
// file_id_by_name_00154A70 con a1 = 2761. Luego llama por tabla (+8 -> +16) dos veces y guarda f0 en dos valores
// flotantes (iniciales -1.0). Si a2 no es 0: con objeto no nulo copia la palabra en objeto+688 a +692, escribe los
// flotantes en +696 y +700, reserva 400 bytes con operator_new_00100590, la inicializa con scene_image_record_init_001C0A40, la guarda en
// objeto+688 y llama set_handle_001BF2E0; pone 0 en +716 y 1 en +712 y +708. Si a2 es 0: con objeto no nulo escribe el
// resultado del archivo en +704, y si la palabra en +712 es 1 llama scene_image_load_coroutine_001BEF40 con la palabra en +688; si v0 no es 0
// suma a +696 y +700 los halfwords en +370 y +372 de ese objeto divididos por 2.0, llama scene_image_create_sprite_group_001C04E0, image_set_position_001BFF50,
// set_scale_001BFDC0, get_game_001363C0 y scene_image_compute_screen_rect_001C01E0, y escribe 5 en +216 del objeto de +688, 1 en su byte +392 y 2 en
// +712.
// Retorna 0, o 2 si scene_image_load_coroutine_001BEF40 devolvio 0.
Task scene_command_27_001C1750(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t temp9 = c.r[t9].w[0];
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint64_t objeto = c.r[s0].d[0];
    std::uint64_t valor_a2 = c.r[s1].d[0];
    std::uint64_t id_archivo = c.r[s2].d[0];
    std::uint64_t nodo = c.r[s3].d[0];
    std::uint32_t valor_700 = c.f[20];
    std::uint32_t valor_696 = c.f[21];
    c.r[v0].sd[0] = i32(f32(-1.0f));
    nodo = c.r[a1].d[0];
    id_archivo = 0ull;
    valor_a2 = c.r[a2].d[0];
    objeto = c.r[a0].d[0];
    valor_700 = c.r[v0].w[0];
    g.cycles(16);
    valor_696 = valor_700;
    if (nodo != 0ull) {
        temp9 = g.read32(u32(nodo) + 8u);
        temp9 = g.read32(temp9 + 20u);
        g.cycles(4);
        { const std::uint32_t t = temp9; c.r[a0].d[0] = nodo; co_await g.invoke(t, 0x001C17A0u); }
        c.r[a0].d[0] = c.r[v0].d[0];
        g.cycles(3);
        { li(c, a1, 2761u); co_await g.invoke(fn::file_id_by_name_00154A70, 0x001C17ACu); }
        nodo = word(g.read32(u32(nodo) + 4u));
        id_archivo = c.r[v0].d[0];
        g.cycles(2);
    }
    g.cycles(2);
    if (nodo != 0ull) {
        temp9 = g.read32(u32(nodo) + 8u);
        temp9 = g.read32(temp9 + 16u);
        g.cycles(4);
        { const std::uint32_t t = temp9; c.r[a0].d[0] = nodo; co_await g.invoke(t, 0x001C17CCu); }
        nodo = word(g.read32(u32(nodo) + 4u));
        valor_696 = c.f[0];
        g.cycles(2);
    }
    g.cycles(2);
    if (nodo != 0ull) {
        temp9 = g.read32(u32(nodo) + 8u);
        temp9 = g.read32(temp9 + 16u);
        g.cycles(4);
        { const std::uint32_t t = temp9; c.r[a0].d[0] = nodo; co_await g.invoke(t, 0x001C17ECu); }
        g.cycles(2);
        valor_700 = c.f[0];
    }
    g.cycles(2);
    if (valor_a2 != 0ull) {
        co_await g.loop(0x001C1828u);
        g.cycles(2);
        if (objeto != 0ull) {
            li(c, v0, g.read32(u32(objeto) + 688u));
            g.cycles(3);
            if (c.r[v0].d[0] != 0ull) {
                g.write32(u32(objeto) + 692u, c.r[v0].w[0]);
                g.cycles(1);
            }
            g.write32(u32(objeto) + 696u, valor_696);
            li(c, a0, 400u);
            g.cycles(4);
            {
                g.write32(u32(objeto) + 700u, valor_700);
                co_await g.invoke(fn::operator_new_00100590, 0x001C1850u);
            }
            g.cycles(2);
            const std::uint64_t reserva = c.r[v0].d[0];
            if (reserva != 0ull) {
                c.r[a0].d[0] = reserva;
                c.r[a1].d[0] = objeto;
                g.cycles(4);
                { li(c, a2, 1u); co_await g.invoke(fn::scene_image_record_init_001C0A40, 0x001C19C0u); }
                g.cycles(2);
                g.write32(u32(objeto) + 688u, u32(reserva));
                co_await g.loop(0x001C185Cu);
            } else {
                g.write32(u32(objeto) + 688u, u32(reserva));
                g.cycles(1);
            }
            li(c, a0, g.read32(u32(objeto) + 688u));
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(2);
                { c.r[a1].d[0] = id_archivo; co_await g.invoke(fn::set_handle_001BF2E0, 0x001C1870u); }
                g.write32(u32(objeto) + 716u, 0u);
                li(c, v0, 1u);
                g.write32(u32(objeto) + 712u, c.r[v0].w[0]);
                g.write8(u32(objeto) + 708u, u8(c.r[v0].w[0]));
                g.cycles(4);
            }
        }
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        g.cycles(9);
        co_return c.r[v0].d[0];
    } else {
        g.cycles(2);
        co_await g.loop(0x001C17F4u);
        g.cycles(2);
        if (objeto == 0ull) {
            g.cycles(2);
            c.r[v0].d[0] = 0ull;
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        g.write32(u32(objeto) + 704u, u32(id_archivo));
        li(c, v0, 1u);
        li(c, v1, g.read32(u32(objeto) + 712u));
        g.cycles(5);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            g.cycles(2);
            c.r[v0].d[0] = 0ull;
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        {
            li(c, a0, g.read32(u32(objeto) + 688u));
            co_await g.invoke(fn::scene_image_load_coroutine_001BEF40, 0x001C1818u);
        }
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(2);
            li(c, v0, 2u);
            g.cycles(9);
            co_return c.r[v0].d[0];
        }
        li(c, v0, g.read32(u32(objeto) + 688u));
        c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 370u);
        g.cycles(4);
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
        c.r[v0].sd[0] = i32(f32(2.0f));
        fp1 = c.r[v0].w[0];
        c.f[0] = g.read32(u32(objeto) + 696u);
        fp1 = fp::ee::div(c.fcr31, fp2, fp1);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], fp1);
        g.write32(u32(objeto) + 696u, c.f[0]);
        li(c, v0, g.read32(u32(objeto) + 688u));
        c.r[v0].d[0] = g.read16(c.r[v0].w[0] + 372u);
        g.cycles(10);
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
        c.r[v0].sd[0] = i32(f32(2.0f));
        fp1 = c.r[v0].w[0];
        c.f[0] = g.read32(u32(objeto) + 700u);
        fp1 = fp::ee::div(c.fcr31, fp2, fp1);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], fp1);
        g.write32(u32(objeto) + 700u, c.f[0]);
        li(c, a0, g.read32(u32(objeto) + 688u));
        c.r[a1].d[0] = g.read16(c.r[a0].w[0] + 370u);
        c.r[a2].d[0] = g.read16(c.r[a0].w[0] + 372u);
        g.cycles(11);
        { li(c, a3, 5u); co_await g.invoke(fn::scene_image_create_sprite_group_001C04E0, 0x001C194Cu); }
        li(c, a0, g.read32(u32(objeto) + 688u));
        c.f[12] = g.read32(u32(objeto) + 696u);
        c.f[13] = g.read32(u32(objeto) + 700u);
        g.cycles(5);
        { c.r[a1].d[0] = 0ull; co_await g.invoke(fn::image_set_position_001BFF50, 0x001C1960u); }
        c.f[12] = 0u;
        g.cycles(3);
        {
            li(c, a0, g.read32(u32(objeto) + 688u));
            co_await g.invoke(fn::set_scale_001BFDC0, 0x001C196Cu);
        }
        li(c, v0, g.read32(u32(objeto) + 688u));
        li(c, a0, 5u);
        li(c, v1, 1u);
        g.write32(c.r[v0].w[0] + 216u, c.r[a0].w[0]);
        li(c, v0, g.read32(u32(objeto) + 688u));
        g.cycles(7);
        {
            g.write8(c.r[v0].w[0] + 392u, u8(c.r[v1].w[0]));
            co_await g.invoke(fn::get_game_001363C0, 0x001C1988u);
        }
        li(c, a1, g.read32(c.r[v0].w[0] + juego::camara_principal));
        g.cycles(3);
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, c.r[a1].w[0] + camara::gestor_tareas);
            g.cycles(1);
        }
        g.cycles(2);
        {
            li(c, a0, g.read32(u32(objeto) + 688u));
            co_await g.invoke(fn::scene_image_compute_screen_rect_001C01E0, 0x001C19A0u);
        }
        li(c, v0, 2u);
        g.write32(u32(objeto) + 712u, c.r[v0].w[0]);
        g.cycles(2);
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
}

// dialogue_window_pair_create_text_boxes_00189860: llama a call_methods_0016A250 y dialogue_move_two_point_pairs_0016A1E0 con objeto y a1; escribe floats de a1 en objeto+12 y +16 tras
// llamadas por tabla (+104, +108, +112); dos bucles de 2 vueltas: el primero llama a operator_new_00100590 con 848,
// text_window_construct_00140A90, dialogue_copy_vec4_return_self_00142630, dialogue_copy_byte_return_self_00142620, dialogue_window_setup_from_line_table_00142430 y tabla (+768)+180; el segundo llama a
// sprite_set_depth_0014C5F0 y tabla (+24)+36.
Task dialogue_window_pair_create_text_boxes_00189860(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino;
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint32_t fp3 = c.f[3];
    std::uint32_t fp4 = c.f[4];
    std::uint32_t fp5 = c.f[5];
    std::uint32_t fp6 = c.f[6];
    const std::uint64_t objeto = c.r[a0].d[0];
    std::uint64_t tabla = c.r[a2].d[0];
    const std::uint64_t fuente = c.r[a1].d[0];
    std::uint64_t ventana;
    std::uint64_t fila;
    std::uint64_t cuenta;
    std::uint64_t ptr_a;
    std::uint64_t ptr_b;
    std::uint64_t ptr_c;
    std::uint64_t ptr_d;
    g.cycles(15);
    co_await g.invoke(fn::call_methods_0016A250, 0x0018989Cu);
    c.f[12] = g.read32(u32(fuente));
    c.f[13] = g.read32(u32(fuente) + 4u);
    g.cycles(4);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(fn::dialogue_move_two_point_pairs_0016A1E0, 0x001898ACu);
    c.r[v0].sd[0] = i32(f32(120.0f));
    g.write32(u32(objeto) + dibujo_ventana_dialogo::profundidad, c.r[v0].w[0]);
    destino = g.read32(u32(objeto));
    destino = g.read32(destino + 104u);
    g.cycles(6);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(destino, 0x001898C4u);
    fp2 = g.read32(u32(fuente) + 8u);
    fp1 = g.read32(u32(fuente));
    c.f[0] = g.read32(u32(objeto) + dibujo_ventana_dialogo::posicion_x);
    fp1 = fp::ee::sub(c.fcr31, fp2, fp1);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], fp1);
    g.write32(u32(objeto) + dibujo_ventana_dialogo::posicion_fin_x, c.f[0]);
    destino = g.read32(u32(objeto));
    destino = g.read32(destino + 108u);
    g.cycles(10);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(destino, 0x001898ECu);
    fp2 = g.read32(u32(fuente) + 12u);
    fp1 = g.read32(u32(fuente) + 4u);
    c.f[0] = g.read32(u32(objeto) + dibujo_ventana_dialogo::posicion_y);
    fp1 = fp::ee::sub(c.fcr31, fp2, fp1);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], fp1);
    g.write32(u32(objeto) + dibujo_ventana_dialogo::posicion_fin_y, c.f[0]);
    destino = g.read32(u32(objeto));
    destino = g.read32(destino + 112u);
    g.cycles(10);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(destino, 0x00189914u);
    cuenta = 0ull;
    fila = objeto;
    ptr_a = word(c.r[sp].w[0] + 180u);
    ptr_b = word(c.r[sp].w[0] + 196u);
    ptr_c = word(c.r[sp].w[0] + 224u);
    ptr_d = word(c.r[sp].w[0] + 232u);
    g.cycles(6);
    bool again;
    do {
        li(c, v0, g.read32(u32(tabla)));
        li(c, a0, 848u);
        g.write32(u32(fila) + 176u, c.r[v0].w[0]);
        g.cycles(5);
        g.write32(u32(fila) + 192u, 0u);
        co_await g.invoke(fn::operator_new_00100590, 0x00189940u);
        g.cycles(2);
        ventana = c.r[v0].d[0];
    if (c.r[v0].d[0] != 0ull) {
                c.r[a0].d[0] = ventana;
                g.cycles(3);
                li(c, a1, 1u);
                co_await g.invoke(fn::text_window_construct_00140A90, 0x00189954u);
                g.cycles(1);
    }
        c.r[v1].sd[0] = i32(0x004C0000u);
        g.write32(u32(fila) + 184u, u32(ventana));
        li(c, v1, c.r[v1].w[0] - 25808u);  // dato tv_ventana_dialogo
        li(c, v0, c.r[sp].w[0] + 256u);
        li(c, a0, c.r[sp].w[0] + 160u);
        g.write32(c.r[v0].w[0], c.r[v1].w[0]);
        g.cycles(8);
        li(c, a1, u32(objeto) + dibujo_ventana_dialogo::posicion_x);
        co_await g.invoke(fn::dialogue_copy_vec4_return_self_00142630, 0x00189978u);
        c.f[0] = g.read32(u32(objeto) + dibujo_ventana_dialogo::profundidad);
        li(c, v0, c.r[sp].w[0] + 176u);
        c.r[a0].d[0] = ptr_a;
        li(c, a1, u32(objeto) + 24u);
        g.cycles(6);
        g.write32(c.r[v0].w[0], c.f[0]);
        co_await g.invoke(fn::dialogue_copy_vec4_return_self_00142630, 0x00189990u);
        c.r[a0].d[0] = ptr_b;
        g.cycles(3);
        li(c, a1, u32(objeto) + 40u);
        co_await g.invoke(fn::dialogue_copy_byte_return_self_00142620, 0x0018999Cu);
        c.r[v1].sd[0] = i16(g.read16(u32(objeto) + 42u));
        li(c, v0, c.r[sp].w[0] + 198u);
        c.r[a0].d[0] = ptr_d;
        li(c, a1, u32(objeto) + 76u);
        g.write16(c.r[v0].w[0], u16(c.r[v1].w[0]));
        c.f[0] = g.read32(u32(objeto) + 44u);
        li(c, v0, c.r[sp].w[0] + 200u);
        g.write32(c.r[v0].w[0], c.f[0]);
        c.f[0] = g.read32(u32(objeto) + 48u);
        li(c, v0, c.r[sp].w[0] + 204u);
        g.write32(c.r[v0].w[0], c.f[0]);
        c.f[0] = g.read32(u32(objeto) + 52u);
        li(c, v0, c.r[sp].w[0] + 208u);
        g.write32(c.r[v0].w[0], c.f[0]);
        c.f[0] = g.read32(u32(objeto) + 56u);
        li(c, v0, c.r[sp].w[0] + 212u);
        g.write32(c.r[v0].w[0], c.f[0]);
        c.f[0] = g.read32(u32(objeto) + 60u);
        li(c, v0, c.r[sp].w[0] + 216u);
        g.write32(c.r[v0].w[0], c.f[0]);
        c.f[0] = g.read32(u32(objeto) + 64u);
        li(c, v0, c.r[sp].w[0] + 220u);
        g.write32(c.r[v0].w[0], c.f[0]);
        fp1 = g.read32(u32(objeto) + 68u);
        c.f[0] = g.read32(u32(objeto) + 72u);
        g.cycles(25);
        g.write32(u32(ptr_c), fp1);
        g.cycles(3);
        g.write32(u32(ptr_c) + 4u, c.f[0]);
        co_await g.invoke(fn::dialogue_copy_vec4_return_self_00142630, 0x00189A0Cu);
        c.f[0] = g.read32(u32(objeto) + 92u);
        li(c, v0, c.r[sp].w[0] + 248u);
        li(c, a1, c.r[sp].w[0] + 160u);
        g.write32(c.r[v0].w[0], c.f[0]);
        c.f[0] = g.read32(u32(objeto) + 96u);
        li(c, v0, c.r[sp].w[0] + 252u);
        g.write32(c.r[v0].w[0], c.f[0]);
        li(c, a0, g.read32(u32(fila) + 184u));
        li(c, a2, g.read32(u32(fila) + 176u));
        g.cycles(11);
        c.r[a3].d[0] = 0ull;
        co_await g.invoke(fn::dialogue_window_setup_from_line_table_00142430, 0x00189A38u);
        li(c, a0, g.read32(u32(fila) + 184u));
        destino = g.read32(c.r[a0].w[0] + 768u);
        destino = g.read32(destino + 180u);
        g.cycles(5);
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(destino, 0x00189A4Cu);
        cuenta = word(u32(cuenta) + 1u);
        tabla = word(u32(tabla) + 4u);
        c.r[v0].d[0] = i64(cuenta) < 2ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v0].d[0] != 0ull;
        fila = word(u32(fila) + 4u);
        if (again) { co_await g.loop(0x0018992Cu); }
    } while (again);
    std::uint64_t desp;
    cuenta = 0ull;
    fila = objeto;
    desp = 0ull;
    g.cycles(3);
    do {
        fp6 = g.read32(u32(objeto) + dibujo_ventana_dialogo::posicion_x);
        c.r[v0].sd[0] = i32(f32(2.0f));
        fp3 = g.read32(u32(objeto) + dibujo_ventana_dialogo::posicion_fin_x);
        li(c, v1, g.read32(u32(fila) + 184u));
        c.f[0] = u32(desp);
        fp4 = c.r[v0].w[0];
        fp2 = g.read32(u32(fila) + 192u);
        fp1 = 0u;
        c.f[0] = fp::cvt_s_w(c.f[0]);
        fp3 = fp::ee::sub(c.fcr31, fp3, fp6);
        fp3 = fp::ee::div(c.fcr31, fp3, fp4);
        fp3 = fp::ee::add(c.fcr31, fp6, fp3);
        fp2 = fp::ee::sub(c.fcr31, fp3, fp2);
        fp5 = g.read32(c.r[v1].w[0] + 464u);
        c.facc = fp::ee::add(c.fcr31, fp1, fp2);
        fp1 = fp::ee::msub(c.fcr31, c.facc, fp4, fp5);
        g.write32(c.r[v1].w[0] + 48u, fp1);
        fp1 = g.read32(u32(objeto) + dibujo_ventana_dialogo::posicion_y);
        li(c, v0, g.read32(u32(fila) + 184u));
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], fp1);
        g.write32(c.r[v0].w[0] + 52u, c.f[0]);
        li(c, v0, g.read32(u32(fila) + 184u));
        c.f[12] = g.read32(u32(objeto) + dibujo_ventana_dialogo::profundidad);
        g.cycles(26);
        li(c, a0, c.r[v0].w[0] + 16u);
        co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x00189AD4u);
        li(c, v0, g.read32(u32(fila) + 184u));
        destino = g.read32(c.r[v0].w[0] + 24u);
        destino = g.read32(destino + 36u);
        g.cycles(5);
        li(c, a0, c.r[v0].w[0] + 16u);
        co_await g.invoke(destino, 0x00189AE8u);
        cuenta = word(u32(cuenta) + 1u);
        fila = word(u32(fila) + 4u);
        c.r[v1].d[0] = i64(cuenta) < 2ll ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v1].d[0] != 0ull;
        desp = word(u32(desp) + 36u);
        if (again) { co_await g.loop(0x00189A6Cu); }
    } while (again);
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// scene_command_03_001C4A00: llama por tabla (+12 y +16 de la tabla en nodo+8) sobre a1 y sobre una cadena de nodos
// (palabra en nodo+4), guarda los floats devueltos, llama a get_float_at_112_001D9460 y scene_player_empty_hook_0016B3D0 y devuelve 0.
Task scene_command_03_001C4A00(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t destino;
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint32_t fp3 = c.f[3];
    std::uint32_t fp20 = c.f[20];
    std::uint32_t fp21 = c.f[21];
    std::uint32_t fp22 = c.f[22];
    std::uint32_t fp23 = c.f[23];
    std::uint32_t fp24 = c.f[24];
    const std::uint64_t objeto = c.r[a0].d[0];
    std::uint64_t nodo = c.r[a1].d[0];
    std::uint64_t indice;
    std::uint64_t ranura;
    std::uint64_t resultado;
    destino = g.read32(c.r[a1].w[0] + 8u);
    destino = g.read32(destino + 12u);
    g.cycles(17);
    c.r[a0].d[0] = nodo;
    co_await g.invoke(destino, 0x001C4A44u);
    nodo = word(g.read32(u32(nodo) + 4u));
    fp20 = 0u;
    indice = c.r[v0].d[0];
    resultado = 0ull;
    fp21 = fp20;
    g.cycles(7);
    fp22 = fp20;
    if (nodo != 0ull) {
        destino = g.read32(u32(nodo) + 8u);
        destino = g.read32(destino + 16u);
        g.cycles(4);
        c.r[a0].d[0] = nodo;
        co_await g.invoke(destino, 0x001C4A70u);
        nodo = word(g.read32(u32(nodo) + 4u));
        fp24 = c.f[0];
        g.cycles(2);
    }
    g.cycles(2);
    if (nodo != 0ull) {
        destino = g.read32(u32(nodo) + 8u);
        destino = g.read32(destino + 16u);
        g.cycles(4);
        c.r[a0].d[0] = nodo;
        co_await g.invoke(destino, 0x001C4A90u);
        nodo = word(g.read32(u32(nodo) + 4u));
        fp23 = c.f[0];
        g.cycles(2);
    }
    g.cycles(2);
    if (nodo != 0ull) {
        destino = g.read32(u32(nodo) + 8u);
        destino = g.read32(destino + 16u);
        g.cycles(4);
        c.r[a0].d[0] = nodo;
        co_await g.invoke(destino, 0x001C4AB0u);
        nodo = word(g.read32(u32(nodo) + 4u));
        fp22 = c.f[0];
        g.cycles(2);
    }
    g.cycles(2);
    if (nodo != 0ull) {
        destino = g.read32(u32(nodo) + 8u);
        destino = g.read32(destino + 16u);
        g.cycles(4);
        c.r[a0].d[0] = nodo;
        co_await g.invoke(destino, 0x001C4AD0u);
        nodo = word(g.read32(u32(nodo) + 4u));
        fp21 = c.f[0];
        g.cycles(2);
    }
    g.cycles(2);
    if (nodo != 0ull) {
        destino = g.read32(u32(nodo) + 8u);
        destino = g.read32(destino + 16u);
        g.cycles(4);
        c.r[a0].d[0] = nodo;
        co_await g.invoke(destino, 0x001C4AF0u);
        nodo = word(g.read32(u32(nodo) + 4u));
        fp20 = c.f[0];
        g.cycles(2);
    }
    g.cycles(2);
    if (nodo != 0ull) {
        destino = g.read32(u32(nodo) + 8u);
        destino = g.read32(destino + 12u);
        g.cycles(4);
        c.r[a0].d[0] = nodo;
        co_await g.invoke(destino, 0x001C4B10u);
        resultado = c.r[v0].d[0];
        g.cycles(1);
    }
    li(c, v0, u32(indice) << 2);
    li(c, v0, c.r[v0].w[0] + u32(objeto));
    li(c, a0, g.read32(c.r[v0].w[0] + 1616u));
    g.cycles(5);
    ranura = word(c.r[v0].w[0] + 1616u);
    if (c.r[a0].d[0] == 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        g.cycles(12);
        co_return c.r[v0].d[0];
    }
    li(c, v1, g.read32(u32(objeto) + 160u));
    fp2 = g.read32(c.r[a0].w[0] + 140u);
    c.f[0] = g.read32(c.r[a0].w[0] + 132u);
    nodo = word(g.read32(c.r[v1].w[0] + 240u));
    fpu_compare(c, fp::key(fp2) == fp::key(c.f[0]));
    g.cycles(7);
    bool distinto = !(c.fcr31 & kFpuCondition);
    li(c, v0, c.r[a0].w[0] + 132u);
    if (!distinto) {
        fp1 = g.read32(c.r[a0].w[0] + 144u);
        c.f[0] = g.read32(c.r[a0].w[0] + 136u);
        fpu_compare(c, fp::key(fp1) == fp::key(c.f[0]));
        g.cycles(5);
        distinto = !(c.fcr31 & kFpuCondition);
    }
    if (distinto) {
        g.write32(c.r[v0].w[0], fp2);
        c.r[a0].d[0] = nodo;
        li(c, v1, g.read32(u32(ranura)));
        c.r[v0].sd[0] = i32(f32(1.0f));
        c.f[0] = g.read32(c.r[v1].w[0] + 144u);
        g.write32(c.r[v1].w[0] + 136u, c.f[0]);
        li(c, v1, g.read32(u32(ranura)));
        fp1 = g.read32(c.r[v1].w[0] + 136u);
        c.f[0] = g.read32(c.r[v1].w[0] + 132u);
        g.write32(c.r[sp].w[0] + 160u, c.f[0]);
        g.write32(c.r[sp].w[0] + 172u, c.r[v0].w[0]);
        g.write32(c.r[sp].w[0] + 164u, fp1);
        g.write32(c.r[sp].w[0] + 168u, 0u);
        destino = g.read32(u32(nodo) + 80u);
        destino = g.read32(destino + 48u);
        g.cycles(17);
        li(c, a1, c.r[sp].w[0] + 160u);
        co_await g.invoke(destino, 0x001C4CB0u);
        destino = g.read32(u32(nodo) + 80u);
        li(c, a0, c.r[sp].w[0] + 144u);
        destino = g.read32(destino + 72u);
        g.cycles(5);
        c.r[a1].d[0] = nodo;
        co_await g.invoke(destino, 0x001C4CC4u);
        li(c, a0, g.read32(u32(objeto) + 160u));
        fp3 = g.read32(c.r[sp].w[0] + 156u);
        fp2 = g.read32(c.r[sp].w[0] + 152u);
        fp1 = g.read32(c.r[sp].w[0] + 148u);
        c.f[0] = g.read32(c.r[sp].w[0] + 144u);
        g.write32(c.r[a0].w[0] + 260u, c.f[0]);
        g.write32(c.r[a0].w[0] + 264u, fp1);
        g.write32(c.r[a0].w[0] + 268u, fp2);
        g.cycles(10);
        g.write32(c.r[a0].w[0] + 272u, fp3);
        co_await g.invoke(fn::scene_player_empty_hook_0016B3D0, 0x001C4CECu);
        g.cycles(2);
        c.r[v0].sd[0] = i32(f32(100.0f));
        co_await g.loop(0x001C4B5Cu);
    } else {
        c.r[v0].sd[0] = i32(f32(100.0f));
        g.cycles(1);
    }
    li(c, v1, g.read32(u32(ranura)));
    fp3 = c.r[v0].w[0];
    c.r[a0].d[0] = objeto;
    c.r[v0].sd[0] = i32(f32(0.5f));
    fp1 = c.r[v0].w[0];
    fp2 = fp::ee::mul(c.fcr31, fp1, fp20);
    c.r[v0].sd[0] = i32(f32(10.0f));
    fp1 = 0u;
    c.f[0] = c.r[v0].w[0];
    c.facc = fp::ee::add(c.fcr31, fp1, fp3);
    fp1 = fp::ee::msub(c.fcr31, c.facc, fp3, fp2);
    c.f[0] = fp::ee::div(c.fcr31, fp1, c.f[0]);
    g.write32(c.r[v1].w[0] + 140u, fp22);
    li(c, v0, g.read32(u32(ranura)));
    g.write32(c.r[v0].w[0] + 144u, fp21);
    li(c, v0, g.read32(u32(ranura)));
    g.write32(c.r[v0].w[0] + 148u, fp20);
    li(c, v0, g.read32(u32(ranura)));
    g.cycles(22);
    g.write32(c.r[v0].w[0] + 152u, c.f[0]);
    co_await g.invoke(fn::get_float_at_112_001D9460, 0x001C4BB4u);
    c.r[v1].sd[0] = i32(f32(1000.0f));
    li(c, v0, g.read32(u32(ranura)));
    fp3 = c.r[v1].w[0];
    fp2 = fp::ee::sub(c.fcr31, fp23, fp24);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], fp3);
    g.write32(c.r[v0].w[0] + 156u, c.f[0]);
    li(c, v0, g.read32(u32(ranura)));
    fp1 = 0u;
    g.write32(c.r[v0].w[0] + 160u, fp2);
    li(c, v0, g.read32(u32(ranura)));
    g.write32(c.r[v0].w[0] + 496u, u32(resultado));
    li(c, v0, g.read32(u32(ranura)));
    c.f[0] = g.read32(c.r[v0].w[0] + 160u);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(fp1));
    g.cycles(16);
    if (c.fcr31 & kFpuCondition) {
        g.write32(c.r[v0].w[0] + 132u, fp22);
        c.r[a0].d[0] = nodo;
        li(c, v1, g.read32(u32(ranura)));
        c.r[v0].sd[0] = i32(f32(1.0f));
        g.write32(c.r[v1].w[0] + 136u, fp21);
        g.write32(c.r[sp].w[0] + 128u, fp22);
        g.write32(c.r[sp].w[0] + 140u, c.r[v0].w[0]);
        g.write32(c.r[sp].w[0] + 132u, fp21);
        g.write32(c.r[sp].w[0] + 136u, fp1);
        destino = g.read32(u32(nodo) + 80u);
        destino = g.read32(destino + 48u);
        g.cycles(13);
        li(c, a1, c.r[sp].w[0] + 128u);
        co_await g.invoke(destino, 0x001C4C28u);
        destino = g.read32(u32(nodo) + 80u);
        li(c, a0, c.r[sp].w[0] + 112u);
        destino = g.read32(destino + 72u);
        g.cycles(5);
        c.r[a1].d[0] = nodo;
        co_await g.invoke(destino, 0x001C4C3Cu);
        li(c, a0, g.read32(u32(objeto) + 160u));
        fp3 = g.read32(c.r[sp].w[0] + 124u);
        fp2 = g.read32(c.r[sp].w[0] + 120u);
        fp1 = g.read32(c.r[sp].w[0] + 116u);
        c.f[0] = g.read32(c.r[sp].w[0] + 112u);
        g.write32(c.r[a0].w[0] + 260u, c.f[0]);
        g.write32(c.r[a0].w[0] + 264u, fp1);
        g.write32(c.r[a0].w[0] + 268u, fp2);
        g.cycles(10);
        g.write32(c.r[a0].w[0] + 272u, fp3);
        co_await g.invoke(fn::scene_player_empty_hook_0016B3D0, 0x001C4C64u);
    }
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// scene_command_00_create_page_001C5960: a0 = escena, a1 = objeto, a2 = modo. Llama por tabla (palabra en
// (palabra en a1+8)+12) con a0 = a1 y guarda v0. Recorre la cadena de objetos con la palabra en objeto+4 llamando por
// tabla (+20 y +12) y file_id_by_name_00154A70 con a1 = 3291. Si modo es 0 llama scene_get_page_pointer_by_index_001C10F0 (dos veces) y
// scene_page_call_method92_001BB880; si no, libera con scene_file_slot_release_reference_001C0D00/operator_delete_00100400 la entrada previa en escena+1616+4*indice y
// crea con operator_new_00100590 (512 bytes) un objeto nuevo que inicializa con scene_page_init_default_placement_001C5E40, scene_page_fill_bytes_with_128_001C5E10,
// init_zero_vector_with_unit_w_001474F0 y scene_copy_word_to_dest_001C5E00. Si modo es 2 salta todo y retorna 0.
Task scene_command_00_create_page_001C5960(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    std::uint64_t escena = c.r[a0].d[0];
    std::uint64_t nodo = c.r[a1].d[0];
    std::uint64_t modo = c.r[a2].d[0];
    metodo = g.read32(c.r[a1].w[0] + 8u);
    metodo = g.read32(metodo + 12u);
    g.cycles(18);
    { const std::uint32_t destino = metodo; c.r[a0].d[0] = nodo; co_await g.invoke(destino, 0x001C59A8u); }
    nodo = word(g.read32(u32(nodo) + 4u));
    std::uint64_t bandera_a = 1ull;
    const std::uint64_t indice_pagina = c.r[v0].d[0];
    std::uint64_t resultado_a = 0ull;
    std::uint64_t resultado_b = 0ull;
    g.write8(c.r[sp].w[0] + 192u, u8(u32(bandera_a)));
    g.write8(c.r[sp].w[0] + 176u, u8(0u));
    std::uint64_t valor_c = bandera_a;
    g.cycles(10);
    {
        const bool nodo_nulo = nodo == 0ull;
        g.write8(c.r[sp].w[0] + 160u, u8(0u));
        if (!nodo_nulo) {
            metodo = g.read32(u32(nodo) + 8u);
            metodo = g.read32(metodo + 20u);
            g.cycles(4);
            { const std::uint32_t destino = metodo; c.r[a0].d[0] = nodo; co_await g.invoke(destino, 0x001C59E0u); }
            c.r[a0].d[0] = c.r[v0].d[0];
            g.cycles(3);
            { li(c, a1, 3291u); co_await g.invoke(fn::file_id_by_name_00154A70, 0x001C59ECu); }
            nodo = word(g.read32(u32(nodo) + 4u));
            resultado_a = c.r[v0].d[0];
            g.cycles(2);
        }
    }
    g.cycles(2);
    if (nodo != 0ull) {
        metodo = g.read32(u32(nodo) + 8u);
        metodo = g.read32(metodo + 20u);
        g.cycles(4);
        { const std::uint32_t destino = metodo; c.r[a0].d[0] = nodo; co_await g.invoke(destino, 0x001C5A0Cu); }
        c.r[a0].d[0] = c.r[v0].d[0];
        g.cycles(3);
        { li(c, a1, 3291u); co_await g.invoke(fn::file_id_by_name_00154A70, 0x001C5A18u); }
        nodo = word(g.read32(u32(nodo) + 4u));
        resultado_b = c.r[v0].d[0];
        g.cycles(2);
    }
    li(c, v0, 2u);
    g.cycles(3);
    if (modo != c.r[v0].d[0]) {
        g.cycles(2);
        if (nodo != 0ull) {
            metodo = g.read32(u32(nodo) + 8u);
            metodo = g.read32(metodo + 12u);
            g.cycles(4);
            { const std::uint32_t destino = metodo; c.r[a0].d[0] = nodo; co_await g.invoke(destino, 0x001C5A44u); }
            li(c, v1, 1u);
            g.cycles(3);
            {
                const bool es_uno = c.r[v0].d[0] == c.r[v1].d[0];
                bandera_a = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                if (!es_uno) {
                    c.r[v0].d[0] = c.r[v1].d[0] & 255ull;
                    g.write8(c.r[sp].w[0] + 176u, u8(c.r[v0].w[0]));
                    g.cycles(2);
                }
            }
            nodo = word(g.read32(u32(nodo) + 4u));
            g.cycles(1);
        }
        g.cycles(2);
        if (nodo != 0ull) {
            metodo = g.read32(u32(nodo) + 8u);
            metodo = g.read32(metodo + 12u);
            g.cycles(4);
            { const std::uint32_t destino = metodo; c.r[a0].d[0] = nodo; co_await g.invoke(destino, 0x001C5A74u); }
            c.r[v1].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
            g.write8(c.r[sp].w[0] + 192u, u8(c.r[v1].w[0]));
            li(c, v1, 1u);
            g.cycles(5);
            if (c.r[v0].d[0] != c.r[v1].d[0]) {
                c.r[v0].d[0] = c.r[v1].d[0] & 255ull;
                g.write8(c.r[sp].w[0] + 160u, u8(c.r[v0].w[0]));
                g.cycles(2);
            }
            nodo = word(g.read32(u32(nodo) + 4u));
            g.cycles(1);
        }
        g.cycles(2);
        if (nodo != 0ull) {
            metodo = g.read32(u32(nodo) + 8u);
            metodo = g.read32(metodo + 12u);
            g.cycles(4);
            { const std::uint32_t destino = metodo; c.r[a0].d[0] = nodo; co_await g.invoke(destino, 0x001C5AACu); }
            valor_c = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
            g.cycles(1);
        }
        g.cycles(2);
        std::uint64_t direccion_entrada;
        if (modo == 0ull) {
            li(c, v0, u32(indice_pagina) << 2);
            li(c, v0, c.r[v0].w[0] + u32(escena));
            direccion_entrada = word(c.r[v0].w[0] + 1616u);
            li(c, v0, g.read32(c.r[v0].w[0] + 1616u));
            g.cycles(6);
            { li(c, a0, g.read32(c.r[v0].w[0] + 8u)); co_await g.invoke(fn::scene_get_page_pointer_by_index_001C10F0, 0x001C5D98u); }
            li(c, v1, g.read32(u32(direccion_entrada)));
            li(c, a0, g.read32(c.r[v1].w[0] + 16u));
            g.cycles(4);
            std::uint64_t resultado_10f0;
            { resultado_10f0 = c.r[v0].d[0]; co_await g.invoke(fn::scene_get_page_pointer_by_index_001C10F0, 0x001C5DA8u); }
            c.r[a0].d[0] = escena;
            c.r[a1].d[0] = resultado_10f0;
            g.cycles(4);
            { c.r[a2].d[0] = c.r[v0].d[0]; co_await g.invoke(fn::scene_page_call_method92_001BB880, 0x001C5DB8u); }
            g.cycles(2);
            c.r[v0].d[0] = 0ull;
        } else {
            li(c, v0, u32(indice_pagina) << 2);
            li(c, v0, c.r[v0].w[0] + u32(escena));
            std::uint64_t previo = word(g.read32(c.r[v0].w[0] + 1616u));
            g.cycles(5);
            {
                const bool sin_previo = previo == 0ull;
                direccion_entrada = word(c.r[v0].w[0] + 1616u);
                if (!sin_previo) {
                    g.cycles(2);
                    if (previo != 0ull) {
                        li(c, a0, g.read32(u32(previo) + 8u));
                        li(c, v0, 0u - 1u);
                        g.cycles(4);
                        if (c.r[a0].d[0] != c.r[v0].d[0]) {
                            g.cycles(2);
                            { co_await g.invoke(fn::scene_file_slot_release_reference_001C0D00, 0x001C5DC8u); }
                            g.cycles(2);
                            li(c, a0, g.read32(u32(previo) + 16u));
                            co_await g.loop(0x001C5AE8u);
                        } else {
                            li(c, a0, g.read32(u32(previo) + 16u));
                            g.cycles(1);
                        }
                        li(c, v0, 0u - 1u);
                        g.cycles(3);
                        if (c.r[a0].d[0] != c.r[v0].d[0]) {
                            g.cycles(2);
                            { co_await g.invoke(fn::scene_file_slot_release_reference_001C0D00, 0x001C5AFCu); }
                        }
                        g.cycles(2);
                        { c.r[a0].d[0] = previo; co_await g.invoke(fn::operator_delete_00100400, 0x001C5B04u); }
                    }
                    g.write32(u32(direccion_entrada), 0u);
                    g.cycles(1);
                }
            }
            g.cycles(2);
            { li(c, a0, 512u); co_await g.invoke(fn::operator_new_00100590, 0x001C5B10u); }
            g.cycles(2);
            const std::uint64_t nuevo = c.r[v0].d[0];
            if (nuevo != 0ull) {
                g.cycles(2);
                { li(c, a0, u32(nuevo) + 92u); co_await g.invoke(fn::scene_page_init_default_placement_001C5E40, 0x001C5B20u); }
                g.cycles(2);
                { li(c, a0, u32(nuevo) + 100u); co_await g.invoke(fn::scene_page_fill_bytes_with_128_001C5E10, 0x001C5B28u); }
                std::uint64_t cursor = word(u32(nuevo) + 256u);
                std::uint64_t limite = 0ull;
                g.cycles(1);
                bool repetir_a;
                do {
                    g.cycles(2);
                    { c.r[a0].d[0] = cursor; co_await g.invoke(fn::init_zero_vector_with_unit_w_001474F0, 0x001C5B34u); }
                    cursor = word(u32(cursor) + 16u);
                    limite = word(u32(nuevo) + 320u);
                    c.r[v0].d[0] = cursor < limite ? 1ull : 0ull;
                    g.cycles(5);
                    repetir_a = c.r[v0].d[0] != 0ull;
                    if (repetir_a) { co_await g.loop(0x001C5B2Cu); }
                } while (repetir_a);
                bool repetir_b;
                do {
                    g.cycles(2);
                    { c.r[a0].d[0] = limite; co_await g.invoke(fn::init_zero_vector_with_unit_w_001474F0, 0x001C5B50u); }
                    limite = word(u32(limite) + 16u);
                    li(c, a0, u32(nuevo) + 384u);
                    c.r[v0].d[0] = limite < c.r[a0].d[0] ? 1ull : 0ull;
                    g.cycles(5);
                    repetir_b = c.r[v0].d[0] != 0ull;
                    if (repetir_b) { co_await g.loop(0x001C5B48u); }
                } while (repetir_b);
                g.cycles(2);
                { co_await g.invoke(fn::init_zero_vector_with_unit_w_001474F0, 0x001C5B6Cu); }
                g.cycles(2);
                { li(c, a0, u32(nuevo) + 400u); co_await g.invoke(fn::init_zero_vector_with_unit_w_001474F0, 0x001C5B74u); }
                g.cycles(2);
                { li(c, a0, u32(nuevo) + 432u); co_await g.invoke(fn::init_zero_vector_with_unit_w_001474F0, 0x001C5B7Cu); }
                g.cycles(2);
                { li(c, a0, u32(nuevo) + 448u); co_await g.invoke(fn::init_zero_vector_with_unit_w_001474F0, 0x001C5B84u); }
                g.cycles(2);
                { li(c, a0, u32(nuevo) + 464u); co_await g.invoke(fn::init_zero_vector_with_unit_w_001474F0, 0x001C5B8Cu); }
                g.cycles(2);
                { li(c, a0, u32(nuevo) + 480u); co_await g.invoke(fn::init_zero_vector_with_unit_w_001474F0, 0x001C5B94u); }
                const std::uint32_t objeto_nuevo = u32(nuevo);
                g.write8(objeto_nuevo, u8(0u));
                li(c, v0, 0u - 1u);
                g.write8(objeto_nuevo + 1u, u8(0u));
                li(c, a2, 1u);
                g.write32(objeto_nuevo + 16u, c.r[v0].w[0]);
                c.r[v1].sd[0] = i32(f32(1.0f));
                g.write32(objeto_nuevo + 8u, c.r[v0].w[0]);
                li(c, a0, objeto_nuevo + 104u);
                g.write32(objeto_nuevo + 220u, 0u);
                li(c, v0, objeto_nuevo + 76u);
                g.write32(objeto_nuevo + 216u, 0u);
                li(c, a1, u32(escena) + 244u);
                g.write32(objeto_nuevo + 228u, 0u);
                g.write32(objeto_nuevo + 224u, 0u);
                g.write32(objeto_nuevo + 236u, 0u);
                g.write32(objeto_nuevo + 232u, 0u);
                g.write8(objeto_nuevo + 20u, u8(c.r[a2].w[0]));
                g.write8(objeto_nuevo + 21u, u8(c.r[a2].w[0]));
                g.write8(objeto_nuevo + 22u, u8(0u));
                g.write8(objeto_nuevo + 23u, u8(0u));
                g.write32(objeto_nuevo + 24u, c.r[v1].w[0]);
                g.write32(objeto_nuevo + 144u, 0u);
                g.write32(objeto_nuevo + 140u, 0u);
                g.write32(objeto_nuevo + 136u, 0u);
                g.write32(objeto_nuevo + 132u, 0u);
                g.write32(objeto_nuevo + 196u, 0u);
                g.write32(objeto_nuevo + 164u, 0u);
                // Copia 12 palabras de escena+1568..1612 a objeto_nuevo+28..72 (lee y escribe alternando).
                for (std::uint32_t paso = 0; paso < 12u; ++paso) {
                    c.f[0] = g.read32(u32(escena) + 1568u + 4u * paso);
                    g.write32(objeto_nuevo + 28u + 4u * paso, c.f[0]);
                }
                g.cycles(53);
                { g.write32(objeto_nuevo + 120u, c.r[v0].w[0]); co_await g.invoke(fn::scene_copy_word_to_dest_001C5E00, 0x001C5C68u); }
                li(c, a0, objeto_nuevo + 108u);
                g.cycles(3);
                { li(c, a1, u32(escena) + 248u); co_await g.invoke(fn::scene_copy_word_to_dest_001C5E00, 0x001C5C74u); }
                li(c, v1, objeto_nuevo + 92u);
                li(c, v0, 1u);
                g.write32(objeto_nuevo + 128u, c.r[v1].w[0]);
                g.write32(objeto_nuevo + 124u, 0u);
                g.write8(objeto_nuevo + 240u, u8(c.r[v0].w[0]));
                g.write8(objeto_nuevo + 241u, u8(c.r[v0].w[0]));
                g.write8(objeto_nuevo + 242u, u8(0u));
                g.write8(objeto_nuevo + 184u, u8(0u));
                g.cycles(8);
            }
            g.write32(u32(direccion_entrada), u32(nuevo));
            c.r[a0].d[0] = resultado_a;
            li(c, v0, g.read32(u32(direccion_entrada)));
            g.write32(c.r[v0].w[0] + 4u, u32(resultado_a));
            li(c, v0, g.read32(u32(direccion_entrada)));
            g.cycles(7);
            { g.write32(c.r[v0].w[0] + 12u, u32(resultado_b)); co_await g.invoke(fn::scene_file_slot_request_load_001C0F30, 0x001C5CB0u); }
            li(c, v1, g.read32(u32(direccion_entrada)));
            c.r[a0].d[0] = resultado_b;
            g.cycles(4);
            { g.write32(c.r[v1].w[0] + 8u, c.r[v0].w[0]); co_await g.invoke(fn::scene_file_slot_request_load_001C0F30, 0x001C5CC0u); }
            li(c, v1, g.read32(u32(direccion_entrada)));
            g.write32(c.r[v1].w[0] + 16u, c.r[v0].w[0]);
            li(c, v0, g.read32(u32(direccion_entrada)));
            g.write8(c.r[v0].w[0] + 20u, u8(u32(bandera_a)));
            li(c, v1, g.read32(u32(direccion_entrada)));
            c.r[v0].d[0] = g.read8(c.r[sp].w[0] + 192u);
            g.write8(c.r[v1].w[0] + 21u, u8(c.r[v0].w[0]));
            li(c, v1, g.read32(u32(direccion_entrada)));
            c.r[v0].d[0] = g.read8(c.r[sp].w[0] + 176u);
            g.write8(c.r[v1].w[0] + 22u, u8(c.r[v0].w[0]));
            li(c, v1, g.read32(u32(direccion_entrada)));
            c.r[v0].d[0] = g.read8(c.r[sp].w[0] + 160u);
            g.cycles(14);
            {
                const bool valor_c_negativo = i64(valor_c) < 0;
                g.write8(c.r[v1].w[0] + 23u, u8(c.r[v0].w[0]));
                if (!valor_c_negativo) {
                    c.f[0] = u32(valor_c);
                    g.cycles(3);
                    c.f[0] = fp::cvt_s_w(c.f[0]);
                } else {
                    li(c, v1, u32(valor_c) >> 1);
                    c.r[v0].d[0] = valor_c & 1ull;
                    c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                    c.f[0] = c.r[v1].w[0];
                    c.f[0] = fp::cvt_s_w(c.f[0]);
                    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                    g.cycles(7);
                }
            }
            li(c, v0, g.read32(u32(direccion_entrada)));
            g.write32(c.r[v0].w[0] + 24u, c.f[0]);
            li(c, v0, g.read32(u32(direccion_entrada)));
            g.write8(c.r[v0].w[0], u8(0u));
            g.write8(u32(escena) + 1051u, u8(0u));
            li(c, v0, g.read32(u32(direccion_entrada)));
            li(c, v1, g.read32(c.r[v0].w[0] + 16u));
            li(c, v0, g.read32(c.r[v0].w[0] + 8u));
            g.cycles(10);
            if (c.r[v0].d[0] == c.r[v1].d[0]) {
                li(c, v0, 0u - 1u);
                g.cycles(3);
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    li(c, v0, 1u);
                    g.write8(u32(escena) + 1048u, u8(c.r[v0].w[0]));
                    g.cycles(2);
                }
            }
            g.write8(u32(escena) + 1049u, u8(0u));
            c.r[v0].d[0] = 0ull;
            g.write32(u32(escena) + 1044u, 0u);
            g.write8(u32(escena) + 1034u, u8(0u));
            g.write8(u32(escena) + 1040u, u8(0u));
            g.cycles(7);
            g.write8(u32(escena) + 1050u, u8(0u));
        }
    } else {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
    }
    g.cycles(12);
    { co_return c.r[v0].d[0]; }
}

// lote l149.

// Convierte cuatro valores float (en canales[0..3]) a bytes: cada uno se multiplica por la escala del canal (0x437F0000
// los tres primeros, 0x43000000 el cuarto), se compara con 0x4F000000 y se pasa a entero (restando 0x4F000000 y
// poniendo el bit 0x80000000 si el valor no es menor que 0x4F000000), y se guarda el byte bajo en direccion+0..+3.
// El byte del canal i-1 se escribe despues de multiplicar y comparar el canal i y antes de convertirlo; el cuarto al
// final.
static void convertir_canales_001C2150(Guest &g, Cpu &c, std::uint32_t direccion, const std::uint32_t (&canales)[4]) {
    static const std::uint32_t escalas[4] = {0x437F0000u, 0x437F0000u, 0x437F0000u, 0x43000000u};
    for (int i = 0; i < 4; ++i) {
        c.r[v0].sd[0] = i32(escalas[i]);
        std::uint32_t fp1 = c.r[v0].w[0];
        fp1 = fp::ee::mul(c.fcr31, fp1, canales[i]);
        c.r[v0].sd[0] = i32(0x4F000000u);
        c.f[0] = c.r[v0].w[0];
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(fp1));
        g.cycles(i == 0 ? 9 : 10);
        const bool grande = (c.fcr31 & kFpuCondition) != 0;
        if (i > 0) g.write8(direccion + u32(i - 1), u8(c.r[v1].w[0]));
        if (!grande) {
            c.f[0] = fp::cvt_w_s(fp1);
            li(c, v1, c.f[0]);
            g.cycles(4);
            c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        } else {
            c.f[0] = fp::ee::sub(c.fcr31, fp1, c.f[0]);
            c.r[v0].sd[0] = i32(0x80000000u);
            c.f[0] = fp::cvt_w_s(c.f[0]);
            li(c, v1, c.f[0]);
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
            g.cycles(7);
        }
    }
    g.write8(direccion + 3u, u8(c.r[v1].w[0]));
}

// scene_command_1B_page_background_color_001C2150: a0 = objeto, a1 = arg1. Llama por la tabla (la palabra en
// (palabra en arg1+8)+12) con a0 = arg1 y guarda su v0. Luego lee 8 floats (f0 tras cada llamada). El recorrido
// empieza en la palabra en arg1+4 y, si no es 0, avanza una vez a la palabra en nodo+4; despues recorre nodos
// (siguiente = palabra en nodo+4; metodo = la palabra en (palabra en nodo+8)+16, a0 = nodo) en el orden 27, 26, 25,
// 24, 23, 22, 21, 20; si un nodo es 0 se salta su llamada y queda el valor por defecto (27..24 y 20 = 0x3F800000,
// 23..21 = 0). Si el v0 de la primera llamada no es 0: lee la palabra en (objeto + 4 * v0 + 1616); si no es 0 la
// usa como base donde escribe los 8 floats (offsets 28 a 56), llama set_float_at_0_0015F040, set_float_at_4_0015F030, set_float_at_8_0015F020 y
// set_float_at_12_0015F010 con a0 = sub+48 y con a0 = sub+64 (sub = palabra en (palabra en objeto+160)+240), cada vez seguidas
// por la tabla (la palabra en (palabra en sub+80)+44), convierte 4 floats a bytes en sp+104 y llama forward_field20_0015B510;
// pone a 1 el byte en (palabra leida)+241; en ambos casos retorna 0. Si el v0 de la primera llamada es 0: guarda
// los 8 floats en objeto+1568..1596, repite las llamadas con los bytes en sp+108 y recorre 48 vueltas (cursor =
// objeto, +4 por vuelta) escribiendo los 8 floats y el byte 241 = 1 en la palabra en cursor+1616 si no es 0;
// retorna 0.
Task scene_command_1B_page_background_color_001C2150(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t metodo = c.r[t9].w[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    std::uint64_t nodo = c.r[a1].d[0];
    // comp[0..7] = floats 27, 26, 25, 24, 23, 22, 21, 20
    std::uint32_t comp[8] = {0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0u, 0u, 0u, 0x3F800000u};

    metodo = g.read32(c.r[a1].w[0] + 8u);
    metodo = g.read32(metodo + 12u);
    g.cycles(19);
    { const std::uint32_t t = metodo; c.r[a0].d[0] = nodo; co_await g.invoke(t, 0x001C219Cu); }
    nodo = word(g.read32(u32(nodo) + 4u));
    std::uint64_t resultado = c.r[v0].d[0];
    c.r[v0].sd[0] = i32(f32(1.0f));
    g.cycles(12);
    if (nodo != 0ull) {
        nodo = word(g.read32(u32(nodo) + 4u));
        g.cycles(1);
    }
    g.cycles(2);
    static const std::uint32_t retornos[7] = {0x001C21E8u, 0x001C2208u, 0x001C2228u, 0x001C2248u,
                                              0x001C2268u, 0x001C2288u, 0x001C22A8u};
    for (int i = 0; i < 7; ++i) {
        if (nodo != 0ull) {
            metodo = g.read32(u32(nodo) + 8u);
            metodo = g.read32(metodo + 16u);
            g.cycles(4);
            { const std::uint32_t t = metodo; c.r[a0].d[0] = nodo; co_await g.invoke(t, retornos[i]); }
            nodo = word(g.read32(u32(nodo) + 4u));
            comp[i] = c.f[0];
            g.cycles(2);
        }
        g.cycles(2);
    }
    if (nodo != 0ull) {
        metodo = g.read32(u32(nodo) + 8u);
        metodo = g.read32(metodo + 16u);
        g.cycles(4);
        { const std::uint32_t t = metodo; c.r[a0].d[0] = nodo; co_await g.invoke(t, 0x001C22C8u); }
        comp[7] = c.f[0];
        g.cycles(1);
    }
    g.cycles(2);
    if (resultado != 0ull) {
        // ranura = objeto + 4 * resultado + 1616 (direccion de la palabra que se lee a continuacion)
        li(c, v0, u32(resultado) << 2);
        li(c, v0, c.r[v0].w[0] + u32(objeto));
        const std::uint64_t ranura = word(c.r[v0].w[0] + 1616u);
        li(c, v0, g.read32(c.r[v0].w[0] + 1616u));
        g.cycles(6);
        if (c.r[v0].d[0] != 0ull) {
            const std::uint32_t ranura32 = u32(ranura);
            g.write32(c.r[v0].w[0] + 28u, comp[0]);
            li(c, v0, g.read32(ranura32));
            c.f[12] = comp[0];
            g.write32(c.r[v0].w[0] + 32u, comp[1]);
            li(c, v0, g.read32(ranura32));
            g.write32(c.r[v0].w[0] + 36u, comp[2]);
            li(c, v0, g.read32(ranura32));
            g.write32(c.r[v0].w[0] + 40u, comp[3]);
            li(c, v0, g.read32(u32(objeto) + 160u));
            std::uint64_t sub_obj = word(g.read32(c.r[v0].w[0] + 240u));
            g.cycles(12);
            { li(c, a0, u32(sub_obj) + 48u); co_await g.invoke(fn::set_float_at_0_0015F040, 0x001C231Cu); }
            c.f[12] = comp[1];
            g.cycles(3);
            { li(c, a0, u32(sub_obj) + 48u); co_await g.invoke(fn::set_float_at_4_0015F030, 0x001C2328u); }
            c.f[12] = comp[2];
            g.cycles(3);
            { li(c, a0, u32(sub_obj) + 48u); co_await g.invoke(fn::set_float_at_8_0015F020, 0x001C2334u); }
            c.f[12] = comp[3];
            g.cycles(3);
            { li(c, a0, u32(sub_obj) + 48u); co_await g.invoke(fn::set_float_at_12_0015F010, 0x001C2340u); }
            metodo = g.read32(u32(sub_obj) + 80u);
            metodo = g.read32(metodo + 44u);
            g.cycles(4);
            { const std::uint32_t t = metodo; c.r[a0].d[0] = sub_obj; co_await g.invoke(t, 0x001C2350u); }
            li(c, v1, g.read32(ranura32));
            c.r[v0].sd[0] = i32(f32(1.0f));
            c.f[12] = c.r[v0].w[0];
            g.write32(c.r[v1].w[0] + 44u, comp[4]);
            li(c, v0, g.read32(ranura32));
            g.write32(c.r[v0].w[0] + 48u, comp[5]);
            li(c, v0, g.read32(ranura32));
            g.write32(c.r[v0].w[0] + 52u, comp[6]);
            li(c, v0, g.read32(ranura32));
            g.write32(c.r[v0].w[0] + 56u, comp[7]);
            li(c, v0, g.read32(u32(objeto) + 160u));
            sub_obj = word(g.read32(c.r[v0].w[0] + 240u));
            g.cycles(14);
            { li(c, a0, u32(sub_obj) + 64u); co_await g.invoke(fn::set_float_at_0_0015F040, 0x001C2388u); }
            c.r[v0].sd[0] = i32(f32(1.0f));
            c.f[12] = c.r[v0].w[0];
            g.cycles(4);
            { li(c, a0, u32(sub_obj) + 64u); co_await g.invoke(fn::set_float_at_4_0015F030, 0x001C2398u); }
            c.r[v0].sd[0] = i32(f32(1.0f));
            c.f[12] = c.r[v0].w[0];
            g.cycles(4);
            { li(c, a0, u32(sub_obj) + 64u); co_await g.invoke(fn::set_float_at_8_0015F020, 0x001C23A8u); }
            li(c, a0, u32(sub_obj) + 64u);
            g.cycles(3);
            { c.f[12] = comp[7]; co_await g.invoke(fn::set_float_at_12_0015F010, 0x001C23B4u); }
            metodo = g.read32(u32(sub_obj) + 80u);
            metodo = g.read32(metodo + 44u);
            g.cycles(4);
            { const std::uint32_t t = metodo; c.r[a0].d[0] = sub_obj; co_await g.invoke(t, 0x001C23C4u); }
            const std::uint32_t colores_a[4] = {comp[4], comp[5], comp[6], comp[7]};
            convertir_canales_001C2150(g, c, c.r[sp].w[0] + 104u, colores_a);
            li(c, a0, g.read32(u32(objeto) + 160u));
            g.cycles(4);
            { li(c, a1, c.r[sp].w[0] + 104u); co_await g.invoke(fn::forward_field20_0015B510, 0x001C2520u); }
            li(c, v0, g.read32(ranura32));
            li(c, v1, 1u);
            g.write8(c.r[v0].w[0] + 241u, u8(c.r[v1].w[0]));
            g.cycles(3);
        }
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        g.cycles(14);
        { co_return c.r[v0].d[0]; }
    }
    for (int i = 0; i < 8; ++i) g.write32(u32(objeto) + 1568u + 4u * i, comp[i]);
    li(c, v0, g.read32(u32(objeto) + 160u));
    c.f[12] = comp[0];
    std::uint64_t sub_obj = word(g.read32(c.r[v0].w[0] + 240u));
    g.cycles(13);
    { li(c, a0, u32(sub_obj) + 48u); co_await g.invoke(fn::set_float_at_0_0015F040, 0x001C2568u); }
    li(c, a0, u32(sub_obj) + 48u);
    g.cycles(3);
    { c.f[12] = comp[1]; co_await g.invoke(fn::set_float_at_4_0015F030, 0x001C2574u); }
    li(c, a0, u32(sub_obj) + 48u);
    g.cycles(3);
    { c.f[12] = comp[2]; co_await g.invoke(fn::set_float_at_8_0015F020, 0x001C2580u); }
    li(c, a0, u32(sub_obj) + 48u);
    g.cycles(3);
    { c.f[12] = comp[3]; co_await g.invoke(fn::set_float_at_12_0015F010, 0x001C258Cu); }
    metodo = g.read32(u32(sub_obj) + 80u);
    metodo = g.read32(metodo + 44u);
    g.cycles(4);
    { const std::uint32_t t = metodo; c.r[a0].d[0] = sub_obj; co_await g.invoke(t, 0x001C259Cu); }
    li(c, v1, g.read32(u32(objeto) + 160u));
    c.r[v0].sd[0] = i32(f32(1.0f));
    c.f[12] = c.r[v0].w[0];
    sub_obj = word(g.read32(c.r[v1].w[0] + 240u));
    g.cycles(6);
    { li(c, a0, u32(sub_obj) + 64u); co_await g.invoke(fn::set_float_at_0_0015F040, 0x001C25B4u); }
    c.r[v0].sd[0] = i32(f32(1.0f));
    c.f[12] = c.r[v0].w[0];
    g.cycles(4);
    { li(c, a0, u32(sub_obj) + 64u); co_await g.invoke(fn::set_float_at_4_0015F030, 0x001C25C4u); }
    c.r[v0].sd[0] = i32(f32(1.0f));
    c.f[12] = c.r[v0].w[0];
    g.cycles(4);
    { li(c, a0, u32(sub_obj) + 64u); co_await g.invoke(fn::set_float_at_8_0015F020, 0x001C25D4u); }
    li(c, a0, u32(sub_obj) + 64u);
    g.cycles(3);
    { c.f[12] = comp[7]; co_await g.invoke(fn::set_float_at_12_0015F010, 0x001C25E0u); }
    metodo = g.read32(u32(sub_obj) + 80u);
    metodo = g.read32(metodo + 44u);
    g.cycles(4);
    { const std::uint32_t t = metodo; c.r[a0].d[0] = sub_obj; co_await g.invoke(t, 0x001C25F0u); }
    const std::uint32_t colores_b[4] = {comp[4], comp[5], comp[6], comp[7]};
    convertir_canales_001C2150(g, c, c.r[sp].w[0] + 108u, colores_b);
    li(c, a0, g.read32(u32(objeto) + 160u));
    g.cycles(4);
    { li(c, a1, c.r[sp].w[0] + 108u); co_await g.invoke(fn::forward_field20_0015B510, 0x001C274Cu); }
    c.r[a0].d[0] = 0ull;
    li(c, v1, 1u);
    g.cycles(2);
    std::uint64_t cursor = objeto;
    bool seguir;
    do {
        li(c, v0, g.read32(u32(cursor) + 1616u));
        g.cycles(3);
        if (c.r[v0].d[0] != 0ull) {
            g.write32(c.r[v0].w[0] + 28u, comp[0]);
            for (int i = 1; i < 8; ++i) {
                li(c, v0, g.read32(u32(cursor) + 1616u));
                g.write32(c.r[v0].w[0] + 28u + 4u * i, comp[i]);
            }
            li(c, v0, g.read32(u32(cursor) + 1616u));
            g.write8(c.r[v0].w[0] + 241u, u8(c.r[v1].w[0]));
            g.cycles(18);
        }
        li(c, a0, c.r[a0].w[0] + 1u);
        c.r[v0].d[0] = c.r[a0].sd[0] < 48ll ? 1ull : 0ull;
        g.cycles(4);
        seguir = c.r[v0].d[0] != 0ull;
        cursor = word(u32(cursor) + 4u);
        if (seguir) { co_await g.loop(0x001C2754u); }
    } while (seguir);
    g.cycles(2);
    co_await g.loop(0x001C252Cu);
    g.cycles(2);
    c.r[v0].d[0] = 0ull;
    g.cycles(14);
    { co_return c.r[v0].d[0]; }
}

}  // namespace
