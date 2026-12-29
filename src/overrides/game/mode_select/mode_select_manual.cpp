// Modulo mode_select: funciones a mano. Lo incluye overrides_manual.cpp; rango de direcciones y evidencia en config/modules.csv.

// FUN_0018AA50: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 135C90, 1363C0, 136940, 13B120, 13B180, 14AD90, 14C5F0, 15F010, 188A10, 188AC0, 188CB0, 188E40, 189070, 18BAE0, 18BCE0, 18BEE0, 18C0C0, 18C2E0, 18C680, 1CC8C0; 35 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool mode_select_screen_update_state_machine_0018AA50(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 336u); sp0 = reg(c, sp);
    li(c, v0, 1001u);
    st64(sp0 + 128u, c.r[ra].d[0]);
    st128(align16(sp0 + 112u), c.r[s6]);
    st128(align16(sp0 + 96u), c.r[s5]);
    st128(align16(sp0 + 80u), c.r[s4]);
    st128(align16(sp0 + 64u), c.r[s3]);
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0, c.f[20]);
    c.r[v1].d[0] = ld16(reg(c, a0));
    c.budget -= 14;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; c.r[s5].d[0] = c.r[a0].d[0];  if (t) { goto L_0018B2BC; } }
    li(c, v0, 1000u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        st8(reg(c, s5) + 208u, u8(0u));
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v1, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
        li(c, v0, reg(c, v0) + 24872u);
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, ld32(reg(c, v0)));
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 10;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s1].d[0] = 0ull;  if (t) { goto L_0018B9B8; } }
        c.r[s0].d[0] = c.r[s5].d[0];
        c.budget -= 1;
        { bool again;
        do {
            li(c, s2, ld32(reg(c, s0) + 64u));
            li(c, a0, ld32(reg(c, s2) + 8u));
            li(c, t9, ld32(reg(c, a0) + 8u));
            li(c, t9, ld32(reg(c, t9) + 44u));
            c.budget -= 6;
            VCALL(0x0018B264u);
            li(c, a0, ld32(reg(c, s2) + 56u));
            li(c, t9, ld32(reg(c, a0) + 8u));
            li(c, t9, ld32(reg(c, t9) + 44u));
            c.budget -= 5;
            VCALL(0x0018B278u);
            li(c, a0, ld32(reg(c, s2) + 64u));
            li(c, t9, ld32(reg(c, a0) + 16u));
            li(c, t9, ld32(reg(c, t9) + 20u));
            c.budget -= 5;
            VCALL(0x0018B28Cu);
            li(c, v1, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
            c.r[v0].sd[0] = sx(0x00460000u);
            li(c, v0, reg(c, v0) + 24872u);
            li(c, s1, reg(c, s1) + 1u);
            li(c, v1, reg(c, v1) << 2);
            li(c, v0, reg(c, v0) + reg(c, v1));
            li(c, v0, ld32(reg(c, v0)));
            c.r[v0].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 10;
            again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
            if (again) { YIELD_AT(0x0018B24Cu); }
        } while (again); }
        c.budget -= 2;
        li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_1));
        li(c, t9, ld32(reg(c, a0) + 388u));
        li(c, t9, ld32(reg(c, t9) + 12u));
        c.budget -= 5;
        VCALL(0x0018B9CCu);
        li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_2));
        li(c, t9, ld32(reg(c, a0) + 388u));
        li(c, t9, ld32(reg(c, t9) + 12u));
        c.budget -= 5;
        VCALL(0x0018B9E0u);
        c.r[v0].d[0] = ld16(reg(c, s5));
        li(c, v0, reg(c, v0) + 1u);
        c.budget -= 4;
        { const bool t = 0ull == 0ull; st16(reg(c, s5), u16(reg(c, v0)));  if (t) { YIELD_AT(0x0018B348u); goto L_0018B348; } }
    }
    li(c, v0, 100u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_0018B160; } }
    li(c, v0, 33u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_0018B124; } }
    li(c, v0, 32u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_0018B0E8; } }
    li(c, v0, 31u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_0018B0BC; } }
    li(c, v0, 30u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, v0, ld32(reg(c, s5) + pantalla_modo_fundido::contexto_menu));
        c.r[v0].d[0] = ld8(reg(c, v0) + 1364u);
        c.budget -= 4;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0018B7D4; } }
        li(c, v0, 10u);
        c.budget -= 3;
        st16(reg(c, s5), u16(reg(c, v0)));
        c.r[a0].d[0] = c.r[s5].d[0];
        c.budget -= 1;
        c.budget -= 2;
        CALL(fn::update_flags_0018BAE0, 0x0018B354u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::menu_update_textures_and_slide_step_0018BEE0, 0x0018B35Cu);
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 128u);
        c.f[20] = ld32(sp0);
        ld128(align16(sp0 + 112u), c.r[s6]);
        ld128(align16(sp0 + 96u), c.r[s5]);
        ld128(align16(sp0 + 80u), c.r[s4]);
        ld128(align16(sp0 + 64u), c.r[s3]);
        ld128(align16(sp0 + 48u), c.r[s2]);
        ld128(align16(sp0 + 32u), c.r[s1]);
        ld128(align16(sp0 + 16u), c.r[s0]);
        c.budget -= 10;
        RETURN_FRAME(336);
    }
    li(c, v0, 21u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].sd[0] = sx(0x00510000u);
        c.f[12] = ld32(reg(c, v0) + 5904u);
        c.budget -= 4;
        li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_2)); CALL(fn::screen_fade_update_00188AC0, 0x0018B084u);
        c.budget -= 2;
        li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_2)); CALL(fn::screen_fade_is_done_00188A10, 0x0018B08Cu);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0018B348; } }
        li(c, v0, 1000u);
        c.budget -= 3;
        st16(reg(c, s5), u16(reg(c, v0)));
        c.r[a0].d[0] = c.r[s5].d[0];
        c.budget -= 1;
        c.budget -= 2;
        CALL(fn::update_flags_0018BAE0, 0x0018B354u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::menu_update_textures_and_slide_step_0018BEE0, 0x0018B35Cu);
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 128u);
        c.f[20] = ld32(sp0);
        ld128(align16(sp0 + 112u), c.r[s6]);
        ld128(align16(sp0 + 96u), c.r[s5]);
        ld128(align16(sp0 + 80u), c.r[s4]);
        ld128(align16(sp0 + 64u), c.r[s3]);
        ld128(align16(sp0 + 48u), c.r[s2]);
        ld128(align16(sp0 + 32u), c.r[s1]);
        ld128(align16(sp0 + 16u), c.r[s0]);
        c.budget -= 10;
        RETURN_FRAME(336);
    }
    li(c, v0, 20u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_2));
        st32(sp0 + 208u, 0u);
        st32(sp0 + 212u, 0u);
        st32(sp0 + 216u, 0u);
        st32(sp0 + 220u, 0u);
        ld128(align16(sp0 + 208u), c.r[v0]);
        ld128(align16(reg(c, a0) + 48u), c.r[v1]);
        st128(align16(reg(c, a0) + 32u), c.r[v1]);
        st32(reg(c, a0), 0u);
        st128(align16(reg(c, a0) + 16u), c.r[v0]);
        st8(reg(c, s5) + pantalla_modo_fundido::bandera_deslizando, u8(0u));
        c.r[v0].d[0] = ld16(reg(c, s5));
        li(c, v0, reg(c, v0) + 1u);
        c.budget -= 15;
        st16(reg(c, s5), u16(reg(c, v0)));
        c.r[a0].d[0] = c.r[s5].d[0];
        c.budget -= 1;
        c.budget -= 2;
        CALL(fn::update_flags_0018BAE0, 0x0018B354u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::menu_update_textures_and_slide_step_0018BEE0, 0x0018B35Cu);
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 128u);
        c.f[20] = ld32(sp0);
        ld128(align16(sp0 + 112u), c.r[s6]);
        ld128(align16(sp0 + 96u), c.r[s5]);
        ld128(align16(sp0 + 80u), c.r[s4]);
        ld128(align16(sp0 + 64u), c.r[s3]);
        ld128(align16(sp0 + 48u), c.r[s2]);
        ld128(align16(sp0 + 32u), c.r[s1]);
        ld128(align16(sp0 + 16u), c.r[s0]);
        c.budget -= 10;
        RETURN_FRAME(336);
    }
    li(c, v0, 11u);
    c.budget -= 3;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 10u);
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            c.budget -= 2;
            if (c.r[v1].d[0] != 0ull) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s5].d[0];
                c.budget -= 2;
                CALL(fn::update_flags_0018BAE0, 0x0018B354u);
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::menu_update_textures_and_slide_step_0018BEE0, 0x0018B35Cu);
                c.budget -= 2;
                c.r[ra].d[0] = ld64(sp0 + 128u);
                c.f[20] = ld32(sp0);
                ld128(align16(sp0 + 112u), c.r[s6]);
                ld128(align16(sp0 + 96u), c.r[s5]);
                ld128(align16(sp0 + 80u), c.r[s4]);
                ld128(align16(sp0 + 64u), c.r[s3]);
                ld128(align16(sp0 + 48u), c.r[s2]);
                ld128(align16(sp0 + 32u), c.r[s1]);
                ld128(align16(sp0 + 16u), c.r[s0]);
                c.budget -= 10;
                RETURN_FRAME(336);
            }
            li(c, v1, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
            c.r[v0].sd[0] = sx(0x00460000u);
            li(c, v0, reg(c, v0) + 24872u);
            li(c, v1, reg(c, v1) << 2);
            li(c, v0, reg(c, v0) + reg(c, v1));
            li(c, v0, ld32(reg(c, v0)));
            c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 9;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = 0ull;
                if (t) {
                    c.r[s1].d[0] = c.r[s5].d[0];
                    c.budget -= 1;
                    { bool again;
                    do {
                        c.budget -= 2;
                        li(c, a0, 80u); CALL(fn::operator_new_00100590, 0x0018B370u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            st32(reg(c, v0) + 4u, 0u);
                            c.r[v1].sd[0] = sx(f32(1.0f));
                            st32(reg(c, v0) + 8u, 0u);
                            st32(reg(c, v0) + 16u, 0u);
                            st32(reg(c, v0) + 20u, 0u);
                            st32(reg(c, v0) + 24u, 0u);
                            st32(reg(c, v0) + 28u, reg(c, v1));
                            st32(reg(c, v0) + 32u, 0u);
                            st32(reg(c, v0) + 36u, 0u);
                            st32(reg(c, v0) + 40u, 0u);
                            st32(reg(c, v0) + 44u, reg(c, v1));
                            st32(reg(c, v0) + 52u, 0u);
                            st32(reg(c, v0) + 56u, 0u);
                            c.budget -= 15;
                            st32(reg(c, v0) + 64u, 0u);
                            YIELD_AT(0x0018B378u);
                        }
                        st32(reg(c, s1) + 64u, reg(c, v0));
                        li(c, v1, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
                        c.r[v0].sd[0] = sx(0x00460000u);
                        li(c, s0, ld32(reg(c, s1) + 64u));
                        li(c, v0, reg(c, v0) + 24896u);
                        li(c, a1, ld32(reg(c, s5) + pantalla_modo_fundido::contexto_menu));
                        c.r[a3].d[0] = 0ull;
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v1, reg(c, s2) + reg(c, v1));
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        li(c, a2, ld32(reg(c, v0)));
                        c.budget -= 14;
                        c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::menu_sprites_and_textures_construct_0018C680, 0x0018B3B0u);
                        li(c, v0, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
                        c.budget -= 3;
                        if (c.r[v0].d[0] != 0ull) {
                            li(c, v0, 1u);
                            c.budget -= 3;
                            { const bool t = 0ull == 0ull; st8(reg(c, s0) + 76u, u8(reg(c, v0)));  if (t) { YIELD_AT(0x0018B3C0u); goto L_0018B3C0; } }
                        }
                        c.budget -= 1;
L_0018B3C0:;
                        li(c, a0, ld32(reg(c, s0) + 8u));
                        li(c, t9, ld32(reg(c, a0) + 8u));
                        li(c, t9, ld32(reg(c, t9) + 40u));
                        c.budget -= 5;
                        VCALL(0x0018B3D4u);
                        li(c, a0, ld32(reg(c, s0) + 56u));
                        li(c, t9, ld32(reg(c, a0) + 8u));
                        li(c, t9, ld32(reg(c, t9) + 40u));
                        c.budget -= 5;
                        VCALL(0x0018B3E8u);
                        c.budget -= 2;
                        CALL(fn::get_game_001363C0, 0x0018B3F0u);
                        li(c, a1, ld32(reg(c, v0) + juego::camara_principal));
                        c.budget -= 3;
                        if (c.r[a1].d[0] != 0ull) {
                            li(c, a1, reg(c, a1) + camara::gestor_tareas);
                            c.budget -= 1;
                        }
                        li(c, a0, ld32(reg(c, s0) + 64u));
                        li(c, t9, ld32(reg(c, a0) + 16u));
                        li(c, t9, ld32(reg(c, t9) + 36u));
                        c.budget -= 5;
                        VCALL(0x0018B414u);
                        st32(reg(c, s1) + 160u, 0u);
                        c.r[v0].sd[0] = sx(f32(1.0f));
                        st32(reg(c, s1) + 184u, reg(c, v0));
                        li(c, s2, reg(c, s2) + 1u);
                        li(c, v1, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
                        c.r[v0].sd[0] = sx(0x00460000u);
                        li(c, v0, reg(c, v0) + 24872u);
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        li(c, v0, ld32(reg(c, v0)));
                        c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                        c.budget -= 13;
                        again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);
                        if (again) { YIELD_AT(0x0018B368u); }
                    } while (again); }
                    c.budget -= 2;
                    li(c, v0, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
                    YIELD_AT(0x0018AB38u);
                } else {
                    li(c, v0, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
                    c.budget -= 1;
                }
            }
            c.budget -= 2;
            if (c.r[v0].d[0] == 0ull) {
                li(c, v0, 1u);
                c.budget -= 3;
                st8(reg(c, s5) + 208u, u8(reg(c, v0)));
                YIELD_AT(0x0018AB40u);
            }
            li(c, v1, 1u);
            c.r[v0].sd[0] = sx(0x00460000u);
            st8(reg(c, s5) + pantalla_modo_fundido::bandera_deslizando, u8(reg(c, v1)));
            li(c, v0, reg(c, v0) + 24872u);
            st32(reg(c, s5) + pantalla_modo_fundido::indice_cursor, 0u);
            st32(reg(c, s5) + 144u, reg(c, v1));
            li(c, v1, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
            li(c, v1, reg(c, v1) << 2);
            li(c, v0, reg(c, v0) + reg(c, v1));
            li(c, v0, ld32(reg(c, v0)));
            c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 13;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s4].d[0] = 0ull;
                if (!t) {
                    c.r[s3].d[0] = c.r[s5].d[0];
                    li(c, s2, sp0 + 324u);
                    li(c, s1, sp0 + 308u);
                    li(c, s0, sp0 + 328u);
                    li(c, s6, sp0 + 312u);
                    c.budget -= 5;
                    { bool again;
                    do {
                        c.budget -= 2;
                        li(c, a0, 124u); CALL(fn::operator_new_00100590, 0x0018AB90u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            c.r[a0].sd[0] = sx(0x004C0000u);
                            c.r[v1].sd[0] = sx(0x004C0000u);
                            li(c, a0, reg(c, a0) - 20416u);
                            li(c, v1, reg(c, v1) - 25808u);
                            st32(reg(c, v0), reg(c, a0));
                            st32(reg(c, v0) + 100u, reg(c, v1));
                            st32(reg(c, v0) + 4u, 0u);
                            st32(reg(c, v0) + 8u, 0u);
                            st32(reg(c, v0) + 12u, 0u);
                            st32(reg(c, v0) + 16u, 0u);
                            st32(reg(c, v0) + 24u, 0u);
                            st32(reg(c, v0) + 28u, 0u);
                            st32(reg(c, v0) + 32u, 0u);
                            st32(reg(c, v0) + 36u, 0u);
                            st8(reg(c, v0) + 40u, u8(0u));
                            st32(reg(c, v0) + 76u, 0u);
                            st32(reg(c, v0) + 80u, 0u);
                            st32(reg(c, v0) + 84u, 0u);
                            c.budget -= 20;
                            st32(reg(c, v0) + 88u, 0u);
                            YIELD_AT(0x0018AB98u);
                        }
                        st32(reg(c, s3) + 80u, reg(c, v0));
                        li(c, a0, ld32(reg(c, s3) + 80u));
                        li(c, t9, ld32(reg(c, a0)));
                        li(c, t9, ld32(reg(c, t9) + 8u));
                        c.budget -= 6;
                        VCALL(0x0018ABB0u);
                        c.budget -= 2;
                        li(c, a0, 124u); CALL(fn::operator_new_00100590, 0x0018ABB8u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            c.r[v1].sd[0] = sx(0x004C0000u);
                            li(c, v1, reg(c, v1) - 20416u);
                            st32(reg(c, v0), reg(c, v1));
                            c.r[v1].sd[0] = sx(0x004C0000u);
                            li(c, v1, reg(c, v1) - 25808u);
                            st32(reg(c, v0) + 100u, reg(c, v1));
                            st32(reg(c, v0) + 4u, 0u);
                            st32(reg(c, v0) + 8u, 0u);
                            st32(reg(c, v0) + 12u, 0u);
                            st32(reg(c, v0) + 16u, 0u);
                            st32(reg(c, v0) + 24u, 0u);
                            st32(reg(c, v0) + 28u, 0u);
                            st32(reg(c, v0) + 32u, 0u);
                            st32(reg(c, v0) + 36u, 0u);
                            st8(reg(c, v0) + 40u, u8(0u));
                            st32(reg(c, v0) + 76u, 0u);
                            st32(reg(c, v0) + 80u, 0u);
                            st32(reg(c, v0) + 84u, 0u);
                            c.budget -= 20;
                            { const bool t = 0ull == 0ull; st32(reg(c, v0) + 88u, 0u);  if (t) { YIELD_AT(0x0018ABC0u); goto L_0018ABC0; } }
                        }
L_0018ABC0:;
                        st32(reg(c, s3) + 96u, reg(c, v0));
                        li(c, a0, ld32(reg(c, s3) + 96u));
                        li(c, t9, ld32(reg(c, a0)));
                        li(c, t9, ld32(reg(c, t9) + 8u));
                        c.budget -= 6;
                        VCALL(0x0018ABD8u);
                        li(c, a0, sp0 + 320u);
                        c.r[a1].d[0] = c.r[s4].d[0];
                        c.budget -= 4;
                        c.r[a2].d[0] = 0ull; CALL(fn::menu_get_item_position_from_tables_0018C2E0, 0x0018ABE8u);
                        li(c, a0, sp0 + 304u);
                        c.r[a1].d[0] = c.r[s4].d[0];
                        c.budget -= 4;
                        li(c, a2, 1u); CALL(fn::menu_get_item_position_from_tables_0018C2E0, 0x0018ABF8u);
                        li(c, a0, ld32(reg(c, s3) + 80u));
                        c.f[12] = ld32(sp0 + 320u);
                        li(c, t9, ld32(reg(c, a0)));
                        li(c, t9, ld32(reg(c, t9) + 16u));
                        c.budget -= 6;
                        c.f[13] = ld32(reg(c, s2)); VCALL(0x0018AC10u);
                        li(c, a0, ld32(reg(c, s3) + 80u));
                        li(c, t9, ld32(reg(c, a0)));
                        li(c, t9, ld32(reg(c, t9) + 28u));
                        c.budget -= 5;
                        li(c, a1, 2u); VCALL(0x0018AC24u);
                        li(c, a0, ld32(reg(c, s3) + 80u));
                        c.r[v0].sd[0] = sx(f32(20.0f));
                        c.f[13] = ld32(reg(c, s1));
                        c.f[14] = reg(c, v0);
                        li(c, t9, ld32(reg(c, a0)));
                        li(c, t9, ld32(reg(c, t9) + 40u));
                        c.budget -= 8;
                        c.f[12] = ld32(sp0 + 304u); VCALL(0x0018AC44u);
                        li(c, a0, ld32(reg(c, s3) + 96u));
                        c.r[v0].sd[0] = sx(f32(900.0f));
                        c.f[13] = reg(c, v0);
                        li(c, t9, ld32(reg(c, a0)));
                        li(c, t9, ld32(reg(c, t9) + 16u));
                        c.budget -= 7;
                        c.f[12] = ld32(reg(c, s0)); VCALL(0x0018AC60u);
                        li(c, a0, ld32(reg(c, s3) + 96u));
                        li(c, t9, ld32(reg(c, a0)));
                        li(c, t9, ld32(reg(c, t9) + 28u));
                        c.budget -= 5;
                        li(c, a1, 2u); VCALL(0x0018AC74u);
                        li(c, a0, ld32(reg(c, s3) + 96u));
                        c.r[v1].sd[0] = sx(f32(100.0f));
                        c.r[v0].sd[0] = sx(f32(20.0f));
                        c.f[13] = reg(c, v1);
                        c.f[14] = reg(c, v0);
                        li(c, t9, ld32(reg(c, a0)));
                        li(c, t9, ld32(reg(c, t9) + 40u));
                        c.budget -= 9;
                        c.f[12] = ld32(reg(c, s6)); VCALL(0x0018AC98u);
                        c.f[0] = reg(c, s4);
                        c.r[v0].sd[0] = sx(f32(10.0f));
                        c.f[1] = reg(c, v0);
                        c.r[v1].sd[0] = sx(f32(1.0f));
                        c.f[0] = fp::cvt_s_w(c.f[0]);
                        li(c, s4, reg(c, s4) + 1u);
                        c.r[v0].sd[0] = sx(0x00460000u);
                        li(c, v0, reg(c, v0) + 24872u);
                        c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
                        st32(reg(c, s3) + 112u, c.f[0]);
                        st32(reg(c, s3) + 128u, reg(c, v1));
                        li(c, v1, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        li(c, v0, ld32(reg(c, v0)));
                        c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                        c.budget -= 18;
                        again = c.r[v0].d[0] != 0ull; li(c, s3, reg(c, s3) + 4u);
                        if (again) { YIELD_AT(0x0018AB88u); }
                    } while (again); }
                }
            }
            st32(reg(c, s5) + 176u, 0u);
            li(c, a0, 400u);
            c.budget -= 4;
            st32(reg(c, s5) + 180u, 0u); CALL(fn::operator_new_00100590, 0x0018ACF0u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
                if (t) {
                    c.r[v0].sd[0] = sx(0x004C0000u);
                    li(c, v0, reg(c, v0) - 11504u);
                    li(c, a0, reg(c, s0) + 64u);
                    st32(reg(c, s0) + 388u, reg(c, v0));
                    li(c, a1, 1u);
                    st32(reg(c, s0) + 16u, 0u);
                    c.r[v0].sd[0] = sx(f32(1.0f));
                    st32(reg(c, s0) + 20u, 0u);
                    st32(reg(c, s0) + 24u, 0u);
                    st32(reg(c, s0) + 28u, reg(c, v0));
                    st32(reg(c, s0) + 32u, 0u);
                    st32(reg(c, s0) + 36u, 0u);
                    st32(reg(c, s0) + 40u, 0u);
                    st32(reg(c, s0) + 44u, reg(c, v0));
                    st32(reg(c, s0) + 48u, 0u);
                    st32(reg(c, s0) + 52u, 0u);
                    st32(reg(c, s0) + 56u, 0u);
                    c.budget -= 19;
                    st32(reg(c, s0) + 60u, reg(c, v0)); CALL(fn::sprite_quad_construct_with_vertex_block_0014AD90, 0x0018B59Cu);
                    st32(reg(c, s0) + 368u, 0u);
                    st32(reg(c, s0) + 372u, 0u);
                    st32(reg(c, s0) + 376u, 0u);
                    st32(reg(c, s0) + 380u, 0u);
                    c.budget -= 6;
                    st8(reg(c, s0) + 384u, u8(0u));
                    YIELD_AT(0x0018ACF8u);
                }
            }
            st32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_1, reg(c, s0));
            c.budget -= 3;
            li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_1)); CALL(fn::object_init_rect_from_global_00189070, 0x0018AD04u);
            c.budget -= 2;
            li(c, a0, 400u); CALL(fn::operator_new_00100590, 0x0018AD0Cu);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
                if (t) {
                    c.r[v1].sd[0] = sx(0x004C0000u);
                    c.r[v0].sd[0] = sx(f32(1.0f));
                    li(c, v1, reg(c, v1) - 11504u);
                    li(c, a0, reg(c, s0) + 64u);
                    st32(reg(c, s0) + 388u, reg(c, v1));
                    li(c, a1, 1u);
                    st32(reg(c, s0) + 16u, 0u);
                    st32(reg(c, s0) + 20u, 0u);
                    st32(reg(c, s0) + 24u, 0u);
                    st32(reg(c, s0) + 28u, reg(c, v0));
                    st32(reg(c, s0) + 32u, 0u);
                    st32(reg(c, s0) + 36u, 0u);
                    st32(reg(c, s0) + 40u, 0u);
                    st32(reg(c, s0) + 44u, reg(c, v0));
                    st32(reg(c, s0) + 48u, 0u);
                    st32(reg(c, s0) + 52u, 0u);
                    st32(reg(c, s0) + 56u, 0u);
                    c.budget -= 19;
                    st32(reg(c, s0) + 60u, reg(c, v0)); CALL(fn::sprite_quad_construct_with_vertex_block_0014AD90, 0x0018B600u);
                    st32(reg(c, s0) + 368u, 0u);
                    st32(reg(c, s0) + 372u, 0u);
                    st32(reg(c, s0) + 376u, 0u);
                    st32(reg(c, s0) + 380u, 0u);
                    c.budget -= 6;
                    st8(reg(c, s0) + 384u, u8(0u));
                    YIELD_AT(0x0018AD14u);
                }
            }
            st32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_2, reg(c, s0));
            c.budget -= 3;
            li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_2)); CALL(fn::object_init_rect_from_global_00189070, 0x0018AD20u);
            st32(sp0 + 256u, 0u);
            c.r[v0].sd[0] = sx(f32(0.5f));
            st32(sp0 + 260u, 0u);
            st32(sp0 + 264u, 0u);
            st32(sp0 + 268u, 0u);
            ld128(align16(sp0 + 256u), c.r[a0]);
            li(c, v1, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_2));
            st32(sp0 + 252u, reg(c, v0));
            c.r[v0].sd[0] = sx(0x00460000u);
            st32(sp0 + 240u, 0u);
            c.f[1] = ld32(reg(c, v0) + 21944u);
            st32(sp0 + 244u, 0u);
            st32(sp0 + 248u, 0u);
            st128(align16(reg(c, v1) + 48u), c.r[a0]);
            li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_2));
            c.r[v0].sd[0] = sx(f32(1.0f));
            c.f[0] = reg(c, v0);
            ld128(align16(sp0 + 240u), c.r[v0]);
            c.f[12] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            ld128(align16(reg(c, a0) + 48u), c.r[v1]);
            st128(align16(reg(c, a0) + 32u), c.r[v1]);
            st32(reg(c, a0), 0u);
            st128(align16(reg(c, a0) + 16u), c.r[v0]);
            li(c, v0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_2));
            c.budget -= 26;
            li(c, a0, reg(c, v0) + 64u); CALL(fn::sprite_set_depth_0014C5F0, 0x0018AD88u);
            c.budget -= 2;
            CALL(fn::get_game_001363C0, 0x0018AD90u);
            li(c, a1, ld32(reg(c, v0) + juego::camara_principal));
            c.budget -= 3;
            if (c.r[a1].d[0] != 0ull) {
                li(c, a1, reg(c, a1) + camara::gestor_tareas);
                c.budget -= 1;
            }
            li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_2));
            li(c, t9, ld32(reg(c, a0) + 388u));
            li(c, t9, ld32(reg(c, t9) + 8u));
            c.budget -= 5;
            VCALL(0x0018ADB4u);
            st8(reg(c, s5) + 209u, u8(0u));
            li(c, v0, 100u);
            c.budget -= 4;
            st16(reg(c, s5), u16(reg(c, v0)));
            c.r[a0].d[0] = c.r[s5].d[0];
            c.budget -= 1;
            c.budget -= 2;
            CALL(fn::update_flags_0018BAE0, 0x0018B354u);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::menu_update_textures_and_slide_step_0018BEE0, 0x0018B35Cu);
            c.budget -= 2;
            c.r[ra].d[0] = ld64(sp0 + 128u);
            c.f[20] = ld32(sp0);
            ld128(align16(sp0 + 112u), c.r[s6]);
            ld128(align16(sp0 + 96u), c.r[s5]);
            ld128(align16(sp0 + 80u), c.r[s4]);
            ld128(align16(sp0 + 64u), c.r[s3]);
            ld128(align16(sp0 + 48u), c.r[s2]);
            ld128(align16(sp0 + 32u), c.r[s1]);
            ld128(align16(sp0 + 16u), c.r[s0]);
            c.budget -= 10;
            RETURN_FRAME(336);
        }
        li(c, v0, 1u);
        st8(reg(c, s5) + 209u, u8(reg(c, v0)));
        c.r[v0].d[0] = ld16(reg(c, s5));
        li(c, v0, reg(c, v0) + 1u);
        st16(reg(c, s5), u16(reg(c, v0)));
        c.budget -= 5;
    }
    c.budget -= 2;
    CALL(fn::get_pads_00135C90, 0x0018ADE0u);
    c.r[a0].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(fn::pad_get_pressed_0013B180, 0x0018ADECu);
    c.budget -= 2;
    c.r[s0].d[0] = c.r[v0].d[0] & 65535ull; CALL(fn::get_pads_00135C90, 0x0018ADF4u);
    c.r[a0].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(fn::pad_get_repeated_0013B120, 0x0018AE00u);
    c.r[s2].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_2));
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[12] = ld32(reg(c, v0) + 5904u);
    c.budget -= 6;
    c.r[s1].d[0] = 0ull; CALL(fn::screen_fade_update_00188AC0, 0x0018AE18u);
    c.r[v1].d[0] = c.r[s2].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[v1].d[0] & 16ull;
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, s1, 0u - 1u);
        YIELD_AT(0x0018AE38u);
    } else {
        c.r[v0].d[0] = c.r[v1].d[0] & 64ull;
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            li(c, s1, 1u);
            c.budget -= 1;
        }
    }
    c.r[a1].d[0] = c.r[s1].d[0];
    c.budget -= 3;
    c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::move_cursor_0018BCE0, 0x0018AE44u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0018AF04; } }
    c.r[v1].d[0] = c.r[s0].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[v1].d[0] & 16384ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = 0ull;  if (t) { goto L_0018B620; } }
    c.r[v0].d[0] = c.r[v1].d[0] & 8192ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a2].sd[0] = sx(0x003E0000u);
        li(c, a1, sp0 + 144u);
        li(c, a2, reg(c, a2) - 496u);
        li(c, a0, 8u);
        c.budget -= 4;
        { bool again;
        do {
            c.r[v1].sd[0] = i16(ld16(reg(c, a2)));
            li(c, a0, reg(c, a0) - 1u);
            c.r[v0].sd[0] = i16(ld16(reg(c, a2) + 2u));
            st16(reg(c, a1), u16(reg(c, v1)));
            st16(reg(c, a1) + 2u, u16(reg(c, v0)));
            li(c, a2, reg(c, a2) + 4u);
            c.budget -= 8;
            again = c.r[a0].sd[0] > 0; li(c, a1, reg(c, a1) + 4u);
            if (again) { YIELD_AT(0x0018AE78u); }
        } while (again); }
        li(c, v0, ld32(reg(c, s5) + pantalla_modo_fundido::contexto_menu));
        li(c, a0, ld32(reg(c, v0) + 1268u));
        c.budget -= 4;
        if (c.r[a0].d[0] != 0ull) {
            c.r[a1].d[0] = ld16(sp0 + 148u);
            li(c, a2, 127u);
            c.budget -= 4;
            li(c, a3, 64u); CALL(fn::sound_bank_play_001CC8C0, 0x0018AEB8u);
        }
        li(c, v0, 2u);
        c.r[s0].d[0] = 1ull;
        st32(reg(c, s5) + 180u, reg(c, v0));
        c.budget -= 3;
    }
L_0018AEC4:;
    c.budget -= 2;
    if (c.r[s0].d[0] != 0ull) {
        li(c, v0, 1u);
        st32(reg(c, s5) + 176u, reg(c, v0));
        li(c, v1, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v0, reg(c, v0) + 24872u);
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, ld32(reg(c, v0)));
        c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 11;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s4].d[0] = 0ull;
            if (t) {
                c.r[v0].sd[0] = sx(0x00460000u);
                c.r[s3].d[0] = c.r[s5].d[0];
                c.f[20] = ld32(reg(c, v0) + 24968u);
                li(c, s2, sp0 + 292u);
                li(c, s1, sp0 + 276u);
                li(c, s0, sp0 + 296u);
                li(c, s6, sp0 + 280u);
                c.budget -= 7;
                { bool again;
                do {
                    li(c, v0, ld32(reg(c, s3) + 64u));
                    li(c, a2, 1u);
                    li(c, a0, sp0 + 288u);
                    c.r[a1].d[0] = c.r[s4].d[0];
                    li(c, v0, ld32(reg(c, v0) + 64u));
                    c.budget -= 7;
                    st8(reg(c, v0) + 76u, u8(reg(c, a2))); CALL(fn::menu_get_item_position_from_tables_0018C2E0, 0x0018B6E0u);
                    li(c, a0, sp0 + 272u);
                    c.r[a1].d[0] = c.r[s4].d[0];
                    c.budget -= 4;
                    li(c, a2, 2u); CALL(fn::menu_get_item_position_from_tables_0018C2E0, 0x0018B6F0u);
                    li(c, a0, ld32(reg(c, s3) + 80u));
                    c.f[12] = ld32(sp0 + 288u);
                    li(c, t9, ld32(reg(c, a0)));
                    li(c, t9, ld32(reg(c, t9) + 16u));
                    c.budget -= 6;
                    c.f[13] = ld32(reg(c, s2)); VCALL(0x0018B708u);
                    li(c, a0, ld32(reg(c, s3) + 80u));
                    li(c, t9, ld32(reg(c, a0)));
                    li(c, t9, ld32(reg(c, t9) + 28u));
                    c.budget -= 5;
                    li(c, a1, 1u); VCALL(0x0018B71Cu);
                    li(c, a0, ld32(reg(c, s3) + 80u));
                    c.r[v0].sd[0] = sx(f32(35.0f));
                    c.f[13] = ld32(reg(c, s1));
                    c.f[14] = reg(c, v0);
                    li(c, t9, ld32(reg(c, a0)));
                    li(c, t9, ld32(reg(c, t9) + 40u));
                    c.budget -= 8;
                    c.f[12] = ld32(sp0 + 272u); VCALL(0x0018B73Cu);
                    li(c, a0, ld32(reg(c, s3) + 96u));
                    c.r[v0].sd[0] = sx(f32(100.0f));
                    c.f[13] = reg(c, v0);
                    li(c, t9, ld32(reg(c, a0)));
                    li(c, t9, ld32(reg(c, t9) + 16u));
                    c.budget -= 7;
                    c.f[12] = ld32(reg(c, s0)); VCALL(0x0018B758u);
                    li(c, a0, ld32(reg(c, s3) + 96u));
                    li(c, t9, ld32(reg(c, a0)));
                    li(c, t9, ld32(reg(c, t9) + 28u));
                    c.budget -= 5;
                    li(c, a1, 1u); VCALL(0x0018B76Cu);
                    li(c, a0, ld32(reg(c, s3) + 96u));
                    c.r[v0].sd[0] = sx(f32(35.0f));
                    c.f[13] = 0u;
                    c.f[14] = reg(c, v0);
                    li(c, t9, ld32(reg(c, a0)));
                    li(c, t9, ld32(reg(c, t9) + 40u));
                    c.budget -= 8;
                    c.f[12] = ld32(reg(c, s6)); VCALL(0x0018B78Cu);
                    li(c, s4, reg(c, s4) + 1u);
                    c.r[v0].sd[0] = sx(0x00460000u);
                    c.f[0] = reg(c, s4);
                    c.r[v1].sd[0] = sx(f32(1.0f));
                    li(c, v0, reg(c, v0) + 24872u);
                    c.f[0] = fp::cvt_s_w(c.f[0]);
                    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]);
                    st32(reg(c, s3) + 112u, c.f[0]);
                    st32(reg(c, s3) + 128u, reg(c, v1));
                    li(c, v1, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
                    li(c, v1, reg(c, v1) << 2);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, v0, ld32(reg(c, v0)));
                    c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 16;
                    again = c.r[v0].d[0] != 0ull; li(c, s3, reg(c, s3) + 4u);
                    if (again) { YIELD_AT(0x0018B6C4u); }
                } while (again); }
                c.budget -= 2;
                st32(reg(c, s5) + 144u, 0u);
                YIELD_AT(0x0018AEFCu);
            } else {
                st32(reg(c, s5) + 144u, 0u);
                c.budget -= 1;
            }
        }
        li(c, v0, 100u);
        st16(reg(c, s5), u16(reg(c, v0)));
        c.budget -= 2;
    }
L_0018AF04:;
    li(c, v0, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
    c.r[a1].sd[0] = sx(0x00460000u);
    li(c, a1, reg(c, a1) + 24872u);
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, a1) + reg(c, v0));
    li(c, v0, ld32(reg(c, v0)));
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 9;
    { const bool t = c.r[at].d[0] == 0ull; c.r[a3].d[0] = 0ull;  if (t) { goto L_0018B348; } }
    c.r[t1].sd[0] = sx(0x3C230000u);
    c.r[a2].d[0] = c.r[s5].d[0];
    c.r[t2].d[0] = c.r[t1].d[0] | 55050ull;  // = 0.01f
    li(c, a0, sp0 + 228u);
    c.r[t1].sd[0] = sx(0x3E990000u);
    li(c, v1, sp0 + 232u);
    c.r[t1].d[0] = c.r[t1].d[0] | 39322ull;  // = 0.3f
    li(c, v0, sp0 + 236u);
    c.f[1] = reg(c, t1);
    c.r[t0].sd[0] = sx(0x00510000u);
    c.f[4] = reg(c, t2);
    c.r[t3].sd[0] = sx(f32(1.0f));
    c.r[t1].sd[0] = sx(f32(256.0f));
    c.f[2] = 0u;
    c.f[5] = reg(c, t1);
    c.budget -= 15;
    { bool again;
    do {
        c.f[0] = ld32(reg(c, a2) + 160u);
        li(c, t1, ld32(reg(c, a2) + 64u));
        c.f[0] = fp::ee::add(c.fcr31, c.f[5], c.f[0]);
        st32(reg(c, t1) + 16u, c.f[0]);
        li(c, t1, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
        li(c, t1, reg(c, t1) << 2);
        li(c, t1, reg(c, a1) + reg(c, t1));
        li(c, t1, ld32(reg(c, t1)));
        c.r[at].d[0] = 0ll < c.r[t1].sd[0] ? 1ull : 0ull;
        c.budget -= 11;
        { const bool t = c.r[at].d[0] == 0ull; c.r[t4].d[0] = 0ull;
            if (!t) {
                c.r[t2].d[0] = c.r[s5].d[0];
                c.budget -= 2;
                { bool again;
                do {
                    li(c, t1, ld32(reg(c, s5) + pantalla_modo_fundido::indice_cursor));
                    c.budget -= 3;
                    if (c.r[t4].d[0] == c.r[t1].d[0]) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; st32(reg(c, t2) + 184u, reg(c, t3));  if (t) { goto L_0018AFD0; } }
                    }
                    c.f[0] = ld32(reg(c, t2) + 184u);
                    c.f[3] = ld32(reg(c, t0) + 5904u);
                    c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
                    c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[4], c.f[3]);
                    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
                    c.budget -= 7;
                    { const bool t = !(c.fcr31 & kFpuCondition); st32(reg(c, t2) + 184u, c.f[0]);
                        if (!t) {
                            st32(reg(c, t2) + 184u, c.f[1]);
                            c.budget -= 1;
                        }
                    }
L_0018AFD0:;
                    li(c, t1, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
                    li(c, t4, reg(c, t4) + 1u);
                    li(c, t1, reg(c, t1) << 2);
                    li(c, t1, reg(c, a1) + reg(c, t1));
                    li(c, t1, ld32(reg(c, t1)));
                    c.r[t1].d[0] = c.r[t4].sd[0] < c.r[t1].sd[0] ? 1ull : 0ull;
                    c.budget -= 8;
                    again = c.r[t1].d[0] != 0ull; li(c, t2, reg(c, t2) + 4u);
                    if (again) { YIELD_AT(0x0018AF98u); }
                } while (again); }
            }
        }
        st32(reg(c, v0), reg(c, t3));
        c.f[0] = ld32(reg(c, a2) + 184u);
        li(c, t1, ld32(reg(c, a2) + 64u));
        li(c, a3, reg(c, a3) + 1u);
        st32(sp0 + 224u, c.f[0]);
        st32(reg(c, a0), c.f[0]);
        st32(reg(c, v1), c.f[0]);
        ld128(align16(sp0 + 224u), c.r[t2]);
        st128(align16(reg(c, t1) + 32u), c.r[t2]);
        li(c, t1, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
        li(c, t1, reg(c, t1) << 2);
        li(c, t1, reg(c, a1) + reg(c, t1));
        li(c, t1, ld32(reg(c, t1)));
        c.r[t1].d[0] = c.r[a3].sd[0] < c.r[t1].sd[0] ? 1ull : 0ull;
        c.budget -= 16;
        again = c.r[t1].d[0] != 0ull; li(c, a2, reg(c, a2) + 4u);
        if (again) { YIELD_AT(0x0018AF64u); }
    } while (again); }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0];
    c.budget -= 1;
    c.budget -= 2;
    CALL(fn::update_flags_0018BAE0, 0x0018B354u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::menu_update_textures_and_slide_step_0018BEE0, 0x0018B35Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 128u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 112u), c.r[s6]);
    ld128(align16(sp0 + 96u), c.r[s5]);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 10;
    RETURN_FRAME(336);
L_0018B0BC:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[12] = ld32(reg(c, v0) + 5904u);
    c.budget -= 4;
    li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_1)); CALL(fn::screen_fade_update_00188AC0, 0x0018B0CCu);
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_1)); CALL(fn::screen_fade_is_done_00188A10, 0x0018B0D4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0018B348; } }
    c.r[v0].d[0] = ld16(reg(c, s5));
    li(c, v0, reg(c, v0) + 1u);
    st16(reg(c, s5), u16(reg(c, v0)));
    c.budget -= 3;
L_0018B0E8:;
    li(c, v0, ld32(reg(c, s5) + pantalla_modo_fundido::contexto_menu));
    li(c, v1, 1u);
    c.budget -= 4;
    st8(reg(c, v0) + 1364u, u8(reg(c, v1))); CALL(fn::get_game_001363C0, 0x0018B0F8u);
    li(c, a1, ld32(reg(c, v0) + juego::camara_principal));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + camara::gestor_tareas);
        c.budget -= 1;
    }
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[12] = ld32(reg(c, v0) + 21712u);
    c.budget -= 4;
    li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_1)); CALL(fn::object_reset_rows_update_float_diffs_b_00188E40, 0x0018B118u);
    c.r[v0].d[0] = ld16(reg(c, s5));
    li(c, v0, reg(c, v0) + 1u);
    st16(reg(c, s5), u16(reg(c, v0)));
    c.budget -= 3;
L_0018B124:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.r[v1].sd[0] = sx(0x3EAA0000u);
    c.f[0] = ld32(reg(c, v0) + 5904u);
    c.r[v1].d[0] = c.r[v1].d[0] | 43691ull;  // = 0.33333334f
    c.f[1] = reg(c, v1);
    li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_1));
    c.budget -= 8;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(fn::screen_fade_update_00188AC0, 0x0018B144u);
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_1)); CALL(fn::screen_fade_is_done_00188A10, 0x0018B14Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0018B348; } }
    li(c, v0, 10u);
    c.budget -= 3;
    st16(reg(c, s5), u16(reg(c, v0)));
    c.r[a0].d[0] = c.r[s5].d[0];
    c.budget -= 1;
    c.budget -= 2;
    CALL(fn::update_flags_0018BAE0, 0x0018B354u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::menu_update_textures_and_slide_step_0018BEE0, 0x0018B35Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 128u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 112u), c.r[s6]);
    ld128(align16(sp0 + 96u), c.r[s5]);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 10;
    RETURN_FRAME(336);
L_0018B160:;
    li(c, v0, ld32(reg(c, s5) + 144u));
    li(c, v1, 1u);
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != c.r[v1].d[0]; c.r[s3].d[0] = 1ull;
        if (t) {
            c.r[v0].sd[0] = sx(0x00510000u);
            c.r[v1].sd[0] = sx(0x3EAA0000u);
            c.f[0] = ld32(reg(c, v0) + 5904u);
            c.r[v1].d[0] = c.r[v1].d[0] | 43691ull;  // = 0.33333334f
            c.f[1] = reg(c, v1);
            li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_1));
            c.budget -= 8;
            c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(fn::screen_fade_update_00188AC0, 0x0018B82Cu);
            c.budget -= 2;
            li(c, v1, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
            YIELD_AT(0x0018B174u);
        } else {
            li(c, v1, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
            c.budget -= 1;
        }
    }
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, v0, reg(c, v0) + 24872u);
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v0, ld32(reg(c, v0)));
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 8;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;  if (t) { goto L_0018B1F0; } }
    c.r[v0].sd[0] = sx(0x00460000u);
    c.r[s1].d[0] = c.r[s5].d[0];
    c.f[20] = ld32(reg(c, v0) + 21960u);
    c.budget -= 3;
L_0018B1A0:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[2] = ld32(reg(c, s1) + 112u);
    c.f[1] = ld32(reg(c, v0) + 5904u);
    c.f[0] = 0u;
    c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 9;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(reg(c, s1) + 112u, c.f[1]);  if (t) { goto L_0018B834; } }
    c.r[s3].d[0] = 0ull;
    c.budget -= 1;
L_0018B1C8:;
    li(c, v1, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, s2, reg(c, s2) + 1u);
    li(c, v0, reg(c, v0) + 24872u);
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v0, ld32(reg(c, v0)));
    c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 10;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);  if (t) { YIELD_AT(0x0018B1A0u); goto L_0018B1A0; } }
L_0018B1F0:;
    c.budget -= 2;
    { const bool t = c.r[s3].d[0] == 0ull;  if (t) { goto L_0018B348; } }
    li(c, v1, ld32(reg(c, s5) + 144u));
    li(c, v0, 1u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, v0, 30u);
        c.budget -= 3;
        st16(reg(c, s5), u16(reg(c, v0)));
        c.r[a0].d[0] = c.r[s5].d[0];
        c.budget -= 1;
        c.budget -= 2;
        CALL(fn::update_flags_0018BAE0, 0x0018B354u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::menu_update_textures_and_slide_step_0018BEE0, 0x0018B35Cu);
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 128u);
        c.f[20] = ld32(sp0);
        ld128(align16(sp0 + 112u), c.r[s6]);
        ld128(align16(sp0 + 96u), c.r[s5]);
        ld128(align16(sp0 + 80u), c.r[s4]);
        ld128(align16(sp0 + 64u), c.r[s3]);
        ld128(align16(sp0 + 48u), c.r[s2]);
        ld128(align16(sp0 + 32u), c.r[s1]);
        ld128(align16(sp0 + 16u), c.r[s0]);
        c.budget -= 10;
        RETURN_FRAME(336);
    }
    li(c, v0, 20u);
    c.budget -= 3;
    st16(reg(c, s5), u16(reg(c, v0)));
    c.r[a0].d[0] = c.r[s5].d[0];
    c.budget -= 1;
    c.budget -= 2;
    CALL(fn::update_flags_0018BAE0, 0x0018B354u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::menu_update_textures_and_slide_step_0018BEE0, 0x0018B35Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 128u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 112u), c.r[s6]);
    ld128(align16(sp0 + 96u), c.r[s5]);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 10;
    RETURN_FRAME(336);
L_0018B2BC:;
    li(c, v1, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, v0, reg(c, v0) + 24872u);
    c.r[s3].d[0] = 1ull;
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v0, ld32(reg(c, v0)));
    c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 10;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = 0ull;  if (t) { goto L_0018B9F0; } }
L_0018B2E4:;
    c.budget -= 2;
    if (c.r[s3].d[0] != 0ull) {
        li(c, v0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_1));
        li(c, a0, ld32(reg(c, v0) + 76u));
        li(c, t9, ld32(reg(c, a0) + 16u));
        li(c, t9, ld32(reg(c, t9) + 24u));
        c.budget -= 6;
        VCALL(0x0018B304u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_2));
            li(c, a0, ld32(reg(c, v0) + 76u));
            li(c, t9, ld32(reg(c, a0) + 16u));
            li(c, t9, ld32(reg(c, t9) + 24u));
            c.budget -= 6;
            VCALL(0x0018B324u);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::release_slots_0018C0C0, 0x0018B334u);
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::call_136980_if_set_then_136cf0_00136940, 0x0018B33Cu);
                c.r[v0].d[0] = ld16(reg(c, s5));
                li(c, v0, reg(c, v0) + 1u);
                st16(reg(c, s5), u16(reg(c, v0)));
                c.budget -= 3;
            }
        }
    }
L_0018B348:;
    c.r[a0].d[0] = c.r[s5].d[0];
    c.budget -= 1;
    c.budget -= 2;
    CALL(fn::update_flags_0018BAE0, 0x0018B354u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::menu_update_textures_and_slide_step_0018BEE0, 0x0018B35Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 128u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 112u), c.r[s6]);
    ld128(align16(sp0 + 96u), c.r[s5]);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 10;
    RETURN_FRAME(336);
L_0018B620:;
    c.r[a2].sd[0] = sx(0x003E0000u);
    li(c, a1, sp0 + 176u);
    li(c, a2, reg(c, a2) - 496u);
    li(c, a0, 8u);
    c.budget -= 4;
    { bool again;
    do {
        c.r[v1].sd[0] = i16(ld16(reg(c, a2)));
        li(c, a0, reg(c, a0) - 1u);
        c.r[v0].sd[0] = i16(ld16(reg(c, a2) + 2u));
        st16(reg(c, a1), u16(reg(c, v1)));
        st16(reg(c, a1) + 2u, u16(reg(c, v0)));
        li(c, a2, reg(c, a2) + 4u);
        c.budget -= 8;
        again = c.r[a0].sd[0] > 0; li(c, a1, reg(c, a1) + 4u);
        if (again) { YIELD_AT(0x0018B630u); }
    } while (again); }
    li(c, v0, ld32(reg(c, s5) + pantalla_modo_fundido::contexto_menu));
    li(c, a0, ld32(reg(c, v0) + 1268u));
    c.budget -= 4;
    if (c.r[a0].d[0] != 0ull) {
        c.r[a1].d[0] = ld16(sp0 + 192u);
        li(c, a2, 127u);
        c.budget -= 4;
        li(c, a3, 64u); CALL(fn::sound_bank_play_001CC8C0, 0x0018B670u);
    }
    li(c, v0, 1u);
    c.r[s0].d[0] = 1ull;
    c.budget -= 4;
    st32(reg(c, s5) + 180u, reg(c, v0)); CALL(fn::get_game_001363C0, 0x0018B680u);
    li(c, a1, ld32(reg(c, v0) + juego::camara_principal));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + camara::gestor_tareas);
        c.budget -= 1;
    }
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[12] = ld32(reg(c, v0) + 21712u);
    c.budget -= 4;
    li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_1)); CALL(fn::object_reset_rows_update_float_diffs_b_00188E40, 0x0018B6A0u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x0018AEC4u); goto L_0018AEC4; } }
L_0018B7D4:;
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x0018B7DCu);
    li(c, a1, ld32(reg(c, v0) + juego::camara_principal));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + camara::gestor_tareas);
        c.budget -= 1;
    }
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[12] = ld32(reg(c, v0) + 21712u);
    c.budget -= 4;
    li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_1)); CALL(fn::object_reset_rows_update_float_diffs_and_notify_00188CB0, 0x0018B7FCu);
    c.r[v0].d[0] = ld16(reg(c, s5));
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s5), u16(reg(c, v0)));  if (t) { YIELD_AT(0x0018B0BCu); goto L_0018B0BC; } }
L_0018B834:;
    li(c, a0, ld32(reg(c, s1) + 80u));
    c.r[v0].sd[0] = sx(0x00510000u);
    li(c, t9, ld32(reg(c, a0)));
    li(c, t9, ld32(reg(c, t9) + 20u));
    c.budget -= 6;
    c.f[12] = ld32(reg(c, v0) + 5904u); VCALL(0x0018B84Cu);
    li(c, a0, ld32(reg(c, s1) + 96u));
    c.r[v0].sd[0] = sx(0x00510000u);
    li(c, t9, ld32(reg(c, a0)));
    li(c, t9, ld32(reg(c, t9) + 20u));
    c.budget -= 6;
    c.f[12] = ld32(reg(c, v0) + 5904u); VCALL(0x0018B864u);
    li(c, v1, ld32(reg(c, s5) + 144u));
    li(c, v0, 1u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].sd[0] = sx(0x00510000u);
        c.r[v1].sd[0] = sx(0x3D4C0000u);
        c.f[2] = ld32(reg(c, s1) + 128u);
        c.r[a0].d[0] = c.r[v1].d[0] | 52429ull;  // = 0.05f
        c.f[3] = ld32(reg(c, v0) + 5904u);
        c.r[v1].sd[0] = sx(f32(1.0f));
        c.f[1] = 0u;
        c.f[4] = reg(c, a0);
        c.f[0] = reg(c, v1);
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
        c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[3]);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 15;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(reg(c, s1) + 128u, c.f[1]);
            if (!t) {
                c.budget -= 2;
                st32(reg(c, s1) + 128u, c.f[0]);
            }
        }
    } else {
        c.r[v0].sd[0] = sx(0x3C230000u);
        c.r[v1].d[0] = c.r[v0].d[0] | 55051ull;  // = 0.010000001f
        c.r[v0].sd[0] = sx(0x00510000u);
        c.f[1] = ld32(reg(c, s1) + 128u);
        c.f[2] = ld32(reg(c, v0) + 5904u);
        c.f[0] = 0u;
        c.f[3] = reg(c, v1);
        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.f[1] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[2]);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 12;
        { const bool t = !(c.fcr31 & kFpuCondition); st32(reg(c, s1) + 128u, c.f[1]);
            if (!t) {
                st32(reg(c, s1) + 128u, c.f[0]);
                c.budget -= 2;
            }
        }
    }
    li(c, a0, ld32(reg(c, s1) + 80u));
    li(c, t9, ld32(reg(c, a0)));
    li(c, t9, ld32(reg(c, t9) + 96u));
    c.budget -= 5;
    li(c, s0, ld32(reg(c, s1) + 64u)); VCALL(0x0018B904u);
    c.f[1] = ld32(reg(c, s1) + 160u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, s0) + 16u, c.f[0]);
    li(c, a0, ld32(reg(c, s1) + 80u));
    li(c, t9, ld32(reg(c, a0)));
    li(c, t9, ld32(reg(c, t9) + 100u));
    c.budget -= 8;
    VCALL(0x0018B924u);
    c.f[1] = ld32(reg(c, s1) + 160u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, s0) + 20u, c.f[0]);
    li(c, a0, ld32(reg(c, s1) + 96u));
    li(c, t9, ld32(reg(c, a0)));
    li(c, t9, ld32(reg(c, t9) + 96u));
    c.budget -= 8;
    VCALL(0x0018B944u);
    c.r[v0].sd[0] = sx(f32(100.0f));
    c.f[1] = reg(c, v0);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
    st32(reg(c, s0) + 24u, c.f[0]);
    li(c, a0, ld32(reg(c, s1) + 96u));
    li(c, t9, ld32(reg(c, a0)));
    li(c, t9, ld32(reg(c, t9) + 100u));
    c.budget -= 11;
    VCALL(0x0018B970u);
    c.r[v0].sd[0] = sx(f32(100.0f));
    li(c, a0, reg(c, s0) + 32u);
    c.f[1] = reg(c, v0);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    st32(reg(c, s0) + 48u, c.f[0]);
    c.budget -= 9;
    c.f[12] = ld32(reg(c, s1) + 128u); CALL(fn::set_float_at_12_0015F010, 0x0018B994u);
    li(c, a0, ld32(reg(c, s1) + 96u));
    li(c, t9, ld32(reg(c, a0)));
    li(c, t9, ld32(reg(c, t9) + 136u));
    c.budget -= 5;
    VCALL(0x0018B9A8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { YIELD_AT(0x0018B1C8u); goto L_0018B1C8; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[s3].d[0] = 0ull;  if (t) { YIELD_AT(0x0018B1C8u); goto L_0018B1C8; } }
L_0018B9B8:;
    li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_1));
    li(c, t9, ld32(reg(c, a0) + 388u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 5;
    VCALL(0x0018B9CCu);
    li(c, a0, ld32(reg(c, s5) + pantalla_modo_fundido::hijo_ventana_2));
    li(c, t9, ld32(reg(c, a0) + 388u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 5;
    VCALL(0x0018B9E0u);
    c.r[v0].d[0] = ld16(reg(c, s5));
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 4;
    st16(reg(c, s5), u16(reg(c, v0)));
    YIELD_AT(0x0018B348u);
    c.r[a0].d[0] = c.r[s5].d[0];
    c.budget -= 1;
    c.budget -= 2;
    CALL(fn::update_flags_0018BAE0, 0x0018B354u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::menu_update_textures_and_slide_step_0018BEE0, 0x0018B35Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 128u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 112u), c.r[s6]);
    ld128(align16(sp0 + 96u), c.r[s5]);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 10;
    RETURN_FRAME(336);
L_0018B9F0:;
    c.r[s1].d[0] = c.r[s5].d[0];
    c.budget -= 1;
L_0018B9F4:;
    li(c, s0, ld32(reg(c, s1) + 64u));
    li(c, v0, ld32(reg(c, s0) + 8u));
    li(c, a0, ld32(reg(c, v0) + 12u));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 7;
    VCALL(0x0018BA10u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0018BA58; } }
    c.r[v0].d[0] = 0ull;
    c.budget -= 2;
L_0018BA20:;
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[s3].d[0] = 0ull;  if (t) { YIELD_AT(0x0018B2E4u); goto L_0018B2E4; } }
    }
    li(c, v1, ld32(reg(c, s5) + pantalla_modo_fundido::lista_activa));
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, v0, reg(c, v0) + 24872u);
    li(c, s2, reg(c, s2) + 1u);
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v0, ld32(reg(c, v0)));
    c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 10;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);  if (t) { YIELD_AT(0x0018B9F4u); goto L_0018B9F4; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x0018B2E4u); goto L_0018B2E4; } }
L_0018BA58:;
    li(c, v0, ld32(reg(c, s0) + 56u));
    li(c, a0, ld32(reg(c, v0) + 12u));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 6;
    VCALL(0x0018BA70u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull;  if (t) { YIELD_AT(0x0018BA20u); goto L_0018BA20; } }
    }
    li(c, a0, ld32(reg(c, s0) + 64u));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 5;
    VCALL(0x0018BA94u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull;  if (t) { YIELD_AT(0x0018BA20u); goto L_0018BA20; } }
    }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = 1ull;  if (t) { YIELD_AT(0x0018BA20u); goto L_0018BA20; } }
}

// FUN_0018BEE0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14CC60, 18CA30, 3B1CC0, 3B2110. Evidencia: traduccion. Confianza: baja.
bool menu_update_textures_and_slide_step_0018BEE0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64(sp0 + 48u, c.r[ra].d[0]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[v1].d[0] = ld8(reg(c, a0) + pantalla_modo_fundido::bandera_deslizando);
    c.budget -= 8;
    { const bool t = c.r[v1].d[0] == 0ull; c.r[s2].d[0] = c.r[a0].d[0];
        if (!t) {
            li(c, a0, ld32(reg(c, s2) + pantalla_modo_fundido::lista_activa));
            c.r[v1].sd[0] = sx(0x00460000u);
            li(c, v1, reg(c, v1) + 24872u);
            li(c, a0, reg(c, a0) << 2);
            li(c, v1, reg(c, v1) + reg(c, a0));
            li(c, v1, ld32(reg(c, v1)));
            c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
            c.budget -= 9;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s1].d[0] = 0ull;
                if (!t) {
                    c.r[s0].d[0] = c.r[s2].d[0];
                    c.budget -= 1;
                    { bool again;
                    do {
                        li(c, v0, ld32(reg(c, s2) + pantalla_modo_fundido::indice_cursor));
                        c.budget -= 3;
                        if (c.r[v0].d[0] == c.r[s1].d[0]) {
                            li(c, v0, ld32(reg(c, s0) + 64u));
                            li(c, a0, ld32(reg(c, v0) + 64u));
                            c.budget -= 4;
                            li(c, a1, 1u); CALL(fn::set_falling_sprites_emitter_enabled_003B2110, 0x0018BF44u);
                            li(c, a0, ld32(reg(c, s0) + 64u));
                            c.r[v0].sd[0] = sx(0x00460000u);
                            li(c, a2, 1u);
                            li(c, v0, reg(c, v0) + 24800u);
                            c.r[a3].d[0] = c.r[a2].d[0];
                            st32(reg(c, a0) + 68u, 0u);
                            li(c, a1, ld32(reg(c, a0)));
                            li(c, t0, ld32(reg(c, a0) + 72u));
                            li(c, v1, ld32(reg(c, a0) + 68u));
                            li(c, t1, ld32(reg(c, a1) + 8u));
                            li(c, a0, ld32(reg(c, a0) + 4u));
                            li(c, a1, reg(c, t0) << 1);
                            li(c, a1, reg(c, a1) + reg(c, t0));
                            li(c, v1, reg(c, v1) + reg(c, a1));
                            li(c, v1, reg(c, v1) << 2);
                            li(c, v0, reg(c, v0) + reg(c, v1));
                            li(c, a1, ld32(reg(c, v0)));
                            li(c, v1, ld32(reg(c, t1) + 20u));
                            li(c, a1, reg(c, a1) << 2);
                            li(c, v0, ld32(reg(c, t1) + 24u));
                            li(c, v1, reg(c, v1) + reg(c, a1));
                            li(c, v1, ld32(reg(c, v1)));
                            c.budget -= 24;
                            li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::texture_set_image_and_palette_data_0014CC60, 0x0018BFA4u);
                            c.budget -= 2;
                            { const bool t = 0ull == 0ull;  if (t) { goto L_0018C020; } }
                        }
                        li(c, v0, ld32(reg(c, s0) + 64u));
                        li(c, a0, ld32(reg(c, v0) + 64u));
                        c.budget -= 4;
                        c.r[a1].d[0] = 0ull; CALL(fn::set_falling_sprites_emitter_enabled_003B2110, 0x0018BFC0u);
                        li(c, a0, ld32(reg(c, s0) + 64u));
                        li(c, a2, 1u);
                        c.r[v0].sd[0] = sx(0x00460000u);
                        c.r[a3].d[0] = c.r[a2].d[0];
                        li(c, v0, reg(c, v0) + 24800u);
                        st32(reg(c, a0) + 68u, reg(c, a2));
                        li(c, a1, ld32(reg(c, a0)));
                        li(c, t0, ld32(reg(c, a0) + 72u));
                        li(c, v1, ld32(reg(c, a0) + 68u));
                        li(c, t1, ld32(reg(c, a1) + 8u));
                        li(c, a0, ld32(reg(c, a0) + 4u));
                        li(c, a1, reg(c, t0) << 1);
                        li(c, a1, reg(c, a1) + reg(c, t0));
                        li(c, v1, reg(c, v1) + reg(c, a1));
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        c.budget -= 16;
                        li(c, a1, ld32(reg(c, v0)));
                        li(c, v1, ld32(reg(c, t1) + 20u));
                        li(c, a1, reg(c, a1) << 2);
                        li(c, v0, ld32(reg(c, t1) + 24u));
                        li(c, v1, reg(c, v1) + reg(c, a1));
                        li(c, v1, ld32(reg(c, v1)));
                        c.budget -= 8;
                        li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::texture_set_image_and_palette_data_0014CC60, 0x0018C020u);
L_0018C020:;
                        c.r[v0].d[0] = ld8(reg(c, s2) + 209u);
                        c.budget -= 3;
                        if (c.r[v0].d[0] != 0ull) {
                            li(c, a0, ld32(reg(c, s0) + 64u));
                            c.r[v0].sd[0] = sx(f32(1.0f));
                            c.f[12] = reg(c, v0);
                            ld128(align16(reg(c, a0) + 16u), c.r[v1]);
                            li(c, v0, ld32(reg(c, a0) + 64u));
                            st128(align16(reg(c, v0) + 96u), c.r[v1]);
                            c.f[0] = ld32(reg(c, a0) + 48u);
                            li(c, v0, ld32(reg(c, a0) + 64u));
                            st32(reg(c, v0) + 112u, c.f[0]);
                            c.budget -= 11;
                            li(c, a0, ld32(reg(c, a0) + 64u)); CALL(fn::slide_step_003B1CC0, 0x0018C094u);
                            c.budget -= 2;
                            { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x0018C030u); goto L_0018C030; } }
                        }
                        c.budget -= 1;
L_0018C030:;
                        c.budget -= 2;
                        li(c, a0, ld32(reg(c, s0) + 64u)); CALL(fn::menu_sprites_set_position_and_depth_0018CA30, 0x0018C038u);
                        li(c, a0, ld32(reg(c, s2) + pantalla_modo_fundido::lista_activa));
                        c.budget -= 1;
                        c.r[v1].sd[0] = sx(0x00460000u);
                        li(c, v1, reg(c, v1) + 24872u);
                        li(c, s1, reg(c, s1) + 1u);
                        li(c, a0, reg(c, a0) << 2);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, v1, ld32(reg(c, v1)));
                        c.r[v1].d[0] = c.r[s1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                        c.budget -= 9;
                        again = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
                        if (again) { YIELD_AT(0x0018BF28u); }
                    } while (again); }
                }
            }
            c.budget -= 2;
            c.r[ra].d[0] = ld64(sp0 + 48u);
            ld128(align16(sp0 + 32u), c.r[s2]);
            ld128(align16(sp0 + 16u), c.r[s1]);
            ld128(align16(sp0), c.r[s0]);
            c.budget -= 6;
            RETURN_FRAME(80);
        }
    }
    c.r[ra].d[0] = ld64(sp0 + 48u);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(80);
}

// FUN_0018C2E0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool menu_get_item_position_from_tables_0018C2E0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    c.r[v1].sd[0] = i8(ld8(reg(c, gp) - 29076u));
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.f[5] = ld32(reg(c, gp) - 32488u);
        c.r[v1].sd[0] = sx(f32(256.0f));
        c.f[0] = reg(c, v1);
        c.r[t0].sd[0] = sx(f32(1.0f));
        c.r[t1].sd[0] = sx(0x00510000u);
        c.r[t2].sd[0] = sx(0x00510000u);
        c.f[1] = ld32(reg(c, gp) - 32480u);
        st32(reg(c, t1) + 8556u, reg(c, t0));
        c.r[t1].sd[0] = sx(0x00510000u);
        c.r[t3].sd[0] = sx(0x00510000u);
        st32(reg(c, t1) + 8572u, reg(c, t0));
        c.r[v1].sd[0] = sx(f32(224.0f));
        c.f[2] = fp::ee::sub(c.fcr31, c.f[0], c.f[5]);
        c.r[t1].sd[0] = sx(0x00510000u);
        st32(reg(c, t1) + 8588u, reg(c, t0));
        c.r[t5].sd[0] = sx(0x00510000u);
        c.r[t1].sd[0] = sx(0x00510000u);
        c.r[t9].sd[0] = sx(0x00510000u);
        st32(reg(c, t1) + 8604u, reg(c, t0));
        c.r[t4].sd[0] = sx(0x00510000u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[5]);
        c.r[t1].sd[0] = sx(f32(512.0f));
        c.r[a3].sd[0] = sx(0x00510000u);
        c.r[t8].sd[0] = sx(0x00510000u);
        c.r[t7].sd[0] = sx(0x00510000u);
        c.r[t6].sd[0] = sx(0x00510000u);
        st32(reg(c, t2) + 8536u, c.f[1]);
        c.r[t2].sd[0] = sx(0x00510000u);
        st32(reg(c, t2) + 8568u, c.f[1]);
        c.r[t2].sd[0] = sx(0x00510000u);
        st32(reg(c, t2) + 8576u, c.f[2]);
        st32(reg(c, t9) + 8544u, c.f[0]);
        c.r[t2].sd[0] = sx(0x00510000u);
        st32(reg(c, t4) + 8560u, c.f[0]);
        li(c, t9, 1u);
        c.f[0] = reg(c, t1);
        c.r[t4].sd[0] = sx(0x00510000u);
        st32(reg(c, t3) + 8552u, c.f[1]);
        st8(reg(c, gp) - 29076u, u8(reg(c, t9)));
        st32(reg(c, t2) + 8600u, c.f[1]);
        c.r[t3].sd[0] = sx(0x00510000u);
        c.f[3] = reg(c, v1);
        c.r[t2].sd[0] = sx(0x00510000u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[5]);
        c.r[t1].sd[0] = sx(0x00510000u);
        c.r[v1].sd[0] = sx(0x00510000u);
        st32(reg(c, t1) + 8620u, reg(c, t0));
        st32(reg(c, v1) + 8540u, reg(c, t0));
        c.r[v1].sd[0] = sx(0x00510000u);
        st32(reg(c, t5) + 8528u, c.f[2]);
        c.f[4] = ld32(reg(c, gp) - 32484u);
        c.r[t5].sd[0] = sx(0x00510000u);
        st32(reg(c, t3) + 8584u, c.f[1]);
        st32(reg(c, t2) + 8616u, c.f[1]);
        c.r[t3].sd[0] = sx(0x00510000u);
        st32(reg(c, t4) + 8608u, c.f[0]);
        c.f[0] = c.f[5] ^ fp::kSign;
        st32(reg(c, t6) + 8592u, c.f[0]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[4]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[3], c.f[4]);
        st32(reg(c, a3) + 8532u, c.f[2]);
        st32(reg(c, v1) + 8548u, c.f[2]);
        st32(reg(c, t8) + 8564u, c.f[1]);
        st32(reg(c, t7) + 8580u, c.f[1]);
        st32(reg(c, t5) + 8596u, c.f[0]);
        c.budget -= 67;
        st32(reg(c, t3) + 8612u, c.f[0]);
        YIELD_AT(0x0018C2ECu);
    }
    c.r[v1].sd[0] = i8(ld8(reg(c, gp) - 29072u));
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.r[t2].sd[0] = sx(f32(256.0f));
        c.r[v1].sd[0] = sx(0x00510000u);
        st32(reg(c, v1) + 8624u, reg(c, t2));
        c.r[t3].sd[0] = sx(0x00510000u);
        c.r[t1].sd[0] = sx(f32(128.0f));
        c.r[v1].sd[0] = sx(0x00510000u);
        st32(reg(c, v1) + 8628u, reg(c, t1));
        c.r[t0].sd[0] = sx(f32(100.0f));
        c.r[v1].sd[0] = sx(0x00510000u);
        st32(reg(c, t3) + 8640u, reg(c, t2));
        st32(reg(c, v1) + 8632u, reg(c, t0));
        c.r[t4].sd[0] = sx(0x00510000u);
        c.r[a3].sd[0] = sx(f32(1.0f));
        c.r[v1].sd[0] = sx(0x00510000u);
        st32(reg(c, v1) + 8636u, reg(c, a3));
        c.r[t3].sd[0] = sx(0x00510000u);
        c.r[v1].sd[0] = sx(f32(192.0f));
        st32(reg(c, t4) + 8680u, reg(c, t0));
        st32(reg(c, t3) + 8644u, reg(c, v1));
        c.r[t4].sd[0] = sx(0x00510000u);
        c.r[t3].sd[0] = sx(0x00510000u);
        c.r[t5].sd[0] = sx(f32(320.0f));
        st32(reg(c, t3) + 8648u, reg(c, t0));
        c.r[t3].sd[0] = sx(0x00510000u);
        st32(reg(c, t4) + 8688u, reg(c, t2));
        st32(reg(c, t3) + 8652u, reg(c, a3));
        c.r[t3].sd[0] = sx(0x00510000u);
        st32(reg(c, t3) + 8656u, reg(c, t2));
        c.r[t3].sd[0] = sx(0x00510000u);
        st32(reg(c, t3) + 8660u, reg(c, t2));
        c.r[t3].sd[0] = sx(0x00510000u);
        st32(reg(c, t3) + 8664u, reg(c, t0));
        c.r[t3].sd[0] = sx(0x00510000u);
        st32(reg(c, t3) + 8668u, reg(c, a3));
        c.r[t3].sd[0] = sx(0x00510000u);
        st32(reg(c, t3) + 8672u, reg(c, t2));
        c.r[t3].sd[0] = sx(0x00510000u);
        st32(reg(c, t3) + 8676u, reg(c, t5));
        c.r[t3].sd[0] = sx(0x00510000u);
        st32(reg(c, t3) + 8684u, reg(c, a3));
        c.r[t3].sd[0] = sx(0x00510000u);
        st32(reg(c, t3) + 8692u, reg(c, t1));
        c.r[t1].sd[0] = sx(0x00510000u);
        c.r[t3].sd[0] = sx(0x00510000u);
        st32(reg(c, t1) + 8696u, reg(c, t0));
        c.r[t1].sd[0] = sx(0x00510000u);
        st32(reg(c, t3) + 8700u, reg(c, a3));
        st32(reg(c, t1) + 8704u, reg(c, t2));
        c.r[t1].sd[0] = sx(0x00510000u);
        st32(reg(c, t1) + 8708u, reg(c, v1));
        c.r[v1].sd[0] = sx(0x00510000u);
        st32(reg(c, v1) + 8712u, reg(c, t0));
        c.r[v1].sd[0] = sx(0x00510000u);
        li(c, t0, 1u);
        st32(reg(c, v1) + 8716u, reg(c, a3));
        c.budget -= 57;
        st8(reg(c, gp) - 29072u, u8(reg(c, t0)));
        YIELD_AT(0x0018C2F8u);
    }
    c.r[v1].sd[0] = i8(ld8(reg(c, gp) - 29068u));
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.r[t0].sd[0] = sx(f32(256.0f));
        c.r[v1].sd[0] = sx(0x00510000u);
        st32(reg(c, v1) + 8720u, reg(c, t0));
        c.r[t1].sd[0] = sx(f32(192.0f));
        c.r[a3].sd[0] = sx(0x00510000u);
        c.r[v1].sd[0] = sx(0x00510000u);
        st32(reg(c, a3) + 8724u, reg(c, t1));
        c.r[t2].sd[0] = sx(f32(-16.0f));
        st32(reg(c, v1) + 8728u, 0u);
        c.r[a3].sd[0] = sx(f32(1.0f));
        c.r[v1].sd[0] = sx(0x00510000u);
        c.r[t1].sd[0] = sx(0x00510000u);
        st32(reg(c, v1) + 8732u, reg(c, a3));
        c.r[t3].sd[0] = sx(f32(240.0f));
        c.r[v1].sd[0] = sx(0x00510000u);
        st32(reg(c, v1) + 8736u, reg(c, t0));
        c.r[v1].sd[0] = sx(f32(224.0f));
        st32(reg(c, t1) + 8740u, reg(c, v1));
        c.r[t1].sd[0] = sx(0x00510000u);
        st32(reg(c, t1) + 8744u, reg(c, t2));
        c.r[t1].sd[0] = sx(0x00510000u);
        c.r[t2].sd[0] = sx(0x00510000u);
        st32(reg(c, t1) + 8748u, reg(c, a3));
        c.r[t1].sd[0] = sx(0x00510000u);
        st32(reg(c, t2) + 8756u, reg(c, t3));
        st32(reg(c, t1) + 8752u, reg(c, t0));
        c.r[t2].sd[0] = sx(0x00510000u);
        c.r[t1].sd[0] = sx(0x00510000u);
        st32(reg(c, t2) + 8764u, reg(c, a3));
        st32(reg(c, t1) + 8760u, 0u);
        c.r[t2].sd[0] = sx(0x00510000u);
        c.r[t1].sd[0] = sx(0x00510000u);
        st32(reg(c, t2) + 8772u, reg(c, t0));
        st32(reg(c, t1) + 8768u, reg(c, t0));
        c.r[t2].sd[0] = sx(0x00510000u);
        c.r[t1].sd[0] = sx(0x00510000u);
        st32(reg(c, t2) + 8780u, reg(c, a3));
        st32(reg(c, t1) + 8776u, 0u);
        c.r[t2].sd[0] = sx(0x00510000u);
        c.r[t1].sd[0] = sx(0x00510000u);
        st32(reg(c, t2) + 8788u, reg(c, v1));
        st32(reg(c, t1) + 8784u, reg(c, t0));
        c.r[t2].sd[0] = sx(0x00510000u);
        c.r[t1].sd[0] = sx(0x00510000u);
        st32(reg(c, t2) + 8796u, reg(c, a3));
        st32(reg(c, t1) + 8792u, 0u);
        c.r[t1].sd[0] = sx(0x00510000u);
        st32(reg(c, t1) + 8800u, reg(c, t0));
        c.r[t0].sd[0] = sx(0x00510000u);
        st32(reg(c, t0) + 8804u, reg(c, v1));
        c.r[v1].sd[0] = sx(0x00510000u);
        c.r[t0].sd[0] = sx(0x00510000u);
        st32(reg(c, v1) + 8812u, reg(c, a3));
        li(c, v1, 1u);
        st32(reg(c, t0) + 8808u, 0u);
        c.budget -= 57;
        st8(reg(c, gp) - 29068u, u8(reg(c, v1)));
        YIELD_AT(0x0018C304u);
    }
    c.budget -= 2;
    if (c.r[a2].d[0] != 0ull) {
        li(c, v1, 1u);
        c.budget -= 3;
        if (c.r[a2].d[0] == c.r[v1].d[0]) {
            c.r[v1].sd[0] = sx(0x00510000u);
            st32(reg(c, a0), 0u);
            li(c, a1, reg(c, a1) << 4);
            li(c, v1, reg(c, v1) + 8624u);
            li(c, v1, reg(c, v1) + reg(c, a1));
            st32(reg(c, a0) + 4u, 0u);
            ld128(align16(reg(c, v1)), c.r[v1]);
            c.r[a2].sd[0] = sx(f32(1.0f));
            st32(reg(c, a0) + 8u, 0u);
            st32(reg(c, a0) + 12u, reg(c, a2));
            c.budget -= 12;
            st128(align16(reg(c, a0)), c.r[v1]);
        } else {
            c.r[v1].sd[0] = sx(0x00510000u);
            st32(reg(c, a0), 0u);
            li(c, a1, reg(c, a1) << 4);
            li(c, v1, reg(c, v1) + 8720u);
            li(c, v1, reg(c, v1) + reg(c, a1));
            st32(reg(c, a0) + 4u, 0u);
            ld128(align16(reg(c, v1)), c.r[v1]);
            c.r[a2].sd[0] = sx(f32(1.0f));
            st32(reg(c, a0) + 8u, 0u);
            st32(reg(c, a0) + 12u, reg(c, a2));
            c.budget -= 12;
            st128(align16(reg(c, a0)), c.r[v1]);
        }
    } else {
        c.r[v1].sd[0] = sx(0x00510000u);
        st32(reg(c, a0), 0u);
        li(c, a1, reg(c, a1) << 4);
        li(c, v1, reg(c, v1) + 8528u);
        li(c, v1, reg(c, v1) + reg(c, a1));
        st32(reg(c, a0) + 4u, 0u);
        ld128(align16(reg(c, v1)), c.r[v1]);
        c.r[a2].sd[0] = sx(f32(1.0f));
        st32(reg(c, a0) + 8u, 0u);
        st32(reg(c, a0) + 12u, reg(c, a2));
        st128(align16(reg(c, a0)), c.r[v1]);
        c.budget -= 11;
    }
    c.budget -= 2;
    { const std::uint32_t to = reg(c, ra);  c.pc = to; return true; }
}

// FUN_0018C680: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 14A0B0, 14A380, 14CD50, 14D5C0, 3B2180, 3B2490. Evidencia: traduccion. Confianza: baja.
bool menu_sprites_and_textures_construct_0018C680(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(f32(1.0f));
    st64(sp0 + 32u, c.r[ra].d[0]);
    c.r[v0].sd[0] = sx(f32(160.0f));
    st128(align16(sp0 + 16u), c.r[s1]);
    c.f[1] = reg(c, v1);
    st128(align16(sp0), c.r[s0]);
    st32(reg(c, a0), reg(c, a1));
    c.r[s0].d[0] = c.r[a0].d[0];
    st32(sp0 + 64u, reg(c, v0));
    c.r[a1].sd[0] = sx(0x00460000u);
    c.r[v0].sd[0] = sx(0x00460000u);
    st32(reg(c, a0) + 72u, reg(c, a2));
    c.f[0] = ld32(reg(c, v0) + 21960u);
    st32(reg(c, a0) + 68u, reg(c, a3));
    st32(reg(c, a0) + 60u, 0u);
    li(c, a1, reg(c, a1) + 24848u);
    st32(sp0 + 76u, reg(c, v1));
    st32(sp0 + 48u, reg(c, v1));
    st32(sp0 + 52u, reg(c, v1));
    st32(sp0 + 56u, reg(c, v1));
    li(c, v1, ld32(reg(c, a0) + 72u));
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 60u, 0u);
    ld128(align16(sp0 + 48u), c.r[v0]);
    st32(sp0 + 72u, c.f[0]);
    li(c, v1, reg(c, v1) << 2);
    li(c, a0, 64u);
    li(c, v1, reg(c, a1) + reg(c, v1));
    c.f[0] = ld32(reg(c, v1));
    st32(sp0 + 68u, c.f[0]);
    ld128(align16(sp0 + 64u), c.r[v1]);
    st128(align16(reg(c, s0) + sprites_de_menu::posicion), c.r[v1]);
    c.budget -= 35;
    st128(align16(reg(c, s0) + 32u), c.r[v0]); CALL(fn::operator_new_00100590, 0x0018C70Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::texture_construct_0014D5C0, 0x0018C71Cu);
        }
    }
    st32(reg(c, s0) + 4u, reg(c, s1));
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, a1, ld32(reg(c, s0)));
    li(c, v0, reg(c, v0) + 24800u);
    li(c, t1, ld32(reg(c, s0) + 72u));
    li(c, a3, 0u - 1u);
    li(c, v1, ld32(reg(c, s0) + 68u));
    c.r[t0].d[0] = 0ull;
    li(c, a0, ld32(reg(c, s0) + 4u));
    li(c, t2, ld32(reg(c, a1) + 8u));
    li(c, a2, ld32(reg(c, a1) + 1264u));
    li(c, a1, reg(c, t1) << 1);
    li(c, a1, reg(c, a1) + reg(c, t1));
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, a1, ld32(reg(c, v0)));
    li(c, v1, ld32(reg(c, t2) + 20u));
    li(c, a1, reg(c, a1) << 2);
    li(c, v0, ld32(reg(c, t2) + 24u));
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, ld32(reg(c, v1)));
    c.budget -= 24;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::texture_setup_from_tim_header_0014CD50, 0x0018C77Cu);
    c.budget -= 2;
    li(c, a0, 224u); CALL(fn::operator_new_00100590, 0x0018C784u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (!t) {
            c.r[a0].d[0] = c.r[s1].d[0];
            c.budget -= 3;
            li(c, a1, 1u); CALL(fn::sprite_group_construct_with_list_192_0014A380, 0x0018C798u);
        }
    }
    st32(reg(c, s0) + sprites_de_menu::sprite_primero, reg(c, s1));
    li(c, a0, ld32(reg(c, s0) + sprites_de_menu::sprite_primero));
    c.budget -= 4;
    li(c, a1, 4u); CALL(fn::object_init_arrays_from_count_0014A0B0, 0x0018C7A8u);
    li(c, a2, ld32(reg(c, s0) + 4u));
    c.r[t2].sd[0] = sx(f32(-112.0f));
    li(c, v0, ld32(reg(c, s0) + sprites_de_menu::sprite_primero));
    c.r[t1].sd[0] = sx(f32(-32.0f));
    c.r[t0].sd[0] = sx(f32(32.0f));
    c.r[a3].sd[0] = sx(f32(112.0f));
    c.r[a1].sd[0] = sx(f32(63.0f));
    c.r[v1].sd[0] = sx(f32(223.0f));
    li(c, a0, 64u);
    st32(reg(c, v0) + 184u, reg(c, a2));
    li(c, a2, ld32(reg(c, s0) + sprites_de_menu::sprite_primero));
    li(c, v0, ld32(reg(c, a2) + sprite_vertices_girados::puntero_vertices_base));
    st32(reg(c, v0), reg(c, t2));
    li(c, v0, ld32(reg(c, a2) + sprite_vertices_girados::puntero_vertices_base));
    st32(reg(c, v0) + 4u, reg(c, t1));
    li(c, a2, ld32(reg(c, s0) + sprites_de_menu::sprite_primero));
    li(c, v0, ld32(reg(c, a2) + sprite_vertices_girados::puntero_vertices_base));
    st32(reg(c, v0) + 8u, reg(c, t2));
    li(c, v0, ld32(reg(c, a2) + sprite_vertices_girados::puntero_vertices_base));
    st32(reg(c, v0) + 12u, reg(c, t0));
    li(c, a2, ld32(reg(c, s0) + sprites_de_menu::sprite_primero));
    li(c, v0, ld32(reg(c, a2) + sprite_vertices_girados::puntero_vertices_base));
    st32(reg(c, v0) + 16u, reg(c, a3));
    li(c, v0, ld32(reg(c, a2) + sprite_vertices_girados::puntero_vertices_base));
    st32(reg(c, v0) + 20u, reg(c, t1));
    li(c, a2, ld32(reg(c, s0) + sprites_de_menu::sprite_primero));
    li(c, v0, ld32(reg(c, a2) + sprite_vertices_girados::puntero_vertices_base));
    st32(reg(c, v0) + 24u, reg(c, a3));
    li(c, v0, ld32(reg(c, a2) + sprite_vertices_girados::puntero_vertices_base));
    st32(reg(c, v0) + 28u, reg(c, t0));
    li(c, v0, ld32(reg(c, s0) + sprites_de_menu::sprite_primero));
    li(c, v0, ld32(reg(c, v0) + 188u));
    st32(reg(c, v0), 0u);
    li(c, v0, ld32(reg(c, s0) + sprites_de_menu::sprite_primero));
    li(c, v0, ld32(reg(c, v0) + 188u));
    st32(reg(c, v0) + 4u, 0u);
    li(c, v0, ld32(reg(c, s0) + sprites_de_menu::sprite_primero));
    li(c, v0, ld32(reg(c, v0) + 188u));
    st32(reg(c, v0) + 8u, 0u);
    li(c, v0, ld32(reg(c, s0) + sprites_de_menu::sprite_primero));
    li(c, v0, ld32(reg(c, v0) + 188u));
    st32(reg(c, v0) + 12u, reg(c, a1));
    li(c, v0, ld32(reg(c, s0) + sprites_de_menu::sprite_primero));
    li(c, v0, ld32(reg(c, v0) + 188u));
    st32(reg(c, v0) + 16u, reg(c, v1));
    li(c, v0, ld32(reg(c, s0) + sprites_de_menu::sprite_primero));
    li(c, v0, ld32(reg(c, v0) + 188u));
    st32(reg(c, v0) + 20u, 0u);
    li(c, v0, ld32(reg(c, s0) + sprites_de_menu::sprite_primero));
    li(c, v0, ld32(reg(c, v0) + 188u));
    st32(reg(c, v0) + 24u, reg(c, v1));
    li(c, v0, ld32(reg(c, s0) + sprites_de_menu::sprite_primero));
    li(c, v0, ld32(reg(c, v0) + 188u));
    c.budget -= 55;
    st32(reg(c, v0) + 28u, reg(c, a1)); CALL(fn::operator_new_00100590, 0x0018C884u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::texture_construct_0014D5C0, 0x0018C894u);
        }
    }
    st32(reg(c, s0) + 52u, reg(c, s1));
    li(c, a3, 0u - 1u);
    li(c, v1, ld32(reg(c, s0)));
    c.r[t0].d[0] = 0ull;
    li(c, a0, ld32(reg(c, s0) + 52u));
    li(c, v0, ld32(reg(c, v1) + 8u));
    li(c, a2, ld32(reg(c, v1) + 1264u));
    li(c, v1, ld32(reg(c, v0) + 20u));
    li(c, v0, ld32(reg(c, v0) + 24u));
    li(c, v1, ld32(reg(c, v1) + 436u));
    c.budget -= 12;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::texture_setup_from_tim_header_0014CD50, 0x0018C8C4u);
    c.budget -= 2;
    li(c, a0, 224u); CALL(fn::operator_new_00100590, 0x0018C8CCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (!t) {
            c.r[a0].d[0] = c.r[s1].d[0];
            c.budget -= 3;
            li(c, a1, 1u); CALL(fn::sprite_group_construct_with_list_192_0014A380, 0x0018C8E0u);
        }
    }
    st32(reg(c, s0) + sprites_de_menu::sprite_segundo, reg(c, s1));
    li(c, a0, ld32(reg(c, s0) + sprites_de_menu::sprite_segundo));
    c.budget -= 4;
    li(c, a1, 4u); CALL(fn::object_init_arrays_from_count_0014A0B0, 0x0018C8F0u);
    li(c, a2, ld32(reg(c, s0) + 52u));
    c.r[t2].sd[0] = sx(f32(-112.0f));
    li(c, v0, ld32(reg(c, s0) + sprites_de_menu::sprite_segundo));
    c.r[t1].sd[0] = sx(f32(-32.0f));
    c.r[t0].sd[0] = sx(f32(32.0f));
    c.r[a3].sd[0] = sx(f32(112.0f));
    c.r[a1].sd[0] = sx(f32(63.0f));
    c.r[v1].sd[0] = sx(f32(223.0f));
    li(c, a0, 128u);
    st32(reg(c, v0) + 184u, reg(c, a2));
    li(c, a2, ld32(reg(c, s0) + sprites_de_menu::sprite_segundo));
    li(c, v0, ld32(reg(c, a2) + sprite_vertices_girados::puntero_vertices_base));
    st32(reg(c, v0), reg(c, t2));
    li(c, v0, ld32(reg(c, a2) + sprite_vertices_girados::puntero_vertices_base));
    st32(reg(c, v0) + 4u, reg(c, t1));
    li(c, a2, ld32(reg(c, s0) + sprites_de_menu::sprite_segundo));
    li(c, v0, ld32(reg(c, a2) + sprite_vertices_girados::puntero_vertices_base));
    st32(reg(c, v0) + 8u, reg(c, t2));
    li(c, v0, ld32(reg(c, a2) + sprite_vertices_girados::puntero_vertices_base));
    st32(reg(c, v0) + 12u, reg(c, t0));
    li(c, a2, ld32(reg(c, s0) + sprites_de_menu::sprite_segundo));
    li(c, v0, ld32(reg(c, a2) + sprite_vertices_girados::puntero_vertices_base));
    st32(reg(c, v0) + 16u, reg(c, a3));
    li(c, v0, ld32(reg(c, a2) + sprite_vertices_girados::puntero_vertices_base));
    st32(reg(c, v0) + 20u, reg(c, t1));
    li(c, a2, ld32(reg(c, s0) + sprites_de_menu::sprite_segundo));
    li(c, v0, ld32(reg(c, a2) + sprite_vertices_girados::puntero_vertices_base));
    st32(reg(c, v0) + 24u, reg(c, a3));
    li(c, v0, ld32(reg(c, a2) + sprite_vertices_girados::puntero_vertices_base));
    st32(reg(c, v0) + 28u, reg(c, t0));
    li(c, v0, ld32(reg(c, s0) + sprites_de_menu::sprite_segundo));
    li(c, v0, ld32(reg(c, v0) + 188u));
    st32(reg(c, v0), 0u);
    li(c, v0, ld32(reg(c, s0) + sprites_de_menu::sprite_segundo));
    li(c, v0, ld32(reg(c, v0) + 188u));
    st32(reg(c, v0) + 4u, 0u);
    li(c, v0, ld32(reg(c, s0) + sprites_de_menu::sprite_segundo));
    li(c, v0, ld32(reg(c, v0) + 188u));
    st32(reg(c, v0) + 8u, 0u);
    li(c, v0, ld32(reg(c, s0) + sprites_de_menu::sprite_segundo));
    li(c, v0, ld32(reg(c, v0) + 188u));
    st32(reg(c, v0) + 12u, reg(c, a1));
    li(c, v0, ld32(reg(c, s0) + sprites_de_menu::sprite_segundo));
    li(c, v0, ld32(reg(c, v0) + 188u));
    st32(reg(c, v0) + 16u, reg(c, v1));
    li(c, v0, ld32(reg(c, s0) + sprites_de_menu::sprite_segundo));
    li(c, v0, ld32(reg(c, v0) + 188u));
    st32(reg(c, v0) + 20u, 0u);
    li(c, v0, ld32(reg(c, s0) + sprites_de_menu::sprite_segundo));
    li(c, v0, ld32(reg(c, v0) + 188u));
    st32(reg(c, v0) + 24u, reg(c, v1));
    li(c, v0, ld32(reg(c, s0) + sprites_de_menu::sprite_segundo));
    li(c, v0, ld32(reg(c, v0) + 188u));
    c.budget -= 55;
    st32(reg(c, v0) + 28u, reg(c, a1)); CALL(fn::operator_new_00100590, 0x0018C9CCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::construct_003B2490, 0x0018C9DCu);
        }
    }
    st32(reg(c, s0) + 64u, reg(c, s1));
    c.r[v0].sd[0] = sx(f32(216.0f));
    st32(sp0 + 88u, reg(c, v0));
    li(c, a3, sp0 + 88u);
    c.r[v0].sd[0] = sx(f32(56.0f));
    st32(sp0 + 92u, reg(c, v0));
    li(c, v1, ld32(reg(c, s0)));
    li(c, a0, ld32(reg(c, s0) + 64u));
    li(c, v0, ld32(reg(c, v1) + 8u));
    li(c, a2, ld32(reg(c, v1) + 1264u));
    li(c, v1, ld32(reg(c, v0) + 20u));
    li(c, v0, ld32(reg(c, v0) + 24u));
    li(c, v1, ld32(reg(c, v1) + 416u));
    c.budget -= 15;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::menu_panel_construct_textured_sprites_003B2180, 0x0018CA18u);
    c.r[ra].d[0] = ld64(sp0 + 32u);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 5;
    RETURN_FRAME(96);
}

// FUN_0018CA30: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14C5C0, 14C5F0, 15F010; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_sprites_set_position_and_depth_0018CA30(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 144u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0, c.f[20]);
    li(c, a0, ld32(reg(c, a0) + 8u));
    c.budget -= 10;
    li(c, a1, reg(c, s2) + sprites_de_menu_posicion::posicion); CALL(fn::sprite_set_position_0014C5C0, 0x0018CA58u);
    li(c, a0, ld32(reg(c, s2) + sprites_de_menu_posicion::sprite_primero));
    c.r[a2].d[0] = 0ull;
    ld128(align16(reg(c, s2) + sprites_de_menu_posicion::color_sprites), c.r[a1]);
    c.r[v0].d[0] = ld16(reg(c, a0) + 168u);
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 7;
    { const bool t = c.r[at].d[0] == 0ull; st128(align16(sp0 + 128u), c.r[a1]);
        if (!t) {
            { bool again;
            do {
                li(c, v0, ld32(reg(c, a0) + 164u));
                c.r[v1].d[0] = c.r[a2].d[0] & 65535ull;
                li(c, v1, reg(c, v1) << 4);
                li(c, a2, reg(c, a2) + 1u);
                li(c, v0, reg(c, v0) + reg(c, v1));
                st128(align16(reg(c, v0)), c.r[a1]);
                c.r[v0].d[0] = ld16(reg(c, a0) + 168u);
                c.r[v0].d[0] = c.r[a2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 10;
                again = c.r[v0].d[0] != 0ull;
                if (again) { YIELD_AT(0x0018CA74u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    li(c, v0, ld32(reg(c, s2) + sprites_de_menu_posicion::sprite_primero));
    c.f[0] = ld32(reg(c, s2) + sprites_de_menu_posicion::escala_sprites);
    st32(reg(c, v0) + 176u, c.f[0]);
    li(c, a0, ld32(reg(c, s2) + sprites_de_menu_posicion::sprite_primero));
    li(c, t9, ld32(reg(c, a0) + 8u));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 8;
    VCALL(0x0018CAC0u);
    c.f[1] = ld32(reg(c, s2) + sprites_de_menu_posicion::posicion);
    li(c, v1, ld32(reg(c, s2) + sprites_de_menu_posicion::sprite_segundo));
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[0] = reg(c, v0);
    st32(reg(c, v1) + 32u, c.f[1]);
    c.f[1] = ld32(reg(c, s2) + sprites_de_menu_posicion::posicion + 4u);
    li(c, v0, ld32(reg(c, s2) + sprites_de_menu_posicion::sprite_segundo));
    st32(reg(c, v0) + 36u, c.f[1]);
    c.f[1] = ld32(reg(c, s2) + sprites_de_menu_posicion::posicion + 8u);
    li(c, a0, ld32(reg(c, s2) + sprites_de_menu_posicion::sprite_segundo));
    c.budget -= 13;
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]); CALL(fn::sprite_set_depth_0014C5F0, 0x0018CAF4u);
    li(c, a0, ld32(reg(c, s2) + sprites_de_menu_posicion::sprite_segundo));
    c.r[a2].d[0] = 0ull;
    ld128(align16(reg(c, s2) + sprites_de_menu_posicion::color_sprites), c.r[a1]);
    c.r[v0].d[0] = ld16(reg(c, a0) + 168u);
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 7;
    { const bool t = c.r[at].d[0] == 0ull; st128(align16(sp0 + 112u), c.r[a1]);
        if (!t) {
            { bool again;
            do {
                li(c, v0, ld32(reg(c, a0) + 164u));
                c.r[v1].d[0] = c.r[a2].d[0] & 65535ull;
                li(c, v1, reg(c, v1) << 4);
                li(c, a2, reg(c, a2) + 1u);
                li(c, v0, reg(c, v0) + reg(c, v1));
                st128(align16(reg(c, v0)), c.r[a1]);
                c.r[v0].d[0] = ld16(reg(c, a0) + 168u);
                c.r[v0].d[0] = c.r[a2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 10;
                again = c.r[v0].d[0] != 0ull;
                if (again) { YIELD_AT(0x0018CB10u); }
            } while (again); }
        }
    }
    li(c, s0, ld32(reg(c, s2) + sprites_de_menu_posicion::sprite_segundo));
    c.f[1] = ld32(reg(c, s2) + sprites_de_menu_posicion::color_sprites + 12u);
    c.r[s1].d[0] = 0ull;
    c.f[0] = ld32(reg(c, s2) + 60u);
    c.r[v0].d[0] = ld16(reg(c, s0) + 168u);
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 8;
    { const bool t = c.r[at].d[0] == 0ull; c.f[20] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
        if (!t) {
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s0) + 164u));
                c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
                li(c, v1, reg(c, v1) << 4);
                c.f[12] = c.f[20];
                c.budget -= 6;
                li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::set_float_at_12_0015F010, 0x0018CB70u);
                c.r[v0].d[0] = ld16(reg(c, s0) + 168u);
                li(c, s1, reg(c, s1) + 1u);
                c.r[v0].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull;
                if (again) { YIELD_AT(0x0018CB58u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    li(c, v0, ld32(reg(c, s2) + sprites_de_menu_posicion::sprite_segundo));
    c.f[0] = ld32(reg(c, s2) + sprites_de_menu_posicion::escala_sprites);
    st32(reg(c, v0) + 176u, c.f[0]);
    li(c, a0, ld32(reg(c, s2) + sprites_de_menu_posicion::sprite_segundo));
    li(c, t9, ld32(reg(c, a0) + 8u));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 8;
    VCALL(0x0018CBA8u);
    c.r[ra].d[0] = ld64(sp0 + 64u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 7;
    RETURN_FRAME(144);
}

// FUN_0018E790: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CF48, 11D110, 14C5F0, 14CC60, 15F010; 6 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_mode_select_animate_sprites_0018E790(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 192u); sp0 = reg(c, sp);
    st64(sp0 + 160u, c.r[ra].d[0]);
    st128(align16(sp0 + 144u), c.r[s6]);
    st128(align16(sp0 + 128u), c.r[s5]);
    st128(align16(sp0 + 112u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 96u), c.r[s3]);
    st128(align16(sp0 + 80u), c.r[s2]);
    st128(align16(sp0 + 64u), c.r[s1]);
    st128(align16(sp0 + 48u), c.r[s0]);
    st32(sp0 + 32u, c.f[28]);
    st32(sp0 + 28u, c.f[27]);
    st32(sp0 + 24u, c.f[26]);
    st32(sp0 + 20u, c.f[25]);
    st32(sp0 + 16u, c.f[24]);
    st32(sp0 + 12u, c.f[23]);
    st32(sp0 + 8u, c.f[22]);
    st32(sp0 + 4u, c.f[21]);
    st32(sp0, c.f[20]);
    c.f[0] = ld32(reg(c, a0) + menu_seleccion_modo::posicion_x);
    li(c, v0, ld32(reg(c, a0) + menu_seleccion_modo::sprite_principal));
    st32(reg(c, v0) + sprite_compuesto::posicion_x, c.f[0]);
    c.f[0] = ld32(reg(c, a0) + menu_seleccion_modo::posicion_y);
    li(c, v0, ld32(reg(c, a0) + menu_seleccion_modo::sprite_principal));
    st32(reg(c, v0) + sprite_compuesto::posicion_y, c.f[0]);
    li(c, a0, ld32(reg(c, a0) + menu_seleccion_modo::sprite_principal));
    li(c, v0, ld32(reg(c, a0) + 160u));
    c.r[v0].d[0] = ld16(reg(c, v0) + 52u);
    c.budget -= 28;
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[0] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        c.budget -= 7;
    }
    st32(reg(c, a0) + 164u, c.f[0]);
    li(c, a0, ld32(reg(c, s5) + menu_seleccion_modo::sprite_principal));
    li(c, v0, ld32(reg(c, a0) + sprite_compuesto::puntero_textura));
    c.r[v0].d[0] = ld16(reg(c, v0) + 54u);
    c.budget -= 6;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[0] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        c.budget -= 7;
    }
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[12] = reg(c, v0);
    st32(reg(c, a0) + sprite_compuesto::alto, c.f[0]);
    li(c, v0, ld32(reg(c, s5) + menu_seleccion_modo::sprite_principal));
    c.budget -= 6;
    li(c, a0, reg(c, v0) + sprite_compuesto::color); CALL(fn::set_float_at_12_0015F010, 0x0018E888u);
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, a0, ld32(reg(c, s5) + menu_seleccion_modo::sprite_principal));
    c.f[23] = ld32(reg(c, v0) + 21952u);
    c.f[0] = ld32(reg(c, s5) + menu_seleccion_modo::profundidad);
    c.budget -= 6;
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[23]); CALL(fn::sprite_set_depth_0014C5F0, 0x0018E8A0u);
    li(c, a0, ld32(reg(c, s5) + menu_seleccion_modo::sprite_principal));
    li(c, t9, ld32(reg(c, a0) + sprite_compuesto::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 5;
    VCALL(0x0018E8B4u);
    c.f[2] = ld32(reg(c, s5) + menu_seleccion_modo::posicion_x);
    c.r[v0].sd[0] = sx(f32(6.0f));
    c.f[1] = reg(c, v0);
    li(c, v1, ld32(reg(c, s5) + menu_seleccion_modo::sprite_secundario));
    c.r[v0].sd[0] = sx(f32(32.0f));
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
    st32(reg(c, v1) + sprite_compuesto::posicion_x, c.f[1]);
    c.f[1] = ld32(reg(c, s5) + menu_seleccion_modo::posicion_y);
    li(c, v0, ld32(reg(c, s5) + menu_seleccion_modo::sprite_secundario));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, v0) + sprite_compuesto::posicion_y, c.f[0]);
    li(c, a0, ld32(reg(c, s5) + menu_seleccion_modo::sprite_secundario));
    c.budget -= 14;
    li(c, v0, ld32(reg(c, a0) + sprite_compuesto::puntero_textura));
    c.r[v0].d[0] = ld16(reg(c, v0) + 52u);
    c.budget -= 4;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[0] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        c.budget -= 7;
    }
    st32(reg(c, a0) + sprite_compuesto::ancho, c.f[0]);
    li(c, a0, ld32(reg(c, s5) + menu_seleccion_modo::sprite_secundario));
    li(c, v0, ld32(reg(c, a0) + sprite_compuesto::puntero_textura));
    c.r[v0].d[0] = ld16(reg(c, v0) + 54u);
    c.budget -= 6;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[0] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        c.budget -= 7;
    }
    st32(reg(c, a0) + sprite_compuesto::alto, c.f[0]);
    c.r[v0].sd[0] = sx(f32(3.0f));
    c.f[1] = ld32(reg(c, s5) + menu_seleccion_modo::profundidad);
    li(c, a0, ld32(reg(c, s5) + menu_seleccion_modo::sprite_secundario));
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[23]);
    c.budget -= 9;
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]); CALL(fn::sprite_set_depth_0014C5F0, 0x0018E988u);
    li(c, a0, ld32(reg(c, s5) + menu_seleccion_modo::sprite_secundario));
    li(c, t9, ld32(reg(c, a0) + sprite_compuesto::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 5;
    VCALL(0x0018E99Cu);
    c.r[v0].sd[0] = sx(0x00460000u);
    c.r[s2].d[0] = 0ull;
    c.f[22] = ld32(reg(c, v0) + 21952u);
    c.r[s0].d[0] = c.r[s5].d[0];
    c.budget -= 4;
    { bool again;
    do {
        c.r[v0].sd[0] = sx(f32(8.0f));
        li(c, s1, ld32(reg(c, s0) + 432u));
        c.f[0] = reg(c, v0);
        li(c, v0, ld32(reg(c, s5) + menu_seleccion_modo::sprite_principal));
        c.f[1] = ld32(reg(c, v0) + sprite_compuesto::posicion_x);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.budget -= 8;
        { const bool t = c.r[s2].d[0] != 0ull; st32(reg(c, s1) + 32u, c.f[0]);
            if (!t) {
                c.f[2] = ld32(reg(c, s5) + menu_seleccion_modo::posicion_y);
                c.r[v0].sd[0] = sx(f32(12.0f));
                c.f[1] = reg(c, v0);
                c.f[0] = ld32(reg(c, s5) + 440u);
                c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                c.budget -= 8;
                { const bool t = 0ull == 0ull; st32(reg(c, s1) + 36u, c.f[0]);  if (t) { goto L_0018EA10; } }
            }
        }
        c.r[v0].sd[0] = sx(f32(28.0f));
        c.f[1] = ld32(reg(c, s5) + menu_seleccion_modo::posicion_y);
        c.f[0] = reg(c, v0);
        c.f[2] = ld32(reg(c, s5) + 440u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
        st32(reg(c, s1) + 36u, c.f[0]);
        c.budget -= 8;
L_0018EA10:;
        li(c, v0, ld32(reg(c, s1) + 160u));
        c.r[v0].d[0] = ld16(reg(c, v0) + 52u);
        c.budget -= 4;
        if (c.r[v0].sd[0] >= 0) {
            c.f[0] = reg(c, v0);
            c.budget -= 3;
            c.f[0] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, reg(c, v0) >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
            c.budget -= 7;
        }
        st32(reg(c, s1) + 164u, c.f[0]);
        li(c, v0, ld32(reg(c, s1) + 160u));
        c.r[v0].d[0] = ld16(reg(c, v0) + 54u);
        c.budget -= 5;
        if (c.r[v0].sd[0] >= 0) {
            c.f[0] = reg(c, v0);
            c.budget -= 3;
            c.f[0] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, reg(c, v0) >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
            c.budget -= 7;
        }
        st32(reg(c, s1) + 168u, c.f[0]);
        c.r[v0].sd[0] = sx(f32(2.0f));
        c.f[1] = ld32(reg(c, s5) + menu_seleccion_modo::profundidad);
        c.r[a0].d[0] = c.r[s1].d[0];
        c.f[0] = reg(c, v0);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[22]);
        c.budget -= 9;
        c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]); CALL(fn::sprite_set_depth_0014C5F0, 0x0018EAA8u);
        li(c, t9, ld32(reg(c, s1) + 8u));
        li(c, t9, ld32(reg(c, t9) + 36u));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x0018EAB8u);
        li(c, s2, reg(c, s2) + 1u);
        c.r[v0].d[0] = c.r[s2].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { YIELD_AT(0x0018E9ACu); }
    } while (again); }
    c.r[v0].d[0] = ld16(reg(c, s5) + menu_seleccion_modo::opcion_actual);
    li(c, a1, ld32(reg(c, s5) + menu_seleccion_modo::tabla_opciones));
    li(c, v0, reg(c, v0) << 1);
    li(c, v0, reg(c, v0) + reg(c, a1));
    c.r[a0].sd[0] = i16(ld16(reg(c, v0) + 1428u));
    c.r[at].d[0] = c.r[a0].sd[0] < 24ll ? 1ull : 0ull;
    c.budget -= 8;
    if (c.r[at].d[0] == 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = 1ull;
        YIELD_AT(0x0018EB20u);
    } else {
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v1, reg(c, a0) << 2);
        li(c, v0, reg(c, v0) + 23104u);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v1, ld32(reg(c, v0)));
        c.budget -= 7;
        if (c.r[v1].d[0] == 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 1ull;
            YIELD_AT(0x0018EB20u);
        } else {
            li(c, v0, ld32(reg(c, a1) + 1380u));
            c.r[v0].d[0] = c.r[v0].d[0] & c.r[v1].d[0];
            c.budget -= 4;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                c.r[v0].d[0] = 1ull;
            } else {
                c.r[v0].d[0] = 0ull;
                c.budget -= 1;
            }
        }
    }
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = c.r[a0].d[0] << 48;
        li(c, a1, ld32(reg(c, a1) + 8u));
        c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 48);
        li(c, v1, reg(c, v0) << 2);
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v0, reg(c, v0) + 24544u);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a0, ld32(reg(c, v0)));
        li(c, v1, ld32(reg(c, a1) + 20u));
        li(c, a0, reg(c, a0) << 2);
        li(c, v0, ld32(reg(c, a1) + 24u));
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, ld32(reg(c, v1)));
        c.budget -= 15;
        li(c, a1, reg(c, v0) + reg(c, v1));
    } else {
        li(c, v0, ld32(reg(c, a1) + 8u));
        li(c, v1, ld32(reg(c, v0) + 20u));
        li(c, v0, ld32(reg(c, v0) + 24u));
        li(c, v1, ld32(reg(c, v1) + 216u));
        li(c, a1, reg(c, v0) + reg(c, v1));
        c.budget -= 5;
    }
    li(c, a0, ld32(reg(c, s5) + 464u));
    li(c, a2, 1u);
    c.budget -= 4;
    c.r[a3].d[0] = c.r[a2].d[0]; CALL(fn::texture_set_image_and_palette_data_0014CC60, 0x0018EB88u);
    c.r[v0].d[0] = ld16(reg(c, s5) + menu_seleccion_modo::opcion_actual);
    li(c, a1, ld32(reg(c, s5) + menu_seleccion_modo::tabla_opciones));
    li(c, v0, reg(c, v0) << 1);
    li(c, v0, reg(c, v0) + reg(c, a1));
    c.r[a0].sd[0] = i16(ld16(reg(c, v0) + 1428u));
    c.r[at].d[0] = c.r[a0].sd[0] < 24ll ? 1ull : 0ull;
    c.budget -= 8;
    if (c.r[at].d[0] == 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = 1ull;
        YIELD_AT(0x0018EBE0u);
    } else {
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v1, reg(c, a0) << 2);
        li(c, v0, reg(c, v0) + 23104u);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v1, ld32(reg(c, v0)));
        c.budget -= 7;
        if (c.r[v1].d[0] == 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 1ull;
            YIELD_AT(0x0018EBE0u);
        } else {
            li(c, v0, ld32(reg(c, a1) + 1380u));
            c.r[v0].d[0] = c.r[v0].d[0] & c.r[v1].d[0];
            c.budget -= 4;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                c.r[v0].d[0] = 1ull;
            } else {
                c.r[v0].d[0] = 0ull;
                c.budget -= 1;
            }
        }
    }
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = c.r[a0].d[0] << 48;
        li(c, a1, ld32(reg(c, a1) + 8u));
        c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 48);
        li(c, v1, reg(c, v0) << 2);
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v0, reg(c, v0) + 24432u);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a0, ld32(reg(c, v0)));
        li(c, v1, ld32(reg(c, a1) + 20u));
        li(c, a0, reg(c, a0) << 2);
        li(c, v0, ld32(reg(c, a1) + 24u));
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, ld32(reg(c, v1)));
        c.budget -= 15;
        li(c, a1, reg(c, v0) + reg(c, v1));
    } else {
        li(c, v0, ld32(reg(c, a1) + 8u));
        li(c, v1, ld32(reg(c, v0) + 20u));
        li(c, v0, ld32(reg(c, v0) + 24u));
        li(c, v1, ld32(reg(c, v1) + 116u));
        li(c, a1, reg(c, v0) + reg(c, v1));
        c.budget -= 5;
    }
    li(c, a0, ld32(reg(c, s5) + 468u));
    li(c, a2, 1u);
    c.budget -= 4;
    c.r[a3].d[0] = c.r[a2].d[0]; CALL(fn::texture_set_image_and_palette_data_0014CC60, 0x0018EC48u);
    c.r[s0].sd[0] = sx(0x00460000u);
    c.r[s3].d[0] = 0ull;
    c.r[s1].d[0] = c.r[s5].d[0];
    li(c, s0, reg(c, s0) + 24704u);
    c.budget -= 4;
    { bool again;
    do {
        li(c, s2, ld32(reg(c, s1) + 472u));
        li(c, v0, ld32(reg(c, s2) + 160u));
        c.r[v0].d[0] = ld16(reg(c, v0) + 52u);
        c.budget -= 5;
        { const bool t = c.r[v0].sd[0] < 0; li(c, a1, ld32(reg(c, s1) + 432u));
            if (!t) {
                c.f[0] = reg(c, v0);
                c.budget -= 3;
                c.f[0] = fp::cvt_s_w(c.f[0]);
            } else {
                li(c, v1, reg(c, v0) >> 1);
                c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                c.f[0] = reg(c, v1);
                c.f[0] = fp::cvt_s_w(c.f[0]);
                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                c.budget -= 7;
            }
        }
        st32(reg(c, s2) + 164u, c.f[0]);
        c.r[v0].sd[0] = sx(f32(2.0f));
        c.f[4] = ld32(reg(c, a1) + 164u);
        c.r[a0].d[0] = c.r[s2].d[0];
        c.f[5] = reg(c, v0);
        c.f[2] = ld32(reg(c, s2) + 164u);
        c.r[v0].sd[0] = sx(f32(8.0f));
        c.f[6] = ld32(reg(c, a1) + 32u);
        c.f[3] = ld32(reg(c, s0) + 12u);
        c.f[4] = fp::ee::div(c.fcr31, c.f[4], c.f[5]);
        c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[5]);
        c.f[4] = fp::ee::add(c.fcr31, c.f[6], c.f[4]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[4], c.f[2]);
        st32(reg(c, s2) + 32u, c.f[2]);
        c.f[2] = ld32(reg(c, a1) + 36u);
        c.f[1] = ld32(reg(c, s0) + 4u);
        c.f[0] = reg(c, v0);
        c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
        st32(reg(c, s2) + 36u, c.f[2]);
        st32(reg(c, s2) + 168u, c.f[1]);
        c.f[1] = ld32(reg(c, s2) + 164u);
        st32(reg(c, s2) + 180u, c.f[1]);
        c.f[1] = ld32(reg(c, s5) + menu_seleccion_modo::profundidad);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[22]);
        c.budget -= 26;
        c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]); CALL(fn::sprite_set_depth_0014C5F0, 0x0018ECFCu);
        c.r[v0].sd[0] = sx(f32(1.0f));
        c.f[12] = reg(c, v0);
        c.budget -= 4;
        li(c, a0, reg(c, s2) + 192u); CALL(fn::set_float_at_12_0015F010, 0x0018ED0Cu);
        li(c, t9, ld32(reg(c, s2) + 8u));
        li(c, t9, ld32(reg(c, t9) + 36u));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0]; VCALL(0x0018ED1Cu);
        li(c, s3, reg(c, s3) + 1u);
        li(c, s1, reg(c, s1) + 4u);
        c.r[v0].d[0] = c.r[s3].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 16u);
        if (again) { YIELD_AT(0x0018EC58u); }
    } while (again); }
    c.r[v1].sd[0] = sx(0x00460000u);
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[27] = ld32(reg(c, v1) + 24672u);
    c.r[s4].d[0] = 0ull;
    c.f[26] = ld32(reg(c, v0) + 24680u);
    c.r[s2].d[0] = c.r[s5].d[0];
    li(c, s1, sp0 + 180u);
    li(c, s0, sp0 + 184u);
    li(c, s6, sp0 + 188u);
    c.r[v1].sd[0] = sx(0x00460000u);
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[25] = ld32(reg(c, v1) + 24688u);
    c.f[24] = ld32(reg(c, v0) + 24696u);
    c.budget -= 13;
    { bool again;
    do {
        c.f[1] = ld32(reg(c, s2) + 352u);
        c.r[v0].sd[0] = sx(f32(1.0f));
        c.f[0] = reg(c, v0);
        c.f[28] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 7;
        c.f[12] = c.f[28]; CALL(fn::libm_fabsf_0011CF48, 0x0018ED80u);
        c.r[v0].sd[0] = sx(0x3F330000u);
        c.r[v1].sd[0] = sx(f32(1.0f));
        c.f[20] = c.f[0];
        c.r[v0].d[0] = c.r[v0].d[0] | 13107ull;  // = 0.7f
        c.f[0] = reg(c, v1);
        li(c, s3, ld32(reg(c, s2) + 316u));
        c.f[4] = reg(c, v0);
        c.f[21] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
        c.r[v1].sd[0] = sx(f32(2.0f));
        c.r[v0].sd[0] = sx(0x3E990000u);
        c.r[a0].d[0] = c.r[v0].d[0] | 39322ull;  // = 0.3f
        c.r[v0].sd[0] = sx(0x3FC90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 1.5707964f
        c.f[0] = reg(c, v0);
        c.f[3] = reg(c, a0);
        c.f[2] = 0u;
        c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[28]);
        c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[3]);
        c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[21]);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[27], c.f[2]);
        st32(reg(c, s3) + 164u, c.f[0]);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[26], c.f[2]);
        st32(reg(c, s3) + 168u, c.f[0]);
        c.f[0] = ld32(reg(c, s3) + 164u);
        c.f[1] = reg(c, v1);
        c.f[2] = ld32(reg(c, s5) + menu_seleccion_modo::posicion_x);
        c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
        c.f[2] = fp::ee::add(c.fcr31, c.f[25], c.f[2]);
        c.budget -= 32;
        c.f[28] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]); CALL(fn::libm_sinf_0011D110, 0x0018EE00u);
        c.r[v0].sd[0] = sx(f32(-110.0f));
        c.r[v1].sd[0] = sx(f32(2.0f));
        c.f[2] = reg(c, v0);
        c.r[a0].d[0] = c.r[s3].d[0];
        c.f[1] = reg(c, v1);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[2], c.f[0]);
        c.r[v0].sd[0] = sx(f32(5.0f));
        c.f[0] = fp::ee::add(c.fcr31, c.f[28], c.f[0]);
        st32(reg(c, s3) + 32u, c.f[0]);
        c.f[2] = ld32(reg(c, s3) + 168u);
        c.f[3] = ld32(reg(c, s5) + menu_seleccion_modo::posicion_y);
        c.f[0] = reg(c, v0);
        c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
        c.f[3] = fp::ee::add(c.fcr31, c.f[24], c.f[3]);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[3], c.f[1]);
        st32(reg(c, s3) + 36u, c.f[1]);
        c.f[1] = ld32(reg(c, s5) + menu_seleccion_modo::profundidad);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[22]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 23;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]); CALL(fn::sprite_set_depth_0014C5F0, 0x0018EE5Cu);
        c.r[v0].sd[0] = sx(f32(0.5f));
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[0]));
        c.budget -= 6;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(f32(1.0f));
            c.f[1] = reg(c, v0);
            c.budget -= 4;
            { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x0018EE98u); goto L_0018EE98; } }
        }
        c.f[2] = fp::ee::sub(c.fcr31, c.f[20], c.f[0]);
        c.r[v0].sd[0] = sx(f32(1.0f));
        c.r[v1].sd[0] = sx(f32(5.0f));
        c.f[1] = reg(c, v0);
        c.f[0] = 0u;
        c.f[3] = reg(c, v1);
        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.f[1] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[2]);
        c.budget -= 9;
L_0018EE98:;
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 5;
        if (!(!(c.fcr31 & kFpuCondition))) {
            c.f[1] = c.f[0];
            c.budget -= 1;
        }
        c.f[0] = ld32(reg(c, s5) + 104u);
        st32(sp0 + 176u, c.f[21]);
        st32(reg(c, s1), c.f[21]);
        st32(reg(c, s0), c.f[21]);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
        st32(reg(c, s6), c.f[0]);
        ld128(align16(sp0 + 176u), c.r[v0]);
        st128(align16(reg(c, s3) + 192u), c.r[v0]);
        li(c, t9, ld32(reg(c, s3) + 8u));
        li(c, t9, ld32(reg(c, t9) + 36u));
        c.budget -= 12;
        c.r[a0].d[0] = c.r[s3].d[0]; VCALL(0x0018EEE0u);
        li(c, s4, reg(c, s4) + 1u);
        c.r[v0].d[0] = c.r[s4].sd[0] < 9ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s2, reg(c, s2) + 4u);
        if (again) { YIELD_AT(0x0018ED64u); }
    } while (again); }
    c.f[1] = ld32(reg(c, s5) + 460u);
    c.r[v0].sd[0] = sx(f32(4.0f));
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 7;
    if ((c.fcr31 & kFpuCondition) != 0) {
        li(c, v1, ld32(reg(c, s5) + menu_seleccion_modo::tabla_opciones));
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, a2, 1u);
        c.f[0] = fp::cvt_w_s(c.f[1]);
        li(c, v0, reg(c, v0) + 24656u);
        li(c, a0, ld32(reg(c, s5) + 452u));
        c.r[a3].d[0] = c.r[a2].d[0];
        li(c, t0, ld32(reg(c, v1) + 8u));
        li(c, v1, c.f[0]);
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a1, ld32(reg(c, v0)));
        li(c, v1, ld32(reg(c, t0) + 20u));
        li(c, a1, reg(c, a1) << 2);
        li(c, v0, ld32(reg(c, t0) + 24u));
        li(c, v1, reg(c, v1) + reg(c, a1));
        li(c, v1, ld32(reg(c, v1)));
        c.budget -= 20;
        li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::texture_set_image_and_palette_data_0014CC60, 0x0018F008u);
        c.f[1] = ld32(reg(c, s5) + 460u);
        c.r[v1].sd[0] = sx(f32(4.0f));
        c.f[2] = reg(c, v1);
        c.r[v0].sd[0] = sx(f32(1.0f));
        c.f[0] = reg(c, v0);
        c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[2]);
        c.budget -= 11;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        YIELD_AT(0x0018EF10u);
    } else {
        c.f[12] = 0u;
        c.budget -= 1;
    }
    c.f[2] = ld32(reg(c, s5) + menu_seleccion_modo::posicion_x);
    c.r[v1].sd[0] = sx(f32(16.0f));
    c.f[1] = reg(c, v1);
    li(c, s0, ld32(reg(c, s5) + 456u));
    c.r[v0].sd[0] = sx(f32(40.0f));
    c.f[0] = reg(c, v0);
    c.r[v1].sd[0] = sx(f32(224.0f));
    c.r[v0].sd[0] = sx(f32(128.0f));
    c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
    li(c, a0, reg(c, s0) + sprite_compuesto::color);
    st32(reg(c, s0) + sprite_compuesto::posicion_x, c.f[1]);
    c.f[1] = ld32(reg(c, s5) + menu_seleccion_modo::posicion_y);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, s0) + sprite_compuesto::posicion_y, c.f[0]);
    st32(reg(c, s0) + sprite_compuesto::ancho, reg(c, v1));
    c.budget -= 17;
    st32(reg(c, s0) + sprite_compuesto::alto, reg(c, v0)); CALL(fn::set_float_at_12_0015F010, 0x0018EF54u);
    c.f[1] = ld32(reg(c, s5) + menu_seleccion_modo::profundidad);
    c.r[v0].sd[0] = sx(f32(8.0f));
    c.f[0] = reg(c, v0);
    c.r[a0].d[0] = c.r[s0].d[0];
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[23]);
    c.budget -= 7;
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]); CALL(fn::sprite_set_depth_0014C5F0, 0x0018EF70u);
    li(c, t9, ld32(reg(c, s0) + sprite_compuesto::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s0].d[0]; VCALL(0x0018EF80u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 160u);
    c.f[28] = ld32(sp0 + 32u);
    ld128(align16(sp0 + 144u), c.r[s6]);
    c.f[27] = ld32(sp0 + 28u);
    ld128(align16(sp0 + 128u), c.r[s5]);
    c.f[26] = ld32(sp0 + 24u);
    ld128(align16(sp0 + 112u), c.r[s4]);
    c.f[25] = ld32(sp0 + 20u);
    ld128(align16(sp0 + 96u), c.r[s3]);
    c.f[24] = ld32(sp0 + 16u);
    ld128(align16(sp0 + 80u), c.r[s2]);
    c.f[23] = ld32(sp0 + 12u);
    ld128(align16(sp0 + 64u), c.r[s1]);
    c.f[22] = ld32(sp0 + 8u);
    ld128(align16(sp0 + 48u), c.r[s0]);
    c.f[21] = ld32(sp0 + 4u);
    c.f[20] = ld32(sp0);
    c.budget -= 18;
    RETURN_FRAME(192);
}

// FUN_0018F490: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 136940, 13EE30, 14A0B0, 14A380, 14C240, 14C5F0, 14C710, 14CC40, 14CD50, 14D5C0, 1912D0, 191480, 1917C0, 191B50, 1920F0, 1923C0; 43 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_carousel_select_screen_update_0018F490(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 240u); sp0 = reg(c, sp);
    li(c, v1, 1001u);
    st64(sp0 + 112u, c.r[ra].d[0]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[a1].d[0] = ld16(reg(c, a0));
    c.budget -= 13;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0]; c.r[s5].d[0] = c.r[a0].d[0];  if (t) { goto L_00190768; } }
    li(c, v1, 1000u);
    c.budget -= 3;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0];  if (t) { goto L_00190620; } }
    li(c, v1, 503u);
    c.budget -= 3;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0];  if (t) { goto L_00190570; } }
    li(c, v1, 502u);
    c.budget -= 3;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0];  if (t) { goto L_001904C8; } }
    li(c, v1, 501u);
    c.budget -= 3;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0];  if (t) { goto L_00190430; } }
    li(c, v1, 500u);
    c.budget -= 3;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0];  if (t) { goto L_001902BC; } }
    li(c, v1, 100u);
    c.budget -= 3;
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        li(c, v1, 10u);
        c.budget -= 3;
        if (c.r[a1].d[0] != c.r[v1].d[0]) {
            li(c, v1, 5u);
            c.budget -= 3;
            if (c.r[a1].d[0] == c.r[v1].d[0]) {
                c.budget -= 2;
                CALL(fn::fade_pairs_001912D0, 0x0018FEB0u);
                c.f[1] = ld32(reg(c, s5) + 488u);
                c.r[v1].sd[0] = sx(f32(0.25f));
                c.f[0] = reg(c, v1);
                fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                c.budget -= 7;
                if ((c.fcr31 & kFpuCondition) != 0) {
                    c.r[ra].d[0] = ld64(sp0 + 112u);
                    c.budget -= 1;
                    ld128(align16(sp0 + 96u), c.r[s6]);
                    ld128(align16(sp0 + 80u), c.r[s5]);
                    ld128(align16(sp0 + 64u), c.r[s4]);
                    ld128(align16(sp0 + 48u), c.r[s3]);
                    ld128(align16(sp0 + 32u), c.r[s2]);
                    ld128(align16(sp0 + 16u), c.r[s1]);
                    ld128(align16(sp0), c.r[s0]);
                    c.budget -= 9;
                    RETURN_FRAME(240);
                }
                li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::caja_ventana));
                c.r[v0].sd[0] = sx(f32(100.0f));
                c.f[12] = reg(c, v0);
                c.f[13] = 0u;
                li(c, t9, ld32(reg(c, a0)));
                li(c, t9, ld32(reg(c, t9) + 16u));
                c.budget -= 8;
                VCALL(0x0018FEECu);
                li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::caja_ventana));
                li(c, t9, ld32(reg(c, a0)));
                li(c, t9, ld32(reg(c, t9) + 28u));
                c.budget -= 5;
                li(c, a1, 2u); VCALL(0x0018FF00u);
                li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::caja_ventana));
                c.f[12] = 0u;
                c.r[v0].sd[0] = sx(f32(20.0f));
                c.f[14] = reg(c, v0);
                li(c, t9, ld32(reg(c, a0)));
                li(c, t9, ld32(reg(c, t9) + 40u));
                c.budget -= 8;
                c.f[13] = c.f[12]; VCALL(0x0018FF20u);
                c.r[s3].d[0] = 0ull;
                c.r[s2].d[0] = c.r[s5].d[0];
                c.budget -= 2;
                { bool again;
                do {
                    li(c, s1, ld32(reg(c, s2) + 88u));
                    li(c, s0, ld32(reg(c, s2) + 108u));
                    li(c, t9, ld32(reg(c, s1) + 8u));
                    li(c, t9, ld32(reg(c, t9) + 36u));
                    c.budget -= 6;
                    c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x0018FF40u);
                    li(c, t9, ld32(reg(c, s1) + 8u));
                    li(c, t9, ld32(reg(c, t9) + 40u));
                    c.budget -= 4;
                    c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x0018FF50u);
                    li(c, t9, ld32(reg(c, s0) + 8u));
                    li(c, t9, ld32(reg(c, t9) + 36u));
                    c.budget -= 4;
                    c.r[a0].d[0] = c.r[s0].d[0]; VCALL(0x0018FF60u);
                    li(c, t9, ld32(reg(c, s0) + 8u));
                    li(c, t9, ld32(reg(c, t9) + 40u));
                    c.budget -= 4;
                    c.r[a0].d[0] = c.r[s0].d[0]; VCALL(0x0018FF70u);
                    li(c, s3, reg(c, s3) + 1u);
                    c.r[v1].d[0] = c.r[s3].sd[0] < 5ll ? 1ull : 0ull;
                    c.budget -= 4;
                    again = c.r[v1].d[0] != 0ull; li(c, s2, reg(c, s2) + 4u);
                    if (again) { YIELD_AT(0x0018FF28u); }
                } while (again); }
                li(c, v1, 10u);
                c.budget -= 3;
                st16(reg(c, s5), u16(reg(c, v1)));
                c.budget -= 2;
                c.r[ra].d[0] = ld64(sp0 + 112u);
                ld128(align16(sp0 + 96u), c.r[s6]);
                ld128(align16(sp0 + 80u), c.r[s5]);
                ld128(align16(sp0 + 64u), c.r[s4]);
                ld128(align16(sp0 + 48u), c.r[s3]);
                ld128(align16(sp0 + 32u), c.r[s2]);
                ld128(align16(sp0 + 16u), c.r[s1]);
                ld128(align16(sp0), c.r[s0]);
                c.budget -= 9;
                RETURN_FRAME(240);
            }
            li(c, v1, 1u);
            c.budget -= 3;
            if (c.r[a1].d[0] != c.r[v1].d[0]) {
                c.budget -= 2;
                if (c.r[a1].d[0] != 0ull) {
                    c.budget -= 2;
                    c.budget -= 2;
                    c.r[ra].d[0] = ld64(sp0 + 112u);
                    ld128(align16(sp0 + 96u), c.r[s6]);
                    ld128(align16(sp0 + 80u), c.r[s5]);
                    ld128(align16(sp0 + 64u), c.r[s4]);
                    ld128(align16(sp0 + 48u), c.r[s3]);
                    ld128(align16(sp0 + 32u), c.r[s2]);
                    ld128(align16(sp0 + 16u), c.r[s1]);
                    ld128(align16(sp0), c.r[s0]);
                    c.budget -= 9;
                    RETURN_FRAME(240);
                }
                c.budget -= 2;
                li(c, a0, 124u); CALL(fn::operator_new_00100590, 0x0018F548u);
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[a0].sd[0] = sx(0x004C0000u);
                    c.r[v1].sd[0] = sx(0x004C0000u);
                    li(c, a0, reg(c, a0) - 20416u);
                    li(c, v1, reg(c, v1) - 25808u);
                    st32(reg(c, v0), reg(c, a0));
                    st32(reg(c, v0) + 100u, reg(c, v1));
                    st32(reg(c, v0) + 4u, 0u);
                    st32(reg(c, v0) + 8u, 0u);
                    st32(reg(c, v0) + 12u, 0u);
                    st32(reg(c, v0) + 16u, 0u);
                    st32(reg(c, v0) + 24u, 0u);
                    st32(reg(c, v0) + 28u, 0u);
                    st32(reg(c, v0) + 32u, 0u);
                    st32(reg(c, v0) + 36u, 0u);
                    st8(reg(c, v0) + 40u, u8(0u));
                    st32(reg(c, v0) + 76u, 0u);
                    st32(reg(c, v0) + 80u, 0u);
                    st32(reg(c, v0) + 84u, 0u);
                    c.budget -= 20;
                    st32(reg(c, v0) + 88u, 0u);
                    YIELD_AT(0x0018F550u);
                }
                st32(reg(c, s5) + menu_texturas_mezcladas::caja_ventana, reg(c, v0));
                li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::caja_ventana));
                li(c, t9, ld32(reg(c, a0)));
                li(c, t9, ld32(reg(c, t9) + 8u));
                c.budget -= 6;
                VCALL(0x0018F568u);
                c.budget -= 2;
                li(c, a0, 64u); CALL(fn::operator_new_00100590, 0x0018F570u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];
                    if (!t) {
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::texture_construct_0014D5C0, 0x0018F580u);
                    }
                }
                st32(reg(c, s5) + menu_texturas_mezcladas::textura_sprites, reg(c, s0));
                li(c, a3, 0u - 1u);
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::textura_sprites));
                li(c, a1, ld32(reg(c, v0) + 12u));
                li(c, a2, ld32(reg(c, v0) + 1264u));
                c.budget -= 8;
                c.r[t0].d[0] = 0ull; CALL(fn::texture_setup_from_tim_header_0014CD50, 0x0018F5A0u);
                c.budget -= 2;
                li(c, a0, 224u); CALL(fn::operator_new_00100590, 0x0018F5A8u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];
                    if (!t) {
                        c.r[a0].d[0] = c.r[s0].d[0];
                        c.budget -= 3;
                        li(c, a1, 1u); CALL(fn::sprite_group_construct_with_list_192_0014A380, 0x0018F5BCu);
                    }
                }
                st32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites, reg(c, s0));
                li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                c.budget -= 4;
                li(c, a1, 4u); CALL(fn::object_init_arrays_from_count_0014A0B0, 0x0018F5CCu);
                c.r[v0].sd[0] = sx(f32(320.0f));
                li(c, a1, ld32(reg(c, s5) + menu_texturas_mezcladas::textura_sprites));
                c.f[5] = reg(c, v0);
                li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                c.f[3] = 0u;
                c.r[v1].sd[0] = sx(f32(448.0f));
                c.r[v0].sd[0] = sx(f32(96.0f));
                c.f[4] = reg(c, v0);
                c.r[v0].sd[0] = sx(f32(5.0f));
                c.f[2] = reg(c, v0);
                st32(reg(c, a0) + 184u, reg(c, a1));
                c.f[6] = ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida);
                c.r[v0].sd[0] = sx(0x00460000u);
                c.f[1] = ld32(reg(c, v0) + 21940u);
                c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[4]);
                c.r[v0].sd[0] = sx(0x3F4C0000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.8f
                c.f[0] = reg(c, v0);
                c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                c.f[0] = fp::cvt_s_w(c.f[6]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[0]);
                st32(reg(c, v0) + sprite_vertices_girados::posicion_x, c.f[0]);
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                st32(reg(c, v0) + sprite_vertices_girados::posicion_y, reg(c, v1));
                c.budget -= 29;
                li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites)); CALL(fn::sprite_set_depth_0014C5F0, 0x0018F640u);
                li(c, a1, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                c.r[v0].sd[0] = sx(f32(1.0f));
                c.r[t4].sd[0] = sx(f32(-96.0f));
                st32(sp0 + 176u, reg(c, v0));
                st32(sp0 + 180u, reg(c, v0));
                c.r[t3].sd[0] = sx(f32(-192.0f));
                st32(sp0 + 184u, reg(c, v0));
                c.r[t2].sd[0] = sx(f32(192.0f));
                st32(sp0 + 188u, 0u);
                c.r[t1].sd[0] = sx(f32(96.0f));
                st32(sp0 + 160u, reg(c, v0));
                c.r[a0].sd[0] = sx(f32(191.0f));
                li(c, a1, ld32(reg(c, a1) + sprite_vertices_girados::puntero_vertices_base));
                c.r[v1].sd[0] = sx(f32(95.0f));
                st32(sp0 + 164u, reg(c, v0));
                st32(sp0 + 168u, reg(c, v0));
                st32(sp0 + 172u, 0u);
                st32(sp0 + 144u, reg(c, v0));
                st32(sp0 + 148u, reg(c, v0));
                st32(sp0 + 152u, reg(c, v0));
                st32(sp0 + 128u, reg(c, v0));
                st32(reg(c, a1), reg(c, t4));
                st32(sp0 + 132u, reg(c, v0));
                st32(sp0 + 136u, reg(c, v0));
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                st32(sp0 + 156u, 0u);
                st32(sp0 + 140u, 0u);
                ld128(align16(sp0 + 176u), c.r[t0]);
                ld128(align16(sp0 + 160u), c.r[a3]);
                ld128(align16(sp0 + 144u), c.r[a2]);
                li(c, v0, ld32(reg(c, v0) + sprite_vertices_girados::puntero_vertices_base));
                ld128(align16(sp0 + 128u), c.r[a1]);
                st32(reg(c, v0) + 4u, reg(c, t3));
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, v0, ld32(reg(c, v0) + sprite_vertices_girados::puntero_vertices_base));
                st32(reg(c, v0) + 8u, reg(c, t4));
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, v0, ld32(reg(c, v0) + sprite_vertices_girados::puntero_vertices_base));
                st32(reg(c, v0) + 12u, reg(c, t2));
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, v0, ld32(reg(c, v0) + sprite_vertices_girados::puntero_vertices_base));
                st32(reg(c, v0) + 16u, reg(c, t1));
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, v0, ld32(reg(c, v0) + sprite_vertices_girados::puntero_vertices_base));
                st32(reg(c, v0) + 20u, reg(c, t3));
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, v0, ld32(reg(c, v0) + sprite_vertices_girados::puntero_vertices_base));
                st32(reg(c, v0) + 24u, reg(c, t1));
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, v0, ld32(reg(c, v0) + sprite_vertices_girados::puntero_vertices_base));
                st32(reg(c, v0) + 28u, reg(c, t2));
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, v0, ld32(reg(c, v0) + 164u));
                st128(align16(reg(c, v0)), c.r[t0]);
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, v0, ld32(reg(c, v0) + 164u));
                st128(align16(reg(c, v0) + 16u), c.r[a3]);
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, v0, ld32(reg(c, v0) + 164u));
                st128(align16(reg(c, v0) + 32u), c.r[a2]);
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, v0, ld32(reg(c, v0) + 164u));
                st128(align16(reg(c, v0) + 48u), c.r[a1]);
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, v0, ld32(reg(c, v0) + 188u));
                st32(reg(c, v0), 0u);
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, v0, ld32(reg(c, v0) + 188u));
                st32(reg(c, v0) + 4u, 0u);
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, v0, ld32(reg(c, v0) + 188u));
                st32(reg(c, v0) + 8u, 0u);
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, v0, ld32(reg(c, v0) + 188u));
                st32(reg(c, v0) + 12u, reg(c, a0));
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, v0, ld32(reg(c, v0) + 188u));
                st32(reg(c, v0) + 16u, reg(c, v1));
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, v0, ld32(reg(c, v0) + 188u));
                st32(reg(c, v0) + 20u, 0u);
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, v0, ld32(reg(c, v0) + 188u));
                st32(reg(c, v0) + 24u, reg(c, v1));
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, v0, ld32(reg(c, v0) + 188u));
                st32(reg(c, v0) + 28u, reg(c, a0));
                c.budget -= 89;
                li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites)); CALL(fn::member_48_mode_0_2_0014C710, 0x0018F7A4u);
                li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, t9, ld32(reg(c, a0) + sprite_vertices_girados::tabla_virtual));
                li(c, t9, ld32(reg(c, t9) + 36u));
                c.budget -= 5;
                VCALL(0x0018F7B8u);
                li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
                li(c, t9, ld32(reg(c, a0) + sprite_vertices_girados::tabla_virtual));
                li(c, t9, ld32(reg(c, t9) + 40u));
                c.budget -= 5;
                VCALL(0x0018F7CCu);
                st32(reg(c, s5) + menu_texturas_mezcladas::estado_vista_previa, estado_vista_previa::sin_vista_previa);
                c.r[s4].d[0] = 0ull;
                st32(reg(c, s5) + menu_texturas_mezcladas::alfa_vista_previa, 0u);
                c.r[s0].d[0] = c.r[s5].d[0];
                c.budget -= 4;
                { bool again;
                do {
                    li(c, a1, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                    li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::indice_elegido));
                    c.r[v1].d[0] = ld16(reg(c, a1) + 1424u);
                    li(c, a0, reg(c, v0) + reg(c, s4));
                    c.r[v0].d[0] = c.r[a0].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                    c.budget -= 7;
                    if (c.r[v0].d[0] == 0ull) {
                        li(c, a0, reg(c, a0) - reg(c, v1));
                        c.budget -= 1;
                    }
                    c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
                    li(c, v0, reg(c, a0) << 1);
                    li(c, v0, reg(c, a1) + reg(c, v0));
                    c.r[v0].sd[0] = i16(ld16(reg(c, v0) + 1428u));
                    c.r[at].d[0] = c.r[v0].sd[0] < 24ll ? 1ull : 0ull;
                    c.budget -= 7;
                    if (c.r[at].d[0] == 0ull) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[v1].d[0] = 1ull;  if (t) { YIELD_AT(0x0018F850u); goto L_0018F850; } }
                    }
                    li(c, v1, reg(c, v0) << 2);
                    c.r[v0].sd[0] = sx(0x00460000u);
                    li(c, v0, reg(c, v0) + 23104u);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, v1, ld32(reg(c, v0)));
                    c.budget -= 7;
                    if (c.r[v1].d[0] == 0ull) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[v1].d[0] = 1ull;  if (t) { YIELD_AT(0x0018F850u); goto L_0018F850; } }
                    }
                    li(c, v0, ld32(reg(c, a1) + 1380u));
                    c.r[v0].d[0] = c.r[v0].d[0] & c.r[v1].d[0];
                    c.budget -= 4;
                    if (c.r[v0].d[0] != 0ull) {
                        c.budget -= 2;
                        c.r[v1].d[0] = 1ull;
                    } else {
                        c.r[v1].d[0] = 0ull;
                        c.budget -= 1;
                    }
L_0018F850:;
                    li(c, v0, reg(c, s5) + reg(c, s4));
                    st8(reg(c, v0) + 168u, u8(reg(c, v1)));
                    c.budget -= 4;
                    { const bool t = c.r[s4].d[0] == 0ull; li(c, s6, reg(c, v0) + 168u);
                        if (!t) {
                            c.r[s1].d[0] = c.r[a0].d[0] & 65535ull;
                            c.budget -= 3;
                            { const bool t = c.r[s1].sd[0] < 0; c.r[a0].d[0] = c.r[s1].d[0];
                                if (t) {
                                    li(c, v1, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                                    c.r[a1].d[0] = ld16(reg(c, v1) + 1424u);
                                    c.budget -= 4;
                                    { const bool t = 0ull == 0ull; li(c, a0, reg(c, s1) + reg(c, a1));  if (t) { YIELD_AT(0x0018F884u); goto L_0018F884; } }
                                }
                            }
                            li(c, v1, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                            c.r[a1].d[0] = ld16(reg(c, v1) + 1424u);
                            c.r[v0].d[0] = c.r[s1].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
                            c.budget -= 5;
                            if (c.r[v0].d[0] == 0ull) {
                                li(c, a0, reg(c, s1) - reg(c, a1));
                                c.budget -= 1;
                            }
L_0018F884:;
                            c.r[v0].d[0] = c.r[a0].d[0] & 65535ull;
                            li(c, t0, ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida));
                            li(c, v0, reg(c, v0) << 1);
                            c.r[a0].sd[0] = sx(0x00460000u);
                            li(c, v0, reg(c, v1) + reg(c, v0));
                            li(c, a0, reg(c, a0) + 23952u);
                            c.r[a3].sd[0] = i16(ld16(reg(c, v0) + 1428u));
                            li(c, v0, reg(c, t0) << 2);
                            li(c, t0, reg(c, v0) + reg(c, t0));
                            li(c, v0, reg(c, t0) << 2);
                            li(c, v0, reg(c, t0) + reg(c, v0));
                            li(c, a3, reg(c, v0) + reg(c, a3));
                            li(c, a3, reg(c, a3) << 1);
                            li(c, a0, reg(c, a0) + reg(c, a3));
                            c.r[a0].d[0] = ld16(reg(c, a0));
                            li(c, a0, reg(c, a0) << 2);
                            li(c, a0, reg(c, v1) + reg(c, a0));
                            li(c, a0, ld32(reg(c, a0) + 796u));
                            c.budget -= 20;
                            { const bool t = c.r[s1].sd[0] < 0; c.r[a2].d[0] = c.r[s1].d[0];
                                if (t) {
                                    c.r[a1].d[0] = c.r[a1].d[0] & 65535ull;
                                    c.budget -= 3;
                                    { const bool t = 0ull == 0ull; li(c, a2, reg(c, s1) + reg(c, a1));  if (t) { YIELD_AT(0x0018F8E8u); goto L_0018F8E8; } }
                                }
                            }
                            c.r[a3].d[0] = c.r[a1].d[0] & 65535ull;
                            c.r[a1].d[0] = c.r[s1].sd[0] < c.r[a3].sd[0] ? 1ull : 0ull;
                            c.budget -= 4;
                            if (c.r[a1].d[0] == 0ull) {
                                li(c, a2, reg(c, s1) - reg(c, a3));
                                c.budget -= 1;
                            }
L_0018F8E8:;
                            c.r[a2].d[0] = c.r[a2].d[0] & 65535ull;
                            c.r[a1].sd[0] = sx(0x00460000u);
                            li(c, a2, reg(c, a2) << 1);
                            li(c, a1, reg(c, a1) + 23952u);
                            li(c, a2, reg(c, v1) + reg(c, a2));
                            c.r[a2].sd[0] = i16(ld16(reg(c, a2) + 1428u));
                            li(c, v0, reg(c, v0) + reg(c, a2));
                            li(c, v0, reg(c, v0) << 1);
                            li(c, v0, reg(c, a1) + reg(c, v0));
                            c.r[v0].d[0] = ld16(reg(c, v0));
                            li(c, v0, reg(c, v0) << 2);
                            li(c, v0, reg(c, v1) + reg(c, v0));
                            c.budget -= 14;
                            li(c, a1, ld32(reg(c, v0) + 404u)); CALL(fn::call_0014cc40_0014d3d0_0014CC40, 0x0018F920u);
                            c.budget -= 2;
                            li(c, a0, 224u);
                        } else {
                            c.r[s1].d[0] = c.r[a0].d[0] & 65535ull;
                            c.budget -= 3;
                            { const bool t = c.r[s1].sd[0] < 0; c.r[a0].d[0] = c.r[s1].d[0];
                                if (t) {
                                    li(c, v1, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                                    c.r[a1].d[0] = ld16(reg(c, v1) + 1424u);
                                    c.budget -= 4;
                                    { const bool t = 0ull == 0ull; li(c, a0, reg(c, s1) + reg(c, a1));  if (t) { YIELD_AT(0x0018F94Cu); goto L_0018F94C; } }
                                }
                            }
                            li(c, v1, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                            c.r[a1].d[0] = ld16(reg(c, v1) + 1424u);
                            c.r[v0].d[0] = c.r[s1].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
                            c.budget -= 5;
                            if (c.r[v0].d[0] == 0ull) {
                                li(c, a0, reg(c, s1) - reg(c, a1));
                                c.budget -= 1;
                            }
L_0018F94C:;
                            c.r[v0].d[0] = c.r[a0].d[0] & 65535ull;
                            li(c, t0, ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida));
                            li(c, v0, reg(c, v0) << 1);
                            c.r[a0].sd[0] = sx(0x00460000u);
                            li(c, v0, reg(c, v1) + reg(c, v0));
                            li(c, a0, reg(c, a0) + 23952u);
                            c.r[a3].sd[0] = i16(ld16(reg(c, v0) + 1428u));
                            li(c, a2, ld32(reg(c, s5) + menu_texturas_mezcladas::indice_elegido));
                            li(c, v0, reg(c, t0) << 2);
                            li(c, t0, reg(c, v0) + reg(c, t0));
                            li(c, v0, reg(c, t0) << 2);
                            li(c, v0, reg(c, t0) + reg(c, v0));
                            li(c, a3, reg(c, v0) + reg(c, a3));
                            li(c, a3, reg(c, a3) << 1);
                            li(c, a0, reg(c, a0) + reg(c, a3));
                            c.r[a0].d[0] = ld16(reg(c, a0));
                            li(c, a0, reg(c, a0) << 2);
                            li(c, a0, reg(c, v1) + reg(c, a0));
                            c.budget -= 20;
                            { const bool t = c.r[a2].sd[0] < 0; li(c, a0, ld32(reg(c, a0) + 796u));
                                if (t) {
                                    c.r[a1].d[0] = c.r[a1].d[0] & 65535ull;
                                    c.budget -= 3;
                                    { const bool t = 0ull == 0ull; li(c, a2, reg(c, a2) + reg(c, a1));  if (t) { YIELD_AT(0x0018F9B0u); goto L_0018F9B0; } }
                                }
                            }
                            c.r[a3].d[0] = c.r[a1].d[0] & 65535ull;
                            c.r[a1].d[0] = c.r[a2].sd[0] < c.r[a3].sd[0] ? 1ull : 0ull;
                            c.budget -= 4;
                            if (c.r[a1].d[0] == 0ull) {
                                li(c, a2, reg(c, a2) - reg(c, a3));
                                c.budget -= 1;
                            }
L_0018F9B0:;
                            c.r[a2].d[0] = c.r[a2].d[0] & 65535ull;
                            c.r[a1].sd[0] = sx(0x00460000u);
                            li(c, a2, reg(c, a2) << 1);
                            li(c, a1, reg(c, a1) + 23952u);
                            li(c, a2, reg(c, v1) + reg(c, a2));
                            c.r[a2].sd[0] = i16(ld16(reg(c, a2) + 1428u));
                            li(c, v0, reg(c, v0) + reg(c, a2));
                            li(c, v0, reg(c, v0) << 1);
                            li(c, v0, reg(c, a1) + reg(c, v0));
                            c.r[v0].d[0] = ld16(reg(c, v0));
                            li(c, v0, reg(c, v0) << 2);
                            li(c, v0, reg(c, v1) + reg(c, v0));
                            li(c, a1, ld32(reg(c, v0) + 12u));
                            c.r[v0].d[0] = ld16(reg(c, a1) + 30u);
                            c.budget -= 16;
                            if (c.r[v0].d[0] != 0ull) {
                                c.r[v1].d[0] = ld16(reg(c, a1) + 28u);
                                li(c, v0, ld32(reg(c, a1) + 24u));
                                li(c, v1, reg(c, v1) + 8u);
                                li(c, v1, reg(c, a1) + reg(c, v1));
                                li(c, v1, reg(c, v1) + 8u);
                                c.budget -= 7;
                                li(c, a1, reg(c, v0) + reg(c, v1));
                            } else {
                                c.r[a1].d[0] = 0ull;
                                c.budget -= 1;
                            }
                            c.budget -= 2;
                            CALL(fn::call_0014cc40_0014d3d0_0014CC40, 0x0018FA18u);
                            li(c, a0, 224u);
                            c.budget -= 1;
                        }
                    }
                    c.budget -= 2;
                    CALL(fn::operator_new_00100590, 0x0018FA24u);
                    c.budget -= 2;
                    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0];
                        if (!t) {
                            c.r[a0].d[0] = c.r[s2].d[0];
                            c.budget -= 3;
                            li(c, a1, 1u); CALL(fn::sprite_group_construct_with_list_192_0014A380, 0x0018FA38u);
                        }
                    }
                    li(c, a0, 224u);
                    c.budget -= 3;
                    st32(reg(c, s0) + 88u, reg(c, s2)); CALL(fn::operator_new_00100590, 0x0018FA44u);
                    c.budget -= 2;
                    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0];
                        if (!t) {
                            c.r[a0].d[0] = c.r[s2].d[0];
                            c.budget -= 3;
                            li(c, a1, 1u); CALL(fn::sprite_group_construct_with_list_192_0014A380, 0x0018FA58u);
                        }
                    }
                    st32(reg(c, s0) + 108u, reg(c, s2));
                    li(c, a1, 4u);
                    li(c, s3, ld32(reg(c, s0) + 88u));
                    li(c, s2, ld32(reg(c, s0) + 108u));
                    c.budget -= 6;
                    c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::object_init_arrays_from_count_0014A0B0, 0x0018FA70u);
                    c.budget -= 2;
                    { const bool t = c.r[s1].sd[0] < 0; c.r[a1].d[0] = c.r[s1].d[0];
                        if (t) {
                            li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                            c.r[v1].d[0] = ld16(reg(c, v0) + 1424u);
                            c.budget -= 4;
                            { const bool t = 0ull == 0ull; li(c, a1, reg(c, s1) + reg(c, v1));  if (t) { YIELD_AT(0x0018FA90u); goto L_0018FA90; } }
                        }
                    }
                    li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                    c.r[a0].d[0] = ld16(reg(c, v0) + 1424u);
                    c.r[v1].d[0] = c.r[s1].sd[0] < c.r[a0].sd[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    if (c.r[v1].d[0] == 0ull) {
                        li(c, a1, reg(c, s1) - reg(c, a0));
                        c.budget -= 1;
                    }
L_0018FA90:;
                    li(c, a3, ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida));
                    c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
                    li(c, a0, reg(c, v1) << 1);
                    li(c, a1, reg(c, v0) + reg(c, a0));
                    c.r[v1].sd[0] = sx(0x00460000u);
                    c.r[t0].sd[0] = i16(ld16(reg(c, a1) + 1428u));
                    li(c, v1, reg(c, v1) + 23952u);
                    c.r[a0].d[0] = c.r[s2].d[0];
                    li(c, a2, reg(c, a3) << 2);
                    li(c, a3, reg(c, a2) + reg(c, a3));
                    li(c, a2, reg(c, a3) << 2);
                    li(c, a2, reg(c, a3) + reg(c, a2));
                    li(c, a1, 4u);
                    li(c, a2, reg(c, a2) + reg(c, t0));
                    li(c, a2, reg(c, a2) << 1);
                    li(c, v1, reg(c, v1) + reg(c, a2));
                    c.r[v1].d[0] = ld16(reg(c, v1));
                    li(c, v1, reg(c, v1) << 2);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, v0, ld32(reg(c, v0) + 796u));
                    c.budget -= 22;
                    st32(reg(c, s3) + 184u, reg(c, v0)); CALL(fn::object_init_arrays_from_count_0014A0B0, 0x0018FAE8u);
                    c.budget -= 2;
                    if (c.r[s1].sd[0] < 0) {
                        li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                        c.r[v1].d[0] = ld16(reg(c, v0) + 1424u);
                        c.budget -= 4;
                        { const bool t = 0ull == 0ull; li(c, s1, reg(c, s1) + reg(c, v1));  if (t) { YIELD_AT(0x0018FB08u); goto L_0018FB08; } }
                    }
                    li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                    c.r[a0].d[0] = ld16(reg(c, v0) + 1424u);
                    c.r[v1].d[0] = c.r[s1].sd[0] < c.r[a0].sd[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    if (c.r[v1].d[0] == 0ull) {
                        li(c, s1, reg(c, s1) - reg(c, a0));
                        c.budget -= 1;
                    }
L_0018FB08:;
                    c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
                    c.r[a2].sd[0] = sx(0x00460000u);
                    li(c, v1, reg(c, v1) << 1);
                    li(c, a3, ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida));
                    li(c, v1, reg(c, v0) + reg(c, v1));
                    li(c, a2, reg(c, a2) + 23952u);
                    c.r[t0].sd[0] = i16(ld16(reg(c, v1) + 1428u));
                    c.f[0] = reg(c, s4);
                    c.r[a0].d[0] = c.r[s3].d[0];
                    c.f[2] = fp::cvt_s_w(c.f[0]);
                    c.r[v1].sd[0] = sx(f32(0.25f));
                    c.f[3] = reg(c, v1);
                    c.f[0] = 0u;
                    c.r[v1].sd[0] = sx(f32(1.0f));
                    c.f[1] = reg(c, v1);
                    li(c, v1, reg(c, a3) << 2);
                    li(c, a3, reg(c, v1) + reg(c, a3));
                    li(c, v1, reg(c, a3) << 2);
                    li(c, v1, reg(c, a3) + reg(c, v1));
                    li(c, v1, reg(c, v1) + reg(c, t0));
                    li(c, v1, reg(c, v1) << 1);
                    li(c, v1, reg(c, a2) + reg(c, v1));
                    c.r[v1].d[0] = ld16(reg(c, v1));
                    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                    c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[2]);
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                    li(c, v1, reg(c, v1) << 2);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, v0, ld32(reg(c, v0) + 796u));
                    st32(reg(c, s2) + 184u, reg(c, v0));
                    st32(reg(c, s0) + 128u, c.f[0]);
                    st32(reg(c, s0) + 148u, reg(c, s4));
                    li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                    c.f[12] = ld32(reg(c, s0) + 128u);
                    c.r[a3].d[0] = ld8(reg(c, s6));
                    li(c, a2, ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida));
                    c.f[13] = ld32(reg(c, v0) + 1328u);
                    c.budget -= 39;
                    c.r[a1].d[0] = c.r[s2].d[0]; CALL(fn::menu_sprites_layout_by_depth_position_00191B50, 0x0018FBA4u);
                    li(c, s4, reg(c, s4) + 1u);
                    c.r[v0].d[0] = c.r[s4].sd[0] < 5ll ? 1ull : 0ull;
                    c.budget -= 4;
                    again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
                    if (again) { YIELD_AT(0x0018F7DCu); }
                } while (again); }
                c.budget -= 2;
                li(c, a0, 1552u); CALL(fn::operator_new_array_00100480, 0x0018FBBCu);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
                    if (t) {
                        c.r[a1].sd[0] = sx(0x00150000u);
                        c.r[a2].sd[0] = sx(0x00150000u);
                        c.r[a0].d[0] = c.r[s0].d[0];
                        li(c, a1, reg(c, a1) - 10816u);
                        li(c, a2, reg(c, a2) - 10912u);
                        li(c, a3, 64u);
                        c.budget -= 8;
                        li(c, t0, 24u); CALL(fn::construct_new_array_001022A0, 0x0019099Cu);
                        c.budget -= 2;
                        c.r[s0].d[0] = c.r[v0].d[0];
                        YIELD_AT(0x0018FBC4u);
                    }
                }
                st32(reg(c, s5) + menu_texturas_mezcladas::arreglo_texturas, reg(c, s0));
                c.r[s1].d[0] = 0ull;
                c.r[s0].d[0] = 0ull;
                c.budget -= 3;
                { bool again;
                do {
                    c.budget -= 2;
                    { const bool t = c.r[s1].sd[0] < 0; c.r[a1].d[0] = c.r[s1].d[0];
                        if (t) {
                            li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                            c.r[v1].d[0] = ld16(reg(c, v0) + 1424u);
                            c.budget -= 4;
                            { const bool t = 0ull == 0ull; li(c, a1, reg(c, s1) + reg(c, v1));  if (t) { YIELD_AT(0x0018FBF0u); goto L_0018FBF0; } }
                        }
                    }
                    li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                    c.r[a0].d[0] = ld16(reg(c, v0) + 1424u);
                    c.r[v1].d[0] = c.r[s1].sd[0] < c.r[a0].sd[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    if (c.r[v1].d[0] == 0ull) {
                        li(c, a1, reg(c, s1) - reg(c, a0));
                        c.budget -= 1;
                    }
L_0018FBF0:;
                    li(c, t1, ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida));
                    c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
                    li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::arreglo_texturas));
                    li(c, v1, reg(c, v1) << 1);
                    li(c, a2, ld32(reg(c, v0) + 1264u));
                    li(c, v1, reg(c, v0) + reg(c, v1));
                    c.r[t0].d[0] = 0ull;
                    c.r[t2].sd[0] = i16(ld16(reg(c, v1) + 1428u));
                    li(c, a1, reg(c, t1) << 2);
                    li(c, t1, reg(c, a1) + reg(c, t1));
                    li(c, a0, reg(c, a0) + reg(c, s0));
                    li(c, a1, reg(c, t1) << 2);
                    li(c, a1, reg(c, t1) + reg(c, a1));
                    c.r[v1].sd[0] = sx(0x00460000u);
                    li(c, a1, reg(c, a1) + reg(c, t2));
                    li(c, v1, reg(c, v1) + 23952u);
                    li(c, a1, reg(c, a1) << 1);
                    li(c, v1, reg(c, v1) + reg(c, a1));
                    c.r[v1].d[0] = ld16(reg(c, v1));
                    li(c, v1, reg(c, v1) << 2);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, a1, ld32(reg(c, v0) + 12u));
                    c.budget -= 24;
                    c.r[a3].d[0] = c.r[a0].d[0]; CALL(fn::texture_setup_from_tim_header_0014CD50, 0x0018FC50u);
                    li(c, s1, reg(c, s1) + 1u);
                    c.r[v1].d[0] = c.r[s1].sd[0] < 24ll ? 1ull : 0ull;
                    c.budget -= 4;
                    again = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 64u);
                    if (again) { YIELD_AT(0x0018FBD0u); }
                } while (again); }
                li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::indice_elegido));
                li(c, v1, 0u - 1u);
                st32(reg(c, s5) + menu_texturas_mezcladas::indice_imagen_mostrada, reg(c, a0));
                st32(reg(c, s5) + menu_texturas_mezcladas::copia_indice_imagen, reg(c, a0));
                st8(reg(c, s5) + menu_texturas_mezcladas::usar_imagen_forzada, u8(0u));
                st32(reg(c, s5) + menu_texturas_mezcladas::indice_imagen_forzada, reg(c, v1));
                c.r[v1].d[0] = ld16(reg(c, s5));
                li(c, v1, reg(c, v1) + 1u);
                c.budget -= 10;
                st16(reg(c, s5), u16(reg(c, v1)));
                c.budget -= 2;
                c.r[ra].d[0] = ld64(sp0 + 112u);
                ld128(align16(sp0 + 96u), c.r[s6]);
                ld128(align16(sp0 + 80u), c.r[s5]);
                ld128(align16(sp0 + 64u), c.r[s4]);
                ld128(align16(sp0 + 48u), c.r[s3]);
                ld128(align16(sp0 + 32u), c.r[s2]);
                ld128(align16(sp0 + 16u), c.r[s1]);
                ld128(align16(sp0), c.r[s0]);
                c.budget -= 9;
                RETURN_FRAME(240);
            }
            li(c, s2, sp0 + 192u);
            c.r[a0].d[0] = 0ull;
            c.r[v1].d[0] = c.r[s2].d[0];
            c.budget -= 3;
            { bool again;
            do {
                st32(reg(c, v1), reg(c, a0));
                li(c, v0, reg(c, a0) + 1u);
                st32(reg(c, v1) + 4u, reg(c, v0));
                li(c, v0, reg(c, a0) + 2u);
                st32(reg(c, v1) + 8u, reg(c, v0));
                li(c, v0, reg(c, a0) + 3u);
                st32(reg(c, v1) + 12u, reg(c, v0));
                li(c, v0, reg(c, a0) + 4u);
                st32(reg(c, v1) + 16u, reg(c, v0));
                li(c, a0, reg(c, a0) + 5u);
                c.r[v0].d[0] = c.r[a0].sd[0] < 10ll ? 1ull : 0ull;
                c.budget -= 13;
                again = c.r[v0].d[0] != 0ull; li(c, v1, reg(c, v1) + 20u);
                if (again) { YIELD_AT(0x0018FC94u); }
            } while (again); }
            li(c, a0, sp0 + 192u);
            li(c, a2, 10u);
            c.budget -= 4;
            c.r[a1].d[0] = c.r[a0].d[0]; CALL(fn::shuffle_list_00191480, 0x0018FCD8u);
            c.r[s4].d[0] = 0ull;
            c.r[s3].d[0] = c.r[s5].d[0];
            c.budget -= 2;
            { bool again;
            do {
                c.budget -= 2;
                li(c, a0, 64u); CALL(fn::operator_new_00100590, 0x0018FCE8u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
                    if (t) {
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::texture_construct_0014D5C0, 0x001909C0u);
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; st32(reg(c, s3) + 320u, reg(c, s0));  if (t) { YIELD_AT(0x0018FCF4u); goto L_0018FCF4; } }
                    }
                }
                st32(reg(c, s3) + 320u, reg(c, s0));
                c.budget -= 1;
L_0018FCF4:;
                li(c, a1, ld32(reg(c, s2)));
                c.budget -= 3;
                if (c.r[a1].sd[0] < 0) {
                    li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                    c.r[v1].d[0] = ld16(reg(c, v0) + 1424u);
                    c.budget -= 4;
                    li(c, a1, reg(c, a1) + reg(c, v1));
                    YIELD_AT(0x0018FD18u);
                } else {
                    li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                    c.r[a0].d[0] = ld16(reg(c, v0) + 1424u);
                    c.r[v1].d[0] = c.r[a1].sd[0] < c.r[a0].sd[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    if (c.r[v1].d[0] == 0ull) {
                        li(c, a1, reg(c, a1) - reg(c, a0));
                        c.budget -= 1;
                    }
                }
                li(c, t2, ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida));
                c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
                li(c, v1, reg(c, v1) << 1);
                c.r[t1].sd[0] = sx(0x00460000u);
                li(c, a3, ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida));
                li(c, v1, reg(c, v0) + reg(c, v1));
                c.r[t4].sd[0] = i16(ld16(reg(c, v1) + 1428u));
                li(c, t1, reg(c, t1) + 23952u);
                li(c, a2, ld32(reg(c, v0) + 1264u));
                li(c, a0, ld32(reg(c, s3) + 320u));
                li(c, a1, reg(c, t2) << 2);
                li(c, t3, reg(c, a1) + reg(c, t2));
                li(c, a1, reg(c, a3) << 2);
                li(c, t2, reg(c, t3) << 2);
                li(c, a1, reg(c, a1) + reg(c, a3));
                li(c, t2, reg(c, t3) + reg(c, t2));
                li(c, v1, reg(c, s4) + 200u);
                li(c, a1, reg(c, a1) << 1);
                li(c, t2, reg(c, t2) + reg(c, t4));
                li(c, a3, reg(c, v1) + reg(c, a1));
                li(c, v1, reg(c, t2) << 1);
                li(c, v1, reg(c, t1) + reg(c, v1));
                c.r[v1].d[0] = ld16(reg(c, v1));
                li(c, v1, reg(c, v1) << 2);
                li(c, v0, reg(c, v0) + reg(c, v1));
                li(c, a1, ld32(reg(c, v0) + 12u));
                c.budget -= 28;
                c.r[t0].d[0] = 0ull; CALL(fn::texture_setup_from_tim_header_0014CD50, 0x0018FD88u);
                c.budget -= 2;
                li(c, a0, 224u); CALL(fn::operator_new_00100590, 0x0018FD90u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];
                    if (!t) {
                        c.r[a0].d[0] = c.r[s0].d[0];
                        c.budget -= 3;
                        li(c, a1, 1u); CALL(fn::sprite_group_construct_with_list_192_0014A380, 0x0018FDA4u);
                    }
                }
                li(c, a0, 224u);
                c.budget -= 3;
                st32(reg(c, s3) + 360u, reg(c, s0)); CALL(fn::operator_new_00100590, 0x0018FDB0u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
                    if (t) {
                        c.r[a0].d[0] = c.r[s0].d[0];
                        c.budget -= 3;
                        li(c, a1, 1u); CALL(fn::sprite_group_construct_with_list_192_0014A380, 0x001909E4u);
                        c.budget -= 2;
                        st32(reg(c, s3) + 400u, reg(c, s0));
                        YIELD_AT(0x0018FDBCu);
                    } else {
                        st32(reg(c, s3) + 400u, reg(c, s0));
                        c.budget -= 1;
                    }
                }
                li(c, v0, ld32(reg(c, s2)));
                c.r[at].d[0] = c.r[v0].sd[0] < 24ll ? 1ull : 0ull;
                c.budget -= 4;
                { const bool t = c.r[at].d[0] == 0ull; li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                    if (t) {
                        c.budget -= 2;
                        c.r[v0].d[0] = 1ull;
                        YIELD_AT(0x0018FE04u);
                    } else {
                        li(c, v1, reg(c, v0) << 2);
                        c.r[v0].sd[0] = sx(0x00460000u);
                        li(c, v0, reg(c, v0) + 23104u);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        li(c, v1, ld32(reg(c, v0)));
                        c.budget -= 7;
                        if (c.r[v1].d[0] == 0ull) {
                            c.budget -= 2;
                            c.r[v0].d[0] = 1ull;
                            YIELD_AT(0x0018FE04u);
                        } else {
                            li(c, v0, ld32(reg(c, a0) + 1380u));
                            c.r[v0].d[0] = c.r[v0].d[0] & c.r[v1].d[0];
                            c.budget -= 4;
                            if (c.r[v0].d[0] != 0ull) {
                                c.budget -= 2;
                                c.r[v0].d[0] = 1ull;
                            } else {
                                c.r[v0].d[0] = 0ull;
                                c.budget -= 1;
                            }
                        }
                    }
                }
                li(c, s6, reg(c, s5) + reg(c, s4));
                li(c, a1, 4u);
                st8(reg(c, s6) + 440u, u8(reg(c, v0)));
                li(c, s1, ld32(reg(c, s3) + 360u));
                li(c, s0, ld32(reg(c, s3) + 400u));
                c.budget -= 7;
                c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::object_init_arrays_from_count_0014A0B0, 0x0018FE20u);
                li(c, v0, ld32(reg(c, s3) + 320u));
                c.r[a0].d[0] = c.r[s0].d[0];
                li(c, a1, 4u);
                c.budget -= 5;
                st32(reg(c, s1) + 184u, reg(c, v0)); CALL(fn::object_init_arrays_from_count_0014A0B0, 0x0018FE34u);
                c.f[0] = reg(c, s4);
                c.r[v0].sd[0] = sx(f32(-0.25f));
                li(c, v1, ld32(reg(c, s3) + 320u));
                c.f[1] = reg(c, v0);
                c.f[0] = fp::cvt_s_w(c.f[0]);
                c.r[a0].d[0] = c.r[s1].d[0];
                st32(reg(c, s0) + 184u, reg(c, v1));
                c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
                st32(reg(c, s3) + 452u, c.f[0]);
                li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                c.f[12] = ld32(reg(c, s3) + 452u);
                c.r[a3].d[0] = ld8(reg(c, s6) + 168u);
                li(c, a2, ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida));
                c.f[13] = ld32(reg(c, v0) + 1328u);
                c.budget -= 17;
                c.r[a1].d[0] = c.r[s0].d[0]; CALL(fn::menu_sprites_layout_by_depth_position_00191B50, 0x0018FE78u);
                li(c, t9, ld32(reg(c, s1) + 8u));
                li(c, t9, ld32(reg(c, t9) + 36u));
                c.budget -= 4;
                c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x0018FE88u);
                li(c, s4, reg(c, s4) + 1u);
                li(c, s3, reg(c, s3) + 4u);
                c.r[v1].d[0] = c.r[s4].sd[0] < 10ll ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull; li(c, s2, reg(c, s2) + 4u);
                if (again) { YIELD_AT(0x0018FCE0u); }
            } while (again); }
            li(c, v1, 5u);
            c.budget -= 3;
            st16(reg(c, s5), u16(reg(c, v1)));
            c.budget -= 2;
            c.r[ra].d[0] = ld64(sp0 + 112u);
            ld128(align16(sp0 + 96u), c.r[s6]);
            ld128(align16(sp0 + 80u), c.r[s5]);
            ld128(align16(sp0 + 64u), c.r[s4]);
            ld128(align16(sp0 + 48u), c.r[s3]);
            ld128(align16(sp0 + 32u), c.r[s2]);
            ld128(align16(sp0 + 16u), c.r[s1]);
            ld128(align16(sp0), c.r[s0]);
            c.budget -= 9;
            RETURN_FRAME(240);
        }
        c.budget -= 2;
        CALL(fn::fade_pairs_001912D0, 0x0018FF94u);
        li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::caja_ventana));
        c.r[v0].sd[0] = sx(0x00510000u);
        li(c, t9, ld32(reg(c, a0)));
        li(c, t9, ld32(reg(c, t9) + 20u));
        c.budget -= 6;
        c.f[12] = ld32(reg(c, v0) + 5904u); VCALL(0x0018FFACu);
        c.r[s1].d[0] = 0ull;
        c.r[s0].d[0] = c.r[s5].d[0];
        c.budget -= 2;
        { bool again;
        do {
            li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::caja_ventana));
            li(c, t9, ld32(reg(c, a0)));
            li(c, t9, ld32(reg(c, t9) + 96u));
            c.budget -= 5;
            VCALL(0x0018FFC8u);
            c.r[v0].sd[0] = sx(f32(100.0f));
            c.r[v1].sd[0] = sx(f32(0.25f));
            c.f[1] = reg(c, v0);
            c.f[2] = reg(c, s1);
            c.f[4] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
            c.r[v0].sd[0] = sx(f32(1.0f));
            li(c, s1, reg(c, s1) + 1u);
            c.f[1] = reg(c, v0);
            c.f[0] = 0u;
            c.f[2] = fp::cvt_s_w(c.f[2]);
            c.r[v0].d[0] = c.r[s1].sd[0] < 5ll ? 1ull : 0ull;
            c.f[3] = reg(c, v1);
            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[2]);
            c.budget -= 14;
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[4]);
            st32(reg(c, s0) + 128u, c.f[0]);
            c.budget -= 4;
            again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
            if (again) { YIELD_AT(0x0018FFB4u); }
        } while (again); }
        li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::caja_ventana));
        c.budget -= 1;
        li(c, t9, ld32(reg(c, a0)));
        c.budget -= 1;
        li(c, t9, ld32(reg(c, t9) + 136u));
        c.budget -= 3;
        VCALL(0x00190024u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.r[v0].sd[0] = sx(f32(1.0f));
            c.r[v1].sd[0] = sx(f32(0.75f));
            st32(reg(c, s5) + menu_texturas_mezcladas::profundidad_tarjeta_1, reg(c, v0));
            c.r[s1].d[0] = 0ull;
            st32(reg(c, s5) + menu_texturas_mezcladas::profundidad_tarjeta_2, reg(c, v1));
            c.r[v0].sd[0] = sx(f32(0.5f));
            st32(reg(c, s5) + menu_texturas_mezcladas::profundidad_tarjeta_3, reg(c, v0));
            c.r[v1].sd[0] = sx(f32(0.25f));
            st32(reg(c, s5) + menu_texturas_mezcladas::profundidad_tarjeta_4, reg(c, v1));
            li(c, v0, 1u);
            st32(reg(c, s5) + menu_texturas_mezcladas::profundidad_tarjeta_5, 0u);
            c.r[s0].d[0] = c.r[s5].d[0];
            st8(reg(c, s5) + 192u, u8(reg(c, v0)));
            st32(reg(c, s5) + menu_texturas_mezcladas::fase_giro_tarjetas, fase_tarjetas::reposo);
            st32(reg(c, s5) + menu_texturas_mezcladas::estado_vista_previa, reg(c, v0));
            c.budget -= 15;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s0) + 360u));
                c.budget -= 3;
                li(c, a0, ld32(reg(c, v0) + 12u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x00190A44u);
                li(c, v1, 1u);
                c.budget -= 3;
                if (c.r[v0].d[0] == c.r[v1].d[0]) {
                    li(c, a0, ld32(reg(c, s0) + 360u));
                    li(c, t9, ld32(reg(c, a0) + 8u));
                    li(c, t9, ld32(reg(c, t9) + 44u));
                    c.budget -= 5;
                    VCALL(0x00190A64u);
                    c.budget -= 1;
                }
                li(c, v0, ld32(reg(c, s0) + 400u));
                c.budget -= 3;
                li(c, a0, ld32(reg(c, v0) + 12u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x00190A74u);
                li(c, v1, 1u);
                c.budget -= 3;
                if (c.r[v0].d[0] == c.r[v1].d[0]) {
                    li(c, a0, ld32(reg(c, s0) + 400u));
                    li(c, t9, ld32(reg(c, a0) + 8u));
                    li(c, t9, ld32(reg(c, t9) + 44u));
                    c.budget -= 5;
                    VCALL(0x00190AB0u);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x00190A80u); goto L_00190A80; } }
                }
L_00190A80:;
                li(c, s1, reg(c, s1) + 1u);
                c.r[v0].d[0] = c.r[s1].sd[0] < 10ll ? 1ull : 0ull;
                c.budget -= 4;
                again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
                if (again) { YIELD_AT(0x00190A38u); }
            } while (again); }
            li(c, v0, 100u);
            c.budget -= 3;
            st16(reg(c, s5), u16(reg(c, v0)));
            YIELD_AT(0x0019002Cu);
        }
        c.r[s0].d[0] = 0ull;
        c.r[s1].d[0] = c.r[s5].d[0];
        c.budget -= 2;
        { bool again;
        do {
            li(c, v1, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
            li(c, v0, reg(c, s5) + reg(c, s0));
            c.f[12] = ld32(reg(c, s1) + 128u);
            c.budget -= 3;
            li(c, a0, ld32(reg(c, s1) + 88u));
            li(c, a1, ld32(reg(c, s1) + 108u));
            li(c, a2, ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida));
            c.f[13] = ld32(reg(c, v1) + 1328u);
            c.budget -= 6;
            c.r[a3].d[0] = ld8(reg(c, v0) + 168u); CALL(fn::menu_sprites_layout_by_depth_position_00191B50, 0x00190058u);
            li(c, a0, ld32(reg(c, s1) + 88u));
            li(c, t9, ld32(reg(c, a0) + 8u));
            li(c, t9, ld32(reg(c, t9) + 36u));
            c.budget -= 5;
            VCALL(0x0019006Cu);
            li(c, a0, ld32(reg(c, s1) + 108u));
            li(c, t9, ld32(reg(c, a0) + 8u));
            li(c, t9, ld32(reg(c, t9) + 36u));
            c.budget -= 5;
            VCALL(0x00190080u);
            li(c, s0, reg(c, s0) + 1u);
            c.r[v1].d[0] = c.r[s0].sd[0] < 5ll ? 1ull : 0ull;
            c.budget -= 4;
            again = c.r[v1].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);
            if (again) { YIELD_AT(0x00190034u); }
        } while (again); }
        c.budget -= 2;
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 112u);
        ld128(align16(sp0 + 96u), c.r[s6]);
        ld128(align16(sp0 + 80u), c.r[s5]);
        ld128(align16(sp0 + 64u), c.r[s4]);
        ld128(align16(sp0 + 48u), c.r[s3]);
        ld128(align16(sp0 + 32u), c.r[s2]);
        ld128(align16(sp0 + 16u), c.r[s1]);
        ld128(align16(sp0), c.r[s0]);
        c.budget -= 9;
        RETURN_FRAME(240);
    }
    li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::fase_giro_tarjetas));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_00190AB8; } }
L_001900A4:;
    li(c, v1, ld32(reg(c, s5) + menu_texturas_mezcladas::fase_giro_tarjetas));
    li(c, v0, fase_tarjetas::rota_adelante);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00190BE8; } }
    li(c, v0, fase_tarjetas::rota_atras);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].d[0] = ld8(reg(c, s5) + menu_texturas_mezcladas::imagen_entrante_cargada);
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.r[a1].d[0] = 0ull;
            c.r[a0].d[0] = c.r[s5].d[0];
            li(c, v1, 1u);
            c.budget -= 3;
            for (;;) {
                li(c, v0, ld32(reg(c, a0) + 148u));
                c.budget -= 3;
                if (c.r[v0].d[0] == c.r[v1].d[0]) {
                    c.budget -= 2;
                    li(c, v0, reg(c, a1) << 2);
                } else {
                    li(c, a1, reg(c, a1) + 1u);
                    c.r[v0].d[0] = c.r[a1].sd[0] < 5ll ? 1ull : 0ull;
                    c.budget -= 4;
                    { const bool t = c.r[v0].d[0] != 0ull; li(c, a0, reg(c, a0) + 4u); if (t) { YIELD_AT(0x001900D8u); continue; } }
                    c.r[a1].d[0] = 0ull;
                    li(c, v0, reg(c, a1) << 2);
                    c.budget -= 2;
                }
                break;
            }
            li(c, a2, ld32(reg(c, s5) + menu_texturas_mezcladas::indice_elegido));
            li(c, v0, reg(c, v0) + reg(c, s5));
            li(c, v0, ld32(reg(c, v0) + 88u));
            c.budget -= 5;
            { const bool t = c.r[a2].sd[0] < 0; li(c, a0, ld32(reg(c, v0) + 184u));
                if (t) {
                    li(c, a1, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                    c.r[v0].d[0] = ld16(reg(c, a1) + 1424u);
                    c.budget -= 4;
                    li(c, a2, reg(c, a2) + reg(c, v0));
                    YIELD_AT(0x00190130u);
                } else {
                    li(c, a1, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                    c.r[v1].d[0] = ld16(reg(c, a1) + 1424u);
                    c.r[v0].d[0] = c.r[a2].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    if (c.r[v0].d[0] == 0ull) {
                        li(c, a2, reg(c, a2) - reg(c, v1));
                        c.budget -= 1;
                    }
                }
            }
            c.r[v0].d[0] = c.r[a2].d[0] & 65535ull;
            c.r[v1].sd[0] = sx(0x00460000u);
            li(c, v0, reg(c, v0) << 1);
            li(c, a2, ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida));
            li(c, a1, reg(c, v0) + reg(c, a1));
            li(c, v1, reg(c, v1) + 23952u);
            c.r[a3].sd[0] = i16(ld16(reg(c, a1) + 1428u));
            li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
            li(c, a1, reg(c, a2) << 2);
            li(c, a2, reg(c, a1) + reg(c, a2));
            li(c, a1, reg(c, a2) << 2);
            li(c, a1, reg(c, a2) + reg(c, a1));
            li(c, a1, reg(c, a1) + reg(c, a3));
            li(c, a1, reg(c, a1) << 1);
            li(c, v1, reg(c, v1) + reg(c, a1));
            c.r[v1].d[0] = ld16(reg(c, v1));
            li(c, v1, reg(c, v1) << 2);
            li(c, v0, reg(c, v1) + reg(c, v0));
            li(c, a1, ld32(reg(c, v0) + 12u));
            c.r[v0].d[0] = ld16(reg(c, a1) + 30u);
            c.budget -= 22;
            if (c.r[v0].d[0] != 0ull) {
                c.r[v1].d[0] = ld16(reg(c, a1) + 28u);
                li(c, v0, ld32(reg(c, a1) + 24u));
                li(c, v1, reg(c, v1) + 8u);
                li(c, v1, reg(c, a1) + reg(c, v1));
                li(c, v1, reg(c, v1) + 8u);
                c.budget -= 7;
                li(c, a1, reg(c, v0) + reg(c, v1));
            } else {
                c.r[a1].d[0] = 0ull;
                c.budget -= 1;
            }
            c.budget -= 2;
            CALL(fn::call_0014cc40_0014d3d0_0014CC40, 0x001901B0u);
            li(c, v0, 1u);
            st8(reg(c, s5) + menu_texturas_mezcladas::imagen_entrante_cargada, u8(reg(c, v0)));
            c.budget -= 2;
        }
        c.r[v0].sd[0] = sx(0x00510000u);
        c.f[1] = ld32(reg(c, v0) + 5904u);
        c.f[0] = ld32(reg(c, s5) + 176u);
        c.f[4] = ld32(reg(c, s5) + 316u);
        c.f[2] = 0u;
        c.r[v0].sd[0] = sx(f32(0.25f));
        c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[1]);
        c.f[3] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[3]));
        c.budget -= 13;
        { const bool t = !(c.fcr31 & kFpuCondition); st32(reg(c, s5) + 176u, c.f[0]);
            if (t) {
                st32(reg(c, s5) + 176u, c.f[3]);
                c.r[s1].d[0] = 0ull;
                c.r[s0].d[0] = c.r[s5].d[0];
                c.budget -= 3;
                { bool again;
                do {
                    li(c, v0, ld32(reg(c, s0) + 148u));
                    li(c, v0, reg(c, v0) - 1u);
                    c.budget -= 4;
                    { const bool t = c.r[v0].sd[0] >= 0; st32(reg(c, s0) + 148u, reg(c, v0));
                        if (!t) {
                            li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::indice_elegido));
                            li(c, a0, reg(c, v0) + 4u);
                            c.budget -= 4;
                            if (c.r[a0].sd[0] < 0) {
                                li(c, a3, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                                c.r[v0].d[0] = ld16(reg(c, a3) + 1424u);
                                c.budget -= 4;
                                { const bool t = 0ull == 0ull; li(c, a0, reg(c, a0) + reg(c, v0));  if (t) { YIELD_AT(0x00190FCCu); goto L_00190FCC; } }
                            }
                            li(c, a3, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                            c.r[v1].d[0] = ld16(reg(c, a3) + 1424u);
                            c.r[v0].d[0] = c.r[a0].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                            c.budget -= 5;
                            if (c.r[v0].d[0] == 0ull) {
                                li(c, a0, reg(c, a0) - reg(c, v1));
                                c.budget -= 1;
                            }
L_00190FCC:;
                            c.r[v0].d[0] = c.r[a0].d[0] & 65535ull;
                            c.r[v1].sd[0] = sx(0x00460000u);
                            li(c, v0, reg(c, v0) << 1);
                            li(c, a1, ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida));
                            li(c, a0, reg(c, a3) + reg(c, v0));
                            li(c, v1, reg(c, v1) + 23952u);
                            c.r[a2].sd[0] = i16(ld16(reg(c, a0) + 1428u));
                            li(c, v0, ld32(reg(c, s0) + 88u));
                            li(c, a0, reg(c, a1) << 2);
                            li(c, a1, reg(c, a0) + reg(c, a1));
                            li(c, a0, reg(c, a1) << 2);
                            li(c, a0, reg(c, a1) + reg(c, a0));
                            li(c, a0, reg(c, a0) + reg(c, a2));
                            li(c, a0, reg(c, a0) << 1);
                            li(c, v1, reg(c, v1) + reg(c, a0));
                            c.r[a1].d[0] = ld16(reg(c, v1));
                            li(c, v1, reg(c, a1) << 2);
                            li(c, v1, reg(c, a3) + reg(c, v1));
                            li(c, v1, ld32(reg(c, v1) + 796u));
                            st32(reg(c, v0) + 184u, reg(c, v1));
                            li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                            li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::indice_elegido));
                            c.r[v1].d[0] = ld16(reg(c, a0) + 1424u);
                            li(c, a2, reg(c, v0) + 4u);
                            c.r[v0].d[0] = c.r[a2].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                            c.budget -= 27;
                            if (c.r[v0].d[0] == 0ull) {
                                li(c, a2, reg(c, a2) - reg(c, v1));
                                c.budget -= 1;
                            }
                            c.r[v0].d[0] = c.r[a2].d[0] & 65535ull;
                            li(c, v0, reg(c, v0) << 1);
                            li(c, v0, reg(c, a0) + reg(c, v0));
                            c.r[v0].sd[0] = i16(ld16(reg(c, v0) + 1428u));
                            c.r[at].d[0] = c.r[v0].sd[0] < 24ll ? 1ull : 0ull;
                            c.budget -= 7;
                            if (c.r[at].d[0] == 0ull) {
                                c.budget -= 2;
                                { const bool t = 0ull == 0ull; c.r[a0].d[0] = 1ull;  if (t) { YIELD_AT(0x00191090u); goto L_00191090; } }
                            }
                            li(c, v1, reg(c, v0) << 2);
                            c.r[v0].sd[0] = sx(0x00460000u);
                            li(c, v0, reg(c, v0) + 23104u);
                            li(c, v0, reg(c, v0) + reg(c, v1));
                            li(c, v1, ld32(reg(c, v0)));
                            c.budget -= 7;
                            if (c.r[v1].d[0] == 0ull) {
                                c.budget -= 2;
                                { const bool t = 0ull == 0ull; c.r[a0].d[0] = 1ull;  if (t) { YIELD_AT(0x00191090u); goto L_00191090; } }
                            }
                            li(c, v0, ld32(reg(c, a0) + 1380u));
                            c.r[v0].d[0] = c.r[v0].d[0] & c.r[v1].d[0];
                            c.budget -= 4;
                            if (c.r[v0].d[0] != 0ull) {
                                c.budget -= 2;
                                c.r[a0].d[0] = 1ull;
                            } else {
                                c.r[a0].d[0] = 0ull;
                                c.budget -= 1;
                            }
L_00191090:;
                            li(c, v0, reg(c, s5) + reg(c, s1));
                            li(c, v1, reg(c, a1) << 2);
                            st8(reg(c, v0) + 168u, u8(reg(c, a0)));
                            li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                            li(c, a0, ld32(reg(c, s0) + 88u));
                            li(c, v0, reg(c, v0) + reg(c, v1));
                            li(c, a1, ld32(reg(c, v0) + 404u));
                            c.budget -= 9;
                            li(c, a0, ld32(reg(c, a0) + 184u)); CALL(fn::call_0014cc40_0014d3d0_0014CC40, 0x001910B4u);
                            li(c, v0, 4u);
                            st32(reg(c, s0) + 148u, reg(c, v0));
                            c.budget -= 2;
                        }
                    }
                    li(c, s1, reg(c, s1) + 1u);
                    c.r[v0].d[0] = c.r[s1].sd[0] < 5ll ? 1ull : 0ull;
                    c.budget -= 4;
                    again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
                    if (again) { YIELD_AT(0x00190F94u); }
                } while (again); }
                li(c, v0, 40u);
                c.budget -= 3;
                st32(reg(c, s5) + menu_texturas_mezcladas::fase_giro_tarjetas, reg(c, v0));
                YIELD_AT(0x00190238u);
            } else {
                c.r[v1].sd[0] = sx(f32(1.0f));
                c.r[v0].sd[0] = sx(f32(1.25f));
                c.f[0] = reg(c, v1);
                c.r[a1].d[0] = 0ull;
                c.f[1] = reg(c, v0);
                c.r[a0].d[0] = c.r[s5].d[0];
                c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
                c.budget -= 7;
                { bool again;
                do {
                    c.f[2] = ld32(reg(c, a0) + 148u);
                    c.f[0] = ld32(reg(c, s5) + 176u);
                    c.f[2] = fp::cvt_s_w(c.f[2]);
                    c.f[2] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[2]);
                    c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
                    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
                    c.budget -= 8;
                    { const bool t = !(c.fcr31 & kFpuCondition); st32(reg(c, a0) + 128u, c.f[0]);
                        if (t) {
                            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                            c.budget -= 3;
                            { const bool t = 0ull == 0ull; st32(reg(c, a0) + 128u, c.f[0]);  if (t) { YIELD_AT(0x00190228u); goto L_00190228; } }
                        }
                    }
L_00190228:;
                    li(c, a1, reg(c, a1) + 1u);
                    c.r[v0].d[0] = c.r[a1].sd[0] < 5ll ? 1ull : 0ull;
                    c.budget -= 4;
                    again = c.r[v0].d[0] != 0ull; li(c, a0, reg(c, a0) + 4u);
                    if (again) { YIELD_AT(0x00190208u); }
                } while (again); }
            }
        }
    }
L_00190238:;
    li(c, v1, ld32(reg(c, s5) + menu_texturas_mezcladas::fase_giro_tarjetas));
    li(c, v0, fase_tarjetas::reordena_tarjetas);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].sd[0] = sx(f32(0.25f));
        c.f[0] = ld32(reg(c, s5) + menu_texturas_mezcladas::orden_tarjeta_1);
        c.f[3] = reg(c, v0);
        c.f[1] = 0u;
        c.r[v0].sd[0] = sx(f32(1.0f));
        c.f[2] = reg(c, v0);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        li(c, v0, 1u);
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
        c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[0]);
        st32(reg(c, s5) + menu_texturas_mezcladas::profundidad_tarjeta_1, c.f[0]);
        c.f[0] = ld32(reg(c, s5) + menu_texturas_mezcladas::orden_tarjeta_2);
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[0]);
        st32(reg(c, s5) + menu_texturas_mezcladas::profundidad_tarjeta_2, c.f[0]);
        c.f[0] = ld32(reg(c, s5) + menu_texturas_mezcladas::orden_tarjeta_3);
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[0]);
        st32(reg(c, s5) + menu_texturas_mezcladas::profundidad_tarjeta_3, c.f[0]);
        c.f[0] = ld32(reg(c, s5) + menu_texturas_mezcladas::orden_tarjeta_4);
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[0]);
        st32(reg(c, s5) + menu_texturas_mezcladas::profundidad_tarjeta_4, c.f[0]);
        c.f[0] = ld32(reg(c, s5) + menu_texturas_mezcladas::orden_tarjeta_5);
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[0]);
        st32(reg(c, s5) + menu_texturas_mezcladas::profundidad_tarjeta_5, c.f[0]);
        st32(reg(c, s5) + menu_texturas_mezcladas::estado_vista_previa, reg(c, v0));
        st32(reg(c, s5) + menu_texturas_mezcladas::fase_giro_tarjetas, fase_tarjetas::reposo);
        c.budget -= 35;
        st8(reg(c, s5) + 192u, u8(reg(c, v0)));
        YIELD_AT(0x00190248u);
    }
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s5].d[0];
    c.budget -= 2;
    { bool again;
    do {
        li(c, v1, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
        li(c, v0, reg(c, s5) + reg(c, s1));
        c.f[12] = ld32(reg(c, s0) + 128u);
        li(c, a0, ld32(reg(c, s0) + 88u));
        li(c, a1, ld32(reg(c, s0) + 108u));
        li(c, a2, ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida));
        c.f[13] = ld32(reg(c, v1) + 1328u);
        c.budget -= 9;
        c.r[a3].d[0] = ld8(reg(c, v0) + 168u); CALL(fn::menu_sprites_layout_by_depth_position_00191B50, 0x00190274u);
        li(c, a0, ld32(reg(c, s0) + 88u));
        li(c, t9, ld32(reg(c, a0) + 8u));
        li(c, t9, ld32(reg(c, t9) + 36u));
        c.budget -= 5;
        VCALL(0x00190288u);
        li(c, a0, ld32(reg(c, s0) + 108u));
        li(c, t9, ld32(reg(c, a0) + 8u));
        li(c, t9, ld32(reg(c, t9) + 36u));
        c.budget -= 5;
        VCALL(0x0019029Cu);
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 5ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { YIELD_AT(0x00190250u); }
    } while (again); }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::mode_preview_scale_001917C0, 0x001902B4u);
    c.budget -= 2;
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 112u);
    ld128(align16(sp0 + 96u), c.r[s6]);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 9;
    RETURN_FRAME(240);
L_001902BC:;
    c.r[a0].d[0] = 0ull;
    c.r[v1].d[0] = c.r[s5].d[0];
    c.budget -= 2;
    for (;;) {
        li(c, v0, ld32(reg(c, v1) + 148u));
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            li(c, v0, reg(c, a0) << 2);
        } else {
            li(c, a0, reg(c, a0) + 1u);
            c.r[v0].d[0] = c.r[a0].sd[0] < 5ll ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[v0].d[0] != 0ull; li(c, v1, reg(c, v1) + 4u); if (t) { YIELD_AT(0x001902C4u); continue; } }
            c.r[a0].d[0] = 0ull;
            li(c, v0, reg(c, a0) << 2);
            c.budget -= 2;
        }
        break;
    }
    c.r[s3].d[0] = 0ull;
    li(c, v0, reg(c, v0) + reg(c, s5));
    c.r[s2].d[0] = c.r[s5].d[0];
    li(c, v0, ld32(reg(c, v0) + 88u));
    li(c, s1, ld32(reg(c, v0) + 184u));
    st8(reg(c, s5) + 296u, u8(0u));
    c.budget -= 6;
    { bool again;
    do {
        c.f[2] = reg(c, s3);
        c.r[v0].sd[0] = sx(f32(60.0f));
        c.r[v1].sd[0] = sx(f32(5.0f));
        li(c, a0, 384u);
        c.f[2] = fp::cvt_s_w(c.f[2]);
        c.f[1] = reg(c, v0);
        c.f[0] = 0u;
        c.f[3] = reg(c, v1);
        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[2]);
        c.budget -= 12;
        st32(reg(c, s2) + 256u, c.f[0]); CALL(fn::operator_new_00100590, 0x00190338u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];
            if (!t) {
                c.r[a0].d[0] = c.r[s0].d[0];
                c.budget -= 3;
                li(c, a1, 1u); CALL(fn::sprite_construct_0014C240, 0x0019034Cu);
                c.budget -= 1;
            }
        }
        st32(reg(c, s2) + 216u, reg(c, s0));
        li(c, s0, ld32(reg(c, s2) + 216u));
        li(c, t9, ld32(reg(c, s0) + 8u));
        li(c, t9, ld32(reg(c, t9) + 20u));
        c.budget -= 6;
        c.r[a0].d[0] = c.r[s0].d[0]; VCALL(0x00190368u);
        st32(reg(c, s0) + 160u, reg(c, s1));
        st32(reg(c, s0) + 172u, 0u);
        st32(reg(c, s0) + 176u, 0u);
        c.r[v0].d[0] = ld16(reg(c, s1) + 52u);
        c.budget -= 6;
        if (c.r[v0].sd[0] >= 0) {
            c.f[0] = reg(c, v0);
            c.budget -= 3;
            c.f[0] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, reg(c, v0) >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
            c.budget -= 7;
        }
        st32(reg(c, s0) + 180u, c.f[0]);
        c.r[v0].d[0] = ld16(reg(c, s1) + 54u);
        c.budget -= 4;
        if (c.r[v0].sd[0] >= 0) {
            c.f[0] = reg(c, v0);
            c.budget -= 3;
            c.f[0] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, reg(c, v0) >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
            c.budget -= 7;
        }
        st32(reg(c, s0) + 184u, c.f[0]);
        c.r[a0].d[0] = c.r[s5].d[0];
        c.budget -= 4;
        c.r[a1].d[0] = c.r[s3].d[0]; CALL(fn::menu_sprite_pulse_scale_and_draw_001920F0, 0x001903F0u);
        li(c, a0, ld32(reg(c, s2) + 216u));
        li(c, t9, ld32(reg(c, a0) + 8u));
        li(c, t9, ld32(reg(c, t9) + 40u));
        c.budget -= 5;
        VCALL(0x00190404u);
        li(c, s3, reg(c, s3) + 1u);
        c.r[v0].d[0] = c.r[s3].sd[0] < 10ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s2, reg(c, s2) + 4u);
        if (again) { YIELD_AT(0x00190308u); }
    } while (again); }
    c.r[v0].d[0] = ld16(reg(c, s5));
    c.r[a0].d[0] = c.r[s5].d[0];
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 5;
    st16(reg(c, s5), u16(reg(c, v0))); CALL(fn::mode_preview_scale_001917C0, 0x00190428u);
    c.budget -= 2;
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 112u);
    ld128(align16(sp0 + 96u), c.r[s6]);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 9;
    RETURN_FRAME(240);
L_00190430:;
    c.r[s2].d[0] = 1ull;
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s5].d[0];
    c.budget -= 3;
    { bool again;
    do {
        c.r[a0].d[0] = c.r[s5].d[0];
        c.budget -= 3;
        c.r[a1].d[0] = c.r[s1].d[0]; CALL(fn::menu_sprite_pulse_scale_and_draw_001920F0, 0x00190448u);
        c.f[1] = ld32(reg(c, s0) + 256u);
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
        c.budget -= 6;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.r[s2].d[0] = 0ull;
            c.budget -= 2;
        }
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 10ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { YIELD_AT(0x0019043Cu); }
    } while (again); }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        c.r[s1].d[0] = 0ull;
        c.r[s0].d[0] = c.r[s5].d[0];
        c.budget -= 2;
        { bool again;
        do {
            li(c, a0, ld32(reg(c, s0) + 216u));
            li(c, t9, ld32(reg(c, a0) + 8u));
            li(c, t9, ld32(reg(c, t9) + 44u));
            c.budget -= 5;
            VCALL(0x0019049Cu);
            li(c, s1, reg(c, s1) + 1u);
            c.r[v0].d[0] = c.r[s1].sd[0] < 10ll ? 1ull : 0ull;
            c.budget -= 4;
            again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
            if (again) { YIELD_AT(0x00190488u); }
        } while (again); }
        c.r[v0].d[0] = ld16(reg(c, s5));
        li(c, v0, reg(c, v0) + 1u);
        st16(reg(c, s5), u16(reg(c, v0)));
        c.budget -= 3;
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::mode_preview_scale_001917C0, 0x001904C0u);
    c.budget -= 2;
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 112u);
    ld128(align16(sp0 + 96u), c.r[s6]);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 9;
    RETURN_FRAME(240);
L_001904C8:;
    c.r[s2].d[0] = 1ull;
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s5].d[0];
    c.budget -= 3;
    { bool again;
    do {
        li(c, v0, ld32(reg(c, s0) + 216u));
        li(c, a0, ld32(reg(c, v0) + 12u));
        li(c, t9, ld32(reg(c, a0) + 16u));
        li(c, t9, ld32(reg(c, t9) + 24u));
        c.budget -= 6;
        VCALL(0x001904ECu);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.r[s2].d[0] = 0ull;
            c.budget -= 1;
        }
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 10ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { YIELD_AT(0x001904D4u); }
    } while (again); }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        c.r[s1].d[0] = 0ull;
        c.r[s0].d[0] = c.r[s5].d[0];
        c.budget -= 2;
        { bool again;
        do {
            li(c, a0, ld32(reg(c, s0) + 216u));
            c.budget -= 3;
            if (c.r[a0].d[0] != 0ull) {
                li(c, t9, ld32(reg(c, a0) + 8u));
                li(c, t9, ld32(reg(c, t9) + 8u));
                c.budget -= 4;
                li(c, a1, 1u); VCALL(0x00190534u);
                c.budget -= 1;
            }
            li(c, s1, reg(c, s1) + 1u);
            st32(reg(c, s0) + 216u, 0u);
            c.r[v0].d[0] = c.r[s1].sd[0] < 10ll ? 1ull : 0ull;
            c.budget -= 5;
            again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
            if (again) { YIELD_AT(0x00190518u); }
        } while (again); }
        li(c, v0, 1u);
        st8(reg(c, s5) + 296u, u8(reg(c, v0)));
        c.r[v0].d[0] = ld16(reg(c, s5));
        li(c, v0, reg(c, v0) + 1u);
        st16(reg(c, s5), u16(reg(c, v0)));
        c.budget -= 5;
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::mode_preview_scale_001917C0, 0x00190568u);
    c.budget -= 2;
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 112u);
    ld128(align16(sp0 + 96u), c.r[s6]);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 9;
    RETURN_FRAME(240);
L_00190570:;
    c.r[s3].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s5].d[0];
    c.budget -= 2;
L_00190578:;
    c.r[v0].sd[0] = sx(f32(-50.0f));
    c.f[0] = reg(c, v0);
    li(c, s1, ld32(reg(c, s0) + 108u));
    li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
    c.f[1] = ld32(reg(c, v0) + 1328u);
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
    c.budget -= 8;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; li(c, s2, ld32(reg(c, s0) + 88u));  if (t) { goto L_00191194; } }
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s2) + 12u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x001905A0u);
    li(c, v1, 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        li(c, t9, ld32(reg(c, s2) + 8u));
        li(c, t9, ld32(reg(c, t9) + 40u));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0]; VCALL(0x001905BCu);
        c.budget -= 1;
    }
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s1) + 12u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x001905C8u);
    li(c, v1, 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        li(c, t9, ld32(reg(c, s1) + 8u));
        li(c, t9, ld32(reg(c, t9) + 40u));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x001905E4u);
        c.budget -= 1;
    }
L_001905E8:;
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s2) + 12u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x001905F0u);
    li(c, v1, 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, v1, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
        li(c, v0, reg(c, s5) + reg(c, s3));
        li(c, a2, ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida));
        c.r[a3].d[0] = ld8(reg(c, v0) + 168u);
        c.f[12] = ld32(reg(c, s0) + 128u);
        c.r[a0].d[0] = c.r[s2].d[0];
        c.budget -= 6;
        c.f[13] = ld32(reg(c, v1) + 1328u);
        c.budget -= 3;
        c.r[a1].d[0] = c.r[s1].d[0]; CALL(fn::menu_sprites_layout_by_depth_position_00191B50, 0x0019120Cu);
        li(c, t9, ld32(reg(c, s2) + 8u));
        li(c, t9, ld32(reg(c, t9) + 36u));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0]; VCALL(0x0019121Cu);
        li(c, t9, ld32(reg(c, s1) + 8u));
        li(c, t9, ld32(reg(c, t9) + 36u));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x0019122Cu);
        c.budget -= 2;
        YIELD_AT(0x00190600u);
    } else {
        c.budget -= 1;
    }
    li(c, s3, reg(c, s3) + 1u);
    c.r[v0].d[0] = c.r[s3].sd[0] < 5ll ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);  if (t) { YIELD_AT(0x00190578u); goto L_00190578; } }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::mode_preview_scale_001917C0, 0x00190618u);
    c.budget -= 2;
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 112u);
    ld128(align16(sp0 + 96u), c.r[s6]);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 9;
    RETURN_FRAME(240);
L_00190620:;
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s5].d[0];
    c.budget -= 2;
    { bool again;
    do {
        li(c, v0, ld32(reg(c, s0) + 216u));
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            c.budget -= 2;
            li(c, a0, ld32(reg(c, v0) + 12u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x0019063Cu);
            li(c, v1, 1u);
            c.budget -= 3;
            if (c.r[v0].d[0] == c.r[v1].d[0]) {
                li(c, a0, ld32(reg(c, s0) + 216u));
                li(c, t9, ld32(reg(c, a0) + 8u));
                li(c, t9, ld32(reg(c, t9) + 44u));
                c.budget -= 5;
                VCALL(0x0019065Cu);
                c.budget -= 1;
            }
        }
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 10ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { YIELD_AT(0x00190628u); }
    } while (again); }
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s5].d[0];
    c.budget -= 2;
    { bool again;
    do {
        li(c, v0, ld32(reg(c, s0) + 88u));
        c.budget -= 3;
        li(c, a0, ld32(reg(c, v0) + 12u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x00190684u);
        li(c, v1, 1u);
        c.budget -= 3;
        if (c.r[v0].d[0] == c.r[v1].d[0]) {
            li(c, a0, ld32(reg(c, s0) + 88u));
            li(c, t9, ld32(reg(c, a0) + 8u));
            li(c, t9, ld32(reg(c, t9) + 44u));
            c.budget -= 5;
            VCALL(0x001906A4u);
            c.budget -= 1;
        }
        li(c, v0, ld32(reg(c, s0) + 108u));
        c.budget -= 3;
        li(c, a0, ld32(reg(c, v0) + 12u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x001906B4u);
        li(c, v1, 1u);
        c.budget -= 3;
        if (c.r[v0].d[0] == c.r[v1].d[0]) {
            li(c, a0, ld32(reg(c, s0) + 108u));
            li(c, t9, ld32(reg(c, a0) + 8u));
            li(c, t9, ld32(reg(c, t9) + 44u));
            c.budget -= 5;
            VCALL(0x0019124Cu);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x001906C0u); goto L_001906C0; } }
        }
L_001906C0:;
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 5ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { YIELD_AT(0x00190678u); }
    } while (again); }
    li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, v0) + sprite_vertices_girados::puntero_base_virtual)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x001906DCu);
    li(c, v1, 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
        li(c, t9, ld32(reg(c, a0) + sprite_vertices_girados::tabla_virtual));
        li(c, t9, ld32(reg(c, t9) + 44u));
        c.budget -= 5;
        VCALL(0x001906FCu);
    }
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s5].d[0];
    c.budget -= 2;
    { bool again;
    do {
        li(c, v0, ld32(reg(c, s0) + 360u));
        c.budget -= 3;
        li(c, a0, ld32(reg(c, v0) + 12u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x00190710u);
        li(c, v1, 1u);
        c.budget -= 3;
        if (c.r[v0].d[0] == c.r[v1].d[0]) {
            li(c, a0, ld32(reg(c, s0) + 360u));
            li(c, t9, ld32(reg(c, a0) + 8u));
            li(c, t9, ld32(reg(c, t9) + 44u));
            c.budget -= 5;
            VCALL(0x00190730u);
        }
        li(c, v0, ld32(reg(c, s0) + 400u));
        c.budget -= 3;
        li(c, a0, ld32(reg(c, v0) + 12u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x0019073Cu);
        li(c, v1, 1u);
        c.budget -= 3;
        if (c.r[v0].d[0] == c.r[v1].d[0]) {
            li(c, a0, ld32(reg(c, s0) + 400u));
            li(c, t9, ld32(reg(c, a0) + 8u));
            li(c, t9, ld32(reg(c, t9) + 44u));
            c.budget -= 5;
            VCALL(0x0019126Cu);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x00190748u); goto L_00190748; } }
        }
L_00190748:;
        li(c, s1, reg(c, s1) + 1u);
        c.r[v1].d[0] = c.r[s1].sd[0] < 10ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { YIELD_AT(0x00190704u); }
    } while (again); }
    c.r[v1].d[0] = ld16(reg(c, s5));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    st16(reg(c, s5), u16(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 112u);
    ld128(align16(sp0 + 96u), c.r[s6]);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 9;
    RETURN_FRAME(240);
L_00190768:;
    c.r[s2].d[0] = 1ull;
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s5].d[0];
    c.budget -= 3;
    for (;;) {
        li(c, v0, ld32(reg(c, s0) + 88u));
        li(c, a0, ld32(reg(c, v0) + 12u));
        li(c, t9, ld32(reg(c, a0) + 16u));
        li(c, t9, ld32(reg(c, t9) + 24u));
        c.budget -= 6;
        VCALL(0x0019078Cu);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            c.r[s2].d[0] = 0ull;
        } else {
            li(c, v0, ld32(reg(c, s0) + 108u));
            li(c, a0, ld32(reg(c, v0) + 12u));
            li(c, t9, ld32(reg(c, a0) + 16u));
            li(c, t9, ld32(reg(c, t9) + 24u));
            c.budget -= 6;
            VCALL(0x001907B4u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00191278; } }
            li(c, s1, reg(c, s1) + 1u);
            c.r[v1].d[0] = c.r[s1].sd[0] < 5ll ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u); if (t) { YIELD_AT(0x00190774u); continue; } }
            c.budget -= 1;
        }
        break;
    }
L_001907D0:;
    c.budget -= 2;
    if (c.r[s2].d[0] == 0ull) {
        c.r[ra].d[0] = ld64(sp0 + 112u);
        c.budget -= 1;
        ld128(align16(sp0 + 96u), c.r[s6]);
        ld128(align16(sp0 + 80u), c.r[s5]);
        ld128(align16(sp0 + 64u), c.r[s4]);
        ld128(align16(sp0 + 48u), c.r[s3]);
        ld128(align16(sp0 + 32u), c.r[s2]);
        ld128(align16(sp0 + 16u), c.r[s1]);
        ld128(align16(sp0), c.r[s0]);
        c.budget -= 9;
        RETURN_FRAME(240);
    }
    c.r[s0].d[0] = 0ull;
    c.r[s1].d[0] = c.r[s5].d[0];
    c.budget -= 2;
L_001907E0:;
    li(c, v1, ld32(reg(c, s1) + 216u));
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_00191280; } }
    li(c, a0, ld32(reg(c, v1) + 12u));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 5;
    VCALL(0x00190800u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00191280; } }
    c.r[s2].d[0] = 0ull;
    c.budget -= 1;
L_0019080C:;
    c.budget -= 2;
    if (c.r[s2].d[0] == 0ull) {
        c.r[ra].d[0] = ld64(sp0 + 112u);
        c.budget -= 1;
        ld128(align16(sp0 + 96u), c.r[s6]);
        ld128(align16(sp0 + 80u), c.r[s5]);
        ld128(align16(sp0 + 64u), c.r[s4]);
        ld128(align16(sp0 + 48u), c.r[s3]);
        ld128(align16(sp0 + 32u), c.r[s2]);
        ld128(align16(sp0 + 16u), c.r[s1]);
        ld128(align16(sp0), c.r[s0]);
        c.budget -= 9;
        RETURN_FRAME(240);
    }
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s5].d[0];
    c.budget -= 2;
    for (;;) {
        li(c, v0, ld32(reg(c, s0) + 360u));
        li(c, a0, ld32(reg(c, v0) + 12u));
        li(c, t9, ld32(reg(c, a0) + 16u));
        li(c, t9, ld32(reg(c, t9) + 24u));
        c.budget -= 6;
        VCALL(0x00190834u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            c.r[s2].d[0] = 0ull;
        } else {
            li(c, v0, ld32(reg(c, s0) + 400u));
            li(c, a0, ld32(reg(c, v0) + 12u));
            li(c, t9, ld32(reg(c, a0) + 16u));
            li(c, t9, ld32(reg(c, t9) + 24u));
            c.budget -= 6;
            VCALL(0x0019085Cu);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00191298; } }
            li(c, s1, reg(c, s1) + 1u);
            c.r[v1].d[0] = c.r[s1].sd[0] < 10ll ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u); if (t) { YIELD_AT(0x0019081Cu); continue; } }
            c.budget -= 1;
        }
        break;
    }
L_00190878:;
    c.budget -= 2;
    if (c.r[s2].d[0] == 0ull) {
        c.r[ra].d[0] = ld64(sp0 + 112u);
        c.budget -= 1;
        ld128(align16(sp0 + 96u), c.r[s6]);
        ld128(align16(sp0 + 80u), c.r[s5]);
        ld128(align16(sp0 + 64u), c.r[s4]);
        ld128(align16(sp0 + 48u), c.r[s3]);
        ld128(align16(sp0 + 32u), c.r[s2]);
        ld128(align16(sp0 + 16u), c.r[s1]);
        ld128(align16(sp0), c.r[s0]);
        c.budget -= 9;
        RETURN_FRAME(240);
    }
    li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::grupo_sprites));
    li(c, a0, ld32(reg(c, v0) + sprite_vertices_girados::puntero_base_virtual));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 6;
    VCALL(0x00190898u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.r[ra].d[0] = ld64(sp0 + 112u);
        c.budget -= 1;
        ld128(align16(sp0 + 96u), c.r[s6]);
        ld128(align16(sp0 + 80u), c.r[s5]);
        ld128(align16(sp0 + 64u), c.r[s4]);
        ld128(align16(sp0 + 48u), c.r[s3]);
        ld128(align16(sp0 + 32u), c.r[s2]);
        ld128(align16(sp0 + 16u), c.r[s1]);
        ld128(align16(sp0), c.r[s0]);
        c.budget -= 9;
        RETURN_FRAME(240);
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::release_all_001923C0, 0x001908A8u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::call_136980_if_set_then_136cf0_00136940, 0x001908B0u);
    c.r[v1].d[0] = ld16(reg(c, s5));
    li(c, v1, reg(c, v1) + 1u);
    st16(reg(c, s5), u16(reg(c, v1)));
    c.budget -= 3;
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 112u);
    ld128(align16(sp0 + 96u), c.r[s6]);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 9;
    RETURN_FRAME(240);
L_00190AB8:;
    li(c, v0, 1u);
    st32(reg(c, s5) + menu_texturas_mezcladas::estado_vista_previa, reg(c, v0));
    st8(reg(c, s5) + menu_texturas_mezcladas::usar_imagen_forzada, u8(reg(c, v0)));
    li(c, a2, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
    li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::indice_imagen_forzada));
    c.r[v0].d[0] = ld16(reg(c, a2) + 1426u);
    c.budget -= 8;
    if (c.r[a0].d[0] != c.r[v0].d[0]) {
        li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::arreglo_texturas));
        li(c, v1, reg(c, a0) << 6);
        c.r[a1].d[0] = 0ull;
        c.r[a0].d[0] = c.r[s5].d[0];
        li(c, v1, reg(c, v0) + reg(c, v1));
        c.budget -= 5;
        for (;;) {
            li(c, v0, ld32(reg(c, a0) + 148u));
            c.budget -= 3;
            if (c.r[v0].d[0] == 0ull) {
                c.budget -= 2;
                li(c, v0, reg(c, a1) << 2);
            } else {
                li(c, a1, reg(c, a1) + 1u);
                c.r[v0].d[0] = c.r[a1].sd[0] < 5ll ? 1ull : 0ull;
                c.budget -= 4;
                { const bool t = c.r[v0].d[0] != 0ull; li(c, a0, reg(c, a0) + 4u); if (t) { YIELD_AT(0x00190AECu); continue; } }
                c.r[a1].d[0] = 0ull;
                li(c, v0, reg(c, a1) << 2);
                c.budget -= 2;
            }
            break;
        }
        li(c, v0, reg(c, v0) + reg(c, s5));
        li(c, v0, ld32(reg(c, v0) + 88u));
        st32(reg(c, v0) + 184u, reg(c, v1));
        c.budget -= 3;
        c.budget -= 2;
        { const bool t = 0ull == 0ull; st32(reg(c, s5) + menu_texturas_mezcladas::fase_giro_tarjetas, fase_tarjetas::reposo);  if (t) { YIELD_AT(0x001900A4u); goto L_001900A4; } }
    }
    c.budget -= 2;
    if (c.r[a0].sd[0] < 0) {
        li(c, a1, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
        c.r[v0].d[0] = ld16(reg(c, a1) + 1424u);
        c.budget -= 4;
        li(c, a0, reg(c, a0) + reg(c, v0));
        YIELD_AT(0x00190B4Cu);
    } else {
        li(c, a1, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
        c.r[v1].d[0] = ld16(reg(c, a1) + 1424u);
        c.r[v0].d[0] = c.r[a0].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
        c.budget -= 5;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, reg(c, a0) - reg(c, v1));
            c.budget -= 1;
        }
    }
    c.r[v0].d[0] = c.r[a0].d[0] & 65535ull;
    c.r[t0].d[0] = 0ull;
    li(c, v1, reg(c, v0) << 1);
    li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida));
    li(c, v1, reg(c, v1) + reg(c, a1));
    c.r[v0].sd[0] = sx(0x00460000u);
    c.r[a1].sd[0] = i16(ld16(reg(c, v1) + 1428u));
    li(c, v0, reg(c, v0) + 23952u);
    c.r[a3].d[0] = c.r[s5].d[0];
    li(c, v1, reg(c, a0) << 2);
    li(c, a0, reg(c, v1) + reg(c, a0));
    li(c, v1, reg(c, a0) << 2);
    li(c, v1, reg(c, a0) + reg(c, v1));
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, reg(c, v1) << 1);
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.r[v0].d[0] = ld16(reg(c, v0));
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, v0) + reg(c, a2));
    li(c, v1, ld32(reg(c, v0) + 796u));
    c.budget -= 20;
    for (;;) {
        li(c, v0, ld32(reg(c, a3) + 148u));
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            li(c, v0, reg(c, t0) << 2);
        } else {
            li(c, t0, reg(c, t0) + 1u);
            c.r[v0].d[0] = c.r[t0].sd[0] < 5ll ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[v0].d[0] != 0ull; li(c, a3, reg(c, a3) + 4u); if (t) { YIELD_AT(0x00190B9Cu); continue; } }
            c.r[t0].d[0] = 0ull;
            li(c, v0, reg(c, t0) << 2);
            c.budget -= 2;
        }
        break;
    }
    li(c, v0, reg(c, v0) + reg(c, s5));
    li(c, v0, ld32(reg(c, v0) + 88u));
    c.budget -= 4;
    st32(reg(c, v0) + 184u, reg(c, v1));
    YIELD_AT(0x00190B24u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32(reg(c, s5) + menu_texturas_mezcladas::fase_giro_tarjetas, fase_tarjetas::reposo);  if (t) { YIELD_AT(0x001900A4u); goto L_001900A4; } }
L_00190BE8:;
    c.r[v0].d[0] = ld8(reg(c, s5) + menu_texturas_mezcladas::imagen_entrante_cargada);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00190ED0; } }
    c.r[a0].d[0] = 0ull;
    c.r[v1].d[0] = c.r[s5].d[0];
    c.budget -= 2;
    for (;;) {
        li(c, v0, ld32(reg(c, v1) + 148u));
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            li(c, v0, reg(c, a0) << 2);
        } else {
            li(c, a0, reg(c, a0) + 1u);
            c.r[v0].d[0] = c.r[a0].sd[0] < 5ll ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[v0].d[0] != 0ull; li(c, v1, reg(c, v1) + 4u); if (t) { YIELD_AT(0x00190BFCu); continue; } }
            c.r[a0].d[0] = 0ull;
            li(c, v0, reg(c, a0) << 2);
            c.budget -= 2;
        }
        break;
    }
    li(c, a2, ld32(reg(c, s5) + menu_texturas_mezcladas::copia_indice_imagen));
    li(c, v0, reg(c, v0) + reg(c, s5));
    li(c, v0, ld32(reg(c, v0) + 88u));
    c.budget -= 5;
    { const bool t = c.r[a2].sd[0] < 0; li(c, a0, ld32(reg(c, v0) + 184u));
        if (t) {
            li(c, a1, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
            c.r[v0].d[0] = ld16(reg(c, a1) + 1424u);
            c.budget -= 4;
            li(c, a2, reg(c, a2) + reg(c, v0));
            YIELD_AT(0x00190C54u);
        } else {
            li(c, a1, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
            c.r[v1].d[0] = ld16(reg(c, a1) + 1424u);
            c.r[v0].d[0] = c.r[a2].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
            c.budget -= 5;
            if (c.r[v0].d[0] == 0ull) {
                li(c, a2, reg(c, a2) - reg(c, v1));
                c.budget -= 1;
            }
        }
    }
    c.r[v0].d[0] = c.r[a2].d[0] & 65535ull;
    c.r[v1].sd[0] = sx(0x00460000u);
    li(c, v0, reg(c, v0) << 1);
    li(c, a2, ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida));
    li(c, a1, reg(c, v0) + reg(c, a1));
    li(c, v1, reg(c, v1) + 23952u);
    c.r[a3].sd[0] = i16(ld16(reg(c, a1) + 1428u));
    li(c, v0, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
    li(c, a1, reg(c, a2) << 2);
    li(c, a2, reg(c, a1) + reg(c, a2));
    li(c, a1, reg(c, a2) << 2);
    li(c, a1, reg(c, a2) + reg(c, a1));
    li(c, a1, reg(c, a1) + reg(c, a3));
    li(c, a1, reg(c, a1) << 1);
    li(c, v1, reg(c, v1) + reg(c, a1));
    c.r[v1].d[0] = ld16(reg(c, v1));
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v1) + reg(c, v0));
    c.budget -= 20;
    li(c, a1, ld32(reg(c, v0) + 404u)); CALL(fn::call_0014cc40_0014d3d0_0014CC40, 0x00190CA4u);
    li(c, v0, 1u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st8(reg(c, s5) + menu_texturas_mezcladas::imagen_entrante_cargada, u8(reg(c, v0)));  if (t) { goto L_00190ED0; } }
L_00190CB4:;
    c.r[v0].d[0] = c.r[v0].d[0] | 63963ull;
    c.f[2] = reg(c, v0);
    c.budget -= 2;
L_00190CBC:;
    c.f[1] = ld32(reg(c, s5) + 176u);
    c.r[v0].sd[0] = sx(f32(0.25f));
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition); st32(reg(c, s5) + 176u, c.f[1]);
        if (t) {
            st32(reg(c, s5) + 176u, c.f[0]);
            c.r[a0].d[0] = 0ull;
            c.r[v1].d[0] = c.r[s5].d[0];
            c.budget -= 3;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, v1) + 148u));
                li(c, v0, reg(c, v0) + 1u);
                c.r[at].d[0] = c.r[v0].sd[0] < 5ll ? 1ull : 0ull;
                c.budget -= 5;
                { const bool t = c.r[at].d[0] == 0ull; st32(reg(c, v1) + 148u, reg(c, v0));
                    if (t) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; st32(reg(c, v1) + 148u, 0u);  if (t) { YIELD_AT(0x00190F20u); goto L_00190F20; } }
                    }
                }
L_00190F20:;
                li(c, a0, reg(c, a0) + 1u);
                c.r[v0].d[0] = c.r[a0].sd[0] < 5ll ? 1ull : 0ull;
                c.budget -= 4;
                again = c.r[v0].d[0] != 0ull; li(c, v1, reg(c, v1) + 4u);
                if (again) { YIELD_AT(0x00190F0Cu); }
            } while (again); }
            li(c, v0, 40u);
            c.budget -= 3;
            { const bool t = 0ull == 0ull; st32(reg(c, s5) + menu_texturas_mezcladas::fase_giro_tarjetas, reg(c, v0));  if (t) { YIELD_AT(0x00190238u); goto L_00190238; } }
        }
    }
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s5].d[0];
    c.budget -= 2;
    { bool again;
    do {
        c.r[v0].sd[0] = sx(f32(0.25f));
        c.f[3] = reg(c, v0);
        c.f[4] = ld32(reg(c, s0) + 148u);
        c.r[v0].sd[0] = sx(f32(1.0f));
        c.f[2] = reg(c, v0);
        c.f[1] = 0u;
        c.f[0] = ld32(reg(c, s5) + 176u);
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
        c.f[2] = fp::cvt_s_w(c.f[4]);
        c.f[2] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[2]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 14;
        { const bool t = !(c.fcr31 & kFpuCondition); st32(reg(c, s0) + 128u, c.f[0]);
            if (!t) {
                li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::indice_elegido));
                c.budget -= 3;
                if (c.r[a0].sd[0] < 0) {
                    li(c, a3, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                    c.r[v0].d[0] = ld16(reg(c, a3) + 1424u);
                    c.budget -= 4;
                    { const bool t = 0ull == 0ull; li(c, a0, reg(c, a0) + reg(c, v0));  if (t) { YIELD_AT(0x00190D40u); goto L_00190D40; } }
                }
                li(c, a3, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                c.r[v1].d[0] = ld16(reg(c, a3) + 1424u);
                c.r[v0].d[0] = c.r[a0].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                if (c.r[v0].d[0] == 0ull) {
                    li(c, a0, reg(c, a0) - reg(c, v1));
                    c.budget -= 1;
                }
L_00190D40:;
                c.r[v0].d[0] = c.r[a0].d[0] & 65535ull;
                c.r[v1].sd[0] = sx(0x00460000u);
                li(c, v0, reg(c, v0) << 1);
                li(c, a1, ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida));
                li(c, a0, reg(c, a3) + reg(c, v0));
                li(c, v1, reg(c, v1) + 23952u);
                c.r[a2].sd[0] = i16(ld16(reg(c, a0) + 1428u));
                li(c, v0, ld32(reg(c, s0) + 88u));
                li(c, a0, reg(c, a1) << 2);
                li(c, a1, reg(c, a0) + reg(c, a1));
                li(c, a0, reg(c, a1) << 2);
                li(c, a0, reg(c, a1) + reg(c, a0));
                li(c, a0, reg(c, a0) + reg(c, a2));
                li(c, a0, reg(c, a0) << 1);
                li(c, v1, reg(c, v1) + reg(c, a0));
                c.r[v1].d[0] = ld16(reg(c, v1));
                li(c, v1, reg(c, v1) << 2);
                li(c, v1, reg(c, a3) + reg(c, v1));
                li(c, v1, ld32(reg(c, v1) + 796u));
                st32(reg(c, v0) + 184u, reg(c, v1));
                li(c, v0, ld32(reg(c, s0) + 88u));
                li(c, a1, ld32(reg(c, s5) + menu_texturas_mezcladas::indice_elegido));
                c.budget -= 24;
                { const bool t = c.r[a1].sd[0] < 0; li(c, a0, ld32(reg(c, v0) + 184u));
                    if (t) {
                        li(c, a3, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                        c.r[v0].d[0] = ld16(reg(c, a3) + 1424u);
                        c.budget -= 4;
                        li(c, a1, reg(c, a1) + reg(c, v0));
                        YIELD_AT(0x00190DB8u);
                    } else {
                        li(c, a3, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                        c.r[v1].d[0] = ld16(reg(c, a3) + 1424u);
                        c.r[v0].d[0] = c.r[a1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                        c.budget -= 5;
                        if (c.r[v0].d[0] == 0ull) {
                            li(c, a1, reg(c, a1) - reg(c, v1));
                            c.budget -= 1;
                        }
                    }
                }
                c.r[v0].d[0] = c.r[a1].d[0] & 65535ull;
                li(c, v1, reg(c, v0) << 1);
                li(c, a1, ld32(reg(c, s5) + menu_texturas_mezcladas::fila_elegida));
                li(c, v1, reg(c, a3) + reg(c, v1));
                c.r[v0].sd[0] = sx(0x00460000u);
                c.r[a2].sd[0] = i16(ld16(reg(c, v1) + 1428u));
                li(c, v0, reg(c, v0) + 23952u);
                li(c, v1, reg(c, a1) << 2);
                li(c, a1, reg(c, v1) + reg(c, a1));
                li(c, v1, reg(c, a1) << 2);
                li(c, v1, reg(c, a1) + reg(c, v1));
                li(c, v1, reg(c, v1) + reg(c, a2));
                li(c, v1, reg(c, v1) << 1);
                li(c, v0, reg(c, v0) + reg(c, v1));
                c.r[v0].d[0] = ld16(reg(c, v0));
                li(c, v0, reg(c, v0) << 2);
                li(c, v0, reg(c, a3) + reg(c, v0));
                li(c, a1, ld32(reg(c, v0) + 12u));
                c.r[v0].d[0] = ld16(reg(c, a1) + 30u);
                c.budget -= 21;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[v1].d[0] = ld16(reg(c, a1) + 28u);
                    li(c, v0, ld32(reg(c, a1) + 24u));
                    li(c, v1, reg(c, v1) + 8u);
                    li(c, v1, reg(c, a1) + reg(c, v1));
                    li(c, v1, reg(c, v1) + 8u);
                    c.budget -= 7;
                    li(c, a1, reg(c, v0) + reg(c, v1));
                } else {
                    c.r[a1].d[0] = 0ull;
                    c.budget -= 1;
                }
                c.budget -= 2;
                CALL(fn::call_0014cc40_0014d3d0_0014CC40, 0x00190E34u);
                c.r[v0].d[0] = ld16(reg(c, s5) + menu_texturas_mezcladas::indice_elegido);
                li(c, a0, ld32(reg(c, s5) + menu_texturas_mezcladas::contexto_menu));
                li(c, v0, reg(c, v0) << 1);
                li(c, v0, reg(c, a0) + reg(c, v0));
                c.r[v0].sd[0] = i16(ld16(reg(c, v0) + 1428u));
                c.r[at].d[0] = c.r[v0].sd[0] < 24ll ? 1ull : 0ull;
                c.budget -= 8;
                if (c.r[at].d[0] == 0ull) {
                    c.budget -= 2;
                    c.r[a0].d[0] = 1ull;
                    YIELD_AT(0x00190E8Cu);
                } else {
                    li(c, v1, reg(c, v0) << 2);
                    c.r[v0].sd[0] = sx(0x00460000u);
                    li(c, v0, reg(c, v0) + 23104u);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, v1, ld32(reg(c, v0)));
                    c.budget -= 7;
                    if (c.r[v1].d[0] == 0ull) {
                        c.budget -= 2;
                        c.r[a0].d[0] = 1ull;
                        YIELD_AT(0x00190E8Cu);
                    } else {
                        li(c, v0, ld32(reg(c, a0) + 1380u));
                        c.r[v0].d[0] = c.r[v0].d[0] & c.r[v1].d[0];
                        c.budget -= 4;
                        if (c.r[v0].d[0] != 0ull) {
                            c.budget -= 2;
                            c.r[a0].d[0] = 1ull;
                        } else {
                            c.r[a0].d[0] = 0ull;
                            c.budget -= 1;
                        }
                    }
                }
                li(c, v1, reg(c, s5) + reg(c, s1));
                c.r[v0].sd[0] = sx(f32(1.25f));
                st8(reg(c, v1) + 168u, u8(reg(c, a0)));
                c.f[0] = reg(c, v0);
                c.f[1] = ld32(reg(c, s0) + 128u);
                c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                st32(reg(c, s0) + 128u, c.f[0]);
                c.budget -= 7;
            }
        }
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 5ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { YIELD_AT(0x00190CE4u); }
    } while (again); }
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x00190238u); goto L_00190238; } }
L_00190ED0:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.r[v1].sd[0] = sx(f32(0.25f));
    c.f[2] = ld32(reg(c, v0) + 5904u);
    c.f[1] = ld32(reg(c, s5) + 316u);
    c.f[0] = reg(c, v1);
    c.f[2] = fp::ee::mul(c.fcr31, c.f[1], c.f[2]);
    fpu_compare(c, fp::key(c.f[2]) <= fp::key(c.f[0]));
    c.budget -= 10;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { YIELD_AT(0x00190CBCu); goto L_00190CBC; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].sd[0] = sx(0x3E7E0000u);  if (t) { YIELD_AT(0x00190CB4u); goto L_00190CB4; } }
L_00191194:;
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s2) + 12u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x0019119Cu);
    li(c, v1, 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, t9, ld32(reg(c, s2) + 8u));
        li(c, t9, ld32(reg(c, t9) + 44u));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0]; VCALL(0x001911B8u);
    }
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s1) + 12u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x001911C0u);
    li(c, v1, 1u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != c.r[v1].d[0];  if (t) { YIELD_AT(0x001905E8u); goto L_001905E8; } }
    li(c, t9, ld32(reg(c, s1) + 8u));
    li(c, t9, ld32(reg(c, t9) + 44u));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x001911DCu);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x001905E8u); goto L_001905E8; } }
L_00191278:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[s2].d[0] = 0ull;  if (t) { YIELD_AT(0x001907D0u); goto L_001907D0; } }
L_00191280:;
    li(c, s0, reg(c, s0) + 1u);
    c.r[v1].d[0] = c.r[s0].sd[0] < 10ll ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);  if (t) { YIELD_AT(0x001907E0u); goto L_001907E0; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x0019080Cu); goto L_0019080C; } }
L_00191298:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[s2].d[0] = 0ull;  if (t) { YIELD_AT(0x00190878u); goto L_00190878; } }
}

// FUN_00191B50: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14C5C0, 14C5F0. Evidencia: traduccion. Confianza: baja.
bool menu_sprites_layout_by_depth_position_00191B50(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 352u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 16u), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    st32(sp0 + 12u, c.f[23]);
    c.r[s0].d[0] = c.r[a3].d[0];
    st32(sp0 + 8u, c.f[22]);
    st32(sp0 + 4u, c.f[21]);
    st32(sp0, c.f[20]);
    li(c, a0, ld32(reg(c, a0) + 184u));
    c.r[v0].d[0] = ld16(reg(c, a0) + 52u);
    c.budget -= 16;
    { const bool t = c.r[v0].sd[0] < 0; c.f[23] = c.f[12];
        if (!t) {
            c.f[0] = reg(c, v0);
            c.budget -= 3;
            c.f[22] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, reg(c, v0) >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[22] = fp::cvt_s_w(c.f[0]);
            c.f[22] = fp::ee::add(c.fcr31, c.f[22], c.f[22]);
            c.budget -= 7;
        }
    }
    c.r[v0].d[0] = ld16(reg(c, a0) + 54u);
    c.budget -= 3;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[21] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[21] = fp::cvt_s_w(c.f[0]);
        c.f[21] = fp::ee::add(c.fcr31, c.f[21], c.f[21]);
        c.budget -= 7;
    }
    li(c, v0, reg(c, a2) << 4);
    c.r[v1].sd[0] = sx(0x003E0000u);
    li(c, a1, reg(c, v0) + sp0);
    c.r[a0].sd[0] = sx(0x003E0000u);
    c.r[v0].sd[0] = sx(0x003E0000u);
    li(c, t0, reg(c, a1) + 288u);
    c.f[1] = ld32(reg(c, v0) - 432u);
    li(c, a3, reg(c, a1) + 320u);
    c.f[4] = ld32(reg(c, v1) - 416u);
    c.r[a1].sd[0] = sx(0x3D750000u);
    c.r[a2].d[0] = c.r[a1].d[0] | 49807ull;  // = 0.06f
    c.f[6] = ld32(reg(c, a0) - 396u);
    c.r[a1].sd[0] = sx(f32(1.0f));
    st32(sp0 + 296u, c.f[22]);
    st32(sp0 + 300u, c.f[21]);
    c.r[v0].sd[0] = sx(0x003E0000u);
    c.f[5] = ld32(reg(c, v0) - 428u);
    c.r[v1].sd[0] = sx(0x3EAA0000u);
    st32(sp0 + 320u, c.f[1]);
    st32(sp0 + 336u, c.f[4]);
    st32(sp0 + 312u, c.f[22]);
    st32(sp0 + 316u, c.f[21]);
    st32(sp0 + 292u, c.f[6]);
    c.r[v0].sd[0] = sx(0x003E0000u);
    c.f[0] = ld32(reg(c, v0) - 412u);
    st32(sp0 + 324u, c.f[5]);
    c.r[v0].d[0] = c.r[v1].d[0] | 42572ull;
    c.f[3] = reg(c, v0);
    c.r[v1].sd[0] = sx(0x003E0000u);
    c.f[5] = ld32(reg(c, v1) - 384u);
    c.r[v0].sd[0] = sx(0x003E0000u);
    c.f[1] = ld32(reg(c, v0) - 400u);
    c.f[2] = fp::ee::mul(c.fcr31, c.f[3], c.f[22]);
    st32(sp0 + 288u, c.f[1]);
    c.r[v0].sd[0] = sx(0x003E0000u);
    c.f[1] = fp::ee::mul(c.fcr31, c.f[3], c.f[21]);
    c.f[4] = ld32(reg(c, v0) - 380u);
    st32(sp0 + 340u, c.f[0]);
    st32(sp0 + 328u, c.f[2]);
    st32(sp0 + 344u, c.f[2]);
    c.f[2] = 0u;
    st32(sp0 + 332u, c.f[1]);
    st32(sp0 + 348u, c.f[1]);
    c.f[3] = reg(c, a2);
    c.f[0] = c.f[23];
    c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[23]);
    c.f[1] = reg(c, a1);
    c.f[23] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[13]);
    fpu_compare(c, fp::key(c.f[23]) <= fp::key(c.f[1]));
    st32(sp0 + 304u, c.f[5]);
    c.budget -= 52;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(sp0 + 308u, c.f[4]);
        if (!t) {
            c.f[1] = fp::ee::sub(c.fcr31, c.f[23], c.f[1]);
            c.r[v0].sd[0] = sx(f32(3.0f));
            c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[23]);
            c.f[2] = reg(c, v0);
            c.budget -= 6;
            c.f[20] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[1]);
        } else {
            c.f[20] = c.f[23];
            c.budget -= 1;
        }
    }
    c.r[v0].sd[0] = sx(f32(2.0f));
    c.f[9] = reg(c, v0);
    c.f[4] = ld32(reg(c, a3) + 4u);
    c.r[v0].sd[0] = sx(0x3EE60000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 26214ull;  // = 0.45f
    c.r[v0].sd[0] = sx(0x3F4C0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.8f
    c.f[1] = reg(c, v0);
    c.f[3] = ld32(reg(c, t0) + 4u);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
    c.f[7] = ld32(reg(c, a3) + 8u);
    c.f[5] = ld32(reg(c, t0) + 8u);
    c.f[8] = 0u;
    c.f[1] = fp::ee::sub(c.fcr31, c.f[3], c.f[4]);
    c.facc = fp::ee::add(c.fcr31, c.f[8], c.f[4]);
    c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[20], c.f[1]);
    c.f[1] = fp::ee::msub(c.fcr31, c.facc, c.f[9], c.f[13]);
    c.f[5] = fp::ee::sub(c.fcr31, c.f[5], c.f[7]);
    c.facc = fp::ee::add(c.fcr31, c.f[8], c.f[7]);
    c.f[5] = fp::ee::madd(c.fcr31, c.facc, c.f[20], c.f[5]);
    c.f[5] = fp::ee::div(c.fcr31, c.f[5], c.f[9]);
    c.f[6] = ld32(reg(c, a3) + 12u);
    c.f[4] = ld32(reg(c, t0) + 12u);
    st32(reg(c, s2) + menu_orden_profundidad::posicion_y, c.f[1]);
    c.f[3] = ld32(reg(c, a3));
    c.f[1] = ld32(reg(c, t0));
    c.f[2] = reg(c, v1);
    c.facc = fp::ee::add(c.fcr31, c.f[8], c.f[6]);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[4], c.f[6]);
    c.f[6] = fp::ee::madd(c.fcr31, c.facc, c.f[20], c.f[4]);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[3]);
    c.facc = fp::ee::add(c.fcr31, c.f[8], c.f[3]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[23], c.f[1]);
    st32(reg(c, s2) + menu_orden_profundidad::posicion_x, c.f[1]);
    c.f[3] = c.f[6] ^ fp::kSign;
    li(c, v0, ld32(reg(c, s2) + 160u));
    c.f[4] = c.f[5] ^ fp::kSign;
    c.facc = fp::ee::add(c.fcr31, c.f[8], c.f[3]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[6]);
    st32(reg(c, v0), c.f[4]);
    li(c, v0, ld32(reg(c, s2) + 160u));
    st32(reg(c, v0) + 4u, c.f[3]);
    li(c, v0, ld32(reg(c, s2) + 160u));
    st32(reg(c, v0) + 8u, c.f[4]);
    li(c, v0, ld32(reg(c, s2) + 160u));
    st32(reg(c, v0) + 12u, c.f[1]);
    li(c, v0, ld32(reg(c, s2) + 160u));
    st32(reg(c, v0) + 16u, c.f[5]);
    li(c, v0, ld32(reg(c, s2) + 160u));
    st32(reg(c, v0) + 20u, c.f[3]);
    li(c, v0, ld32(reg(c, s2) + 160u));
    st32(reg(c, v0) + 24u, c.f[5]);
    li(c, v0, ld32(reg(c, s2) + 160u));
    st32(reg(c, v0) + 28u, c.f[1]);
    li(c, v0, ld32(reg(c, s1) + 160u));
    st32(reg(c, v0), c.f[4]);
    li(c, v0, ld32(reg(c, s1) + 160u));
    st32(reg(c, v0) + 4u, c.f[1]);
    li(c, v0, ld32(reg(c, s1) + 160u));
    st32(reg(c, v0) + 8u, c.f[4]);
    li(c, v0, ld32(reg(c, s1) + 160u));
    st32(reg(c, v0) + 12u, 0u);
    li(c, v0, ld32(reg(c, s1) + 160u));
    st32(reg(c, v0) + 16u, c.f[5]);
    li(c, v0, ld32(reg(c, s1) + 160u));
    st32(reg(c, v0) + 20u, c.f[1]);
    li(c, v0, ld32(reg(c, s1) + 160u));
    st32(reg(c, v0) + 24u, c.f[5]);
    li(c, v0, ld32(reg(c, s1) + 160u));
    c.budget -= 71;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(reg(c, v0) + 28u, 0u);
        if (!t) {
            c.r[v0].sd[0] = sx(0x00460000u);
            c.r[v1].sd[0] = sx(f32(5.0f));
            c.f[1] = ld32(reg(c, v0) + 21940u);
            c.r[a0].d[0] = c.r[s2].d[0];
            c.f[2] = reg(c, v1);
            c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
            c.budget -= 9;
            c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]); CALL(fn::sprite_set_depth_0014C5F0, 0x00191E18u);
            c.budget -= 2;
            c.r[v0].sd[0] = sx(f32(1.0f));
        } else {
            c.r[v0].sd[0] = sx(0x00460000u);
            c.r[a0].d[0] = c.r[s2].d[0];
            c.f[1] = ld32(reg(c, v0) + 21940u);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]); CALL(fn::sprite_set_depth_0014C5F0, 0x00191E34u);
            c.r[v0].sd[0] = sx(f32(1.0f));
            c.budget -= 1;
        }
    }
    st32(sp0 + 208u, 0u);
    st32(sp0 + 220u, reg(c, v0));
    c.r[a0].d[0] = c.r[s1].d[0];
    st32(sp0 + 212u, 0u);
    li(c, a1, sp0 + 208u);
    st32(sp0 + 216u, 0u);
    ld128(align16(reg(c, s2) + menu_orden_profundidad::posicion_x), c.r[v0]);
    c.budget -= 9;
    st128(align16(sp0 + 208u), c.r[v0]); CALL(fn::sprite_set_position_0014C5C0, 0x00191E5Cu);
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.f[6] = reg(c, v1);
    fpu_compare(c, fp::key(c.f[6]) == fp::key(c.f[20]));
    c.budget -= 6;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.f[20] = c.f[6];
        c.budget -= 3;
        c.f[5] = c.f[6];
        YIELD_AT(0x00191EC4u);
    } else {
        fpu_compare(c, fp::key(c.f[20]) < fp::key(c.f[6]));
        c.budget -= 3;
        { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_00192084; } }
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[0]));
        c.budget -= 5;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.budget -= 2;
            c.f[6] = c.f[0];
            YIELD_AT(0x00191EC0u);
        } else {
            c.r[v1].sd[0] = sx(0x3E4C0000u);
            c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;  // = 0.2f
            c.f[0] = reg(c, v1);
            fpu_compare(c, fp::key(c.f[20]) < fp::key(c.f[0]));
            c.budget -= 7;
            if (!(!(c.fcr31 & kFpuCondition))) {
                c.r[v1].sd[0] = sx(f32(5.0f));
                c.f[0] = reg(c, v1);
                c.f[6] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]);
                c.budget -= 4;
            }
        }
        c.f[5] = c.f[20];
        c.budget -= 1;
    }
L_00191EC4:;
    c.r[v1].d[0] = c.r[s0].d[0] & 255ull;
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.f[5] = 0u;
        c.r[v1].sd[0] = sx(f32(1.0f));
        c.f[4] = reg(c, v1);
        c.budget -= 5;
        c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[5]);
    } else {
        c.f[4] = c.f[20];
        c.budget -= 1;
    }
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.f[3] = reg(c, v1);
    st32(sp0 + 272u, c.f[5]);
    c.r[v1].sd[0] = sx(0x3EE60000u);
    c.r[v1].d[0] = c.r[v1].d[0] | 26214ull;  // = 0.45f
    c.f[1] = reg(c, v1);
    st32(sp0 + 276u, c.f[5]);
    st32(sp0 + 280u, c.f[5]);
    li(c, v1, ld32(reg(c, s2) + 164u));
    st32(sp0 + 284u, c.f[6]);
    ld128(align16(sp0 + 272u), c.r[a3]);
    c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[21]);
    st32(sp0 + 256u, c.f[20]);
    st128(align16(reg(c, v1)), c.r[a3]);
    st32(sp0 + 260u, c.f[20]);
    li(c, v1, ld32(reg(c, s2) + 164u));
    st32(sp0 + 264u, c.f[20]);
    st32(sp0 + 268u, c.f[6]);
    ld128(align16(sp0 + 256u), c.r[a2]);
    st32(sp0 + 240u, c.f[5]);
    st32(sp0 + 244u, c.f[5]);
    st32(sp0 + 248u, c.f[5]);
    st32(sp0 + 252u, c.f[6]);
    st128(align16(reg(c, v1) + 32u), c.r[a3]);
    st32(sp0 + 236u, c.f[6]);
    li(c, v1, ld32(reg(c, s2) + 164u));
    st32(sp0 + 224u, c.f[4]);
    ld128(align16(sp0 + 240u), c.r[a1]);
    st32(sp0 + 228u, c.f[4]);
    st32(sp0 + 232u, c.f[4]);
    ld128(align16(sp0 + 224u), c.r[a0]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[22], c.f[3]);
    st128(align16(reg(c, v1) + 16u), c.r[a2]);
    li(c, v1, ld32(reg(c, s2) + 164u));
    c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[3]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[21], c.f[3]);
    st128(align16(reg(c, v1) + 48u), c.r[a2]);
    li(c, v1, ld32(reg(c, s1) + 164u));
    st128(align16(reg(c, v1)), c.r[a1]);
    li(c, v1, ld32(reg(c, s1) + 164u));
    st128(align16(reg(c, v1) + 32u), c.r[a1]);
    li(c, v1, ld32(reg(c, s1) + 164u));
    st128(align16(reg(c, v1) + 16u), c.r[a0]);
    li(c, v1, ld32(reg(c, s1) + 164u));
    st128(align16(reg(c, v1) + 48u), c.r[a0]);
    li(c, v1, ld32(reg(c, s2) + 188u));
    st32(reg(c, v1), 0u);
    li(c, v1, ld32(reg(c, s2) + 188u));
    st32(reg(c, v1) + 4u, 0u);
    li(c, v1, ld32(reg(c, s2) + 188u));
    st32(reg(c, v1) + 24u, c.f[2]);
    li(c, v1, ld32(reg(c, s2) + 188u));
    st32(reg(c, v1) + 28u, c.f[1]);
    li(c, a0, ld32(reg(c, s2) + 188u));
    li(c, v1, ld32(reg(c, s2) + 188u));
    c.f[1] = ld32(reg(c, a0));
    st32(reg(c, v1) + 8u, c.f[1]);
    li(c, a0, ld32(reg(c, s2) + 188u));
    li(c, v1, ld32(reg(c, s2) + 188u));
    c.f[1] = ld32(reg(c, a0) + 28u);
    st32(reg(c, v1) + 12u, c.f[1]);
    li(c, a0, ld32(reg(c, s2) + 188u));
    li(c, v1, ld32(reg(c, s2) + 188u));
    c.f[1] = ld32(reg(c, a0) + 24u);
    st32(reg(c, v1) + 16u, c.f[1]);
    li(c, a0, ld32(reg(c, s2) + 188u));
    li(c, v1, ld32(reg(c, s2) + 188u));
    c.f[1] = ld32(reg(c, a0) + 4u);
    st32(reg(c, v1) + 20u, c.f[1]);
    li(c, v1, ld32(reg(c, s2) + 184u));
    st32(reg(c, s1) + 184u, reg(c, v1));
    li(c, v1, ld32(reg(c, s1) + 188u));
    st32(reg(c, v1), 0u);
    li(c, a0, ld32(reg(c, s2) + 188u));
    li(c, v1, ld32(reg(c, s1) + 188u));
    c.f[1] = ld32(reg(c, a0) + 28u);
    st32(reg(c, v1) + 4u, c.f[1]);
    li(c, v1, ld32(reg(c, s1) + 188u));
    st32(reg(c, v1) + 24u, c.f[2]);
    li(c, v1, ld32(reg(c, s1) + 188u));
    st32(reg(c, v1) + 28u, c.f[0]);
    li(c, a0, ld32(reg(c, s1) + 188u));
    li(c, v1, ld32(reg(c, s1) + 188u));
    c.f[0] = ld32(reg(c, a0));
    st32(reg(c, v1) + 8u, c.f[0]);
    li(c, a0, ld32(reg(c, s1) + 188u));
    li(c, v1, ld32(reg(c, s1) + 188u));
    c.f[0] = ld32(reg(c, a0) + 28u);
    st32(reg(c, v1) + 12u, c.f[0]);
    li(c, a0, ld32(reg(c, s1) + 188u));
    li(c, v1, ld32(reg(c, s1) + 188u));
    c.f[0] = ld32(reg(c, a0) + 24u);
    st32(reg(c, v1) + 16u, c.f[0]);
    li(c, a0, ld32(reg(c, s1) + 188u));
    li(c, v1, ld32(reg(c, s1) + 188u));
    c.f[0] = ld32(reg(c, a0) + 4u);
    c.budget -= 98;
    st32(reg(c, v1) + 20u, c.f[0]);
    c.r[ra].d[0] = ld64(sp0 + 64u);
    c.f[23] = ld32(sp0 + 12u);
    ld128(align16(sp0 + 48u), c.r[s2]);
    c.f[22] = ld32(sp0 + 8u);
    ld128(align16(sp0 + 32u), c.r[s1]);
    c.f[21] = ld32(sp0 + 4u);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.f[20] = ld32(sp0);
    c.budget -= 10;
    RETURN_FRAME(352);
L_00192084:;
    c.f[0] = fp::ee::sub(c.fcr31, c.f[23], c.f[6]);
    c.r[v1].sd[0] = sx(f32(4.0f));
    c.f[1] = reg(c, v1);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[6]));
    c.budget -= 8;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = c.f[6];
        c.budget -= 1;
    }
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.f[20] = reg(c, v1);
    c.f[6] = fp::ee::sub(c.fcr31, c.f[20], c.f[0]);
    c.budget -= 6;
    { const bool t = 0ull == 0ull; c.f[5] = c.f[20];  if (t) { YIELD_AT(0x00191EC4u); goto L_00191EC4; } }
}

// FUN_001948A0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 135C90, 1363C0, 136940, 13B120, 13B180, 13B1E0, 13EE30, 13EF40, 148BC0, 14AD90, 14C240, 14C5F0, 14CC60, 14CD50, 14D5C0, 151450, 1588C0, 158B80, 1597F0, 15A280, 15A900, 15F010, 188AC0, 188E40, 189070, 194720, 194870, 194880, 194890, 1968C0, 1968E0, 1968F0, 196930, 196C10, 196D20, 196E80, 197080, 1974C0, 197CE0, 197EC0, 198470, 198B20, 19D000, 1CC8C0, 223580, 2238E0, 25D790, 319160, 31A180, 31A290, 31C550, 321AA0, 321C40, 321E50, 323B10, 327F40, 329B50, 329C10, 3AE660, 3AE680, 3AE690, 3AE6D0, 3AE8C0; 35 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_sliding_select_screen_update_001948A0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 768u); sp0 = reg(c, sp);
    st64(sp0 + 96u, c.r[ra].d[0]);
    st128(align16(sp0 + 80u), c.r[s3]);
    st128(align16(sp0 + 64u), c.r[s2]);
    st128(align16(sp0 + 48u), c.r[s1]);
    st128(align16(sp0 + 32u), c.r[s0]);
    st32(sp0 + 20u, c.f[25]);
    c.r[s0].d[0] = c.r[a0].d[0];
    st32(sp0 + 16u, c.f[24]);
    st32(sp0 + 12u, c.f[23]);
    st32(sp0 + 8u, c.f[22]);
    st32(sp0 + 4u, c.f[21]);
    c.budget -= 14;
    st32(sp0, c.f[20]); CALL(fn::get_pads_00135C90, 0x001948D8u);
    c.r[a0].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(fn::pad_get_held_0013B1E0, 0x001948E4u);
    c.budget -= 2;
    c.r[s2].d[0] = c.r[v0].d[0] & 65535ull; CALL(fn::get_pads_00135C90, 0x001948ECu);
    c.r[a0].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(fn::pad_get_repeated_0013B120, 0x001948F8u);
    c.budget -= 2;
    CALL(fn::get_pads_00135C90, 0x00194900u);
    c.r[a0].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(fn::pad_get_pressed_0013B180, 0x0019490Cu);
    c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].sd[0] = i8(ld8(reg(c, gp) - 29092u));
    c.budget -= 4;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v1].sd[0] = sx(0x00460000u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v1) + 23744u, 0u);
        c.r[a0].sd[0] = sx(f32(1.0f));
        st32(reg(c, v0) + 23748u, 0u);
        c.r[v1].sd[0] = sx(f32(250.0f));
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 23752u, reg(c, v1));
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v1, 1u);
        st32(reg(c, v0) + 23756u, reg(c, a0));
        c.budget -= 13;
        st8(reg(c, gp) - 29092u, u8(reg(c, v1)));
        YIELD_AT(0x0019491Cu);
    }
    c.r[v0].sd[0] = i8(ld8(reg(c, gp) - 29088u));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].sd[0] = sx(0x3DCC0000u);
        c.r[a1].sd[0] = sx(0x00460000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.1f
        li(c, a0, sp0 + 672u);
        c.f[12] = reg(c, v0);
        c.budget -= 7;
        li(c, a1, reg(c, a1) + 23744u); CALL(fn::vec4_scale_00323B10, 0x001962BCu);
        ld128(align16(sp0 + 672u), c.r[a0]);
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v1, 1u);
        st8(reg(c, gp) - 29088u, u8(reg(c, v1)));
        c.budget -= 6;
        st128(align16(reg(c, v0) + 23760u), c.r[a0]);
        YIELD_AT(0x00194928u);
    }
    c.r[v0].sd[0] = i8(ld8(reg(c, gp) - 29084u));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v1].sd[0] = sx(0x00460000u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v1) + 23776u, 0u);
        c.r[a0].sd[0] = sx(f32(1.0f));
        st32(reg(c, v0) + 23780u, 0u);
        c.r[v1].sd[0] = sx(f32(2000.0f));
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 23784u, reg(c, v1));
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v1, 1u);
        st32(reg(c, v0) + 23788u, reg(c, a0));
        c.budget -= 13;
        st8(reg(c, gp) - 29084u, u8(reg(c, v1)));
        YIELD_AT(0x00194934u);
    }
    c.r[v0].sd[0] = i8(ld8(reg(c, gp) - 29080u));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].sd[0] = sx(0x00460000u);
        c.r[v1].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 23792u, 0u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v1) + 23796u, 0u);
        st32(reg(c, v0) + 23800u, 0u);
        c.r[v1].sd[0] = sx(f32(1.0f));
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 23804u, reg(c, v1));
        li(c, v0, 1u);
        c.budget -= 12;
        st8(reg(c, gp) - 29080u, u8(reg(c, v0)));
        YIELD_AT(0x00194940u);
    }
    c.r[v0].sd[0] = sx(0x00510000u);
    c.r[v1].d[0] = ld16(reg(c, s0));
    c.f[20] = ld32(reg(c, v0) + 5904u);
    li(c, v0, 1001u);
    c.budget -= 6;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_001960A4; } }
    li(c, v0, 1000u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00195EFC; } }
    li(c, v0, 101u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00195E48; } }
    li(c, v0, 100u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00195C88; } }
    li(c, v0, 41u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00195BC4; } }
    li(c, v0, 40u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00195B60; } }
    li(c, v0, 30u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00195890; } }
    li(c, v0, 20u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00195670; } }
    li(c, v0, 10u);
    c.budget -= 3;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 5u);
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            li(c, v0, 1u);
            c.budget -= 3;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                c.budget -= 2;
                if (c.r[v1].d[0] != 0ull) {
                    c.budget -= 2;
                    c.r[a0].d[0] = c.r[s0].d[0];
                    c.budget -= 2;
                    CALL(fn::menu_update_player_model_rotation_and_color_00196930, 0x00196264u);
                    c.budget -= 2;
                    c.r[ra].d[0] = ld64(sp0 + 96u);
                    ld128(align16(sp0 + 80u), c.r[s3]);
                    c.f[25] = ld32(sp0 + 20u);
                    ld128(align16(sp0 + 64u), c.r[s2]);
                    c.f[24] = ld32(sp0 + 16u);
                    ld128(align16(sp0 + 48u), c.r[s1]);
                    c.f[23] = ld32(sp0 + 12u);
                    ld128(align16(sp0 + 32u), c.r[s0]);
                    c.f[22] = ld32(sp0 + 8u);
                    c.f[21] = ld32(sp0 + 4u);
                    c.f[20] = ld32(sp0);
                    c.budget -= 13;
                    RETURN_FRAME(768);
                }
                c.budget -= 2;
                li(c, a0, 64u); CALL(fn::operator_new_00100590, 0x001949E8u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
                    if (!t) {
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::texture_construct_0014D5C0, 0x001949F8u);
                    }
                }
                st32(reg(c, s0) + menu_seleccion_deslizante::textura_sprite_compuesto, reg(c, s1));
                li(c, a3, 0u - 1u);
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
                li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::textura_sprite_compuesto));
                li(c, a1, ld32(reg(c, v0) + 1252u));
                li(c, a2, ld32(reg(c, v0) + 1264u));
                c.budget -= 8;
                c.r[t0].d[0] = 0ull; CALL(fn::texture_setup_from_tim_header_0014CD50, 0x00194A18u);
                c.budget -= 2;
                li(c, a0, 384u); CALL(fn::operator_new_00100590, 0x00194A20u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
                    if (!t) {
                        c.r[a0].d[0] = c.r[s1].d[0];
                        c.budget -= 3;
                        li(c, a1, 1u); CALL(fn::sprite_construct_0014C240, 0x00194A34u);
                    }
                }
                st32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1, reg(c, s1));
                li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
                li(c, t9, ld32(reg(c, a0) + sprite_compuesto::tabla_virtual));
                li(c, t9, ld32(reg(c, t9) + 20u));
                c.budget -= 6;
                VCALL(0x00194A4Cu);
                c.r[v0].sd[0] = sx(0x00460000u);
                c.r[v1].sd[0] = sx(0x00460000u);
                c.f[2] = ld32(reg(c, v0) + 23808u);
                li(c, a1, ld32(reg(c, s0) + menu_seleccion_deslizante::textura_sprite_compuesto));
                li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
                c.f[1] = ld32(reg(c, v1) + 23812u);
                c.r[v0].sd[0] = sx(0x00460000u);
                c.f[20] = ld32(reg(c, v0) + 21964u);
                st32(reg(c, a0) + sprite_compuesto::puntero_textura, reg(c, a1));
                c.r[v1].sd[0] = sx(f32(10.0f));
                c.f[0] = reg(c, v1);
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
                st32(reg(c, v0) + sprite_compuesto::posicion_x, c.f[2]);
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
                st32(reg(c, v0) + sprite_compuesto::posicion_y, c.f[1]);
                li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
                c.budget -= 18;
                c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[20]); CALL(fn::sprite_set_depth_0014C5F0, 0x00194A94u);
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::textura_sprite_compuesto));
                c.r[v0].d[0] = ld16(reg(c, v0) + 52u);
                c.budget -= 4;
                if (c.r[v0].sd[0] >= 0) {
                    c.f[0] = reg(c, v0);
                    c.budget -= 3;
                    c.f[0] = fp::cvt_s_w(c.f[0]);
                } else {
                    li(c, v1, reg(c, v0) >> 1);
                    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                    c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                    c.f[0] = reg(c, v1);
                    c.f[0] = fp::cvt_s_w(c.f[0]);
                    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                    c.budget -= 7;
                }
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
                st32(reg(c, v0) + sprite_compuesto::ancho, c.f[0]);
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::textura_sprite_compuesto));
                c.r[v0].d[0] = ld16(reg(c, v0) + 54u);
                c.budget -= 6;
                if (c.r[v0].sd[0] >= 0) {
                    c.f[0] = reg(c, v0);
                    c.budget -= 3;
                    c.f[0] = fp::cvt_s_w(c.f[0]);
                } else {
                    li(c, v1, reg(c, v0) >> 1);
                    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                    c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                    c.f[0] = reg(c, v1);
                    c.f[0] = fp::cvt_s_w(c.f[0]);
                    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                    c.budget -= 7;
                }
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
                c.f[12] = 0u;
                st32(reg(c, v0) + sprite_compuesto::alto, c.f[0]);
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
                st32(reg(c, v0) + sprite_compuesto::recorte_x, 0u);
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
                st32(reg(c, v0) + sprite_compuesto::recorte_y, 0u);
                li(c, v1, ld32(reg(c, s0) + menu_seleccion_deslizante::textura_sprite_compuesto));
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
                c.r[v1].d[0] = ld16(reg(c, v1) + 52u);
                li(c, v1, reg(c, v1) - 1u);
                c.f[0] = reg(c, v1);
                c.f[0] = fp::cvt_s_w(c.f[0]);
                st32(reg(c, v0) + sprite_compuesto::recorte_ancho, c.f[0]);
                li(c, v1, ld32(reg(c, s0) + menu_seleccion_deslizante::textura_sprite_compuesto));
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
                c.r[v1].d[0] = ld16(reg(c, v1) + 54u);
                li(c, v1, reg(c, v1) - 1u);
                c.f[0] = reg(c, v1);
                c.f[0] = fp::cvt_s_w(c.f[0]);
                st32(reg(c, v0) + sprite_compuesto::recorte_alto, c.f[0]);
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
                c.budget -= 26;
                li(c, a0, reg(c, v0) + sprite_compuesto::color); CALL(fn::set_float_at_12_0015F010, 0x00194B74u);
                li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
                li(c, t9, ld32(reg(c, a0) + sprite_compuesto::tabla_virtual));
                li(c, t9, ld32(reg(c, t9) + 36u));
                c.budget -= 5;
                VCALL(0x00194B88u);
                li(c, a0, 1040u);
                c.budget -= 3;
                st32(reg(c, s0) + menu_seleccion_deslizante::panel_activo, 0u); CALL(fn::operator_new_array_00100480, 0x00194B94u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
                    if (!t) {
                        c.r[a1].sd[0] = sx(0x00150000u);
                        c.r[a2].sd[0] = sx(0x00150000u);
                        c.r[a0].d[0] = c.r[s1].d[0];
                        li(c, a1, reg(c, a1) - 10816u);
                        li(c, a2, reg(c, a2) - 10912u);
                        li(c, a3, 64u);
                        c.budget -= 8;
                        li(c, t0, 16u); CALL(fn::construct_new_array_001022A0, 0x00194BBCu);
                        c.r[s1].d[0] = c.r[v0].d[0];
                        c.budget -= 1;
                    }
                }
                st32(reg(c, s0) + 116u, reg(c, s1));
                c.r[s2].sd[0] = sx(0x00460000u);
                c.r[s3].d[0] = 0ull;
                li(c, s2, reg(c, s2) + 23296u);
                c.r[s1].d[0] = 0ull;
                c.budget -= 5;
                { bool again;
                do {
                    li(c, v1, ld32(reg(c, s2)));
                    c.r[t0].d[0] = 0ull;
                    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
                    li(c, v0, ld32(reg(c, s0) + 116u));
                    li(c, v1, reg(c, v1) << 2);
                    li(c, v1, reg(c, a0) + reg(c, v1));
                    li(c, a2, ld32(reg(c, a0) + 1264u));
                    li(c, a1, ld32(reg(c, v1) + 1192u));
                    li(c, a0, reg(c, v0) + reg(c, s1));
                    c.budget -= 11;
                    c.r[a3].d[0] = c.r[a1].d[0]; CALL(fn::texture_setup_from_tim_header_0014CD50, 0x00194C00u);
                    li(c, s3, reg(c, s3) + 1u);
                    li(c, s2, reg(c, s2) + 4u);
                    c.r[v0].d[0] = c.r[s3].sd[0] < 16ll ? 1ull : 0ull;
                    c.budget -= 5;
                    again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 64u);
                    if (again) { YIELD_AT(0x00194BD4u); }
                } while (again); }
                c.r[v0].sd[0] = sx(0x00460000u);
                c.r[v1].sd[0] = sx(0x00460000u);
                c.f[24] = ld32(reg(c, v0) + 23828u);
                c.r[s3].d[0] = 0ull;
                c.f[25] = ld32(reg(c, v1) + 23824u);
                c.r[s2].d[0] = c.r[s0].d[0];
                c.r[v0].sd[0] = sx(0x00460000u);
                c.f[0] = ld32(reg(c, v0) + 21964u);
                c.r[v1].sd[0] = sx(f32(5.0f));
                c.f[1] = reg(c, v1);
                c.r[v1].sd[0] = sx(0x00460000u);
                c.f[22] = ld32(reg(c, v1) + 23832u);
                c.r[v0].sd[0] = sx(0x00460000u);
                c.f[21] = ld32(reg(c, v0) + 23836u);
                c.f[23] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                c.budget -= 15;
                { bool again;
                do {
                    c.budget -= 2;
                    li(c, a0, 384u); CALL(fn::operator_new_00100590, 0x00194C58u);
                    c.budget -= 2;
                    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
                        if (!t) {
                            c.r[a0].d[0] = c.r[s1].d[0];
                            c.budget -= 3;
                            li(c, a1, 1u); CALL(fn::sprite_construct_0014C240, 0x00194C6Cu);
                            c.budget -= 1;
                        }
                    }
                    st32(reg(c, s2) + 120u, reg(c, s1));
                    li(c, s1, ld32(reg(c, s2) + 120u));
                    li(c, t9, ld32(reg(c, s1) + 8u));
                    li(c, t9, ld32(reg(c, t9) + 20u));
                    c.budget -= 6;
                    c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x00194C88u);
                    li(c, v1, ld32(reg(c, s0) + menu_seleccion_deslizante::opcion_elegida));
                    c.r[a0].d[0] = c.r[s1].d[0];
                    li(c, v0, ld32(reg(c, s0) + 116u));
                    c.f[12] = c.f[23];
                    li(c, v1, reg(c, v1) << 6);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    st32(reg(c, s1) + 160u, reg(c, v0));
                    st32(reg(c, s1) + 32u, c.f[25]);
                    c.budget -= 10;
                    st32(reg(c, s1) + 36u, c.f[24]); CALL(fn::sprite_set_depth_0014C5F0, 0x00194CB0u);
                    st32(reg(c, s1) + 164u, c.f[22]);
                    li(c, a0, reg(c, s1) + 192u);
                    st32(reg(c, s1) + 168u, c.f[21]);
                    st32(reg(c, s1) + 172u, 0u);
                    c.f[12] = 0u;
                    st32(reg(c, s1) + 176u, 0u);
                    st32(reg(c, s1) + 180u, c.f[22]);
                    c.budget -= 9;
                    st32(reg(c, s1) + 184u, c.f[21]); CALL(fn::set_float_at_12_0015F010, 0x00194CD4u);
                    li(c, t9, ld32(reg(c, s1) + 8u));
                    li(c, t9, ld32(reg(c, t9) + 36u));
                    c.budget -= 4;
                    c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x00194CE4u);
                    li(c, s3, reg(c, s3) + 1u);
                    st32(reg(c, s2) + 168u, 0u);
                    c.r[v0].d[0] = c.r[s3].sd[0] < 2ll ? 1ull : 0ull;
                    c.budget -= 5;
                    again = c.r[v0].d[0] != 0ull; li(c, s2, reg(c, s2) + 4u);
                    if (again) { YIELD_AT(0x00194C50u); }
                } while (again); }
                c.budget -= 2;
                li(c, a0, 64u); CALL(fn::operator_new_00100590, 0x00194D00u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
                    if (t) {
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::texture_construct_0014D5C0, 0x00196340u);
                        c.budget -= 2;
                        st32(reg(c, s0) + 128u, reg(c, s1));
                        YIELD_AT(0x00194D0Cu);
                    } else {
                        st32(reg(c, s0) + 128u, reg(c, s1));
                        c.budget -= 1;
                    }
                }
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
                li(c, v1, ld32(reg(c, s0) + menu_seleccion_deslizante::opcion_elegida));
                c.r[at].d[0] = c.r[v1].sd[0] < 16ll ? 1ull : 0ull;
                c.budget -= 5;
                { const bool t = c.r[at].d[0] == 0ull; li(c, a2, ld32(reg(c, v0) + 1264u));
                    if (t) {
                        c.budget -= 2;
                        li(c, v1, reg(c, v1) - 16u);
                        YIELD_AT(0x00194D2Cu);
                    } else {
                        c.budget -= 2;
                        if (c.r[v1].sd[0] < 0) {
                            li(c, v1, reg(c, v1) + 16u);
                            c.budget -= 1;
                        }
                    }
                }
                li(c, t1, ld32(reg(c, v0) + 8u));
                li(c, v1, reg(c, v1) << 2);
                li(c, a0, ld32(reg(c, s0) + 128u));
                li(c, a3, 0u - 1u);
                c.r[t0].d[0] = 0ull;
                c.r[v0].sd[0] = sx(0x00460000u);
                li(c, v0, reg(c, v0) + 23360u);
                li(c, v0, reg(c, v0) + reg(c, v1));
                li(c, a1, ld32(reg(c, v0)));
                li(c, v1, ld32(reg(c, t1) + 20u));
                li(c, a1, reg(c, a1) << 2);
                li(c, v0, ld32(reg(c, t1) + 24u));
                li(c, v1, reg(c, v1) + reg(c, a1));
                li(c, v1, ld32(reg(c, v1)));
                c.budget -= 16;
                li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::texture_setup_from_tim_header_0014CD50, 0x00194D6Cu);
                li(c, a0, 384u);
                c.budget -= 3;
                st32(reg(c, s0) + 136u, 0u); CALL(fn::operator_new_00100590, 0x00194D78u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
                    if (!t) {
                        c.r[a0].d[0] = c.r[s1].d[0];
                        c.budget -= 3;
                        li(c, a1, 1u); CALL(fn::sprite_construct_0014C240, 0x00194D8Cu);
                    }
                }
                st32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2, reg(c, s1));
                li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
                li(c, t9, ld32(reg(c, a0) + sprite_compuesto::tabla_virtual));
                li(c, t9, ld32(reg(c, t9) + 20u));
                c.budget -= 6;
                VCALL(0x00194DA4u);
                li(c, a2, ld32(reg(c, s0) + 128u));
                c.r[v0].sd[0] = sx(f32(15.0f));
                li(c, a1, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
                c.f[0] = reg(c, v0);
                c.r[a0].sd[0] = sx(f32(25.0f));
                c.r[v1].sd[0] = sx(f32(340.0f));
                st32(reg(c, a1) + sprite_compuesto::puntero_textura, reg(c, a2));
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
                st32(reg(c, v0) + sprite_compuesto::posicion_x, reg(c, a0));
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
                st32(reg(c, v0) + sprite_compuesto::posicion_y, reg(c, v1));
                li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
                c.budget -= 14;
                c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[20]); CALL(fn::sprite_set_depth_0014C5F0, 0x00194DDCu);
                li(c, v0, ld32(reg(c, s0) + 128u));
                c.r[v0].d[0] = ld16(reg(c, v0) + 52u);
                c.budget -= 4;
                if (c.r[v0].sd[0] >= 0) {
                    c.f[0] = reg(c, v0);
                    c.budget -= 3;
                    c.f[1] = fp::cvt_s_w(c.f[0]);
                } else {
                    li(c, v1, reg(c, v0) >> 1);
                    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                    c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                    c.f[0] = reg(c, v1);
                    c.f[1] = fp::cvt_s_w(c.f[0]);
                    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
                    c.budget -= 7;
                }
                li(c, a1, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
                c.r[v0].sd[0] = sx(f32(1.0f));
                c.f[0] = reg(c, v0);
                c.r[a0].sd[0] = sx(f32(64.0f));
                c.r[v1].sd[0] = sx(f32(63.0f));
                st32(reg(c, a1) + sprite_compuesto::ancho, c.f[1]);
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
                st32(reg(c, v0) + sprite_compuesto::alto, reg(c, a0));
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
                st32(reg(c, v0) + sprite_compuesto::recorte_x, 0u);
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
                st32(reg(c, v0) + sprite_compuesto::recorte_y, 0u);
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
                c.f[1] = ld32(reg(c, v0) + sprite_compuesto::ancho);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                st32(reg(c, v0) + sprite_compuesto::recorte_ancho, c.f[0]);
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
                st32(reg(c, v0) + sprite_compuesto::recorte_alto, reg(c, v1));
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
                c.f[12] = ld32(reg(c, s0) + 136u);
                c.budget -= 22;
                li(c, a0, reg(c, v0) + sprite_compuesto::color); CALL(fn::set_float_at_12_0015F010, 0x00194E6Cu);
                li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
                li(c, t9, ld32(reg(c, a0) + sprite_compuesto::tabla_virtual));
                li(c, t9, ld32(reg(c, t9) + 36u));
                c.budget -= 5;
                VCALL(0x00194E80u);
                li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
                li(c, t9, ld32(reg(c, a0) + sprite_compuesto::tabla_virtual));
                li(c, t9, ld32(reg(c, t9) + 40u));
                c.budget -= 5;
                VCALL(0x00194E94u);
                c.budget -= 2;
                li(c, a0, 8u); CALL(fn::operator_new_array_00100480, 0x00194E9Cu);
                st32(reg(c, s0) + menu_seleccion_deslizante::punteros_bloque_textura, reg(c, v0));
                li(c, a0, 124u);
                li(c, v1, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::punteros_bloque_textura));
                li(c, v1, ld32(reg(c, v1) + 8u));
                li(c, a1, ld32(reg(c, v1) + 20u));
                li(c, v1, ld32(reg(c, v1) + 24u));
                li(c, a1, ld32(reg(c, a1) + 440u));
                li(c, v1, reg(c, v1) + reg(c, a1));
                c.budget -= 11;
                st32(reg(c, v0), reg(c, v1)); CALL(fn::operator_new_00100590, 0x00194EC8u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
                    if (!t) {
                        c.r[a0].d[0] = c.r[s1].d[0];
                        c.budget -= 3;
                        li(c, a1, 1u); CALL(fn::construct_003AE8C0, 0x00194EDCu);
                    }
                }
                st32(reg(c, s0) + menu_seleccion_deslizante::capas_sprites, reg(c, s1));
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
                li(c, a2, ld32(reg(c, s0) + menu_seleccion_deslizante::punteros_bloque_textura));
                li(c, a1, ld32(reg(c, v0) + 1404u));
                li(c, a3, ld32(reg(c, v0) + 1264u));
                c.budget -= 7;
                li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::capas_sprites)); CALL(fn::sprite_init_with_texture_block_003AE6D0, 0x00194EF8u);
                c.budget -= 2;
                li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::capas_sprites)); CALL(fn::call_137920_then_1373a0_003AE690, 0x00194F00u);
                c.r[v0].d[0] = ld16(reg(c, s0));
                li(c, v0, reg(c, v0) + 1u);
                c.budget -= 4;
                st16(reg(c, s0), u16(reg(c, v0)));
                c.r[a0].d[0] = c.r[s0].d[0];
                c.budget -= 1;
                c.budget -= 2;
                CALL(fn::menu_update_player_model_rotation_and_color_00196930, 0x00196264u);
                c.budget -= 2;
                c.r[ra].d[0] = ld64(sp0 + 96u);
                ld128(align16(sp0 + 80u), c.r[s3]);
                c.f[25] = ld32(sp0 + 20u);
                ld128(align16(sp0 + 64u), c.r[s2]);
                c.f[24] = ld32(sp0 + 16u);
                ld128(align16(sp0 + 48u), c.r[s1]);
                c.f[23] = ld32(sp0 + 12u);
                ld128(align16(sp0 + 32u), c.r[s0]);
                c.f[22] = ld32(sp0 + 8u);
                c.f[21] = ld32(sp0 + 4u);
                c.f[20] = ld32(sp0);
                c.budget -= 13;
                RETURN_FRAME(768);
            }
            c.budget -= 2;
            li(c, a0, 496u); CALL(fn::operator_new_00100590, 0x00194F18u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0];
                if (t) {
                    li(c, a1, 500u);
                    c.r[a0].d[0] = c.r[s2].d[0];
                    c.r[a2].d[0] = c.r[a1].d[0];
                    c.budget -= 5;
                    c.r[a3].d[0] = c.r[a1].d[0]; CALL(fn::layer_owner_construct_with_three_lists_0031A290, 0x00196364u);
                    li(c, s1, reg(c, s2) + duenio_lista_nodos::bloque_lista_incrustado);
                    li(c, a1, 16u);
                    li(c, a0, reg(c, s1) + 4u);
                    c.r[a2].d[0] = 0ull;
                    c.budget -= 6;
                    st32(reg(c, s2) + duenio_lista_nodos::bloque_lista_incrustado, reg(c, a0)); CALL(fn::pointer_array_construct_with_capacity_00321E50, 0x0019637Cu);
                    c.budget -= 2;
                    li(c, a0, reg(c, s1) + 32u); CALL(fn::set_table_then_calls_0031C550, 0x00196384u);
                    c.r[v0].sd[0] = sx(0x004C0000u);
                    st32(reg(c, s1) + 240u, reg(c, s1));
                    li(c, v0, reg(c, v0) - 27056u);
                    c.r[a0].d[0] = c.r[s2].d[0];
                    st32(reg(c, s2) + duenio_lista_nodos::tabla_virtual, reg(c, v0));
                    c.budget -= 7;
                    li(c, a1, reg(c, s2) + duenio_lista_nodos::objeto_incrustado_enlazado); CALL(fn::set_pointer_236_update_flag_0031A180, 0x001963A0u);
                    c.budget -= 2;
                    li(c, a0, 496u);
                    YIELD_AT(0x00194F24u);
                } else {
                    li(c, a0, 496u);
                    c.budget -= 1;
                }
            }
            c.budget -= 2;
            st32(reg(c, s0) + menu_seleccion_deslizante::capa_jugador_1, reg(c, s2)); CALL(fn::operator_new_00100590, 0x00194F2Cu);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0];
                if (t) {
                    li(c, a1, 500u);
                    c.r[a0].d[0] = c.r[s2].d[0];
                    c.r[a2].d[0] = c.r[a1].d[0];
                    c.budget -= 5;
                    c.r[a3].d[0] = c.r[a1].d[0]; CALL(fn::layer_owner_construct_with_three_lists_0031A290, 0x001963BCu);
                    li(c, s1, reg(c, s2) + duenio_lista_nodos::bloque_lista_incrustado);
                    li(c, a1, 16u);
                    li(c, a0, reg(c, s1) + 4u);
                    c.r[a2].d[0] = 0ull;
                    c.budget -= 6;
                    st32(reg(c, s2) + duenio_lista_nodos::bloque_lista_incrustado, reg(c, a0)); CALL(fn::pointer_array_construct_with_capacity_00321E50, 0x001963D4u);
                    c.budget -= 2;
                    li(c, a0, reg(c, s1) + 32u); CALL(fn::set_table_then_calls_0031C550, 0x001963DCu);
                    c.r[v0].sd[0] = sx(0x004C0000u);
                    st32(reg(c, s1) + 240u, reg(c, s1));
                    li(c, v0, reg(c, v0) - 27056u);
                    c.r[a0].d[0] = c.r[s2].d[0];
                    st32(reg(c, s2) + duenio_lista_nodos::tabla_virtual, reg(c, v0));
                    c.budget -= 7;
                    li(c, a1, reg(c, s2) + duenio_lista_nodos::objeto_incrustado_enlazado); CALL(fn::set_pointer_236_update_flag_0031A180, 0x001963F8u);
                    c.budget -= 2;
                    st32(reg(c, s0) + menu_seleccion_deslizante::capa_jugador_2, reg(c, s2));
                    YIELD_AT(0x00194F38u);
                } else {
                    st32(reg(c, s0) + menu_seleccion_deslizante::capa_jugador_2, reg(c, s2));
                    c.budget -= 1;
                }
            }
            li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
            li(c, v0, ld32(reg(c, v0) + 1276u));
            li(c, a0, ld32(reg(c, v0) + 560u));
            li(c, a2, ld32(reg(c, a0) + 16u));
            c.budget -= 6;
            li(c, a1, ld32(reg(c, s0) + menu_seleccion_deslizante::capa_jugador_1)); CALL(fn::pointer_array_insert_at_index_00321C40, 0x00194F50u);
            li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
            li(c, v0, ld32(reg(c, v0) + 1280u));
            li(c, a0, ld32(reg(c, v0) + 560u));
            li(c, a2, ld32(reg(c, a0) + 16u));
            c.budget -= 6;
            li(c, a1, ld32(reg(c, s0) + menu_seleccion_deslizante::capa_jugador_2)); CALL(fn::pointer_array_insert_at_index_00321C40, 0x00194F68u);
            c.budget -= 2;
            li(c, a0, 48u); CALL(fn::operator_new_00100590, 0x00194F70u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
                if (t) {
                    c.r[v0].sd[0] = sx(f32(0.5f));
                    c.r[v1].sd[0] = sx(0x3ECC0000u);
                    st32(sp0 + 216u, reg(c, v0));
                    c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;  // = 0.4f
                    c.r[v0].sd[0] = sx(f32(1.0f));
                    st32(sp0 + 208u, reg(c, v1));
                    st32(sp0 + 212u, reg(c, v1));
                    c.r[a0].d[0] = c.r[s1].d[0];
                    st32(sp0 + 220u, reg(c, v0));
                    c.budget -= 11;
                    li(c, a1, sp0 + 208u); CALL(fn::construct_00329C10, 0x0019642Cu);
                    c.r[v0].sd[0] = sx(0x004C0000u);
                    li(c, v0, reg(c, v0) - 10288u);
                    c.budget -= 4;
                    st32(reg(c, s1) + objeto_con_vector::tabla_virtual, reg(c, v0));
                    YIELD_AT(0x00194F78u);
                }
            }
            li(c, a0, 64u);
            c.budget -= 3;
            st32(reg(c, s0) + 72u, reg(c, s1)); CALL(fn::operator_new_00100590, 0x00194F84u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
                if (t) {
                    c.r[v0].sd[0] = sx(0x3E990000u);
                    c.r[v1].sd[0] = sx(f32(1.0f));
                    c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;  // = 0.3f
                    st32(sp0 + 668u, reg(c, v1));
                    st32(sp0 + 656u, reg(c, v0));
                    c.r[a0].d[0] = c.r[s1].d[0];
                    c.r[v0].sd[0] = sx(0xBE990000u);
                    li(c, a1, sp0 + 192u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;  // = -0.3f
                    li(c, a2, sp0 + 656u);
                    st32(sp0 + 660u, reg(c, v0));
                    c.r[v0].sd[0] = sx(f32(0.5f));
                    st32(sp0 + 664u, 0u);
                    st32(sp0 + 192u, reg(c, v0));
                    st32(sp0 + 196u, reg(c, v0));
                    st32(sp0 + 200u, reg(c, v0));
                    c.budget -= 18;
                    st32(sp0 + 204u, 0u); CALL(fn::object_init_with_vec4_00329B50, 0x00196484u);
                    c.r[v0].sd[0] = sx(0x004C0000u);
                    li(c, v0, reg(c, v0) - 10320u);
                    c.budget -= 4;
                    st32(reg(c, s1) + objeto_con_vector::tabla_virtual, reg(c, v0));
                    YIELD_AT(0x00194F8Cu);
                }
            }
            li(c, a0, 64u);
            c.budget -= 3;
            st32(reg(c, s0) + 76u, reg(c, s1)); CALL(fn::operator_new_00100590, 0x00194F98u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
                if (!t) {
                    c.r[v0].sd[0] = sx(0x3E990000u);
                    c.r[v1].sd[0] = sx(f32(1.0f));
                    c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;  // = 0.3f
                    st32(sp0 + 652u, reg(c, v1));
                    st32(sp0 + 640u, reg(c, v0));
                    c.r[a0].d[0] = c.r[s1].d[0];
                    st32(sp0 + 644u, reg(c, v0));
                    li(c, a1, sp0 + 176u);
                    c.r[v0].sd[0] = sx(0x3E4C0000u);
                    li(c, a2, sp0 + 640u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.2f
                    st32(sp0 + 648u, 0u);
                    st32(sp0 + 176u, reg(c, v0));
                    st32(sp0 + 180u, reg(c, v0));
                    st32(sp0 + 184u, reg(c, v0));
                    c.budget -= 17;
                    st32(sp0 + 188u, 0u); CALL(fn::object_init_with_vec4_00329B50, 0x00194FE4u);
                    c.r[v0].sd[0] = sx(0x004C0000u);
                    li(c, v0, reg(c, v0) - 10320u);
                    st32(reg(c, s1) + objeto_con_vector::tabla_virtual, reg(c, v0));
                    c.budget -= 3;
                }
            }
            c.r[a0].d[0] = c.r[s0].d[0];
            c.budget -= 3;
            st32(reg(c, s0) + 80u, reg(c, s1)); CALL(fn::menu_attach_objects_to_marked_slots_00196E80, 0x00194FFCu);
            li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
            c.r[a0].d[0] = c.r[s0].d[0];
            c.r[a1].d[0] = 0ull;
            li(c, a2, 1u);
            li(c, v0, ld32(reg(c, v0) + 1276u));
            ld128(align16(reg(c, v0) + 800u), c.r[v1]);
            ld128(align16(reg(c, v0) + 816u), c.r[v0]);
            st128(align16(sp0 + 704u), c.r[v1]);
            c.budget -= 10;
            st128(align16(sp0 + 688u), c.r[v0]); CALL(fn::menu_slide_setup_by_direction_00197CE0, 0x00195024u);
            li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
            li(c, v0, ld32(reg(c, v0) + 1276u));
            c.budget -= 4;
            li(c, a0, reg(c, v0) + 784u); CALL(fn::reset_rig_and_sample_00158B80, 0x00195034u);
            li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
            li(c, a1, reg(c, s0) + menu_seleccion_deslizante::valor_deslizamiento);
            li(c, v0, ld32(reg(c, v0) + 1276u));
            c.budget -= 5;
            li(c, a0, reg(c, v0) + 784u); CALL(fn::camera_rig_advance_animation_001588C0, 0x00195048u);
            li(c, a1, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
            ld128(align16(sp0 + 704u), c.r[v1]);
            ld128(align16(sp0 + 688u), c.r[v0]);
            li(c, a0, ld32(reg(c, a1) + 1276u));
            ld128(align16(reg(c, a0) + 800u), c.r[a0]);
            st128(align16(reg(c, a1) + 1296u), c.r[a0]);
            li(c, a1, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
            li(c, a0, ld32(reg(c, a1) + 1276u));
            ld128(align16(reg(c, a0) + 816u), c.r[a0]);
            st128(align16(reg(c, a1) + 1312u), c.r[a0]);
            li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
            li(c, a1, ld32(reg(c, a0) + 1276u));
            st128(align16(reg(c, a1) + 800u), c.r[v1]);
            li(c, a0, reg(c, a1) + 784u);
            st128(align16(reg(c, a1) + 816u), c.r[v0]);
            c.budget -= 17;
            st32(reg(c, a1) + 832u, 0u); CALL(fn::camera_rig_look_at_001597F0, 0x0019508Cu);
            c.r[v0].sd[0] = sx(0x00460000u);
            li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
            ld128(align16(reg(c, v0) + 23776u), c.r[v1]);
            li(c, a1, ld32(reg(c, a0) + 1280u));
            c.r[v0].sd[0] = sx(0x00460000u);
            ld128(align16(reg(c, v0) + 23792u), c.r[v0]);
            st128(align16(reg(c, a1) + 800u), c.r[v1]);
            li(c, a0, reg(c, a1) + 784u);
            st128(align16(reg(c, a1) + 816u), c.r[v0]);
            c.budget -= 11;
            st32(reg(c, a1) + 832u, 0u); CALL(fn::camera_rig_look_at_001597F0, 0x001950B8u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_1); CALL(fn::color_animation_stop_002238E0, 0x001950C0u);
            c.r[v0].sd[0] = sx(f32(100.0f));
            li(c, v1, 1u);
            st32(reg(c, s0) + 192u, reg(c, v0));
            c.f[12] = 0u;
            st32(reg(c, s0) + 196u, reg(c, v0));
            li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_1);
            c.r[v0].sd[0] = sx(f32(61.0f));
            st16(reg(c, s0) + menu_seleccion_deslizante::animacion_color_1_curva, u16(reg(c, v1)));
            c.f[14] = reg(c, v0);
            c.budget -= 11;
            c.f[13] = c.f[12]; CALL(fn::menu_point_2d_move_with_delta_001968F0, 0x001950ECu);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_2); CALL(fn::color_animation_stop_002238E0, 0x001950F4u);
            c.r[v0].sd[0] = sx(f32(-50.0f));
            st32(reg(c, s0) + 272u, 0u);
            c.f[12] = reg(c, v0);
            li(c, v1, 1u);
            st32(reg(c, s0) + 276u, 0u);
            li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_2);
            c.r[v0].sd[0] = sx(f32(60.0f));
            st16(reg(c, s0) + menu_seleccion_deslizante::animacion_color_2_curva, u16(reg(c, v1)));
            c.f[14] = reg(c, v0);
            c.budget -= 11;
            c.f[13] = c.f[12]; CALL(fn::menu_point_2d_move_with_delta_001968F0, 0x00195120u);
            st32(reg(c, s0) + 92u, 0u);
            c.r[v0].sd[0] = sx(f32(1.0f));
            st32(sp0 + 604u, 0u);
            st32(sp0 + 592u, reg(c, v0));
            st32(sp0 + 596u, reg(c, v0));
            st32(sp0 + 600u, reg(c, v0));
            li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
            c.r[a1].d[0] = ld16(reg(c, s0) + menu_seleccion_deslizante::indice_jugador);
            c.budget -= 10;
            li(c, a2, sp0 + 592u); CALL(fn::menu_set_player_model_color_00198B20, 0x00195148u);
            li(c, v0, 5u);
            c.budget -= 3;
            st16(reg(c, s0), u16(reg(c, v0)));
            c.r[a0].d[0] = c.r[s0].d[0];
            c.budget -= 1;
            c.budget -= 2;
            CALL(fn::menu_update_player_model_rotation_and_color_00196930, 0x00196264u);
            c.budget -= 2;
            c.r[ra].d[0] = ld64(sp0 + 96u);
            ld128(align16(sp0 + 80u), c.r[s3]);
            c.f[25] = ld32(sp0 + 20u);
            ld128(align16(sp0 + 64u), c.r[s2]);
            c.f[24] = ld32(sp0 + 16u);
            ld128(align16(sp0 + 48u), c.r[s1]);
            c.f[23] = ld32(sp0 + 12u);
            ld128(align16(sp0 + 32u), c.r[s0]);
            c.f[22] = ld32(sp0 + 8u);
            c.f[21] = ld32(sp0 + 4u);
            c.f[20] = ld32(sp0);
            c.budget -= 13;
            RETURN_FRAME(768);
        }
        c.f[12] = c.f[20];
        c.budget -= 3;
        li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_1); CALL(fn::vector3_tween_update_00223580, 0x00195160u);
        c.f[2] = ld32(reg(c, s0) + 192u);
        c.r[v0].sd[0] = sx(f32(100.0f));
        c.f[1] = reg(c, v0);
        li(c, a1, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
        c.f[3] = 0u;
        li(c, a0, sp0 + 576u);
        c.r[v0].sd[0] = sx(f32(8.0f));
        c.f[0] = reg(c, v0);
        c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
        ld128(align16(reg(c, a1) + 1312u), c.r[v0]);
        c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[0]);
        st128(align16(sp0 + 560u), c.r[v0]);
        c.budget -= 16;
        c.f[12] = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[1]); CALL(fn::menu_vector_scale_into_field_1296_0019D000, 0x001951A0u);
        li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
        ld128(align16(sp0 + 576u), c.r[v1]);
        ld128(align16(sp0 + 560u), c.r[v0]);
        li(c, a1, ld32(reg(c, a0) + 1276u));
        st128(align16(reg(c, a1) + 800u), c.r[v1]);
        li(c, a0, reg(c, a1) + 784u);
        st128(align16(reg(c, a1) + 816u), c.r[v0]);
        c.budget -= 9;
        st32(reg(c, a1) + 832u, 0u); CALL(fn::camera_rig_look_at_001597F0, 0x001951C4u);
        c.r[v0].sd[0] = sx(0x00510000u);
        c.f[12] = ld32(reg(c, v0) + 5904u);
        c.budget -= 4;
        li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_2); CALL(fn::vector3_tween_update_00223580, 0x001951D4u);
        c.f[0] = ld32(reg(c, s0) + 272u);
        li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
        st32(reg(c, v0) + 1328u, c.f[0]);
        c.r[v0].d[0] = ld8(reg(c, s0) + menu_seleccion_deslizante::animacion_color_2);
        c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
        c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
        c.budget -= 8;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00196258; } }
        li(c, v0, 1u);
        c.r[v1].sd[0] = sx(f32(-50.0f));
        st32(reg(c, s0) + 416u, reg(c, v0));
        li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
        st32(reg(c, v0) + 1328u, reg(c, v1));
        li(c, v1, ld32(reg(c, s0) + menu_seleccion_deslizante::capa_jugador_2));
        li(c, a1, ld32(reg(c, s0) + menu_seleccion_deslizante::capa_jugador_1));
        c.r[v0].d[0] = ld16(reg(c, s0) + menu_seleccion_deslizante::indice_jugador);
        li(c, t1, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
        if (c.r[v0].d[0] != 0) c.r[a1].d[0] = c.r[v1].d[0];
        c.r[t0].sd[0] = i16(ld16(reg(c, gp) - 32536u));
        c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[a3].sd[0] = i16(ld16(reg(c, gp) - 32534u));
        li(c, v1, reg(c, a0) << 1);
        c.r[a2].sd[0] = i16(ld16(reg(c, gp) - 32532u));
        li(c, v0, reg(c, v1) + sp0);
        st16(sp0 + 760u, u16(reg(c, t0)));
        st16(sp0 + 762u, u16(reg(c, a3)));
        st16(sp0 + 764u, u16(reg(c, a2)));
        c.r[v0].d[0] = ld16(reg(c, v0) + 760u);
        c.budget -= 22;
        if (c.r[v0].d[0] == 0ull) {
            li(c, v0, reg(c, a0) << 2);
            li(c, v0, reg(c, v0) + reg(c, t1));
            li(c, a0, ld32(reg(c, v0) + 1352u));
            li(c, t9, ld32(reg(c, a0) + 56u));
            li(c, t9, ld32(reg(c, t9) + 128u));
            c.budget -= 7;
            c.r[a2].d[0] = c.r[a1].d[0]; VCALL(0x00195268u);
            c.budget -= 2;
            li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
        } else {
            li(c, v0, ld32(reg(c, t1) + 1332u));
            li(c, v1, reg(c, v1) + reg(c, a0));
            li(c, v1, reg(c, v1) << 8);
            li(c, a0, reg(c, v0) + reg(c, v1));
            li(c, t9, ld32(reg(c, a0) + 12u));
            li(c, t9, ld32(reg(c, t9) + 24u));
            c.budget -= 8;
            c.r[a2].d[0] = 0ull; VCALL(0x00195290u);
            li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
            c.budget -= 1;
        }
        li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::panel_activo));
        li(c, t9, ld32(reg(c, a0) + sprite_compuesto::tabla_virtual));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, v0) + reg(c, s0));
        li(c, t9, ld32(reg(c, t9) + 40u));
        c.budget -= 7;
        li(c, s1, ld32(reg(c, v0) + 120u)); VCALL(0x001952B0u);
        li(c, t9, ld32(reg(c, s1) + 8u));
        li(c, t9, ld32(reg(c, t9) + 40u));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x001952C0u);
        c.budget -= 2;
        li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_3); CALL(fn::color_animation_stop_002238E0, 0x001952C8u);
        c.r[v0].sd[0] = sx(f32(1.0f));
        st32(sp0 + 544u, 0u);
        st32(sp0 + 556u, reg(c, v0));
        li(c, a0, sp0 + 544u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(sp0 + 548u, 0u);
        ld128(align16(reg(c, v0) + 23776u), c.r[v0]);
        st32(sp0 + 552u, 0u);
        c.budget -= 10;
        st128(align16(sp0 + 544u), c.r[v0]); CALL(fn::get_float_at_0_00194890, 0x001952F0u);
        c.f[21] = c.f[0];
        c.budget -= 3;
        li(c, a0, sp0 + 544u); CALL(fn::get_float_at_4_00194880, 0x001952FCu);
        c.f[20] = c.f[0];
        c.budget -= 3;
        li(c, a0, sp0 + 544u); CALL(fn::get_float_at_8_00194870, 0x00195308u);
        c.f[12] = c.f[21];
        li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_3);
        c.f[13] = c.f[20];
        c.budget -= 5;
        c.f[14] = c.f[0]; CALL(fn::set_three_floats_at_16_001968E0, 0x0019531Cu);
        c.r[v0].sd[0] = sx(f32(1.0f));
        st32(sp0 + 528u, 0u);
        st32(sp0 + 540u, reg(c, v0));
        li(c, a0, sp0 + 528u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(sp0 + 532u, 0u);
        ld128(align16(reg(c, v0) + 23744u), c.r[v0]);
        st32(sp0 + 536u, 0u);
        c.budget -= 10;
        st128(align16(sp0 + 528u), c.r[v0]); CALL(fn::get_float_at_0_00194890, 0x00195344u);
        c.f[21] = c.f[0];
        c.budget -= 3;
        li(c, a0, sp0 + 528u); CALL(fn::get_float_at_4_00194880, 0x00195350u);
        c.f[20] = c.f[0];
        c.budget -= 3;
        li(c, a0, sp0 + 528u); CALL(fn::get_float_at_8_00194870, 0x0019535Cu);
        c.r[v0].sd[0] = sx(f32(61.0f));
        li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_3);
        c.f[15] = reg(c, v0);
        c.f[12] = c.f[21];
        c.f[13] = c.f[20];
        c.budget -= 7;
        c.f[14] = c.f[0]; CALL(fn::set_axes_00194720, 0x00195378u);
        li(c, a0, 2u);
        c.r[v0].sd[0] = sx(f32(61.0f));
        c.r[v1].sd[0] = sx(f32(100.0f));
        st16(reg(c, s0) + menu_seleccion_deslizante::animacion_color_3_curva, u16(reg(c, a0)));
        st32(reg(c, s0) + 192u, reg(c, v1));
        c.f[12] = 0u;
        st32(reg(c, s0) + 196u, reg(c, v1));
        c.f[14] = reg(c, v0);
        st16(reg(c, s0) + menu_seleccion_deslizante::animacion_color_1_curva, u16(reg(c, a0)));
        c.f[13] = c.f[12];
        c.budget -= 12;
        li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_1); CALL(fn::menu_point_2d_move_with_delta_001968F0, 0x001953A8u);
        st32(reg(c, s0) + 420u, 0u);
        li(c, v0, 1u);
        st8(reg(c, s0) + 424u, u8(reg(c, v0)));
        li(c, v0, 10u);
        c.budget -= 6;
        st16(reg(c, s0), u16(reg(c, v0)));
        c.r[a0].d[0] = c.r[s0].d[0];
        c.budget -= 1;
        c.budget -= 2;
        CALL(fn::menu_update_player_model_rotation_and_color_00196930, 0x00196264u);
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 96u);
        ld128(align16(sp0 + 80u), c.r[s3]);
        c.f[25] = ld32(sp0 + 20u);
        ld128(align16(sp0 + 64u), c.r[s2]);
        c.f[24] = ld32(sp0 + 16u);
        ld128(align16(sp0 + 48u), c.r[s1]);
        c.f[23] = ld32(sp0 + 12u);
        ld128(align16(sp0 + 32u), c.r[s0]);
        c.f[22] = ld32(sp0 + 8u);
        c.f[21] = ld32(sp0 + 4u);
        c.f[20] = ld32(sp0);
        c.budget -= 13;
        RETURN_FRAME(768);
    }
    c.f[12] = c.f[20];
    li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_1);
    c.budget -= 4;
    c.r[s2].d[0] = 1ull; CALL(fn::vector3_tween_update_00223580, 0x001953D0u);
    c.f[2] = ld32(reg(c, s0) + 192u);
    c.r[v1].sd[0] = sx(f32(100.0f));
    c.f[1] = reg(c, v1);
    c.r[v0].sd[0] = sx(f32(8.0f));
    li(c, a1, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    c.f[0] = reg(c, v0);
    li(c, a0, sp0 + 512u);
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    ld128(align16(reg(c, a1) + 1312u), c.r[v0]);
    st128(align16(sp0 + 496u), c.r[v0]);
    c.budget -= 12;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]); CALL(fn::menu_vector_scale_into_field_1296_0019D000, 0x00195400u);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    ld128(align16(sp0 + 512u), c.r[v1]);
    ld128(align16(sp0 + 496u), c.r[v0]);
    li(c, a1, ld32(reg(c, a0) + 1276u));
    st128(align16(reg(c, a1) + 800u), c.r[v1]);
    li(c, a0, reg(c, a1) + 784u);
    st128(align16(reg(c, a1) + 816u), c.r[v0]);
    c.budget -= 9;
    st32(reg(c, a1) + 832u, 0u); CALL(fn::camera_rig_look_at_001597F0, 0x00195424u);
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[12] = ld32(reg(c, v0) + 5904u);
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_3); CALL(fn::vector3_tween_update_00223580, 0x00195434u);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    c.r[v0].sd[0] = sx(0x00460000u);
    ld128(align16(reg(c, s0) + 352u), c.r[v1]);
    ld128(align16(reg(c, v0) + 23792u), c.r[v0]);
    li(c, a1, ld32(reg(c, a0) + 1280u));
    st128(align16(reg(c, a1) + 800u), c.r[v1]);
    li(c, a0, reg(c, a1) + 784u);
    st128(align16(reg(c, a1) + 816u), c.r[v0]);
    c.budget -= 10;
    st32(reg(c, a1) + 832u, 0u); CALL(fn::camera_rig_look_at_001597F0, 0x0019545Cu);
    c.r[v0].d[0] = ld8(reg(c, s0) + menu_seleccion_deslizante::animacion_color_1);
    c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    if (c.r[v0].d[0] != 0ull) {
        c.r[s2].d[0] = 0ull;
        c.budget -= 1;
    }
    c.f[4] = ld32(reg(c, s0) + 92u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[3] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[4]) < fp::key(c.f[3]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00196494; } }
L_00195490:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[1] = ld32(reg(c, v0) + 5904u);
    c.f[2] = ld32(reg(c, s0) + 420u);
    c.r[v0].sd[0] = sx(f32(31.0f));
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 10;
    { const bool t = !(c.fcr31 & kFpuCondition); st32(reg(c, s0) + 420u, c.f[1]);  if (t) { goto L_00195568; } }
    c.f[4] = ld32(reg(c, s0) + 136u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[3] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[4]) < fp::key(c.f[3]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00196514; } }
    c.r[v0].sd[0] = sx(0x3D080000u);
    c.budget -= 1;
L_001954D8:;
    li(c, v1, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
    c.r[v0].d[0] = c.r[v0].d[0] | 34953ull;  // = 0.033333335f
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::panel_activo));
    c.f[3] = reg(c, v0);
    c.f[0] = 0u;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[2] = ld32(reg(c, v0) + 5904u);
    c.f[1] = ld32(reg(c, v1) + sprite_compuesto::color_alfa);
    li(c, v0, reg(c, a0) << 2);
    li(c, v0, reg(c, v0) + reg(c, s0));
    li(c, a0, reg(c, v1) + sprite_compuesto::color);
    li(c, s1, ld32(reg(c, v0) + 120u));
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 15;
    c.f[12] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[2]); CALL(fn::set_float_at_12_0015F010, 0x00195514u);
    li(c, v1, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[12] = reg(c, v0);
    c.f[0] = ld32(reg(c, v1) + sprite_compuesto::color_alfa);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[12]));
    c.budget -= 7;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        li(c, a0, reg(c, v1) + sprite_compuesto::color); CALL(fn::set_float_at_12_0015F010, 0x00196580u);
        c.budget -= 2;
        li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
        YIELD_AT(0x00195538u);
    } else {
        c.r[s2].d[0] = 0ull;
        li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
        c.budget -= 2;
    }
    c.f[12] = ld32(reg(c, v0) + sprite_compuesto::color_alfa);
    c.budget -= 3;
    li(c, a0, reg(c, s1) + 192u); CALL(fn::set_float_at_12_0015F010, 0x00195544u);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
    li(c, t9, ld32(reg(c, a0) + sprite_compuesto::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 5;
    VCALL(0x00195558u);
    li(c, t9, ld32(reg(c, s1) + 8u));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x00195568u);
L_00195568:;
    c.budget -= 2;
    { const bool t = c.r[s2].d[0] == 0ull;  if (t) { goto L_00196258; } }
    c.r[v0].d[0] = ld16(reg(c, s0) + menu_seleccion_deslizante::indice_jugador);
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        li(c, a1, 1u);
        c.r[a0].d[0] = c.r[s0].d[0];
        c.budget -= 4;
        c.r[a2].d[0] = c.r[a1].d[0]; CALL(fn::apply_layers_00196C10, 0x0019558Cu);
        li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
        c.r[v1].d[0] = ld16(reg(c, v0) + 1384u);
        c.r[v0].d[0] = c.r[v1].d[0] & 1ull;
        c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
        c.budget -= 6;
        if (c.r[v0].d[0] == 0ull) {
            c.r[v0].d[0] = c.r[v1].d[0] & 2ull;
            c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001955DC; } }
        }
        c.r[a0].d[0] = c.r[s0].d[0];
        li(c, a1, 1u);
        c.budget -= 4;
        li(c, a2, 2u); CALL(fn::apply_layers_00196C10, 0x001955C4u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull; li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::capas_sprites));  if (t) { goto L_001955E0; } }
    }
    c.r[a0].d[0] = c.r[s0].d[0];
    li(c, a1, 1u);
    c.budget -= 4;
    li(c, a2, 2u); CALL(fn::apply_layers_00196C10, 0x001955DCu);
L_001955DC:;
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::capas_sprites));
    c.budget -= 1;
L_001955E0:;
    c.r[a1].d[0] = 0ull;
    c.budget -= 3;
    c.r[a2].d[0] = 0ull; CALL(fn::menu_children_call_method_160_by_index_0025D790, 0x001955ECu);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::capas_sprites));
    li(c, a1, 1u);
    c.budget -= 4;
    c.r[a2].d[0] = 0ull; CALL(fn::menu_children_call_method_160_by_index_0025D790, 0x001955FCu);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::capas_sprites));
    li(c, a1, 2u);
    c.budget -= 4;
    c.r[a2].d[0] = 0ull; CALL(fn::menu_children_call_method_160_by_index_0025D790, 0x0019560Cu);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::capas_sprites));
    li(c, a1, 3u);
    c.budget -= 4;
    c.r[a2].d[0] = 0ull; CALL(fn::menu_children_call_method_160_by_index_0025D790, 0x0019561Cu);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::capas_sprites));
    li(c, a1, 4u);
    c.budget -= 4;
    c.r[a2].d[0] = 0ull; CALL(fn::menu_children_call_method_160_by_index_0025D790, 0x0019562Cu);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::capas_sprites));
    li(c, a1, 5u);
    c.budget -= 4;
    c.r[a2].d[0] = 0ull; CALL(fn::menu_children_call_method_160_by_index_0025D790, 0x0019563Cu);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::capas_sprites));
    li(c, a1, 6u);
    c.budget -= 4;
    c.r[a2].d[0] = 0ull; CALL(fn::menu_children_call_method_160_by_index_0025D790, 0x0019564Cu);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::capas_sprites));
    li(c, a1, 7u);
    c.budget -= 4;
    c.r[a2].d[0] = 0ull; CALL(fn::menu_children_call_method_160_by_index_0025D790, 0x0019565Cu);
    li(c, v0, 20u);
    st16(reg(c, s0), u16(reg(c, v0)));
    st32(reg(c, s0) + menu_seleccion_deslizante::paso_intercambio, 0u);
    c.budget -= 5;
    st8(reg(c, s0) + menu_seleccion_deslizante::estado_deslizamiento, u8(estado_deslizamiento::en_reposo));
    c.r[a0].d[0] = c.r[s0].d[0];
    c.budget -= 1;
    c.budget -= 2;
    CALL(fn::menu_update_player_model_rotation_and_color_00196930, 0x00196264u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 96u);
    ld128(align16(sp0 + 80u), c.r[s3]);
    c.f[25] = ld32(sp0 + 20u);
    ld128(align16(sp0 + 64u), c.r[s2]);
    c.f[24] = ld32(sp0 + 16u);
    ld128(align16(sp0 + 48u), c.r[s1]);
    c.f[23] = ld32(sp0 + 12u);
    ld128(align16(sp0 + 32u), c.r[s0]);
    c.f[22] = ld32(sp0 + 8u);
    c.f[21] = ld32(sp0 + 4u);
    c.f[20] = ld32(sp0);
    c.budget -= 13;
    RETURN_FRAME(768);
L_00195670:;
    c.f[12] = c.f[20];
    c.budget -= 3;
    c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::update_slide_001974C0, 0x0019567Cu);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::mode_select_panel_swap_anim_00197EC0, 0x00195684u);
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::opcion_elegida));
    c.r[at].d[0] = c.r[v0].sd[0] < 16ll ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[at].d[0] == 0ull) {
        c.budget -= 2;
        li(c, v0, reg(c, v0) - 16u);
        YIELD_AT(0x001956A0u);
    } else {
        c.budget -= 2;
        if (c.r[v0].sd[0] < 0) {
            li(c, v0, reg(c, v0) + 16u);
            c.budget -= 1;
        }
    }
    li(c, a1, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    li(c, v1, reg(c, v0) << 2);
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, a2, 1u);
    li(c, v0, reg(c, v0) + 23360u);
    li(c, a0, ld32(reg(c, s0) + 128u));
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.r[a3].d[0] = c.r[a2].d[0];
    li(c, v0, ld32(reg(c, v0)));
    li(c, t0, ld32(reg(c, a1) + 8u));
    li(c, v1, ld32(reg(c, t0) + 20u));
    li(c, a1, reg(c, v0) << 2);
    li(c, v0, ld32(reg(c, t0) + 24u));
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, ld32(reg(c, v1)));
    c.budget -= 17;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::texture_set_image_and_palette_data_0014CC60, 0x001956E4u);
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::paso_intercambio));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00196590; } }
    c.r[v0].d[0] = ld8(reg(c, s0) + menu_seleccion_deslizante::estado_deslizamiento);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != estado_deslizamiento::en_reposo;  if (t) { goto L_00196590; } }
    c.r[v0].d[0] = 1ull;
    c.budget -= 1;
L_00195700:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00196258; } }
    c.r[v1].d[0] = c.r[s2].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[v1].d[0] & 16ull;
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = c.r[s0].d[0];
        c.budget -= 3;
        c.r[a1].d[0] = 0ull; CALL(fn::menu_cursor_move_and_play_sound_00197080, 0x001965A4u);
        c.budget -= 2;
        YIELD_AT(0x00196258u);
        c.r[a0].d[0] = c.r[s0].d[0];
        c.budget -= 1;
        c.budget -= 2;
        CALL(fn::menu_update_player_model_rotation_and_color_00196930, 0x00196264u);
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 96u);
        ld128(align16(sp0 + 80u), c.r[s3]);
        c.f[25] = ld32(sp0 + 20u);
        ld128(align16(sp0 + 64u), c.r[s2]);
        c.f[24] = ld32(sp0 + 16u);
        ld128(align16(sp0 + 48u), c.r[s1]);
        c.f[23] = ld32(sp0 + 12u);
        ld128(align16(sp0 + 32u), c.r[s0]);
        c.f[22] = ld32(sp0 + 8u);
        c.f[21] = ld32(sp0 + 4u);
        c.f[20] = ld32(sp0);
        c.budget -= 13;
        RETURN_FRAME(768);
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 64ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = c.r[s0].d[0];
        c.budget -= 3;
        li(c, a1, 1u); CALL(fn::menu_cursor_move_and_play_sound_00197080, 0x001965B8u);
        c.budget -= 2;
        YIELD_AT(0x00196258u);
        c.r[a0].d[0] = c.r[s0].d[0];
        c.budget -= 1;
        c.budget -= 2;
        CALL(fn::menu_update_player_model_rotation_and_color_00196930, 0x00196264u);
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 96u);
        ld128(align16(sp0 + 80u), c.r[s3]);
        c.f[25] = ld32(sp0 + 20u);
        ld128(align16(sp0 + 64u), c.r[s2]);
        c.f[24] = ld32(sp0 + 16u);
        ld128(align16(sp0 + 48u), c.r[s1]);
        c.f[23] = ld32(sp0 + 12u);
        ld128(align16(sp0 + 32u), c.r[s0]);
        c.f[22] = ld32(sp0 + 8u);
        c.f[21] = ld32(sp0 + 4u);
        c.f[20] = ld32(sp0);
        c.budget -= 13;
        RETURN_FRAME(768);
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 128ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = c.r[s0].d[0];
        c.budget -= 3;
        li(c, a1, 2u); CALL(fn::menu_cursor_move_and_play_sound_00197080, 0x001965CCu);
        c.budget -= 2;
        YIELD_AT(0x00196258u);
        c.r[a0].d[0] = c.r[s0].d[0];
        c.budget -= 1;
        c.budget -= 2;
        CALL(fn::menu_update_player_model_rotation_and_color_00196930, 0x00196264u);
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 96u);
        ld128(align16(sp0 + 80u), c.r[s3]);
        c.f[25] = ld32(sp0 + 20u);
        ld128(align16(sp0 + 64u), c.r[s2]);
        c.f[24] = ld32(sp0 + 16u);
        ld128(align16(sp0 + 48u), c.r[s1]);
        c.f[23] = ld32(sp0 + 12u);
        ld128(align16(sp0 + 32u), c.r[s0]);
        c.f[22] = ld32(sp0 + 8u);
        c.f[21] = ld32(sp0 + 4u);
        c.f[20] = ld32(sp0);
        c.budget -= 13;
        RETURN_FRAME(768);
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 32ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = c.r[s0].d[0];
        c.budget -= 3;
        li(c, a1, 3u); CALL(fn::menu_cursor_move_and_play_sound_00197080, 0x001965E0u);
        c.budget -= 2;
        YIELD_AT(0x00196258u);
        c.r[a0].d[0] = c.r[s0].d[0];
        c.budget -= 1;
        c.budget -= 2;
        CALL(fn::menu_update_player_model_rotation_and_color_00196930, 0x00196264u);
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 96u);
        ld128(align16(sp0 + 80u), c.r[s3]);
        c.f[25] = ld32(sp0 + 20u);
        ld128(align16(sp0 + 64u), c.r[s2]);
        c.f[24] = ld32(sp0 + 16u);
        ld128(align16(sp0 + 48u), c.r[s1]);
        c.f[23] = ld32(sp0 + 12u);
        ld128(align16(sp0 + 32u), c.r[s0]);
        c.f[22] = ld32(sp0 + 8u);
        c.f[21] = ld32(sp0 + 4u);
        c.f[20] = ld32(sp0);
        c.budget -= 13;
        RETURN_FRAME(768);
    }
    c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[v1].d[0] & 16384ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_001965E8; } }
    c.r[v0].d[0] = c.r[v1].d[0] & 8192ull;
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00196258; } }
    c.r[a2].sd[0] = sx(0x003E0000u);
    li(c, a1, sp0 + 112u);
    li(c, a2, reg(c, a2) - 496u);
    li(c, a0, 8u);
    c.budget -= 4;
    { bool again;
    do {
        c.r[v1].sd[0] = i16(ld16(reg(c, a2)));
        li(c, a0, reg(c, a0) - 1u);
        c.r[v0].sd[0] = i16(ld16(reg(c, a2) + 2u));
        st16(reg(c, a1), u16(reg(c, v1)));
        st16(reg(c, a1) + 2u, u16(reg(c, v0)));
        li(c, a2, reg(c, a2) + 4u);
        c.budget -= 8;
        again = c.r[a0].sd[0] > 0; li(c, a1, reg(c, a1) + 4u);
        if (again) { YIELD_AT(0x00195768u); }
    } while (again); }
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    li(c, a0, ld32(reg(c, v0) + 1268u));
    c.budget -= 4;
    if (c.r[a0].d[0] != 0ull) {
        c.r[a1].d[0] = ld16(sp0 + 116u);
        li(c, a2, 127u);
        c.budget -= 4;
        li(c, a3, 64u); CALL(fn::sound_bank_play_001CC8C0, 0x001957A8u);
    }
    c.r[v0].sd[0] = sx(f32(100.0f));
    st32(reg(c, s0) + 192u, 0u);
    c.f[12] = reg(c, v0);
    li(c, v1, 1u);
    st32(reg(c, s0) + 196u, 0u);
    li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_1);
    c.r[v0].sd[0] = sx(f32(61.0f));
    st16(reg(c, s0) + menu_seleccion_deslizante::animacion_color_1_curva, u16(reg(c, v1)));
    c.f[14] = reg(c, v0);
    c.budget -= 11;
    c.f[13] = c.f[12]; CALL(fn::menu_point_2d_move_with_delta_001968F0, 0x001957D4u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 448u, 0u);
    st32(sp0 + 460u, reg(c, v0));
    li(c, a0, sp0 + 448u);
    c.r[v0].sd[0] = sx(0x00460000u);
    st32(sp0 + 452u, 0u);
    ld128(align16(reg(c, v0) + 23776u), c.r[v0]);
    st32(sp0 + 456u, 0u);
    c.budget -= 10;
    st128(align16(sp0 + 448u), c.r[v0]); CALL(fn::get_float_at_0_00194890, 0x001957FCu);
    c.f[21] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 448u); CALL(fn::get_float_at_4_00194880, 0x00195808u);
    c.f[20] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 448u); CALL(fn::get_float_at_8_00194870, 0x00195814u);
    c.r[v0].sd[0] = sx(f32(61.0f));
    li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_3);
    c.f[15] = reg(c, v0);
    c.f[12] = c.f[21];
    c.f[13] = c.f[20];
    c.budget -= 7;
    c.f[14] = c.f[0]; CALL(fn::set_axes_00194720, 0x00195830u);
    li(c, v0, 1u);
    c.r[a0].d[0] = c.r[s0].d[0];
    st16(reg(c, s0) + menu_seleccion_deslizante::animacion_color_3_curva, u16(reg(c, v0)));
    c.r[a1].d[0] = 0ull;
    li(c, v1, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    c.r[a2].d[0] = 0ull;
    li(c, v0, ld32(reg(c, v1) + 1276u));
    ld128(align16(reg(c, v0) + 800u), c.r[v0]);
    st128(align16(reg(c, v1) + 1296u), c.r[v0]);
    li(c, v1, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    li(c, v0, ld32(reg(c, v1) + 1276u));
    ld128(align16(reg(c, v0) + 816u), c.r[v0]);
    st128(align16(reg(c, v1) + 1312u), c.r[v0]);
    st32(reg(c, s0) + 420u, 0u);
    li(c, v1, ld32(reg(c, s0) + menu_seleccion_deslizante::opcion_elegida));
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    st32(reg(c, v0) + 1372u, reg(c, v1));
    li(c, v1, ld32(reg(c, s0) + 160u));
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    c.budget -= 21;
    st32(reg(c, v0) + 1376u, reg(c, v1)); CALL(fn::apply_layers_00196C10, 0x00195884u);
    li(c, v0, 30u);
    c.budget -= 3;
    st16(reg(c, s0), u16(reg(c, v0)));
    c.r[a0].d[0] = c.r[s0].d[0];
    c.budget -= 1;
    c.budget -= 2;
    CALL(fn::menu_update_player_model_rotation_and_color_00196930, 0x00196264u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 96u);
    ld128(align16(sp0 + 80u), c.r[s3]);
    c.f[25] = ld32(sp0 + 20u);
    ld128(align16(sp0 + 64u), c.r[s2]);
    c.f[24] = ld32(sp0 + 16u);
    ld128(align16(sp0 + 48u), c.r[s1]);
    c.f[23] = ld32(sp0 + 12u);
    ld128(align16(sp0 + 32u), c.r[s0]);
    c.f[22] = ld32(sp0 + 8u);
    c.f[21] = ld32(sp0 + 4u);
    c.f[20] = ld32(sp0);
    c.budget -= 13;
    RETURN_FRAME(768);
L_00195890:;
    li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_1);
    c.r[s1].d[0] = 1ull;
    c.budget -= 4;
    c.f[12] = c.f[20]; CALL(fn::vector3_tween_update_00223580, 0x001958A0u);
    c.f[2] = ld32(reg(c, s0) + 192u);
    c.r[v1].sd[0] = sx(f32(100.0f));
    c.f[1] = reg(c, v1);
    c.r[v0].sd[0] = sx(f32(8.0f));
    li(c, a1, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    c.f[0] = reg(c, v0);
    li(c, a0, sp0 + 400u);
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    ld128(align16(reg(c, a1) + 1312u), c.r[v0]);
    st128(align16(sp0 + 384u), c.r[v0]);
    c.budget -= 12;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]); CALL(fn::menu_vector_scale_into_field_1296_0019D000, 0x001958D0u);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    ld128(align16(sp0 + 400u), c.r[v1]);
    ld128(align16(sp0 + 384u), c.r[v0]);
    li(c, a1, ld32(reg(c, a0) + 1276u));
    st128(align16(reg(c, a1) + 800u), c.r[v1]);
    li(c, a0, reg(c, a1) + 784u);
    st128(align16(reg(c, a1) + 816u), c.r[v0]);
    c.budget -= 9;
    st32(reg(c, a1) + 832u, 0u); CALL(fn::camera_rig_look_at_001597F0, 0x001958F4u);
    li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_3);
    c.budget -= 3;
    c.f[12] = c.f[20]; CALL(fn::vector3_tween_update_00223580, 0x00195900u);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    c.r[v0].sd[0] = sx(0x00460000u);
    ld128(align16(reg(c, s0) + 352u), c.r[v1]);
    ld128(align16(reg(c, v0) + 23792u), c.r[v0]);
    li(c, a1, ld32(reg(c, a0) + 1280u));
    st128(align16(reg(c, a1) + 800u), c.r[v1]);
    li(c, a0, reg(c, a1) + 784u);
    st128(align16(reg(c, a1) + 816u), c.r[v0]);
    c.budget -= 10;
    st32(reg(c, a1) + 832u, 0u); CALL(fn::camera_rig_look_at_001597F0, 0x00195928u);
    c.r[v0].d[0] = ld8(reg(c, s0) + menu_seleccion_deslizante::animacion_color_1);
    c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    if (c.r[v0].d[0] != 0ull) {
        c.r[s1].d[0] = 0ull;
        c.budget -= 1;
    }
    c.f[0] = ld32(reg(c, s0) + 136u);
    c.f[1] = 0u;
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 6;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0019665C; } }
    c.f[0] = ld32(reg(c, s0) + 92u);
    c.budget -= 1;
L_0019595C:;
    c.f[2] = 0u;
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[2]));
    c.budget -= 5;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[1] = ld32(reg(c, s0) + 420u);
        c.r[v0].sd[0] = sx(f32(41.0f));
        c.f[0] = reg(c, v0);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
        c.budget -= 8;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(reg(c, s0) + 420u, c.f[1]);
            if (t) {
                c.f[0] = ld32(reg(c, s0) + 92u);
                c.r[v0].sd[0] = sx(0x3D4C0000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.05f
                c.f[1] = reg(c, v0);
                c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
                c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[1], c.f[20]);
                c.budget -= 9;
                st32(reg(c, s0) + 92u, c.f[0]);
                YIELD_AT(0x00195990u);
            }
        }
        c.f[1] = ld32(reg(c, s0) + 92u);
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 6;
        if (!(!(c.fcr31 & kFpuCondition))) {
            st32(reg(c, s0) + 92u, c.f[0]);
            c.r[v1].sd[0] = i16(ld16(reg(c, gp) - 32534u));
            c.r[v0].sd[0] = i16(ld16(reg(c, gp) - 32532u));
            c.r[a1].sd[0] = i16(ld16(reg(c, gp) - 32536u));
            c.r[a0].d[0] = ld16(reg(c, s0) + menu_seleccion_deslizante::indice_jugador);
            st16(sp0 + 754u, u16(reg(c, v1)));
            st16(sp0 + 756u, u16(reg(c, v0)));
            st16(sp0 + 752u, u16(reg(c, a1)));
            li(c, v1, reg(c, a0) << 1);
            li(c, v0, reg(c, v1) + sp0);
            c.r[v0].d[0] = ld16(reg(c, v0) + 752u);
            c.budget -= 13;
            { const bool t = c.r[v0].d[0] != 0ull; li(c, a2, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
                if (t) {
                    li(c, v0, ld32(reg(c, a2) + 1332u));
                    li(c, v1, reg(c, v1) + reg(c, a0));
                    li(c, v1, reg(c, v1) << 8);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, v0, ld32(reg(c, v0)));
                    c.budget -= 7;
                    li(c, a0, ld32(reg(c, v0) + 256u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x001966F8u);
                    c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
                    c.budget -= 3;
                    c.r[v0].d[0] = c.r[v0].d[0] < u64(1ll) ? 1ull : 0ull;
                    YIELD_AT(0x001959E0u);
                } else {
                    c.r[v0].d[0] = 1ull;
                    c.budget -= 1;
                }
            }
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                li(c, v1, ld32(reg(c, s0) + menu_seleccion_deslizante::capa_jugador_2));
                li(c, a1, ld32(reg(c, s0) + menu_seleccion_deslizante::capa_jugador_1));
                c.r[v0].d[0] = ld16(reg(c, s0) + menu_seleccion_deslizante::indice_jugador);
                li(c, t1, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
                if (c.r[v0].d[0] != 0) c.r[a1].d[0] = c.r[v1].d[0];
                c.r[t0].sd[0] = i16(ld16(reg(c, gp) - 32536u));
                c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[a3].sd[0] = i16(ld16(reg(c, gp) - 32534u));
                li(c, v1, reg(c, a0) << 1);
                c.r[a2].sd[0] = i16(ld16(reg(c, gp) - 32532u));
                li(c, v0, reg(c, v1) + sp0);
                st16(sp0 + 744u, u16(reg(c, t0)));
                st16(sp0 + 746u, u16(reg(c, a3)));
                st16(sp0 + 748u, u16(reg(c, a2)));
                c.r[v0].d[0] = ld16(reg(c, v0) + 744u);
                c.budget -= 17;
                if (c.r[v0].d[0] == 0ull) {
                    li(c, v0, reg(c, a0) << 2);
                    li(c, v0, reg(c, v0) + reg(c, t1));
                    li(c, a0, ld32(reg(c, v0) + 1352u));
                    li(c, t9, ld32(reg(c, a0) + 56u));
                    li(c, t9, ld32(reg(c, t9) + 136u));
                    c.budget -= 7;
                    c.r[a2].d[0] = c.r[a1].d[0]; VCALL(0x00195A48u);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; c.f[0] = ld32(reg(c, s0) + 92u);  if (t) { goto L_00195A74; } }
                }
                li(c, v0, ld32(reg(c, t1) + 1332u));
                li(c, v1, reg(c, v1) + reg(c, a0));
                li(c, v1, reg(c, v1) << 8);
                li(c, a0, reg(c, v0) + reg(c, v1));
                li(c, t9, ld32(reg(c, a0) + 12u));
                li(c, t9, ld32(reg(c, t9) + 28u));
                c.budget -= 8;
                VCALL(0x00195A70u);
            }
        }
        c.f[0] = ld32(reg(c, s0) + 92u);
        c.budget -= 1;
L_00195A74:;
        c.r[v1].sd[0] = sx(f32(1.0f));
        st32(sp0 + 368u, reg(c, v1));
        st32(sp0 + 372u, reg(c, v1));
        st32(sp0 + 376u, reg(c, v1));
        st32(sp0 + 380u, c.f[0]);
        ld128(align16(sp0 + 368u), c.r[v0]);
        st128(align16(reg(c, s0) + menu_seleccion_deslizante::color_alfa), c.r[v0]);
        c.f[0] = ld32(reg(c, s0) + 92u);
        st32(sp0 + 364u, c.f[0]);
        st32(sp0 + 352u, reg(c, v1));
        st32(sp0 + 356u, reg(c, v1));
        st32(sp0 + 360u, reg(c, v1));
        li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
        c.r[a1].d[0] = ld16(reg(c, s0) + menu_seleccion_deslizante::indice_jugador);
        c.budget -= 16;
        li(c, a2, sp0 + 352u); CALL(fn::menu_set_player_model_color_00198B20, 0x00195AB4u);
        c.r[s1].d[0] = 0ull;
        c.budget -= 1;
    }
    li(c, v1, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
    c.r[v0].sd[0] = sx(0x3D080000u);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::panel_activo));
    c.r[v0].d[0] = c.r[v0].d[0] | 34953ull;  // = 0.033333335f
    c.f[2] = reg(c, v0);
    c.f[0] = 0u;
    c.f[1] = ld32(reg(c, v1) + sprite_compuesto::color_alfa);
    li(c, v0, reg(c, a0) << 2);
    li(c, v0, reg(c, v0) + reg(c, s0));
    li(c, a0, reg(c, v1) + sprite_compuesto::color);
    li(c, s2, ld32(reg(c, v0) + 120u));
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 14;
    c.f[12] = fp::ee::msub(c.fcr31, c.facc, c.f[2], c.f[20]); CALL(fn::set_float_at_12_0015F010, 0x00195AF0u);
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
    c.f[12] = 0u;
    c.f[0] = ld32(reg(c, v0) + sprite_compuesto::color_alfa);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[12]));
    c.budget -= 6;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.budget -= 2;
        li(c, a0, reg(c, v0) + sprite_compuesto::color); CALL(fn::set_float_at_12_0015F010, 0x0019670Cu);
        c.budget -= 2;
        li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
        YIELD_AT(0x00195B10u);
    } else {
        c.r[s1].d[0] = 0ull;
        li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
        c.budget -= 2;
    }
    c.f[12] = ld32(reg(c, v0) + sprite_compuesto::color_alfa);
    c.budget -= 3;
    li(c, a0, reg(c, s2) + 192u); CALL(fn::set_float_at_12_0015F010, 0x00195B1Cu);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
    li(c, t9, ld32(reg(c, a0) + sprite_compuesto::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 5;
    VCALL(0x00195B30u);
    li(c, t9, ld32(reg(c, s2) + 8u));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s2].d[0]; VCALL(0x00195B40u);
    c.budget -= 2;
    { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_00196258; } }
    st8(reg(c, s0) + 424u, u8(0u));
    li(c, v0, 40u);
    st16(reg(c, s0), u16(reg(c, v0)));
    st32(reg(c, s0) + menu_seleccion_deslizante::paso_intercambio, 0u);
    c.budget -= 6;
    st8(reg(c, s0) + menu_seleccion_deslizante::estado_deslizamiento, u8(estado_deslizamiento::en_reposo));
    c.r[a0].d[0] = c.r[s0].d[0];
    c.budget -= 1;
    c.budget -= 2;
    CALL(fn::menu_update_player_model_rotation_and_color_00196930, 0x00196264u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 96u);
    ld128(align16(sp0 + 80u), c.r[s3]);
    c.f[25] = ld32(sp0 + 20u);
    ld128(align16(sp0 + 64u), c.r[s2]);
    c.f[24] = ld32(sp0 + 16u);
    ld128(align16(sp0 + 48u), c.r[s1]);
    c.f[23] = ld32(sp0 + 12u);
    ld128(align16(sp0 + 32u), c.r[s0]);
    c.f[22] = ld32(sp0 + 8u);
    c.f[21] = ld32(sp0 + 4u);
    c.f[20] = ld32(sp0);
    c.budget -= 13;
    RETURN_FRAME(768);
L_00195B60:;
    c.r[v0].sd[0] = sx(f32(100.0f));
    st32(reg(c, s0) + 192u, 0u);
    c.f[12] = reg(c, v0);
    li(c, v1, 2u);
    st32(reg(c, s0) + 196u, 0u);
    li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_1);
    c.r[v0].sd[0] = sx(f32(60.0f));
    st16(reg(c, s0) + menu_seleccion_deslizante::animacion_color_1_curva, u16(reg(c, v1)));
    c.f[14] = reg(c, v0);
    c.budget -= 11;
    c.f[13] = c.f[12]; CALL(fn::menu_point_2d_move_with_delta_001968F0, 0x00195B8Cu);
    c.r[v0].sd[0] = sx(f32(-50.0f));
    li(c, v1, 2u);
    st32(reg(c, s0) + 272u, reg(c, v0));
    c.f[12] = 0u;
    st32(reg(c, s0) + 276u, reg(c, v0));
    li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_2);
    c.r[v0].sd[0] = sx(f32(60.0f));
    st16(reg(c, s0) + menu_seleccion_deslizante::animacion_color_2_curva, u16(reg(c, v1)));
    c.f[14] = reg(c, v0);
    c.budget -= 11;
    c.f[13] = c.f[12]; CALL(fn::menu_point_2d_move_with_delta_001968F0, 0x00195BB8u);
    c.r[v0].d[0] = ld16(reg(c, s0));
    li(c, v0, reg(c, v0) + 1u);
    st16(reg(c, s0), u16(reg(c, v0)));
    c.budget -= 3;
L_00195BC4:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[12] = ld32(reg(c, v0) + 5904u);
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_1); CALL(fn::vector3_tween_update_00223580, 0x00195BD4u);
    c.f[2] = ld32(reg(c, s0) + 192u);
    c.r[v0].sd[0] = sx(f32(100.0f));
    c.f[1] = reg(c, v0);
    li(c, a1, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    c.f[3] = 0u;
    li(c, a0, sp0 + 336u);
    c.r[v0].sd[0] = sx(f32(8.0f));
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    ld128(align16(reg(c, a1) + 1312u), c.r[v0]);
    c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[0]);
    st128(align16(sp0 + 320u), c.r[v0]);
    c.budget -= 16;
    c.f[12] = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[1]); CALL(fn::menu_vector_scale_into_field_1296_0019D000, 0x00195C14u);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    ld128(align16(sp0 + 336u), c.r[v1]);
    ld128(align16(sp0 + 320u), c.r[v0]);
    li(c, a1, ld32(reg(c, a0) + 1276u));
    st128(align16(reg(c, a1) + 800u), c.r[v1]);
    li(c, a0, reg(c, a1) + 784u);
    st128(align16(reg(c, a1) + 816u), c.r[v0]);
    c.budget -= 9;
    st32(reg(c, a1) + 832u, 0u); CALL(fn::camera_rig_look_at_001597F0, 0x00195C38u);
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[12] = ld32(reg(c, v0) + 5904u);
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_2); CALL(fn::vector3_tween_update_00223580, 0x00195C48u);
    c.f[0] = ld32(reg(c, s0) + 272u);
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    st32(reg(c, v0) + 1328u, c.f[0]);
    c.r[v0].d[0] = ld8(reg(c, s0) + menu_seleccion_deslizante::animacion_color_2);
    c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 8;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00196258; } }
    li(c, v1, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    li(c, v0, 3u);
    st32(reg(c, v1) + 1328u, 0u);
    st32(reg(c, s0) + 416u, reg(c, v0));
    c.r[v0].d[0] = ld16(reg(c, s0));
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 8;
    st16(reg(c, s0), u16(reg(c, v0)));
    c.r[a0].d[0] = c.r[s0].d[0];
    c.budget -= 1;
    c.budget -= 2;
    CALL(fn::menu_update_player_model_rotation_and_color_00196930, 0x00196264u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 96u);
    ld128(align16(sp0 + 80u), c.r[s3]);
    c.f[25] = ld32(sp0 + 20u);
    ld128(align16(sp0 + 64u), c.r[s2]);
    c.f[24] = ld32(sp0 + 16u);
    ld128(align16(sp0 + 48u), c.r[s1]);
    c.f[23] = ld32(sp0 + 12u);
    ld128(align16(sp0 + 32u), c.r[s0]);
    c.f[22] = ld32(sp0 + 8u);
    c.f[21] = ld32(sp0 + 4u);
    c.f[20] = ld32(sp0);
    c.budget -= 13;
    RETURN_FRAME(768);
L_00195C88:;
    c.budget -= 2;
    li(c, a0, 400u); CALL(fn::operator_new_00100590, 0x00195C90u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, a0, reg(c, s1) + 16u);
            li(c, v0, reg(c, v0) - 11504u);
            c.budget -= 5;
            st32(reg(c, s1) + 388u, reg(c, v0)); CALL(fn::construct_zero_position_with_w_one_00148BC0, 0x00196728u);
            c.budget -= 2;
            li(c, a0, reg(c, s1) + 32u); CALL(fn::construct_zero_position_with_w_one_00148BC0, 0x00196730u);
            c.budget -= 2;
            li(c, a0, reg(c, s1) + 48u); CALL(fn::construct_zero_position_with_w_one_00148BC0, 0x00196738u);
            li(c, a0, reg(c, s1) + 64u);
            c.budget -= 3;
            li(c, a1, 1u); CALL(fn::sprite_quad_construct_with_vertex_block_0014AD90, 0x00196744u);
            c.budget -= 2;
            li(c, a0, reg(c, s1) + 368u); CALL(fn::menu_clear_four_words_return_self_001968C0, 0x0019674Cu);
            c.budget -= 2;
            st8(reg(c, s1) + 384u, u8(0u));
            YIELD_AT(0x00195C98u);
        }
    }
    st32(reg(c, s0) + menu_seleccion_deslizante::caja_ventana, reg(c, s1));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::caja_ventana)); CALL(fn::object_init_rect_from_global_00189070, 0x00195CA4u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x00195CACu);
    li(c, a1, ld32(reg(c, v0) + juego::camara_principal));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + camara::gestor_tareas);
        c.budget -= 1;
    }
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[12] = ld32(reg(c, v0) + 21712u);
    c.budget -= 4;
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::caja_ventana)); CALL(fn::object_reset_rows_update_float_diffs_b_00188E40, 0x00195CCCu);
    c.budget -= 2;
    li(c, a0, 832u); CALL(fn::operator_new_00100590, 0x00195CD4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (t) {
            li(c, a0, reg(c, s2) + 84u);
            li(c, v1, reg(c, s2) + 112u);
            st32(reg(c, s2) + 368u, reg(c, a0));
            li(c, v0, reg(c, s2) + 400u);
            st32(reg(c, s2), reg(c, v1));
            li(c, s1, 1u);
            c.budget -= 8;
            st32(reg(c, s2) + 4u, reg(c, v0)); CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x00196774u);
            li(c, a0, reg(c, s2) + 112u);
            c.budget -= 3;
            c.r[a1].d[0] = 0ull; CALL(fn::model_base_construct_with_fields_00151450, 0x00196780u);
            li(c, a0, reg(c, s2) + 400u);
            c.budget -= 3;
            c.r[a1].d[0] = c.r[s1].d[0]; CALL(fn::construct_00319160, 0x0019678Cu);
            c.r[v0].sd[0] = sx(0x004C0000u);
            c.r[t1].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22352u);
            c.r[t0].sd[0] = sx(0x004C0000u);
            st32(reg(c, s2) + 80u, reg(c, v0));
            c.r[a3].sd[0] = sx(0x004C0000u);
            li(c, a2, ld32(reg(c, s2)));
            li(c, t1, reg(c, t1) - 22280u);
            li(c, t0, reg(c, t0) - 22316u);
            li(c, a3, reg(c, a3) - 22208u);
            li(c, a1, reg(c, s2) + 84u);
            li(c, v1, reg(c, s2) + 112u);
            li(c, v0, reg(c, s2) + 400u);
            li(c, a0, reg(c, s2) + 16u);
            st32(reg(c, a2) + 276u, reg(c, t1));
            li(c, a2, ld32(reg(c, s2)));
            li(c, a2, ld32(reg(c, a2) + 256u));
            st32(reg(c, a2) + 16u, reg(c, t0));
            li(c, a2, ld32(reg(c, s2) + 4u));
            st32(reg(c, a2) + 144u, reg(c, a3));
            li(c, a2, ld32(reg(c, s2)));
            li(c, a2, ld32(reg(c, a2) + 256u));
            li(c, a1, reg(c, a1) - reg(c, a2));
            st32(reg(c, a2) + 20u, reg(c, a1));
            li(c, a1, ld32(reg(c, s2)));
            li(c, v1, reg(c, v1) - reg(c, a1));
            st32(reg(c, a1) + 280u, reg(c, v1));
            li(c, v1, ld32(reg(c, s2) + 4u));
            li(c, v0, reg(c, v0) - reg(c, v1));
            st32(reg(c, v1) + 416u, reg(c, v0));
            c.budget -= 32;
            st32(reg(c, s2) + 8u, 0u); CALL(fn::object_init_constants_00327F40, 0x0019680Cu);
            st16(reg(c, s2) + 72u, u16(0u));
            st16(reg(c, s2) + 74u, u16(0u));
            st8(reg(c, s2) + 76u, u8(0u));
            c.budget -= 5;
            st8(reg(c, s2) + 77u, u8(0u));
            YIELD_AT(0x00195CDCu);
        }
    }
    st32(reg(c, s0) + menu_seleccion_deslizante::sprite_fundido, reg(c, s2));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_fundido)); CALL(fn::sprite_fade_create_overlay_sprite_0015A900, 0x00195CE8u);
    li(c, s1, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_fundido));
    c.f[12] = ld32(reg(c, gp) - 32512u);
    li(c, v0, ld32(reg(c, s1) + 8u));
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 192u); CALL(fn::set_float_at_12_0015F010, 0x00195CFCu);
    li(c, a0, ld32(reg(c, s1) + 8u));
    li(c, t9, ld32(reg(c, a0) + 8u));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 5;
    VCALL(0x00195D10u);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_fundido));
    c.budget -= 3;
    li(c, a1, reg(c, gp) - 32508u); CALL(fn::sprite_fade_set_inset_screen_rect_0015A280, 0x00195D1Cu);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_fundido));
    li(c, t9, ld32(reg(c, a0) + 80u));
    li(c, t9, ld32(reg(c, t9) + 16u));
    c.budget -= 5;
    c.r[a1].d[0] = 0ull; VCALL(0x00195D30u);
    c.r[v0].sd[0] = sx(f32(100.0f));
    st32(reg(c, s0) + 192u, 0u);
    c.f[12] = reg(c, v0);
    li(c, v1, 1u);
    st32(reg(c, s0) + 196u, 0u);
    li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_1);
    c.r[v0].sd[0] = sx(f32(200.0f));
    st16(reg(c, s0) + menu_seleccion_deslizante::animacion_color_1_curva, u16(reg(c, v1)));
    c.f[14] = reg(c, v0);
    c.budget -= 11;
    c.f[13] = c.f[12]; CALL(fn::menu_point_2d_move_with_delta_001968F0, 0x00195D5Cu);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 304u, 0u);
    st32(sp0 + 316u, reg(c, v0));
    li(c, a0, sp0 + 304u);
    c.r[v0].sd[0] = sx(0x00460000u);
    st32(sp0 + 308u, 0u);
    ld128(align16(reg(c, v0) + 23744u), c.r[v0]);
    st32(sp0 + 312u, 0u);
    c.budget -= 10;
    st128(align16(sp0 + 304u), c.r[v0]); CALL(fn::get_float_at_0_00194890, 0x00195D84u);
    c.f[22] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 304u); CALL(fn::get_float_at_4_00194880, 0x00195D90u);
    c.f[21] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 304u); CALL(fn::get_float_at_8_00194870, 0x00195D9Cu);
    c.r[v0].sd[0] = sx(f32(61.0f));
    li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_3);
    c.f[15] = reg(c, v0);
    c.f[12] = c.f[22];
    c.f[13] = c.f[21];
    c.budget -= 7;
    c.f[14] = c.f[0]; CALL(fn::set_axes_00194720, 0x00195DB8u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 288u, 0u);
    st32(sp0 + 300u, reg(c, v0));
    li(c, a0, sp0 + 288u);
    c.r[v0].sd[0] = sx(0x00460000u);
    st32(sp0 + 292u, 0u);
    ld128(align16(reg(c, v0) + 23760u), c.r[v0]);
    st32(sp0 + 296u, 0u);
    c.budget -= 10;
    st128(align16(sp0 + 288u), c.r[v0]); CALL(fn::get_float_at_0_00194890, 0x00195DE0u);
    c.f[22] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 288u); CALL(fn::get_float_at_4_00194880, 0x00195DECu);
    c.f[21] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 288u); CALL(fn::get_float_at_8_00194870, 0x00195DF8u);
    c.r[v0].sd[0] = sx(f32(200.0f));
    li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_3);
    c.f[15] = reg(c, v0);
    c.f[12] = c.f[22];
    c.f[13] = c.f[21];
    c.budget -= 7;
    c.f[14] = c.f[0]; CALL(fn::set_axes_00194720, 0x00195E14u);
    li(c, v0, 1u);
    st16(reg(c, s0) + menu_seleccion_deslizante::animacion_color_3_curva, u16(reg(c, v0)));
    li(c, v1, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    li(c, v0, ld32(reg(c, v1) + 1276u));
    ld128(align16(reg(c, v0) + 800u), c.r[v0]);
    st128(align16(reg(c, v1) + 1296u), c.r[v0]);
    li(c, v1, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    li(c, v0, ld32(reg(c, v1) + 1276u));
    ld128(align16(reg(c, v0) + 816u), c.r[v0]);
    st128(align16(reg(c, v1) + 1312u), c.r[v0]);
    c.r[v0].d[0] = ld16(reg(c, s0));
    li(c, v0, reg(c, v0) + 1u);
    st16(reg(c, s0), u16(reg(c, v0)));
    c.budget -= 13;
L_00195E48:;
    c.r[v0].sd[0] = sx(0x3E990000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;  // = 0.3f
    c.f[12] = reg(c, v0);
    c.budget -= 5;
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::caja_ventana)); CALL(fn::screen_fade_update_00188AC0, 0x00195E5Cu);
    c.f[12] = c.f[20];
    c.budget -= 3;
    li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_1); CALL(fn::vector3_tween_update_00223580, 0x00195E68u);
    c.f[2] = ld32(reg(c, s0) + 192u);
    c.r[v1].sd[0] = sx(f32(100.0f));
    c.f[1] = reg(c, v1);
    c.r[v0].sd[0] = sx(f32(-0.75f));
    li(c, a1, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    c.f[0] = reg(c, v0);
    li(c, a0, sp0 + 240u);
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    ld128(align16(reg(c, a1) + 1312u), c.r[v0]);
    st128(align16(sp0 + 224u), c.r[v0]);
    c.budget -= 12;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]); CALL(fn::menu_vector_scale_into_field_1296_0019D000, 0x00195E98u);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    ld128(align16(sp0 + 240u), c.r[v1]);
    ld128(align16(sp0 + 224u), c.r[v0]);
    li(c, a1, ld32(reg(c, a0) + 1276u));
    st128(align16(reg(c, a1) + 800u), c.r[v1]);
    li(c, a0, reg(c, a1) + 784u);
    st128(align16(reg(c, a1) + 816u), c.r[v0]);
    c.budget -= 9;
    st32(reg(c, a1) + 832u, 0u); CALL(fn::camera_rig_look_at_001597F0, 0x00195EBCu);
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[12] = ld32(reg(c, v0) + 5904u);
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_deslizante::animacion_color_3); CALL(fn::vector3_tween_update_00223580, 0x00195ECCu);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    c.r[v0].sd[0] = sx(0x00460000u);
    ld128(align16(reg(c, s0) + 352u), c.r[v1]);
    ld128(align16(reg(c, v0) + 23792u), c.r[v0]);
    li(c, a1, ld32(reg(c, a0) + 1280u));
    st128(align16(reg(c, a1) + 800u), c.r[v1]);
    li(c, a0, reg(c, a1) + 784u);
    st128(align16(reg(c, a1) + 816u), c.r[v0]);
    c.budget -= 10;
    st32(reg(c, a1) + 832u, 0u); CALL(fn::camera_rig_look_at_001597F0, 0x00195EF4u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0];
    c.budget -= 1;
    c.budget -= 2;
    CALL(fn::menu_update_player_model_rotation_and_color_00196930, 0x00196264u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 96u);
    ld128(align16(sp0 + 80u), c.r[s3]);
    c.f[25] = ld32(sp0 + 20u);
    ld128(align16(sp0 + 64u), c.r[s2]);
    c.f[24] = ld32(sp0 + 16u);
    ld128(align16(sp0 + 48u), c.r[s1]);
    c.f[23] = ld32(sp0 + 12u);
    ld128(align16(sp0 + 32u), c.r[s0]);
    c.f[22] = ld32(sp0 + 8u);
    c.f[21] = ld32(sp0 + 4u);
    c.f[20] = ld32(sp0);
    c.budget -= 13;
    RETURN_FRAME(768);
L_00195EFC:;
    st8(reg(c, s0) + 424u, u8(0u));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::capas_sprites)); CALL(fn::store_two_through_first_word_003AE680, 0x00195F08u);
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, v0) + sprite_compuesto::puntero_base_virtual)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x00195F14u);
    li(c, v1, 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
        li(c, t9, ld32(reg(c, a0) + sprite_compuesto::tabla_virtual));
        li(c, t9, ld32(reg(c, t9) + 44u));
        c.budget -= 5;
        VCALL(0x00196834u);
        c.budget -= 2;
        c.r[v1].sd[0] = i16(ld16(reg(c, gp) - 32534u));
        YIELD_AT(0x00195F24u);
    } else {
        c.r[v1].sd[0] = i16(ld16(reg(c, gp) - 32534u));
        c.budget -= 1;
    }
    c.r[v0].sd[0] = i16(ld16(reg(c, gp) - 32532u));
    c.r[a1].sd[0] = i16(ld16(reg(c, gp) - 32536u));
    c.r[a0].d[0] = ld16(reg(c, s0) + menu_seleccion_deslizante::indice_jugador);
    st16(sp0 + 738u, u16(reg(c, v1)));
    st16(sp0 + 740u, u16(reg(c, v0)));
    st16(sp0 + 736u, u16(reg(c, a1)));
    li(c, v1, reg(c, a0) << 1);
    li(c, v0, reg(c, v1) + sp0);
    c.r[v0].d[0] = ld16(reg(c, v0) + 736u);
    c.budget -= 11;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, a2, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
        if (t) {
            li(c, v0, ld32(reg(c, a2) + 1332u));
            li(c, v1, reg(c, v1) + reg(c, a0));
            li(c, v1, reg(c, v1) << 8);
            li(c, v0, reg(c, v0) + reg(c, v1));
            li(c, v0, ld32(reg(c, v0)));
            c.budget -= 7;
            li(c, a0, ld32(reg(c, v0) + 256u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x00196858u);
            c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
            c.budget -= 3;
            c.r[v0].d[0] = c.r[v0].d[0] < u64(1ll) ? 1ull : 0ull;
            YIELD_AT(0x00195F54u);
        } else {
            c.r[v0].d[0] = 1ull;
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, ld32(reg(c, s0) + menu_seleccion_deslizante::capa_jugador_2));
        li(c, a1, ld32(reg(c, s0) + menu_seleccion_deslizante::capa_jugador_1));
        c.r[v0].d[0] = ld16(reg(c, s0) + menu_seleccion_deslizante::indice_jugador);
        li(c, t1, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
        if (c.r[v0].d[0] != 0) c.r[a1].d[0] = c.r[v1].d[0];
        c.r[t0].sd[0] = i16(ld16(reg(c, gp) - 32536u));
        c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[a3].sd[0] = i16(ld16(reg(c, gp) - 32534u));
        li(c, v1, reg(c, a0) << 1);
        c.r[a2].sd[0] = i16(ld16(reg(c, gp) - 32532u));
        li(c, v0, reg(c, v1) + sp0);
        st16(sp0 + 728u, u16(reg(c, t0)));
        st16(sp0 + 730u, u16(reg(c, a3)));
        st16(sp0 + 732u, u16(reg(c, a2)));
        c.r[v0].d[0] = ld16(reg(c, v0) + 728u);
        c.budget -= 17;
        if (c.r[v0].d[0] == 0ull) {
            li(c, v0, reg(c, a0) << 2);
            li(c, v0, reg(c, v0) + reg(c, t1));
            li(c, a0, ld32(reg(c, v0) + 1352u));
            li(c, t9, ld32(reg(c, a0) + 56u));
            li(c, t9, ld32(reg(c, t9) + 136u));
            c.budget -= 7;
            c.r[a2].d[0] = c.r[a1].d[0]; VCALL(0x00195FBCu);
            c.budget -= 2;
            { const bool t = 0ull == 0ull; li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));  if (t) { goto L_00195FE8; } }
        }
        li(c, v0, ld32(reg(c, t1) + 1332u));
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, reg(c, v1) << 8);
        li(c, a0, reg(c, v0) + reg(c, v1));
        li(c, t9, ld32(reg(c, a0) + 12u));
        li(c, t9, ld32(reg(c, t9) + 28u));
        c.budget -= 8;
        VCALL(0x00195FE4u);
    }
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
    c.budget -= 1;
L_00195FE8:;
    c.budget -= 2;
    li(c, a0, ld32(reg(c, v0) + sprite_compuesto::puntero_base_virtual)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x00195FF0u);
    li(c, v1, 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
        li(c, t9, ld32(reg(c, a0) + sprite_compuesto::tabla_virtual));
        li(c, t9, ld32(reg(c, t9) + 44u));
        c.budget -= 5;
        VCALL(0x00196010u);
    }
    c.r[s2].d[0] = 0ull;
    c.r[s1].d[0] = c.r[s0].d[0];
    c.budget -= 2;
    { bool again;
    do {
        li(c, v0, ld32(reg(c, s1) + 120u));
        c.budget -= 3;
        li(c, a0, ld32(reg(c, v0) + 12u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x00196024u);
        li(c, v1, 1u);
        c.budget -= 3;
        if (c.r[v0].d[0] == c.r[v1].d[0]) {
            li(c, a0, ld32(reg(c, s1) + 120u));
            li(c, t9, ld32(reg(c, a0) + 8u));
            li(c, t9, ld32(reg(c, t9) + 44u));
            c.budget -= 5;
            VCALL(0x00196878u);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x00196030u); goto L_00196030; } }
        }
L_00196030:;
        li(c, s2, reg(c, s2) + 1u);
        c.r[v0].d[0] = c.r[s2].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);
        if (again) { YIELD_AT(0x00196018u); }
    } while (again); }
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_fundido));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, ld32(reg(c, v0)));
        c.budget -= 3;
        li(c, a0, ld32(reg(c, v0) + 256u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x00196058u);
        li(c, v1, 1u);
        c.budget -= 3;
        if (c.r[v0].d[0] == c.r[v1].d[0]) {
            li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_fundido));
            li(c, t9, ld32(reg(c, a0) + 80u));
            li(c, t9, ld32(reg(c, t9) + 20u));
            c.budget -= 5;
            c.r[a1].d[0] = 0ull; VCALL(0x00196078u);
        }
    }
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::caja_ventana));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32(reg(c, a0) + 388u));
        li(c, t9, ld32(reg(c, t9) + 12u));
        c.budget -= 4;
        VCALL(0x00196094u);
    }
    c.r[v0].d[0] = ld16(reg(c, s0));
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 4;
    st16(reg(c, s0), u16(reg(c, v0)));
    c.r[a0].d[0] = c.r[s0].d[0];
    c.budget -= 1;
    c.budget -= 2;
    CALL(fn::menu_update_player_model_rotation_and_color_00196930, 0x00196264u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 96u);
    ld128(align16(sp0 + 80u), c.r[s3]);
    c.f[25] = ld32(sp0 + 20u);
    ld128(align16(sp0 + 64u), c.r[s2]);
    c.f[24] = ld32(sp0 + 16u);
    ld128(align16(sp0 + 48u), c.r[s1]);
    c.f[23] = ld32(sp0 + 12u);
    ld128(align16(sp0 + 32u), c.r[s0]);
    c.f[22] = ld32(sp0 + 8u);
    c.f[21] = ld32(sp0 + 4u);
    c.f[20] = ld32(sp0);
    c.budget -= 13;
    RETURN_FRAME(768);
L_001960A4:;
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::capas_sprites)); CALL(fn::first_target_word_48_is_four_003AE660, 0x001960ACu);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
        li(c, a0, ld32(reg(c, v0) + sprite_compuesto::puntero_base_virtual));
        li(c, t9, ld32(reg(c, a0) + 16u));
        li(c, t9, ld32(reg(c, t9) + 24u));
        c.budget -= 6;
        VCALL(0x001960CCu);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v1].sd[0] = i16(ld16(reg(c, gp) - 32534u));
            c.r[v0].sd[0] = i16(ld16(reg(c, gp) - 32532u));
            c.r[a1].sd[0] = i16(ld16(reg(c, gp) - 32536u));
            c.r[a0].d[0] = ld16(reg(c, s0) + menu_seleccion_deslizante::indice_jugador);
            st16(sp0 + 722u, u16(reg(c, v1)));
            st16(sp0 + 724u, u16(reg(c, v0)));
            st16(sp0 + 720u, u16(reg(c, a1)));
            li(c, v1, reg(c, a0) << 1);
            li(c, v0, reg(c, v1) + sp0);
            c.r[v0].d[0] = ld16(reg(c, v0) + 720u);
            c.budget -= 12;
            { const bool t = c.r[v0].d[0] != 0ull; li(c, a2, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
                if (!t) {
                    li(c, v0, reg(c, a0) << 2);
                    li(c, v0, reg(c, v0) + reg(c, a2));
                    li(c, a0, ld32(reg(c, v0) + 1352u));
                    li(c, t9, ld32(reg(c, a0) + 56u));
                    li(c, t9, ld32(reg(c, t9) + 124u));
                    c.budget -= 7;
                    VCALL(0x00196120u);
                    c.budget -= 2;
                    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                } else {
                    li(c, v0, ld32(reg(c, a2) + 1332u));
                    li(c, v1, reg(c, v1) + reg(c, a0));
                    li(c, v1, reg(c, v1) << 8);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, a0, ld32(reg(c, v0)));
                    li(c, t9, ld32(reg(c, a0) + 276u));
                    li(c, t9, ld32(reg(c, t9) + 28u));
                    c.budget -= 9;
                    VCALL(0x0019614Cu);
                    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                    c.budget -= 1;
                }
            }
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_1));
                li(c, a0, ld32(reg(c, v0) + sprite_compuesto::puntero_base_virtual));
                li(c, t9, ld32(reg(c, a0) + 16u));
                li(c, t9, ld32(reg(c, t9) + 24u));
                c.budget -= 6;
                VCALL(0x00196170u);
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[s3].d[0] = 1ull;
                    c.r[s2].d[0] = 0ull;
                    c.r[s1].d[0] = c.r[s0].d[0];
                    c.budget -= 3;
                    for (;;) {
                        li(c, v0, ld32(reg(c, s1) + 120u));
                        li(c, a0, ld32(reg(c, v0) + 12u));
                        li(c, t9, ld32(reg(c, a0) + 16u));
                        li(c, t9, ld32(reg(c, t9) + 24u));
                        c.budget -= 6;
                        VCALL(0x0019619Cu);
                        c.budget -= 2;
                        if (c.r[v0].d[0] == 0ull) {
                            c.budget -= 2;
                            c.r[s3].d[0] = 0ull;
                        } else {
                            li(c, s2, reg(c, s2) + 1u);
                            c.r[v0].d[0] = c.r[s2].sd[0] < 2ll ? 1ull : 0ull;
                            c.budget -= 4;
                            { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u); if (t) { YIELD_AT(0x00196184u); continue; } }
                            c.budget -= 1;
                        }
                        break;
                    }
                    c.budget -= 2;
                    if (c.r[s3].d[0] != 0ull) {
                        li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_fundido));
                        c.budget -= 3;
                        if (c.r[v0].d[0] != 0ull) {
                            li(c, a0, ld32(reg(c, v0)));
                            li(c, t9, ld32(reg(c, a0) + 276u));
                            li(c, t9, ld32(reg(c, t9) + 28u));
                            c.budget -= 5;
                            VCALL(0x001961E8u);
                            c.budget -= 2;
                            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00196258; } }
                        }
                        li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::caja_ventana));
                        c.budget -= 3;
                        if (c.r[v0].d[0] != 0ull) {
                            li(c, a0, ld32(reg(c, v0) + 76u));
                            li(c, t9, ld32(reg(c, a0) + 16u));
                            li(c, t9, ld32(reg(c, t9) + 24u));
                            c.budget -= 5;
                            VCALL(0x00196210u);
                            c.budget -= 2;
                            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00196258; } }
                        }
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::menu_remove_three_nodes_from_flagged_layers_00196D20, 0x00196220u);
                        li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
                        li(c, v0, ld32(reg(c, v0) + 1280u));
                        li(c, a0, ld32(reg(c, v0) + 560u));
                        c.budget -= 5;
                        li(c, a1, ld32(reg(c, s0) + menu_seleccion_deslizante::capa_jugador_2)); CALL(fn::pointer_array_find_and_remove_00321AA0, 0x00196234u);
                        li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
                        li(c, v0, ld32(reg(c, v0) + 1276u));
                        li(c, a0, ld32(reg(c, v0) + 560u));
                        c.budget -= 5;
                        li(c, a1, ld32(reg(c, s0) + menu_seleccion_deslizante::capa_jugador_1)); CALL(fn::pointer_array_find_and_remove_00321AA0, 0x00196248u);
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::release_all_00198470, 0x00196250u);
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::call_136980_if_set_then_136cf0_00136940, 0x00196258u);
                    }
                }
            }
        }
    }
L_00196258:;
    c.r[a0].d[0] = c.r[s0].d[0];
    c.budget -= 1;
    c.budget -= 2;
    CALL(fn::menu_update_player_model_rotation_and_color_00196930, 0x00196264u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 96u);
    ld128(align16(sp0 + 80u), c.r[s3]);
    c.f[25] = ld32(sp0 + 20u);
    ld128(align16(sp0 + 64u), c.r[s2]);
    c.f[24] = ld32(sp0 + 16u);
    ld128(align16(sp0 + 48u), c.r[s1]);
    c.f[23] = ld32(sp0 + 12u);
    ld128(align16(sp0 + 32u), c.r[s0]);
    c.f[22] = ld32(sp0 + 8u);
    c.f[21] = ld32(sp0 + 4u);
    c.f[20] = ld32(sp0);
    c.budget -= 13;
    RETURN_FRAME(768);
L_00196494:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.r[v1].sd[0] = sx(0x3D4C0000u);
    c.f[1] = ld32(reg(c, v0) + 5904u);
    c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;  // = 0.05f
    c.f[0] = 0u;
    c.f[2] = reg(c, v1);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[4]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[3]));
    c.budget -= 11;
    { const bool t = !(c.fcr31 & kFpuCondition); st32(reg(c, s0) + 92u, c.f[0]);
        if (t) {
            c.budget -= 2;
            st32(reg(c, s0) + 92u, c.f[3]);
            YIELD_AT(0x001964C0u);
        }
    }
    c.f[0] = ld32(reg(c, s0) + 92u);
    c.r[v1].sd[0] = sx(f32(1.0f));
    st32(sp0 + 480u, reg(c, v1));
    st32(sp0 + 484u, reg(c, v1));
    st32(sp0 + 488u, reg(c, v1));
    st32(sp0 + 492u, c.f[0]);
    ld128(align16(sp0 + 480u), c.r[v0]);
    st128(align16(reg(c, s0) + menu_seleccion_deslizante::color_alfa), c.r[v0]);
    c.f[0] = ld32(reg(c, s0) + 92u);
    st32(sp0 + 476u, c.f[0]);
    st32(sp0 + 464u, reg(c, v1));
    st32(sp0 + 468u, reg(c, v1));
    st32(sp0 + 472u, reg(c, v1));
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    c.r[a1].d[0] = ld16(reg(c, s0) + menu_seleccion_deslizante::indice_jugador);
    c.budget -= 17;
    li(c, a2, sp0 + 464u); CALL(fn::menu_set_player_model_color_00198B20, 0x00196504u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[s2].d[0] = 0ull;  if (t) { YIELD_AT(0x00195490u); goto L_00195490; } }
L_00196514:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.r[v1].sd[0] = sx(0x3D080000u);
    c.f[1] = ld32(reg(c, v0) + 5904u);
    c.r[v1].d[0] = c.r[v1].d[0] | 34953ull;  // = 0.033333335f
    c.f[0] = 0u;
    c.f[2] = reg(c, v1);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[4]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[3]));
    c.budget -= 11;
    { const bool t = !(c.fcr31 & kFpuCondition); st32(reg(c, s0) + 136u, c.f[0]);
        if (t) {
            c.budget -= 2;
            st32(reg(c, s0) + 136u, c.f[3]);
            YIELD_AT(0x00196540u);
        }
    }
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
    c.f[12] = ld32(reg(c, s0) + 136u);
    c.r[s2].d[0] = 0ull;
    c.budget -= 5;
    li(c, a0, reg(c, v0) + sprite_compuesto::color); CALL(fn::set_float_at_12_0015F010, 0x00196554u);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
    li(c, t9, ld32(reg(c, a0) + sprite_compuesto::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 5;
    VCALL(0x00196568u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].sd[0] = sx(0x3D080000u);  if (t) { YIELD_AT(0x001954D8u); goto L_001954D8; } }
L_00196590:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull;  if (t) { YIELD_AT(0x00195700u); goto L_00195700; } }
L_001965E8:;
    c.r[a2].sd[0] = sx(0x003E0000u);
    li(c, a1, sp0 + 144u);
    li(c, a2, reg(c, a2) - 496u);
    li(c, a0, 8u);
    c.budget -= 4;
    { bool again;
    do {
        c.r[v1].sd[0] = i16(ld16(reg(c, a2)));
        li(c, a0, reg(c, a0) - 1u);
        c.r[v0].sd[0] = i16(ld16(reg(c, a2) + 2u));
        st16(reg(c, a1), u16(reg(c, v1)));
        st16(reg(c, a1) + 2u, u16(reg(c, v0)));
        li(c, a2, reg(c, a2) + 4u);
        c.budget -= 8;
        again = c.r[a0].sd[0] > 0; li(c, a1, reg(c, a1) + 4u);
        if (again) { YIELD_AT(0x001965F8u); }
    } while (again); }
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
    li(c, a0, ld32(reg(c, v0) + 1268u));
    c.budget -= 4;
    if (c.r[a0].d[0] != 0ull) {
        c.r[a1].d[0] = ld16(sp0 + 160u);
        li(c, a2, 127u);
        c.budget -= 4;
        li(c, a3, 64u); CALL(fn::sound_bank_play_001CC8C0, 0x00196638u);
    }
    li(c, v0, 2u);
    c.r[a0].d[0] = c.r[s0].d[0];
    st32(reg(c, s0) + 416u, reg(c, v0));
    c.r[a1].d[0] = 0ull;
    c.budget -= 6;
    c.r[a2].d[0] = 0ull; CALL(fn::apply_layers_00196C10, 0x00196650u);
    li(c, v0, 100u);
    c.budget -= 3;
    st16(reg(c, s0), u16(reg(c, v0)));
    YIELD_AT(0x00196258u);
    c.r[a0].d[0] = c.r[s0].d[0];
    c.budget -= 1;
    c.budget -= 2;
    CALL(fn::menu_update_player_model_rotation_and_color_00196930, 0x00196264u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 96u);
    ld128(align16(sp0 + 80u), c.r[s3]);
    c.f[25] = ld32(sp0 + 20u);
    ld128(align16(sp0 + 64u), c.r[s2]);
    c.f[24] = ld32(sp0 + 16u);
    ld128(align16(sp0 + 48u), c.r[s1]);
    c.f[23] = ld32(sp0 + 12u);
    ld128(align16(sp0 + 32u), c.r[s0]);
    c.f[22] = ld32(sp0 + 8u);
    c.f[21] = ld32(sp0 + 4u);
    c.f[20] = ld32(sp0);
    c.budget -= 13;
    RETURN_FRAME(768);
L_0019665C:;
    c.r[v0].sd[0] = sx(0x3D080000u);
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    c.r[v0].d[0] = c.r[v0].d[0] | 34953ull;  // = 0.033333335f
    c.f[0] = reg(c, v0);
    c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[0], c.f[20]);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 9;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(reg(c, s0) + 136u, c.f[0]);
        if (t) {
            c.budget -= 2;
            st32(reg(c, s0) + 136u, c.f[1]);
            YIELD_AT(0x00196680u);
        }
    }
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
    c.f[12] = ld32(reg(c, s0) + 136u);
    c.r[s1].d[0] = 0ull;
    c.budget -= 5;
    li(c, a0, reg(c, v0) + sprite_compuesto::color); CALL(fn::set_float_at_12_0015F010, 0x00196694u);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::sprite_compuesto_2));
    li(c, t9, ld32(reg(c, a0) + sprite_compuesto::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 5;
    VCALL(0x001966A8u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.f[0] = ld32(reg(c, s0) + 92u);  if (t) { YIELD_AT(0x0019595Cu); goto L_0019595C; } }
}

// FUN_00196930: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11D2A0, 198BD0; 7 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_update_player_model_rotation_and_color_00196930(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
    st64(sp0 + 32u, c.r[ra].d[0]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0, c.f[20]);
    c.r[v1].d[0] = ld8(reg(c, a0) + 424u);
    c.budget -= 7;
    { const bool t = c.r[v1].d[0] == 0ull; c.r[s0].d[0] = c.r[a0].d[0];
        if (!t) {
            c.r[v0].sd[0] = sx(0x00510000u);
            li(c, t9, ld32(reg(c, s0) + menu_seleccion_deslizante::tabla_virtual_angulo_1));
            c.f[0] = ld32(reg(c, v0) + 5904u);
            c.r[v1].sd[0] = sx(0x3BA30000u);
            c.r[v1].d[0] = c.r[v1].d[0] | 55050ull;  // = 0.005f
            li(c, a0, reg(c, s0) + menu_seleccion_deslizante::objeto_angulo_1);
            c.f[1] = reg(c, v1);
            li(c, t9, ld32(reg(c, t9) + 8u));
            c.budget -= 10;
            c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); VCALL(0x00196974u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
            c.f[12] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
            c.f[1] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
            c.budget -= 8;
            if (!(c.fcr31 & kFpuCondition)) {
                c.r[v0].sd[0] = sx(0x40C90000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
                c.f[13] = reg(c, v0);
                c.budget -= 5;
                c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x00196B14u);
                c.r[v0].sd[0] = sx(0x40490000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
                c.f[1] = reg(c, v0);
                c.budget -= 5;
                c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                YIELD_AT(0x001969B0u);
            } else {
                c.r[v0].sd[0] = sx(0xC0490000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
                c.f[0] = reg(c, v0);
                fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
                c.budget -= 7;
                if ((c.fcr31 & kFpuCondition) != 0) {
                    c.r[v0].sd[0] = sx(0x40C90000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
                    c.f[13] = reg(c, v0);
                    c.budget -= 5;
                    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x00196B3Cu);
                    c.r[v0].sd[0] = sx(0x40490000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
                    c.f[1] = reg(c, v0);
                    c.budget -= 5;
                    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                    YIELD_AT(0x001969B0u);
                }
            }
            li(c, t9, ld32(reg(c, s0) + menu_seleccion_deslizante::tabla_virtual_angulo_1));
            li(c, t9, ld32(reg(c, t9) + 12u));
            c.budget -= 4;
            li(c, a0, reg(c, s0) + menu_seleccion_deslizante::objeto_angulo_1); VCALL(0x001969C0u);
            c.r[v0].sd[0] = sx(0x00510000u);
            li(c, t9, ld32(reg(c, s0) + menu_seleccion_deslizante::tabla_virtual_angulo_2));
            c.f[0] = ld32(reg(c, v0) + 5904u);
            c.r[v1].sd[0] = sx(0x3B230000u);
            c.r[v1].d[0] = c.r[v1].d[0] | 55050ull;  // = 0.0025f
            li(c, a0, reg(c, s0) + menu_seleccion_deslizante::objeto_angulo_2);
            c.f[1] = reg(c, v1);
            li(c, t9, ld32(reg(c, t9) + 8u));
            c.budget -= 10;
            c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); VCALL(0x001969E8u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
            c.f[12] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
            c.f[1] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
            c.budget -= 8;
            if (!(c.fcr31 & kFpuCondition)) {
                c.r[v0].sd[0] = sx(0x40C90000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
                c.f[13] = reg(c, v0);
                c.budget -= 5;
                c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x00196B64u);
                c.r[v0].sd[0] = sx(0x40490000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
                c.f[1] = reg(c, v0);
                c.budget -= 5;
                c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                YIELD_AT(0x00196A24u);
            } else {
                c.r[v0].sd[0] = sx(0xC0490000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
                c.f[0] = reg(c, v0);
                fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
                c.budget -= 7;
                if ((c.fcr31 & kFpuCondition) != 0) {
                    c.r[v0].sd[0] = sx(0x40C90000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
                    c.f[13] = reg(c, v0);
                    c.budget -= 5;
                    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x00196B8Cu);
                    c.r[v0].sd[0] = sx(0x40490000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
                    c.f[1] = reg(c, v0);
                    c.budget -= 5;
                    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                    YIELD_AT(0x00196A24u);
                }
            }
            li(c, t9, ld32(reg(c, s0) + menu_seleccion_deslizante::tabla_virtual_angulo_2));
            li(c, t9, ld32(reg(c, t9) + 12u));
            c.budget -= 4;
            li(c, a0, reg(c, s0) + menu_seleccion_deslizante::objeto_angulo_2); VCALL(0x00196A34u);
            c.r[v1].d[0] = ld16(reg(c, s0) + menu_seleccion_deslizante::indice_jugador);
            c.f[0] = 0u;
            li(c, v0, 1u);
            c.budget -= 5;
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                li(c, t9, ld32(reg(c, s0) + menu_seleccion_deslizante::tabla_virtual_angulo_1));
                li(c, t9, ld32(reg(c, t9) + 8u));
                c.budget -= 4;
                li(c, a0, reg(c, s0) + menu_seleccion_deslizante::objeto_angulo_1); VCALL(0x00196BB0u);
                c.budget -= 2;
                c.r[v1].d[0] = ld16(reg(c, s0) + menu_seleccion_deslizante::indice_jugador);
                YIELD_AT(0x00196A4Cu);
            } else {
                c.r[v1].d[0] = ld16(reg(c, s0) + menu_seleccion_deslizante::indice_jugador);
                c.budget -= 1;
            }
            li(c, v0, 2u);
            c.budget -= 3;
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                li(c, t9, ld32(reg(c, s0) + menu_seleccion_deslizante::tabla_virtual_angulo_2));
                li(c, t9, ld32(reg(c, t9) + 8u));
                c.budget -= 4;
                li(c, a0, reg(c, s0) + menu_seleccion_deslizante::objeto_angulo_2); VCALL(0x00196A68u);
            }
            c.r[v0].sd[0] = sx(f32(1.0f));
            st32(sp0 + 80u, 0u);
            st32(sp0 + 84u, 0u);
            c.f[12] = c.f[0];
            st32(sp0 + 92u, reg(c, v0));
            st32(sp0 + 88u, 0u);
            ld128(align16(reg(c, s0) + menu_seleccion_deslizante::posicion_elemento), c.r[v0]);
            st128(align16(sp0 + 80u), c.r[v0]);
            li(c, a0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
            c.r[a1].d[0] = ld16(reg(c, s0) + menu_seleccion_deslizante::indice_jugador);
            c.budget -= 12;
            li(c, a2, sp0 + 80u); CALL(fn::menu_node_build_rotation_from_angles_00198BD0, 0x00196A98u);
            c.r[v1].sd[0] = sx(f32(1.0f));
            c.r[a1].d[0] = ld16(reg(c, s0) + menu_seleccion_deslizante::indice_jugador);
            c.f[0] = reg(c, v1);
            c.r[a3].sd[0] = i16(ld16(reg(c, gp) - 32534u));
            c.r[a2].sd[0] = i16(ld16(reg(c, gp) - 32532u));
            c.f[1] = 0u;
            c.r[v1].sd[0] = i16(ld16(reg(c, gp) - 32536u));
            ld128(align16(reg(c, s0) + menu_seleccion_deslizante::color_alfa), c.r[t1]);
            li(c, t0, ld32(reg(c, s0) + menu_seleccion_deslizante::contexto_menu));
            li(c, a0, reg(c, a1) << 1);
            st16(sp0 + 106u, u16(reg(c, a3)));
            st16(sp0 + 108u, u16(reg(c, a2)));
            st16(sp0 + 104u, u16(reg(c, v1)));
            li(c, v1, reg(c, a0) + sp0);
            c.r[v1].d[0] = ld16(reg(c, v1) + 104u);
            c.budget -= 17;
            { const bool t = c.r[v1].d[0] == 0ull; st128(align16(sp0 + 64u), c.r[t1]);
                if (t) {
                    li(c, v0, reg(c, a1) << 2);
                    st32(sp0 + 60u, c.f[0]);
                    li(c, v0, reg(c, v0) + reg(c, t0));
                    st32(sp0 + 48u, c.f[1]);
                    st32(sp0 + 52u, c.f[1]);
                    st32(sp0 + 56u, c.f[1]);
                    st128(align16(sp0 + 48u), c.r[t1]);
                    li(c, a0, ld32(reg(c, v0) + 1352u));
                    li(c, t9, ld32(reg(c, a0) + 56u));
                    li(c, t9, ld32(reg(c, t9) + 148u));
                    c.budget -= 12;
                    li(c, a1, sp0 + 48u); VCALL(0x00196BE8u);
                    c.budget -= 2;
                    YIELD_AT(0x00196AF8u);
                } else {
                    li(c, v1, ld32(reg(c, t0) + 1332u));
                    li(c, a0, reg(c, a0) + reg(c, a1));
                    li(c, a0, reg(c, a0) << 8);
                    ld128(align16(sp0 + 64u), c.r[a1]);
                    li(c, v1, reg(c, v1) + reg(c, a0));
                    li(c, v1, ld32(reg(c, v1) + 4u));
                    st128(align16(reg(c, v1) + 224u), c.r[a1]);
                    c.budget -= 7;
                }
            }
            c.budget -= 2;
            c.r[ra].d[0] = ld64(sp0 + 32u);
        } else {
            c.r[ra].d[0] = ld64(sp0 + 32u);
            c.budget -= 1;
        }
    }
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 4;
    RETURN_FRAME(112);
}

// FUN_00196F90: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137D00, 137DB0, 3239D0, 323F00. Evidencia: traduccion. Confianza: baja.
bool menu_vector_rotate_normalized_by_angle_00196F90(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 256u); sp0 = reg(c, sp);
    st64(sp0 + 16u, c.r[ra].d[0]);
    st128(align16(sp0), c.r[s0]);
    st32(sp0 + 44u, c.f[12]);
    c.r[s0].d[0] = c.r[a0].d[0];
    li(c, v0, ld32(reg(c, a1) + menu_seleccion_deslizante::contexto_menu));
    li(c, a0, sp0 + 240u);
    st32(sp0 + 208u, 0u);
    st32(sp0 + 212u, 0u);
    st32(sp0 + 216u, 0u);
    st32(sp0 + 224u, 0u);
    st32(sp0 + 228u, 0u);
    ld128(align16(reg(c, v0) + 1312u), c.r[v1]);
    c.r[a1].sd[0] = sx(f32(1.0f));
    st32(sp0 + 220u, reg(c, a1));
    st32(sp0 + 232u, 0u);
    st32(sp0 + 236u, reg(c, a1));
    ld128(align16(reg(c, v0) + 1296u), c.r[v0]);
    st128(align16(sp0 + 208u), c.r[v1]);
    c.f[4] = ld32(sp0 + 208u);
    c.f[2] = ld32(sp0 + 212u);
    c.f[0] = ld32(sp0 + 216u);
    st128(align16(sp0 + 224u), c.r[v0]);
    c.f[5] = ld32(sp0 + 224u);
    st32(sp0 + 252u, reg(c, a1));
    c.f[3] = ld32(sp0 + 228u);
    c.f[1] = ld32(sp0 + 232u);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 240u, c.f[4]);
    st32(sp0 + 244u, c.f[2]);
    c.budget -= 34;
    st32(sp0 + 248u, c.f[0]); CALL(fn::vec3_normalize_00323F00, 0x00197018u);
    c.budget -= 2;
    li(c, a0, sp0 + 48u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00197020u);
    li(c, a0, sp0 + 48u);
    c.budget -= 3;
    li(c, a1, sp0 + 44u); CALL(fn::mat4_pre_rotate_a_00137D00, 0x0019702Cu);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 112u); CALL(fn::mat4_copy_00137CA0, 0x00197038u);
    li(c, a0, sp0 + 176u);
    li(c, a1, sp0 + 240u);
    c.budget -= 4;
    li(c, a2, sp0 + 112u); CALL(fn::vec4_transform_mat4_003239D0, 0x00197048u);
    ld128(align16(sp0 + 176u), c.r[v1]);
    c.r[a0].sd[0] = sx(f32(1.0f));
    st128(align16(sp0 + 240u), c.r[v1]);
    st32(reg(c, s0), 0u);
    st32(reg(c, s0) + 4u, 0u);
    st32(reg(c, s0) + 8u, 0u);
    st32(reg(c, s0) + 12u, reg(c, a0));
    ld128(align16(sp0 + 240u), c.r[v1]);
    st128(align16(reg(c, s0)), c.r[v1]);
    c.r[ra].d[0] = ld64(sp0 + 16u);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 13;
    RETURN_FRAME(256);
}

// FUN_00197080: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1CC8C0. Evidencia: traduccion. Confianza: baja.
bool menu_cursor_move_and_play_sound_00197080(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
    c.r[at].d[0] = c.r[a1].d[0] < u64(2ll) ? 1ull : 0ull;
    st64(sp0, c.r[ra].d[0]);
    li(c, a2, 9u);
    li(c, v1, ld32(reg(c, a0) + menu_seleccion_deslizante::opcion_elegida));
    st32(reg(c, a0) + menu_seleccion_deslizante::opcion_anterior, reg(c, v1));
    li(c, a3, ld32(reg(c, a0) + menu_seleccion_deslizante::contexto_menu));
    li(c, v1, ld32(reg(c, a3) + 1276u));
    ld128(align16(reg(c, v1) + 800u), c.r[v1]);
    st128(align16(reg(c, a3) + 1296u), c.r[v1]);
    li(c, a3, ld32(reg(c, a0) + menu_seleccion_deslizante::contexto_menu));
    li(c, v1, ld32(reg(c, a3) + 1276u));
    ld128(align16(reg(c, v1) + 816u), c.r[v1]);
    c.budget -= 15;
    { const bool t = c.r[at].d[0] != 0ull; st128(align16(reg(c, a3) + 1312u), c.r[v1]);  if (t) { goto L_00197200; } }
    li(c, v1, reg(c, a1) - 2u);
    c.r[at].d[0] = c.r[v1].d[0] < u64(2ll) ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[at].d[0] != 0ull) {
        li(c, v1, ld32(reg(c, a0) + menu_seleccion_deslizante::contexto_menu));
        c.r[a3].d[0] = ld16(reg(c, v1) + 1384u);
        c.r[v1].d[0] = c.r[a3].d[0] & 1ull;
        c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
        c.budget -= 6;
        if (c.r[v1].d[0] == 0ull) {
            c.r[v1].d[0] = c.r[a3].d[0] & 2ull;
            c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
            c.budget -= 4;
            if (c.r[v1].d[0] == 0ull) {
                c.budget -= 2;
                { const bool t = 0ull == 0ull; li(c, a2, 0u - 1u);  if (t) { goto L_00197194; } }
            }
        }
        c.r[v1].d[0] = ld16(reg(c, a0) + 152u);
        c.budget -= 3;
        if (c.r[v1].d[0] == 0ull) {
            li(c, v1, ld32(reg(c, a0) + 148u));
            c.budget -= 3;
            st32(reg(c, a0) + 160u, reg(c, v1));
            YIELD_AT(0x00197108u);
        }
        li(c, a3, 1u);
        li(c, t0, ld32(reg(c, a0) + 160u));
        li(c, t1, reg(c, a3) + 1u);
        li(c, v1, sp0 + 82u);
        li(c, a3, ld32(reg(c, a0) + 140u));
        c.r[a3].d[0] = ld16(reg(c, a3) + 1384u);
        c.r[a3].d[0] = c.r[a3].d[0] & 1ull;
        c.r[a3].d[0] = 0ull < c.r[a3].d[0] ? 1ull : 0ull;
        c.budget -= 10;
        { const bool t = c.r[a3].d[0] != 0ull; st16(reg(c, v1), u16(reg(c, t0)));
            if (t) {
                li(c, a3, reg(c, t1) << 1);
                li(c, t0, 14u);
                li(c, a3, reg(c, a3) + sp0);
                li(c, t1, reg(c, t1) + 1u);
                c.budget -= 6;
                st16(reg(c, a3) + 80u, u16(reg(c, t0)));
                YIELD_AT(0x00197130u);
            }
        }
        li(c, a3, ld32(reg(c, a0) + 140u));
        c.r[a3].d[0] = ld16(reg(c, a3) + 1384u);
        c.r[a3].d[0] = c.r[a3].d[0] & 2ull;
        c.r[a3].d[0] = 0ull < c.r[a3].d[0] ? 1ull : 0ull;
        c.budget -= 6;
        if (c.r[a3].d[0] != 0ull) {
            li(c, a3, reg(c, t1) << 1);
            li(c, t0, 15u);
            li(c, a3, reg(c, a3) + sp0);
            li(c, t1, reg(c, t1) + 1u);
            c.budget -= 6;
            st16(reg(c, a3) + 80u, u16(reg(c, t0)));
            YIELD_AT(0x00197148u);
        }
        li(c, a3, reg(c, t1) << 1);
        li(c, t0, ld32(reg(c, a0) + 148u));
        c.r[t1].sd[0] = i16(ld16(reg(c, v1)));
        li(c, a3, reg(c, a3) + sp0);
        li(c, t2, 1u);
        st16(reg(c, a3) + 80u, u16(reg(c, t1)));
        c.r[t1].sd[0] = i16(ld16(reg(c, a3) + 78u));
        c.r[a3].sd[0] = i16(ld16(reg(c, v1)));
        c.budget -= 10;
        { const bool t = c.r[t0].d[0] == c.r[a3].d[0]; st16(sp0 + 80u, u16(reg(c, t1)));  if (t) { goto L_00197478; } }
        { bool again;
        do {
            li(c, v1, reg(c, v1) + 2u);
            li(c, t2, reg(c, t2) + 1u);
            c.r[a3].sd[0] = i16(ld16(reg(c, v1)));
            c.budget -= 7;
            again = c.r[t0].d[0] != c.r[a3].d[0];
            if (again) { YIELD_AT(0x00197170u); }
        } while (again); }
        c.budget -= 2;
        { const bool t = 0ull == 0ull; li(c, v1, 2u);  if (t) { goto L_0019747C; } }
    }
L_00197194:;
    li(c, v1, 0u - 1u);
    c.budget -= 3;
    if (c.r[a2].d[0] == c.r[v1].d[0]) {
        c.r[ra].d[0] = ld64(sp0);
        c.budget -= 1;
        c.budget -= 2;
        RETURN_FRAME(112);
    }
    c.r[t1].sd[0] = sx(0x003E0000u);
    li(c, t0, sp0 + 16u);
    li(c, t1, reg(c, t1) - 496u);
    li(c, a3, 8u);
    c.budget -= 4;
    { bool again;
    do {
        c.r[a1].sd[0] = i16(ld16(reg(c, t1)));
        li(c, a3, reg(c, a3) - 1u);
        c.r[v1].sd[0] = i16(ld16(reg(c, t1) + 2u));
        st16(reg(c, t0), u16(reg(c, a1)));
        st16(reg(c, t0) + 2u, u16(reg(c, v1)));
        li(c, t1, reg(c, t1) + 4u);
        c.budget -= 8;
        again = c.r[a3].sd[0] > 0; li(c, t0, reg(c, t0) + 4u);
        if (again) { YIELD_AT(0x001971B0u); }
    } while (again); }
    li(c, v1, ld32(reg(c, a0) + 140u));
    li(c, a0, ld32(reg(c, v1) + 1268u));
    c.budget -= 4;
    if (c.r[a0].d[0] == 0ull) {
        c.r[ra].d[0] = ld64(sp0);
        c.budget -= 1;
        c.budget -= 2;
        RETURN_FRAME(112);
    }
    li(c, v0, reg(c, a2) << 1);
    li(c, a3, 64u);
    li(c, v0, reg(c, v0) + sp0);
    c.r[a1].d[0] = ld16(reg(c, v0) + 16u);
    c.budget -= 6;
    li(c, a2, 127u); CALL(fn::sound_bank_play_001CC8C0, 0x001971F8u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0);
    c.budget -= 2;
    RETURN_FRAME(112);
L_00197200:;
    c.r[v1].d[0] = ld16(reg(c, a0) + 152u);
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        { const bool t = 0ull == 0ull; li(c, a2, 0u - 1u);  if (t) { YIELD_AT(0x00197194u); goto L_00197194; } }
    }
    c.budget -= 2;
    if (c.r[a1].d[0] == 0ull) {
        li(c, v1, ld32(reg(c, a0) + 148u));
        li(c, v1, reg(c, v1) + 1u);
        st32(reg(c, a0) + 148u, reg(c, v1));
        li(c, v1, ld32(reg(c, a0) + 148u));
        c.r[v1].d[0] = c.r[v1].sd[0] < 14ll ? 1ull : 0ull;
        c.budget -= 7;
        { const bool t = c.r[v1].d[0] != 0ull;  if (t) { YIELD_AT(0x00197240u); goto L_00197240; } }
        c.budget -= 2;
        st32(reg(c, a0) + 148u, 0u);
        YIELD_AT(0x00197240u);
    } else {
        li(c, v1, 1u);
        c.budget -= 3;
        if (c.r[a1].d[0] == c.r[v1].d[0]) {
            li(c, v1, ld32(reg(c, a0) + 148u));
            li(c, v1, reg(c, v1) - 1u);
            st32(reg(c, a0) + 148u, reg(c, v1));
            li(c, v1, ld32(reg(c, a0) + 148u));
            c.budget -= 6;
            if (c.r[v1].sd[0] < 0) {
                li(c, v1, 13u);
                st32(reg(c, a0) + 148u, reg(c, v1));
                c.budget -= 2;
            }
        }
    }
L_00197240:;
    li(c, a3, ld32(reg(c, a0) + 148u));
    li(c, v1, 1u);
    st32(reg(c, a0) + 160u, reg(c, a3));
    st8(reg(c, a0) + 89u, u8(reg(c, a1)));
    c.r[a1].d[0] = ld8(reg(c, a0) + 89u);
    c.budget -= 7;
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        c.budget -= 2;
        if (c.r[a1].d[0] == 0ull) {
            li(c, a1, ld32(reg(c, a0) + 84u));
            c.r[v1].sd[0] = sx(0x00460000u);
            li(c, v1, reg(c, v1) + 23488u);
            li(c, a1, reg(c, a1) << 1);
            li(c, v1, reg(c, v1) + reg(c, a1));
            c.r[v1].d[0] = ld16(reg(c, v1));
            c.budget -= 8;
            if (c.r[v1].sd[0] >= 0) {
                c.f[0] = reg(c, v1);
                c.budget -= 3;
                c.f[1] = fp::cvt_s_w(c.f[0]);
            } else {
                li(c, a1, reg(c, v1) >> 1);
                c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
                c.r[a1].d[0] = c.r[a1].d[0] | c.r[v1].d[0];
                c.f[0] = reg(c, a1);
                c.f[1] = fp::cvt_s_w(c.f[0]);
                c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
                c.budget -= 7;
            }
            c.r[a1].sd[0] = sx(f32(2.0f));
            c.r[v1].sd[0] = sx(0x00460000u);
            c.f[0] = reg(c, a1);
            li(c, v1, reg(c, v1) + 23520u);
            c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
            st32(reg(c, a0) + 104u, c.f[0]);
            li(c, a1, ld32(reg(c, a0) + 84u));
            li(c, a1, reg(c, a1) << 1);
            li(c, v1, reg(c, v1) + reg(c, a1));
            c.r[v1].d[0] = ld16(reg(c, v1));
            c.budget -= 12;
            if (c.r[v1].sd[0] >= 0) {
                c.f[0] = reg(c, v1);
                c.budget -= 3;
                c.f[1] = fp::cvt_s_w(c.f[0]);
            } else {
                li(c, a1, reg(c, v1) >> 1);
                c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
                c.r[a1].d[0] = c.r[a1].d[0] | c.r[v1].d[0];
                c.f[0] = reg(c, a1);
                c.f[1] = fp::cvt_s_w(c.f[0]);
                c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
                c.budget -= 7;
            }
            c.r[a1].sd[0] = sx(f32(2.0f));
            c.r[v1].sd[0] = sx(0x00460000u);
            c.f[0] = reg(c, a1);
            li(c, v1, reg(c, v1) + 23616u);
            c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
            st32(reg(c, a0) + 100u, c.f[0]);
            li(c, a1, ld32(reg(c, a0) + 84u));
            li(c, a1, reg(c, a1) << 2);
            li(c, v1, reg(c, v1) + reg(c, a1));
            c.f[0] = ld32(reg(c, v1));
            st32(reg(c, a0) + 96u, c.f[0]);
            c.budget -= 11;
        }
        li(c, v1, 1u);
        c.budget -= 3;
        { const bool t = 0ull == 0ull; st8(reg(c, a0) + 88u, u8(reg(c, v1)));  if (t) { YIELD_AT(0x00197194u); goto L_00197194; } }
    }
    li(c, a1, ld32(reg(c, a0) + 84u));
    c.r[v1].sd[0] = sx(0x00460000u);
    li(c, v1, reg(c, v1) + 23424u);
    li(c, a1, reg(c, a1) << 1);
    li(c, v1, reg(c, v1) + reg(c, a1));
    c.r[v1].d[0] = ld16(reg(c, v1));
    c.budget -= 8;
    if (c.r[v1].sd[0] >= 0) {
        c.f[0] = reg(c, v1);
        c.budget -= 3;
        c.f[1] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, a1, reg(c, v1) >> 1);
        c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
        c.r[a1].d[0] = c.r[a1].d[0] | c.r[v1].d[0];
        c.f[0] = reg(c, a1);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
        c.budget -= 7;
    }
    c.r[a1].sd[0] = sx(f32(2.0f));
    c.r[v1].sd[0] = sx(0x00460000u);
    c.f[0] = reg(c, a1);
    li(c, v1, reg(c, v1) + 23456u);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
    st32(reg(c, a0) + 104u, c.f[0]);
    li(c, a1, ld32(reg(c, a0) + 84u));
    li(c, a1, reg(c, a1) << 1);
    li(c, v1, reg(c, v1) + reg(c, a1));
    c.r[v1].d[0] = ld16(reg(c, v1));
    c.budget -= 12;
    if (c.r[v1].sd[0] >= 0) {
        c.f[0] = reg(c, v1);
        c.budget -= 3;
        c.f[1] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, a1, reg(c, v1) >> 1);
        c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
        c.r[a1].d[0] = c.r[a1].d[0] | c.r[v1].d[0];
        c.f[0] = reg(c, a1);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
        c.budget -= 7;
    }
    c.r[a1].sd[0] = sx(f32(2.0f));
    c.r[v1].sd[0] = sx(0x00460000u);
    c.f[0] = reg(c, a1);
    li(c, v1, reg(c, v1) + 23552u);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
    st32(reg(c, a0) + 100u, c.f[0]);
    li(c, a1, ld32(reg(c, a0) + 84u));
    li(c, a1, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a1));
    c.f[0] = ld32(reg(c, v1));
    c.f[0] = c.f[0] ^ fp::kSign;
    c.budget -= 13;
    st32(reg(c, a0) + 96u, c.f[0]);
    YIELD_AT(0x00197330u);
    li(c, v1, 1u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st8(reg(c, a0) + 88u, u8(reg(c, v1)));  if (t) { YIELD_AT(0x00197194u); goto L_00197194; } }
L_00197478:;
    li(c, v1, 2u);
    c.budget -= 1;
L_0019747C:;
    c.budget -= 2;
    if (c.r[a1].d[0] == c.r[v1].d[0]) {
        c.budget -= 2;
        li(c, t2, reg(c, t2) - 1u);
    } else {
        li(c, t2, reg(c, t2) + 1u);
        c.budget -= 1;
    }
    li(c, a3, reg(c, t2) << 1);
    li(c, v1, 2u);
    li(c, a3, reg(c, a3) + sp0);
    c.r[a3].sd[0] = i16(ld16(reg(c, a3) + 80u));
    st32(reg(c, a0) + 148u, reg(c, a3));
    st8(reg(c, a0) + 89u, u8(reg(c, a1)));
    st16(reg(c, a0) + 480u, u16(0u));
    c.budget -= 9;
    { const bool t = 0ull == 0ull; st8(reg(c, a0) + 88u, u8(reg(c, v1)));  if (t) { YIELD_AT(0x00197194u); goto L_00197194; } }
}

// FUN_001975C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 135C90, 13B1E0, 194720, 194870, 194880, 194890, 196C10, 196F90, 198EA0, 223580, 323B10; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_slide_update_cursor_and_colors_001975C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 464u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 16u), c.r[s0]);
    c.r[s1].d[0] = 0ull;
    st32(sp0 + 8u, c.f[22]);
    st32(sp0 + 4u, c.f[21]);
    st32(sp0, c.f[20]);
    c.budget -= 12;
    c.f[20] = c.f[12]; CALL(fn::get_pads_00135C90, 0x001975F0u);
    c.r[a0].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(fn::pad_get_held_0013B1E0, 0x001975FCu);
    c.r[v1].d[0] = ld16(reg(c, s2) + menu_seleccion_deslizante::paso);
    li(c, v0, paso_deslizante::anima_entrada);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00197B18; } }
    li(c, v0, paso_deslizante::prepara_entrada);
    c.budget -= 3;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, paso_deslizante::anima_salida);
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            li(c, v0, paso_deslizante::prepara_salida);
            c.budget -= 3;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                c.budget -= 2;
                if (c.r[v1].d[0] != paso_deslizante::inicia_cambio) {
                    c.budget -= 2;
                    c.r[v0].d[0] = c.r[s1].d[0];
                    c.budget -= 2;
                    c.r[ra].d[0] = ld64(sp0 + 64u);
                    c.f[22] = ld32(sp0 + 8u);
                    ld128(align16(sp0 + 48u), c.r[s2]);
                    c.f[21] = ld32(sp0 + 4u);
                    ld128(align16(sp0 + 32u), c.r[s1]);
                    c.f[20] = ld32(sp0);
                    ld128(align16(sp0 + 16u), c.r[s0]);
                    c.budget -= 8;
                    RETURN_FRAME(464);
                }
                st16(reg(c, s2) + menu_seleccion_deslizante::paso, u16(reg(c, v0)));
                c.budget -= 1;
            }
            c.r[a2].d[0] = ld16(reg(c, s2) + menu_seleccion_deslizante::indice_jugador);
            c.budget -= 3;
            { const bool t = c.r[a2].d[0] != 0ull; li(c, s0, sp0 + 420u);
                if (!t) {
                    li(c, a1, ld32(reg(c, s2) + menu_seleccion_deslizante::contexto_menu));
                    c.budget -= 3;
                    li(c, a0, sp0 + 368u); CALL(fn::menu_build_identity_matrix_with_offsets_00198EA0, 0x0019765Cu);
                    ld128(align16(sp0 + 368u), c.r[a0]);
                    li(c, v0, 2u);
                    c.r[v1].d[0] = ld8(reg(c, s2) + menu_seleccion_deslizante::sentido_deslizamiento);
                    c.budget -= 5;
                    { const bool t = c.r[v1].d[0] != c.r[v0].d[0]; st128(align16(sp0 + 432u), c.r[a0]);
                        if (!t) {
                            c.r[v0].sd[0] = sx(0xBFC90000u);
                            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -1.5707964f
                            c.f[12] = reg(c, v0);
                            c.budget -= 5;
                            li(c, a0, sp0 + 320u);
                        } else {
                            c.r[v0].sd[0] = sx(0x3FC90000u);
                            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 1.5707964f
                            c.f[12] = reg(c, v0);
                            li(c, a0, sp0 + 320u);
                            c.budget -= 4;
                        }
                    }
                    c.budget -= 2;
                    c.r[a1].d[0] = c.r[s2].d[0]; CALL(fn::menu_vector_rotate_normalized_by_angle_00196F90, 0x0019769Cu);
                    c.r[v0].sd[0] = sx(f32(500.0f));
                    li(c, a0, sp0 + 336u);
                    c.f[12] = reg(c, v0);
                    c.budget -= 5;
                    li(c, a1, sp0 + 320u); CALL(fn::vec4_scale_00323B10, 0x001976B0u);
                    ld128(align16(sp0 + 336u), c.r[v0]);
                    c.f[0] = ld32(reg(c, gp) - 32520u);
                    st128(align16(sp0 + 416u), c.r[v0]);
                    c.budget -= 5;
                    st32(reg(c, s0), c.f[0]);
                } else {
                    li(c, a1, ld32(reg(c, s2) + menu_seleccion_deslizante::contexto_menu));
                    c.budget -= 3;
                    li(c, a0, sp0 + 304u); CALL(fn::menu_build_identity_matrix_with_offsets_00198EA0, 0x001976D0u);
                    ld128(align16(sp0 + 304u), c.r[a0]);
                    li(c, v0, 2u);
                    c.r[v1].d[0] = ld8(reg(c, s2) + menu_seleccion_deslizante::sentido_deslizamiento);
                    c.budget -= 5;
                    { const bool t = c.r[v1].d[0] != c.r[v0].d[0]; st128(align16(sp0 + 432u), c.r[a0]);
                        if (!t) {
                            c.r[a0].d[0] = ld16(reg(c, s2) + menu_seleccion_deslizante::indice_jugador);
                            c.r[v0].sd[0] = sx(f32(-500.0f));
                            c.f[0] = reg(c, v0);
                            c.r[v1].sd[0] = sx(0x00460000u);
                            li(c, v1, reg(c, v1) + 23680u);
                            c.r[v0].sd[0] = sx(f32(1.0f));
                            st32(sp0 + 300u, reg(c, v0));
                            c.f[4] = 0u;
                            li(c, v0, reg(c, a0) << 4);
                            li(c, v0, reg(c, v1) + reg(c, v0));
                            c.f[3] = ld32(reg(c, v0) + 8u);
                            c.f[2] = ld32(reg(c, v0) + 4u);
                            c.f[1] = ld32(reg(c, v0));
                            c.f[3] = fp::ee::add(c.fcr31, c.f[3], c.f[4]);
                            c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[4]);
                            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                            st32(sp0 + 296u, c.f[3]);
                            st32(sp0 + 292u, c.f[2]);
                            st32(sp0 + 288u, c.f[0]);
                            ld128(align16(sp0 + 288u), c.r[v0]);
                            c.budget -= 22;
                            st128(align16(sp0 + 416u), c.r[v0]);
                        } else {
                            c.r[a0].d[0] = ld16(reg(c, s2) + menu_seleccion_deslizante::indice_jugador);
                            c.r[v0].sd[0] = sx(f32(500.0f));
                            c.f[0] = reg(c, v0);
                            c.r[v1].sd[0] = sx(0x00460000u);
                            li(c, v1, reg(c, v1) + 23680u);
                            c.r[v0].sd[0] = sx(f32(1.0f));
                            st32(sp0 + 284u, reg(c, v0));
                            c.f[4] = 0u;
                            li(c, v0, reg(c, a0) << 4);
                            li(c, v0, reg(c, v1) + reg(c, v0));
                            c.f[3] = ld32(reg(c, v0) + 8u);
                            c.f[2] = ld32(reg(c, v0) + 4u);
                            c.f[1] = ld32(reg(c, v0));
                            c.f[3] = fp::ee::add(c.fcr31, c.f[3], c.f[4]);
                            c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[4]);
                            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                            st32(sp0 + 280u, c.f[3]);
                            st32(sp0 + 276u, c.f[2]);
                            st32(sp0 + 272u, c.f[0]);
                            ld128(align16(sp0 + 272u), c.r[v0]);
                            st128(align16(sp0 + 416u), c.r[v0]);
                            c.budget -= 21;
                        }
                    }
                }
            }
            ld128(align16(sp0 + 432u), c.r[v1]);
            c.r[a1].sd[0] = sx(f32(1.0f));
            st32(sp0 + 256u, 0u);
            li(c, a0, sp0 + 240u);
            st32(sp0 + 260u, 0u);
            st32(sp0 + 264u, 0u);
            st32(sp0 + 268u, reg(c, a1));
            ld128(align16(sp0 + 416u), c.r[v0]);
            st128(align16(sp0 + 256u), c.r[v1]);
            c.f[0] = ld32(sp0 + 256u);
            c.f[1] = ld32(sp0 + 260u);
            c.f[2] = ld32(sp0 + 264u);
            st32(reg(c, s2) + menu_seleccion_deslizante::punto_calculado_x, c.f[0]);
            st32(reg(c, s2) + menu_seleccion_deslizante::punto_calculado_y, c.f[1]);
            st32(reg(c, s2) + menu_seleccion_deslizante::punto_calculado_z, c.f[2]);
            st32(sp0 + 252u, reg(c, a1));
            st32(sp0 + 240u, 0u);
            st32(sp0 + 244u, 0u);
            st32(sp0 + 248u, 0u);
            c.budget -= 21;
            st128(align16(sp0 + 240u), c.r[v0]); CALL(fn::get_float_at_0_00194890, 0x001977E4u);
            c.f[22] = c.f[0];
            c.budget -= 3;
            li(c, a0, sp0 + 240u); CALL(fn::get_float_at_4_00194880, 0x001977F0u);
            c.f[21] = c.f[0];
            c.budget -= 3;
            li(c, a0, sp0 + 240u); CALL(fn::get_float_at_8_00194870, 0x001977FCu);
            c.r[v0].sd[0] = sx(f32(15.0f));
            li(c, a0, reg(c, s2) + menu_seleccion_deslizante::animacion_color_4);
            c.f[15] = reg(c, v0);
            c.f[12] = c.f[22];
            c.f[13] = c.f[21];
            c.budget -= 7;
            c.f[14] = c.f[0]; CALL(fn::set_axes_00194720, 0x00197818u);
            li(c, v1, 1u);
            c.r[v0].sd[0] = sx(f32(1.0f));
            st16(reg(c, s2) + menu_seleccion_deslizante::animacion_color_4_curva, u16(reg(c, v1)));
            st32(reg(c, s2) + 92u, reg(c, v0));
            c.r[v0].d[0] = ld16(reg(c, s2) + menu_seleccion_deslizante::paso);
            li(c, v0, reg(c, v0) + 1u);
            st16(reg(c, s2) + menu_seleccion_deslizante::paso, u16(reg(c, v0)));
            c.budget -= 7;
        }
        li(c, a0, reg(c, s2) + menu_seleccion_deslizante::animacion_color_4);
        c.budget -= 3;
        c.f[12] = c.f[20]; CALL(fn::vector3_tween_update_00223580, 0x00197840u);
        c.f[1] = ld32(reg(c, s2) + 92u);
        c.r[v0].sd[0] = sx(0x3D880000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 34953ull;  // = 0.06666667f
        c.f[0] = 0u;
        c.f[2] = reg(c, v0);
        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.f[1] = fp::ee::msub(c.fcr31, c.facc, c.f[2], c.f[20]);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 10;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(reg(c, s2) + 92u, c.f[1]);
            if (t) {
                c.budget -= 2;
                st32(reg(c, s2) + 92u, c.f[0]);
                YIELD_AT(0x00197868u);
            }
        }
        ld128(align16(reg(c, s2) + menu_seleccion_deslizante::punto_calculado_x), c.r[v1]);
        c.r[v0].sd[0] = sx(f32(1.0f));
        st32(sp0 + 224u, reg(c, v0));
        st32(sp0 + 228u, reg(c, v0));
        st32(sp0 + 232u, reg(c, v0));
        st128(align16(reg(c, s2) + menu_seleccion_deslizante::posicion_elemento), c.r[v1]);
        c.f[0] = ld32(reg(c, s2) + 92u);
        st32(sp0 + 236u, c.f[0]);
        ld128(align16(sp0 + 224u), c.r[v0]);
        st128(align16(reg(c, s2) + menu_seleccion_deslizante::color_alfa), c.r[v0]);
        c.r[v0].d[0] = ld8(reg(c, s2) + menu_seleccion_deslizante::animacion_color_4);
        c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
        c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
        c.budget -= 15;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].d[0] = c.r[s1].d[0];
            c.budget -= 1;
            c.budget -= 2;
            c.r[ra].d[0] = ld64(sp0 + 64u);
            c.f[22] = ld32(sp0 + 8u);
            ld128(align16(sp0 + 48u), c.r[s2]);
            c.f[21] = ld32(sp0 + 4u);
            ld128(align16(sp0 + 32u), c.r[s1]);
            c.f[20] = ld32(sp0);
            ld128(align16(sp0 + 16u), c.r[s0]);
            c.budget -= 8;
            RETURN_FRAME(464);
        }
        li(c, v1, ld32(reg(c, s2) + menu_seleccion_deslizante::capa_jugador_2));
        li(c, a1, ld32(reg(c, s2) + menu_seleccion_deslizante::capa_jugador_1));
        c.r[v0].d[0] = ld16(reg(c, s2) + menu_seleccion_deslizante::indice_jugador);
        li(c, t1, ld32(reg(c, s2) + menu_seleccion_deslizante::contexto_menu));
        if (c.r[v0].d[0] != 0) c.r[a1].d[0] = c.r[v1].d[0];
        c.r[t0].sd[0] = i16(ld16(reg(c, gp) - 32536u));
        c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[a3].sd[0] = i16(ld16(reg(c, gp) - 32534u));
        li(c, v1, reg(c, a0) << 1);
        c.r[a2].sd[0] = i16(ld16(reg(c, gp) - 32532u));
        li(c, v0, reg(c, v1) + sp0);
        st16(sp0 + 456u, u16(reg(c, t0)));
        st16(sp0 + 458u, u16(reg(c, a3)));
        st16(sp0 + 460u, u16(reg(c, a2)));
        c.r[v0].d[0] = ld16(reg(c, v0) + 456u);
        c.budget -= 17;
        if (c.r[v0].d[0] == 0ull) {
            li(c, v0, reg(c, a0) << 2);
            li(c, v0, reg(c, v0) + reg(c, t1));
            li(c, a0, ld32(reg(c, v0) + 1352u));
            li(c, t9, ld32(reg(c, a0) + 56u));
            li(c, t9, ld32(reg(c, t9) + 136u));
            c.budget -= 7;
            c.r[a2].d[0] = c.r[a1].d[0]; VCALL(0x00197904u);
            c.budget -= 2;
            st32(reg(c, s2) + 92u, 0u);
        } else {
            li(c, v0, ld32(reg(c, t1) + 1332u));
            li(c, v1, reg(c, v1) + reg(c, a0));
            li(c, v1, reg(c, v1) << 8);
            li(c, a0, reg(c, v0) + reg(c, v1));
            li(c, t9, ld32(reg(c, a0) + 12u));
            li(c, t9, ld32(reg(c, t9) + 28u));
            c.budget -= 8;
            VCALL(0x0019792Cu);
            st32(reg(c, s2) + 92u, 0u);
            c.budget -= 1;
        }
        li(c, v0, 20u);
        c.budget -= 3;
        st16(reg(c, s2) + menu_seleccion_deslizante::paso, u16(reg(c, v0)));
        c.r[v0].d[0] = c.r[s1].d[0];
        c.budget -= 1;
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 64u);
        c.f[22] = ld32(sp0 + 8u);
        ld128(align16(sp0 + 48u), c.r[s2]);
        c.f[21] = ld32(sp0 + 4u);
        ld128(align16(sp0 + 32u), c.r[s1]);
        c.f[20] = ld32(sp0);
        ld128(align16(sp0 + 16u), c.r[s0]);
        c.budget -= 8;
        RETURN_FRAME(464);
    }
    li(c, v1, ld32(reg(c, s2) + menu_seleccion_deslizante::opcion_elegida));
    li(c, v0, 14u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; li(c, s0, sp0 + 404u);
        if (t) {
            li(c, v0, 2u);
            c.budget -= 3;
            st16(reg(c, s2) + menu_seleccion_deslizante::indice_jugador, u16(reg(c, v0)));
            YIELD_AT(0x00197968u);
        } else {
            li(c, v0, 15u);
            c.budget -= 3;
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                li(c, v0, 1u);
                c.budget -= 3;
                st16(reg(c, s2) + menu_seleccion_deslizante::indice_jugador, u16(reg(c, v0)));
            } else {
                st16(reg(c, s2) + menu_seleccion_deslizante::indice_jugador, u16(0u));
                c.budget -= 1;
            }
        }
    }
    li(c, v1, ld32(reg(c, s2) + menu_seleccion_deslizante::capa_jugador_2));
    li(c, a1, ld32(reg(c, s2) + menu_seleccion_deslizante::capa_jugador_1));
    c.r[v0].d[0] = ld16(reg(c, s2) + menu_seleccion_deslizante::indice_jugador);
    li(c, t1, ld32(reg(c, s2) + menu_seleccion_deslizante::contexto_menu));
    if (c.r[v0].d[0] != 0) c.r[a1].d[0] = c.r[v1].d[0];
    c.r[t0].sd[0] = i16(ld16(reg(c, gp) - 32536u));
    c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[a3].sd[0] = i16(ld16(reg(c, gp) - 32534u));
    li(c, v1, reg(c, a0) << 1);
    c.r[a2].sd[0] = i16(ld16(reg(c, gp) - 32532u));
    li(c, v0, reg(c, v1) + sp0);
    st16(sp0 + 448u, u16(reg(c, t0)));
    st16(sp0 + 450u, u16(reg(c, a3)));
    st16(sp0 + 452u, u16(reg(c, a2)));
    c.r[v0].d[0] = ld16(reg(c, v0) + 448u);
    c.budget -= 17;
    if (c.r[v0].d[0] == 0ull) {
        li(c, v0, reg(c, a0) << 2);
        li(c, v0, reg(c, v0) + reg(c, t1));
        li(c, a0, ld32(reg(c, v0) + 1352u));
        li(c, t9, ld32(reg(c, a0) + 56u));
        li(c, t9, ld32(reg(c, t9) + 128u));
        c.budget -= 7;
        c.r[a2].d[0] = c.r[a1].d[0]; VCALL(0x001979C8u);
        c.budget -= 2;
        c.r[v0].d[0] = ld16(reg(c, s2) + menu_seleccion_deslizante::indice_jugador);
    } else {
        li(c, v0, ld32(reg(c, t1) + 1332u));
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, reg(c, v1) << 8);
        li(c, a0, reg(c, v0) + reg(c, v1));
        li(c, t9, ld32(reg(c, a0) + 12u));
        li(c, t9, ld32(reg(c, t9) + 24u));
        c.budget -= 8;
        c.r[a2].d[0] = 0ull; VCALL(0x001979F0u);
        c.r[v0].d[0] = ld16(reg(c, s2) + menu_seleccion_deslizante::indice_jugador);
        c.budget -= 1;
    }
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00197C08; } }
    c.r[v1].d[0] = ld8(reg(c, s2) + menu_seleccion_deslizante::sentido_deslizamiento);
    li(c, v0, 2u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].sd[0] = sx(0x3FC90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 1.5707964f
        c.f[12] = reg(c, v0);
        c.budget -= 5;
        li(c, a0, sp0 + 176u);
    } else {
        c.r[v0].sd[0] = sx(0xBFC90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -1.5707964f
        c.f[12] = reg(c, v0);
        li(c, a0, sp0 + 176u);
        c.budget -= 4;
    }
    c.budget -= 2;
    c.r[a1].d[0] = c.r[s2].d[0]; CALL(fn::menu_vector_rotate_normalized_by_angle_00196F90, 0x00197A38u);
    c.r[v0].sd[0] = sx(f32(500.0f));
    li(c, a0, sp0 + 192u);
    c.f[12] = reg(c, v0);
    c.budget -= 5;
    li(c, a1, sp0 + 176u); CALL(fn::vec4_scale_00323B10, 0x00197A4Cu);
    c.r[v0].sd[0] = sx(f32(1.0f));
    ld128(align16(sp0 + 192u), c.r[v1]);
    st32(sp0 + 160u, 0u);
    c.f[0] = ld32(reg(c, gp) - 32516u);
    st32(sp0 + 172u, reg(c, v0));
    st32(sp0 + 164u, 0u);
    st32(sp0 + 168u, 0u);
    ld128(align16(sp0 + 160u), c.r[v0]);
    st128(align16(sp0 + 400u), c.r[v1]);
    st32(reg(c, s0), c.f[0]);
    st128(align16(sp0 + 384u), c.r[v0]);
    c.budget -= 11;
L_00197A78:;
    ld128(align16(sp0 + 400u), c.r[v1]);
    c.r[a1].sd[0] = sx(f32(1.0f));
    st32(sp0 + 112u, 0u);
    li(c, a0, sp0 + 96u);
    st32(sp0 + 116u, 0u);
    st32(sp0 + 120u, 0u);
    st32(sp0 + 124u, reg(c, a1));
    ld128(align16(sp0 + 384u), c.r[v0]);
    st128(align16(sp0 + 112u), c.r[v1]);
    c.f[0] = ld32(sp0 + 112u);
    c.f[1] = ld32(sp0 + 116u);
    c.f[2] = ld32(sp0 + 120u);
    st32(reg(c, s2) + menu_seleccion_deslizante::punto_calculado_x, c.f[0]);
    st32(reg(c, s2) + menu_seleccion_deslizante::punto_calculado_y, c.f[1]);
    st32(reg(c, s2) + menu_seleccion_deslizante::punto_calculado_z, c.f[2]);
    st32(sp0 + 108u, reg(c, a1));
    st32(sp0 + 96u, 0u);
    st32(sp0 + 100u, 0u);
    st32(sp0 + 104u, 0u);
    c.budget -= 21;
    st128(align16(sp0 + 96u), c.r[v0]); CALL(fn::get_float_at_0_00194890, 0x00197ACCu);
    c.f[22] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 96u); CALL(fn::get_float_at_4_00194880, 0x00197AD8u);
    c.f[21] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 96u); CALL(fn::get_float_at_8_00194870, 0x00197AE4u);
    c.r[v0].sd[0] = sx(f32(15.0f));
    li(c, a0, reg(c, s2) + menu_seleccion_deslizante::animacion_color_4);
    c.f[15] = reg(c, v0);
    c.f[12] = c.f[22];
    c.f[13] = c.f[21];
    c.budget -= 7;
    c.f[14] = c.f[0]; CALL(fn::set_axes_00194720, 0x00197B00u);
    li(c, v0, 2u);
    st16(reg(c, s2) + menu_seleccion_deslizante::animacion_color_4_curva, u16(reg(c, v0)));
    st32(reg(c, s2) + 92u, 0u);
    c.r[v0].d[0] = ld16(reg(c, s2) + menu_seleccion_deslizante::paso);
    li(c, v0, reg(c, v0) + 1u);
    st16(reg(c, s2) + menu_seleccion_deslizante::paso, u16(reg(c, v0)));
    c.budget -= 6;
L_00197B18:;
    li(c, a0, reg(c, s2) + menu_seleccion_deslizante::animacion_color_4);
    c.budget -= 3;
    c.f[12] = c.f[20]; CALL(fn::vector3_tween_update_00223580, 0x00197B24u);
    c.f[2] = ld32(reg(c, s2) + 92u);
    c.r[v1].sd[0] = sx(0x3D880000u);
    c.r[v1].d[0] = c.r[v1].d[0] | 34953ull;  // = 0.06666667f
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[1] = 0u;
    c.f[3] = reg(c, v1);
    c.f[0] = reg(c, v0);
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[20]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 13;
    { const bool t = !(c.fcr31 & kFpuCondition); st32(reg(c, s2) + 92u, c.f[1]);
        if (t) {
            c.budget -= 2;
            st32(reg(c, s2) + 92u, c.f[0]);
            YIELD_AT(0x00197B58u);
        }
    }
    ld128(align16(reg(c, s2) + menu_seleccion_deslizante::punto_calculado_x), c.r[v1]);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 80u, reg(c, v0));
    st32(sp0 + 84u, reg(c, v0));
    st32(sp0 + 88u, reg(c, v0));
    st128(align16(reg(c, s2) + menu_seleccion_deslizante::posicion_elemento), c.r[v1]);
    c.f[0] = ld32(reg(c, s2) + 92u);
    st32(sp0 + 92u, c.f[0]);
    ld128(align16(sp0 + 80u), c.r[v0]);
    st128(align16(reg(c, s2) + menu_seleccion_deslizante::color_alfa), c.r[v0]);
    c.r[v0].d[0] = ld8(reg(c, s2) + menu_seleccion_deslizante::animacion_color_4);
    c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 15;
    if (c.r[v0].d[0] == 0ull) {
        li(c, v0, ld32(reg(c, s2) + menu_seleccion_deslizante::opcion_elegida));
        li(c, v0, reg(c, v0) - 14u);
        c.r[at].d[0] = c.r[v0].d[0] < u64(2ll) ? 1ull : 0ull;
        c.budget -= 5;
        if (c.r[at].d[0] != 0ull) {
            c.r[a0].d[0] = c.r[s2].d[0];
            c.r[a1].d[0] = 0ull;
            c.budget -= 4;
            li(c, a2, 1u); CALL(fn::apply_layers_00196C10, 0x00197BB8u);
            c.budget -= 2;
            c.r[v0].sd[0] = sx(f32(1.0f));
        } else {
            li(c, a1, 1u);
            c.r[a0].d[0] = c.r[s2].d[0];
            c.budget -= 4;
            c.r[a2].d[0] = c.r[a1].d[0]; CALL(fn::apply_layers_00196C10, 0x00197BD0u);
            c.r[v0].sd[0] = sx(f32(1.0f));
            c.budget -= 1;
        }
        c.r[s1].d[0] = 1ull;
        st32(reg(c, s2) + 92u, reg(c, v0));
        c.r[v0].d[0] = ld16(reg(c, s2) + menu_seleccion_deslizante::paso);
        li(c, v0, reg(c, v0) + 1u);
        st16(reg(c, s2) + menu_seleccion_deslizante::paso, u16(reg(c, v0)));
        c.budget -= 5;
    }
    c.r[v0].d[0] = c.r[s1].d[0];
    c.budget -= 1;
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 64u);
    c.f[22] = ld32(sp0 + 8u);
    ld128(align16(sp0 + 48u), c.r[s2]);
    c.f[21] = ld32(sp0 + 4u);
    ld128(align16(sp0 + 32u), c.r[s1]);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 8;
    RETURN_FRAME(464);
L_00197C08:;
    li(c, v1, reg(c, v0) << 4);
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, v0, reg(c, v0) + 23680u);
    li(c, a1, reg(c, v0) + reg(c, v1));
    ld128(align16(reg(c, a1)), c.r[a0]);
    li(c, v0, 2u);
    c.r[v1].d[0] = ld8(reg(c, s2) + menu_seleccion_deslizante::sentido_deslizamiento);
    c.budget -= 9;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0]; st128(align16(sp0 + 384u), c.r[a0]);
        if (!t) {
            c.f[3] = ld32(reg(c, a1) + 8u);
            c.r[v0].sd[0] = sx(f32(500.0f));
            c.f[2] = ld32(reg(c, a1) + 4u);
            c.f[1] = ld32(reg(c, a1));
            c.f[0] = reg(c, v0);
            c.f[4] = 0u;
            c.r[v0].sd[0] = sx(f32(1.0f));
            c.f[3] = fp::ee::add(c.fcr31, c.f[3], c.f[4]);
            st32(sp0 + 156u, reg(c, v0));
            c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[4]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            st32(sp0 + 152u, c.f[3]);
            st32(sp0 + 148u, c.f[2]);
            st32(sp0 + 144u, c.f[0]);
            ld128(align16(sp0 + 144u), c.r[v0]);
            c.budget -= 17;
            { const bool t = 0ull == 0ull; st128(align16(sp0 + 400u), c.r[v0]);  if (t) { YIELD_AT(0x00197A78u); goto L_00197A78; } }
        }
    }
    c.f[3] = ld32(reg(c, a1) + 8u);
    c.r[v0].sd[0] = sx(f32(-500.0f));
    c.f[2] = ld32(reg(c, a1) + 4u);
    c.f[1] = ld32(reg(c, a1));
    c.f[0] = reg(c, v0);
    c.f[4] = 0u;
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[3] = fp::ee::add(c.fcr31, c.f[3], c.f[4]);
    st32(sp0 + 140u, reg(c, v0));
    c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[4]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 136u, c.f[3]);
    st32(sp0 + 132u, c.f[2]);
    st32(sp0 + 128u, c.f[0]);
    ld128(align16(sp0 + 128u), c.r[v0]);
    c.budget -= 17;
    { const bool t = 0ull == 0ull; st128(align16(sp0 + 400u), c.r[v0]);  if (t) { YIELD_AT(0x00197A78u); goto L_00197A78; } }
}

// FUN_00198780: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11D2A0; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_init_selection_state_and_angles_00198780(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    li(c, v0, 14u);
    st64(sp0 + 16u, c.r[ra].d[0]);
    st128(align16(sp0), c.r[s0]);
    st32(reg(c, a0) + 140u, reg(c, a1));
    li(c, v1, ld32(reg(c, a0) + 140u));
    li(c, v1, ld32(reg(c, v1) + 1372u));
    st32(reg(c, a0) + 148u, reg(c, v1));
    st32(reg(c, a0) + 156u, reg(c, v1));
    li(c, v1, ld32(reg(c, a0) + 140u));
    li(c, v1, ld32(reg(c, v1) + 1376u));
    st32(reg(c, a0) + 160u, reg(c, v1));
    st32(reg(c, a0) + 84u, reg(c, v1));
    li(c, v1, ld32(reg(c, a0) + 148u));
    c.budget -= 16;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; c.r[s0].d[0] = c.r[a0].d[0];
        if (t) {
            li(c, v0, 2u);
            c.budget -= 3;
            st16(reg(c, s0) + menu_entradas_en_angulo::indice_disposicion, u16(reg(c, v0)));
            YIELD_AT(0x001987D4u);
        } else {
            li(c, v0, 15u);
            c.budget -= 3;
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                li(c, v0, 1u);
                c.budget -= 3;
                st16(reg(c, s0) + menu_entradas_en_angulo::indice_disposicion, u16(reg(c, v0)));
                YIELD_AT(0x001987D4u);
            } else {
                st32(reg(c, s0) + 160u, reg(c, v1));
                st16(reg(c, s0) + menu_entradas_en_angulo::indice_disposicion, u16(0u));
                c.budget -= 2;
            }
        }
    }
    c.r[a1].d[0] = ld16(reg(c, s0) + menu_entradas_en_angulo::indice_disposicion);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.r[a0].sd[0] = sx(0x00460000u);
    c.f[1] = reg(c, v0);
    li(c, a0, reg(c, a0) + 23680u);
    li(c, v1, 0u - 1u);
    li(c, v0, reg(c, a1) << 4);
    li(c, v0, reg(c, a0) + reg(c, v0));
    ld128(align16(reg(c, v0)), c.r[v0]);
    st128(align16(reg(c, s0) + 448u), c.r[v0]);
    st32(reg(c, s0) + 164u, reg(c, v1));
    c.f[12] = ld32(reg(c, gp) - 32528u);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 16;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x001988DCu);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        YIELD_AT(0x00198830u);
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x00198904u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            YIELD_AT(0x00198830u);
        }
    }
    li(c, t9, ld32(reg(c, s0) + 432u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 428u); VCALL(0x00198840u);
    c.f[12] = ld32(reg(c, gp) - 32524u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0019892Cu);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        YIELD_AT(0x0019887Cu);
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x00198954u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            YIELD_AT(0x0019887Cu);
        }
    }
    li(c, t9, ld32(reg(c, s0) + 440u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 436u); VCALL(0x0019888Cu);
    st32(sp0 + 32u, 0u);
    st32(sp0 + 36u, 0u);
    st32(sp0 + 40u, 0u);
    st32(sp0 + 44u, 0u);
    ld128(align16(sp0 + 32u), c.r[v1]);
    st128(align16(reg(c, s0) + 464u), c.r[v1]);
    st8(reg(c, s0) + 424u, u8(0u));
    c.budget -= 9;
    st32(reg(c, s0) + 416u, 0u);
    c.r[ra].d[0] = ld64(sp0 + 16u);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 4;
    RETURN_FRAME(48);
}

// FUN_00198B20: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_set_player_model_color_00198B20(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    c.r[a3].d[0] = c.r[a1].d[0] & 65535ull;
    st64(sp0, c.r[ra].d[0]);
    li(c, a1, reg(c, a3) << 1);
    c.r[t2].sd[0] = i16(ld16(reg(c, gp) - 32536u));
    li(c, v1, reg(c, a1) + sp0);
    c.r[t1].sd[0] = i16(ld16(reg(c, gp) - 32534u));
    c.r[t0].sd[0] = i16(ld16(reg(c, gp) - 32532u));
    st16(sp0 + 40u, u16(reg(c, t2)));
    st16(sp0 + 42u, u16(reg(c, t1)));
    st16(sp0 + 44u, u16(reg(c, t0)));
    c.r[v1].d[0] = ld16(reg(c, v1) + 40u);
    c.budget -= 14;
    if (c.r[v1].d[0] == 0ull) {
        ld128(align16(reg(c, a2)), c.r[v1]);
        li(c, v0, reg(c, a3) << 2);
        li(c, v0, reg(c, v0) + reg(c, a0));
        st32(sp0 + 16u, 0u);
        c.r[a0].sd[0] = sx(f32(1.0f));
        st32(sp0 + 20u, 0u);
        st32(sp0 + 28u, reg(c, a0));
        st32(sp0 + 24u, 0u);
        st128(align16(sp0 + 16u), c.r[v1]);
        li(c, a0, ld32(reg(c, v0) + 1352u));
        li(c, t9, ld32(reg(c, a0) + 56u));
        li(c, t9, ld32(reg(c, t9) + 148u));
        c.budget -= 14;
        li(c, a1, sp0 + 16u); VCALL(0x00198BB4u);
        c.budget -= 2;
        YIELD_AT(0x00198B74u);
    } else {
        li(c, v1, reg(c, a1) + reg(c, a3));
        ld128(align16(reg(c, a2)), c.r[a2]);
        li(c, a1, reg(c, v1) << 8);
        li(c, v1, ld32(reg(c, a0) + 1332u));
        li(c, v1, reg(c, v1) + reg(c, a1));
        li(c, v1, ld32(reg(c, v1) + 4u));
        st128(align16(reg(c, v1) + 224u), c.r[a2]);
        c.budget -= 7;
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0);
    c.budget -= 2;
    RETURN_FRAME(48);
}

// FUN_00198BD0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 159920, 17BD90, 198E10, 198E70, 3189D0, 3229D0, 322CE0. Evidencia: traduccion. Confianza: baja.
bool menu_node_build_rotation_from_angles_00198BD0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 448u); sp0 = reg(c, sp);
    st64(sp0 + 80u, c.r[ra].d[0]);
    st128(align16(sp0 + 64u), c.r[s3]);
    st128(align16(sp0 + 48u), c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 32u), c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 16u), c.r[s0]);
    c.r[s1].d[0] = c.r[a2].d[0];
    st32(sp0, c.f[20]);
    li(c, a0, sp0 + 368u);
    c.budget -= 13;
    c.f[20] = c.f[12]; CALL(fn::mat4_set_identity_00322CE0, 0x00198C04u);
    c.r[v0].sd[0] = i8(ld8(reg(c, gp) - 29096u));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].sd[0] = sx(0x00460000u);
        c.r[v1].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 23248u, 0u);
        c.r[a0].sd[0] = sx(f32(1.0f));
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v1) + 23252u, 0u);
        st32(reg(c, v0) + 23256u, 0u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 23260u, reg(c, a0));
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 23264u, 0u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 23268u, 0u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 23272u, 0u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 23276u, reg(c, a0));
        c.r[v0].sd[0] = sx(0xBE4C0000u);
        c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;  // = -0.2f
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 23280u, reg(c, v1));
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 23284u, 0u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 23288u, 0u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 23292u, reg(c, a0));
        li(c, v0, 1u);
        c.budget -= 30;
        st8(reg(c, gp) - 29096u, u8(reg(c, v0)));
        YIELD_AT(0x00198C10u);
    }
    c.budget -= 2;
    li(c, a0, sp0 + 288u); CALL(fn::object_set_identity_return_self_0017BD90, 0x00198C18u);
    c.budget -= 2;
    li(c, a0, sp0 + 288u); CALL(fn::identity_return_self_00198E70, 0x00198C20u);
    c.r[s0].d[0] = c.r[s2].d[0] & 65535ull;
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, v0, reg(c, v0) + 23248u);
    li(c, v1, reg(c, s0) << 4);
    li(c, a0, sp0 + 288u);
    c.budget -= 7;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::mat4_build_from_angles_a_003229D0, 0x00198C3Cu);
    li(c, a0, sp0 + 224u);
    li(c, a1, sp0 + 288u);
    c.budget -= 4;
    li(c, a2, sp0 + 368u); CALL(fn::math_matrix_multiply_twice_in_place_00198E10, 0x00198C4Cu);
    li(c, a0, sp0 + 368u);
    c.budget -= 3;
    li(c, a1, sp0 + 224u); CALL(fn::mat4_copy_plain_00159920, 0x00198C58u);
    c.r[v0].d[0] = c.r[s0].d[0];
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(f32(1.0f));
        li(c, a0, sp0 + 160u);
        st32(sp0 + 364u, reg(c, v0));
        st32(sp0 + 356u, c.f[20]);
        st32(sp0 + 352u, 0u);
        c.budget -= 7;
        st32(sp0 + 360u, 0u); CALL(fn::object_set_identity_return_self_0017BD90, 0x00198DB0u);
        c.budget -= 2;
        li(c, a0, sp0 + 160u); CALL(fn::identity_return_self_00198E70, 0x00198DB8u);
        li(c, a0, sp0 + 160u);
        c.budget -= 3;
        li(c, a1, sp0 + 352u); CALL(fn::mat4_build_from_angles_a_003229D0, 0x00198DC4u);
        li(c, a0, sp0 + 96u);
        li(c, a1, sp0 + 160u);
        c.budget -= 4;
        li(c, a2, sp0 + 368u); CALL(fn::math_matrix_multiply_twice_in_place_00198E10, 0x00198DD4u);
        li(c, a0, sp0 + 368u);
        c.budget -= 3;
        li(c, a1, sp0 + 96u); CALL(fn::mat4_copy_plain_00159920, 0x00198DE0u);
        c.budget -= 2;
        c.r[a2].sd[0] = i16(ld16(reg(c, gp) - 32536u));
        YIELD_AT(0x00198C68u);
    } else {
        c.r[a2].sd[0] = i16(ld16(reg(c, gp) - 32536u));
        c.budget -= 1;
    }
    li(c, v1, reg(c, s0) << 1);
    c.r[a1].sd[0] = i16(ld16(reg(c, gp) - 32534u));
    li(c, v0, reg(c, v1) + sp0);
    c.r[a0].sd[0] = i16(ld16(reg(c, gp) - 32532u));
    st16(sp0 + 440u, u16(reg(c, a2)));
    st16(sp0 + 442u, u16(reg(c, a1)));
    st16(sp0 + 444u, u16(reg(c, a0)));
    c.r[v0].d[0] = ld16(reg(c, v0) + 440u);
    c.budget -= 10;
    if (c.r[v0].d[0] == 0ull) {
        ld128(align16(reg(c, s1)), c.r[a0]);
        li(c, v0, reg(c, s0) << 2);
        li(c, v1, reg(c, v0) + reg(c, s3));
        ld128(align16(sp0 + 368u), c.r[v0]);
        st128(align16(sp0 + 416u), c.r[a0]);
        li(c, v1, ld32(reg(c, v1) + 1352u));
        st128(align16(reg(c, v1) + 64u), c.r[v0]);
        li(c, a0, reg(c, v1) + 64u);
        ld128(align16(sp0 + 384u), c.r[v0]);
        st128(align16(reg(c, v1) + 80u), c.r[v0]);
        ld128(align16(sp0 + 400u), c.r[v0]);
        st128(align16(reg(c, v1) + 96u), c.r[v0]);
        ld128(align16(sp0 + 416u), c.r[v0]);
        c.budget -= 15;
        st128(align16(reg(c, v1) + 112u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00198CCCu);
        c.budget -= 2;
    } else {
        li(c, v0, reg(c, v1) + reg(c, s0));
        ld128(align16(reg(c, s1)), c.r[v1]);
        li(c, a0, reg(c, v0) << 8);
        ld128(align16(sp0 + 368u), c.r[v0]);
        st128(align16(sp0 + 416u), c.r[v1]);
        li(c, v1, ld32(reg(c, s3) + nodo_menu_rotado::tabla_entradas));
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, a0, ld32(reg(c, v1) + 4u));
        st128(align16(reg(c, a0)), c.r[v0]);
        ld128(align16(sp0 + 384u), c.r[v0]);
        st128(align16(reg(c, a0) + 16u), c.r[v0]);
        ld128(align16(sp0 + 400u), c.r[v0]);
        st128(align16(reg(c, a0) + 32u), c.r[v0]);
        ld128(align16(sp0 + 416u), c.r[v0]);
        c.budget -= 16;
        st128(align16(reg(c, a0) + 48u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00198D14u);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 80u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 7;
    RETURN_FRAME(448);
}

// FUN_00198EA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 322CE0. Evidencia: traduccion. Confianza: baja.
bool menu_build_identity_matrix_with_offsets_00198EA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 176u); sp0 = reg(c, sp);
    c.r[a2].d[0] = c.r[a2].d[0] & 65535ull;
    st64(sp0 + 32u, c.r[ra].d[0]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[t1].sd[0] = i16(ld16(reg(c, gp) - 32536u));
    c.r[s0].d[0] = c.r[a0].d[0];
    c.r[t0].sd[0] = i16(ld16(reg(c, gp) - 32534u));
    li(c, a0, reg(c, a2) << 1);
    c.r[a3].sd[0] = i16(ld16(reg(c, gp) - 32532u));
    li(c, v1, reg(c, a0) + sp0);
    st16(sp0 + 168u, u16(reg(c, t1)));
    st16(sp0 + 170u, u16(reg(c, t0)));
    st16(sp0 + 172u, u16(reg(c, a3)));
    c.r[v1].d[0] = ld16(reg(c, v1) + 168u);
    c.budget -= 17;
    if (c.r[v1].d[0] == 0ull) {
        li(c, v0, reg(c, a2) << 2);
        li(c, a0, sp0 + 64u);
        li(c, v0, reg(c, v0) + reg(c, a1));
        li(c, v0, ld32(reg(c, v0) + 1352u));
        c.budget -= 6;
        li(c, s1, reg(c, v0) + 64u); CALL(fn::mat4_set_identity_00322CE0, 0x00198F38u);
        ld128(align16(reg(c, s1)), c.r[v1]);
        li(c, a0, sp0 + 64u);
        st128(align16(reg(c, a0)), c.r[v1]);
        ld128(align16(reg(c, s1) + 16u), c.r[v1]);
        st128(align16(reg(c, a0) + 16u), c.r[v1]);
        ld128(align16(reg(c, s1) + 32u), c.r[v1]);
        st128(align16(reg(c, a0) + 32u), c.r[v1]);
        ld128(align16(reg(c, s1) + 48u), c.r[v1]);
        st128(align16(reg(c, a0) + 48u), c.r[v1]);
        ld128(align16(sp0 + 112u), c.r[v1]);
        c.budget -= 12;
        st128(align16(sp0 + 144u), c.r[v1]);
        YIELD_AT(0x00198F00u);
    } else {
        li(c, v1, ld32(reg(c, a1) + 1332u));
        li(c, a0, reg(c, a0) + reg(c, a2));
        li(c, a0, reg(c, a0) << 8);
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, ld32(reg(c, v1) + 4u));
        ld128(align16(reg(c, v1) + 48u), c.r[v1]);
        st128(align16(sp0 + 144u), c.r[v1]);
        c.budget -= 7;
    }
    st32(reg(c, s0), 0u);
    c.r[v1].sd[0] = sx(f32(1.0f));
    st32(reg(c, s0) + 4u, 0u);
    st32(reg(c, s0) + 8u, 0u);
    st32(reg(c, s0) + 12u, reg(c, v1));
    ld128(align16(sp0 + 144u), c.r[v1]);
    c.budget -= 8;
    st128(align16(reg(c, s0)), c.r[v1]);
    c.r[ra].d[0] = ld64(sp0 + 32u);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 5;
    RETURN_FRAME(176);
}

// FUN_0019AB10: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100270, 100380, 100400, 100480, 100590, 1022A0, 1363C0, 136940, 136ED0, 137320, 13D0A0, 14AC40, 14AD90, 14CD50, 14D5C0, 14D7B0, 14D940, 153FE0, 154110, 154CD0, 154D40, 158B80, 158BA0, 1597F0, 15E640, 15E800, 15E850, 15E9E0, 163F60, 188A10, 188AC0, 188F20, 189000, 189070, 1892C0, 19C5E0, 19CB60, 19D000, 1CC980, 1CCB90, 1CCFA0, 1CE930, 1CEA60, 1CF210, 1CF3B0, 1CF5B0, 25D510, 2B7680, 3526C0, 3526F0, 362350, 362360, 362D40, 3BD460, 3BD470, 3BD480; 59 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool character_select_update_0019AB10(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 432u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[v1].d[0] = ld16(reg(c, a0));
    c.r[s0].d[0] = c.r[a0].d[0];
    li(c, a0, 404u);
    c.budget -= 16;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019BE5C; } }
    li(c, a0, 403u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019BE4C; } }
    li(c, a0, 402u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019BE4C; } }
    li(c, a0, 401u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019BDD0; } }
    li(c, a0, 400u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        li(c, a0, ld32(reg(c, s0) + 60u));
        c.budget -= 3;
        { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_0019BED0; } }
        li(c, v1, 1000u);
        st16(reg(c, a0), u16(reg(c, v1)));
        c.r[v1].d[0] = ld16(reg(c, s0));
        li(c, v1, reg(c, v1) + 1u);
        c.budget -= 6;
        { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    li(c, a0, 302u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019BD18; } }
    li(c, a0, 301u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        c.r[v0].sd[0] = sx(0x00510000u);
        c.r[v1].sd[0] = sx(0x3E190000u);
        c.f[0] = ld32(reg(c, v0) + 5904u);
        c.r[v1].d[0] = c.r[v1].d[0] | 39322ull;  // = 0.15f
        c.f[1] = reg(c, v1);
        li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla));
        c.budget -= 8;
        c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(fn::screen_fade_update_00188AC0, 0x0019BCE8u);
        c.budget -= 2;
        li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla)); CALL(fn::screen_fade_is_done_00188A10, 0x0019BCF0u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0019BED0; } }
        li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        c.budget -= 3;
        li(c, a0, ld32(reg(c, v0) + 1400u)); CALL(fn::set_half_at_0_to_1000_00362350, 0x0019BD04u);
        st8(reg(c, s0) + pantalla_seleccion_personaje::bandera_resultado, u8(0u));
        c.r[v1].d[0] = ld16(reg(c, s0));
        li(c, v1, reg(c, v1) + 1u);
        c.budget -= 5;
        { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    li(c, a0, 300u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019BC34; } }
    li(c, a0, 200u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019BBFC; } }
    li(c, a0, 51u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
        li(c, t9, ld32(reg(c, t9) + 24u));
        c.budget -= 4;
        li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019BBC0u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
        li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
        li(c, t9, ld32(reg(c, t9) + 28u));
        c.budget -= 4;
        li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019BBD8u);
        li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        c.budget -= 3;
        li(c, a0, ld32(reg(c, v0) + 1404u)); CALL(fn::relocate_entry_table_offsets_to_pointers_0025D510, 0x0019BBE4u);
        li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        li(c, a1, 1u);
        li(c, v1, 200u);
        st8(reg(c, a0) + 1408u, u8(reg(c, a1)));
        c.budget -= 6;
        { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    li(c, a0, 50u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
        li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo);
        li(c, t9, ld32(reg(c, t9) + 12u));
        c.budget -= 5;
        li(c, a1, 2421u); VCALL(0x0019BB60u);
        li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
        li(c, t9, ld32(reg(c, t9) + 32u));
        c.budget -= 4;
        li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019BB70u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::operator_new_array_00100480, 0x0019BB78u);
        li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo);
        c.r[a2].d[0] = 0ull;
        st32(reg(c, v1) + 1404u, reg(c, v0));
        li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
        li(c, a1, ld32(reg(c, v0) + 1404u));
        li(c, t9, ld32(reg(c, t9) + 20u));
        c.budget -= 10;
        c.r[a3].d[0] = 0ull; VCALL(0x0019BBA0u);
        c.r[v1].d[0] = ld16(reg(c, s0));
        li(c, v1, reg(c, v1) + 1u);
        c.budget -= 4;
        { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    li(c, a0, 32u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019BA84; } }
    li(c, a0, 31u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019BA3C; } }
    li(c, a0, 30u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B9E0; } }
    li(c, a0, 25u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B9A8; } }
    li(c, a0, 24u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B920; } }
    li(c, a0, 23u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        c.r[v0].sd[0] = sx(0x00510000u);
        c.f[12] = ld32(reg(c, v0) + 5904u);
        c.budget -= 4;
        li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla)); CALL(fn::screen_fade_update_00188AC0, 0x0019B8ECu);
        c.budget -= 2;
        li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla)); CALL(fn::screen_fade_is_done_00188A10, 0x0019B8F4u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0019BED0; } }
        li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla));
        li(c, t9, ld32(reg(c, a0) + 388u));
        li(c, t9, ld32(reg(c, t9) + 12u));
        c.budget -= 5;
        VCALL(0x0019B910u);
        c.r[v1].d[0] = ld16(reg(c, s0));
        li(c, v1, reg(c, v1) + 1u);
        c.budget -= 4;
        { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    li(c, a0, 22u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B888; } }
    li(c, a0, 21u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B7F0; } }
    li(c, a0, 20u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B7B0; } }
    li(c, a0, 19u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B6EC; } }
    li(c, a0, 18u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B654; } }
    li(c, a0, 17u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B4D8; } }
    li(c, a0, 16u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B450; } }
    li(c, a0, 15u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
        li(c, t9, ld32(reg(c, t9) + 24u));
        c.budget -= 4;
        li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019B420u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
        li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
        li(c, t9, ld32(reg(c, t9) + 28u));
        c.budget -= 4;
        li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019B438u);
        c.budget -= 2;
        CALL(fn::set_global_object_word_68_two_003BD470, 0x0019B440u);
        c.r[v1].d[0] = ld16(reg(c, s0));
        li(c, v1, reg(c, v1) + 1u);
        c.budget -= 4;
        { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    li(c, a0, 14u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        li(c, v0, ld32(reg(c, gp) - gp_::puntero_arreglo_seleccion_personaje));
        c.budget -= 3;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0019C36C; } }
        c.budget -= 2;
        CALL(fn::set_global_object_word_68_two_003BD470, 0x0019B400u);
        c.r[v1].d[0] = ld16(reg(c, s0));
        li(c, v1, reg(c, v1) + 2u);
        c.budget -= 4;
        { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    li(c, a0, 13u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        c.r[v0].d[0] = ld16(reg(c, s0) + pantalla_seleccion_personaje::indice_jugador);
        li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a0, ld32(reg(c, v0) + 1352u));
        li(c, t9, ld32(reg(c, a0) + 56u));
        li(c, t9, ld32(reg(c, t9) + 120u));
        c.budget -= 9;
        VCALL(0x0019B3CCu);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
        c.r[a0].d[0] = ld16(reg(c, s0) + pantalla_seleccion_personaje::indice_jugador);
        li(c, v1, 11u);
        li(c, a0, reg(c, a0) + 1u);
        st16(reg(c, s0) + pantalla_seleccion_personaje::indice_jugador, u16(reg(c, a0)));
        c.budget -= 6;
        { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    li(c, a0, 12u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        c.r[v0].d[0] = ld16(reg(c, s0) + pantalla_seleccion_personaje::indice_jugador);
        li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a0, ld32(reg(c, v0) + 1352u));
        li(c, t9, ld32(reg(c, a0) + 56u));
        li(c, t9, ld32(reg(c, t9) + 120u));
        c.budget -= 9;
        VCALL(0x0019B370u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
        c.r[v0].d[0] = ld16(reg(c, s0) + pantalla_seleccion_personaje::indice_jugador);
        c.r[a1].d[0] = 0ull;
        li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a0, ld32(reg(c, v0) + 1352u));
        c.budget -= 8;
        li(c, a2, 1u); CALL(fn::stage_load_cells_and_request_file_00163F60, 0x0019B398u);
        c.r[v1].d[0] = ld16(reg(c, s0));
        li(c, v1, reg(c, v1) + 1u);
        c.budget -= 4;
        { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    li(c, a0, 11u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B310; } }
    li(c, a0, 10u);
    c.budget -= 3;
    if (c.r[v1].d[0] != c.r[a0].d[0]) {
        li(c, a0, 3u);
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[a0].d[0]) {
            li(c, a0, 2u);
            c.budget -= 3;
            if (c.r[v1].d[0] != c.r[a0].d[0]) {
                li(c, a0, 1u);
                c.budget -= 3;
                if (c.r[v1].d[0] != c.r[a0].d[0]) {
                    c.budget -= 2;
                    if (c.r[v1].d[0] != 0ull) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[v1].d[0] = ld8(reg(c, s0) + pantalla_seleccion_personaje::bandera_resultado);  if (t) { goto L_0019BED4; } }
                    }
                    c.budget -= 2;
                    CALL(fn::copy_loading_flag_003BD480, 0x0019ACE8u);
                    c.budget -= 2;
                    li(c, a0, 72u); CALL(fn::operator_new_00100590, 0x0019ACF0u);
                    c.budget -= 2;
                    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
                        if (!t) {
                            c.budget -= 2;
                            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::sound_bank_construct_001CCFA0, 0x0019AD00u);
                        }
                    }
                    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
                    st32(reg(c, v0) + 1268u, reg(c, s1));
                    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
                    li(c, a0, ld32(reg(c, v0) + 1268u));
                    li(c, t9, ld32(reg(c, a0) + 68u));
                    li(c, t9, ld32(reg(c, t9) + 12u));
                    c.budget -= 8;
                    li(c, a1, 4u); VCALL(0x0019AD20u);
                    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
                    li(c, a1, 8214u);
                    li(c, a0, ld32(reg(c, v0) + 1268u));
                    c.budget -= 5;
                    li(c, a2, 0u - 1u); CALL(fn::stream_object_setup_001CCB90, 0x0019AD34u);
                    li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
                    st32(reg(c, v1) + 1328u, 0u);
                    c.r[v1].d[0] = ld16(reg(c, s0));
                    li(c, v1, reg(c, v1) + 1u);
                    c.budget -= 6;
                    { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
                }
                li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
                c.budget -= 3;
                li(c, a0, ld32(reg(c, v0) + 1268u)); CALL(fn::sound_bank_load_step_return_pending_001CC980, 0x0019AD58u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
                li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
                li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo);
                li(c, t9, ld32(reg(c, t9) + 12u));
                c.budget -= 5;
                li(c, a1, 2422u); VCALL(0x0019AD74u);
                li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
                li(c, t9, ld32(reg(c, t9) + 32u));
                c.budget -= 4;
                li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019AD84u);
                c.budget -= 2;
                c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::memory_alloc_from_global_heap_00100270, 0x0019AD8Cu);
                st32(reg(c, s0) + pantalla_seleccion_personaje::buffer_archivo_temporal, reg(c, v0));
                li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo);
                li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
                c.r[a2].d[0] = 0ull;
                li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_personaje::buffer_archivo_temporal));
                li(c, t9, ld32(reg(c, t9) + 20u));
                c.budget -= 8;
                c.r[a3].d[0] = 0ull; VCALL(0x0019ADACu);
                c.r[v0].d[0] = ld16(reg(c, s0));
                li(c, v0, reg(c, v0) + 1u);
                st16(reg(c, s0), u16(reg(c, v0)));
                c.budget -= 3;
            }
            li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
            li(c, t9, ld32(reg(c, t9) + 24u));
            c.budget -= 4;
            li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019ADC8u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
            li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
            li(c, t9, ld32(reg(c, t9) + 28u));
            c.budget -= 4;
            li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019ADE0u);
            li(c, s1, ld32(reg(c, s0) + pantalla_seleccion_personaje::buffer_archivo_temporal));
            c.budget -= 3;
            li(c, a0, ld32(reg(c, s1) + 8u)); CALL(fn::operator_new_array_00100480, 0x0019ADECu);
            st32(reg(c, s0) + pantalla_seleccion_personaje::datos_descomprimidos_a, reg(c, v0));
            li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_personaje::datos_descomprimidos_a));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::decompress_then_10f6e0_001892C0, 0x0019ADFCu);
            c.budget -= 2;
            li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::buffer_archivo_temporal)); CALL(fn::operator_delete_array_00100380, 0x0019AE04u);
            c.r[a1].sd[0] = sx(0x003E0000u);
            st32(reg(c, s0) + pantalla_seleccion_personaje::buffer_archivo_temporal, 0u);
            li(c, a1, reg(c, a1) - 368u);
            li(c, a0, sp0 + 408u);
            li(c, v1, 7u);
            c.budget -= 5;
            { bool again;
            do {
                c.r[v0].sd[0] = i16(ld16(reg(c, a1)));
                li(c, v1, reg(c, v1) - 1u);
                st16(reg(c, a0), u16(reg(c, v0)));
                li(c, a1, reg(c, a1) + 2u);
                li(c, a0, reg(c, a0) + 2u);
                c.budget -= 7;
                again = c.r[v1].sd[0] > 0;
                if (again) { YIELD_AT(0x0019AE18u); }
            } while (again); }
            c.r[v0].d[0] = ld16(reg(c, gp) - gp_::idioma_textos);
            li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo);
            li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
            li(c, v0, reg(c, v0) << 1);
            li(c, v0, reg(c, v0) + sp0);
            li(c, t9, ld32(reg(c, t9) + 12u));
            c.r[v0].sd[0] = i16(ld16(reg(c, v0) + 408u));
            c.budget -= 9;
            li(c, a1, reg(c, v0) + 2414u); VCALL(0x0019AE58u);
            li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
            li(c, t9, ld32(reg(c, t9) + 32u));
            c.budget -= 4;
            li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019AE68u);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::memory_alloc_from_global_heap_00100270, 0x0019AE70u);
            st32(reg(c, s0) + pantalla_seleccion_personaje::buffer_archivo_temporal, reg(c, v0));
            li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo);
            li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
            c.r[a2].d[0] = 0ull;
            li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_personaje::buffer_archivo_temporal));
            li(c, t9, ld32(reg(c, t9) + 20u));
            c.budget -= 8;
            c.r[a3].d[0] = 0ull; VCALL(0x0019AE90u);
            c.r[v1].d[0] = ld16(reg(c, s0));
            li(c, v1, reg(c, v1) + 1u);
            c.budget -= 4;
            { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
        }
        li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
        li(c, t9, ld32(reg(c, t9) + 24u));
        c.budget -= 4;
        li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019AEB0u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
        li(c, s1, ld32(reg(c, s0) + pantalla_seleccion_personaje::buffer_archivo_temporal));
        c.budget -= 3;
        li(c, a0, ld32(reg(c, s1) + 8u)); CALL(fn::operator_new_array_00100480, 0x0019AEC4u);
        st32(reg(c, s0) + pantalla_seleccion_personaje::datos_descomprimidos_b, reg(c, v0));
        li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_personaje::datos_descomprimidos_b));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::decompress_then_10f6e0_001892C0, 0x0019AED4u);
        c.budget -= 2;
        li(c, a0, 36u); CALL(fn::operator_new_00100590, 0x0019AEDCu);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
            if (t) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::file_request_construct_00154D40, 0x0019BEECu);
                c.r[v0].sd[0] = sx(0x004C0000u);
                li(c, v0, reg(c, v0) - 22960u);
                st32(reg(c, s1) + peticion_archivo::tabla_virtual, reg(c, v0));
                st32(reg(c, s1) + 20u, 0u);
                st32(reg(c, s1) + 24u, 0u);
                st32(reg(c, s1) + 28u, 0u);
                st16(reg(c, s1) + 32u, u16(0u));
                c.budget -= 9;
                st16(reg(c, s1) + 34u, u16(0u));
                YIELD_AT(0x0019AEE4u);
            }
        }
        li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        st32(reg(c, v0) + 8u, reg(c, s1));
        li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        li(c, a0, ld32(reg(c, v0) + 8u));
        c.budget -= 6;
        li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_personaje::datos_descomprimidos_b)); CALL(fn::request_bind_header_00153FE0, 0x0019AEFCu);
        li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
        li(c, t9, ld32(reg(c, t9) + 28u));
        c.budget -= 4;
        li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019AF0Cu);
        c.budget -= 2;
        li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::buffer_archivo_temporal)); CALL(fn::operator_delete_array_00100380, 0x0019AF14u);
        li(c, a0, 36u);
        c.budget -= 3;
        st32(reg(c, s0) + pantalla_seleccion_personaje::buffer_archivo_temporal, 0u); CALL(fn::operator_new_00100590, 0x0019AF20u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
            if (t) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::file_request_construct_00154D40, 0x0019BF18u);
                c.r[v0].sd[0] = sx(0x004C0000u);
                li(c, v0, reg(c, v0) - 22960u);
                st32(reg(c, s1) + peticion_archivo::tabla_virtual, reg(c, v0));
                st32(reg(c, s1) + 20u, 0u);
                st32(reg(c, s1) + 24u, 0u);
                st32(reg(c, s1) + 28u, 0u);
                st16(reg(c, s1) + 32u, u16(0u));
                c.budget -= 9;
                st16(reg(c, s1) + 34u, u16(0u));
                YIELD_AT(0x0019AF28u);
            }
        }
        li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        st32(reg(c, v0) + 4u, reg(c, s1));
        li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        li(c, a0, ld32(reg(c, v0) + 4u));
        c.budget -= 6;
        li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_personaje::datos_descomprimidos_a)); CALL(fn::request_bind_header_00153FE0, 0x0019AF40u);
        li(c, v1, 10u);
        c.budget -= 3;
        { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    c.budget -= 2;
    li(c, a0, 928u); CALL(fn::operator_new_00100590, 0x0019AF54u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (!t) {
            li(c, a1, ld32(reg(c, gp) - gp_::puntero_contexto_grafico));
            c.r[a0].d[0] = c.r[s1].d[0];
            c.budget -= 4;
            li(c, a2, 8192u); CALL(fn::camera_construct_0015E9E0, 0x0019AF6Cu);
        }
    }
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    c.budget -= 3;
    st32(reg(c, v0) + 1280u, reg(c, s1)); CALL(fn::video_mode_screen_height_003526C0, 0x0019AF78u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, s1, c.f[0]);
    c.budget -= 4;
    CALL(fn::get_screen_width_512_float_003526F0, 0x0019AF88u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    st32(sp0 + 348u, reg(c, s1));
    st32(sp0 + 336u, 0u);
    st32(sp0 + 340u, 0u);
    li(c, v0, c.f[0]);
    st32(sp0 + 344u, reg(c, v0));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a0, ld32(reg(c, v0) + 1280u));
    c.budget -= 11;
    li(c, a1, sp0 + 336u); CALL(fn::camera_view_create_frame_sprite_0015E640, 0x0019AFB4u);
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, v0, ld32(reg(c, v0) + 1280u));
    li(c, v0, ld32(reg(c, v0) + 236u));
    st8(reg(c, v0) + 324u, u8(0u));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a0, ld32(reg(c, v0) + 1280u));
    c.budget -= 8;
    li(c, a1, 1u); CALL(fn::camera_view_toggle_sprite_parts_0015E850, 0x0019AFD4u);
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, v1, 1u);
    li(c, a0, 928u);
    li(c, v0, ld32(reg(c, v0) + 1280u));
    c.budget -= 6;
    st8(reg(c, v0) + 228u, u8(reg(c, v1))); CALL(fn::operator_new_00100590, 0x0019AFECu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (!t) {
            li(c, a1, ld32(reg(c, gp) - gp_::puntero_contexto_grafico));
            c.r[a0].d[0] = c.r[s1].d[0];
            c.budget -= 4;
            li(c, a2, 12288u); CALL(fn::camera_construct_0015E9E0, 0x0019B004u);
        }
    }
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    c.budget -= 3;
    st32(reg(c, v0) + 1272u, reg(c, s1)); CALL(fn::video_mode_screen_height_003526C0, 0x0019B010u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, s1, c.f[0]);
    c.budget -= 4;
    CALL(fn::get_screen_width_512_float_003526F0, 0x0019B020u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    st32(sp0 + 332u, reg(c, s1));
    st32(sp0 + 320u, 0u);
    st32(sp0 + 324u, 0u);
    li(c, v0, c.f[0]);
    st32(sp0 + 328u, reg(c, v0));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a0, ld32(reg(c, v0) + 1272u));
    c.budget -= 11;
    li(c, a1, sp0 + 320u); CALL(fn::camera_view_create_frame_sprite_0015E640, 0x0019B04Cu);
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, v0, ld32(reg(c, v0) + 1272u));
    li(c, v0, ld32(reg(c, v0) + 236u));
    st8(reg(c, v0) + 324u, u8(0u));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a0, ld32(reg(c, v0) + 1272u));
    c.budget -= 8;
    li(c, a1, 1u); CALL(fn::camera_view_toggle_sprite_parts_0015E850, 0x0019B06Cu);
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, v1, 1u);
    li(c, a0, 928u);
    li(c, v0, ld32(reg(c, v0) + 1272u));
    c.budget -= 6;
    st8(reg(c, v0) + 228u, u8(reg(c, v1))); CALL(fn::operator_new_00100590, 0x0019B084u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (!t) {
            li(c, a1, ld32(reg(c, gp) - gp_::puntero_contexto_grafico));
            c.r[a0].d[0] = c.r[s1].d[0];
            c.budget -= 4;
            li(c, a2, 12288u); CALL(fn::camera_construct_0015E9E0, 0x0019B09Cu);
        }
    }
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    c.budget -= 3;
    st32(reg(c, v0) + 1276u, reg(c, s1)); CALL(fn::video_mode_screen_height_003526C0, 0x0019B0A8u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, s1, c.f[0]);
    c.budget -= 4;
    CALL(fn::get_screen_width_512_float_003526F0, 0x0019B0B8u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    st32(sp0 + 316u, reg(c, s1));
    st32(sp0 + 304u, 0u);
    st32(sp0 + 308u, 0u);
    li(c, v0, c.f[0]);
    st32(sp0 + 312u, reg(c, v0));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a0, ld32(reg(c, v0) + 1276u));
    c.budget -= 11;
    li(c, a1, sp0 + 304u); CALL(fn::camera_view_create_frame_sprite_0015E640, 0x0019B0E4u);
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, v0, ld32(reg(c, v0) + 1276u));
    li(c, v0, ld32(reg(c, v0) + 236u));
    st8(reg(c, v0) + 324u, u8(0u));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a0, ld32(reg(c, v0) + 1276u));
    c.budget -= 8;
    li(c, a1, 1u); CALL(fn::camera_view_toggle_sprite_parts_0015E850, 0x0019B104u);
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, v1, 1u);
    li(c, v0, ld32(reg(c, v0) + 1276u));
    c.budget -= 5;
    st8(reg(c, v0) + 228u, u8(reg(c, v1))); CALL(fn::get_game_001363C0, 0x0019B118u);
    li(c, v0, ld32(reg(c, v0) + juego::camara_principal));
    li(c, v0, ld32(reg(c, v0) + 236u));
    st8(reg(c, v0) + 324u, u8(0u));
    li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a0, ld32(reg(c, v1) + 1276u));
    li(c, v0, ld32(reg(c, v1) + 4u));
    li(c, a0, reg(c, a0) + 784u);
    li(c, v1, ld32(reg(c, v0) + 24u));
    li(c, v0, ld32(reg(c, v0) + 20u));
    li(c, v0, ld32(reg(c, v0)));
    c.budget -= 12;
    li(c, a1, reg(c, v1) + reg(c, v0)); CALL(fn::camera_rig_set_animation_00158BA0, 0x0019B148u);
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, v0, ld32(reg(c, v0) + 1276u));
    c.budget -= 4;
    li(c, a0, reg(c, v0) + 784u); CALL(fn::reset_rig_and_sample_00158B80, 0x0019B158u);
    c.r[v0].sd[0] = sx(f32(2.0f));
    li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    c.f[1] = reg(c, v0);
    li(c, a0, sp0 + 256u);
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[0] = ld32(reg(c, v0) + 23728u);
    li(c, v0, ld32(reg(c, v1) + 1276u));
    c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    ld128(align16(reg(c, v0) + 800u), c.r[v0]);
    st128(align16(reg(c, v1) + 1296u), c.r[v0]);
    li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, v0, ld32(reg(c, v1) + 1276u));
    ld128(align16(reg(c, v0) + 816u), c.r[v0]);
    st128(align16(reg(c, v1) + 1312u), c.r[v0]);
    li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    ld128(align16(reg(c, a1) + 1312u), c.r[v0]);
    c.budget -= 18;
    st128(align16(sp0 + 240u), c.r[v0]); CALL(fn::menu_vector_scale_into_field_1296_0019D000, 0x0019B1A0u);
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    ld128(align16(sp0 + 256u), c.r[v1]);
    ld128(align16(sp0 + 240u), c.r[v0]);
    li(c, a1, ld32(reg(c, a0) + 1276u));
    st128(align16(reg(c, a1) + 800u), c.r[v1]);
    li(c, a0, reg(c, a1) + 784u);
    st128(align16(reg(c, a1) + 816u), c.r[v0]);
    c.budget -= 9;
    st32(reg(c, a1) + 832u, 0u); CALL(fn::camera_rig_look_at_001597F0, 0x0019B1C4u);
    c.budget -= 2;
    li(c, a0, 16u); CALL(fn::operator_new_00100590, 0x0019B1CCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::construct_0014D940, 0x0019B1DCu);
        }
    }
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a1, 512u);
    c.r[a2].d[0] = c.r[a1].d[0];
    c.r[a3].d[0] = 0ull;
    st32(reg(c, v0) + 1264u, reg(c, s1));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a0, ld32(reg(c, v0) + 1264u));
    c.budget -= 9;
    li(c, t0, 1u); CALL(fn::texture_pair_create_buffers_0014D7B0, 0x0019B200u);
    c.budget -= 2;
    li(c, a0, 104u); CALL(fn::operator_new_00100590, 0x0019B208u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::ms_construct_tables_00362D40, 0x0019B218u);
        }
    }
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    st32(reg(c, v0) + 1400u, reg(c, s1));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a1, ld32(reg(c, v0) + 1400u));
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::task_add_child_00137320, 0x0019B230u);
    c.budget -= 2;
    li(c, a0, 16u); CALL(fn::operator_new_00100590, 0x0019B238u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::construct_0014D940, 0x0019B248u);
        }
    }
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a1, 256u);
    c.r[a2].d[0] = c.r[a1].d[0];
    c.r[a3].d[0] = 0ull;
    st32(reg(c, v0) + 1336u, reg(c, s1));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a0, ld32(reg(c, v0) + 1336u));
    c.budget -= 9;
    li(c, t0, 1u); CALL(fn::texture_pair_create_buffers_0014D7B0, 0x0019B26Cu);
    c.budget -= 2;
    li(c, a0, 2320u); CALL(fn::operator_new_array_00100480, 0x0019B274u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[a2].sd[0] = sx(0x00150000u);
            c.r[a0].d[0] = c.r[s1].d[0];
            li(c, a1, reg(c, a1) - 6016u);
            li(c, a2, reg(c, a2) - 5744u);
            li(c, a3, 768u);
            c.budget -= 8;
            li(c, t0, 3u); CALL(fn::construct_new_array_001022A0, 0x0019BF5Cu);
            c.budget -= 2;
            c.r[s1].d[0] = c.r[v0].d[0];
            YIELD_AT(0x0019B27Cu);
        }
    }
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    c.r[v1].sd[0] = sx(0x00460000u);
    li(c, v1, reg(c, v1) + 23224u);
    c.r[s8].d[0] = 0ull;
    st32(sp0 + 208u, reg(c, v1));
    c.r[s3].d[0] = 0ull;
    c.r[v1].sd[0] = sx(0x00460000u);
    st32(sp0 + 192u, 0u);
    li(c, v1, reg(c, v1) + 23232u);
    st32(sp0 + 160u, 0u);
    st32(sp0 + 176u, reg(c, v1));
    st32(reg(c, a0) + 1332u, reg(c, s1));
    c.budget -= 12;
L_0019B2AC:;
    li(c, v1, ld32(sp0 + 208u));
    c.r[v1].d[0] = ld16(reg(c, v1));
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_0019BF64; } }
    c.budget -= 1;
L_0019B2C0:;
    li(c, v1, ld32(sp0 + 208u));
    li(c, s8, reg(c, s8) + 1u);
    li(c, v1, reg(c, v1) + 2u);
    st32(sp0 + 208u, reg(c, v1));
    li(c, v1, ld32(sp0 + 192u));
    li(c, v1, reg(c, v1) + 768u);
    st32(sp0 + 192u, reg(c, v1));
    li(c, v1, ld32(sp0 + 176u));
    li(c, v1, reg(c, v1) + 2u);
    st32(sp0 + 176u, reg(c, v1));
    li(c, v1, ld32(sp0 + 160u));
    li(c, v1, reg(c, v1) + 100u);
    st32(sp0 + 160u, reg(c, v1));
    c.r[v1].d[0] = c.r[s8].sd[0] < 3ll ? 1ull : 0ull;
    c.budget -= 16;
    { const bool t = c.r[v1].d[0] != 0ull; li(c, s3, reg(c, s3) + 4u);  if (t) { YIELD_AT(0x0019B2ACu); goto L_0019B2AC; } }
    st16(reg(c, s0) + pantalla_seleccion_personaje::indice_jugador, u16(0u));
    c.r[v1].d[0] = ld16(reg(c, s0));
    li(c, v1, reg(c, v1) + 1u);
    st16(reg(c, s0), u16(reg(c, v1)));
    c.budget -= 4;
L_0019B310:;
    c.r[v1].d[0] = ld16(reg(c, s0) + pantalla_seleccion_personaje::indice_jugador);
    c.r[at].d[0] = c.r[v1].sd[0] < 3ll ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[at].d[0] == 0ull) {
        li(c, v1, 14u);
        c.budget -= 3;
        { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { YIELD_AT(0x0019BED0u); goto L_0019BED0; } }
    }
    li(c, a0, reg(c, v1) << 1);
    c.r[v1].sd[0] = sx(0x00460000u);
    li(c, v1, reg(c, v1) + 23240u);
    li(c, v1, reg(c, v1) + reg(c, a0));
    c.r[v1].d[0] = ld16(reg(c, v1));
    c.budget -= 7;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_0019C1CC; } }
    c.r[v1].d[0] = ld16(reg(c, s0) + pantalla_seleccion_personaje::indice_jugador);
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s0) + pantalla_seleccion_personaje::indice_jugador, u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019B450:;
    c.budget -= 2;
    li(c, a0, 36u); CALL(fn::operator_new_00100590, 0x0019B458u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::file_request_construct_00154D40, 0x0019C3D0u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22960u);
            st32(reg(c, s1) + peticion_archivo::tabla_virtual, reg(c, v0));
            st32(reg(c, s1) + 20u, 0u);
            st32(reg(c, s1) + 24u, 0u);
            st32(reg(c, s1) + 28u, 0u);
            st16(reg(c, s1) + 32u, u16(0u));
            c.budget -= 9;
            st16(reg(c, s1) + 34u, u16(0u));
            YIELD_AT(0x0019B460u);
        }
    }
    st32(reg(c, s0) + pantalla_seleccion_personaje::cargador_archivos, reg(c, s1));
    li(c, a1, ld32(reg(c, gp) - gp_::puntero_arreglo_seleccion_personaje));
    c.budget -= 4;
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::cargador_archivos)); CALL(fn::request_bind_header_00153FE0, 0x0019B470u);
    st32(reg(c, s0) + 104u, 0u);
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo);
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 6;
    li(c, a1, 2410u); VCALL(0x0019B488u);
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019B498u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::operator_new_array_00100480, 0x0019B4A0u);
    li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo);
    c.r[a2].d[0] = 0ull;
    st32(reg(c, v1) + 1412u, reg(c, v0));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, a1, ld32(reg(c, v0) + 1412u));
    li(c, t9, ld32(reg(c, t9) + 20u));
    c.budget -= 10;
    c.r[a3].d[0] = 0ull; VCALL(0x0019B4C8u);
    c.r[v1].d[0] = ld16(reg(c, s0));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019B4D8:;
    c.budget -= 2;
    CALL(fn::global_object_u16_is_nonzero_003BD460, 0x0019B4E0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
    c.r[s3].d[0] = 0ull;
    c.budget -= 1;
    for (;;) {
        li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_personaje::cargador_archivos));
        li(c, v0, ld32(reg(c, s0) + 104u));
        li(c, v1, ld32(reg(c, a1) + 20u));
        li(c, a0, reg(c, v0) << 2);
        li(c, v0, ld32(reg(c, a1) + 24u));
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, ld32(reg(c, v1)));
        li(c, s1, reg(c, v0) + reg(c, v1));
        c.budget -= 10;
        li(c, a0, ld32(reg(c, s1) + 8u)); CALL(fn::operator_new_array_00100480, 0x0019B514u);
        li(c, a1, ld32(reg(c, s0) + 104u));
        li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        li(c, a1, reg(c, a1) << 2);
        li(c, v1, reg(c, v1) + reg(c, a1));
        st32(reg(c, v1) + 12u, reg(c, v0));
        li(c, v1, ld32(reg(c, s0) + 104u));
        li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a1, ld32(reg(c, v0) + 12u));
        c.budget -= 12;
        c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::decompress_then_10f6e0_001892C0, 0x0019B544u);
        li(c, v1, ld32(reg(c, s0) + 104u));
        li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, s2, ld32(reg(c, v0) + 12u));
        c.budget -= 7;
        li(c, a0, ld32(reg(c, s2) + 20u)); CALL(fn::operator_new_array_00100480, 0x0019B560u);
        li(c, a0, ld32(reg(c, s0) + 104u));
        li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        li(c, a0, reg(c, a0) << 2);
        li(c, v1, reg(c, v1) + reg(c, a0));
        st32(reg(c, v1) + 404u, reg(c, v0));
        li(c, v1, ld32(reg(c, s0) + 104u));
        li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a0, ld32(reg(c, v0) + 404u));
        c.budget -= 12;
        c.r[a1].d[0] = c.r[s2].d[0]; CALL(fn::gray_palette_0019C5E0, 0x0019B590u);
        c.budget -= 2;
        li(c, a0, 64u); CALL(fn::operator_new_00100590, 0x0019B598u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
            if (!t) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::texture_construct_0014D5C0, 0x0019B5A8u);
            }
        }
        li(c, v1, ld32(reg(c, s0) + 104u));
        li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        c.r[a1].d[0] = c.r[s2].d[0];
        c.r[a3].d[0] = c.r[s2].d[0];
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        st32(reg(c, v0) + 796u, reg(c, s1));
        li(c, v0, ld32(reg(c, s0) + 104u));
        li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, v1) + reg(c, v0));
        li(c, a2, ld32(reg(c, v1) + 1264u));
        li(c, a0, ld32(reg(c, v0) + 796u));
        c.budget -= 15;
        c.r[t0].d[0] = 0ull; CALL(fn::texture_setup_from_tim_header_0014CD50, 0x0019B5E4u);
        li(c, v1, ld32(reg(c, s0) + 104u));
        li(c, v1, reg(c, v1) + 1u);
        st32(reg(c, s0) + 104u, reg(c, v1));
        li(c, a0, ld32(reg(c, s0) + 104u));
        c.r[at].d[0] = c.r[a0].sd[0] < 98ll ? 1ull : 0ull;
        c.budget -= 7;
        if (c.r[at].d[0] != 0ull) {
            li(c, s3, reg(c, s3) + 1u);
            c.r[v1].d[0] = c.r[s3].sd[0] < 98ll ? 1ull : 0ull;
            c.budget -= 4;
            if (c.r[v1].d[0] != 0ull) { YIELD_AT(0x0019B4ECu); continue; }
        }
        break;
    }
    c.r[v1].d[0] = c.r[a0].sd[0] < 98ll ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::cargador_archivos));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32(reg(c, a0) + 16u));
        li(c, t9, ld32(reg(c, t9) + 8u));
        c.budget -= 4;
        li(c, a1, 1u); VCALL(0x0019B638u);
    }
    st32(reg(c, s0) + pantalla_seleccion_personaje::cargador_archivos, 0u);
    c.budget -= 3;
    li(c, a0, ld32(reg(c, gp) - gp_::puntero_arreglo_seleccion_personaje)); CALL(fn::operator_delete_array_00100380, 0x0019B644u);
    st32(reg(c, gp) - gp_::puntero_arreglo_seleccion_personaje, 0u);
    c.r[v0].d[0] = ld16(reg(c, s0));
    li(c, v0, reg(c, v0) + 1u);
    st16(reg(c, s0), u16(reg(c, v0)));
    c.budget -= 4;
L_0019B654:;
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019B664u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 28u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019B67Cu);
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, v0) + 1412u)); CALL(fn::relocate_entry_table_offsets_to_pointers_0025D510, 0x0019B688u);
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo);
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 5;
    li(c, a1, 2402u); VCALL(0x0019B69Cu);
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019B6ACu);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::operator_new_array_00100480, 0x0019B6B4u);
    li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo);
    c.r[a2].d[0] = 0ull;
    st32(reg(c, v1) + 1416u, reg(c, v0));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, a1, ld32(reg(c, v0) + 1416u));
    li(c, t9, ld32(reg(c, t9) + 20u));
    c.budget -= 10;
    c.r[a3].d[0] = 0ull; VCALL(0x0019B6DCu);
    c.r[v1].d[0] = ld16(reg(c, s0));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019B6EC:;
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019B6FCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 28u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019B714u);
    c.r[a1].sd[0] = sx(0x003E0000u);
    li(c, a0, sp0 + 392u);
    li(c, a1, reg(c, a1) - 368u);
    li(c, v1, 7u);
    c.budget -= 4;
    { bool again;
    do {
        c.r[v0].sd[0] = i16(ld16(reg(c, a1)));
        li(c, v1, reg(c, v1) - 1u);
        st16(reg(c, a0), u16(reg(c, v0)));
        li(c, a1, reg(c, a1) + 2u);
        li(c, a0, reg(c, a0) + 2u);
        c.budget -= 7;
        again = c.r[v1].sd[0] > 0;
        if (again) { YIELD_AT(0x0019B724u); }
    } while (again); }
    c.r[v0].d[0] = ld16(reg(c, gp) - gp_::idioma_textos);
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo);
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, v0, reg(c, v0) << 1);
    li(c, v0, reg(c, v0) + sp0);
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.r[v0].sd[0] = i16(ld16(reg(c, v0) + 392u));
    c.budget -= 9;
    li(c, a1, reg(c, v0) + 2406u); VCALL(0x0019B764u);
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019B774u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::operator_new_array_00100480, 0x0019B77Cu);
    li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo);
    c.r[a2].d[0] = 0ull;
    st32(reg(c, v1) + 1420u, reg(c, v0));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, a1, ld32(reg(c, v0) + 1420u));
    li(c, t9, ld32(reg(c, t9) + 20u));
    c.budget -= 10;
    c.r[a3].d[0] = 0ull; VCALL(0x0019B7A4u);
    c.r[v0].d[0] = ld16(reg(c, s0));
    li(c, v0, reg(c, v0) + 1u);
    st16(reg(c, s0), u16(reg(c, v0)));
    c.budget -= 3;
L_0019B7B0:;
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019B7C0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 28u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019B7D8u);
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, v1, 1u);
    st8(reg(c, v0) + 1188u, u8(reg(c, v1)));
    c.r[v0].d[0] = ld16(reg(c, s0));
    li(c, v0, reg(c, v0) + 1u);
    st16(reg(c, s0), u16(reg(c, v0)));
    c.budget -= 6;
L_0019B7F0:;
    c.budget -= 2;
    li(c, a0, 400u); CALL(fn::operator_new_00100590, 0x0019B7F8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[v1].sd[0] = sx(0x004C0000u);
            c.r[v0].sd[0] = sx(f32(1.0f));
            li(c, v1, reg(c, v1) - 11504u);
            li(c, a0, reg(c, s1) + 64u);
            st32(reg(c, s1) + 388u, reg(c, v1));
            li(c, a1, 1u);
            st32(reg(c, s1) + 16u, 0u);
            st32(reg(c, s1) + 20u, 0u);
            st32(reg(c, s1) + 24u, 0u);
            st32(reg(c, s1) + 28u, reg(c, v0));
            st32(reg(c, s1) + 32u, 0u);
            st32(reg(c, s1) + 36u, 0u);
            st32(reg(c, s1) + 40u, 0u);
            st32(reg(c, s1) + 44u, reg(c, v0));
            st32(reg(c, s1) + 48u, 0u);
            st32(reg(c, s1) + 52u, 0u);
            st32(reg(c, s1) + 56u, 0u);
            c.budget -= 19;
            st32(reg(c, s1) + 60u, reg(c, v0)); CALL(fn::sprite_quad_construct_with_vertex_block_0014AD90, 0x0019C440u);
            st32(reg(c, s1) + 368u, 0u);
            st32(reg(c, s1) + 372u, 0u);
            st32(reg(c, s1) + 376u, 0u);
            st32(reg(c, s1) + 380u, 0u);
            c.budget -= 6;
            st8(reg(c, s1) + 384u, u8(0u));
            YIELD_AT(0x0019B800u);
        }
    }
    st32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla, reg(c, s1));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla)); CALL(fn::object_init_rect_from_global_00189070, 0x0019B80Cu);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x0019B814u);
    li(c, a1, ld32(reg(c, v0) + juego::camara_principal));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + camara::gestor_tareas);
        c.budget -= 1;
    }
    c.r[v0].sd[0] = sx(0x00460000u);
    c.r[v1].sd[0] = sx(f32(0.5f));
    c.f[0] = ld32(reg(c, v0) + 21712u);
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla));
    c.f[1] = reg(c, v1);
    c.budget -= 7;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(fn::object_reset_rows_and_notify_00189000, 0x0019B840u);
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    c.f[12] = 0u;
    li(c, a1, ld32(reg(c, v0) + 1416u));
    li(c, a2, ld32(reg(c, v0) + 1420u));
    li(c, a3, ld32(reg(c, v0) + 1272u));
    li(c, t0, ld32(reg(c, v0) + 1276u));
    li(c, t1, ld32(reg(c, v0) + 1264u));
    c.budget -= 9;
    li(c, a0, ld32(reg(c, v0) + 1400u)); CALL(fn::character_select_load_files_add_tasks_00362360, 0x0019B864u);
    li(c, a0, 1u);
    li(c, v0, 0u - 1u);
    st8(reg(c, s0) + pantalla_seleccion_personaje::bandera_resultado, u8(reg(c, a0)));
    c.r[v1].sd[0] = i16(ld16(reg(c, gp) - gp_::indice_seleccion_compartido));
    c.budget -= 6;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        c.budget -= 3;
        st8(reg(c, v0) + 1364u, u8(reg(c, a0)));
        YIELD_AT(0x0019B87Cu);
    }
    c.r[v0].d[0] = ld16(reg(c, s0));
    li(c, v0, reg(c, v0) + 1u);
    st16(reg(c, s0), u16(reg(c, v0)));
    c.budget -= 3;
L_0019B888:;
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x0019B890u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x0019B898u);
    li(c, a0, ld32(reg(c, v0) + juego::reproductor_flujos));
    c.r[a1].sd[0] = sx(0x00460000u);
    c.budget -= 4;
    li(c, a1, reg(c, a1) + 24976u); CALL(fn::play_file_by_name_001CEA60, 0x0019B8A8u);
    li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    st32(reg(c, v1) + 1368u, reg(c, v0));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    c.budget -= 5;
    li(c, s2, ld32(reg(c, v0) + 1368u)); CALL(fn::get_game_001363C0, 0x0019B8BCu);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x0019B8C4u);
    c.budget -= 2;
    { const bool t = c.r[s2].sd[0] >= 0; li(c, s1, ld32(reg(c, v0) + juego::reproductor_flujos));
        if (t) {
            c.r[v0].sd[0] = sx(f32(1.0f));
            c.r[a0].d[0] = c.r[s1].d[0];
            c.f[12] = reg(c, v0);
            c.budget -= 5;
            c.r[a1].d[0] = c.r[s2].d[0]; CALL(fn::stream_set_volume_scaled_001CE930, 0x0019C478u);
            li(c, v0, ld32(reg(c, s1) + 4u));
            li(c, v1, reg(c, s2) << 2);
            li(c, v1, reg(c, v1) + reg(c, s2));
            li(c, a1, 1u);
            li(c, v1, reg(c, v1) << 3);
            c.f[12] = 0u;
            c.budget -= 8;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::stream_fade_001CF5B0, 0x0019C498u);
            c.budget -= 2;
            c.r[v1].d[0] = ld16(reg(c, s0));
            YIELD_AT(0x0019B8D0u);
        } else {
            c.r[v1].d[0] = ld16(reg(c, s0));
            c.budget -= 1;
        }
    }
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019B920:;
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla));
    li(c, a0, ld32(reg(c, v0) + 76u));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 6;
    VCALL(0x0019B938u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0019BED0; } }
    li(c, s1, ld32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla));
    li(c, t9, ld32(reg(c, s1) + 72u));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 5;
    li(c, a0, reg(c, s1) + 64u); VCALL(0x0019B954u);
    st8(reg(c, s1) + 384u, u8(0u));
    li(c, s1, ld32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla));
    c.budget -= 4;
    if (c.r[s1].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x004C0000u);
        li(c, v0, reg(c, v0) - 11504u);
        st32(reg(c, s1) + 388u, reg(c, v0));
        li(c, t9, ld32(reg(c, s1) + 72u));
        li(c, t9, ld32(reg(c, t9) + 24u));
        c.budget -= 7;
        li(c, a0, reg(c, s1) + 64u); VCALL(0x0019B980u);
        li(c, a0, reg(c, s1) + 64u);
        li(c, a1, 0u - 1u);
        c.budget -= 4;
        st8(reg(c, s1) + 384u, u8(0u)); CALL(fn::destruct_0014AC40, 0x0019B990u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::operator_delete_00100400, 0x0019B998u);
    }
    st32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla, 0u);
    li(c, v1, 25u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019B9A8:;
    c.budget -= 2;
    li(c, a0, 104u); CALL(fn::operator_new_00100590, 0x0019B9B0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[a0].d[0] = c.r[s1].d[0];
            c.budget -= 3;
            li(c, a1, 1536u); CALL(fn::task_construct_00136ED0, 0x0019C4ACu);
            c.r[v0].sd[0] = sx(0x004C0000u);
            c.r[v1].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 9856u);
            li(c, v1, reg(c, v1) - 9848u);
            st32(reg(c, s1) + tarea_base::tabla_virtual_terciaria, reg(c, v0));
            c.r[v0].sd[0] = sx(0x004C0000u);
            st32(reg(c, s1) + tarea_base::tabla_virtual_secundaria, reg(c, v1));
            li(c, v0, reg(c, v0) - 9836u);
            st32(reg(c, s1) + tarea_base::tabla_virtual, reg(c, v0));
            st32(reg(c, s1) + 68u, 0u);
            st32(reg(c, s1) + 72u, 0u);
            st32(reg(c, s1) + 76u, 0u);
            st32(reg(c, s1) + 80u, 0u);
            st32(reg(c, s1) + 84u, 0u);
            st32(reg(c, s1) + 60u, 0u);
            c.budget -= 17;
            st32(reg(c, s1) + 64u, 0u);
            YIELD_AT(0x0019B9B8u);
        }
    }
    st32(reg(c, s0) + 60u, reg(c, s1));
    li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, v0, ld32(reg(c, s0) + 60u));
    st32(reg(c, v0) + 92u, 0u);
    st32(reg(c, v0) + 88u, reg(c, v1));
    li(c, a1, ld32(reg(c, s0) + 60u));
    c.budget -= 8;
    c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::task_add_child_00137320, 0x0019B9D8u);
    li(c, v0, 30u);
    st16(reg(c, s0), u16(reg(c, v0)));
    c.budget -= 2;
L_0019B9E0:;
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo);
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 5;
    li(c, a1, 2420u); VCALL(0x0019B9F4u);
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019BA04u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::memory_alloc_from_global_heap_00100270, 0x0019BA0Cu);
    st32(reg(c, s0) + pantalla_seleccion_personaje::buffer_archivo_temporal, reg(c, v0));
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo);
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    c.r[a2].d[0] = 0ull;
    li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_personaje::buffer_archivo_temporal));
    li(c, t9, ld32(reg(c, t9) + 20u));
    c.budget -= 8;
    c.r[a3].d[0] = 0ull; VCALL(0x0019BA2Cu);
    c.r[v1].d[0] = ld16(reg(c, s0));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019BA3C:;
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019BA4Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
    c.budget -= 2;
    li(c, a0, 36u); CALL(fn::operator_new_00100590, 0x0019BA5Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::file_request_construct_00154D40, 0x0019C4F8u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22960u);
            st32(reg(c, s1) + peticion_archivo::tabla_virtual, reg(c, v0));
            st32(reg(c, s1) + 20u, 0u);
            st32(reg(c, s1) + 24u, 0u);
            st32(reg(c, s1) + 28u, 0u);
            st16(reg(c, s1) + 32u, u16(0u));
            c.budget -= 9;
            st16(reg(c, s1) + 34u, u16(0u));
            YIELD_AT(0x0019BA64u);
        }
    }
    st32(reg(c, s0) + pantalla_seleccion_personaje::cargador_archivos, reg(c, s1));
    li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_personaje::buffer_archivo_temporal));
    c.budget -= 4;
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::cargador_archivos)); CALL(fn::request_bind_header_00153FE0, 0x0019BA74u);
    st32(reg(c, s0) + 104u, 0u);
    c.r[v0].d[0] = ld16(reg(c, s0));
    li(c, v0, reg(c, v0) + 1u);
    st16(reg(c, s0), u16(reg(c, v0)));
    c.budget -= 4;
L_0019BA84:;
    li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_personaje::cargador_archivos));
    li(c, v0, ld32(reg(c, s0) + 104u));
    li(c, v1, ld32(reg(c, a1) + 20u));
    li(c, a0, reg(c, v0) << 2);
    li(c, v0, ld32(reg(c, a1) + 24u));
    li(c, v1, reg(c, v1) + reg(c, a0));
    li(c, v1, ld32(reg(c, v1)));
    li(c, s1, reg(c, v0) + reg(c, v1));
    c.budget -= 10;
    li(c, a0, ld32(reg(c, s1) + 8u)); CALL(fn::operator_new_array_00100480, 0x0019BAACu);
    li(c, a1, ld32(reg(c, s0) + 104u));
    li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a1, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a1));
    st32(reg(c, v1) + 1192u, reg(c, v0));
    li(c, v1, ld32(reg(c, s0) + 104u));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, a1, ld32(reg(c, v0) + 1192u));
    c.budget -= 12;
    c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::decompress_then_10f6e0_001892C0, 0x0019BADCu);
    li(c, v1, ld32(reg(c, s0) + 104u));
    li(c, v1, reg(c, v1) + 1u);
    st32(reg(c, s0) + 104u, reg(c, v1));
    li(c, v1, ld32(reg(c, s0) + 104u));
    c.r[v1].d[0] = c.r[v1].sd[0] < 17ll ? 1ull : 0ull;
    c.budget -= 7;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::cargador_archivos));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32(reg(c, a0) + 16u));
        li(c, t9, ld32(reg(c, t9) + 8u));
        c.budget -= 4;
        li(c, a1, 1u); VCALL(0x0019BB14u);
    }
    st32(reg(c, s0) + pantalla_seleccion_personaje::cargador_archivos, 0u);
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::buffer_archivo_temporal)); CALL(fn::operator_delete_array_00100380, 0x0019BB20u);
    st32(reg(c, s0) + pantalla_seleccion_personaje::buffer_archivo_temporal, 0u);
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 28u));
    c.budget -= 5;
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019BB34u);
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a1, 1u);
    li(c, v1, 50u);
    st8(reg(c, a0) + 1260u, u8(reg(c, a1)));
    c.budget -= 6;
    { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019BBFC:;
    li(c, v1, ld32(reg(c, s0) + 60u));
    li(c, a0, ld32(reg(c, v1) + 92u));
    c.budget -= 4;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_0019BED0; } }
    li(c, v1, 2u);
    c.budget -= 3;
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        c.budget -= 2;
        st32(reg(c, s0) + 124u, reg(c, v1));
    } else {
        li(c, v1, 1u);
        st32(reg(c, s0) + 124u, reg(c, v1));
        c.budget -= 2;
    }
    li(c, v1, 300u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019BC34:;
    c.r[v0].sd[0] = sx(f32(3.0f));
    st32(sp0 + 428u, reg(c, v0));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    c.budget -= 5;
    li(c, s1, ld32(reg(c, v0) + 1368u)); CALL(fn::get_game_001363C0, 0x0019BC48u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x0019BC50u);
    c.budget -= 2;
    { const bool t = c.r[s1].sd[0] < 0; li(c, v0, ld32(reg(c, v0) + juego::reproductor_flujos));
        if (!t) {
            li(c, v0, ld32(reg(c, v0) + 4u));
            li(c, v1, reg(c, s1) << 2);
            li(c, v1, reg(c, v1) + reg(c, s1));
            li(c, a1, sp0 + 428u);
            li(c, v1, reg(c, v1) << 3);
            c.budget -= 7;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::update_fade_001CF3B0, 0x0019BC74u);
        }
    }
    c.budget -= 2;
    li(c, a0, 400u); CALL(fn::operator_new_00100590, 0x0019BC7Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[v1].sd[0] = sx(0x004C0000u);
            c.r[v0].sd[0] = sx(f32(1.0f));
            li(c, v1, reg(c, v1) - 11504u);
            li(c, a0, reg(c, s1) + 64u);
            st32(reg(c, s1) + 388u, reg(c, v1));
            li(c, a1, 1u);
            st32(reg(c, s1) + 16u, 0u);
            st32(reg(c, s1) + 20u, 0u);
            st32(reg(c, s1) + 24u, 0u);
            st32(reg(c, s1) + 28u, reg(c, v0));
            st32(reg(c, s1) + 32u, 0u);
            st32(reg(c, s1) + 36u, 0u);
            st32(reg(c, s1) + 40u, 0u);
            st32(reg(c, s1) + 44u, reg(c, v0));
            st32(reg(c, s1) + 48u, 0u);
            st32(reg(c, s1) + 52u, 0u);
            st32(reg(c, s1) + 56u, 0u);
            c.budget -= 19;
            st32(reg(c, s1) + 60u, reg(c, v0)); CALL(fn::sprite_quad_construct_with_vertex_block_0014AD90, 0x0019C568u);
            st32(reg(c, s1) + 368u, 0u);
            st32(reg(c, s1) + 372u, 0u);
            st32(reg(c, s1) + 376u, 0u);
            st32(reg(c, s1) + 380u, 0u);
            c.budget -= 6;
            st8(reg(c, s1) + 384u, u8(0u));
            YIELD_AT(0x0019BC84u);
        }
    }
    st32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla, reg(c, s1));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla)); CALL(fn::object_init_rect_from_global_00189070, 0x0019BC90u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x0019BC98u);
    li(c, a1, ld32(reg(c, v0) + juego::camara_principal));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + camara::gestor_tareas);
        c.budget -= 1;
    }
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[12] = ld32(reg(c, v0) + 21712u);
    c.budget -= 4;
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla)); CALL(fn::screen_fade_start_00188F20, 0x0019BCB8u);
    c.r[v1].d[0] = ld16(reg(c, s0));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019BD18:;
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x0019BD20u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x0019BD28u);
    li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a0, ld32(reg(c, v1) + 1368u));
    c.budget -= 4;
    { const bool t = c.r[a0].sd[0] < 0; li(c, a1, ld32(reg(c, v0) + juego::reproductor_flujos));
        if (!t) {
            li(c, v0, ld32(reg(c, a1) + 4u));
            li(c, v1, reg(c, a0) << 2);
            li(c, v1, reg(c, v1) + reg(c, a0));
            li(c, v1, reg(c, v1) << 3);
            c.budget -= 6;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::stream_voice_release_if_finished_001CF210, 0x0019BD50u);
            c.budget -= 2;
            c.r[v1].d[0] = c.r[v0].d[0];
        } else {
            li(c, v1, 1u);
            c.budget -= 1;
        }
    }
    c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_0019BED0; } }
    li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, v1, 4u);
    li(c, a0, ld32(reg(c, a1) + 1400u));
    li(c, a0, ld32(reg(c, a0) + 48u));
    c.budget -= 6;
    { const bool t = c.r[a0].d[0] != c.r[v1].d[0];  if (t) { goto L_0019BED0; } }
    li(c, a0, ld32(reg(c, a1) + 1272u));
    li(c, v1, 400u);
    st8(reg(c, a0) + 228u, u8(0u));
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a0, ld32(reg(c, a0) + 1276u));
    st8(reg(c, a0) + 228u, u8(0u));
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a0, ld32(reg(c, a0) + 1280u));
    st8(reg(c, a0) + 228u, u8(0u));
    c.budget -= 11;
    { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019BDD0:;
    li(c, a0, ld32(reg(c, s0) + 60u));
    li(c, v1, 4u);
    li(c, a0, ld32(reg(c, a0) + 48u));
    c.budget -= 5;
    { const bool t = c.r[a0].d[0] != c.r[v1].d[0];  if (t) { goto L_0019BED0; } }
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, v0) + 1280u)); CALL(fn::camera_view_detach_and_deactivate_0015E800, 0x0019BDF0u);
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, v0) + 1276u)); CALL(fn::camera_view_detach_and_deactivate_0015E800, 0x0019BDFCu);
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, v0) + 1272u)); CALL(fn::camera_view_detach_and_deactivate_0015E800, 0x0019BE08u);
    li(c, a0, ld32(reg(c, s0) + 60u));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32(reg(c, a0) + 56u));
        li(c, t9, ld32(reg(c, t9) + 44u));
        c.budget -= 4;
        li(c, a1, 1u); VCALL(0x0019BE24u);
    }
    st32(reg(c, s0) + 60u, 0u);
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla));
    li(c, t9, ld32(reg(c, a0) + 388u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 6;
    VCALL(0x0019BE3Cu);
    c.r[v1].d[0] = ld16(reg(c, s0));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019BE4C:;
    c.r[v1].d[0] = ld16(reg(c, s0));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019BE5C:;
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla));
    li(c, a0, ld32(reg(c, v0) + 76u));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 6;
    VCALL(0x0019BE74u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        li(c, s1, ld32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla));
        c.budget -= 3;
        if (c.r[s1].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 11504u);
            st32(reg(c, s1) + 388u, reg(c, v0));
            li(c, t9, ld32(reg(c, s1) + 72u));
            li(c, t9, ld32(reg(c, t9) + 24u));
            c.budget -= 7;
            li(c, a0, reg(c, s1) + 64u); VCALL(0x0019BEA4u);
            li(c, a0, reg(c, s1) + 64u);
            li(c, a1, 0u - 1u);
            c.budget -= 4;
            st8(reg(c, s1) + 384u, u8(0u)); CALL(fn::destruct_0014AC40, 0x0019BEB4u);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::operator_delete_00100400, 0x0019BEBCu);
        }
        c.r[a0].d[0] = c.r[s0].d[0];
        c.budget -= 3;
        st32(reg(c, s0) + pantalla_seleccion_personaje::fundido_pantalla, 0u); CALL(fn::release_members_0019CB60, 0x0019BEC8u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::call_136980_if_set_then_136cf0_00136940, 0x0019BED0u);
    }
L_0019BED0:;
    c.r[v1].d[0] = ld8(reg(c, s0) + pantalla_seleccion_personaje::bandera_resultado);
    c.budget -= 1;
L_0019BED4:;
    c.budget -= 2;
    if (c.r[v1].d[0] != 0ull) {
        li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        c.r[a0].d[0] = ld8(reg(c, v1) + 1364u);
        li(c, v1, ld32(reg(c, v1) + 1400u));
        li(c, v1, ld32(reg(c, v1) + 100u));
        st8(reg(c, v1) + 32u, u8(reg(c, a0)));
        li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        c.f[0] = ld32(reg(c, v1) + 1328u);
        li(c, v1, ld32(reg(c, v1) + 1400u));
        li(c, v1, ld32(reg(c, v1) + 100u));
        c.budget -= 11;
        st32(reg(c, v1) + 28u, c.f[0]);
        YIELD_AT(0x0019BEDCu);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 144u);
    ld128(align16(sp0 + 128u), c.r[s8]);
    ld128(align16(sp0 + 112u), c.r[s7]);
    ld128(align16(sp0 + 96u), c.r[s6]);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 11;
    RETURN_FRAME(432);
L_0019BF64:;
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a0, reg(c, v1) << 2);
    li(c, v1, ld32(reg(c, v0) + 1332u));
    li(c, a1, ld32(reg(c, v0) + 4u));
    li(c, v0, ld32(sp0 + 192u));
    li(c, s5, reg(c, v1) + reg(c, v0));
    li(c, v1, ld32(reg(c, a1) + 20u));
    li(c, v0, ld32(reg(c, a1) + 24u));
    li(c, v1, reg(c, v1) + reg(c, a0));
    li(c, v1, ld32(reg(c, v1)));
    li(c, s1, reg(c, v0) + reg(c, v1));
    c.budget -= 13;
    c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::lazy_start_0013D0A0, 0x0019BF98u);
    li(c, t9, ld32(reg(c, s5) + 12u));
    li(c, a2, 1u);
    c.r[a1].d[0] = c.r[s1].d[0];
    c.r[a0].d[0] = c.r[s5].d[0];
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 7;
    c.r[a3].d[0] = c.r[a2].d[0]; VCALL(0x0019BFB4u);
    li(c, a0, ld32(reg(c, s5)));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 44u));
    c.budget -= 5;
    li(c, a1, 64u); VCALL(0x0019BFC8u);
    li(c, a0, ld32(reg(c, s5)));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 48u));
    c.budget -= 5;
    li(c, a1, 128u); VCALL(0x0019BFDCu);
    c.r[a2].sd[0] = sx(f32(1.0f));
    li(c, v0, sp0 + 228u);
    st32(reg(c, v0), reg(c, a2));
    li(c, v1, 1u);
    li(c, v0, sp0 + 232u);
    st32(sp0 + 224u, reg(c, a2));
    st32(reg(c, v0), reg(c, a2));
    li(c, v0, sp0 + 236u);
    li(c, a0, ld32(reg(c, s5) + 4u));
    c.budget -= 9;
    st32(reg(c, v0), reg(c, a2));
    ld128(align16(sp0 + 224u), c.r[v0]);
    st128(align16(reg(c, a0) + 224u), c.r[v0]);
    li(c, v0, ld32(reg(c, s5)));
    li(c, v0, ld32(reg(c, v0) + 256u));
    st32(reg(c, v0) + 4u, reg(c, v1));
    li(c, a0, ld32(reg(c, s5)));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 52u));
    c.budget -= 11;
    c.r[a1].d[0] = 0ull; VCALL(0x0019C02Cu);
    c.budget -= 2;
    li(c, a0, sp0 + 352u); CALL(fn::file_request_construct_00154D40, 0x0019C034u);
    li(c, v0, sp0 + 372u);
    c.r[v1].sd[0] = sx(0x004C0000u);
    st32(reg(c, v0), 0u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, v0, sp0 + 368u);
    li(c, a0, sp0 + 352u);
    st32(reg(c, v0), reg(c, v1));
    li(c, v0, sp0 + 376u);
    st32(reg(c, v0), 0u);
    li(c, v0, sp0 + 380u);
    st32(reg(c, v0), 0u);
    li(c, v0, sp0 + 384u);
    st16(reg(c, v0), u16(0u));
    li(c, v0, sp0 + 386u);
    st16(reg(c, v0), u16(0u));
    li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, v0, ld32(sp0 + 176u));
    li(c, a2, ld32(reg(c, v1) + 4u));
    c.r[v0].d[0] = ld16(reg(c, v0));
    li(c, v1, ld32(reg(c, a2) + 20u));
    li(c, a1, reg(c, v0) << 2);
    li(c, v0, ld32(reg(c, a2) + 24u));
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, ld32(reg(c, v1)));
    c.budget -= 26;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::request_bind_header_00153FE0, 0x0019C09Cu);
    li(c, v0, sp0 + 384u);
    c.r[s1].d[0] = 0ull;
    c.r[s6].d[0] = ld16(reg(c, v0));
    li(c, v0, reg(c, s6) << 6);
    c.budget -= 6;
    li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x0019C0B4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s7].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[a2].sd[0] = sx(0x00150000u);
            li(c, s1, 1u);
            c.r[a0].d[0] = c.r[s7].d[0];
            li(c, a1, reg(c, a1) - 10816u);
            li(c, a2, reg(c, a2) - 10912u);
            li(c, a3, 64u);
            c.budget -= 9;
            c.r[t0].d[0] = c.r[s6].d[0]; CALL(fn::construct_new_array_001022A0, 0x0019C12Cu);
            c.budget -= 2;
            c.r[s7].d[0] = c.r[v0].d[0];
            YIELD_AT(0x0019C0C0u);
        } else {
            c.budget -= 1;
        }
    }
    li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    c.r[v0].d[0] = 0ll < c.r[s6].sd[0] ? 1ull : 0ull;
    c.r[s4].d[0] = 0ull;
    li(c, v1, reg(c, v1) + reg(c, s3));
    c.budget -= 6;
    { const bool t = c.r[v0].d[0] != 0ull; st32(reg(c, v1) + 1340u, reg(c, s7));
        if (!t) {
            c.r[v1].sd[0] = sx(0x004C0000u);
            li(c, v1, reg(c, v1) - 22960u);
            li(c, v0, sp0 + 368u);
            st32(reg(c, v0), reg(c, v1));
            c.budget -= 6;
            li(c, a0, sp0 + 352u); CALL(fn::clear_fields_then_154ca0_00154110, 0x0019C0F0u);
            li(c, a0, sp0 + 352u);
            c.budget -= 3;
            c.r[a1].d[0] = 0ull; CALL(fn::file_request_destruct_00154CD0, 0x0019C0FCu);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x0019B2C0u); goto L_0019B2C0; } }
        }
    }
    c.r[s2].d[0] = 0ull;
    c.r[s1].d[0] = 0ull;
    c.budget -= 2;
    { bool again;
    do {
        li(c, v0, sp0 + 372u);
        li(c, v1, ld32(reg(c, v0)));
        c.r[t0].d[0] = 0ull;
        li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        li(c, v0, ld32(sp0 + 160u));
        li(c, v1, reg(c, v1) + reg(c, s2));
        li(c, a0, reg(c, s3) + reg(c, a1));
        li(c, a2, ld32(reg(c, a1) + 1336u));
        li(c, a0, ld32(reg(c, a0) + 1340u));
        li(c, v1, ld32(reg(c, v1)));
        li(c, a3, reg(c, s4) + reg(c, v0));
        li(c, v0, sp0 + 376u);
        li(c, v0, ld32(reg(c, v0)));
        li(c, a0, reg(c, a0) + reg(c, s1));
        c.budget -= 16;
        li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::texture_setup_from_tim_header_0014CD50, 0x0019C180u);
        li(c, a0, ld32(reg(c, s5)));
        c.r[a2].d[0] = c.r[s4].d[0] & 65535ull;
        li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
        li(c, t9, ld32(reg(c, a0) + 276u));
        li(c, v0, reg(c, s3) + reg(c, v0));
        li(c, v0, ld32(reg(c, v0) + 1340u));
        li(c, t9, ld32(reg(c, t9) + 32u));
        c.budget -= 9;
        li(c, a1, reg(c, v0) + reg(c, s1)); VCALL(0x0019C1A4u);
        li(c, s4, reg(c, s4) + 1u);
        li(c, s2, reg(c, s2) + 4u);
        c.r[v0].d[0] = c.r[s4].sd[0] < c.r[s6].sd[0] ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 64u);
        if (again) { YIELD_AT(0x0019C140u); }
    } while (again); }
    c.budget -= 2;
    YIELD_AT(0x0019C0D8u);
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, v0, sp0 + 368u);
    st32(reg(c, v0), reg(c, v1));
    c.budget -= 6;
    li(c, a0, sp0 + 352u); CALL(fn::clear_fields_then_154ca0_00154110, 0x0019C0F0u);
    li(c, a0, sp0 + 352u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull; CALL(fn::file_request_destruct_00154CD0, 0x0019C0FCu);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x0019B2C0u); goto L_0019B2C0; } }
L_0019C1CC:;
    c.budget -= 2;
    li(c, a0, 400u); CALL(fn::operator_new_00100590, 0x0019C1D4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[a0].d[0] = c.r[s1].d[0];
            c.budget -= 3;
            li(c, a1, 1536u); CALL(fn::task_construct_00136ED0, 0x0019C264u);
            c.budget -= 2;
            li(c, a0, reg(c, s1) + 64u); CALL(fn::construct_002B7680, 0x0019C26Cu);
            c.r[v0].sd[0] = sx(0x004C0000u);
            c.r[v1].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 21424u);
            li(c, v1, reg(c, v1) - 21416u);
            st32(reg(c, s1) + tarea_base::tabla_virtual_terciaria, reg(c, v0));
            c.r[v0].sd[0] = sx(0x004C0000u);
            st32(reg(c, s1) + tarea_base::tabla_virtual_secundaria, reg(c, v1));
            li(c, v0, reg(c, v0) - 21404u);
            c.r[v1].sd[0] = sx(0x004C0000u);
            st32(reg(c, s1) + tarea_base::tabla_virtual, reg(c, v0));
            li(c, v1, reg(c, v1) - 21344u);
            st32(reg(c, s1) + tarea_base::tabla_virtual_cargador, reg(c, v1));
            c.r[v0].d[0] = 0ull | 65535ull;
            st32(reg(c, s1) + 224u, 0u);
            st32(reg(c, s1) + 228u, 0u);
            st32(reg(c, s1) + 232u, 0u);
            st32(reg(c, s1) + 236u, 0u);
            st32(reg(c, s1) + 240u, 0u);
            st16(reg(c, s1) + 244u, u16(0u));
            st16(reg(c, s1) + 246u, u16(0u));
            st16(reg(c, s1) + 248u, u16(0u));
            st8(reg(c, s1) + 250u, u8(0u));
            st8(reg(c, s1) + 251u, u8(0u));
            st8(reg(c, s1) + 252u, u8(0u));
            st32(reg(c, s1) + 256u, 0u);
            st32(reg(c, s1) + 260u, 0u);
            st32(reg(c, s1) + 264u, 0u);
            st16(reg(c, s1) + 268u, u16(0u));
            st16(reg(c, s1) + 270u, u16(0u));
            st16(reg(c, s1) + 272u, u16(0u));
            st16(reg(c, s1) + 274u, u16(reg(c, v0)));
            st32(reg(c, s1) + 276u, 0u);
            st32(reg(c, s1) + 280u, 0u);
            st32(reg(c, s1) + 284u, 0u);
            st32(reg(c, s1) + 288u, 0u);
            st32(reg(c, s1) + 292u, 0u);
            st32(reg(c, s1) + 296u, 0u);
            st32(reg(c, s1) + 300u, 0u);
            st32(reg(c, s1) + 304u, 0u);
            st16(reg(c, s1) + 308u, u16(0u));
            st32(reg(c, s1) + 312u, 0u);
            st32(reg(c, s1) + 316u, 0u);
            st16(reg(c, s1) + 320u, u16(0u));
            st32(reg(c, s1) + 324u, 0u);
            st32(reg(c, s1) + 328u, 0u);
            st16(reg(c, s1) + 332u, u16(0u));
            st32(reg(c, s1) + 336u, 0u);
            st32(reg(c, s1) + 340u, 0u);
            st16(reg(c, s1) + 344u, u16(0u));
            st32(reg(c, s1) + 348u, 0u);
            st16(reg(c, s1) + 352u, u16(0u));
            st32(reg(c, s1) + 356u, 0u);
            st32(reg(c, s1) + 360u, 0u);
            st32(reg(c, s1) + 364u, 0u);
            st32(reg(c, s1) + 368u, 0u);
            st32(reg(c, s1) + 372u, 0u);
            st8(reg(c, s1) + 376u, u8(0u));
            st8(reg(c, s1) + 377u, u8(0u));
            st8(reg(c, s1) + 378u, u8(0u));
            st32(reg(c, s1) + 380u, 0u);
            st8(reg(c, s1) + 384u, u8(0u));
            st32(reg(c, s1) + 388u, 0u);
            c.budget -= 64;
            st32(reg(c, s1) + 392u, 0u);
            YIELD_AT(0x0019C1DCu);
        }
    }
    c.r[v1].d[0] = ld16(reg(c, s0) + pantalla_seleccion_personaje::indice_jugador);
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, v0, reg(c, v0) + 23240u);
    c.r[a2].d[0] = 0ull;
    li(c, v1, reg(c, v1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a0));
    st32(reg(c, v1) + 1352u, reg(c, s1));
    c.r[v1].d[0] = ld16(reg(c, s0) + pantalla_seleccion_personaje::indice_jugador);
    li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, v1, reg(c, v1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, a0, ld32(reg(c, a1) + 1336u));
    li(c, v1, ld32(reg(c, v1) + 1352u));
    st32(reg(c, v1) + 388u, reg(c, a0));
    c.r[v1].d[0] = ld16(reg(c, s0) + pantalla_seleccion_personaje::indice_jugador);
    li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_personaje::contexto_menu));
    li(c, a0, reg(c, v1) << 2);
    li(c, a0, reg(c, a0) + reg(c, a1));
    li(c, v1, reg(c, v1) << 1);
    li(c, a0, ld32(reg(c, a0) + 1352u));
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.r[a1].d[0] = ld16(reg(c, v0));
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 104u));
    c.budget -= 27;
    c.r[a3].d[0] = 0ull; VCALL(0x0019C248u);
    c.r[v1].d[0] = ld16(reg(c, s0));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { YIELD_AT(0x0019BED0u); goto L_0019BED0; } }
L_0019C36C:;
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo);
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 5;
    li(c, a1, 2419u); VCALL(0x0019C380u);
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo); VCALL(0x0019C390u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::memory_alloc_from_global_heap_00100270, 0x0019C398u);
    st32(reg(c, gp) - gp_::puntero_arreglo_seleccion_personaje, reg(c, v0));
    li(c, a0, reg(c, s0) + pantalla_seleccion_personaje::peticion_archivo);
    li(c, t9, ld32(reg(c, s0) + pantalla_seleccion_personaje::tabla_virtual));
    c.r[a1].d[0] = c.r[v0].d[0];
    c.r[a2].d[0] = 0ull;
    li(c, t9, ld32(reg(c, t9) + 20u));
    c.budget -= 8;
    c.r[a3].d[0] = 0ull; VCALL(0x0019C3B8u);
    c.r[v1].d[0] = ld16(reg(c, s0));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s0), u16(reg(c, v1)));  if (t) { YIELD_AT(0x0019BED0u); goto L_0019BED0; } }
}

// FUN_0019D000: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323B10. Evidencia: traduccion. Confianza: baja.
bool menu_vector_scale_into_field_1296_0019D000(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    c.r[a2].sd[0] = sx(f32(1.0f));
    st64(sp0 + 32u, c.r[ra].d[0]);
    c.f[0] = reg(c, a2);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    c.r[s0].d[0] = c.r[a1].d[0];
    st32(sp0 + 96u, 0u);
    ld128(align16(reg(c, s0) + 1312u), c.r[v1]);
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[12]);
    ld128(align16(reg(c, s0) + 1296u), c.r[v0]);
    li(c, a0, sp0 + 64u);
    st32(sp0 + 100u, 0u);
    li(c, a1, sp0 + 144u);
    st32(sp0 + 104u, 0u);
    st32(sp0 + 108u, reg(c, a2));
    st32(sp0 + 112u, 0u);
    st128(align16(sp0 + 96u), c.r[v1]);
    st32(sp0 + 116u, 0u);
    c.f[4] = ld32(sp0 + 96u);
    st32(sp0 + 120u, 0u);
    c.f[2] = ld32(sp0 + 100u);
    st32(sp0 + 124u, reg(c, a2));
    c.f[0] = ld32(sp0 + 104u);
    st128(align16(sp0 + 112u), c.r[v0]);
    c.f[5] = ld32(sp0 + 112u);
    st32(sp0 + 156u, reg(c, a2));
    c.f[3] = ld32(sp0 + 116u);
    c.f[1] = ld32(sp0 + 120u);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 144u, c.f[4]);
    st32(sp0 + 148u, c.f[2]);
    c.budget -= 37;
    st32(sp0 + 152u, c.f[0]); CALL(fn::vec4_scale_00323B10, 0x0019D094u);
    ld128(align16(sp0 + 64u), c.r[v1]);
    c.r[a0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 48u, 0u);
    st32(sp0 + 52u, 0u);
    st32(sp0 + 56u, 0u);
    st32(sp0 + 60u, reg(c, a0));
    st32(sp0 + 140u, reg(c, a0));
    st128(align16(sp0 + 144u), c.r[v1]);
    ld128(align16(reg(c, s0) + 1312u), c.r[v1]);
    c.f[4] = ld32(sp0 + 144u);
    c.f[3] = ld32(sp0 + 148u);
    c.f[1] = ld32(sp0 + 152u);
    st128(align16(sp0 + 48u), c.r[v1]);
    c.f[0] = ld32(sp0 + 48u);
    c.f[2] = ld32(sp0 + 52u);
    st32(reg(c, s1), 0u);
    st32(reg(c, s1) + 4u, 0u);
    st32(reg(c, s1) + 8u, 0u);
    st32(reg(c, s1) + 12u, reg(c, a0));
    c.f[4] = fp::ee::add(c.fcr31, c.f[4], c.f[0]);
    c.f[0] = ld32(sp0 + 56u);
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    st32(sp0 + 128u, c.f[4]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 132u, c.f[2]);
    st32(sp0 + 136u, c.f[0]);
    ld128(align16(sp0 + 128u), c.r[v1]);
    st128(align16(reg(c, s1)), c.r[v1]);
    c.r[ra].d[0] = ld64(sp0 + 32u);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 33;
    RETURN_FRAME(160);
}

// FUN_00267310: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 135C90, 13B1E0, 13D0A0, 13D2B0, 14CFD0, 14D5C0, 14D7B0, 14D940, 153FE0, 154110, 154CD0, 154D40, 15E640, 15E850, 15E9E0, 268230, 31A180, 31A290, 31C550, 321C40, 321E50, 329B50, 329C10, 3526C0, 3526F0, 379960. Evidencia: traduccion. Confianza: baja.
bool mode_select_scene_load_models_camera_00267310(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 320u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    c.r[s8].d[0] = c.r[a3].d[0];
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[t0].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a2].d[0];
    st128(align16(sp0), c.r[s0]);
    c.budget -= 17;
    c.r[s0].d[0] = c.r[a0].d[0]; CALL(fn::get_pads_00135C90, 0x00267354u);
    c.r[a0].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(fn::pad_get_held_0013B1E0, 0x00267360u);
    c.budget -= 2;
    { const bool t = c.r[s4].d[0] == 0ull;  if (t) { goto L_00267520; } }
    li(c, v0, ld32(reg(c, s4)));
    st32(reg(c, s0) + pantalla_seleccion_modo::datos_archivo_primero, reg(c, v0));
    li(c, v0, ld32(reg(c, s4) + 4u));
    st32(reg(c, s0) + pantalla_seleccion_modo::datos_archivo_segundo, reg(c, v0));
    li(c, v0, ld32(reg(c, s4) + 8u));
    st32(reg(c, s0) + pantalla_seleccion_modo::datos_archivo_tercero, reg(c, v0));
    c.budget -= 6;
L_00267380:;
    st32(reg(c, s0) + 356u, reg(c, s3));
    li(c, a0, 36u);
    c.budget -= 4;
    st16(reg(c, s0) + 332u, u16(reg(c, s2))); CALL(fn::operator_new_00100590, 0x00267390u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::file_request_construct_00154D40, 0x002675B0u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22960u);
            st32(reg(c, s2) + peticion_archivo::tabla_virtual, reg(c, v0));
            st32(reg(c, s2) + 20u, 0u);
            st32(reg(c, s2) + 24u, 0u);
            st32(reg(c, s2) + 28u, 0u);
            st16(reg(c, s2) + 32u, u16(0u));
            c.budget -= 9;
            st16(reg(c, s2) + 34u, u16(0u));
            YIELD_AT(0x00267398u);
        }
    }
    st32(reg(c, s0) + pantalla_seleccion_modo::peticion_recursos, reg(c, s2));
    li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_modo::datos_archivo_primero));
    c.budget -= 4;
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_modo::peticion_recursos)); CALL(fn::request_bind_header_00153FE0, 0x002673A8u);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v1].sd[0] = i16(ld16(reg(c, v0) - 4208u));
    li(c, v0, 0u - 1u);
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0]; c.r[s3].d[0] = 0ull;
        if (t) {
            c.r[s2].sd[0] = sx(0x00470000u);
            li(c, s2, reg(c, s2) - 4208u);
            c.budget -= 2;
            { bool again;
            do {
                c.r[v1].sd[0] = i16(ld16(reg(c, s2)));
                li(c, s3, reg(c, s3) + 1u);
                li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_modo::peticion_recursos));
                li(c, a0, reg(c, v1) << 2);
                li(c, s2, reg(c, s2) + 2u);
                li(c, v1, ld32(reg(c, v0) + 20u));
                li(c, v1, reg(c, v1) + reg(c, a0));
                li(c, v0, ld32(reg(c, v0) + 24u));
                li(c, v1, ld32(reg(c, v1)));
                c.budget -= 11;
                li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::lazy_start_0013D0A0, 0x00267608u);
                c.r[v1].sd[0] = i16(ld16(reg(c, s2)));
                li(c, v0, 0u - 1u);
                c.budget -= 4;
                again = c.r[v1].d[0] != c.r[v0].d[0];
                if (again) { YIELD_AT(0x002675DCu); }
            } while (again); }
            c.budget -= 2;
            YIELD_AT(0x002673BCu);
        }
    }
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v1].sd[0] = i16(ld16(reg(c, v0) - 4160u));
    li(c, v0, 0u - 1u);
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0]; c.r[s2].d[0] = 0ull;
        if (t) {
            c.r[s3].sd[0] = sx(0x00470000u);
            li(c, s3, reg(c, s3) - 4160u);
            c.budget -= 2;
            { bool again;
            do {
                c.r[v1].sd[0] = i16(ld16(reg(c, s3)));
                li(c, s2, reg(c, s2) + 1u);
                li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_modo::peticion_recursos));
                li(c, a0, reg(c, v1) << 2);
                li(c, s3, reg(c, s3) + 2u);
                li(c, v1, ld32(reg(c, v0) + 20u));
                li(c, v1, reg(c, v1) + reg(c, a0));
                li(c, v0, ld32(reg(c, v0) + 24u));
                li(c, v1, ld32(reg(c, v1)));
                c.budget -= 11;
                li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::model_relocate_entries_once_0013D2B0, 0x00267654u);
                c.r[v1].sd[0] = i16(ld16(reg(c, s3)));
                li(c, v0, 0u - 1u);
                c.budget -= 4;
                again = c.r[v1].d[0] != c.r[v0].d[0];
                if (again) { YIELD_AT(0x00267628u); }
            } while (again); }
            c.budget -= 2;
            YIELD_AT(0x002673D0u);
        }
    }
    c.r[a0].sd[0] = sx(0x00470000u);
    li(c, v0, 0u - 1u);
    c.r[s4].sd[0] = i16(ld16(reg(c, a0) - 4128u));
    c.r[v1].d[0] = 0ull;
    c.budget -= 6;
    { const bool t = c.r[s4].d[0] == c.r[v0].d[0]; st16(reg(c, s0) + pantalla_seleccion_modo::cantidad_matrices, u16(0u));
        if (!t) {
            c.r[a0].sd[0] = sx(0x00470000u);
            li(c, t0, 1u);
            li(c, a0, reg(c, a0) - 4128u);
            c.budget -= 3;
            { bool again;
            do {
                c.r[a2].sd[0] = i16(ld16(reg(c, a0)));
                li(c, v1, reg(c, v1) + 1u);
                li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_modo::peticion_recursos));
                li(c, a3, reg(c, a2) << 2);
                li(c, a2, ld32(reg(c, a1) + 20u));
                li(c, a2, reg(c, a2) + reg(c, a3));
                li(c, a1, ld32(reg(c, a1) + 24u));
                li(c, a2, ld32(reg(c, a2)));
                li(c, a2, reg(c, a1) + reg(c, a2));
                li(c, a1, ld32(reg(c, a2) + 16u));
                c.r[a1].d[0] = 0ull < c.r[a1].d[0] ? 1ull : 0ull;
                c.budget -= 13;
                { const bool t = c.r[a1].d[0] != 0ull; li(c, a0, reg(c, a0) + 2u);
                    if (!t) {
                        li(c, a1, ld32(reg(c, a2) + 12u));
                        c.budget -= 3;
                        if (c.r[a1].d[0] != 0ull) {
                            li(c, a1, reg(c, a2) + reg(c, a1));
                            c.budget -= 3;
                            { const bool t = 0ull == 0ull; st32(reg(c, a2) + 12u, reg(c, a1));  if (t) { YIELD_AT(0x00267434u); goto L_00267434; } }
                        }
L_00267434:;
                        st32(reg(c, a2) + 16u, reg(c, t0));
                        c.budget -= 1;
                    }
                }
                c.r[a3].sd[0] = i16(ld16(reg(c, a2) + 8u));
                c.r[a1].sd[0] = i16(ld16(reg(c, a0)));
                c.r[a2].sd[0] = i16(ld16(reg(c, s0) + pantalla_seleccion_modo::cantidad_matrices));
                li(c, a2, reg(c, a2) + reg(c, a3));
                c.budget -= 6;
                again = c.r[a1].d[0] != c.r[v0].d[0]; st16(reg(c, s0) + pantalla_seleccion_modo::cantidad_matrices, u16(reg(c, a2)));
                if (again) { YIELD_AT(0x002673F4u); }
            } while (again); }
        }
    }
    c.r[s6].sd[0] = i16(ld16(reg(c, s0) + pantalla_seleccion_modo::cantidad_matrices));
    c.r[s5].d[0] = 0ull;
    c.r[s3].d[0] = 0ull;
    c.r[s2].d[0] = 0ull;
    li(c, v0, reg(c, s6) << 6);
    c.budget -= 7;
    li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x0026746Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[a1].sd[0] = sx(0x00180000u);
            c.r[t0].d[0] = c.r[s6].d[0];
            li(c, s5, 1u);
            c.r[a0].d[0] = c.r[s1].d[0];
            li(c, a1, reg(c, a1) - 17008u);
            c.r[a2].d[0] = 0ull;
            c.budget -= 8;
            li(c, a3, 64u); CALL(fn::construct_new_array_001022A0, 0x00267698u);
            c.budget -= 2;
            c.r[s1].d[0] = c.r[v0].d[0];
            YIELD_AT(0x00267474u);
        }
    }
    li(c, v0, 0u - 1u);
    c.budget -= 3;
    { const bool t = c.r[s4].d[0] == c.r[v0].d[0]; st32(reg(c, s0) + pantalla_seleccion_modo::arreglo_matrices, reg(c, s1));  if (t) { goto L_002676B0; } }
    c.r[a0].sd[0] = sx(0x00470000u);
    c.r[v1].d[0] = 0ull;
    li(c, a0, reg(c, a0) - 4128u);
    c.budget -= 3;
L_0026748C:;
    c.r[a3].sd[0] = i16(ld16(reg(c, a0)));
    li(c, s3, reg(c, s3) + 1u);
    li(c, a2, ld32(reg(c, s0) + pantalla_seleccion_modo::peticion_recursos));
    c.r[a1].d[0] = 0ull;
    li(c, t0, reg(c, a3) << 2);
    li(c, a3, ld32(reg(c, a2) + 20u));
    li(c, a3, reg(c, a3) + reg(c, t0));
    li(c, a2, ld32(reg(c, a2) + 24u));
    li(c, a3, ld32(reg(c, a3)));
    li(c, t1, reg(c, a2) + reg(c, a3));
    li(c, a2, ld32(reg(c, t1) + 8u));
    c.r[at].d[0] = 0ull < c.r[a2].d[0] ? 1ull : 0ull;
    c.budget -= 14;
    { const bool t = c.r[at].d[0] == 0ull; li(c, a0, reg(c, a0) + 2u);  if (t) { goto L_002676A0; } }
    c.r[t2].d[0] = 0ull;
    c.budget -= 1;
    { bool again;
    do {
        li(c, a3, ld32(reg(c, t1) + 12u));
        li(c, a2, ld32(reg(c, s0) + pantalla_seleccion_modo::arreglo_matrices));
        li(c, a1, reg(c, a1) + 1u);
        li(c, s2, reg(c, s2) + 1u);
        li(c, t0, reg(c, a3) + reg(c, t2));
        li(c, a3, reg(c, a2) + reg(c, v1));
        li(c, t2, reg(c, t2) + 96u);
        ld128(align16(reg(c, t0)), c.r[a2]);
        st128(align16(reg(c, a3)), c.r[a2]);
        ld128(align16(reg(c, t0) + 16u), c.r[a2]);
        st128(align16(reg(c, a3) + 16u), c.r[a2]);
        ld128(align16(reg(c, t0) + 32u), c.r[a2]);
        st128(align16(reg(c, a3) + 32u), c.r[a2]);
        ld128(align16(reg(c, t0) + 48u), c.r[a2]);
        st128(align16(reg(c, a3) + 48u), c.r[a2]);
        li(c, a2, ld32(reg(c, t1) + 8u));
        c.r[a2].d[0] = c.r[a1].d[0] < c.r[a2].d[0] ? 1ull : 0ull;
        c.budget -= 19;
        again = c.r[a2].d[0] != 0ull; li(c, v1, reg(c, v1) + 64u);
        if (again) { YIELD_AT(0x002674C8u); }
    } while (again); }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[a1].sd[0] = i16(ld16(reg(c, a0)));  if (t) { goto L_002676A4; } }
L_00267520:;
    c.budget -= 2;
    li(c, a0, 36u); CALL(fn::operator_new_00100590, 0x00267528u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s4].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s4].d[0]; CALL(fn::file_request_construct_00154D40, 0x00267584u);
            st32(reg(c, s4) + 20u, 0u);
            st32(reg(c, s4) + 24u, 0u);
            st32(reg(c, s4) + 28u, 0u);
            c.budget -= 5;
            st16(reg(c, s4) + 32u, u16(0u));
            YIELD_AT(0x00267530u);
        }
    }
    st32(reg(c, s0) + pantalla_seleccion_modo::peticion_archivo_344, reg(c, s4));
    li(c, v0, 1u);
    li(c, v1, ld32(reg(c, s0) + pantalla_seleccion_modo::peticion_archivo_344));
    st16(reg(c, v1) + 32u, u16(0u));
    st8(reg(c, v1) + 34u, u8(reg(c, v0)));
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_modo::peticion_archivo_344));
    c.budget -= 6;
    for (;;) {
        li(c, v0, 1000u);
        c.r[v1].d[0] = ld16(reg(c, a0) + 32u);
        c.budget -= 4;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            c.budget -= 2;
            CALL(fn::title_menu_load_files_00268230, 0x002675A0u);
            c.budget -= 2;
            li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_modo::peticion_archivo_344));
            YIELD_AT(0x00267548u); continue;
        }
        break;
    }
    li(c, v0, ld32(reg(c, a0) + 20u));
    st32(reg(c, s0) + pantalla_seleccion_modo::datos_archivo_primero, reg(c, v0));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_modo::peticion_archivo_344));
    li(c, v0, ld32(reg(c, v0) + 24u));
    st32(reg(c, s0) + pantalla_seleccion_modo::datos_archivo_segundo, reg(c, v0));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_modo::peticion_archivo_344));
    li(c, v0, ld32(reg(c, v0) + 28u));
    c.budget -= 9;
    { const bool t = 0ull == 0ull; st32(reg(c, s0) + pantalla_seleccion_modo::datos_archivo_tercero, reg(c, v0));  if (t) { YIELD_AT(0x00267380u); goto L_00267380; } }
L_002676A0:;
    c.r[a1].sd[0] = i16(ld16(reg(c, a0)));
    c.budget -= 1;
L_002676A4:;
    c.budget -= 2;
    { const bool t = c.r[a1].d[0] != c.r[v0].d[0];  if (t) { YIELD_AT(0x0026748Cu); goto L_0026748C; } }
    c.budget -= 1;
L_002676B0:;
    c.budget -= 2;
    li(c, a0, 496u); CALL(fn::operator_new_00100590, 0x002676B8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (t) {
            li(c, a1, 100u);
            c.r[a0].d[0] = c.r[s2].d[0];
            c.r[a2].d[0] = c.r[a1].d[0];
            c.budget -= 5;
            c.r[a3].d[0] = c.r[a1].d[0]; CALL(fn::layer_owner_construct_with_three_lists_0031A290, 0x00267AD8u);
            li(c, s1, reg(c, s2) + duenio_lista_nodos::bloque_lista_incrustado);
            li(c, a1, 16u);
            li(c, a0, reg(c, s1) + 4u);
            c.r[a2].d[0] = 0ull;
            c.budget -= 6;
            st32(reg(c, s2) + duenio_lista_nodos::bloque_lista_incrustado, reg(c, a0)); CALL(fn::pointer_array_construct_with_capacity_00321E50, 0x00267AF0u);
            c.budget -= 2;
            li(c, a0, reg(c, s1) + 32u); CALL(fn::set_table_then_calls_0031C550, 0x00267AF8u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            st32(reg(c, s1) + 240u, reg(c, s1));
            li(c, v0, reg(c, v0) - 27056u);
            c.r[a0].d[0] = c.r[s2].d[0];
            st32(reg(c, s2) + duenio_lista_nodos::tabla_virtual, reg(c, v0));
            c.budget -= 7;
            li(c, a1, reg(c, s2) + duenio_lista_nodos::objeto_incrustado_enlazado); CALL(fn::set_pointer_236_update_flag_0031A180, 0x00267B14u);
            c.budget -= 2;
            li(c, a0, 496u);
            YIELD_AT(0x002676C4u);
        } else {
            li(c, a0, 496u);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    st32(reg(c, s0) + pantalla_seleccion_modo::capa_dibujo_primera, reg(c, s2)); CALL(fn::operator_new_00100590, 0x002676CCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (t) {
            li(c, a1, 100u);
            c.r[a0].d[0] = c.r[s2].d[0];
            c.r[a2].d[0] = c.r[a1].d[0];
            c.budget -= 5;
            c.r[a3].d[0] = c.r[a1].d[0]; CALL(fn::layer_owner_construct_with_three_lists_0031A290, 0x00267B30u);
            li(c, s1, reg(c, s2) + duenio_lista_nodos::bloque_lista_incrustado);
            li(c, a1, 16u);
            li(c, a0, reg(c, s1) + 4u);
            c.r[a2].d[0] = 0ull;
            c.budget -= 6;
            st32(reg(c, s2) + duenio_lista_nodos::bloque_lista_incrustado, reg(c, a0)); CALL(fn::pointer_array_construct_with_capacity_00321E50, 0x00267B48u);
            c.budget -= 2;
            li(c, a0, reg(c, s1) + 32u); CALL(fn::set_table_then_calls_0031C550, 0x00267B50u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            st32(reg(c, s1) + 240u, reg(c, s1));
            li(c, v0, reg(c, v0) - 27056u);
            c.r[a0].d[0] = c.r[s2].d[0];
            st32(reg(c, s2) + duenio_lista_nodos::tabla_virtual, reg(c, v0));
            c.budget -= 7;
            li(c, a1, reg(c, s2) + duenio_lista_nodos::objeto_incrustado_enlazado); CALL(fn::set_pointer_236_update_flag_0031A180, 0x00267B6Cu);
            c.budget -= 2;
            li(c, a0, 928u);
            YIELD_AT(0x002676D8u);
        } else {
            li(c, a0, 928u);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    st32(reg(c, s0) + pantalla_seleccion_modo::capa_dibujo_segunda, reg(c, s2)); CALL(fn::operator_new_00100590, 0x002676E0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (!t) {
            li(c, a1, ld32(reg(c, gp) - gp_::puntero_contexto_grafico));
            c.r[a0].d[0] = c.r[s1].d[0];
            c.budget -= 4;
            li(c, a2, 16384u); CALL(fn::camera_construct_0015E9E0, 0x002676F8u);
        }
    }
    c.budget -= 2;
    st32(reg(c, s0) + pantalla_seleccion_modo::camara, reg(c, s1)); CALL(fn::video_mode_screen_height_003526C0, 0x00267700u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, s1, c.f[0]);
    c.budget -= 4;
    CALL(fn::get_screen_width_512_float_003526F0, 0x00267710u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    st32(sp0 + 220u, reg(c, s1));
    st32(sp0 + 208u, 0u);
    st32(sp0 + 212u, 0u);
    li(c, v0, c.f[0]);
    st32(sp0 + 216u, reg(c, v0));
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_modo::camara));
    c.budget -= 10;
    li(c, a1, sp0 + 208u); CALL(fn::camera_view_create_frame_sprite_0015E640, 0x00267738u);
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_modo::camara));
    li(c, v0, ld32(reg(c, v0) + 236u));
    st8(reg(c, v0) + 324u, u8(0u));
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_modo::camara));
    c.budget -= 6;
    li(c, a1, 1u); CALL(fn::camera_view_toggle_sprite_parts_0015E850, 0x00267750u);
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_modo::camara));
    li(c, v1, 1u);
    st8(reg(c, v0) + 228u, u8(reg(c, v1)));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_modo::camara));
    li(c, a0, ld32(reg(c, v0) + 560u));
    li(c, a2, ld32(reg(c, a0) + 16u));
    c.budget -= 8;
    li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_modo::capa_dibujo_primera)); CALL(fn::pointer_array_insert_at_index_00321C40, 0x00267770u);
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_modo::camara));
    li(c, a0, ld32(reg(c, v0) + 560u));
    li(c, a2, ld32(reg(c, a0) + 16u));
    c.budget -= 5;
    li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_modo::capa_dibujo_segunda)); CALL(fn::pointer_array_insert_at_index_00321C40, 0x00267784u);
    li(c, v0, ld32(reg(c, gp) - gp_::puntero_recurso_modelos_seleccion));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00267B74; } }
L_00267790:;
    li(c, v0, ld32(reg(c, gp) - gp_::puntero_recursos_seleccion_modo));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00267BC4; } }
L_0026779C:;
    c.budget -= 2;
    li(c, a0, 80u); CALL(fn::operator_new_array_00100480, 0x002677A4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (!t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[a2].sd[0] = sx(0x00150000u);
            c.r[a0].d[0] = c.r[s1].d[0];
            li(c, a1, reg(c, a1) - 9920u);
            li(c, a2, reg(c, a2) - 10080u);
            li(c, a3, 16u);
            c.budget -= 8;
            li(c, t0, 4u); CALL(fn::construct_new_array_001022A0, 0x002677CCu);
            c.r[s1].d[0] = c.r[v0].d[0];
            c.budget -= 1;
        }
    }
    st32(reg(c, s0) + pantalla_seleccion_modo::arreglo_pares_textura, reg(c, s1));
    c.r[s2].d[0] = 0ull;
    c.r[s1].d[0] = 0ull;
    c.budget -= 3;
    { bool again;
    do {
        li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_modo::arreglo_pares_textura));
        li(c, a1, 256u);
        c.r[a2].d[0] = c.r[a1].d[0];
        c.r[a3].d[0] = 0ull;
        li(c, t0, 1u);
        c.budget -= 7;
        li(c, a0, reg(c, v0) + reg(c, s1)); CALL(fn::texture_pair_create_buffers_0014D7B0, 0x002677F8u);
        li(c, s2, reg(c, s2) + 1u);
        c.r[v0].d[0] = c.r[s2].sd[0] < 4ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 16u);
        if (again) { YIELD_AT(0x002677DCu); }
    } while (again); }
    c.budget -= 2;
    li(c, a0, sp0 + 272u); CALL(fn::file_request_construct_00154D40, 0x00267810u);
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, s6, sp0 + 292u);
    li(c, s7, sp0 + 296u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, v0, sp0 + 288u);
    st32(sp0 + 300u, 0u);
    st16(sp0 + 304u, u16(0u));
    li(c, a0, sp0 + 272u);
    st32(reg(c, v0), reg(c, v1));
    st32(reg(c, s6), 0u);
    st32(reg(c, s7), 0u);
    st16(sp0 + 306u, u16(0u));
    li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_modo::peticion_recursos));
    li(c, v1, ld32(reg(c, v0) + 20u));
    li(c, v0, ld32(reg(c, v0) + 24u));
    li(c, v1, ld32(reg(c, v1) + 4u));
    c.budget -= 18;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::request_bind_header_00153FE0, 0x00267858u);
    c.r[s1].sd[0] = sx(0x00470000u);
    c.r[s5].d[0] = 0ull;
    c.r[s3].d[0] = c.r[s0].d[0];
    c.r[s2].d[0] = 0ull;
    li(c, s1, reg(c, s1) - 4112u);
    c.budget -= 5;
    { bool again;
    do {
        c.budget -= 2;
        li(c, a0, 64u); CALL(fn::operator_new_00100590, 0x00267874u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[s4].d[0] = c.r[v0].d[0];
            if (!t) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s4].d[0]; CALL(fn::texture_construct_0014D5C0, 0x00267884u);
                c.budget -= 1;
            }
        }
        st32(reg(c, s3) + 128u, reg(c, s4));
        li(c, a2, ld32(reg(c, s6)));
        c.r[a3].d[0] = c.r[s5].d[0];
        c.r[v1].d[0] = ld16(reg(c, s1));
        c.r[t0].d[0] = 0ull;
        li(c, a1, ld32(reg(c, s7)));
        li(c, v0, ld32(reg(c, s0) + pantalla_seleccion_modo::arreglo_pares_textura));
        li(c, a0, ld32(reg(c, s3) + 128u));
        li(c, a2, reg(c, a2) + reg(c, s2));
        li(c, t1, ld32(reg(c, a2)));
        li(c, v1, reg(c, v1) << 4);
        li(c, a2, reg(c, v0) + reg(c, v1));
        c.budget -= 14;
        li(c, a1, reg(c, a1) + reg(c, t1)); CALL(fn::call_0014cfd0_0014cd50_0014CFD0, 0x002678C0u);
        li(c, s5, reg(c, s5) + 1u);
        li(c, s3, reg(c, s3) + 4u);
        c.r[v0].d[0] = c.r[s5].sd[0] < 18ll ? 1ull : 0ull;
        li(c, s2, reg(c, s2) + 4u);
        c.budget -= 6;
        again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 2u);
        if (again) { YIELD_AT(0x0026786Cu); }
    } while (again); }
    c.budget -= 2;
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, v0, sp0 + 288u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, a0, sp0 + 272u);
    c.budget -= 5;
    st32(reg(c, v0), reg(c, v1)); CALL(fn::clear_fields_then_154ca0_00154110, 0x00267C3Cu);
    li(c, a0, sp0 + 272u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull; CALL(fn::file_request_destruct_00154CD0, 0x00267C48u);
    c.budget -= 2;
    YIELD_AT(0x002678E0u);
    c.budget -= 2;
    li(c, a0, 16u); CALL(fn::operator_new_00100590, 0x002678E8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::construct_0014D940, 0x002678F8u);
        }
    }
    st32(reg(c, s0) + pantalla_seleccion_modo::par_texturas, reg(c, s1));
    li(c, a1, 256u);
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_modo::par_texturas));
    c.r[a2].d[0] = c.r[a1].d[0];
    c.r[a3].d[0] = 0ull;
    c.budget -= 7;
    li(c, t0, 1u); CALL(fn::texture_pair_create_buffers_0014D7B0, 0x00267914u);
    c.budget -= 2;
    li(c, a0, sp0 + 224u); CALL(fn::file_request_construct_00154D40, 0x0026791Cu);
    c.r[v0].sd[0] = sx(0x004C0000u);
    li(c, s1, sp0 + 244u);
    li(c, s6, sp0 + 248u);
    li(c, s7, sp0 + 240u);
    li(c, v0, reg(c, v0) - 22960u);
    st32(sp0 + 252u, 0u);
    st16(sp0 + 256u, u16(0u));
    st32(reg(c, s7), reg(c, v0));
    st32(reg(c, s1), 0u);
    st32(reg(c, s6), 0u);
    st16(sp0 + 258u, u16(0u));
    li(c, a1, ld32(reg(c, s0) + pantalla_seleccion_modo::datos_archivo_tercero));
    c.budget -= 14;
    li(c, a0, sp0 + 224u); CALL(fn::request_bind_header_00153FE0, 0x00267954u);
    c.r[s5].d[0] = 0ull;
    c.r[s3].d[0] = c.r[s0].d[0];
    c.r[s2].d[0] = 0ull;
    c.budget -= 3;
    { bool again;
    do {
        c.budget -= 2;
        li(c, a0, 64u); CALL(fn::operator_new_00100590, 0x00267968u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[s4].d[0] = c.r[v0].d[0];
            if (!t) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s4].d[0]; CALL(fn::texture_construct_0014D5C0, 0x00267978u);
            }
        }
        st32(reg(c, s3) + 200u, reg(c, s4));
        li(c, v1, ld32(reg(c, s1)));
        li(c, a3, reg(c, s5) + 1000u);
        li(c, v0, ld32(reg(c, s6)));
        c.r[t0].d[0] = 0ull;
        li(c, a0, ld32(reg(c, s3) + 200u));
        li(c, a2, ld32(reg(c, s0) + pantalla_seleccion_modo::par_texturas));
        li(c, v1, reg(c, v1) + reg(c, s2));
        li(c, v1, ld32(reg(c, v1)));
        c.budget -= 11;
        li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::call_0014cfd0_0014cd50_0014CFD0, 0x002679A4u);
        li(c, s5, reg(c, s5) + 1u);
        li(c, s3, reg(c, s3) + 4u);
        c.r[v0].d[0] = c.r[s5].sd[0] < 12ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull; li(c, s2, reg(c, s2) + 4u);
        if (again) { YIELD_AT(0x00267960u); }
    } while (again); }
    c.budget -= 2;
    c.r[v0].sd[0] = sx(0x004C0000u);
    li(c, a0, sp0 + 224u);
    li(c, v0, reg(c, v0) - 22960u);
    c.budget -= 4;
    st32(reg(c, s7), reg(c, v0)); CALL(fn::clear_fields_then_154ca0_00154110, 0x00267C60u);
    li(c, a0, sp0 + 224u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull; CALL(fn::file_request_destruct_00154CD0, 0x00267C6Cu);
    c.budget -= 2;
    YIELD_AT(0x002679C0u);
    c.budget -= 2;
    st8(reg(c, s0) + 248u, u8(0u)); CALL(fn::save_data_count_unlocked_listed_entries_00379960, 0x002679C8u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        li(c, v1, 2u);
        c.budget -= 3;
        st16(reg(c, s0) + pantalla_seleccion_modo::fase_inicial, u16(reg(c, v1)));
        YIELD_AT(0x00267A00u);
    } else {
        c.r[v1].sd[0] = sx(0x00520000u);
        li(c, a1, 2u);
        c.r[v1].d[0] = ld8(reg(c, v1) + 32444u);
        c.budget -= 5;
        if (c.r[v1].d[0] == c.r[a1].d[0]) {
            c.budget -= 2;
            st16(reg(c, s0) + pantalla_seleccion_modo::fase_inicial, u16(0u));
        } else {
            c.r[v1].sd[0] = sx(0x00520000u);
            li(c, a0, 1u);
            st8(reg(c, v1) + 32444u, u8(reg(c, a1)));
            st16(reg(c, s0) + 332u, u16(0u));
            st16(reg(c, s0) + pantalla_seleccion_modo::fase_inicial, u16(reg(c, a0)));
            c.budget -= 5;
        }
    }
    st16(reg(c, s0) + 250u, u16(0u));
    li(c, a0, 1u);
    st16(reg(c, s0) + 252u, u16(reg(c, a0)));
    li(c, v1, 3u);
    st16(reg(c, s0) + 254u, u16(reg(c, v1)));
    li(c, v1, 2u);
    st16(reg(c, s0) + 256u, u16(reg(c, v1)));
    li(c, v1, 4u);
    st16(reg(c, s0) + 258u, u16(reg(c, v1)));
    st16(reg(c, s0) + 260u, u16(reg(c, a0)));
    st16(reg(c, s0) + 262u, u16(reg(c, a0)));
    st16(reg(c, s0) + 264u, u16(reg(c, a0)));
    c.r[v1].d[0] = ld16(reg(c, s0) + pantalla_seleccion_modo::fase_inicial);
    c.budget -= 15;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        st16(reg(c, s0) + 266u, u16(0u));
    } else {
        st16(reg(c, s0) + 266u, u16(reg(c, a0)));
        c.budget -= 1;
    }
    li(c, v1, 1u);
    li(c, a1, reg(c, s0) + pantalla_seleccion_modo::arreglo_texturas_primero);
    st16(reg(c, s0) + 268u, u16(reg(c, v1)));
    li(c, a0, reg(c, s0) + pantalla_seleccion_modo::arreglo_texturas_segundo);
    li(c, a2, ld32(reg(c, s0) + pantalla_seleccion_modo::peticion_recursos));
    li(c, v1, 0u - 2u);
    st32(reg(c, s0) + pantalla_seleccion_modo::contexto_peticion_recursos, reg(c, a2));
    st32(reg(c, s0) + pantalla_seleccion_modo::contexto_texturas_primero, reg(c, a1));
    st32(reg(c, s0) + pantalla_seleccion_modo::contexto_texturas_segundo, reg(c, a0));
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_modo::camara));
    st32(reg(c, s0) + pantalla_seleccion_modo::contexto_camara, reg(c, a0));
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_modo::capa_dibujo_primera));
    st32(reg(c, s0) + pantalla_seleccion_modo::contexto_capa_primera, reg(c, a0));
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_modo::capa_dibujo_segunda));
    st32(reg(c, s0) + pantalla_seleccion_modo::contexto_capa_segunda, reg(c, a0));
    c.r[a0].d[0] = ld16(reg(c, s0) + pantalla_seleccion_modo::fase_inicial);
    st16(reg(c, s0) + pantalla_seleccion_modo::contexto_fase_inicial, u16(reg(c, a0)));
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_modo::datos_archivo_segundo));
    st32(reg(c, s0) + pantalla_seleccion_modo::contexto_datos_segundo, reg(c, a0));
    li(c, a0, ld32(reg(c, s0) + 356u));
    st32(reg(c, s0) + 324u, reg(c, a0));
    c.r[a0].d[0] = ld16(reg(c, s0) + 332u);
    st16(reg(c, s0) + 318u, u16(reg(c, a0)));
    li(c, a0, ld32(reg(c, s0) + pantalla_seleccion_modo::par_texturas));
    st32(reg(c, s0) + pantalla_seleccion_modo::contexto_par_texturas, reg(c, a0));
    st32(reg(c, s0) + 292u, reg(c, s8));
    st8(reg(c, s0) + 336u, u8(0u));
    st16(reg(c, s0) + 334u, u16(reg(c, v1)));
    st8(reg(c, s0) + 340u, u8(0u));
    c.budget -= 31;
    st8(reg(c, s0) + 360u, u8(0u));
    c.r[ra].d[0] = ld64(sp0 + 144u);
    ld128(align16(sp0 + 128u), c.r[s8]);
    ld128(align16(sp0 + 112u), c.r[s7]);
    ld128(align16(sp0 + 96u), c.r[s6]);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 12;
    RETURN_FRAME(320);
L_00267B74:;
    c.budget -= 2;
    li(c, a0, 48u); CALL(fn::operator_new_00100590, 0x00267B7Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[v0].sd[0] = sx(f32(1.0f));
            c.r[v1].sd[0] = sx(0x3ECC0000u);
            st32(sp0 + 188u, reg(c, v0));
            c.r[a0].d[0] = c.r[s1].d[0];
            c.r[v0].d[0] = c.r[v1].d[0] | 52429ull;  // = 0.4f
            li(c, a1, sp0 + 176u);
            st32(sp0 + 176u, reg(c, v0));
            st32(sp0 + 180u, reg(c, v0));
            c.budget -= 10;
            st32(sp0 + 184u, reg(c, v0)); CALL(fn::construct_00329C10, 0x00267BB4u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 10288u);
            c.budget -= 4;
            st32(reg(c, s1) + objeto_con_vector::tabla_virtual, reg(c, v0));
            YIELD_AT(0x00267B84u);
        }
    }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32(reg(c, gp) - gp_::puntero_recurso_modelos_seleccion, reg(c, s1));  if (t) { YIELD_AT(0x00267790u); goto L_00267790; } }
L_00267BC4:;
    c.budget -= 2;
    li(c, a0, 64u); CALL(fn::operator_new_00100590, 0x00267BCCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[v0].sd[0] = sx(f32(0.5f));
            c.r[a0].d[0] = c.r[s1].d[0];
            st32(sp0 + 196u, reg(c, v0));
            li(c, a1, sp0 + 160u);
            c.r[v0].sd[0] = sx(f32(-1.0f));
            li(c, a2, sp0 + 192u);
            st32(sp0 + 200u, reg(c, v0));
            c.r[v0].sd[0] = sx(f32(1.0f));
            st32(sp0 + 192u, 0u);
            st32(sp0 + 204u, reg(c, v0));
            st32(sp0 + 160u, reg(c, v0));
            st32(sp0 + 164u, reg(c, v0));
            st32(sp0 + 168u, reg(c, v0));
            c.budget -= 15;
            st32(sp0 + 172u, 0u); CALL(fn::object_init_with_vec4_00329B50, 0x00267C18u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 10320u);
            c.budget -= 4;
            st32(reg(c, s1) + objeto_con_vector::tabla_virtual, reg(c, v0));
            YIELD_AT(0x00267BD4u);
        }
    }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32(reg(c, gp) - gp_::puntero_recursos_seleccion_modo, reg(c, s1));  if (t) { YIELD_AT(0x0026779Cu); goto L_0026779C; } }
}

// FUN_00268820: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1363C0, 1408C0, 140900, 142380, 142CC0, 142DF0, 1CC8C0, 268D80, 3B14B0, 3B1740, 3B17B0, 3B1890, 3B18A0; 3 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_mode_panels_handle_input_text_00268820(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
L_00268820:;
    for (;;) {
        li(c, sp, reg(c, sp) - 128u); sp0 = reg(c, sp);
        st64(sp0 + 32u, c.r[ra].d[0]);
        st128(align16(sp0 + 16u), c.r[s0]);
        st32(sp0, c.f[20]);
        c.r[s0].d[0] = c.r[a0].d[0];
        li(c, v0, ld32(reg(c, a0) + 20u));
        c.r[at].d[0] = c.r[v0].d[0] < u64(9ll) ? 1ull : 0ull;
        c.budget -= 9;
        { const bool t = c.r[at].d[0] == 0ull; c.f[20] = c.f[12];  if (t) { goto L_00268CD8; } }
        c.r[v1].sd[0] = sx(0x00470000u);
        li(c, v0, reg(c, v0) << 2);
        li(c, v1, reg(c, v1) - 4048u);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, ld32(reg(c, v0)));
        c.budget -= 7;
        { const std::uint32_t tt = reg(c, v0); c.pc = tt; switch (tt) { case 0x00268820u: goto L_00268820; case 0x00268860u: goto L_00268860; case 0x00268918u: goto L_00268918; case 0x0026892Cu: goto L_0026892C; case 0x0026893Cu: goto L_0026893C; case 0x00268948u: goto L_00268948; case 0x002689A8u: goto L_002689A8; case 0x002689BCu: goto L_002689BC; case 0x002689C4u: goto L_002689C4; case 0x002689D0u: goto L_002689D0; case 0x002689F4u: goto L_002689F4; case 0x00268AA4u: goto L_00268AA4; case 0x00268AB0u: goto L_00268AB0; case 0x00268AB8u: goto L_00268AB8; case 0x00268AC4u: goto L_00268AC4; case 0x00268AD4u: goto L_00268AD4; case 0x00268B00u: goto L_00268B00; case 0x00268B08u: goto L_00268B08; case 0x00268B10u: goto L_00268B10; case 0x00268B1Cu: goto L_00268B1C; case 0x00268B28u: goto L_00268B28; case 0x00268B58u: goto L_00268B58; case 0x00268B94u: goto L_00268B94; case 0x00268BD4u: goto L_00268BD4; case 0x00268BE4u: goto L_00268BE4; case 0x00268BECu: goto L_00268BEC; case 0x00268C00u: goto L_00268C00; case 0x00268C14u: goto L_00268C14; case 0x00268C54u: goto L_00268C54; case 0x00268C64u: goto L_00268C64; case 0x00268C6Cu: goto L_00268C6C; case 0x00268C80u: goto L_00268C80; case 0x00268CC8u: goto L_00268CC8; case 0x00268CD8u: goto L_00268CD8; case 0x00268CECu: goto L_00268CEC; case 0x00268D18u: goto L_00268D18; case 0x00268D28u: goto L_00268D28; case 0x00268D34u: goto L_00268D34; case 0x00268D3Cu: goto L_00268D3C; default: break; } return tail(c, tt, depth); }
        break;
    }
L_00268860:;
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[1] = ld32(reg(c, v0) - 4232u);
    c.f[2] = ld32(reg(c, s0) + panel_seleccion_modo::temporizador_estado);
    c.r[v0].sd[0] = sx(f32(90.0f));
    c.f[0] = reg(c, v0);
    c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[20]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    fpu_compare(c, fp::key(c.f[2]) <= fp::key(c.f[0]));
    c.budget -= 10;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(reg(c, s0) + panel_seleccion_modo::temporizador_estado, c.f[2]);  if (t) { goto L_00268CD8; } }
    c.f[2] = ld32(reg(c, s0) + panel_seleccion_modo::progreso_fundido);
    c.r[v1].sd[0] = sx(0x3C360000u);
    c.r[v1].d[0] = c.r[v1].d[0] | 2913ull;  // = 0.011111111f
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[1] = 0u;
    c.f[3] = reg(c, v1);
    c.f[0] = reg(c, v0);
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[20]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 13;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(reg(c, s0) + panel_seleccion_modo::progreso_fundido, c.f[1]);  if (t) { goto L_00268CD8; } }
    st32(reg(c, s0) + panel_seleccion_modo::progreso_fundido, c.f[0]);
    li(c, v0, 1u);
    li(c, v1, ld32(reg(c, s0)));
    c.r[v1].d[0] = ld16(reg(c, v1) + 32u);
    c.budget -= 6;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].d[0] = ld8(reg(c, s0) + panel_seleccion_modo::mensaje_mostrado);
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            c.r[a1].d[0] = 6ull;
            li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::ventana_texto));
            li(c, t9, ld32(reg(c, a0) + ventana_texto::tabla_virtual));
            li(c, t9, ld32(reg(c, t9) + 180u));
            c.budget -= 5;
            VCALL(0x0026892Cu);
            li(c, v0, 1u);
            st8(reg(c, s0) + panel_seleccion_modo::mensaje_mostrado, u8(reg(c, v0)));
            c.budget -= 4;
            li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::ventana_texto)); CALL(fn::set_short_at_604_to_6000_00140900, 0x0026893Cu);
            li(c, v0, 3u);
            c.budget -= 3;
            { const bool t = 0ull == 0ull; st32(reg(c, s0) + panel_seleccion_modo::estado, reg(c, v0));  if (t) { goto L_00268CD8; } }
        }
    }
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::opcion_elegida));
    li(c, v0, 1u);
    li(c, v1, ld32(reg(c, s0) + panel_seleccion_modo::base_tabla_opciones));
    li(c, a0, reg(c, a0) << 1);
    li(c, v1, reg(c, v1) + reg(c, a0));
    c.r[v1].sd[0] = i16(ld16(reg(c, v1)));
    c.budget -= 8;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        c.budget -= 2;
        c.r[a1].d[0] = 5ull;
        YIELD_AT(0x00268918u);
    } else {
        c.r[v0].sd[0] = sx(0x00470000u);
        li(c, v0, reg(c, v0) - 4264u);
        li(c, v0, reg(c, v0) + reg(c, a0));
        c.r[a1].d[0] = ld16(reg(c, v0));
        c.budget -= 4;
    }
L_00268918:;
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::ventana_texto));
    li(c, t9, ld32(reg(c, a0) + ventana_texto::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 180u));
    c.budget -= 5;
    VCALL(0x0026892Cu);
L_0026892C:;
    li(c, v0, 1u);
    st8(reg(c, s0) + panel_seleccion_modo::mensaje_mostrado, u8(reg(c, v0)));
    c.budget -= 4;
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::ventana_texto)); CALL(fn::set_short_at_604_to_6000_00140900, 0x0026893Cu);
L_0026893C:;
    li(c, v0, 3u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32(reg(c, s0) + panel_seleccion_modo::estado, reg(c, v0));  if (t) { goto L_00268CD8; } }
L_00268948:;
    c.r[v1].sd[0] = sx(f32(1.0f));
    li(c, v0, 1u);
    st32(reg(c, s0) + panel_seleccion_modo::progreso_fundido, reg(c, v1));
    li(c, v1, ld32(reg(c, s0)));
    c.r[v1].d[0] = ld16(reg(c, v1) + 32u);
    c.budget -= 7;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].d[0] = ld8(reg(c, s0) + panel_seleccion_modo::mensaje_mostrado);
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            c.r[a1].d[0] = 6ull;
            li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::ventana_texto));
            li(c, t9, ld32(reg(c, a0) + ventana_texto::tabla_virtual));
            li(c, t9, ld32(reg(c, t9) + 180u));
            c.budget -= 5;
            VCALL(0x002689BCu);
            c.budget -= 2;
            li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::ventana_texto)); CALL(fn::set_short_at_604_to_6000_00140900, 0x002689C4u);
            li(c, v0, 3u);
            c.budget -= 3;
            { const bool t = 0ull == 0ull; st32(reg(c, s0) + panel_seleccion_modo::estado, reg(c, v0));  if (t) { goto L_00268CD8; } }
        }
    }
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::opcion_elegida));
    li(c, v0, 1u);
    li(c, v1, ld32(reg(c, s0) + panel_seleccion_modo::base_tabla_opciones));
    li(c, a0, reg(c, a0) << 1);
    li(c, v1, reg(c, v1) + reg(c, a0));
    c.r[v1].sd[0] = i16(ld16(reg(c, v1)));
    c.budget -= 8;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        c.budget -= 2;
        c.r[a1].d[0] = 5ull;
        YIELD_AT(0x002689A8u);
    } else {
        c.r[v0].sd[0] = sx(0x00470000u);
        li(c, v0, reg(c, v0) - 4264u);
        li(c, v0, reg(c, v0) + reg(c, a0));
        c.r[a1].d[0] = ld16(reg(c, v0));
        c.budget -= 4;
    }
L_002689A8:;
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::ventana_texto));
    li(c, t9, ld32(reg(c, a0) + ventana_texto::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 180u));
    c.budget -= 5;
    VCALL(0x002689BCu);
L_002689BC:;
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::ventana_texto)); CALL(fn::set_short_at_604_to_6000_00140900, 0x002689C4u);
L_002689C4:;
    li(c, v0, 3u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32(reg(c, s0) + panel_seleccion_modo::estado, reg(c, v0));  if (t) { goto L_00268CD8; } }
L_002689D0:;
    li(c, v0, ld32(reg(c, s0) + panel_seleccion_modo::ventana_texto));
    c.r[v0].d[0] = ld8(reg(c, v0) + ventana_texto::banderas);
    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00268CD8; } }
    li(c, v0, 4u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32(reg(c, s0) + panel_seleccion_modo::estado, reg(c, v0));  if (t) { goto L_00268CD8; } }
L_002689F4:;
    li(c, v0, ld32(reg(c, s0) + panel_seleccion_modo::sentido_retroceso));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        li(c, v0, ld32(reg(c, s0) + panel_seleccion_modo::opcion_elegida));
        li(c, v0, reg(c, v0) + 1u);
        st32(reg(c, s0) + panel_seleccion_modo::opcion_elegida, reg(c, v0));
        li(c, v1, ld32(reg(c, s0) + panel_seleccion_modo::opcion_elegida));
        c.r[v0].sd[0] = i16(ld16(reg(c, s0) + panel_seleccion_modo::cantidad_opciones));
        c.r[v0].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 8;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            st32(reg(c, s0) + panel_seleccion_modo::opcion_elegida, 0u);
        }
    } else {
        li(c, v0, ld32(reg(c, s0) + panel_seleccion_modo::opcion_elegida));
        li(c, v0, reg(c, v0) - 1u);
        st32(reg(c, s0) + panel_seleccion_modo::opcion_elegida, reg(c, v0));
        li(c, v0, ld32(reg(c, s0) + panel_seleccion_modo::opcion_elegida));
        c.budget -= 6;
        if (c.r[v0].sd[0] < 0) {
            c.r[v0].sd[0] = i16(ld16(reg(c, s0) + panel_seleccion_modo::cantidad_opciones));
            li(c, v0, reg(c, v0) - 1u);
            st32(reg(c, s0) + panel_seleccion_modo::opcion_elegida, reg(c, v0));
            c.budget -= 3;
        }
    }
    li(c, v1, ld32(reg(c, s0)));
    li(c, v0, 1u);
    c.r[v1].d[0] = ld16(reg(c, v1) + 32u);
    c.budget -= 5;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].d[0] = ld8(reg(c, s0) + panel_seleccion_modo::mensaje_mostrado);
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            c.r[a1].d[0] = 6ull;
            li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::ventana_texto));
            c.budget -= 3;
            li(c, a2, 1u); CALL(fn::text_window_show_line_00142380, 0x00268AB0u);
            c.budget -= 2;
            li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::ventana_texto)); CALL(fn::set_short_at_604_to_6000_00140900, 0x00268AB8u);
            li(c, v0, 4u);
            c.budget -= 3;
            { const bool t = 0ull == 0ull; st32(reg(c, s0) + panel_seleccion_modo::estado, reg(c, v0));  if (t) { goto L_00268CD8; } }
        }
    }
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::opcion_elegida));
    li(c, v0, 1u);
    li(c, v1, ld32(reg(c, s0) + panel_seleccion_modo::base_tabla_opciones));
    li(c, a0, reg(c, a0) << 1);
    li(c, v1, reg(c, v1) + reg(c, a0));
    c.r[v1].sd[0] = i16(ld16(reg(c, v1)));
    c.budget -= 8;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        c.budget -= 2;
        c.r[a1].d[0] = 5ull;
        YIELD_AT(0x00268AA4u);
    } else {
        c.r[v0].sd[0] = sx(0x00470000u);
        li(c, v0, reg(c, v0) - 4264u);
        li(c, v0, reg(c, v0) + reg(c, a0));
        c.r[a1].d[0] = ld16(reg(c, v0));
        c.budget -= 4;
    }
L_00268AA4:;
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::ventana_texto));
    c.budget -= 3;
    li(c, a2, 1u); CALL(fn::text_window_show_line_00142380, 0x00268AB0u);
L_00268AB0:;
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::ventana_texto)); CALL(fn::set_short_at_604_to_6000_00140900, 0x00268AB8u);
L_00268AB8:;
    li(c, v0, 4u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32(reg(c, s0) + panel_seleccion_modo::estado, reg(c, v0));  if (t) { goto L_00268CD8; } }
L_00268AC4:;
    li(c, v0, ld32(reg(c, s0) + panel_seleccion_modo::sprites_paneles));
    li(c, a1, ld32(reg(c, v0) + 544u));
    c.budget -= 4;
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::conjunto_sprites)); CALL(fn::set_word_at_0_003B18A0, 0x00268AD4u);
L_00268AD4:;
    li(c, v1, ld32(reg(c, s0) + panel_seleccion_modo::sprites_paneles));
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 124u, reg(c, v0));
    st32(sp0 + 112u, 0u);
    st32(sp0 + 116u, 0u);
    st32(sp0 + 120u, 0u);
    ld128(align16(reg(c, v1) + 416u), c.r[v0]);
    st128(align16(sp0 + 112u), c.r[v0]);
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::conjunto_sprites));
    c.budget -= 11;
    li(c, a1, sp0 + 112u); CALL(fn::copy_vec4_from_arg_to_offset_16_003B1890, 0x00268B00u);
L_00268B00:;
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::conjunto_sprites)); CALL(fn::menu_reset_sprite_rects_and_layout_003B17B0, 0x00268B08u);
L_00268B08:;
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::conjunto_sprites)); CALL(fn::call_each_003B14B0, 0x00268B10u);
L_00268B10:;
    st32(reg(c, s0) + panel_seleccion_modo::temporizador_estado, 0u);
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::ventana_texto)); CALL(fn::restart_window_001408C0, 0x00268B1Cu);
L_00268B1C:;
    li(c, v0, 8u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32(reg(c, s0) + panel_seleccion_modo::estado, reg(c, v0));  if (t) { goto L_00268CD8; } }
L_00268B28:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.r[v1].sd[0] = sx(0x3C750000u);
    c.f[1] = ld32(reg(c, s0) + panel_seleccion_modo::progreso_fundido);
    c.r[v1].d[0] = c.r[v1].d[0] | 49807ull;  // = 0.015f
    c.f[2] = ld32(reg(c, v0) + 5904u);
    c.f[0] = 0u;
    c.f[3] = reg(c, v1);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[1] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[2]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 12;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(reg(c, s0) + panel_seleccion_modo::progreso_fundido, c.f[1]);
        if (t) {
            c.budget -= 2;
            st32(reg(c, s0) + panel_seleccion_modo::progreso_fundido, c.f[0]);
            YIELD_AT(0x00268B58u);
        }
    }
L_00268B58:;
    c.f[1] = ld32(reg(c, s0) + panel_seleccion_modo::temporizador_estado);
    c.r[v0].sd[0] = sx(f32(180.0f));
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 7;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
        c.budget -= 3;
        { const bool t = 0ull == 0ull; st32(reg(c, s0) + panel_seleccion_modo::temporizador_estado, c.f[0]);  if (t) { YIELD_AT(0x00268CC8u); goto L_00268CC8; } }
    }
    c.r[v0].d[0] = ld8(reg(c, s0) + panel_seleccion_modo::sonido_reproducido);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00268C88; } }
    li(c, a3, ld32(reg(c, s0)));
    c.r[a2].sd[0] = sx(0x003E0000u);
    li(c, a2, reg(c, a2) + 448u);
    li(c, a1, sp0 + 80u);
    li(c, a0, 7u);
    c.budget -= 5;
L_00268B94:;
    { bool again;
    do {
        c.r[v1].sd[0] = i16(ld16(reg(c, a2)));
        li(c, a0, reg(c, a0) - 1u);
        c.r[v0].sd[0] = i16(ld16(reg(c, a2) + 2u));
        st16(reg(c, a1), u16(reg(c, v1)));
        st16(reg(c, a1) + 2u, u16(reg(c, v0)));
        li(c, a2, reg(c, a2) + 4u);
        c.budget -= 8;
        again = c.r[a0].sd[0] > 0; li(c, a1, reg(c, a1) + 4u);
        if (again) { YIELD_AT(0x00268B94u); }
    } while (again); }
    c.r[v0].d[0] = ld16(sp0 + 96u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00268BDC; } }
    li(c, a0, ld32(reg(c, a3) + 40u));
    li(c, a2, 127u);
    c.r[a1].d[0] = ld16(sp0 + 98u);
    c.budget -= 5;
    li(c, a3, 64u); CALL(fn::sound_bank_play_001CC8C0, 0x00268BD4u);
L_00268BD4:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, a3, ld32(reg(c, s0)));  if (t) { goto L_00268C04; } }
L_00268BDC:;
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x00268BE4u);
L_00268BE4:;
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x00268BECu);
L_00268BEC:;
    li(c, a0, ld32(reg(c, v0) + 16u));
    li(c, a2, 127u);
    c.r[a1].d[0] = ld16(sp0 + 98u);
    c.budget -= 5;
    li(c, a3, 64u); CALL(fn::sound_bank_play_001CC8C0, 0x00268C00u);
L_00268C00:;
    li(c, a3, ld32(reg(c, s0)));
    c.budget -= 1;
L_00268C04:;
    c.r[a2].sd[0] = sx(0x003E0000u);
    li(c, a2, reg(c, a2) + 448u);
    li(c, a1, sp0 + 48u);
    li(c, a0, 7u);
    c.budget -= 4;
L_00268C14:;
    { bool again;
    do {
        c.r[v1].sd[0] = i16(ld16(reg(c, a2)));
        li(c, a0, reg(c, a0) - 1u);
        c.r[v0].sd[0] = i16(ld16(reg(c, a2) + 2u));
        st16(reg(c, a1), u16(reg(c, v1)));
        st16(reg(c, a1) + 2u, u16(reg(c, v0)));
        li(c, a2, reg(c, a2) + 4u);
        c.budget -= 8;
        again = c.r[a0].sd[0] > 0; li(c, a1, reg(c, a1) + 4u);
        if (again) { YIELD_AT(0x00268C14u); }
    } while (again); }
    c.r[v0].d[0] = ld16(sp0 + 60u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00268C5C; } }
    li(c, a0, ld32(reg(c, a3) + 40u));
    li(c, a2, 127u);
    c.r[a1].d[0] = ld16(sp0 + 62u);
    c.budget -= 5;
    li(c, a3, 64u); CALL(fn::sound_bank_play_001CC8C0, 0x00268C54u);
L_00268C54:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, v0, 1u);  if (t) { goto L_00268C84; } }
L_00268C5C:;
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x00268C64u);
L_00268C64:;
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x00268C6Cu);
L_00268C6C:;
    li(c, a0, ld32(reg(c, v0) + 16u));
    li(c, a2, 127u);
    c.r[a1].d[0] = ld16(sp0 + 62u);
    c.budget -= 5;
    li(c, a3, 64u); CALL(fn::sound_bank_play_001CC8C0, 0x00268C80u);
L_00268C80:;
    li(c, v0, 1u);
    c.budget -= 1;
L_00268C84:;
    st8(reg(c, s0) + panel_seleccion_modo::sonido_reproducido, u8(reg(c, v0)));
    c.budget -= 1;
L_00268C88:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.r[v1].sd[0] = sx(0x3C030000u);
    c.f[2] = ld32(reg(c, s0) + panel_seleccion_modo::fase_ciclo);
    c.r[a0].d[0] = c.r[v1].d[0] | 4719ull;  // = 0.008f
    c.f[3] = ld32(reg(c, v0) + 5904u);
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.f[1] = 0u;
    c.f[4] = reg(c, a0);
    c.f[0] = reg(c, v1);
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[3]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 15;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(reg(c, s0) + panel_seleccion_modo::fase_ciclo, c.f[1]);
        if (!t) {
            st32(reg(c, s0) + panel_seleccion_modo::fase_ciclo, c.f[0]);
            c.budget -= 1;
        }
    }
L_00268CC8:;
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::conjunto_sprites));
    c.f[13] = ld32(reg(c, s0) + panel_seleccion_modo::progreso_fundido);
    c.budget -= 4;
    c.f[12] = c.f[20]; CALL(fn::add_clamp_then_call_3b1530_003B1740, 0x00268CD8u);
L_00268CD8:;
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::ventana_texto));
    li(c, t9, ld32(reg(c, a0) + ventana_texto::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 184u));
    c.budget -= 5;
    VCALL(0x00268CECu);
L_00268CEC:;
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::icono_animado));
    c.budget -= 3;
    if (c.r[a0].d[0] == 0ull) {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::mode_panels_layout_00268D80, 0x00268D3Cu);
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 32u);
        c.f[20] = ld32(sp0);
        ld128(align16(sp0 + 16u), c.r[s0]);
        c.budget -= 4;
        RETURN_FRAME(128);
    }
    li(c, v0, ld32(reg(c, s0) + panel_seleccion_modo::ventana_texto));
    c.r[v0].d[0] = ld8(reg(c, v0) + ventana_texto::banderas_extra);
    c.r[v0].d[0] = c.r[v0].d[0] & 64ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 6;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        c.r[a1].d[0] = 0ull; CALL(fn::set_child_flag_clear_field_424_00142DF0, 0x00268D28u);
        li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::icono_animado));
        c.budget -= 1;
        c.budget -= 2;
        c.f[12] = c.f[20]; CALL(fn::animate_frame_00142CC0, 0x00268D34u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::mode_panels_layout_00268D80, 0x00268D3Cu);
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 32u);
        c.f[20] = ld32(sp0);
        ld128(align16(sp0 + 16u), c.r[s0]);
        c.budget -= 4;
        RETURN_FRAME(128);
    }
    c.budget -= 2;
    li(c, a1, 1u); CALL(fn::set_child_flag_clear_field_424_00142DF0, 0x00268D18u);
L_00268D18:;
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::icono_animado));
    c.budget -= 2;
    c.f[12] = c.f[20]; CALL(fn::animate_frame_00142CC0, 0x00268D34u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::mode_panels_layout_00268D80, 0x00268D3Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 32u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 4;
    RETURN_FRAME(128);
L_00268D28:;
    li(c, a0, ld32(reg(c, s0) + panel_seleccion_modo::icono_animado));
    c.budget -= 1;
    c.budget -= 2;
    c.f[12] = c.f[20]; CALL(fn::animate_frame_00142CC0, 0x00268D34u);
L_00268D34:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::mode_panels_layout_00268D80, 0x00268D3Cu);
L_00268D3C:;
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 32u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 4;
    RETURN_FRAME(128);
}

// FUN_00269810: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 1363C0, 1CC8C0, 1D8D00, 1D8D30, 269D80, 26A9C0, 26B8B0, 329D40. Evidencia: traduccion. Confianza: baja.
bool menu_mode_intro_construct_with_submenus_00269810(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 128u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(f32(20.0f));
    st64(sp0 + 32u, c.r[ra].d[0]);
    c.f[3] = reg(c, v0);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[v1].sd[0] = sx(f32(1.0f));
    st128(align16(sp0), c.r[s0]);
    c.r[v0].sd[0] = sx(f32(-5.0f));
    st32(reg(c, a0), reg(c, a1));
    c.f[1] = reg(c, v0);
    st32(reg(c, a0) + 4u, reg(c, a2));
    c.r[s0].d[0] = c.r[a0].d[0];
    li(c, a1, ld32(reg(c, a0) + 4u));
    c.f[5] = 0u;
    st32(sp0 + 108u, reg(c, v1));
    ld128(align16(reg(c, a1) + 336u), c.r[v0]);
    st128(align16(reg(c, s0) + intro_modo_construccion::posicion), c.r[v0]);
    st32(reg(c, a0) + 64u, reg(c, v1));
    c.f[4] = ld32(reg(c, a0) + 24u);
    c.f[2] = ld32(reg(c, a0) + 20u);
    c.f[0] = ld32(reg(c, a0) + 16u);
    c.f[3] = fp::ee::add(c.fcr31, c.f[4], c.f[3]);
    li(c, a0, 80u);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[5]);
    st32(sp0 + 104u, c.f[3]);
    st32(sp0 + 100u, c.f[1]);
    st32(sp0 + 96u, c.f[0]);
    ld128(align16(sp0 + 96u), c.r[v0]);
    c.budget -= 31;
    st128(align16(reg(c, s0) + 48u), c.r[v0]); CALL(fn::operator_new_00100590, 0x0026988Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.f[12] = ld32(reg(c, s0) + 64u);
            c.r[v0].sd[0] = sx(f32(1.0f));
            c.r[a0].d[0] = c.r[s1].d[0];
            li(c, a1, sp0 + 80u);
            li(c, a2, reg(c, s0) + 48u);
            st32(sp0 + 80u, reg(c, v0));
            st32(sp0 + 84u, reg(c, v0));
            st32(sp0 + 88u, reg(c, v0));
            c.budget -= 10;
            st32(sp0 + 92u, 0u); CALL(fn::object_construct_with_vec4_and_float_00329D40, 0x0026997Cu);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 1568u);
            c.budget -= 4;
            st32(reg(c, s1) + objeto_con_vector::tabla_virtual, reg(c, v0));
            YIELD_AT(0x00269894u);
        }
    }
    st32(reg(c, s0) + 32u, reg(c, s1));
    li(c, a1, ld32(reg(c, s0) + 32u));
    c.budget -= 4;
    li(c, a0, ld32(reg(c, s0) + 4u)); CALL(fn::call_001d8d30_00321c40_001D8D30, 0x002698A4u);
    li(c, a0, ld32(reg(c, s0) + 4u));
    c.budget -= 3;
    li(c, a1, 1u); CALL(fn::set_word_224_from_byte_001D8D00, 0x002698B0u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_menu_0026B8B0, 0x002698B8u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_menu_0026A9C0, 0x002698C0u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::menu_mode_intro_sprites_construct_00269D80, 0x002698C8u);
    li(c, a3, ld32(reg(c, s0)));
    c.r[a2].sd[0] = sx(0x003E0000u);
    li(c, a2, reg(c, a2) + 448u);
    li(c, a1, sp0 + 48u);
    li(c, a0, 7u);
    c.budget -= 5;
    { bool again;
    do {
        c.r[v1].sd[0] = i16(ld16(reg(c, a2)));
        li(c, a0, reg(c, a0) - 1u);
        c.r[v0].sd[0] = i16(ld16(reg(c, a2) + 2u));
        st16(reg(c, a1), u16(reg(c, v1)));
        st16(reg(c, a1) + 2u, u16(reg(c, v0)));
        li(c, a2, reg(c, a2) + 4u);
        c.budget -= 8;
        again = c.r[a0].sd[0] > 0; li(c, a1, reg(c, a1) + 4u);
        if (again) { YIELD_AT(0x002698DCu); }
    } while (again); }
    c.r[v0].d[0] = ld16(sp0 + 68u);
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        li(c, a0, ld32(reg(c, a3) + 40u));
        li(c, a2, 127u);
        c.r[a1].d[0] = ld16(sp0 + 70u);
        c.budget -= 5;
        li(c, a3, 64u); CALL(fn::sound_bank_play_001CC8C0, 0x0026991Cu);
        c.budget -= 2;
        st16(reg(c, s0) + intro_modo_construccion::contador_avance, u16(0u));
    } else {
        c.budget -= 2;
        CALL(fn::get_game_001363C0, 0x0026992Cu);
        c.budget -= 2;
        CALL(fn::get_game_001363C0, 0x00269934u);
        li(c, a0, ld32(reg(c, v0) + juego::banco_sonidos));
        li(c, a2, 127u);
        c.r[a1].d[0] = ld16(sp0 + 70u);
        c.budget -= 5;
        li(c, a3, 64u); CALL(fn::sound_bank_play_001CC8C0, 0x00269948u);
        st16(reg(c, s0) + intro_modo_construccion::contador_avance, u16(0u));
        c.budget -= 1;
    }
    c.budget -= 2;
    st16(reg(c, s0) + intro_modo_construccion::estado_secuencia, u16(0u));
    c.r[ra].d[0] = ld64(sp0 + 32u);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 5;
    RETURN_FRAME(128);
}

// FUN_00269D80: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 14AD90, 14C5F0, 14C710, 15F010, 15F020, 15F030, 15F040; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_mode_intro_sprites_construct_00269D80(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 176u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    li(c, a0, 784u);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.budget -= 14;
    st128(align16(sp0), c.r[s0]); CALL(fn::operator_new_array_00100480, 0x00269DB8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (!t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[a2].sd[0] = sx(0x00150000u);
            c.r[a0].d[0] = c.r[s0].d[0];
            li(c, a1, reg(c, a1) - 15808u);
            li(c, a2, reg(c, a2) - 16208u);
            li(c, a3, 384u);
            c.budget -= 8;
            li(c, t0, 2u); CALL(fn::construct_new_array_001022A0, 0x00269DE0u);
            c.r[s0].d[0] = c.r[v0].d[0];
            c.budget -= 1;
        }
    }
    li(c, a0, 112u);
    c.budget -= 3;
    st32(reg(c, s5) + intro_modo_construccion::arreglo_submenus, reg(c, s0)); CALL(fn::operator_new_array_00100480, 0x00269DF0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (!t) {
            c.r[a1].sd[0] = sx(0x00270000u);
            c.r[a0].d[0] = c.r[s0].d[0];
            li(c, a1, reg(c, a1) - 24176u);
            c.r[a2].d[0] = 0ull;
            li(c, a3, 48u);
            c.budget -= 7;
            li(c, t0, 2u); CALL(fn::construct_new_array_001022A0, 0x00269E14u);
            c.r[s0].d[0] = c.r[v0].d[0];
            c.budget -= 1;
        }
    }
    st32(reg(c, s5) + 104u, reg(c, s0));
    c.r[s6].sd[0] = sx(0x00470000u);
    c.r[s4].d[0] = 0ull;
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = 0ull;
    li(c, s6, reg(c, s6) - 4288u);
    li(c, s7, sp0 + 164u);
    li(c, s8, sp0 + 168u);
    c.budget -= 8;
    { bool again;
    do {
        li(c, v1, ld32(reg(c, s5) + intro_modo_construccion::arreglo_submenus));
        li(c, v0, ld32(reg(c, s5) + 104u));
        li(c, s3, reg(c, v1) + reg(c, s1));
        li(c, t9, ld32(reg(c, s3) + 8u));
        li(c, s2, reg(c, v0) + reg(c, s0));
        li(c, t9, ld32(reg(c, t9) + 20u));
        c.budget -= 8;
        c.r[a0].d[0] = c.r[s3].d[0]; VCALL(0x00269E58u);
        li(c, v0, ld32(reg(c, s5)));
        c.r[v1].d[0] = ld16(reg(c, s6));
        li(c, v0, ld32(reg(c, v0) + 16u));
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, ld32(reg(c, v0)));
        st32(reg(c, s3) + 160u, reg(c, v0));
        st32(reg(c, s3) + 172u, 0u);
        st32(reg(c, s3) + 176u, 0u);
        li(c, v0, ld32(reg(c, s3) + 160u));
        c.r[v0].d[0] = ld16(reg(c, v0) + 52u);
        c.budget -= 13;
        if (c.r[v0].sd[0] >= 0) {
            c.f[0] = reg(c, v0);
            c.budget -= 3;
            c.f[1] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, reg(c, v0) >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[1] = fp::cvt_s_w(c.f[0]);
            c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
            c.budget -= 7;
        }
        c.r[v0].sd[0] = sx(f32(1.0f));
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32(reg(c, s3) + 180u, c.f[0]);
        li(c, v0, ld32(reg(c, s3) + 160u));
        c.r[v0].d[0] = ld16(reg(c, v0) + 54u);
        c.budget -= 9;
        if (c.r[v0].sd[0] >= 0) {
            c.f[0] = reg(c, v0);
            c.budget -= 3;
            c.f[1] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, reg(c, v0) >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[1] = fp::cvt_s_w(c.f[0]);
            c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
            c.budget -= 7;
        }
        c.r[v0].sd[0] = sx(f32(1.0f));
        c.r[a0].d[0] = c.r[s3].d[0];
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.budget -= 7;
        st32(reg(c, s3) + 184u, c.f[0]); CALL(fn::member_48_mode_0_2_0014C710, 0x00269F1Cu);
        c.r[v0].sd[0] = sx(f32(256.0f));
        c.r[v1].sd[0] = sx(f32(180.0f));
        st32(sp0 + 160u, reg(c, v0));
        c.r[v0].sd[0] = sx(f32(100.0f));
        st32(reg(c, s7), reg(c, v1));
        st32(reg(c, s8), reg(c, v0));
        c.r[v1].sd[0] = sx(f32(1.0f));
        li(c, v0, sp0 + 172u);
        st32(reg(c, v0), reg(c, v1));
        ld128(align16(sp0 + 160u), c.r[v0]);
        st128(align16(reg(c, s2) + 16u), c.r[v0]);
        st32(reg(c, s2), reg(c, v1));
        st32(reg(c, s2) + 4u, reg(c, v1));
        li(c, v0, ld32(reg(c, s3) + 160u));
        c.r[v0].d[0] = ld16(reg(c, v0) + 52u);
        c.budget -= 17;
        if (c.r[v0].sd[0] >= 0) {
            c.f[0] = reg(c, v0);
            c.budget -= 3;
            c.f[0] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, reg(c, v0) >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
            c.budget -= 7;
        }
        st32(reg(c, s2) + 32u, c.f[0]);
        li(c, v0, ld32(reg(c, s3) + 160u));
        c.r[v0].d[0] = ld16(reg(c, v0) + 54u);
        c.budget -= 5;
        if (c.r[v0].sd[0] >= 0) {
            c.f[0] = reg(c, v0);
            c.budget -= 3;
            c.f[0] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, reg(c, v0) >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
            c.budget -= 7;
        }
        st32(reg(c, s2) + 36u, c.f[0]);
        c.r[v0].sd[0] = sx(f32(2.0f));
        c.f[3] = ld32(reg(c, s2) + 32u);
        c.f[2] = ld32(reg(c, s2) + 4u);
        c.f[4] = reg(c, v0);
        c.f[1] = ld32(reg(c, s2) + 16u);
        c.f[0] = 0u;
        c.f[2] = fp::ee::mul(c.fcr31, c.f[2], c.f[3]);
        c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[4]);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[2]);
        st32(reg(c, s3) + 32u, c.f[1]);
        c.f[3] = ld32(reg(c, s2) + 36u);
        c.f[2] = ld32(reg(c, s2) + 4u);
        c.f[1] = ld32(reg(c, s2) + 20u);
        c.f[2] = fp::ee::mul(c.fcr31, c.f[2], c.f[3]);
        c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[4]);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[2]);
        st32(reg(c, s3) + 36u, c.f[1]);
        c.f[2] = ld32(reg(c, s2) + 32u);
        c.f[1] = ld32(reg(c, s2) + 4u);
        c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[2]);
        st32(reg(c, s3) + 164u, c.f[1]);
        c.f[2] = ld32(reg(c, s2) + 36u);
        c.f[1] = ld32(reg(c, s2) + 4u);
        c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[2]);
        st32(reg(c, s3) + 168u, c.f[1]);
        c.f[12] = ld32(reg(c, s2));
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 30;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.f[12] = c.f[0];
            c.budget -= 3;
            li(c, a0, reg(c, s3) + 192u); CALL(fn::set_float_at_12_0015F010, 0x0026A150u);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x0026A048u); goto L_0026A048; } }
        }
        c.budget -= 2;
        li(c, a0, reg(c, s3) + 192u); CALL(fn::set_float_at_12_0015F010, 0x0026A044u);
        c.budget -= 1;
L_0026A048:;
        li(c, t9, ld32(reg(c, s3) + 8u));
        li(c, t9, ld32(reg(c, t9) + 36u));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s3].d[0]; VCALL(0x0026A058u);
        li(c, s4, reg(c, s4) + 1u);
        li(c, s1, reg(c, s1) + 384u);
        c.r[v0].d[0] = c.r[s4].sd[0] < 2ll ? 1ull : 0ull;
        li(c, s0, reg(c, s0) + 48u);
        c.budget -= 6;
        again = c.r[v0].d[0] != 0ull; li(c, s6, reg(c, s6) + 2u);
        if (again) { YIELD_AT(0x00269E38u); }
    } while (again); }
    c.budget -= 2;
    li(c, a0, 304u); CALL(fn::operator_new_00100590, 0x0026A078u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (!t) {
            c.r[a0].d[0] = c.r[s0].d[0];
            c.budget -= 3;
            li(c, a1, 1u); CALL(fn::sprite_quad_construct_with_vertex_block_0014AD90, 0x0026A08Cu);
        }
    }
    st32(reg(c, s5) + intro_modo_construccion::capa_sprites, reg(c, s0));
    li(c, a0, ld32(reg(c, s5) + intro_modo_construccion::capa_sprites));
    li(c, t9, ld32(reg(c, a0) + grupo_de_sprites_dibujo::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 20u));
    c.budget -= 6;
    VCALL(0x0026A0A4u);
    li(c, v0, ld32(reg(c, s5) + intro_modo_construccion::capa_sprites));
    c.f[12] = 0u;
    st32(reg(c, v0) + grupo_de_sprites_dibujo::posicion_x, 0u);
    li(c, v0, ld32(reg(c, s5) + intro_modo_construccion::capa_sprites));
    st32(reg(c, v0) + grupo_de_sprites_dibujo::posicion_y, 0u);
    c.budget -= 7;
    li(c, a0, ld32(reg(c, s5) + intro_modo_construccion::capa_sprites)); CALL(fn::sprite_set_depth_0014C5F0, 0x0026A0C0u);
    li(c, a0, ld32(reg(c, s5) + intro_modo_construccion::capa_sprites));
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.r[a1].sd[0] = sx(f32(640.0f));
    c.r[v1].sd[0] = sx(f32(448.0f));
    c.f[12] = reg(c, v0);
    st32(reg(c, a0) + grupo_de_sprites_dibujo::ancho, reg(c, a1));
    li(c, v0, ld32(reg(c, s5) + intro_modo_construccion::capa_sprites));
    st32(reg(c, v0) + grupo_de_sprites_dibujo::alto, reg(c, v1));
    li(c, v0, ld32(reg(c, s5) + intro_modo_construccion::capa_sprites));
    c.budget -= 11;
    li(c, a0, reg(c, v0) + grupo_de_sprites_dibujo::color); CALL(fn::set_float_at_0_0015F040, 0x0026A0ECu);
    li(c, v1, ld32(reg(c, s5) + intro_modo_construccion::capa_sprites));
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[12] = reg(c, v0);
    c.budget -= 5;
    li(c, a0, reg(c, v1) + grupo_de_sprites_dibujo::color); CALL(fn::set_float_at_4_0015F030, 0x0026A100u);
    li(c, v1, ld32(reg(c, s5) + intro_modo_construccion::capa_sprites));
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[12] = reg(c, v0);
    c.budget -= 5;
    li(c, a0, reg(c, v1) + grupo_de_sprites_dibujo::color); CALL(fn::set_float_at_8_0015F020, 0x0026A114u);
    li(c, v0, ld32(reg(c, s5) + intro_modo_construccion::capa_sprites));
    c.f[12] = 0u;
    c.budget -= 4;
    li(c, a0, reg(c, v0) + grupo_de_sprites_dibujo::color); CALL(fn::set_float_at_12_0015F010, 0x0026A124u);
    st32(reg(c, s5) + 112u, 0u);
    li(c, a0, ld32(reg(c, s5) + intro_modo_construccion::capa_sprites));
    li(c, t9, ld32(reg(c, a0) + grupo_de_sprites_dibujo::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 6;
    VCALL(0x0026A13Cu);
    c.budget -= 2;
    st16(reg(c, s5) + intro_modo_construccion::contador_pasos, u16(0u));
    c.r[ra].d[0] = ld64(sp0 + 144u);
    ld128(align16(sp0 + 128u), c.r[s8]);
    ld128(align16(sp0 + 112u), c.r[s7]);
    ld128(align16(sp0 + 96u), c.r[s6]);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 12;
    RETURN_FRAME(176);
}

// FUN_0026A1C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1AF5B0, 1E0AA0, 323B10, 323F00, 32F1C0, 32F300, 32F580, 32F6A0. Evidencia: traduccion. Confianza: baja.
bool menu_intro_particles_update_random_a_0026A1C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 336u); sp0 = reg(c, sp);
    st64(sp0 + 160u, c.r[ra].d[0]);
    st128(align16(sp0 + 144u), c.r[s8]);
    st128(align16(sp0 + 128u), c.r[s7]);
    st128(align16(sp0 + 112u), c.r[s6]);
    st128(align16(sp0 + 96u), c.r[s5]);
    st128(align16(sp0 + 80u), c.r[s4]);
    st128(align16(sp0 + 64u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0 + 12u, c.f[23]);
    st32(sp0 + 8u, c.f[22]);
    st32(sp0 + 4u, c.f[21]);
    st32(sp0, c.f[20]);
    c.r[v1].d[0] = ld16(reg(c, a0) + 88u);
    c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 20;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s3].d[0] = 0ull;  if (t) { goto L_0026A4C0; } }
    c.r[v1].sd[0] = sx(0x3CA30000u);
    c.r[s1].d[0] = 0ull;
    c.r[v1].d[0] = c.r[v1].d[0] | 55050ull;  // = 0.02f
    li(c, s8, sp0 + 196u);
    c.f[0] = reg(c, v1);
    li(c, s0, sp0 + 308u);
    li(c, s5, sp0 + 312u);
    li(c, s6, sp0 + 260u);
    c.f[21] = fp::ee::mul(c.fcr31, c.f[0], c.f[12]);
    c.r[v1].sd[0] = sx(0x3E4C0000u);
    c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;  // = 0.2f
    li(c, s7, sp0 + 264u);
    c.f[0] = reg(c, v1);
    c.f[20] = fp::ee::mul(c.fcr31, c.f[0], c.f[12]);
    c.budget -= 15;
L_0026A24C:;
    li(c, a0, ld32(reg(c, s4) + intro_modo_secuencia::particulas_a));
    li(c, v1, 100u);
    li(c, s2, reg(c, a0) + reg(c, s1));
    c.r[a0].d[0] = ld16(reg(c, s2));
    c.budget -= 6;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 1u);
        c.budget -= 3;
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            c.budget -= 2;
            if (c.r[a0].d[0] != 0ull) {
                c.budget -= 2;
                { const bool t = 0ull == 0ull;  if (t) { goto L_0026A4A8; } }
            }
            c.budget -= 2;
            CALL(fn::random_next_mt19937_001AF5B0, 0x0026A288u);
            c.budget -= 2;
            if (c.r[v0].sd[0] >= 0) {
                c.f[0] = reg(c, v0);
                c.budget -= 3;
                c.f[1] = fp::cvt_s_w(c.f[0]);
            } else {
                li(c, v1, reg(c, v0) >> 1);
                c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                c.f[0] = reg(c, v1);
                c.f[1] = fp::cvt_s_w(c.f[0]);
                c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
                c.budget -= 7;
            }
            c.r[v0].sd[0] = sx(0x4F800000u);
            c.f[0] = reg(c, v0);
            c.f[22] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 8;
            CALL(fn::random_next_mt19937_001AF5B0, 0x0026A2D8u);
            c.budget -= 2;
            if (c.r[v0].sd[0] >= 0) {
                c.f[0] = reg(c, v0);
                c.budget -= 3;
                c.f[1] = fp::cvt_s_w(c.f[0]);
            } else {
                li(c, v1, reg(c, v0) >> 1);
                c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                c.f[0] = reg(c, v1);
                c.f[1] = fp::cvt_s_w(c.f[0]);
                c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
                c.budget -= 7;
            }
            c.r[v0].sd[0] = sx(0x4F800000u);
            c.f[0] = reg(c, v0);
            c.f[23] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 8;
            CALL(fn::random_next_mt19937_001AF5B0, 0x0026A328u);
            c.budget -= 2;
            if (c.r[v0].sd[0] >= 0) {
                c.f[0] = reg(c, v0);
                c.budget -= 3;
                c.f[1] = fp::cvt_s_w(c.f[0]);
            } else {
                li(c, v1, reg(c, v0) >> 1);
                c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                c.f[0] = reg(c, v1);
                c.f[1] = fp::cvt_s_w(c.f[0]);
                c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
                c.budget -= 7;
            }
            c.r[v0].sd[0] = sx(0x4F800000u);
            c.r[a0].sd[0] = sx(f32(0.5f));
            c.f[0] = reg(c, v0);
            c.r[v1].sd[0] = sx(f32(1.0f));
            c.f[2] = reg(c, a0);
            c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
            li(c, v0, sp0 + 204u);
            st32(reg(c, v0), reg(c, v1));
            li(c, a0, reg(c, s2) + 16u);
            li(c, v0, sp0 + 200u);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[2]);
            st32(sp0 + 192u, c.f[0]);
            c.f[0] = fp::ee::mul(c.fcr31, c.f[2], c.f[22]);
            c.f[1] = fp::ee::sub(c.fcr31, c.f[23], c.f[2]);
            st32(reg(c, s8), c.f[1]);
            st32(reg(c, v0), c.f[0]);
            ld128(align16(sp0 + 192u), c.r[v0]);
            c.budget -= 19;
            st128(align16(reg(c, s2) + 16u), c.r[v0]); CALL(fn::vec3_normalize_00323F00, 0x0026A3A4u);
            c.budget -= 2;
            CALL(fn::random_next_mt19937_001AF5B0, 0x0026A3ACu);
            c.budget -= 2;
            if (c.r[v0].sd[0] >= 0) {
                c.f[0] = reg(c, v0);
                c.budget -= 3;
                c.f[1] = fp::cvt_s_w(c.f[0]);
            } else {
                li(c, v1, reg(c, v0) >> 1);
                c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                c.f[0] = reg(c, v1);
                c.f[1] = fp::cvt_s_w(c.f[0]);
                c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
                c.budget -= 7;
            }
            c.r[v0].sd[0] = sx(0x4F800000u);
            c.f[0] = reg(c, v0);
            c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 8;
            st32(reg(c, s2) + 36u, c.f[0]); CALL(fn::random_next_mt19937_001AF5B0, 0x0026A3FCu);
            c.budget -= 2;
            if (c.r[v0].sd[0] >= 0) {
                c.f[0] = reg(c, v0);
                c.budget -= 3;
                c.f[2] = fp::cvt_s_w(c.f[0]);
            } else {
                li(c, a0, reg(c, v0) >> 1);
                c.r[v1].d[0] = c.r[v0].d[0] & 1ull;
                c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
                c.f[0] = reg(c, a0);
                c.f[2] = fp::cvt_s_w(c.f[0]);
                c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[2]);
                c.budget -= 7;
            }
            c.r[a0].sd[0] = sx(0x4F800000u);
            c.r[v1].sd[0] = sx(f32(1.0f));
            c.f[1] = reg(c, a0);
            c.f[0] = reg(c, v1);
            c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            st32(reg(c, s2) + 32u, c.f[0]);
            c.r[v1].d[0] = ld16(reg(c, s2));
            li(c, v1, reg(c, v1) + 1u);
            st16(reg(c, s2), u16(reg(c, v1)));
            c.budget -= 11;
        }
        c.f[1] = ld32(reg(c, s2) + 32u);
        c.f[0] = 0u;
        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[21]);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 7;
        { const bool t = !(c.fcr31 & kFpuCondition); st32(reg(c, s2) + 32u, c.f[1]);  if (t) { goto L_0026A648; } }
        c.r[v1].d[0] = ld16(reg(c, s4) + intro_modo_secuencia::estado_secuencia);
        c.budget -= 3;
        { const bool t = c.r[v1].d[0] == estado_intro_modo::desplaza_entrada;  if (t) { goto L_0026A4C8; } }
        li(c, v1, 100u);
        c.budget -= 3;
        st16(reg(c, s2), u16(reg(c, v1)));
    } else {
        li(c, v0, ld32(reg(c, s4) + intro_modo_secuencia::sprites_particulas_a));
        c.r[a1].d[0] = c.r[s3].d[0];
        li(c, a2, reg(c, gp) - 30900u);
        c.budget -= 5;
        li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x0026A4A4u);
        c.budget -= 1;
    }
L_0026A4A8:;
    c.r[v1].d[0] = ld16(reg(c, s4) + intro_modo_secuencia::cantidad_particulas_a);
    li(c, s3, reg(c, s3) + 1u);
    c.r[v1].d[0] = c.r[s3].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull; li(c, s1, reg(c, s1) + 48u);  if (t) { YIELD_AT(0x0026A24Cu); goto L_0026A24C; } }
    c.budget -= 1;
L_0026A4C0:;
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 160u);
    ld128(align16(sp0 + 144u), c.r[s8]);
    c.f[23] = ld32(sp0 + 12u);
    ld128(align16(sp0 + 128u), c.r[s7]);
    c.f[22] = ld32(sp0 + 8u);
    ld128(align16(sp0 + 112u), c.r[s6]);
    c.f[21] = ld32(sp0 + 4u);
    ld128(align16(sp0 + 96u), c.r[s5]);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 16;
    RETURN_FRAME(336);
L_0026A4C8:;
    c.budget -= 2;
    CALL(fn::random_next_mt19937_001AF5B0, 0x0026A4D0u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[1] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
        c.budget -= 7;
    }
    c.r[v0].sd[0] = sx(0x4F800000u);
    c.f[0] = reg(c, v0);
    c.f[22] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 8;
    CALL(fn::random_next_mt19937_001AF5B0, 0x0026A520u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[1] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
        c.budget -= 7;
    }
    c.r[v0].sd[0] = sx(0x4F800000u);
    c.f[0] = reg(c, v0);
    c.f[23] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 8;
    CALL(fn::random_next_mt19937_001AF5B0, 0x0026A570u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[1] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
        c.budget -= 7;
    }
    c.r[v0].sd[0] = sx(0x4F800000u);
    c.r[a0].sd[0] = sx(f32(0.5f));
    c.f[0] = reg(c, v0);
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.f[2] = reg(c, a0);
    c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    li(c, v0, sp0 + 188u);
    st32(reg(c, v0), reg(c, v1));
    li(c, a0, reg(c, s2) + 16u);
    li(c, v0, sp0 + 180u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[2]);
    st32(sp0 + 176u, c.f[0]);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[23], c.f[2]);
    st32(reg(c, v0), c.f[1]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[2], c.f[22]);
    li(c, v0, sp0 + 184u);
    st32(reg(c, v0), c.f[0]);
    ld128(align16(sp0 + 176u), c.r[v0]);
    c.budget -= 20;
    st128(align16(reg(c, s2) + 16u), c.r[v0]); CALL(fn::vec3_normalize_00323F00, 0x0026A5F0u);
    c.budget -= 2;
    CALL(fn::random_next_mt19937_001AF5B0, 0x0026A5F8u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[1] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
        c.budget -= 7;
    }
    c.r[v1].sd[0] = sx(0x4F800000u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[0] = reg(c, v1);
    c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, s2) + 36u, c.f[0]);
    st32(reg(c, s2) + 32u, reg(c, v0));
    c.budget -= 8;
L_0026A648:;
    c.r[v1].sd[0] = sx(f32(1.0f));
    li(c, v0, sp0 + 316u);
    li(c, a0, sp0 + 224u);
    st32(reg(c, v0), reg(c, v1));
    li(c, a1, reg(c, s2) + 16u);
    c.r[v0].sd[0] = sx(f32(25.0f));
    st32(sp0 + 304u, 0u);
    c.f[12] = reg(c, v0);
    st32(reg(c, s0), 0u);
    c.budget -= 11;
    st32(reg(c, s5), 0u); CALL(fn::vec4_scale_00323B10, 0x0026A674u);
    c.f[12] = ld32(reg(c, s2) + 32u);
    li(c, a0, sp0 + 240u);
    c.budget -= 4;
    li(c, a1, sp0 + 224u); CALL(fn::vec4_scale_00323B10, 0x0026A684u);
    c.r[v1].sd[0] = sx(f32(1.0f));
    li(c, v0, sp0 + 268u);
    st32(reg(c, v0), reg(c, v1));
    c.f[5] = ld32(reg(c, s4) + intro_modo_secuencia::origen_y);
    li(c, v0, sp0 + 284u);
    st32(sp0 + 256u, 0u);
    st32(reg(c, v0), reg(c, v1));
    c.f[7] = ld32(reg(c, s4) + intro_modo_secuencia::origen_z);
    ld128(align16(sp0 + 240u), c.r[v1]);
    c.r[v0].sd[0] = sx(f32(-3.0f));
    c.f[2] = reg(c, v0);
    st32(reg(c, s6), 0u);
    st32(reg(c, s7), 0u);
    c.f[3] = ld32(reg(c, s4) + intro_modo_secuencia::origen_x);
    c.r[v0].sd[0] = sx(f32(4.0f));
    li(c, a0, sp0 + 320u);
    c.f[0] = reg(c, v0);
    li(c, a1, sp0 + 304u);
    c.f[8] = 0u;
    st128(align16(sp0 + 256u), c.r[v1]);
    li(c, v0, sp0 + 276u);
    c.f[4] = ld32(reg(c, s6));
    c.f[6] = ld32(reg(c, s7));
    c.f[1] = ld32(sp0 + 256u);
    c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[3], c.f[1]);
    st32(reg(c, v0), c.f[4]);
    c.f[6] = fp::ee::add(c.fcr31, c.f[7], c.f[6]);
    li(c, v0, sp0 + 280u);
    st32(sp0 + 272u, c.f[1]);
    st32(reg(c, v0), c.f[6]);
    ld128(align16(sp0 + 272u), c.r[v0]);
    st128(align16(sp0 + 304u), c.r[v0]);
    c.f[4] = ld32(sp0 + 304u);
    c.f[3] = ld32(reg(c, s0));
    c.f[1] = ld32(reg(c, s5));
    c.f[4] = fp::ee::add(c.fcr31, c.f[4], c.f[8]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 304u, c.f[4]);
    st32(reg(c, s0), c.f[2]);
    c.budget -= 43;
    st32(reg(c, s5), c.f[0]); CALL(fn::copy_three_words_from_source_001E0AA0, 0x0026A730u);
    li(c, v0, ld32(reg(c, s4) + intro_modo_secuencia::sprites_particulas_a));
    c.r[a1].d[0] = c.r[s3].d[0];
    li(c, a2, sp0 + 320u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_write_vec3_swapping_bank_0032F6A0, 0x0026A744u);
    c.f[1] = ld32(reg(c, s2) + 36u);
    c.r[v0].sd[0] = sx(f32(4.0f));
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition); st32(reg(c, s2) + 36u, c.f[1]);
        if (t) {
            c.budget -= 2;
            st32(reg(c, s2) + 36u, 0u);
            YIELD_AT(0x0026A768u);
        } else {
            c.budget -= 1;
        }
    }
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[0] = ld32(reg(c, s2) + 36u);
    li(c, v0, reg(c, v0) - 4352u);
    c.r[a1].d[0] = c.r[s3].d[0];
    li(c, a2, sp0 + 288u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, v1, c.f[0]);
    li(c, v1, reg(c, v1) << 4);
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.f[3] = ld32(reg(c, v0));
    c.f[2] = ld32(reg(c, v0) + 4u);
    c.f[1] = ld32(reg(c, v0) + 8u);
    c.f[0] = ld32(reg(c, v0) + 12u);
    st32(sp0 + 208u, c.f[3]);
    li(c, v0, sp0 + 212u);
    st32(reg(c, v0), c.f[2]);
    li(c, v0, sp0 + 216u);
    st32(reg(c, v0), c.f[1]);
    li(c, v0, sp0 + 220u);
    st32(reg(c, v0), c.f[0]);
    ld128(align16(sp0 + 208u), c.r[v0]);
    st128(align16(sp0 + 288u), c.r[v0]);
    li(c, v0, ld32(reg(c, s4) + intro_modo_secuencia::sprites_particulas_a));
    c.budget -= 26;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::object_toggle_bit_and_copy_vec4_0032F300, 0x0026A7D0u);
    c.f[2] = ld32(reg(c, s2) + 32u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[5] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[2]) <= fp::key(c.f[5]));
    c.budget -= 7;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        c.r[v1].d[0] = 0ull;
        YIELD_AT(0x0026A910u);
    } else {
        c.r[v0].sd[0] = sx(0x3E4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52428ull;  // = 0.19999999f
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[2]) < fp::key(c.f[0]));
        c.budget -= 7;
        if (!(!(c.fcr31 & kFpuCondition))) {
            c.r[v1].sd[0] = sx(0x40A00000u);
            c.r[v0].sd[0] = sx(0x3CCC0000u);
            c.r[a0].d[0] = c.r[v1].d[0] | 1ull;  // = 5.0000005f
            c.f[1] = reg(c, a0);
            c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.025f
            c.f[0] = reg(c, v1);
            c.r[v0].sd[0] = sx(0x4F000000u);
            c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[2]);
            c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
            c.f[0] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
            c.budget -= 15;
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[0] = fp::cvt_w_s(c.f[1]);
                li(c, v1, c.f[0]);
                c.budget -= 4;
                c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
            } else {
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                c.r[v0].sd[0] = sx(0x80000000u);
                c.f[0] = fp::cvt_w_s(c.f[0]);
                li(c, v1, c.f[0]);
                c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
                c.budget -= 7;
            }
            c.budget -= 2;
            c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        } else {
            c.r[v0].sd[0] = sx(0x3F4C0000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.8f
            c.f[0] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[2]) < fp::key(c.f[0]));
            c.budget -= 7;
            { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0026A970; } }
            c.f[4] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]);
            c.r[v0].sd[0] = sx(0x40A00000u);
            c.r[a0].d[0] = c.r[v0].d[0] | 1ull;  // = 5.0000005f
            c.r[v0].sd[0] = sx(0x3CCC0000u);
            c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.025f
            c.f[2] = 0u;
            c.r[v0].sd[0] = sx(0x4F000000u);
            c.f[3] = reg(c, a0);
            c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[5]);
            c.f[1] = reg(c, v1);
            c.f[2] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[4]);
            c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
            c.f[0] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
            c.budget -= 19;
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[0] = fp::cvt_w_s(c.f[1]);
                li(c, v1, c.f[0]);
                c.budget -= 4;
                c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
            } else {
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                c.r[v0].sd[0] = sx(0x80000000u);
                c.f[0] = fp::cvt_w_s(c.f[0]);
                li(c, v1, c.f[0]);
                c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
                c.budget -= 7;
            }
            c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
            c.budget -= 1;
        }
    }
L_0026A910:;
    li(c, v0, sp0 + 335u);
    st8(reg(c, v0), u8(reg(c, v1)));
    c.r[a1].d[0] = c.r[s3].d[0];
    li(c, v1, 255u);
    li(c, v0, sp0 + 333u);
    st8(reg(c, v0), u8(reg(c, v1)));
    li(c, a2, sp0 + 332u);
    li(c, v0, sp0 + 334u);
    st8(sp0 + 332u, u8(reg(c, v1)));
    st8(reg(c, v0), u8(reg(c, v1)));
    li(c, v0, ld32(reg(c, s4) + intro_modo_secuencia::sprites_particulas_a));
    c.budget -= 13;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_write_word_swapping_bank_0032F580, 0x0026A944u);
    li(c, v0, ld32(reg(c, s4) + intro_modo_secuencia::sprites_particulas_a));
    c.r[a1].d[0] = c.r[s3].d[0];
    li(c, a2, reg(c, gp) - 30904u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x0026A958u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x0026A4A8u); goto L_0026A4A8; } }
L_0026A970:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v1].d[0] = 40ull;  if (t) { YIELD_AT(0x0026A910u); goto L_0026A910; } }
}

// FUN_0026AC50: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1AF5B0, 1E0AA0, 323B10, 323F00, 32F1C0, 32F2C0, 32F300, 32F3E0, 32F580, 32F6A0. Evidencia: traduccion. Confianza: baja.
bool menu_intro_particles_update_random_b_0026AC50(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 464u); sp0 = reg(c, sp);
    st64(sp0 + 160u, c.r[ra].d[0]);
    st128(align16(sp0 + 144u), c.r[s8]);
    st128(align16(sp0 + 128u), c.r[s7]);
    st128(align16(sp0 + 112u), c.r[s6]);
    st128(align16(sp0 + 96u), c.r[s5]);
    st128(align16(sp0 + 80u), c.r[s4]);
    st128(align16(sp0 + 64u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0 + 12u, c.f[23]);
    st32(sp0 + 8u, c.f[22]);
    st32(sp0 + 4u, c.f[21]);
    st32(sp0, c.f[20]);
    c.r[v1].d[0] = ld16(reg(c, a0) + 72u);
    c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 20;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s3].d[0] = 0ull;  if (t) { goto L_0026B018; } }
    c.r[v0].sd[0] = sx(0x3CA30000u);
    c.r[s0].d[0] = 0ull;
    c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;  // = 0.02f
    li(c, s5, sp0 + 404u);
    c.f[0] = reg(c, v0);
    li(c, s6, sp0 + 408u);
    li(c, s7, sp0 + 388u);
    li(c, s8, sp0 + 392u);
    c.f[21] = fp::ee::mul(c.fcr31, c.f[0], c.f[12]);
    c.r[v0].sd[0] = sx(0x3E4C0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.2f
    c.f[0] = reg(c, v0);
    c.f[20] = fp::ee::mul(c.fcr31, c.f[0], c.f[12]);
    c.budget -= 14;
L_0026ACD8:;
    li(c, v1, ld32(reg(c, s4) + intro_modo_secuencia::particulas_b));
    li(c, v0, 201u);
    li(c, s2, reg(c, v1) + reg(c, s0));
    c.r[v1].d[0] = ld16(reg(c, s2));
    c.budget -= 6;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 200u);
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            li(c, v0, 100u);
            c.budget -= 3;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                li(c, v0, 1u);
                c.budget -= 3;
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    c.budget -= 2;
                    if (c.r[v1].d[0] != 0ull) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_0026AFE8; } }
                    }
                    c.budget -= 2;
                    CALL(fn::random_next_mt19937_001AF5B0, 0x0026AD30u);
                    c.budget -= 2;
                    if (c.r[v0].sd[0] >= 0) {
                        c.f[0] = reg(c, v0);
                        c.budget -= 3;
                        c.f[1] = fp::cvt_s_w(c.f[0]);
                    } else {
                        li(c, v1, reg(c, v0) >> 1);
                        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                        c.f[0] = reg(c, v1);
                        c.f[1] = fp::cvt_s_w(c.f[0]);
                        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
                        c.budget -= 7;
                    }
                    c.r[v0].sd[0] = sx(0x4F800000u);
                    c.f[0] = reg(c, v0);
                    c.f[22] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
                    c.budget -= 8;
                    CALL(fn::random_next_mt19937_001AF5B0, 0x0026AD80u);
                    c.budget -= 2;
                    if (c.r[v0].sd[0] >= 0) {
                        c.f[0] = reg(c, v0);
                        c.budget -= 3;
                        c.f[1] = fp::cvt_s_w(c.f[0]);
                    } else {
                        li(c, v1, reg(c, v0) >> 1);
                        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                        c.f[0] = reg(c, v1);
                        c.f[1] = fp::cvt_s_w(c.f[0]);
                        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
                        c.budget -= 7;
                    }
                    c.r[v0].sd[0] = sx(0x4F800000u);
                    c.f[0] = reg(c, v0);
                    c.f[23] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
                    c.budget -= 8;
                    CALL(fn::random_next_mt19937_001AF5B0, 0x0026ADD0u);
                    c.budget -= 2;
                    if (c.r[v0].sd[0] >= 0) {
                        c.f[0] = reg(c, v0);
                        c.budget -= 3;
                        c.f[2] = fp::cvt_s_w(c.f[0]);
                    } else {
                        li(c, v1, reg(c, v0) >> 1);
                        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                        c.f[0] = reg(c, v1);
                        c.f[2] = fp::cvt_s_w(c.f[0]);
                        c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[2]);
                        c.budget -= 7;
                    }
                    c.r[v0].sd[0] = sx(0x4F800000u);
                    c.r[v1].sd[0] = sx(f32(1.0f));
                    c.f[1] = reg(c, v0);
                    c.f[0] = 0u;
                    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
                    c.r[v0].sd[0] = sx(f32(0.5f));
                    c.f[3] = reg(c, v0);
                    c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[3]);
                    li(c, v0, sp0 + 220u);
                    st32(reg(c, v0), reg(c, v1));
                    li(c, v0, sp0 + 212u);
                    st32(sp0 + 208u, c.f[1]);
                    c.f[2] = fp::ee::sub(c.fcr31, c.f[23], c.f[3]);
                    st32(reg(c, v0), c.f[2]);
                    c.f[1] = fp::ee::mul(c.fcr31, c.f[3], c.f[22]);
                    li(c, v0, sp0 + 216u);
                    st32(reg(c, v0), c.f[1]);
                    ld128(align16(sp0 + 208u), c.r[v0]);
                    st128(align16(reg(c, s2) + 16u), c.r[v0]);
                    c.f[1] = ld32(reg(c, s2) + 24u);
                    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                    c.budget -= 25;
                    if ((c.fcr31 & kFpuCondition) != 0) {
                        c.f[0] = c.f[1] ^ fp::kSign;
                        c.budget -= 3;
                        st32(reg(c, s2) + 24u, c.f[0]);
                        YIELD_AT(0x0026AE68u);
                    } else {
                        c.budget -= 1;
                    }
                    c.budget -= 2;
                    li(c, a0, reg(c, s2) + 16u); CALL(fn::vec3_normalize_00323F00, 0x0026AE70u);
                    c.budget -= 2;
                    CALL(fn::random_next_mt19937_001AF5B0, 0x0026AE78u);
                    c.budget -= 2;
                    if (c.r[v0].sd[0] >= 0) {
                        c.f[0] = reg(c, v0);
                        c.budget -= 3;
                        c.f[2] = fp::cvt_s_w(c.f[0]);
                    } else {
                        li(c, v1, reg(c, v0) >> 1);
                        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                        c.f[0] = reg(c, v1);
                        c.f[2] = fp::cvt_s_w(c.f[0]);
                        c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[2]);
                        c.budget -= 7;
                    }
                    c.r[v1].sd[0] = sx(0x4F800000u);
                    c.r[v0].sd[0] = sx(f32(1.0f));
                    c.f[1] = reg(c, v1);
                    c.f[0] = reg(c, v0);
                    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
                    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                    c.budget -= 10;
                    st32(reg(c, s2) + 32u, c.f[0]); CALL(fn::random_next_mt19937_001AF5B0, 0x0026AED0u);
                    c.budget -= 2;
                    if (c.r[v0].sd[0] >= 0) {
                        c.f[0] = reg(c, v0);
                        c.budget -= 3;
                        c.f[2] = fp::cvt_s_w(c.f[0]);
                    } else {
                        li(c, v1, reg(c, v0) >> 1);
                        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                        c.f[0] = reg(c, v1);
                        c.f[2] = fp::cvt_s_w(c.f[0]);
                        c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[2]);
                        c.budget -= 7;
                    }
                    c.r[v1].sd[0] = sx(0x4F800000u);
                    c.r[v0].sd[0] = sx(f32(4.0f));
                    c.f[1] = reg(c, v1);
                    c.f[0] = reg(c, v0);
                    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
                    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
                    st32(reg(c, s2) + 36u, c.f[0]);
                    c.r[v0].d[0] = ld16(reg(c, s2));
                    li(c, v0, reg(c, v0) + 1u);
                    st16(reg(c, s2), u16(reg(c, v0)));
                    c.budget -= 12;
                }
                c.f[1] = ld32(reg(c, s2) + 32u);
                c.f[0] = 0u;
                c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[21]);
                fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                c.budget -= 7;
                { const bool t = !(c.fcr31 & kFpuCondition); st32(reg(c, s2) + 32u, c.f[1]);  if (t) { goto L_0026B1D8; } }
                c.r[v0].d[0] = ld16(reg(c, s4) + intro_modo_secuencia::estado_secuencia);
                c.budget -= 3;
                { const bool t = c.r[v0].d[0] == estado_intro_modo::desplaza_entrada;  if (t) { goto L_0026B030; } }
                li(c, v0, 100u);
                c.budget -= 3;
                { const bool t = 0ull == 0ull; st16(reg(c, s2), u16(reg(c, v0)));  if (t) { goto L_0026AFE8; } }
            }
            li(c, v0, ld32(reg(c, s4) + intro_modo_secuencia::sprites_particulas_b));
            c.r[a1].d[0] = c.r[s3].d[0];
            li(c, a2, reg(c, gp) - 30916u);
            c.budget -= 5;
            li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x0026AF7Cu);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { goto L_0026AFE8; } }
        }
        c.r[v0].d[0] = c.r[s3].sd[0] < 10ll ? 1ull : 0ull;
        c.budget -= 3;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0026B3F8; } }
        li(c, v0, 100u);
        c.r[s1].d[0] = 0ull;
        c.budget -= 4;
        { const bool t = 0ull == 0ull; st16(reg(c, s2), u16(reg(c, v0)));  if (t) { goto L_0026AFE8; } }
    }
L_0026AFA8:;
    c.r[v0].sd[0] = sx(f32(4.0f));
    c.f[1] = ld32(reg(c, s2) + 36u);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 8;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(reg(c, s2) + 36u, c.f[1]);  if (t) { goto L_0026B620; } }
    c.r[v1].d[0] = ld16(reg(c, s4) + intro_modo_secuencia::estado_secuencia);
    li(c, v0, estado_intro_modo::muestra_particulas);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_0026B438; } }
    li(c, v0, 100u);
    c.r[s1].d[0] = 0ull;
    st16(reg(c, s2), u16(reg(c, v0)));
    c.budget -= 4;
L_0026AFE8:;
    li(c, v0, ld32(reg(c, s4) + intro_modo_secuencia::sprites_particulas_b));
    c.r[a1].d[0] = c.r[s3].d[0];
    c.budget -= 4;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::is_frame_entry_bit15_clear_0032F2C0, 0x0026AFF8u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v1].sd[0] = sx(f32(0.0078125f));
        c.f[0] = ld32(reg(c, s2) + 36u);
        li(c, v0, sp0 + 228u);
        st32(reg(c, v0), reg(c, v1));
        c.f[2] = reg(c, v1);
        c.r[a0].sd[0] = sx(0x00470000u);
        li(c, v0, sp0 + 236u);
        c.r[v1].sd[0] = sx(0x3F3E0000u);
        li(c, a0, reg(c, a0) - 4384u);
        st32(reg(c, v0), reg(c, v1));
        c.r[a1].d[0] = c.r[s3].d[0];
        li(c, a2, sp0 + 368u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v0, c.f[0]);
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, a0) + reg(c, v0));
        c.f[1] = ld32(reg(c, v0));
        c.f[0] = ld32(reg(c, v0) + 4u);
        c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
        li(c, v0, sp0 + 232u);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[2]);
        st32(sp0 + 224u, c.f[1]);
        st32(reg(c, v0), c.f[0]);
        ld128(align16(sp0 + 224u), c.r[v0]);
        st128(align16(sp0 + 368u), c.r[v0]);
        li(c, v0, ld32(reg(c, s4) + intro_modo_secuencia::sprites_particulas_b));
        c.budget -= 29;
        li(c, a0, reg(c, v0) + 112u); CALL(fn::object_toggle_bit_and_copy_vec4_0032F300, 0x0026B834u);
        li(c, v0, sp0 + 463u);
        li(c, v1, 255u);
        st8(reg(c, v0), u8(reg(c, s1)));
        c.r[a1].d[0] = c.r[s3].d[0];
        li(c, v0, sp0 + 461u);
        st8(sp0 + 460u, u8(reg(c, v1)));
        st8(reg(c, v0), u8(reg(c, v1)));
        li(c, a2, sp0 + 460u);
        li(c, v0, sp0 + 462u);
        st8(reg(c, v0), u8(reg(c, v1)));
        li(c, v0, ld32(reg(c, s4) + intro_modo_secuencia::sprites_particulas_b));
        c.budget -= 13;
        li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_write_word_swapping_bank_0032F580, 0x0026B868u);
        c.budget -= 2;
        YIELD_AT(0x0026B000u);
    }
    c.r[v1].d[0] = ld16(reg(c, s4) + intro_modo_secuencia::cantidad_particulas_b);
    li(c, s3, reg(c, s3) + 1u);
    c.r[v1].d[0] = c.r[s3].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 48u);  if (t) { YIELD_AT(0x0026ACD8u); goto L_0026ACD8; } }
    c.budget -= 1;
L_0026B018:;
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 160u);
    ld128(align16(sp0 + 144u), c.r[s8]);
    c.f[23] = ld32(sp0 + 12u);
    ld128(align16(sp0 + 128u), c.r[s7]);
    c.f[22] = ld32(sp0 + 8u);
    ld128(align16(sp0 + 112u), c.r[s6]);
    c.f[21] = ld32(sp0 + 4u);
    ld128(align16(sp0 + 96u), c.r[s5]);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 16;
    RETURN_FRAME(464);
L_0026B030:;
    c.budget -= 2;
    CALL(fn::random_next_mt19937_001AF5B0, 0x0026B038u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[1] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
        c.budget -= 7;
    }
    c.r[v0].sd[0] = sx(0x4F800000u);
    c.f[0] = reg(c, v0);
    c.f[22] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 8;
    CALL(fn::random_next_mt19937_001AF5B0, 0x0026B088u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[1] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
        c.budget -= 7;
    }
    c.r[v0].sd[0] = sx(0x4F800000u);
    c.f[0] = reg(c, v0);
    c.f[23] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 8;
    CALL(fn::random_next_mt19937_001AF5B0, 0x0026B0D8u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[2] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[2] = fp::cvt_s_w(c.f[0]);
        c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[2]);
        c.budget -= 7;
    }
    c.r[v0].sd[0] = sx(0x4F800000u);
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.f[1] = reg(c, v0);
    c.f[0] = 0u;
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    c.r[v0].sd[0] = sx(f32(0.5f));
    c.f[3] = reg(c, v0);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[3]);
    li(c, v0, sp0 + 204u);
    st32(reg(c, v0), reg(c, v1));
    li(c, v0, sp0 + 196u);
    st32(sp0 + 192u, c.f[1]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[23], c.f[3]);
    st32(reg(c, v0), c.f[2]);
    c.f[1] = fp::ee::mul(c.fcr31, c.f[3], c.f[22]);
    li(c, v0, sp0 + 200u);
    st32(reg(c, v0), c.f[1]);
    ld128(align16(sp0 + 192u), c.r[v0]);
    st128(align16(reg(c, s2) + 16u), c.r[v0]);
    c.f[1] = ld32(reg(c, s2) + 24u);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 25;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.f[0] = c.f[1] ^ fp::kSign;
        c.budget -= 3;
        st32(reg(c, s2) + 24u, c.f[0]);
        YIELD_AT(0x0026B170u);
    } else {
        c.budget -= 1;
    }
    c.budget -= 2;
    li(c, a0, reg(c, s2) + 16u); CALL(fn::vec3_normalize_00323F00, 0x0026B178u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.budget -= 3;
    st32(reg(c, s2) + 32u, reg(c, v0)); CALL(fn::random_next_mt19937_001AF5B0, 0x0026B184u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[2] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[2] = fp::cvt_s_w(c.f[0]);
        c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[2]);
        c.budget -= 7;
    }
    c.r[v1].sd[0] = sx(0x4F800000u);
    c.r[v0].sd[0] = sx(f32(4.0f));
    c.f[1] = reg(c, v1);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
    st32(reg(c, s2) + 36u, c.f[0]);
    c.budget -= 9;
L_0026B1D8:;
    c.r[v1].sd[0] = sx(f32(1.0f));
    li(c, v0, sp0 + 412u);
    li(c, a0, sp0 + 304u);
    st32(reg(c, v0), reg(c, v1));
    li(c, a1, reg(c, s2) + 16u);
    c.r[v0].sd[0] = sx(f32(25.0f));
    st32(sp0 + 400u, 0u);
    c.f[12] = reg(c, v0);
    st32(reg(c, s5), 0u);
    c.budget -= 11;
    st32(reg(c, s6), 0u); CALL(fn::vec4_scale_00323B10, 0x0026B204u);
    c.f[12] = ld32(reg(c, s2) + 32u);
    li(c, a0, sp0 + 320u);
    c.budget -= 4;
    li(c, a1, sp0 + 304u); CALL(fn::vec4_scale_00323B10, 0x0026B214u);
    li(c, v0, sp0 + 340u);
    c.r[v1].sd[0] = sx(f32(-5.0f));
    st32(reg(c, v0), 0u);
    c.r[a0].sd[0] = sx(f32(1.0f));
    li(c, v0, sp0 + 344u);
    st32(sp0 + 336u, 0u);
    st32(reg(c, v0), 0u);
    c.f[4] = ld32(reg(c, s4) + intro_modo_secuencia::origen_y);
    li(c, v0, sp0 + 348u);
    li(c, a1, sp0 + 400u);
    st32(reg(c, v0), reg(c, a0));
    c.f[6] = ld32(reg(c, s4) + intro_modo_secuencia::origen_z);
    li(c, v0, sp0 + 364u);
    st32(reg(c, v0), reg(c, a0));
    c.f[1] = ld32(reg(c, s4) + intro_modo_secuencia::origen_x);
    ld128(align16(sp0 + 320u), c.r[v0]);
    c.f[7] = 0u;
    c.f[2] = reg(c, v1);
    li(c, a0, sp0 + 448u);
    st128(align16(sp0 + 336u), c.r[v0]);
    li(c, v0, sp0 + 344u);
    c.f[5] = ld32(reg(c, v0));
    c.f[0] = ld32(sp0 + 336u);
    li(c, v0, sp0 + 340u);
    c.f[3] = ld32(reg(c, v0));
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    c.f[5] = fp::ee::add(c.fcr31, c.f[6], c.f[5]);
    li(c, v0, sp0 + 356u);
    c.f[3] = fp::ee::add(c.fcr31, c.f[4], c.f[3]);
    st32(reg(c, v0), c.f[3]);
    li(c, v0, sp0 + 360u);
    st32(sp0 + 352u, c.f[0]);
    st32(reg(c, v0), c.f[5]);
    ld128(align16(sp0 + 352u), c.r[v0]);
    st128(align16(sp0 + 400u), c.r[v0]);
    c.f[3] = ld32(sp0 + 400u);
    c.f[1] = ld32(reg(c, s5));
    c.f[0] = ld32(reg(c, s6));
    c.f[3] = fp::ee::add(c.fcr31, c.f[3], c.f[7]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
    st32(sp0 + 400u, c.f[3]);
    st32(reg(c, s5), c.f[1]);
    c.budget -= 45;
    st32(reg(c, s6), c.f[0]); CALL(fn::copy_three_words_from_source_001E0AA0, 0x0026B2C8u);
    li(c, v0, ld32(reg(c, s4) + intro_modo_secuencia::sprites_particulas_b));
    c.r[a1].d[0] = c.r[s3].d[0];
    li(c, a2, sp0 + 448u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_write_vec3_swapping_bank_0032F6A0, 0x0026B2DCu);
    c.f[1] = ld32(reg(c, s2) + 32u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[5] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[5]));
    c.budget -= 7;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        c.r[s1].d[0] = 0ull;
        YIELD_AT(0x0026B390u);
    } else {
        c.r[v0].sd[0] = sx(0x3F4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.8f
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.budget -= 2;
            c.r[s1].d[0] = 128ull;
            YIELD_AT(0x0026B390u);
        } else {
            c.f[4] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            c.r[v0].sd[0] = sx(0x40A00000u);
            c.r[a0].d[0] = c.r[v0].d[0] | 1ull;  // = 5.0000005f
            c.r[v1].sd[0] = sx(f32(0.0078125f));
            c.r[v0].sd[0] = sx(0x4F000000u);
            c.f[2] = 0u;
            c.f[3] = reg(c, a0);
            c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[5]);
            c.f[1] = reg(c, v1);
            c.f[2] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[4]);
            c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
            c.f[0] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
            c.budget -= 18;
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[0] = fp::cvt_w_s(c.f[1]);
                li(c, v1, c.f[0]);
                c.budget -= 4;
                c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
            } else {
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                c.r[v0].sd[0] = sx(0x80000000u);
                c.f[0] = fp::cvt_w_s(c.f[0]);
                li(c, v1, c.f[0]);
                c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
                c.budget -= 7;
            }
            c.r[s1].d[0] = c.r[v1].d[0] & 255ull;
            c.budget -= 2;
        }
    }
    c.r[v0].sd[0] = sx(f32(4.0f));
    c.f[1] = ld32(reg(c, s2) + 36u);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition); st32(reg(c, s2) + 36u, c.f[1]);
        if (t) {
            c.budget -= 2;
            st32(reg(c, s2) + 36u, 0u);
            YIELD_AT(0x0026B3B0u);
        }
    }
    li(c, v0, ld32(reg(c, s4) + intro_modo_secuencia::sprites_particulas_b));
    c.r[a1].d[0] = c.r[s3].d[0];
    li(c, a2, reg(c, gp) - 30920u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x0026B3C4u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x0026AFE8u); goto L_0026AFE8; } }
L_0026B3F8:;
    c.r[v0].sd[0] = sx(0x3F990000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 39322ull;  // = 1.2f
    c.r[a1].d[0] = c.r[s3].d[0];
    li(c, v0, sp0 + 444u);
    st32(sp0 + 440u, reg(c, v1));
    st32(reg(c, v0), reg(c, v1));
    li(c, a2, sp0 + 440u);
    li(c, v0, ld32(reg(c, s4) + intro_modo_secuencia::sprites_particulas_b));
    c.budget -= 10;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_write_half_extents_0032F3E0, 0x0026B420u);
    c.r[v0].sd[0] = sx(f32(5.0f));
    st32(reg(c, s2) + 36u, reg(c, v0));
    c.r[v0].d[0] = ld16(reg(c, s2));
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 6;
    { const bool t = 0ull == 0ull; st16(reg(c, s2), u16(reg(c, v0)));  if (t) { YIELD_AT(0x0026AFA8u); goto L_0026AFA8; } }
L_0026B438:;
    c.budget -= 2;
    CALL(fn::random_next_mt19937_001AF5B0, 0x0026B440u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[4] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[4] = fp::cvt_s_w(c.f[0]);
        c.f[4] = fp::ee::add(c.fcr31, c.f[4], c.f[4]);
        c.budget -= 7;
    }
    c.r[v0].sd[0] = sx(0x4F800000u);
    c.f[3] = reg(c, v0);
    c.f[0] = 0u;
    c.f[3] = fp::ee::div(c.fcr31, c.f[4], c.f[3]);
    c.r[v0].sd[0] = sx(0x3DCC0000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.1f
    c.r[v0].sd[0] = sx(0x3E4C0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.2f
    c.f[1] = reg(c, v0);
    c.f[2] = reg(c, v1);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]);
    c.budget -= 14;
    st32(reg(c, s2) + 32u, c.f[0]); CALL(fn::random_next_mt19937_001AF5B0, 0x0026B4A8u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[1] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
        c.budget -= 7;
    }
    c.r[v0].sd[0] = sx(0x4F800000u);
    c.f[0] = reg(c, v0);
    c.f[22] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 8;
    CALL(fn::random_next_mt19937_001AF5B0, 0x0026B4F8u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[1] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
        c.budget -= 7;
    }
    c.r[v0].sd[0] = sx(0x4F800000u);
    c.f[0] = reg(c, v0);
    c.f[23] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 8;
    CALL(fn::random_next_mt19937_001AF5B0, 0x0026B548u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[1] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
        c.budget -= 7;
    }
    c.r[v0].sd[0] = sx(0x4F800000u);
    c.r[a0].sd[0] = sx(f32(0.5f));
    c.f[0] = reg(c, v0);
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.f[2] = reg(c, a0);
    c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    li(c, v0, sp0 + 188u);
    st32(reg(c, v0), reg(c, v1));
    li(c, a0, reg(c, s2) + 16u);
    li(c, v0, sp0 + 180u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[2]);
    st32(sp0 + 176u, c.f[0]);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[23], c.f[2]);
    st32(reg(c, v0), c.f[1]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[2], c.f[22]);
    li(c, v0, sp0 + 184u);
    st32(reg(c, v0), c.f[0]);
    ld128(align16(sp0 + 176u), c.r[v0]);
    c.budget -= 20;
    st128(align16(reg(c, s2) + 16u), c.r[v0]); CALL(fn::vec3_normalize_00323F00, 0x0026B5C8u);
    c.budget -= 2;
    CALL(fn::random_next_mt19937_001AF5B0, 0x0026B5D0u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[2] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[2] = fp::cvt_s_w(c.f[0]);
        c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[2]);
        c.budget -= 7;
    }
    c.r[v1].sd[0] = sx(0x4F800000u);
    c.r[v0].sd[0] = sx(f32(4.0f));
    c.f[1] = reg(c, v1);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
    st32(reg(c, s2) + 36u, c.f[0]);
    c.budget -= 8;
L_0026B620:;
    c.r[v1].sd[0] = sx(f32(1.0f));
    li(c, v0, sp0 + 396u);
    li(c, a0, sp0 + 240u);
    st32(reg(c, v0), reg(c, v1));
    li(c, a1, reg(c, s2) + 16u);
    c.r[v0].sd[0] = sx(f32(25.0f));
    st32(sp0 + 384u, 0u);
    c.f[12] = reg(c, v0);
    st32(reg(c, s7), 0u);
    c.budget -= 11;
    st32(reg(c, s8), 0u); CALL(fn::vec4_scale_00323B10, 0x0026B64Cu);
    c.f[12] = ld32(reg(c, s2) + 32u);
    li(c, a0, sp0 + 256u);
    c.budget -= 4;
    li(c, a1, sp0 + 240u); CALL(fn::vec4_scale_00323B10, 0x0026B65Cu);
    li(c, v0, sp0 + 276u);
    c.r[v1].sd[0] = sx(f32(-4.0f));
    st32(reg(c, v0), 0u);
    c.r[a0].sd[0] = sx(f32(1.0f));
    li(c, v0, sp0 + 280u);
    st32(sp0 + 272u, 0u);
    st32(reg(c, v0), 0u);
    c.f[4] = ld32(reg(c, s4) + intro_modo_secuencia::origen_y);
    li(c, v0, sp0 + 284u);
    li(c, a1, sp0 + 384u);
    st32(reg(c, v0), reg(c, a0));
    c.f[6] = ld32(reg(c, s4) + intro_modo_secuencia::origen_z);
    li(c, v0, sp0 + 300u);
    st32(reg(c, v0), reg(c, a0));
    c.f[2] = ld32(reg(c, s4) + intro_modo_secuencia::origen_x);
    ld128(align16(sp0 + 256u), c.r[v0]);
    c.f[1] = reg(c, v1);
    c.f[7] = 0u;
    li(c, a0, sp0 + 424u);
    st128(align16(sp0 + 272u), c.r[v0]);
    li(c, v0, sp0 + 280u);
    c.f[5] = ld32(reg(c, v0));
    c.f[0] = ld32(sp0 + 272u);
    li(c, v0, sp0 + 276u);
    c.f[3] = ld32(reg(c, v0));
    c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
    c.f[5] = fp::ee::add(c.fcr31, c.f[6], c.f[5]);
    li(c, v0, sp0 + 292u);
    c.f[3] = fp::ee::add(c.fcr31, c.f[4], c.f[3]);
    st32(reg(c, v0), c.f[3]);
    li(c, v0, sp0 + 296u);
    st32(sp0 + 288u, c.f[0]);
    st32(reg(c, v0), c.f[5]);
    ld128(align16(sp0 + 288u), c.r[v0]);
    st128(align16(sp0 + 384u), c.r[v0]);
    c.f[2] = ld32(reg(c, s7));
    c.f[0] = ld32(reg(c, s8));
    c.f[3] = ld32(sp0 + 384u);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    st32(reg(c, s7), c.f[1]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[3], c.f[7]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[7]);
    st32(sp0 + 384u, c.f[1]);
    c.budget -= 45;
    st32(reg(c, s8), c.f[0]); CALL(fn::copy_three_words_from_source_001E0AA0, 0x0026B710u);
    li(c, v0, ld32(reg(c, s4) + intro_modo_secuencia::sprites_particulas_b));
    c.r[a1].d[0] = c.r[s3].d[0];
    li(c, a2, sp0 + 424u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_write_vec3_swapping_bank_0032F6A0, 0x0026B724u);
    c.f[3] = ld32(reg(c, s2) + 36u);
    c.r[v0].sd[0] = sx(f32(4.0f));
    c.f[4] = reg(c, v0);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[2] = reg(c, v0);
    c.f[3] = fp::ee::div(c.fcr31, c.f[3], c.f[4]);
    c.r[v0].sd[0] = sx(f32(0.0078125f));
    c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
    c.f[1] = reg(c, v0);
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    c.r[v0].sd[0] = sx(0x4F000000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 19;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[1]);
        li(c, v1, c.f[0]);
        c.budget -= 4;
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.r[v0].sd[0] = sx(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        c.budget -= 7;
    }
    li(c, v0, ld32(reg(c, s4) + intro_modo_secuencia::sprites_particulas_b));
    c.r[s1].d[0] = c.r[v1].d[0] & 255ull;
    c.r[a1].d[0] = c.r[s3].d[0];
    li(c, a2, reg(c, gp) - 30912u);
    c.budget -= 6;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x0026B7B4u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x0026AFE8u); goto L_0026AFE8; } }
}

// FUN_0026BC90: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100400, 100590, 11D2A0, 135C90, 13B120, 13B180, 13B1E0, 14F130, 1CF790, 1CFBA0, 223580, 2581D0, 258220, 258230, 2695E0, 269810, 26BB20, 26CA70, 26CAB0, 26D000, 32F1C0; 29 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_mode_select_update_pad_animation_0026BC90(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
L_0026BC90:;
    for (;;) {
        li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
        st64(sp0 + 64u, c.r[ra].d[0]);
        st128(align16(sp0 + 48u), c.r[s3]);
        st128(align16(sp0 + 32u), c.r[s2]);
        st128(align16(sp0 + 16u), c.r[s1]);
        st128(align16(sp0), c.r[s0]);
        st32(sp0 + 92u, c.f[12]);
        c.budget -= 9;
        c.r[s0].d[0] = c.r[a0].d[0]; CALL(fn::get_pads_00135C90, 0x0026BCB4u);
L_0026BCB4:;
        for (;;) {
            c.r[a0].d[0] = c.r[v0].d[0];
            c.budget -= 3;
            li(c, a1, 0u - 1u); CALL(fn::pad_get_pressed_0013B180, 0x0026BCC0u);
L_0026BCC0:;
            for (;;) {
                c.budget -= 2;
                CALL(fn::get_pads_00135C90, 0x0026BCC8u);
L_0026BCC8:;
                for (;;) {
                    c.r[a0].d[0] = c.r[v0].d[0];
                    c.budget -= 3;
                    li(c, a1, 0u - 1u); CALL(fn::pad_get_repeated_0013B120, 0x0026BCD4u);
L_0026BCD4:;
                    for (;;) {
                        c.budget -= 2;
                        CALL(fn::get_pads_00135C90, 0x0026BCDCu);
L_0026BCDC:;
                        for (;;) {
                            c.r[a0].d[0] = c.r[v0].d[0];
                            c.budget -= 3;
                            li(c, a1, 0u - 1u); CALL(fn::pad_get_held_0013B1E0, 0x0026BCE8u);
L_0026BCE8:;
                            for (;;) {
                                li(c, v0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::paso));
                                c.r[at].d[0] = c.r[v0].d[0] < u64(13ll) ? 1ull : 0ull;
                                c.budget -= 4;
                                { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_0026C710; } }
                                c.r[v1].sd[0] = sx(0x00470000u);
                                li(c, v0, reg(c, v0) << 2);
                                li(c, v1, reg(c, v1) - 3968u);
                                li(c, v0, reg(c, v0) + reg(c, v1));
                                li(c, v0, ld32(reg(c, v0)));
                                c.budget -= 7;
                                { const std::uint32_t tt = reg(c, v0); c.pc = tt; switch (tt) { case 0x0026BC90u: goto L_0026BC90; case 0x0026BCB4u: goto L_0026BCB4; case 0x0026BCC0u: goto L_0026BCC0; case 0x0026BCC8u: goto L_0026BCC8; case 0x0026BCD4u: goto L_0026BCD4; case 0x0026BCDCu: goto L_0026BCDC; case 0x0026BCE8u: goto L_0026BCE8; case 0x0026BD14u: goto L_0026BD14; case 0x0026BD3Cu: goto L_0026BD3C; case 0x0026BD48u: goto L_0026BD48; case 0x0026BD58u: goto L_0026BD58; case 0x0026BD64u: goto L_0026BD64; case 0x0026BDDCu: goto L_0026BDDC; case 0x0026BDECu: goto L_0026BDEC; case 0x0026BDFCu: goto L_0026BDFC; case 0x0026BE0Cu: goto L_0026BE0C; case 0x0026BE18u: goto L_0026BE18; case 0x0026BE90u: goto L_0026BE90; case 0x0026BEA0u: goto L_0026BEA0; case 0x0026BEC4u: goto L_0026BEC4; case 0x0026BEC8u: goto L_0026BEC8; case 0x0026BF90u: goto L_0026BF90; case 0x0026BFB0u: goto L_0026BFB0; case 0x0026BFD8u: goto L_0026BFD8; case 0x0026BFF8u: goto L_0026BFF8; case 0x0026C000u: goto L_0026C000; case 0x0026C018u: goto L_0026C018; case 0x0026C028u: goto L_0026C028; case 0x0026C050u: goto L_0026C050; case 0x0026C0C0u: goto L_0026C0C0; case 0x0026C0D0u: goto L_0026C0D0; case 0x0026C0D8u: goto L_0026C0D8; case 0x0026C128u: goto L_0026C128; case 0x0026C134u: goto L_0026C134; case 0x0026C144u: goto L_0026C144; case 0x0026C150u: goto L_0026C150; case 0x0026C188u: goto L_0026C188; case 0x0026C194u: goto L_0026C194; case 0x0026C1A4u: goto L_0026C1A4; case 0x0026C1B0u: goto L_0026C1B0; case 0x0026C1C0u: goto L_0026C1C0; case 0x0026C2F0u: goto L_0026C2F0; case 0x0026C2FCu: goto L_0026C2FC; case 0x0026C374u: goto L_0026C374; case 0x0026C384u: goto L_0026C384; case 0x0026C3A8u: goto L_0026C3A8; case 0x0026C3B0u: goto L_0026C3B0; case 0x0026C3B8u: goto L_0026C3B8; case 0x0026C3CCu: goto L_0026C3CC; case 0x0026C3D8u: goto L_0026C3D8; case 0x0026C3F0u: goto L_0026C3F0; case 0x0026C40Cu: goto L_0026C40C; case 0x0026C430u: goto L_0026C430; case 0x0026C448u: goto L_0026C448; case 0x0026C464u: goto L_0026C464; case 0x0026C480u: goto L_0026C480; case 0x0026C488u: goto L_0026C488; case 0x0026C494u: goto L_0026C494; case 0x0026C4C0u: goto L_0026C4C0; case 0x0026C4D8u: goto L_0026C4D8; case 0x0026C504u: goto L_0026C504; case 0x0026C524u: goto L_0026C524; case 0x0026C56Cu: goto L_0026C56C; case 0x0026C57Cu: goto L_0026C57C; case 0x0026C598u: goto L_0026C598; case 0x0026C5A4u: goto L_0026C5A4; case 0x0026C5C0u: goto L_0026C5C0; case 0x0026C5D8u: goto L_0026C5D8; case 0x0026C5FCu: goto L_0026C5FC; case 0x0026C614u: goto L_0026C614; case 0x0026C62Cu: goto L_0026C62C; case 0x0026C638u: goto L_0026C638; case 0x0026C644u: goto L_0026C644; case 0x0026C660u: goto L_0026C660; case 0x0026C698u: goto L_0026C698; case 0x0026C6A4u: goto L_0026C6A4; case 0x0026C6C0u: goto L_0026C6C0; case 0x0026C6C8u: goto L_0026C6C8; case 0x0026C6D8u: goto L_0026C6D8; case 0x0026C6E0u: goto L_0026C6E0; case 0x0026C710u: goto L_0026C710; case 0x0026C72Cu: goto L_0026C72C; case 0x0026C734u: goto L_0026C734; case 0x0026C748u: goto L_0026C748; case 0x0026C754u: goto L_0026C754; case 0x0026C768u: goto L_0026C768; case 0x0026C780u: goto L_0026C780; case 0x0026C7A0u: goto L_0026C7A0; case 0x0026C7A8u: goto L_0026C7A8; case 0x0026C7B0u: goto L_0026C7B0; case 0x0026C7C4u: goto L_0026C7C4; case 0x0026C7CCu: goto L_0026C7CC; case 0x0026C7E0u: goto L_0026C7E0; case 0x0026C7E8u: goto L_0026C7E8; case 0x0026C7FCu: goto L_0026C7FC; case 0x0026C804u: goto L_0026C804; case 0x0026C818u: goto L_0026C818; case 0x0026C830u: goto L_0026C830; case 0x0026C87Cu: goto L_0026C87C; case 0x0026C89Cu: goto L_0026C89C; case 0x0026C8A4u: goto L_0026C8A4; case 0x0026C8ACu: goto L_0026C8AC; case 0x0026C8C0u: goto L_0026C8C0; case 0x0026C8F0u: goto L_0026C8F0; case 0x0026C90Cu: goto L_0026C90C; case 0x0026C930u: goto L_0026C930; case 0x0026C94Cu: goto L_0026C94C; case 0x0026C9C0u: goto L_0026C9C0; case 0x0026C9E8u: goto L_0026C9E8; case 0x0026CA10u: goto L_0026CA10; case 0x0026CA34u: goto L_0026CA34; default: break; } return tail(c, tt, depth); }
                                break;
                            }
                            break;
                        }
                        break;
                    }
                    break;
                }
                break;
            }
            break;
        }
        break;
    }
L_0026BD14:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    st32(reg(c, s0) + menu_seleccion_modo_anillo::giro_animado_x, 0u);
    c.f[13] = 0u;
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
    c.f[12] = reg(c, v0);
    st32(reg(c, s0) + menu_seleccion_modo_anillo::giro_animado_y, 0u);
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animacion_giro);
    st32(reg(c, s0) + menu_seleccion_modo_anillo::giro_animado_z, 0u);
    c.budget -= 10;
    c.f[14] = c.f[13]; CALL(fn::menu_point_3d_move_with_delta_0026CA70, 0x0026BD3Cu);
L_0026BD3C:;
    c.f[12] = 0u;
    c.budget -= 3;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animacion_giro); CALL(fn::set_float_at_48_return_value_00258230, 0x0026BD48u);
L_0026BD48:;
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[12] = ld32(reg(c, v0) - 4232u);
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animacion_giro); CALL(fn::set_float_at_52_return_value_00258220, 0x0026BD58u);
L_0026BD58:;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animacion_giro);
    c.budget -= 3;
    li(c, a1, 1u); CALL(fn::set_bitmap_bit_002581D0, 0x0026BD64u);
L_0026BD64:;
    li(c, v1, 2u);
    c.r[v0].sd[0] = sx(0x40C90000u);
    st16(reg(c, s0) + 274u, u16(reg(c, v1)));
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
    c.f[0] = ld32(reg(c, s0) + menu_seleccion_modo_anillo::angulo_anillo);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::indice_propio));
    c.f[13] = reg(c, v0);
    li(c, v1, ld32(reg(c, s0) + menu_seleccion_modo_anillo::indice_seleccionado));
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    li(c, v0, reg(c, a0) - reg(c, v1));
    c.f[0] = fp::ee::div(c.fcr31, c.f[13], c.f[0]);
    c.f[2] = c.f[0] ^ fp::kSign;
    c.f[0] = reg(c, v0);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    c.f[12] = fp::ee::mul(c.fcr31, c.f[2], c.f[0]);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 23;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0026C7A8; } }
    c.r[v0].sd[0] = sx(0xC0490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0026C7C4; } }
L_0026BDDC:;
    li(c, t9, ld32(reg(c, s0) + menu_seleccion_modo_anillo::tabla_virtual_animador_1));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animador_1); VCALL(0x0026BDECu);
L_0026BDEC:;
    st8(reg(c, s0) + menu_seleccion_modo_anillo::tiempo_emision, u8(0u));
    li(c, v0, 2u);
    st32(reg(c, s0) + menu_seleccion_modo_anillo::tiempo_espera, 0u);
    st32(reg(c, s0) + menu_seleccion_modo_anillo::paso, reg(c, v0));
    c.budget -= 4;
L_0026BDFC:;
    li(c, t9, ld32(reg(c, s0) + menu_seleccion_modo_anillo::tabla_virtual_animador_1));
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animador_1); VCALL(0x0026BE0Cu);
L_0026BE0C:;
    c.f[12] = ld32(sp0 + 92u);
    c.budget -= 3;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animacion_giro); CALL(fn::vector3_tween_update_00223580, 0x0026BE18u);
L_0026BE18:;
    c.f[0] = ld32(reg(c, s0) + menu_seleccion_modo_anillo::angulo_anillo);
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::indice_propio));
    c.f[13] = reg(c, v0);
    li(c, v1, ld32(reg(c, s0) + menu_seleccion_modo_anillo::indice_seleccionado));
    c.f[2] = ld32(reg(c, s0) + menu_seleccion_modo_anillo::giro_animado_x);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[0] = fp::cvt_s_w(c.f[0]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[13], c.f[0]);
    c.f[1] = reg(c, v0);
    c.f[4] = c.f[0] ^ fp::kSign;
    li(c, v0, reg(c, a0) - reg(c, v1));
    c.f[3] = reg(c, v0);
    c.f[0] = 0u;
    c.f[3] = fp::cvt_s_w(c.f[3]);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
    c.f[12] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[3]);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 23;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0026C7E0; } }
    c.r[v0].sd[0] = sx(0xC0490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0026C7FC; } }
L_0026BE90:;
    li(c, t9, ld32(reg(c, s0) + menu_seleccion_modo_anillo::tabla_virtual_animador_1));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animador_1); VCALL(0x0026BEA0u);
L_0026BEA0:;
    c.f[2] = ld32(reg(c, s0) + menu_seleccion_modo_anillo::tiempo_espera);
    c.r[v0].sd[0] = sx(f32(90.0f));
    c.f[1] = ld32(sp0 + 92u);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 9;
    { const bool t = !(c.fcr31 & kFpuCondition); st32(reg(c, s0) + menu_seleccion_modo_anillo::tiempo_espera, c.f[1]);  if (t) { goto L_0026C818; } }
L_0026BEC4:;
    c.r[v0].d[0] = ld8(reg(c, s0) + menu_seleccion_modo_anillo::tiempo_emision);
    c.budget -= 1;
L_0026BEC8:;
    c.budget -= 2;
    { const bool t = c.r[v0].sd[0] < 0; li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::tiempo_emision);
        if (!t) {
            c.f[0] = reg(c, v0);
            c.budget -= 3;
            c.f[2] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, reg(c, v0) >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[2] = fp::cvt_s_w(c.f[0]);
            c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[2]);
            c.budget -= 7;
        }
    }
    c.f[1] = ld32(sp0 + 92u);
    c.r[v0].sd[0] = sx(0x4F000000u);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[1]);
        li(c, v1, c.f[0]);
        c.budget -= 4;
        st8(reg(c, a0), u8(reg(c, v1)));
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.r[v0].sd[0] = sx(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        st8(reg(c, a0), u8(reg(c, v1)));
        c.budget -= 7;
    }
    c.r[v0].d[0] = ld8(reg(c, s0) + menu_seleccion_modo_anillo::tiempo_emision);
    c.budget -= 3;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[1] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
        c.budget -= 7;
    }
    c.r[v0].sd[0] = sx(f32(136.0f));
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 6;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0026C8A4; } }
L_0026BF90:;
    c.r[v0].d[0] = ld8(reg(c, s0) + menu_seleccion_modo_anillo::animacion_giro);
    c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0026C710; } }
    li(c, v0, 4u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32(reg(c, s0) + menu_seleccion_modo_anillo::paso, reg(c, v0));  if (t) { goto L_0026C710; } }
L_0026BFB0:;
    c.r[v1].sd[0] = i16(ld16(reg(c, s0) + menu_seleccion_modo_anillo::desbloqueado));
    li(c, v0, 1u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0026BFE0; } }
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::modelo_desbloqueado));
    li(c, a0, ld32(reg(c, v0) + modelo_con_movimiento::puntero_base_virtual));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 28u));
    c.budget -= 6;
    c.r[a1].d[0] = 0ull; VCALL(0x0026BFD8u);
L_0026BFD8:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].sd[0] = sx(0x3CF50000u);  if (t) { goto L_0026BFFC; } }
L_0026BFE0:;
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::modelo_bloqueado));
    li(c, a0, ld32(reg(c, v0) + modelo_con_movimiento::puntero_base_virtual));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 28u));
    c.budget -= 6;
    c.r[a1].d[0] = 0ull; VCALL(0x0026BFF8u);
L_0026BFF8:;
    c.r[v0].sd[0] = sx(0x3CF50000u);
    c.budget -= 1;
L_0026BFFC:;
    c.r[v0].d[0] = c.r[v0].d[0] | 49807ull;  // = 0.03f
    c.budget -= 1;
L_0026C000:;
    st32(reg(c, s0) + menu_seleccion_modo_anillo::velocidad_particulas, reg(c, v0));
    c.r[v0].sd[0] = i16(ld16(reg(c, s0) + 362u));
    c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = 0ull;  if (t) { goto L_0026C8AC; } }
    c.r[v0].sd[0] = i16(ld16(reg(c, s0) + menu_seleccion_modo_anillo::cantidad_particulas));
    c.budget -= 1;
L_0026C018:;
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[at].d[0] == 0ull; c.r[a0].d[0] = 0ull;  if (t) { goto L_0026C8DC; } }
    c.r[v1].d[0] = 0ull;
    c.budget -= 1;
L_0026C028:;
    { bool again;
    do {
        li(c, v0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::particulas));
        li(c, a0, reg(c, a0) + 1u);
        li(c, v0, reg(c, v0) + reg(c, v1));
        st16(reg(c, v0) + 24u, u16(0u));
        c.r[v0].sd[0] = i16(ld16(reg(c, s0) + menu_seleccion_modo_anillo::cantidad_particulas));
        c.r[v0].d[0] = c.r[a0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 8;
        again = c.r[v0].d[0] != 0ull; li(c, v1, reg(c, v1) + 32u);
        if (again) { YIELD_AT(0x0026C028u); }
    } while (again); }
    c.budget -= 2;
    li(c, v0, 4u);
    c.budget -= 2;
    st32(reg(c, s0) + menu_seleccion_modo_anillo::paso, reg(c, v0));
    YIELD_AT(0x0026C050u);
L_0026C050:;
    c.f[0] = ld32(reg(c, s0) + menu_seleccion_modo_anillo::angulo_anillo);
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::indice_propio));
    c.f[13] = reg(c, v0);
    li(c, v1, ld32(reg(c, s0) + menu_seleccion_modo_anillo::indice_seleccionado));
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[0] = fp::cvt_s_w(c.f[0]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[13], c.f[0]);
    c.f[1] = reg(c, v0);
    c.f[2] = c.f[0] ^ fp::kSign;
    li(c, v0, reg(c, a0) - reg(c, v1));
    c.f[0] = reg(c, v0);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    c.f[12] = fp::ee::mul(c.fcr31, c.f[2], c.f[0]);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 21;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0026C8E8; } }
    c.r[v0].sd[0] = sx(0xC0490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0026C904; } }
L_0026C0C0:;
    li(c, t9, ld32(reg(c, s0) + menu_seleccion_modo_anillo::tabla_virtual_animador_1));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animador_1); VCALL(0x0026C0D0u);
L_0026C0D0:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld8(reg(c, s0) + menu_seleccion_modo_anillo::animar_modelos);  if (t) { goto L_0026C714; } }
L_0026C0D8:;
    st8(reg(c, s0) + menu_seleccion_modo_anillo::tiempo_emision, u8(0u));
    c.f[13] = 0u;
    st32(reg(c, s0) + menu_seleccion_modo_anillo::giro_animado_x, 0u);
    st32(reg(c, s0) + menu_seleccion_modo_anillo::giro_animado_y, 0u);
    st32(reg(c, s0) + menu_seleccion_modo_anillo::giro_animado_z, 0u);
    li(c, v0, ld32(reg(c, s0) + 200u));
    c.budget -= 8;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0026C158; } }
    c.f[1] = ld32(reg(c, s0) + menu_seleccion_modo_anillo::angulo_anillo);
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animacion_giro);
    c.f[0] = reg(c, v0);
    c.f[14] = c.f[13];
    c.f[1] = fp::cvt_s_w(c.f[1]);
    c.f[12] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 12;
    CALL(fn::menu_point_3d_move_with_delta_0026CA70, 0x0026C128u);
L_0026C128:;
    c.f[12] = 0u;
    c.budget -= 3;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animacion_giro); CALL(fn::set_float_at_48_return_value_00258230, 0x0026C134u);
L_0026C134:;
    c.r[v0].sd[0] = sx(f32(50.0f));
    c.f[12] = reg(c, v0);
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animacion_giro); CALL(fn::set_float_at_52_return_value_00258220, 0x0026C144u);
L_0026C144:;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animacion_giro);
    c.budget -= 3;
    li(c, a1, 1u); CALL(fn::set_bitmap_bit_002581D0, 0x0026C150u);
L_0026C150:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, v1, 2u);  if (t) { goto L_0026C1B4; } }
L_0026C158:;
    c.f[1] = ld32(reg(c, s0) + menu_seleccion_modo_anillo::angulo_anillo);
    c.r[v0].sd[0] = sx(0xC0C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -6.2831855f
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animacion_giro);
    c.f[0] = reg(c, v0);
    c.f[14] = c.f[13];
    c.f[1] = fp::cvt_s_w(c.f[1]);
    c.f[12] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 12;
    CALL(fn::menu_point_3d_move_with_delta_0026CA70, 0x0026C188u);
L_0026C188:;
    c.f[12] = 0u;
    c.budget -= 3;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animacion_giro); CALL(fn::set_float_at_48_return_value_00258230, 0x0026C194u);
L_0026C194:;
    c.r[v0].sd[0] = sx(f32(50.0f));
    c.f[12] = reg(c, v0);
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animacion_giro); CALL(fn::set_float_at_52_return_value_00258220, 0x0026C1A4u);
L_0026C1A4:;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animacion_giro);
    c.budget -= 3;
    li(c, a1, 1u); CALL(fn::set_bitmap_bit_002581D0, 0x0026C1B0u);
L_0026C1B0:;
    li(c, v1, 2u);
    c.budget -= 1;
L_0026C1B4:;
    li(c, v0, 6u);
    st16(reg(c, s0) + 274u, u16(reg(c, v1)));
    st32(reg(c, s0) + menu_seleccion_modo_anillo::paso, reg(c, v0));
    c.budget -= 3;
L_0026C1C0:;
    c.r[v0].d[0] = ld8(reg(c, s0) + menu_seleccion_modo_anillo::tiempo_emision);
    c.budget -= 3;
    { const bool t = c.r[v0].sd[0] < 0; li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::tiempo_emision);
        if (!t) {
            c.f[0] = reg(c, v0);
            c.budget -= 3;
            c.f[2] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, reg(c, v0) >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[2] = fp::cvt_s_w(c.f[0]);
            c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[2]);
            c.budget -= 7;
        }
    }
    c.f[1] = ld32(sp0 + 92u);
    c.r[v0].sd[0] = sx(0x4F000000u);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[1]);
        li(c, v1, c.f[0]);
        c.budget -= 4;
        st8(reg(c, a0), u8(reg(c, v1)));
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.r[v0].sd[0] = sx(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        st8(reg(c, a0), u8(reg(c, v1)));
        c.budget -= 7;
    }
    c.r[a0].d[0] = ld8(reg(c, s0) + menu_seleccion_modo_anillo::tiempo_emision);
    c.budget -= 3;
    if (c.r[a0].sd[0] >= 0) {
        c.f[0] = reg(c, a0);
        c.budget -= 3;
        c.f[1] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, a0) >> 1);
        c.r[v0].d[0] = c.r[a0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
        c.budget -= 7;
    }
    c.r[v0].sd[0] = sx(f32(30.0f));
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 6;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        st8(reg(c, s0) + menu_seleccion_modo_anillo::emitir_particulas, u8(0u));
        YIELD_AT(0x0026C2F0u);
    } else {
        c.budget -= 2;
        if (c.r[a0].sd[0] >= 0) {
            c.f[0] = reg(c, a0);
            c.budget -= 3;
            c.f[1] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, reg(c, a0) >> 1);
            c.r[v0].d[0] = c.r[a0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[1] = fp::cvt_s_w(c.f[0]);
            c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
            c.budget -= 7;
        }
        c.r[v0].sd[0] = sx(f32(2.0f));
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 6;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.r[v1].sd[0] = i16(ld16(reg(c, s0) + menu_seleccion_modo_anillo::desbloqueado));
            li(c, v0, 1u);
            c.budget -= 4;
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                c.budget -= 2;
                st8(reg(c, s0) + menu_seleccion_modo_anillo::emitir_particulas, u8(reg(c, v0)));
            } else {
                st8(reg(c, s0) + menu_seleccion_modo_anillo::emitir_particulas, u8(0u));
                c.budget -= 1;
            }
        }
    }
L_0026C2F0:;
    c.f[12] = ld32(sp0 + 92u);
    c.budget -= 3;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animacion_giro); CALL(fn::vector3_tween_update_00223580, 0x0026C2FCu);
L_0026C2FC:;
    c.f[0] = ld32(reg(c, s0) + menu_seleccion_modo_anillo::angulo_anillo);
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::indice_propio));
    c.f[13] = reg(c, v0);
    li(c, v1, ld32(reg(c, s0) + 196u));
    c.f[2] = ld32(reg(c, s0) + menu_seleccion_modo_anillo::giro_animado_x);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[0] = fp::cvt_s_w(c.f[0]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[13], c.f[0]);
    c.f[1] = reg(c, v0);
    c.f[4] = c.f[0] ^ fp::kSign;
    li(c, v0, reg(c, a0) - reg(c, v1));
    c.f[3] = reg(c, v0);
    c.f[0] = 0u;
    c.f[3] = fp::cvt_s_w(c.f[3]);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
    c.f[12] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[3]);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 23;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0026C928; } }
    c.r[v0].sd[0] = sx(0xC0490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0026C944; } }
L_0026C374:;
    li(c, t9, ld32(reg(c, s0) + menu_seleccion_modo_anillo::tabla_virtual_animador_1));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animador_1); VCALL(0x0026C384u);
L_0026C384:;
    c.r[v0].d[0] = ld8(reg(c, s0) + menu_seleccion_modo_anillo::animacion_giro);
    c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0026C710; } }
    li(c, v0, 4u);
    st32(reg(c, s0) + menu_seleccion_modo_anillo::paso, reg(c, v0));
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st8(reg(c, s0) + menu_seleccion_modo_anillo::emitir_particulas, u8(0u));  if (t) { goto L_0026C710; } }
L_0026C3A8:;
    c.budget -= 2;
    li(c, a0, 144u); CALL(fn::operator_new_00100590, 0x0026C3B0u);
L_0026C3B0:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        st32(reg(c, v0) + 16u, 0u);
        c.r[v1].sd[0] = sx(f32(1.0f));
        st32(reg(c, v0) + 20u, 0u);
        st32(reg(c, v0) + 24u, 0u);
        st32(reg(c, v0) + 28u, reg(c, v1));
        st32(reg(c, v0) + 32u, 0u);
        st32(reg(c, v0) + 48u, 0u);
        st32(reg(c, v0) + 52u, 0u);
        st32(reg(c, v0) + 56u, 0u);
        st32(reg(c, v0) + 60u, reg(c, v1));
        st32(reg(c, v0) + 68u, 0u);
        st32(reg(c, v0) + 76u, 0u);
        st32(reg(c, v0) + 80u, 0u);
        st32(reg(c, v0) + 92u, 0u);
        st32(reg(c, v0) + 96u, 0u);
        st32(reg(c, v0) + 100u, 0u);
        st32(reg(c, v0) + 104u, 0u);
        c.budget -= 19;
        st32(reg(c, v0) + 108u, 0u);
        YIELD_AT(0x0026C3B8u);
    }
L_0026C3B8:;
    st32(reg(c, s0) + menu_seleccion_modo_anillo::intro_modo, reg(c, v0));
    li(c, a1, ld32(reg(c, s0)));
    li(c, a2, ld32(reg(c, s0) + menu_seleccion_modo_anillo::modelo_bloqueado));
    c.budget -= 5;
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::intro_modo)); CALL(fn::menu_mode_intro_construct_with_submenus_00269810, 0x0026C3CCu);
L_0026C3CC:;
    li(c, s3, ld32(reg(c, s0) + menu_seleccion_modo_anillo::intro_modo));
    c.r[s2].d[0] = 0ull;
    c.r[s1].d[0] = 0ull;
    c.budget -= 3;
L_0026C3D8:;
    li(c, v0, ld32(reg(c, s3) + 100u));
    li(c, a0, reg(c, v0) + reg(c, s1));
    li(c, t9, ld32(reg(c, a0) + 8u));
    li(c, t9, ld32(reg(c, t9) + 40u));
    c.budget -= 6;
    VCALL(0x0026C3F0u);
L_0026C3F0:;
    li(c, v0, ld32(reg(c, s3) + 100u));
    li(c, v0, reg(c, v0) + reg(c, s1));
    li(c, a0, ld32(reg(c, v0) + 12u));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 28u));
    c.budget -= 7;
    li(c, a1, 1u); VCALL(0x0026C40Cu);
L_0026C40C:;
    li(c, s2, reg(c, s2) + 1u);
    c.r[v0].d[0] = c.r[s2].sd[0] < 2ll ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 384u);  if (t) { YIELD_AT(0x0026C3D8u); goto L_0026C3D8; } }
    li(c, a0, ld32(reg(c, s3) + 108u));
    li(c, t9, ld32(reg(c, a0) + 8u));
    li(c, t9, ld32(reg(c, t9) + 40u));
    c.budget -= 5;
    VCALL(0x0026C430u);
L_0026C430:;
    li(c, v0, ld32(reg(c, s3) + 108u));
    li(c, a0, ld32(reg(c, v0) + 12u));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 28u));
    c.budget -= 6;
    li(c, a1, 1u); VCALL(0x0026C448u);
L_0026C448:;
    li(c, a0, ld32(reg(c, s3) + 76u));
    li(c, v0, ld32(reg(c, s3)));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, a1, ld32(reg(c, v0) + 24u));
    li(c, t9, ld32(reg(c, t9) + 108u));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull; VCALL(0x0026C464u);
L_0026C464:;
    li(c, a0, ld32(reg(c, s3) + 92u));
    li(c, v0, ld32(reg(c, s3)));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, a1, ld32(reg(c, v0) + 24u));
    li(c, t9, ld32(reg(c, t9) + 108u));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull; VCALL(0x0026C480u);
L_0026C480:;
    li(c, v0, 8u);
    st32(reg(c, s0) + menu_seleccion_modo_anillo::paso, reg(c, v0));
    c.budget -= 2;
L_0026C488:;
    c.f[12] = ld32(sp0 + 92u);
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::intro_modo)); CALL(fn::menu_mode_intro_sequence_states_002695E0, 0x0026C494u);
L_0026C494:;
    li(c, v1, ld32(reg(c, s0) + menu_seleccion_modo_anillo::intro_modo));
    li(c, v0, 2u);
    c.r[v1].d[0] = ld16(reg(c, v1) + 124u);
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0026C710; } }
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::modelo_desbloqueado));
    li(c, a0, ld32(reg(c, v0) + modelo_con_movimiento::puntero_base_virtual));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 28u));
    c.budget -= 6;
    li(c, a1, 1u); VCALL(0x0026C4C0u);
L_0026C4C0:;
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::modelo_bloqueado));
    li(c, a0, ld32(reg(c, v0) + modelo_con_movimiento::puntero_base_virtual));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 28u));
    c.budget -= 6;
    li(c, a1, 1u); VCALL(0x0026C4D8u);
L_0026C4D8:;
    li(c, v1, 1u);
    st16(reg(c, s0) + menu_seleccion_modo_anillo::desbloqueado, u16(reg(c, v1)));
    c.r[v0].sd[0] = i16(ld16(reg(c, s0) + menu_seleccion_modo_anillo::desbloqueado));
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != c.r[v1].d[0];  if (t) { goto L_0026C50C; } }
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::modelo_desbloqueado));
    li(c, a0, ld32(reg(c, v0) + modelo_con_movimiento::puntero_base_virtual));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 28u));
    c.budget -= 6;
    c.r[a1].d[0] = 0ull; VCALL(0x0026C504u);
L_0026C504:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { goto L_0026C524; } }
L_0026C50C:;
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::modelo_bloqueado));
    li(c, a0, ld32(reg(c, v0) + modelo_con_movimiento::puntero_base_virtual));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 28u));
    c.budget -= 6;
    c.r[a1].d[0] = 0ull; VCALL(0x0026C524u);
L_0026C524:;
    c.r[v1].sd[0] = sx(0x00470000u);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[12] = ld32(reg(c, v1) - 4392u);
    c.f[0] = ld32(reg(c, v0) - 4392u);
    c.r[v1].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v1].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 11;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0026C9AC; } }
    c.r[v0].sd[0] = sx(0xC0490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0026C9D4; } }
L_0026C56C:;
    li(c, t9, ld32(reg(c, s0) + menu_seleccion_modo_anillo::tabla_virtual_animador_2));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animador_2); VCALL(0x0026C57Cu);
L_0026C57C:;
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::intro_modo));
    li(c, v0, 9u);
    c.r[v1].d[0] = ld16(reg(c, a0) + 126u);
    li(c, v1, reg(c, v1) + 1u);
    st16(reg(c, a0) + 126u, u16(reg(c, v1)));
    c.budget -= 7;
    { const bool t = 0ull == 0ull; st32(reg(c, s0) + menu_seleccion_modo_anillo::paso, reg(c, v0));  if (t) { goto L_0026C710; } }
L_0026C598:;
    c.f[12] = ld32(sp0 + 92u);
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::intro_modo)); CALL(fn::menu_mode_intro_sequence_states_002695E0, 0x0026C5A4u);
L_0026C5A4:;
    li(c, s1, ld32(reg(c, s0) + menu_seleccion_modo_anillo::intro_modo));
    li(c, v0, 7u);
    c.r[v1].d[0] = ld16(reg(c, s1) + 124u);
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0026C710; } }
    c.r[s3].d[0] = 0ull;
    c.r[s2].d[0] = 0ull;
    c.budget -= 2;
L_0026C5C0:;
    li(c, v0, ld32(reg(c, s1) + 100u));
    li(c, a0, reg(c, v0) + reg(c, s2));
    li(c, t9, ld32(reg(c, a0) + 8u));
    li(c, t9, ld32(reg(c, t9) + 44u));
    c.budget -= 6;
    VCALL(0x0026C5D8u);
L_0026C5D8:;
    li(c, s3, reg(c, s3) + 1u);
    c.r[v0].d[0] = c.r[s3].sd[0] < 2ll ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s2, reg(c, s2) + 384u);  if (t) { YIELD_AT(0x0026C5C0u); goto L_0026C5C0; } }
    li(c, a0, ld32(reg(c, s1) + 108u));
    li(c, t9, ld32(reg(c, a0) + 8u));
    li(c, t9, ld32(reg(c, t9) + 44u));
    c.budget -= 5;
    VCALL(0x0026C5FCu);
L_0026C5FC:;
    li(c, a0, ld32(reg(c, s1) + 76u));
    li(c, v0, ld32(reg(c, s1)));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 112u));
    c.budget -= 6;
    li(c, a1, ld32(reg(c, v0) + 24u)); VCALL(0x0026C614u);
L_0026C614:;
    li(c, a0, ld32(reg(c, s1) + 92u));
    li(c, v0, ld32(reg(c, s1)));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 112u));
    c.budget -= 6;
    li(c, a1, ld32(reg(c, v0) + 24u)); VCALL(0x0026C62Cu);
L_0026C62C:;
    li(c, v0, 10u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32(reg(c, s0) + menu_seleccion_modo_anillo::paso, reg(c, v0));  if (t) { goto L_0026C710; } }
L_0026C638:;
    li(c, s3, ld32(reg(c, s0) + menu_seleccion_modo_anillo::intro_modo));
    c.r[s2].d[0] = 0ull;
    c.r[s1].d[0] = 0ull;
    c.budget -= 3;
L_0026C644:;
    li(c, v0, ld32(reg(c, s3) + 100u));
    li(c, v0, reg(c, v0) + reg(c, s1));
    li(c, a0, ld32(reg(c, v0) + 12u));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 7;
    VCALL(0x0026C660u);
L_0026C660:;
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull;  if (t) { goto L_0026C6A4; } }
    }
    li(c, s2, reg(c, s2) + 1u);
    c.r[v0].d[0] = c.r[s2].sd[0] < 2ll ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 384u);  if (t) { YIELD_AT(0x0026C644u); goto L_0026C644; } }
    li(c, v0, ld32(reg(c, s3) + 108u));
    li(c, a0, ld32(reg(c, v0) + 12u));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 6;
    VCALL(0x0026C698u);
L_0026C698:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0026C9FC; } }
    c.r[v0].d[0] = 0ull;
    c.budget -= 1;
L_0026C6A4:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0026C710; } }
    li(c, s1, ld32(reg(c, s0) + menu_seleccion_modo_anillo::intro_modo));
    c.budget -= 3;
    { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_0026C6C8; } }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::release_members_0026BB20, 0x0026C6C0u);
L_0026C6C0:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::operator_delete_00100400, 0x0026C6C8u);
L_0026C6C8:;
    st32(reg(c, s0) + menu_seleccion_modo_anillo::intro_modo, 0u);
    li(c, v0, 4u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st32(reg(c, s0) + menu_seleccion_modo_anillo::paso, reg(c, v0));  if (t) { goto L_0026C710; } }
L_0026C6D8:;
    li(c, v0, 12u);
    st32(reg(c, s0) + menu_seleccion_modo_anillo::paso, reg(c, v0));
    c.budget -= 2;
L_0026C6E0:;
    c.f[2] = ld32(reg(c, s0) + menu_seleccion_modo_anillo::angulo_nodos);
    c.r[v0].sd[0] = sx(0x3BA30000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 55050ull;  // = 0.005f
    c.f[1] = reg(c, v1);
    c.r[v0].sd[0] = sx(f32(3.0f));
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 11;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(reg(c, s0) + menu_seleccion_modo_anillo::angulo_nodos, c.f[1]);
        if (!t) {
            st32(reg(c, s0) + menu_seleccion_modo_anillo::angulo_nodos, c.f[0]);
            c.budget -= 1;
        }
    }
L_0026C710:;
    c.r[v0].d[0] = ld8(reg(c, s0) + menu_seleccion_modo_anillo::animar_modelos);
    c.budget -= 1;
L_0026C714:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0026C778; } }
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::modelo_desbloqueado));
    c.f[12] = ld32(sp0 + 92u);
    c.budget -= 4;
    c.r[a1].d[0] = 0ull; CALL(fn::model_instance_update_motion_matrices_0014F130, 0x0026C72Cu);
L_0026C72C:;
    c.r[s2].d[0] = 0ull;
    c.r[s1].d[0] = c.r[s0].d[0];
    c.budget -= 2;
L_0026C734:;
    li(c, a0, ld32(reg(c, s1) + 120u));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_0026C758; } }
    c.budget -= 2;
    li(c, a1, sp0 + 92u); CALL(fn::motion_advance_time_with_end_check_001CFBA0, 0x0026C748u);
L_0026C748:;
    li(c, a1, ld32(reg(c, s1) + 16u));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s1) + 120u)); CALL(fn::apply_channel_001CF790, 0x0026C754u);
L_0026C754:;
    c.budget -= 1;
L_0026C758:;
    li(c, a0, ld32(reg(c, s1) + 16u));
    c.f[12] = ld32(sp0 + 92u);
    c.budget -= 4;
    c.r[a1].d[0] = 0ull; CALL(fn::model_instance_update_motion_matrices_0014F130, 0x0026C768u);
L_0026C768:;
    li(c, s2, reg(c, s2) + 1u);
    c.r[v0].d[0] = c.r[s2].sd[0] < 13ll ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);  if (t) { YIELD_AT(0x0026C734u); goto L_0026C734; } }
L_0026C778:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::menu_mode_ring_update_node_rotations_0026CAB0, 0x0026C780u);
L_0026C780:;
    ld128(align16(reg(c, s0) + menu_seleccion_modo_anillo::posicion_base), c.r[v0]);
    st128(align16(reg(c, s0) + menu_seleccion_modo_anillo::posicion_actual), c.r[v0]);
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::modelo_desbloqueado));
    ld128(align16(reg(c, v0) + modelo_con_movimiento::posicion_nodo), c.r[v0]);
    st128(align16(reg(c, s0) + menu_seleccion_modo_anillo::posicion_base), c.r[v0]);
    c.f[12] = ld32(sp0 + 92u);
    c.budget -= 8;
    c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::menu_mode_particles_emit_and_update_0026D000, 0x0026C7A0u);
L_0026C7A0:;
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(112);
L_0026C7A8:;
    c.budget -= 2;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026C7B0u);
L_0026C7B0:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);  if (t) { YIELD_AT(0x0026BDDCu); goto L_0026BDDC; } }
L_0026C7C4:;
    c.budget -= 2;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026C7CCu);
L_0026C7CC:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);  if (t) { YIELD_AT(0x0026BDDCu); goto L_0026BDDC; } }
L_0026C7E0:;
    c.budget -= 2;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026C7E8u);
L_0026C7E8:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);  if (t) { YIELD_AT(0x0026BE90u); goto L_0026BE90; } }
L_0026C7FC:;
    c.budget -= 2;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026C804u);
L_0026C804:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);  if (t) { YIELD_AT(0x0026BE90u); goto L_0026BE90; } }
L_0026C818:;
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::modelo_desbloqueado));
    li(c, a0, ld32(reg(c, v0) + modelo_con_movimiento::puntero_base_virtual));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 6;
    VCALL(0x0026C830u);
L_0026C830:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { YIELD_AT(0x0026BEC4u); goto L_0026BEC4; } }
    c.r[v1].sd[0] = i16(ld16(reg(c, s0) + menu_seleccion_modo_anillo::desbloqueado));
    li(c, v0, 1u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.budget -= 2;
        st8(reg(c, s0) + menu_seleccion_modo_anillo::emitir_particulas, u8(reg(c, v0)));
    } else {
        st8(reg(c, s0) + menu_seleccion_modo_anillo::emitir_particulas, u8(0u));
        c.budget -= 1;
    }
    c.r[v1].sd[0] = i16(ld16(reg(c, s0) + menu_seleccion_modo_anillo::desbloqueado));
    li(c, v0, 1u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0026C884; } }
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::modelo_desbloqueado));
    li(c, a0, ld32(reg(c, v0) + modelo_con_movimiento::puntero_base_virtual));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 28u));
    c.budget -= 6;
    c.r[a1].d[0] = 0ull; VCALL(0x0026C87Cu);
L_0026C87C:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld8(reg(c, s0) + menu_seleccion_modo_anillo::tiempo_emision);  if (t) { YIELD_AT(0x0026BEC8u); goto L_0026BEC8; } }
L_0026C884:;
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::modelo_bloqueado));
    li(c, a0, ld32(reg(c, v0) + modelo_con_movimiento::puntero_base_virtual));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 28u));
    c.budget -= 6;
    c.r[a1].d[0] = 0ull; VCALL(0x0026C89Cu);
L_0026C89C:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x0026BEC4u); goto L_0026BEC4; } }
L_0026C8A4:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st8(reg(c, s0) + menu_seleccion_modo_anillo::emitir_particulas, u8(0u));  if (t) { YIELD_AT(0x0026BF90u); goto L_0026BF90; } }
L_0026C8AC:;
    li(c, v0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::sprites_particulas));
    c.r[a1].d[0] = c.r[s1].d[0];
    li(c, a2, reg(c, gp) - 30952u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x0026C8C0u);
L_0026C8C0:;
    c.r[v0].sd[0] = i16(ld16(reg(c, s0) + 362u));
    li(c, s1, reg(c, s1) + 1u);
    c.r[v0].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { YIELD_AT(0x0026C8ACu); goto L_0026C8AC; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].sd[0] = i16(ld16(reg(c, s0) + menu_seleccion_modo_anillo::cantidad_particulas));  if (t) { YIELD_AT(0x0026C018u); goto L_0026C018; } }
L_0026C8DC:;
    li(c, v0, 4u);
    c.budget -= 1;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32(reg(c, s0) + menu_seleccion_modo_anillo::paso, reg(c, v0));  if (t) { YIELD_AT(0x0026C050u); goto L_0026C050; } }
L_0026C8E8:;
    c.budget -= 2;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026C8F0u);
L_0026C8F0:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
    YIELD_AT(0x0026C0C0u);
    li(c, t9, ld32(reg(c, s0) + menu_seleccion_modo_anillo::tabla_virtual_animador_1));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animador_1); VCALL(0x0026C0D0u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld8(reg(c, s0) + menu_seleccion_modo_anillo::animar_modelos);  if (t) { goto L_0026C714; } }
L_0026C904:;
    c.budget -= 2;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026C90Cu);
L_0026C90C:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    YIELD_AT(0x0026C0C0u);
    li(c, t9, ld32(reg(c, s0) + menu_seleccion_modo_anillo::tabla_virtual_animador_1));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animador_1); VCALL(0x0026C0D0u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld8(reg(c, s0) + menu_seleccion_modo_anillo::animar_modelos);  if (t) { goto L_0026C714; } }
L_0026C928:;
    c.budget -= 2;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026C930u);
L_0026C930:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);  if (t) { YIELD_AT(0x0026C374u); goto L_0026C374; } }
L_0026C944:;
    c.budget -= 2;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026C94Cu);
L_0026C94C:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);  if (t) { YIELD_AT(0x0026C374u); goto L_0026C374; } }
L_0026C9AC:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026C9C0u);
L_0026C9C0:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
    YIELD_AT(0x0026C56Cu);
    li(c, t9, ld32(reg(c, s0) + menu_seleccion_modo_anillo::tabla_virtual_animador_2));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animador_2); VCALL(0x0026C57Cu);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::intro_modo));
    li(c, v0, 9u);
    c.r[v1].d[0] = ld16(reg(c, a0) + 126u);
    li(c, v1, reg(c, v1) + 1u);
    st16(reg(c, a0) + 126u, u16(reg(c, v1)));
    c.budget -= 7;
    { const bool t = 0ull == 0ull; st32(reg(c, s0) + menu_seleccion_modo_anillo::paso, reg(c, v0));  if (t) { goto L_0026C710; } }
L_0026C9D4:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026C9E8u);
L_0026C9E8:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    YIELD_AT(0x0026C56Cu);
    li(c, t9, ld32(reg(c, s0) + menu_seleccion_modo_anillo::tabla_virtual_animador_2));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animador_2); VCALL(0x0026C57Cu);
    li(c, a0, ld32(reg(c, s0) + menu_seleccion_modo_anillo::intro_modo));
    li(c, v0, 9u);
    c.r[v1].d[0] = ld16(reg(c, a0) + 126u);
    li(c, v1, reg(c, v1) + 1u);
    st16(reg(c, a0) + 126u, u16(reg(c, v1)));
    c.budget -= 7;
    { const bool t = 0ull == 0ull; st32(reg(c, s0) + menu_seleccion_modo_anillo::paso, reg(c, v0));  if (t) { goto L_0026C710; } }
L_0026C9FC:;
    li(c, a0, ld32(reg(c, s3) + 76u));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 5;
    VCALL(0x0026CA10u);
L_0026CA10:;
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull;  if (t) { YIELD_AT(0x0026C6A4u); goto L_0026C6A4; } }
    }
    li(c, a0, ld32(reg(c, s3) + 92u));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 5;
    VCALL(0x0026CA34u);
L_0026CA34:;
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull;  if (t) { YIELD_AT(0x0026C6A4u); goto L_0026C6A4; } }
    }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = 1ull;  if (t) { YIELD_AT(0x0026C6A4u); goto L_0026C6A4; } }
}

// FUN_0026CAB0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1063A0, 11D2A0, 137CA0, 137D00, 137DB0, 159920, 17BD90, 198E10, 198E70, 3189D0, 3229D0, 322CE0, 3239D0; 8 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_mode_ring_update_node_rotations_0026CAB0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 1056u); sp0 = reg(c, sp);
    st64(sp0 + 160u, c.r[ra].d[0]);
    st128(align16(sp0 + 144u), c.r[s8]);
    st128(align16(sp0 + 128u), c.r[s7]);
    st128(align16(sp0 + 112u), c.r[s6]);
    st128(align16(sp0 + 96u), c.r[s5]);
    st128(align16(sp0 + 80u), c.r[s4]);
    st128(align16(sp0 + 64u), c.r[s3]);
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0, c.f[20]);
    c.r[v0].sd[0] = i8(ld8(reg(c, gp) - 28988u));
    c.budget -= 15;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[a0].d[0];
        if (t) {
            c.r[v1].sd[0] = sx(0x3F190000u);
            c.r[v0].sd[0] = sx(0x00470000u);
            c.r[a0].d[0] = c.r[v1].d[0] | 39322ull;  // = 0.6f
            st32(reg(c, v0) - 4416u, reg(c, a0));
            c.r[v1].sd[0] = sx(0x00470000u);
            c.r[v0].sd[0] = sx(0x00470000u);
            st32(reg(c, v1) - 4412u, reg(c, a0));
            st32(reg(c, v0) - 4408u, reg(c, a0));
            c.r[v1].sd[0] = sx(f32(1.0f));
            c.r[v0].sd[0] = sx(0x00470000u);
            st32(reg(c, v0) - 4404u, reg(c, v1));
            li(c, v0, 1u);
            c.budget -= 14;
            st8(reg(c, gp) - 28988u, u8(reg(c, v0)));
            YIELD_AT(0x0026CAECu);
        }
    }
    c.r[v0].sd[0] = sx(0x00510000u);
    li(c, t9, ld32(reg(c, s0) + menu_seleccion_modo_anillo::tabla_virtual_animador_2));
    c.f[0] = ld32(reg(c, v0) + 5904u);
    c.r[v1].sd[0] = sx(0x3BA30000u);
    c.r[v1].d[0] = c.r[v1].d[0] | 55050ull;  // = 0.005f
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animador_2);
    c.f[1] = reg(c, v1);
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 10;
    c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); VCALL(0x0026CB14u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[12] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026CDD8u);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        YIELD_AT(0x0026CB50u);
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026CE00u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            YIELD_AT(0x0026CB50u);
        }
    }
    li(c, t9, ld32(reg(c, s0) + menu_seleccion_modo_anillo::tabla_virtual_animador_2));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animador_2); VCALL(0x0026CB60u);
    c.budget -= 2;
    li(c, a0, sp0 + 976u); CALL(fn::mat4_set_identity_00322CE0, 0x0026CB68u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, s2, sp0 + 964u);
    st32(sp0 + 944u, 0u);
    li(c, s1, sp0 + 968u);
    st32(sp0 + 948u, 0u);
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animador_1);
    st32(sp0 + 952u, reg(c, v0));
    st32(sp0 + 956u, reg(c, v0));
    li(c, t9, ld32(reg(c, s0) + menu_seleccion_modo_anillo::tabla_virtual_animador_1));
    st32(sp0 + 972u, reg(c, v0));
    st32(sp0 + 960u, 0u);
    st32(reg(c, s2), 0u);
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 15;
    st32(reg(c, s1), 0u); VCALL(0x0026CBA4u);
    st32(sp0 + 1052u, c.f[0]);
    c.budget -= 3;
    li(c, a0, sp0 + 560u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x0026CBB0u);
    li(c, a0, sp0 + 560u);
    c.budget -= 3;
    li(c, a1, sp0 + 1052u); CALL(fn::mat4_pre_rotate_a_00137D00, 0x0026CBBCu);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 816u); CALL(fn::mat4_copy_00137CA0, 0x0026CBC8u);
    li(c, a0, sp0 + 752u);
    li(c, a1, sp0 + 944u);
    c.budget -= 4;
    li(c, a2, sp0 + 816u); CALL(fn::vec4_transform_mat4_003239D0, 0x0026CBD8u);
    c.r[v0].sd[0] = sx(f32(60.0f));
    ld128(align16(sp0 + 752u), c.r[v1]);
    c.f[8] = reg(c, v0);
    li(c, a0, sp0 + 688u);
    c.r[v0].sd[0] = sx(f32(70.0f));
    c.f[5] = reg(c, v0);
    c.r[v0].sd[0] = sx(f32(15.0f));
    st128(align16(sp0 + 944u), c.r[v1]);
    c.f[3] = reg(c, v0);
    c.f[9] = ld32(sp0 + 944u);
    c.r[v0].sd[0] = sx(f32(12.5f));
    c.f[0] = reg(c, v0);
    c.f[7] = ld32(reg(c, s0) + menu_seleccion_modo_anillo::angulo_nodos);
    c.r[v0].sd[0] = sx(f32(31.0f));
    c.f[2] = c.f[0] ^ fp::kSign;
    c.f[1] = reg(c, v0);
    c.f[0] = 0u;
    c.f[6] = ld32(sp0 + 944u);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[9]);
    st32(reg(c, s2), c.f[0]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[8], c.f[7]);
    c.f[1] = fp::ee::mul(c.fcr31, c.f[0], c.f[6]);
    c.f[4] = ld32(sp0 + 952u);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[5], c.f[7]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[4]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[3]);
    st32(sp0 + 960u, c.f[1]);
    c.budget -= 30;
    st32(reg(c, s1), c.f[0]); CALL(fn::mat4_set_identity_00322CE0, 0x0026CC50u);
    c.budget -= 2;
    li(c, a0, sp0 + 688u); CALL(fn::mat4_set_identity_00322CE0, 0x0026CC58u);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v1].sd[0] = sx(0x00470000u);
    c.f[2] = ld32(reg(c, v0) - 4416u);
    li(c, a0, sp0 + 976u);
    c.f[1] = ld32(reg(c, v1) - 4412u);
    c.r[a1].d[0] = c.r[a0].d[0];
    li(c, a2, sp0 + 688u);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[0] = ld32(reg(c, v0) - 4408u);
    st32(sp0 + 688u, c.f[2]);
    st32(sp0 + 708u, c.f[1]);
    c.budget -= 13;
    st32(sp0 + 728u, c.f[0]); CALL(fn::multiply_matrices_with_interrupts_off_001063A0, 0x0026CC8Cu);
    li(c, t9, ld32(reg(c, s0) + menu_seleccion_modo_anillo::tabla_virtual_animador_1));
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animador_1); VCALL(0x0026CC9Cu);
    li(c, t9, ld32(reg(c, s0) + menu_seleccion_modo_anillo::tabla_virtual_animador_2));
    c.f[20] = c.f[0];
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 5;
    li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animador_2); VCALL(0x0026CCB0u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 812u, reg(c, v0));
    li(c, a0, sp0 + 496u);
    st32(sp0 + 800u, 0u);
    st32(sp0 + 808u, 0u);
    c.budget -= 8;
    st32(sp0 + 804u, c.f[0]); CALL(fn::object_set_identity_return_self_0017BD90, 0x0026CCD0u);
    c.budget -= 2;
    li(c, a0, sp0 + 496u); CALL(fn::identity_return_self_00198E70, 0x0026CCD8u);
    li(c, a0, sp0 + 496u);
    c.budget -= 3;
    li(c, a1, sp0 + 800u); CALL(fn::mat4_build_from_angles_a_003229D0, 0x0026CCE4u);
    li(c, a0, sp0 + 432u);
    li(c, a1, sp0 + 496u);
    c.budget -= 4;
    li(c, a2, sp0 + 976u); CALL(fn::math_matrix_multiply_twice_in_place_00198E10, 0x0026CCF4u);
    li(c, a0, sp0 + 976u);
    c.budget -= 3;
    li(c, a1, sp0 + 432u); CALL(fn::mat4_copy_plain_00159920, 0x0026CD00u);
    ld128(align16(sp0 + 960u), c.r[v1]);
    li(c, v0, 1u);
    st128(align16(sp0 + 1024u), c.r[v1]);
    c.r[v1].sd[0] = i16(ld16(reg(c, s0) + menu_seleccion_modo_anillo::desbloqueado));
    c.budget -= 6;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, v1, ld32(reg(c, s0) + menu_seleccion_modo_anillo::modelo_desbloqueado));
        ld128(align16(sp0 + 976u), c.r[v0]);
        li(c, a0, reg(c, v1) + modelo_con_movimiento::nodo_raiz);
        st128(align16(reg(c, v1) + modelo_con_movimiento::nodo_raiz), c.r[v0]);
        ld128(align16(sp0 + 992u), c.r[v0]);
        st128(align16(reg(c, v1) + modelo_con_movimiento::matriz_nodo_fila_1), c.r[v0]);
        ld128(align16(sp0 + 1008u), c.r[v0]);
        st128(align16(reg(c, v1) + modelo_con_movimiento::matriz_nodo_fila_2), c.r[v0]);
        ld128(align16(sp0 + 1024u), c.r[v0]);
        c.budget -= 11;
        st128(align16(reg(c, v1) + modelo_con_movimiento::posicion_nodo), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0026CD44u);
        c.budget -= 2;
        c.r[v1].d[0] = ld8(reg(c, s0) + menu_seleccion_modo_anillo::animar_modelos);
    } else {
        li(c, v1, ld32(reg(c, s0) + menu_seleccion_modo_anillo::modelo_bloqueado));
        ld128(align16(sp0 + 976u), c.r[v0]);
        li(c, a0, reg(c, v1) + modelo_con_movimiento::nodo_raiz);
        st128(align16(reg(c, v1) + modelo_con_movimiento::nodo_raiz), c.r[v0]);
        ld128(align16(sp0 + 992u), c.r[v0]);
        st128(align16(reg(c, v1) + modelo_con_movimiento::matriz_nodo_fila_1), c.r[v0]);
        ld128(align16(sp0 + 1008u), c.r[v0]);
        st128(align16(reg(c, v1) + modelo_con_movimiento::matriz_nodo_fila_2), c.r[v0]);
        ld128(align16(sp0 + 1024u), c.r[v0]);
        c.budget -= 11;
        st128(align16(reg(c, v1) + modelo_con_movimiento::posicion_nodo), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0026CD78u);
        c.r[v1].d[0] = ld8(reg(c, s0) + menu_seleccion_modo_anillo::animar_modelos);
        c.budget -= 1;
    }
    c.budget -= 2;
    if (c.r[v1].d[0] != 0ull) {
        c.r[s5].d[0] = 0ull;
        c.r[s4].d[0] = c.r[s0].d[0];
        li(c, s3, sp0 + 644u);
        li(c, s2, sp0 + 664u);
        li(c, s6, sp0 + 788u);
        li(c, s7, sp0 + 792u);
        li(c, s8, sp0 + 796u);
        li(c, s1, sp0 + 928u);
        c.budget -= 8;
        { bool again;
        do {
            c.budget -= 2;
            li(c, a0, sp0 + 880u); CALL(fn::mat4_set_identity_00322CE0, 0x0026CE3Cu);
            c.budget -= 2;
            li(c, a0, sp0 + 624u); CALL(fn::mat4_set_identity_00322CE0, 0x0026CE44u);
            c.budget -= 2;
            li(c, a0, sp0 + 624u); CALL(fn::mat4_set_identity_00322CE0, 0x0026CE4Cu);
            c.r[v0].sd[0] = sx(0x00470000u);
            c.r[v1].sd[0] = sx(0x00470000u);
            c.f[2] = ld32(reg(c, v0) - 4416u);
            li(c, a0, sp0 + 880u);
            c.f[1] = ld32(reg(c, v1) - 4412u);
            c.r[a1].d[0] = c.r[a0].d[0];
            li(c, a2, sp0 + 624u);
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32(reg(c, v0) - 4408u);
            st32(sp0 + 624u, c.f[2]);
            st32(reg(c, s3), c.f[1]);
            c.budget -= 13;
            st32(reg(c, s2), c.f[0]); CALL(fn::multiply_matrices_with_interrupts_off_001063A0, 0x0026CE80u);
            li(c, v0, 6u);
            c.budget -= 3;
            if (c.r[s5].d[0] == c.r[v0].d[0]) {
                li(c, t9, ld32(reg(c, s0) + menu_seleccion_modo_anillo::tabla_virtual_animador_1));
                li(c, t9, ld32(reg(c, t9) + 8u));
                c.budget -= 4;
                li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animador_1); VCALL(0x0026CE9Cu);
                c.r[v0].sd[0] = sx(f32(1.0f));
                li(c, a0, sp0 + 368u);
                st32(reg(c, s6), c.f[0]);
                st32(reg(c, s8), reg(c, v0));
                st32(sp0 + 784u, 0u);
                c.budget -= 7;
                st32(reg(c, s7), 0u); CALL(fn::object_set_identity_return_self_0017BD90, 0x0026CEB8u);
                c.budget -= 2;
                li(c, a0, sp0 + 368u); CALL(fn::identity_return_self_00198E70, 0x0026CEC0u);
                li(c, a0, sp0 + 368u);
                c.budget -= 3;
                li(c, a1, sp0 + 784u); CALL(fn::mat4_build_from_angles_a_003229D0, 0x0026CECCu);
                li(c, a0, sp0 + 304u);
                li(c, a1, sp0 + 368u);
                c.budget -= 4;
                li(c, a2, sp0 + 880u); CALL(fn::math_matrix_multiply_twice_in_place_00198E10, 0x0026CEDCu);
                li(c, a0, sp0 + 880u);
                c.budget -= 3;
                li(c, a1, sp0 + 304u); CALL(fn::mat4_copy_plain_00159920, 0x0026CEE8u);
                c.budget -= 2;
            } else {
                li(c, t9, ld32(reg(c, s0) + menu_seleccion_modo_anillo::tabla_virtual_animador_1));
                li(c, t9, ld32(reg(c, t9) + 8u));
                c.budget -= 4;
                li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animador_1); VCALL(0x0026CF00u);
                li(c, t9, ld32(reg(c, s0) + menu_seleccion_modo_anillo::tabla_virtual_animador_2));
                c.f[20] = c.f[0];
                li(c, t9, ld32(reg(c, t9) + 8u));
                c.budget -= 5;
                li(c, a0, reg(c, s0) + menu_seleccion_modo_anillo::animador_2); VCALL(0x0026CF14u);
                li(c, v0, sp0 + 776u);
                c.r[v1].sd[0] = sx(f32(1.0f));
                st32(reg(c, v0), 0u);
                c.f[0] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
                li(c, v0, sp0 + 780u);
                li(c, a0, sp0 + 240u);
                st32(reg(c, v0), reg(c, v1));
                li(c, v0, sp0 + 772u);
                st32(sp0 + 768u, 0u);
                c.budget -= 11;
                st32(reg(c, v0), c.f[0]); CALL(fn::object_set_identity_return_self_0017BD90, 0x0026CF40u);
                c.budget -= 2;
                li(c, a0, sp0 + 240u); CALL(fn::identity_return_self_00198E70, 0x0026CF48u);
                li(c, a0, sp0 + 240u);
                c.budget -= 3;
                li(c, a1, sp0 + 768u); CALL(fn::mat4_build_from_angles_a_003229D0, 0x0026CF54u);
                li(c, a0, sp0 + 176u);
                li(c, a1, sp0 + 240u);
                c.budget -= 4;
                li(c, a2, sp0 + 880u); CALL(fn::math_matrix_multiply_twice_in_place_00198E10, 0x0026CF64u);
                li(c, a0, sp0 + 880u);
                c.budget -= 3;
                li(c, a1, sp0 + 176u); CALL(fn::mat4_copy_plain_00159920, 0x0026CF70u);
            }
            ld128(align16(sp0 + 960u), c.r[v1]);
            ld128(align16(sp0 + 880u), c.r[v0]);
            st128(align16(reg(c, s1)), c.r[v1]);
            li(c, v1, ld32(reg(c, s4) + 16u));
            st128(align16(reg(c, v1) + 288u), c.r[v0]);
            li(c, a0, reg(c, v1) + 288u);
            li(c, v0, sp0 + 896u);
            ld128(align16(reg(c, v0)), c.r[v0]);
            st128(align16(reg(c, v1) + 304u), c.r[v0]);
            li(c, v0, sp0 + 912u);
            ld128(align16(reg(c, v0)), c.r[v0]);
            st128(align16(reg(c, v1) + 320u), c.r[v0]);
            ld128(align16(reg(c, s1)), c.r[v0]);
            c.budget -= 15;
            st128(align16(reg(c, v1) + 336u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0026CFACu);
            li(c, s5, reg(c, s5) + 1u);
            c.r[v1].d[0] = c.r[s5].sd[0] < 13ll ? 1ull : 0ull;
            c.budget -= 4;
            again = c.r[v1].d[0] != 0ull; li(c, s4, reg(c, s4) + 4u);
            if (again) { YIELD_AT(0x0026CE34u); }
        } while (again); }
        c.budget -= 2;
        YIELD_AT(0x0026CD84u);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 160u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 144u), c.r[s8]);
    ld128(align16(sp0 + 128u), c.r[s7]);
    ld128(align16(sp0 + 112u), c.r[s6]);
    ld128(align16(sp0 + 96u), c.r[s5]);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 12;
    RETURN_FRAME(1056);
}

// FUN_0026D000: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1AF5B0, 1E0AA0, 323B10, 32F1C0, 32F300, 32F580, 32F6A0. Evidencia: traduccion. Confianza: baja.
bool menu_mode_particles_emit_and_update_0026D000(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 432u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(f32(1.0f));
    st64(sp0 + 192u, c.r[ra].d[0]);
    st128(align16(sp0 + 176u), c.r[s8]);
    st128(align16(sp0 + 160u), c.r[s7]);
    st128(align16(sp0 + 144u), c.r[s6]);
    st128(align16(sp0 + 128u), c.r[s5]);
    st128(align16(sp0 + 112u), c.r[s4]);
    st128(align16(sp0 + 96u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 80u), c.r[s2]);
    c.r[s3].d[0] = 0ull;
    st128(align16(sp0 + 64u), c.r[s1]);
    st128(align16(sp0 + 48u), c.r[s0]);
    st32(sp0 + 44u, c.f[31]);
    st32(sp0 + 40u, c.f[30]);
    st32(sp0 + 36u, c.f[29]);
    st32(sp0 + 32u, c.f[28]);
    st32(sp0 + 28u, c.f[27]);
    st32(sp0 + 24u, c.f[26]);
    st32(sp0 + 20u, c.f[25]);
    st32(sp0 + 16u, c.f[24]);
    st32(sp0 + 12u, c.f[23]);
    st32(sp0 + 8u, c.f[22]);
    st32(sp0 + 4u, c.f[21]);
    st32(sp0, c.f[20]);
    c.f[5] = ld32(reg(c, a0) + 216u);
    c.f[4] = ld32(reg(c, a0) + 232u);
    c.f[3] = ld32(reg(c, a0) + 212u);
    c.f[2] = ld32(reg(c, a0) + 228u);
    c.f[1] = ld32(reg(c, a0) + 208u);
    c.f[0] = ld32(reg(c, a0) + 224u);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    st32(sp0 + 364u, reg(c, v1));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 360u, c.f[4]);
    st32(sp0 + 356u, c.f[2]);
    st32(sp0 + 352u, c.f[0]);
    c.r[v1].sd[0] = i16(ld16(reg(c, a0) + 360u));
    c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 43;
    { const bool t = c.r[at].d[0] == 0ull; c.f[31] = c.f[12];  if (t) { goto L_0026D6B0; } }
    c.r[v1].sd[0] = sx(0x00470000u);
    c.r[a1].sd[0] = sx(0x00470000u);
    c.f[25] = ld32(reg(c, v1) - 4400u);
    c.r[s5].d[0] = 0ull;
    c.f[2] = ld32(reg(c, a1) - 4448u);
    c.r[s1].d[0] = 0ull;
    li(c, s0, 1u);
    li(c, s6, sp0 + 340u);
    li(c, s7, sp0 + 344u);
    li(c, s8, sp0 + 324u);
    c.r[v1].sd[0] = sx(0x3D4C0000u);
    c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;  // = 0.05f
    c.f[0] = reg(c, v1);
    c.f[24] = fp::ee::mul(c.fcr31, c.f[0], c.f[31]);
    c.r[v1].sd[0] = sx(0x3CA30000u);
    c.r[a0].d[0] = c.r[v1].d[0] | 55050ull;  // = 0.02f
    c.r[v1].sd[0] = sx(f32(0.0078125f));
    c.f[0] = reg(c, a0);
    c.f[3] = reg(c, v1);
    c.f[23] = fp::ee::mul(c.fcr31, c.f[0], c.f[31]);
    c.r[a0].sd[0] = sx(0x00470000u);
    c.r[v1].sd[0] = sx(0x00470000u);
    c.f[0] = ld32(reg(c, v1) - 4440u);
    c.f[1] = ld32(reg(c, a0) - 4444u);
    c.f[22] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[3]);
    st32(sp0 + 212u, c.f[0]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[3]);
    st32(sp0 + 220u, c.f[0]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[3], c.f[1]);
    st32(sp0 + 216u, c.f[0]);
    c.budget -= 32;
L_0026D12C:;
    li(c, a0, ld32(reg(c, s4) + menu_seleccion_modo_anillo::particulas));
    li(c, v1, 2u);
    li(c, s2, reg(c, a0) + reg(c, s5));
    c.r[a0].sd[0] = i16(ld16(reg(c, s2) + 24u));
    c.budget -= 6;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        c.budget -= 2;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { goto L_0026D690; } }
        }
        li(c, v0, ld32(reg(c, s4) + menu_seleccion_modo_anillo::sprites_particulas));
        c.r[a1].d[0] = c.r[s1].d[0];
        li(c, a2, reg(c, gp) - 30948u);
        c.budget -= 5;
        li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x0026D16Cu);
        li(c, v0, ld32(reg(c, s4) + menu_seleccion_modo_anillo::sprites_particulas));
        c.r[a1].d[0] = c.r[s0].d[0];
        li(c, a2, reg(c, gp) - 30944u);
        c.budget -= 5;
        li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x0026D180u);
        c.r[v1].d[0] = ld8(reg(c, s4) + menu_seleccion_modo_anillo::emitir_particulas);
        c.budget -= 3;
        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_0026D690; } }
        c.budget -= 2;
        CALL(fn::random_next_mt19937_001AF5B0, 0x0026D194u);
        c.budget -= 2;
        if (c.r[v0].sd[0] >= 0) {
            c.f[0] = reg(c, v0);
            c.budget -= 3;
            c.f[2] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, reg(c, v0) >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[2] = fp::cvt_s_w(c.f[0]);
            c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[2]);
            c.budget -= 7;
        }
        c.r[v0].sd[0] = sx(0x4F800000u);
        c.f[1] = reg(c, v0);
        c.f[0] = reg(c, s3);
        c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
        c.r[v0].sd[0] = sx(f32(1.0f));
        st32(reg(c, s2) + 20u, c.f[1]);
        c.f[2] = ld32(reg(c, s4) + menu_seleccion_modo_anillo::velocidad_particulas);
        c.f[3] = reg(c, v0);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.r[v0].sd[0] = i16(ld16(reg(c, s4) + menu_seleccion_modo_anillo::cantidad_particulas));
        c.f[2] = fp::ee::div(c.fcr31, c.f[3], c.f[2]);
        c.f[1] = reg(c, v0);
        c.f[2] = fp::ee::add(c.fcr31, c.f[25], c.f[2]);
        c.f[1] = fp::cvt_s_w(c.f[1]);
        c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[3]));
        c.budget -= 20;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(reg(c, s2) + 16u, c.f[0]);  if (t) { goto L_0026D6B8; } }
        c.budget -= 1;
        { bool again;
        do {
            c.f[0] = ld32(reg(c, s2) + 16u);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[3]);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[3]));
            st32(reg(c, s2) + 16u, c.f[0]);
            c.budget -= 7;
            again = !(c.fcr31 & kFpuCondition);
            if (again) { YIELD_AT(0x0026D218u); }
        } while (again); }
        c.budget -= 2;
        li(c, v0, 2u);
        c.budget -= 2;
        st16(reg(c, s2) + 24u, u16(reg(c, v0)));
        YIELD_AT(0x0026D240u);
    }
L_0026D240:;
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[1] = ld32(reg(c, s2) + 20u);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[24]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition); st32(reg(c, s2) + 20u, c.f[1]);
        if (t) {
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 3;
            st32(reg(c, s2) + 20u, c.f[0]);
            YIELD_AT(0x0026D260u);
        }
    }
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[2] = ld32(reg(c, s2) + 16u);
    c.f[3] = ld32(reg(c, s4) + menu_seleccion_modo_anillo::velocidad_particulas);
    c.f[1] = 0u;
    c.f[0] = reg(c, v0);
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[31]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 11;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(reg(c, s2) + 16u, c.f[1]);  if (t) { goto L_0026D710; } }
    c.r[v0].d[0] = ld8(reg(c, s4) + menu_seleccion_modo_anillo::emitir_particulas);
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[a1].d[0] = c.r[s1].d[0];
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        li(c, a2, reg(c, gp) - 30932u);
        st32(reg(c, s2) + 16u, c.f[0]);
        li(c, v0, ld32(reg(c, s4) + menu_seleccion_modo_anillo::sprites_particulas));
        c.budget -= 7;
        li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x0026D514u);
        li(c, v0, ld32(reg(c, s4) + menu_seleccion_modo_anillo::sprites_particulas));
        c.r[a1].d[0] = c.r[s0].d[0];
        li(c, a2, reg(c, gp) - 30928u);
        c.budget -= 5;
        li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x0026D528u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull;  if (t) { goto L_0026D690; } }
    }
    c.budget -= 2;
    CALL(fn::random_next_mt19937_001AF5B0, 0x0026D2A0u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[1] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
        c.budget -= 7;
    }
    c.r[v0].sd[0] = sx(0x4F800000u);
    li(c, a0, sp0 + 272u);
    c.f[0] = reg(c, v0);
    li(c, a1, sp0 + 352u);
    c.f[12] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 9;
    CALL(fn::vec4_scale_00323B10, 0x0026D2F4u);
    ld128(align16(sp0 + 272u), c.r[v1]);
    c.r[a0].sd[0] = sx(f32(1.0f));
    li(c, v0, sp0 + 348u);
    st32(sp0 + 336u, 0u);
    st32(reg(c, v0), reg(c, a0));
    c.f[5] = ld32(reg(c, s4) + menu_seleccion_modo_anillo::posicion_actual_z);
    st32(reg(c, s6), 0u);
    c.f[3] = ld32(reg(c, s4) + menu_seleccion_modo_anillo::posicion_actual_y);
    st32(reg(c, s7), 0u);
    c.f[1] = ld32(reg(c, s4) + menu_seleccion_modo_anillo::posicion_actual);
    c.r[v0].sd[0] = i8(ld8(reg(c, gp) - 28992u));
    c.f[6] = reg(c, a0);
    st128(align16(sp0 + 336u), c.r[v1]);
    c.f[4] = ld32(reg(c, s7));
    c.f[0] = ld32(sp0 + 336u);
    c.f[2] = ld32(reg(c, s6));
    c.f[28] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    c.f[29] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.budget -= 20;
    { const bool t = c.r[v0].d[0] == 0ull; c.f[30] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        if (t) {
            c.r[v0].sd[0] = sx(0x00470000u);
            st32(reg(c, v0) - 4460u, c.f[6]);
            c.r[a0].sd[0] = sx(f32(5.0f));
            c.r[v1].sd[0] = sx(0x00470000u);
            c.r[v0].sd[0] = sx(0x00470000u);
            st32(reg(c, v1) - 4464u, reg(c, a0));
            c.r[v1].sd[0] = sx(f32(10.0f));
            st32(reg(c, v0) - 4456u, reg(c, v1));
            c.r[v0].sd[0] = sx(0x00470000u);
            st32(reg(c, v0) - 4452u, c.f[6]);
            li(c, v0, 1u);
            c.budget -= 13;
            st8(reg(c, gp) - 28992u, u8(reg(c, v0)));
            YIELD_AT(0x0026D348u);
        } else {
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    CALL(fn::random_next_mt19937_001AF5B0, 0x0026D350u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[1] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
        c.budget -= 7;
    }
    c.r[v1].sd[0] = sx(0x4F800000u);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[0] = reg(c, v1);
    c.f[21] = ld32(reg(c, v0) - 4456u);
    c.f[27] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 9;
    CALL(fn::random_next_mt19937_001AF5B0, 0x0026D3A4u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[1] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
        c.budget -= 7;
    }
    c.r[v1].sd[0] = sx(0x4F800000u);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[0] = reg(c, v1);
    c.f[20] = ld32(reg(c, v0) - 4460u);
    c.f[26] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 9;
    CALL(fn::random_next_mt19937_001AF5B0, 0x0026D3F8u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[6] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[6] = fp::cvt_s_w(c.f[0]);
        c.f[6] = fp::ee::add(c.fcr31, c.f[6], c.f[6]);
        c.budget -= 7;
    }
    c.r[t1].sd[0] = sx(0x4F800000u);
    c.r[v1].sd[0] = sx(0x00470000u);
    c.f[5] = reg(c, t1);
    c.r[t0].sd[0] = sx(f32(2.0f));
    c.r[a3].sd[0] = sx(f32(1.0f));
    c.r[v0].sd[0] = sx(0x3B830000u);
    c.f[5] = fp::ee::div(c.fcr31, c.f[6], c.f[5]);
    c.r[a0].d[0] = c.r[v0].d[0] | 4719ull;  // = 0.004f
    li(c, v0, sp0 + 268u);
    c.r[a1].d[0] = c.r[s1].d[0];
    st32(reg(c, v0), reg(c, a3));
    li(c, a2, reg(c, gp) - 30940u);
    li(c, v0, sp0 + 260u);
    c.f[0] = ld32(reg(c, v1) - 4464u);
    c.f[4] = reg(c, t0);
    c.f[2] = fp::ee::mul(c.fcr31, c.f[26], c.f[20]);
    c.f[5] = fp::ee::mul(c.fcr31, c.f[5], c.f[0]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[4]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[5], c.f[0]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[30], c.f[0]);
    st32(sp0 + 256u, c.f[0]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[20], c.f[4]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]);
    c.f[3] = reg(c, a3);
    c.f[2] = fp::ee::mul(c.fcr31, c.f[27], c.f[21]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[3]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[29], c.f[0]);
    st32(reg(c, v0), c.f[0]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[21], c.f[4]);
    li(c, v0, sp0 + 264u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[28], c.f[0]);
    st32(reg(c, v0), c.f[0]);
    ld128(align16(sp0 + 256u), c.r[v0]);
    c.f[1] = reg(c, a0);
    st128(align16(reg(c, s2)), c.r[v0]);
    c.f[0] = ld32(reg(c, s2) + 16u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[3]);
    st32(reg(c, s2) + 16u, c.f[0]);
    c.f[0] = ld32(sp0 + 352u);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, s2) + 28u, c.f[0]);
    li(c, v0, ld32(reg(c, s4) + menu_seleccion_modo_anillo::sprites_particulas));
    c.budget -= 45;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x0026D4DCu);
    li(c, v0, ld32(reg(c, s4) + menu_seleccion_modo_anillo::sprites_particulas));
    c.r[a1].d[0] = c.r[s0].d[0];
    li(c, a2, reg(c, gp) - 30936u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x0026D4F0u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { goto L_0026D710; } }
L_0026D570:;
    c.r[v0].sd[0] = sx(f32(2.0f));
    c.f[1] = reg(c, v0);
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.f[2] = reg(c, v1);
    c.r[v0].sd[0] = sx(f32(0.5f));
    c.f[0] = reg(c, v0);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[4], c.f[0]);
    c.r[v0].sd[0] = sx(0x3F4C0000u);
    c.r[a0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.8f
    c.r[v0].sd[0] = sx(0x3E4C0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.2f
    c.f[4] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    c.f[1] = 0u;
    c.f[3] = reg(c, a0);
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[4]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[5] = fp::ee::mul(c.fcr31, c.f[5], c.f[0]);
    c.budget -= 22;
L_0026D5C8:;
    c.r[v0].sd[0] = sx(f32(0.0078125f));
    c.f[1] = reg(c, v0);
    c.f[1] = fp::ee::div(c.fcr31, c.f[5], c.f[1]);
    c.r[v0].sd[0] = sx(0x4F000000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 11;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[1]);
        li(c, v1, c.f[0]);
        c.budget -= 4;
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.r[v0].sd[0] = sx(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        c.budget -= 7;
    }
    li(c, v0, sp0 + 431u);
    c.r[s2].d[0] = c.r[v1].d[0] & 255ull;
    st8(reg(c, v0), u8(reg(c, v1)));
    c.r[a1].d[0] = c.r[s1].d[0];
    li(c, v1, 255u);
    li(c, v0, sp0 + 429u);
    st8(reg(c, v0), u8(reg(c, v1)));
    li(c, a2, sp0 + 428u);
    li(c, v0, sp0 + 430u);
    st8(sp0 + 428u, u8(reg(c, v1)));
    st8(reg(c, v0), u8(reg(c, v1)));
    li(c, v0, ld32(reg(c, s4) + menu_seleccion_modo_anillo::sprites_particulas));
    c.budget -= 14;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_write_word_swapping_bank_0032F580, 0x0026D658u);
    li(c, v0, sp0 + 427u);
    li(c, v1, 255u);
    st8(reg(c, v0), u8(reg(c, s2)));
    c.r[a1].d[0] = c.r[s0].d[0];
    li(c, v0, sp0 + 425u);
    st8(sp0 + 424u, u8(reg(c, v1)));
    st8(reg(c, v0), u8(reg(c, v1)));
    li(c, a2, sp0 + 424u);
    li(c, v0, sp0 + 426u);
    st8(reg(c, v0), u8(reg(c, v1)));
    li(c, v0, ld32(reg(c, s4) + menu_seleccion_modo_anillo::sprites_particulas));
    c.budget -= 13;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_write_word_swapping_bank_0032F580, 0x0026D68Cu);
    c.budget -= 1;
L_0026D690:;
    c.r[v1].sd[0] = i16(ld16(reg(c, s4) + menu_seleccion_modo_anillo::cantidad_particulas));
    li(c, s3, reg(c, s3) + 1u);
    li(c, s5, reg(c, s5) + 32u);
    li(c, s1, reg(c, s1) + 2u);
    c.r[v1].d[0] = c.r[s3].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 7;
    { const bool t = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 2u);  if (t) { YIELD_AT(0x0026D12Cu); goto L_0026D12C; } }
    c.budget -= 1;
L_0026D6B0:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { goto L_0026D858; } }
L_0026D6B8:;
    li(c, v0, 2u);
    c.budget -= 1;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st16(reg(c, s2) + 24u, u16(reg(c, v0)));  if (t) { YIELD_AT(0x0026D240u); goto L_0026D240; } }
L_0026D710:;
    li(c, a0, sp0 + 408u);
    c.f[0] = ld32(reg(c, s2) + 4u);
    c.r[a1].d[0] = c.r[s2].d[0];
    c.f[0] = fp::ee::add(c.fcr31, c.f[23], c.f[0]);
    c.budget -= 6;
    st32(reg(c, s2) + 4u, c.f[0]); CALL(fn::copy_three_words_from_source_001E0AA0, 0x0026D728u);
    li(c, v0, ld32(reg(c, s4) + menu_seleccion_modo_anillo::sprites_particulas));
    c.r[a1].d[0] = c.r[s1].d[0];
    li(c, a2, sp0 + 408u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_write_vec3_swapping_bank_0032F6A0, 0x0026D73Cu);
    c.r[v1].sd[0] = sx(f32(1.0f));
    li(c, v0, sp0 + 332u);
    st32(reg(c, v0), reg(c, v1));
    li(c, a0, sp0 + 392u);
    c.r[v0].sd[0] = sx(f32(30.0f));
    st32(sp0 + 320u, 0u);
    c.f[0] = reg(c, v0);
    st32(reg(c, s8), 0u);
    li(c, a1, sp0 + 320u);
    li(c, v0, sp0 + 328u);
    st32(reg(c, v0), 0u);
    ld128(align16(reg(c, s2)), c.r[v0]);
    st128(align16(sp0 + 320u), c.r[v0]);
    li(c, v0, sp0 + 328u);
    c.f[1] = ld32(reg(c, v0));
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 18;
    st32(reg(c, s8), c.f[0]); CALL(fn::copy_three_words_from_source_001E0AA0, 0x0026D784u);
    li(c, v0, ld32(reg(c, s4) + menu_seleccion_modo_anillo::sprites_particulas));
    c.r[a1].d[0] = c.r[s0].d[0];
    li(c, a2, sp0 + 392u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_write_vec3_swapping_bank_0032F6A0, 0x0026D798u);
    c.f[0] = ld32(sp0 + 220u);
    li(c, v0, sp0 + 248u);
    c.r[a0].sd[0] = sx(0x3F3E0000u);
    c.r[v1].sd[0] = sx(f32(0.0078125f));
    st32(sp0 + 240u, c.f[22]);
    c.r[a1].d[0] = c.r[s1].d[0];
    li(c, a2, sp0 + 304u);
    st32(reg(c, v0), c.f[0]);
    li(c, v0, sp0 + 244u);
    st32(reg(c, v0), reg(c, a0));
    li(c, v0, sp0 + 252u);
    st32(reg(c, v0), reg(c, v1));
    ld128(align16(sp0 + 240u), c.r[v0]);
    st128(align16(sp0 + 304u), c.r[v0]);
    li(c, v0, ld32(reg(c, s4) + menu_seleccion_modo_anillo::sprites_particulas));
    c.budget -= 17;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::object_toggle_bit_and_copy_vec4_0032F300, 0x0026D7DCu);
    c.f[0] = ld32(sp0 + 216u);
    li(c, v0, sp0 + 232u);
    c.r[a0].sd[0] = sx(0x3F3E0000u);
    c.r[v1].sd[0] = sx(f32(0.0078125f));
    c.r[a1].d[0] = c.r[s0].d[0];
    li(c, a2, sp0 + 288u);
    st32(sp0 + 224u, c.f[0]);
    c.f[0] = ld32(sp0 + 212u);
    st32(reg(c, v0), c.f[0]);
    li(c, v0, sp0 + 228u);
    st32(reg(c, v0), reg(c, a0));
    li(c, v0, sp0 + 236u);
    st32(reg(c, v0), reg(c, v1));
    ld128(align16(sp0 + 224u), c.r[v0]);
    st128(align16(sp0 + 288u), c.r[v0]);
    li(c, v0, ld32(reg(c, s4) + menu_seleccion_modo_anillo::sprites_particulas));
    c.budget -= 18;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::object_toggle_bit_and_copy_vec4_0032F300, 0x0026D824u);
    c.f[2] = ld32(reg(c, s2) + 16u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[4] = ld32(reg(c, s2) + 20u);
    c.f[1] = reg(c, v0);
    c.r[v0].sd[0] = sx(f32(0.5f));
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[4]) < fp::key(c.f[0]));
    c.budget -= 10;
    { const bool t = !(c.fcr31 & kFpuCondition); c.f[5] = fp::ee::sub(c.fcr31, c.f[1], c.f[2]);  if (t) { YIELD_AT(0x0026D570u); goto L_0026D570; } }
    c.budget -= 2;
    YIELD_AT(0x0026D530u);
    c.r[v1].sd[0] = sx(f32(2.0f));
    c.f[0] = reg(c, v1);
    c.r[v0].sd[0] = sx(0x3F4C0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.8f
    c.f[2] = fp::ee::mul(c.fcr31, c.f[0], c.f[4]);
    c.f[3] = reg(c, v0);
    c.f[0] = 0u;
    c.r[v0].sd[0] = sx(0x3E4C0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.2f
    c.f[1] = reg(c, v0);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[2]);
    c.budget -= 15;
    { const bool t = 0ull == 0ull; c.f[5] = fp::ee::mul(c.fcr31, c.f[5], c.f[0]);  if (t) { goto L_0026D5C8; } }
L_0026D858:;
    c.r[ra].d[0] = ld64(sp0 + 192u);
    ld128(align16(sp0 + 176u), c.r[s8]);
    c.f[31] = ld32(sp0 + 44u);
    ld128(align16(sp0 + 160u), c.r[s7]);
    c.f[30] = ld32(sp0 + 40u);
    ld128(align16(sp0 + 144u), c.r[s6]);
    c.f[29] = ld32(sp0 + 36u);
    ld128(align16(sp0 + 128u), c.r[s5]);
    c.f[28] = ld32(sp0 + 32u);
    ld128(align16(sp0 + 112u), c.r[s4]);
    c.f[27] = ld32(sp0 + 28u);
    ld128(align16(sp0 + 96u), c.r[s3]);
    c.f[26] = ld32(sp0 + 24u);
    ld128(align16(sp0 + 80u), c.r[s2]);
    c.f[25] = ld32(sp0 + 20u);
    ld128(align16(sp0 + 64u), c.r[s1]);
    c.f[24] = ld32(sp0 + 16u);
    ld128(align16(sp0 + 48u), c.r[s0]);
    c.f[23] = ld32(sp0 + 12u);
    c.f[22] = ld32(sp0 + 8u);
    c.f[21] = ld32(sp0 + 4u);
    c.f[20] = ld32(sp0);
    c.budget -= 24;
    RETURN_FRAME(432);
}

// FUN_0026DCA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 11D2A0, 1500E0, 1523F0, 152900, 152DE0, 1CF790, 1CFC70, 1D8D30, 26CAB0, 26D8C0; 28 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_models_construct_with_motions_0026DCA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 208u); sp0 = reg(c, sp);
    li(c, v0, 1u);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    st32(reg(c, a0), reg(c, a1));
    st32(reg(c, a0) + 180u, reg(c, a2));
    st32(reg(c, a0) + 184u, reg(c, t0));
    st16(reg(c, a0) + 188u, u16(reg(c, t1)));
    li(c, v1, ld32(reg(c, a0)));
    li(c, v1, ld32(reg(c, v1) + 24u));
    st32(reg(c, a0) + 172u, reg(c, v1));
    li(c, v1, ld32(reg(c, a0)));
    li(c, v1, ld32(reg(c, v1) + 12u));
    st32(reg(c, a0) + 176u, reg(c, v1));
    st16(reg(c, a0) + 240u, u16(reg(c, a3)));
    li(c, a0, ld32(reg(c, a0)));
    c.r[v1].d[0] = ld16(reg(c, a0) + 32u);
    c.budget -= 28;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, v0, 3u);
        c.budget -= 3;
        st32(reg(c, s1) + menu_seleccion_modo_anillo::indice_seleccionado, reg(c, v0));
        YIELD_AT(0x0026DD24u);
    } else {
        c.r[v0].d[0] = ld16(reg(c, a0) + 34u);
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            st32(reg(c, s1) + menu_seleccion_modo_anillo::indice_seleccionado, 0u);
            YIELD_AT(0x0026DD24u);
        } else {
            li(c, v0, reg(c, v0) - 1u);
            st32(reg(c, s1) + menu_seleccion_modo_anillo::indice_seleccionado, reg(c, v0));
            c.budget -= 2;
        }
    }
    li(c, v0, ld32(reg(c, s1)));
    li(c, s0, ld32(reg(c, v0)));
    c.budget -= 4;
    li(c, a0, 64u); CALL(fn::operator_new_00100590, 0x0026DD34u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::construct_00152DE0, 0x0026DD44u);
        }
    }
    st32(reg(c, s1) + menu_seleccion_modo_anillo::datos_movimiento, reg(c, s2));
    li(c, v1, ld32(reg(c, s0) + 20u));
    li(c, v0, ld32(reg(c, s0) + 24u));
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::datos_movimiento));
    li(c, v1, ld32(reg(c, v1) + 56u));
    c.budget -= 7;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::motion_data_build_arrays_from_source_00152900, 0x0026DD60u);
    c.budget -= 2;
    li(c, a0, 960u); CALL(fn::operator_new_00100590, 0x0026DD68u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (!t) {
            c.r[a0].d[0] = c.r[s2].d[0];
            c.budget -= 3;
            li(c, a1, 1u); CALL(fn::model_full_construct_with_motion_slot_001500E0, 0x0026DD7Cu);
        }
    }
    st32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_desbloqueado, reg(c, s2));
    c.r[a1].sd[0] = sx(0x00470000u);
    li(c, a3, ld32(reg(c, s1) + menu_seleccion_modo_anillo::indice_propio));
    li(c, a1, reg(c, a1) - 4512u);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_desbloqueado));
    li(c, a2, 1u);
    li(c, v1, ld32(reg(c, s0) + 20u));
    li(c, v0, ld32(reg(c, s0) + 24u));
    li(c, a3, reg(c, a3) << 1);
    li(c, a1, reg(c, a1) + reg(c, a3));
    li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
    c.r[a1].sd[0] = i16(ld16(reg(c, a1)));
    li(c, t9, ld32(reg(c, t9) + 116u));
    li(c, a1, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, ld32(reg(c, v1)));
    c.budget -= 18;
    li(c, a1, reg(c, v0) + reg(c, v1)); VCALL(0x0026DDC4u);
    c.r[a1].sd[0] = i16(ld16(reg(c, s1) + 188u));
    c.r[v1].sd[0] = sx(0x00470000u);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_desbloqueado));
    li(c, v1, reg(c, v1) - 4496u);
    li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
    li(c, a1, reg(c, a1) << 1);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
    c.r[v1].sd[0] = i16(ld16(reg(c, v1)));
    li(c, t9, ld32(reg(c, t9) + 32u));
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, a1, ld32(reg(c, v0)));
    c.budget -= 15;
    c.r[a2].d[0] = 0ull; VCALL(0x0026DE00u);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_desbloqueado));
    li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
    li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
    li(c, a1, ld32(reg(c, v0) + 8u));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 7;
    li(c, a2, 1u); VCALL(0x0026DE1Cu);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_desbloqueado));
    li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
    li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
    li(c, a1, ld32(reg(c, v0) + 4u));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 7;
    li(c, a2, 2u); VCALL(0x0026DE38u);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_desbloqueado));
    li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
    li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
    li(c, a1, ld32(reg(c, v0)));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 7;
    li(c, a2, 3u); VCALL(0x0026DE54u);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_desbloqueado));
    li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
    li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 6;
    li(c, a1, ld32(reg(c, v0) + 52u)); VCALL(0x0026DE6Cu);
    li(c, a1, ld32(reg(c, gp) - gp_::puntero_recurso_modelos_seleccion));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_desbloqueado)); CALL(fn::call_001d8d30_00321c40_001D8D30, 0x0026DE78u);
    li(c, a1, ld32(reg(c, gp) - gp_::puntero_recursos_seleccion_modo));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_desbloqueado)); CALL(fn::call_001d8d30_00321c40_001D8D30, 0x0026DE84u);
    li(c, s2, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_desbloqueado));
    c.r[v0].sd[0] = sx(0x477F0000u);
    li(c, a1, ld32(reg(c, s1) + menu_seleccion_modo_anillo::datos_movimiento));
    c.r[v0].d[0] = c.r[v0].d[0] | 65280ull;  // = 65535.0f
    c.f[12] = reg(c, v0);
    c.r[a2].d[0] = 0ull;
    c.budget -= 8;
    li(c, a0, reg(c, s2) + modelo_con_movimiento::control_movimiento); CALL(fn::motion_play_with_crossfade_001523F0, 0x0026DEA4u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 176u, 0u);
    st32(sp0 + 188u, reg(c, v0));
    st32(sp0 + 180u, 0u);
    st32(sp0 + 184u, 0u);
    ld128(align16(sp0 + 176u), c.r[v0]);
    st128(align16(reg(c, s2) + 848u), c.r[v0]);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_desbloqueado));
    li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 48u));
    c.budget -= 12;
    li(c, a1, 128u); VCALL(0x0026DED4u);
    c.budget -= 2;
    li(c, a0, 960u); CALL(fn::operator_new_00100590, 0x0026DEDCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (!t) {
            c.r[a0].d[0] = c.r[s2].d[0];
            c.budget -= 3;
            li(c, a1, 1u); CALL(fn::model_full_construct_with_motion_slot_001500E0, 0x0026DEF0u);
        }
    }
    st32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_bloqueado, reg(c, s2));
    li(c, a2, 1u);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_bloqueado));
    li(c, v1, ld32(reg(c, s0) + 20u));
    li(c, v0, ld32(reg(c, s0) + 24u));
    li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
    li(c, v1, ld32(reg(c, v1) + 60u));
    li(c, t9, ld32(reg(c, t9) + 116u));
    c.budget -= 10;
    li(c, a1, reg(c, v0) + reg(c, v1)); VCALL(0x0026DF18u);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v1].sd[0] = i16(ld16(reg(c, v0) - 4480u));
    li(c, v0, 0u - 1u);
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; c.r[s3].d[0] = 0ull;
        if (!t) {
            c.r[s2].sd[0] = sx(0x00470000u);
            li(c, s2, reg(c, s2) - 4480u);
            c.budget -= 2;
            { bool again;
            do {
                li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_bloqueado));
                c.r[v1].sd[0] = i16(ld16(reg(c, s2)));
                li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
                li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
                li(c, v1, reg(c, v1) << 2);
                li(c, v0, reg(c, v0) + reg(c, v1));
                li(c, a1, ld32(reg(c, v0)));
                li(c, t9, ld32(reg(c, t9) + 32u));
                c.budget -= 10;
                c.r[a2].d[0] = c.r[s3].d[0] & 65535ull; VCALL(0x0026DF5Cu);
                li(c, s2, reg(c, s2) + 2u);
                li(c, v0, 0u - 1u);
                c.r[v1].sd[0] = i16(ld16(reg(c, s2)));
                c.budget -= 5;
                again = c.r[v1].d[0] != c.r[v0].d[0]; li(c, s3, reg(c, s3) + 1u);
                if (again) { YIELD_AT(0x0026DF34u); }
            } while (again); }
            c.budget -= 2;
            li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_bloqueado));
        } else {
            li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_bloqueado));
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    li(c, a1, ld32(reg(c, gp) - gp_::puntero_recurso_modelos_seleccion)); CALL(fn::call_001d8d30_00321c40_001D8D30, 0x0026DF98u);
    li(c, a1, ld32(reg(c, gp) - gp_::puntero_recursos_seleccion_modo));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_bloqueado)); CALL(fn::call_001d8d30_00321c40_001D8D30, 0x0026DFA4u);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_bloqueado));
    li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 48u));
    c.budget -= 5;
    li(c, a1, 128u); VCALL(0x0026DFB8u);
    c.r[s6].sd[0] = sx(0x00470000u);
    c.r[s7].sd[0] = sx(0x00470000u);
    c.r[s3].sd[0] = sx(0x00470000u);
    c.r[s5].d[0] = 0ull;
    c.r[s4].d[0] = c.r[s1].d[0];
    li(c, s6, reg(c, s6) - 4576u);
    li(c, s7, reg(c, s7) - 4608u);
    li(c, s3, reg(c, s3) - 4544u);
    li(c, s8, sp0 + 164u);
    c.budget -= 9;
L_0026DFDC:;
    c.budget -= 2;
    li(c, a0, 64u); CALL(fn::operator_new_00100590, 0x0026DFE4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::construct_00152DE0, 0x0026DFF4u);
            c.budget -= 1;
        }
    }
    st32(reg(c, s4) + 68u, reg(c, s2));
    c.r[a1].sd[0] = i16(ld16(reg(c, s6)));
    li(c, v1, ld32(reg(c, s0) + 20u));
    li(c, v0, ld32(reg(c, s0) + 24u));
    li(c, a0, ld32(reg(c, s4) + 68u));
    li(c, a1, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, ld32(reg(c, v1)));
    c.budget -= 10;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::motion_data_build_arrays_from_source_00152900, 0x0026E020u);
    c.budget -= 2;
    li(c, a0, 960u); CALL(fn::operator_new_00100590, 0x0026E028u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (!t) {
            c.r[a0].d[0] = c.r[s2].d[0];
            c.budget -= 3;
            li(c, a1, 1u); CALL(fn::model_full_construct_with_motion_slot_001500E0, 0x0026E03Cu);
            c.budget -= 1;
        }
    }
    st32(reg(c, s4) + 16u, reg(c, s2));
    li(c, a0, ld32(reg(c, s4) + 16u));
    li(c, a2, 1u);
    c.r[a1].sd[0] = i16(ld16(reg(c, s7)));
    li(c, v1, ld32(reg(c, s0) + 20u));
    li(c, v0, ld32(reg(c, s0) + 24u));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, a1, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, ld32(reg(c, v1)));
    li(c, t9, ld32(reg(c, t9) + 116u));
    c.budget -= 13;
    li(c, a1, reg(c, v0) + reg(c, v1)); VCALL(0x0026E074u);
    li(c, a1, ld32(reg(c, gp) - gp_::puntero_recurso_modelos_seleccion));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s4) + 16u)); CALL(fn::call_001d8d30_00321c40_001D8D30, 0x0026E080u);
    li(c, a1, ld32(reg(c, gp) - gp_::puntero_recursos_seleccion_modo));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s4) + 16u)); CALL(fn::call_001d8d30_00321c40_001D8D30, 0x0026E08Cu);
    li(c, s2, ld32(reg(c, s4) + 16u));
    c.r[v0].sd[0] = sx(0x477F0000u);
    li(c, a1, ld32(reg(c, s4) + 68u));
    c.r[v0].d[0] = c.r[v0].d[0] | 65280ull;  // = 65535.0f
    c.f[12] = reg(c, v0);
    c.r[a2].d[0] = 0ull;
    c.budget -= 8;
    li(c, a0, reg(c, s2) + 704u); CALL(fn::motion_play_with_crossfade_001523F0, 0x0026E0ACu);
    c.r[v1].sd[0] = sx(f32(1.0f));
    li(c, v0, sp0 + 172u);
    st32(reg(c, v0), reg(c, v1));
    li(c, v0, sp0 + 168u);
    st32(sp0 + 160u, 0u);
    st32(reg(c, s8), 0u);
    st32(reg(c, v0), 0u);
    ld128(align16(sp0 + 160u), c.r[v0]);
    st128(align16(reg(c, s2) + 848u), c.r[v0]);
    li(c, a0, ld32(reg(c, s4) + 16u));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 48u));
    c.budget -= 14;
    li(c, a1, 128u); VCALL(0x0026E0E4u);
    li(c, v0, ld32(reg(c, s4) + 16u));
    li(c, v1, 1u);
    li(c, v0, ld32(reg(c, v0) + 256u));
    st32(reg(c, v0) + 4u, reg(c, v1));
    li(c, a0, ld32(reg(c, s4) + 16u));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 52u));
    c.budget -= 9;
    c.r[a1].d[0] = 0ull; VCALL(0x0026E108u);
    c.r[v1].sd[0] = i16(ld16(reg(c, s3)));
    li(c, v0, 0u - 1u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0026E32C; } }
L_0026E118:;
    li(c, s5, reg(c, s5) + 1u);
    c.r[v0].d[0] = c.r[s5].sd[0] < 13ll ? 1ull : 0ull;
    li(c, s4, reg(c, s4) + 4u);
    li(c, s6, reg(c, s6) + 2u);
    li(c, s7, reg(c, s7) + 2u);
    c.budget -= 7;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s3, reg(c, s3) + 2u);  if (t) { YIELD_AT(0x0026DFDCu); goto L_0026DFDC; } }
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_ranura_8));
    li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, a1, ld32(reg(c, v0) + 48u));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull; VCALL(0x0026E150u);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_ranura_9));
    li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, a1, ld32(reg(c, v0) + 48u));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull; VCALL(0x0026E16Cu);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_ranura_10));
    li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, a1, ld32(reg(c, v0) + 48u));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull; VCALL(0x0026E188u);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_ranura_0));
    li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, a1, ld32(reg(c, v0) + 32u));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull; VCALL(0x0026E1A4u);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_ranura_1));
    li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, a1, ld32(reg(c, v0) + 32u));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull; VCALL(0x0026E1C0u);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_ranura_2));
    li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, a1, ld32(reg(c, v0) + 32u));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull; VCALL(0x0026E1DCu);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_ranura_3));
    li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, a1, ld32(reg(c, v0) + 32u));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull; VCALL(0x0026E1F8u);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_ranura_4));
    li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, a1, ld32(reg(c, v0) + 32u));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull; VCALL(0x0026E214u);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_ranura_5));
    li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, a1, ld32(reg(c, v0) + 32u));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull; VCALL(0x0026E230u);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_ranura_6));
    li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, a1, ld32(reg(c, v0) + 36u));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull; VCALL(0x0026E24Cu);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_ranura_7));
    li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, a1, ld32(reg(c, v0) + 40u));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull; VCALL(0x0026E268u);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_ranura_11));
    li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, a1, ld32(reg(c, v0) + 44u));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull; VCALL(0x0026E284u);
    li(c, a0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_ranura_12));
    li(c, v0, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_movimientos));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, a1, ld32(reg(c, v0) + 44u));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull; VCALL(0x0026E2A0u);
    st8(reg(c, s1) + menu_seleccion_modo_anillo::animar_modelos, u8(0u));
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(reg(c, s1) + menu_seleccion_modo_anillo::paso, 0u);
    c.r[a0].d[0] = c.r[s1].d[0];
    c.budget -= 6;
    st32(reg(c, s1) + menu_seleccion_modo_anillo::angulo_nodos, reg(c, v0)); CALL(fn::menu_mode_ring_update_node_rotations_0026CAB0, 0x0026E2B8u);
    li(c, v1, ld32(reg(c, s1) + menu_seleccion_modo_anillo::modelo_desbloqueado));
    li(c, v0, 128u);
    c.r[a0].d[0] = c.r[s1].d[0];
    ld128(align16(reg(c, v1) + modelo_con_movimiento::posicion_nodo), c.r[v1]);
    st128(align16(reg(c, s1) + menu_seleccion_modo_anillo::posicion_base), c.r[v1]);
    st128(align16(reg(c, s1) + menu_seleccion_modo_anillo::posicion_actual), c.r[v1]);
    c.budget -= 8;
    st16(reg(c, s1) + menu_seleccion_modo_anillo::cantidad_particulas, u16(reg(c, v0))); CALL(fn::menu_construct_object_with_element_arrays_0026D8C0, 0x0026E2D8u);
    c.f[12] = ld32(reg(c, gp) - 30960u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0026E3B0; } }
    c.r[v0].sd[0] = sx(0xC0490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 7;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026E3ECu);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        YIELD_AT(0x0026E314u);
    }
    li(c, t9, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_virtual_animador_2));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s1) + menu_seleccion_modo_anillo::animador_2); VCALL(0x0026E324u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 144u);
    ld128(align16(sp0 + 128u), c.r[s8]);
    ld128(align16(sp0 + 112u), c.r[s7]);
    ld128(align16(sp0 + 96u), c.r[s6]);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 11;
    RETURN_FRAME(208);
L_0026E32C:;
    c.budget -= 2;
    li(c, a0, 48u); CALL(fn::operator_new_00100590, 0x0026E334u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v1].sd[0] = sx(0x004C0000u);
        li(c, v1, reg(c, v1) - 1680u);
        st32(reg(c, v0) + 44u, reg(c, v1));
        st32(reg(c, v0) + 32u, 0u);
        st16(reg(c, v0) + 40u, u16(0u));
        c.budget -= 7;
        st8(reg(c, v0) + 42u, u8(0u));
        YIELD_AT(0x0026E340u);
    } else {
        c.budget -= 1;
    }
    st32(reg(c, s4) + 120u, reg(c, v0));
    li(c, a0, ld32(reg(c, s4) + 120u));
    li(c, t9, ld32(reg(c, a0) + 44u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 6;
    VCALL(0x0026E358u);
    c.r[a1].sd[0] = i16(ld16(reg(c, s3)));
    li(c, v1, ld32(reg(c, s0) + 20u));
    li(c, v0, ld32(reg(c, s0) + 24u));
    li(c, a0, ld32(reg(c, s4) + 120u));
    li(c, a1, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, ld32(reg(c, v1)));
    c.budget -= 9;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::motion_bind_data_and_index_tracks_001CFC70, 0x0026E37Cu);
    li(c, a1, ld32(reg(c, s4) + 16u));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s4) + 120u)); CALL(fn::apply_channel_001CF790, 0x0026E388u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x0026E118u); goto L_0026E118; } }
L_0026E3B0:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026E3C4u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
    YIELD_AT(0x0026E314u);
    li(c, t9, ld32(reg(c, s1) + menu_seleccion_modo_anillo::tabla_virtual_animador_2));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s1) + menu_seleccion_modo_anillo::animador_2); VCALL(0x0026E324u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 144u);
    ld128(align16(sp0 + 128u), c.r[s8]);
    ld128(align16(sp0 + 112u), c.r[s7]);
    ld128(align16(sp0 + 96u), c.r[s6]);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 11;
    RETURN_FRAME(208);
}

// FUN_0026E6D0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1063A0, 11D2A0, 135C90, 13B120, 13B180, 13B1E0, 1588C0, 1597F0, 159920, 17BD90, 198E10, 198E70, 223580, 26EE90, 3189D0, 3229D0, 322CE0; 10 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_camera_rig_update_from_pad_0026E6D0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
L_0026E6D0:;
    for (;;) {
        li(c, sp, reg(c, sp) - 1088u); sp0 = reg(c, sp);
        st64(sp0 + 32u, c.r[ra].d[0]);
        st128(align16(sp0 + 16u), c.r[s0]);
        st32(sp0, c.f[20]);
        c.r[s0].d[0] = c.r[a0].d[0];
        c.budget -= 7;
        st32(sp0 + 60u, c.f[12]); CALL(fn::get_pads_00135C90, 0x0026E6ECu);
L_0026E6EC:;
        for (;;) {
            c.r[a0].d[0] = c.r[v0].d[0];
            c.budget -= 3;
            li(c, a1, 0u - 1u); CALL(fn::pad_get_pressed_0013B180, 0x0026E6F8u);
L_0026E6F8:;
            for (;;) {
                c.budget -= 2;
                CALL(fn::get_pads_00135C90, 0x0026E700u);
L_0026E700:;
                for (;;) {
                    c.r[a0].d[0] = c.r[v0].d[0];
                    c.budget -= 3;
                    li(c, a1, 0u - 1u); CALL(fn::pad_get_repeated_0013B120, 0x0026E70Cu);
L_0026E70C:;
                    for (;;) {
                        c.budget -= 2;
                        CALL(fn::get_pads_00135C90, 0x0026E714u);
L_0026E714:;
                        for (;;) {
                            c.r[a0].d[0] = c.r[v0].d[0];
                            c.budget -= 3;
                            li(c, a1, 0u - 1u); CALL(fn::pad_get_held_0013B1E0, 0x0026E720u);
L_0026E720:;
                            for (;;) {
                                li(c, v0, ld32(reg(c, s0) + camara_menu_con_control::paso));
                                c.r[at].d[0] = c.r[v0].d[0] < u64(7ll) ? 1ull : 0ull;
                                c.budget -= 4;
                                { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_0026E934; } }
                                c.r[v1].sd[0] = sx(0x00470000u);
                                li(c, v0, reg(c, v0) << 2);
                                li(c, v1, reg(c, v1) - 3904u);
                                li(c, v0, reg(c, v0) + reg(c, v1));
                                li(c, v0, ld32(reg(c, v0)));
                                c.budget -= 7;
                                { const std::uint32_t tt = reg(c, v0); c.pc = tt; switch (tt) { case 0x0026E6D0u: goto L_0026E6D0; case 0x0026E6ECu: goto L_0026E6EC; case 0x0026E6F8u: goto L_0026E6F8; case 0x0026E700u: goto L_0026E700; case 0x0026E70Cu: goto L_0026E70C; case 0x0026E714u: goto L_0026E714; case 0x0026E720u: goto L_0026E720; case 0x0026E74Cu: goto L_0026E74C; case 0x0026E75Cu: goto L_0026E75C; case 0x0026E788u: goto L_0026E788; case 0x0026E79Cu: goto L_0026E79C; case 0x0026E7E8u: goto L_0026E7E8; case 0x0026E7F4u: goto L_0026E7F4; case 0x0026E800u: goto L_0026E800; case 0x0026E80Cu: goto L_0026E80C; case 0x0026E82Cu: goto L_0026E82C; case 0x0026E860u: goto L_0026E860; case 0x0026E880u: goto L_0026E880; case 0x0026E888u: goto L_0026E888; case 0x0026E8F0u: goto L_0026E8F0; case 0x0026E8FCu: goto L_0026E8FC; case 0x0026E908u: goto L_0026E908; case 0x0026E914u: goto L_0026E914; case 0x0026E934u: goto L_0026E934; case 0x0026E964u: goto L_0026E964; case 0x0026E9A0u: goto L_0026E9A0; case 0x0026E9B0u: goto L_0026E9B0; case 0x0026E9B8u: goto L_0026E9B8; case 0x0026E9C8u: goto L_0026E9C8; case 0x0026E9E4u: goto L_0026E9E4; case 0x0026E9ECu: goto L_0026E9EC; case 0x0026E9F8u: goto L_0026E9F8; case 0x0026EA08u: goto L_0026EA08; case 0x0026EA14u: goto L_0026EA14; case 0x0026EA4Cu: goto L_0026EA4C; case 0x0026EA54u: goto L_0026EA54; case 0x0026EA64u: goto L_0026EA64; case 0x0026EA80u: goto L_0026EA80; case 0x0026EA88u: goto L_0026EA88; case 0x0026EA94u: goto L_0026EA94; case 0x0026EAA4u: goto L_0026EAA4; case 0x0026EAB0u: goto L_0026EAB0; case 0x0026EADCu: goto L_0026EADC; case 0x0026EB08u: goto L_0026EB08; case 0x0026EB2Cu: goto L_0026EB2C; case 0x0026EB68u: goto L_0026EB68; case 0x0026EB78u: goto L_0026EB78; case 0x0026EB80u: goto L_0026EB80; case 0x0026EB90u: goto L_0026EB90; case 0x0026EBACu: goto L_0026EBAC; case 0x0026EBB4u: goto L_0026EBB4; case 0x0026EBC0u: goto L_0026EBC0; case 0x0026EBD0u: goto L_0026EBD0; case 0x0026EBDCu: goto L_0026EBDC; case 0x0026EC28u: goto L_0026EC28; case 0x0026EC4Cu: goto L_0026EC4C; case 0x0026EC88u: goto L_0026EC88; case 0x0026EC98u: goto L_0026EC98; case 0x0026ECA0u: goto L_0026ECA0; case 0x0026ECA8u: goto L_0026ECA8; case 0x0026ECB0u: goto L_0026ECB0; case 0x0026ECD8u: goto L_0026ECD8; case 0x0026ECE8u: goto L_0026ECE8; case 0x0026ED04u: goto L_0026ED04; case 0x0026ED0Cu: goto L_0026ED0C; case 0x0026ED18u: goto L_0026ED18; case 0x0026ED28u: goto L_0026ED28; case 0x0026ED34u: goto L_0026ED34; case 0x0026ED80u: goto L_0026ED80; case 0x0026EDA4u: goto L_0026EDA4; case 0x0026EDCCu: goto L_0026EDCC; case 0x0026EDF4u: goto L_0026EDF4; case 0x0026EE1Cu: goto L_0026EE1C; case 0x0026EE44u: goto L_0026EE44; case 0x0026EE6Cu: goto L_0026EE6C; default: break; } return tail(c, tt, depth); }
                                break;
                            }
                            break;
                        }
                        break;
                    }
                    break;
                }
                break;
            }
            break;
        }
        break;
    }
L_0026E74C:;
    li(c, v0, ld32(reg(c, s0) + camara_menu_con_control::camara));
    li(c, a1, sp0 + 60u);
    c.budget -= 4;
    li(c, a0, reg(c, v0) + 784u); CALL(fn::camera_rig_advance_animation_001588C0, 0x0026E75Cu);
L_0026E75C:;
    li(c, v0, ld32(reg(c, s0) + camara_menu_con_control::camara));
    li(c, v1, reg(c, v0) + 784u);
    li(c, v0, ld32(reg(c, v0) + 848u));
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0026ED88; } }
    c.f[1] = ld32(reg(c, v1) + 112u);
    c.f[0] = ld32(reg(c, v0) + 4u);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 5;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0026ED88; } }
    c.r[v0].d[0] = 0ull;
    c.budget -= 1;
L_0026E788:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0026E934; } }
    li(c, v0, 2u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32(reg(c, s0) + camara_menu_con_control::paso, reg(c, v0));  if (t) { goto L_0026E934; } }
L_0026E79C:;
    c.r[a3].sd[0] = sx(f32(1.0f));
    c.r[v0].sd[0] = sx(0x00470000u);
    st32(sp0 + 800u, 0u);
    c.f[12] = ld32(reg(c, v0) - 4232u);
    st32(sp0 + 804u, 0u);
    c.r[a0].d[0] = c.r[s0].d[0];
    st32(sp0 + 808u, 0u);
    li(c, a1, sp0 + 816u);
    st32(sp0 + 812u, reg(c, a3));
    li(c, a2, sp0 + 800u);
    ld128(align16(reg(c, s0) + camara_menu_con_control::objetivo_camara_base), c.r[v1]);
    st128(align16(sp0 + 800u), c.r[v1]);
    st32(sp0 + 828u, reg(c, a3));
    st32(sp0 + 816u, 0u);
    st32(sp0 + 820u, 0u);
    st32(sp0 + 824u, 0u);
    ld128(align16(reg(c, s0) + camara_menu_con_control::posicion_camara_base), c.r[v0]);
    c.budget -= 19;
    st128(align16(sp0 + 816u), c.r[v0]); CALL(fn::menu_two_points_move_animate_colors_0026EE90, 0x0026E7E8u);
L_0026E7E8:;
    li(c, v0, 3u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32(reg(c, s0) + camara_menu_con_control::paso, reg(c, v0));  if (t) { goto L_0026E934; } }
L_0026E7F4:;
    c.f[12] = ld32(sp0 + 60u);
    c.budget -= 3;
    li(c, a0, reg(c, s0) + camara_menu_con_control::animacion_posicion_camara); CALL(fn::vector3_tween_update_00223580, 0x0026E800u);
L_0026E800:;
    c.f[12] = ld32(sp0 + 60u);
    c.budget -= 3;
    li(c, a0, reg(c, s0) + camara_menu_con_control::animacion_objetivo_camara); CALL(fn::vector3_tween_update_00223580, 0x0026E80Cu);
L_0026E80C:;
    li(c, v1, ld32(reg(c, s0) + camara_menu_con_control::camara));
    ld128(align16(reg(c, s0) + camara_menu_con_control::posicion_camara_animada), c.r[v0]);
    li(c, a0, reg(c, v1) + 784u);
    st128(align16(reg(c, v1) + 800u), c.r[v0]);
    ld128(align16(reg(c, s0) + camara_menu_con_control::objetivo_camara_animado), c.r[v0]);
    st128(align16(reg(c, v1) + 816u), c.r[v0]);
    c.budget -= 8;
    st32(reg(c, v1) + 832u, 0u); CALL(fn::camera_rig_look_at_001597F0, 0x0026E82Cu);
L_0026E82C:;
    c.r[v0].d[0] = ld8(reg(c, s0) + camara_menu_con_control::animacion_posicion_camara);
    c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0026E934; } }
    c.r[v0].d[0] = ld8(reg(c, s0) + camara_menu_con_control::animacion_objetivo_camara);
    c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0026E934; } }
    li(c, v0, 4u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32(reg(c, s0) + camara_menu_con_control::paso, reg(c, v0));  if (t) { goto L_0026E934; } }
L_0026E860:;
    li(c, v1, ld32(reg(c, s0) + camara_menu_con_control::camara));
    ld128(align16(reg(c, s0) + camara_menu_con_control::posicion_camara_base), c.r[v0]);
    li(c, a0, reg(c, v1) + 784u);
    st128(align16(reg(c, v1) + 800u), c.r[v0]);
    ld128(align16(reg(c, s0) + camara_menu_con_control::objetivo_camara_base), c.r[v0]);
    st128(align16(reg(c, v1) + 816u), c.r[v0]);
    c.budget -= 8;
    st32(reg(c, v1) + 832u, 0u); CALL(fn::camera_rig_look_at_001597F0, 0x0026E880u);
L_0026E880:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, v0, ld32(reg(c, s0) + camara_menu_con_control::paso));  if (t) { goto L_0026E938; } }
L_0026E888:;
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[t1].sd[0] = sx(f32(1.0f));
    li(c, t2, ld32(reg(c, s0) + camara_menu_con_control::camara));
    c.f[12] = ld32(reg(c, v0) - 4224u);
    st32(sp0 + 752u, 0u);
    c.r[t0].sd[0] = sx(f32(43.0f));
    st32(sp0 + 756u, 0u);
    c.r[a3].sd[0] = sx(f32(20.0f));
    st32(sp0 + 760u, 0u);
    c.r[v1].sd[0] = sx(f32(90.0f));
    st32(sp0 + 764u, reg(c, t1));
    c.r[a0].d[0] = c.r[s0].d[0];
    li(c, a1, sp0 + 784u);
    li(c, a2, sp0 + 768u);
    ld128(align16(reg(c, t2) + 816u), c.r[v0]);
    st128(align16(sp0 + 752u), c.r[v0]);
    c.f[0] = ld32(sp0 + 760u);
    st32(sp0 + 772u, reg(c, t0));
    st32(sp0 + 788u, reg(c, a3));
    st32(sp0 + 792u, reg(c, v1));
    st32(sp0 + 780u, reg(c, t1));
    st32(sp0 + 796u, reg(c, t1));
    st32(sp0 + 768u, 0u);
    st32(sp0 + 776u, c.f[0]);
    c.budget -= 26;
    st32(sp0 + 784u, 0u); CALL(fn::menu_two_points_move_animate_colors_0026EE90, 0x0026E8F0u);
L_0026E8F0:;
    li(c, v0, 6u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32(reg(c, s0) + camara_menu_con_control::paso, reg(c, v0));  if (t) { goto L_0026E934; } }
L_0026E8FC:;
    c.f[12] = ld32(sp0 + 60u);
    c.budget -= 3;
    li(c, a0, reg(c, s0) + camara_menu_con_control::animacion_posicion_camara); CALL(fn::vector3_tween_update_00223580, 0x0026E908u);
L_0026E908:;
    c.f[12] = ld32(sp0 + 60u);
    c.budget -= 3;
    li(c, a0, reg(c, s0) + camara_menu_con_control::animacion_objetivo_camara); CALL(fn::vector3_tween_update_00223580, 0x0026E914u);
L_0026E914:;
    li(c, v1, ld32(reg(c, s0) + camara_menu_con_control::camara));
    ld128(align16(reg(c, s0) + camara_menu_con_control::posicion_camara_animada), c.r[v0]);
    li(c, a0, reg(c, v1) + 784u);
    st128(align16(reg(c, v1) + 800u), c.r[v0]);
    ld128(align16(reg(c, s0) + camara_menu_con_control::objetivo_camara_animado), c.r[v0]);
    st128(align16(reg(c, v1) + 816u), c.r[v0]);
    c.budget -= 8;
    st32(reg(c, v1) + 832u, 0u); CALL(fn::camera_rig_look_at_001597F0, 0x0026E934u);
L_0026E934:;
    li(c, v0, ld32(reg(c, s0) + camara_menu_con_control::paso));
    c.budget -= 1;
L_0026E938:;
    c.budget -= 2;
    { const bool t = c.r[v0].sd[0] <= 0;  if (t) { goto L_0026E9B0; } }
    li(c, t9, ld32(reg(c, s0) + camara_menu_con_control::tabla_virtual_animador_1));
    c.r[v0].sd[0] = sx(0x3A030000u);
    c.f[0] = ld32(sp0 + 60u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4719ull;  // = 0.0005f
    c.f[1] = reg(c, v0);
    li(c, a0, reg(c, s0) + camara_menu_con_control::angulo_giro_1);
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 9;
    c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); VCALL(0x0026E964u);
L_0026E964:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0026ED90; } }
    c.r[v0].sd[0] = sx(0xC0490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0026EDB8; } }
L_0026E9A0:;
    li(c, t9, ld32(reg(c, s0) + camara_menu_con_control::tabla_virtual_animador_1));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + camara_menu_con_control::angulo_giro_1); VCALL(0x0026E9B0u);
L_0026E9B0:;
    c.budget -= 2;
    li(c, a0, sp0 + 1024u); CALL(fn::mat4_set_identity_00322CE0, 0x0026E9B8u);
L_0026E9B8:;
    li(c, t9, ld32(reg(c, s0) + camara_menu_con_control::tabla_virtual_animador_1));
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + camara_menu_con_control::angulo_giro_1); VCALL(0x0026E9C8u);
L_0026E9C8:;
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a0, sp0 + 512u);
    st32(sp0 + 740u, c.f[0]);
    st32(sp0 + 748u, reg(c, v0));
    st32(sp0 + 736u, 0u);
    c.budget -= 7;
    st32(sp0 + 744u, 0u); CALL(fn::object_set_identity_return_self_0017BD90, 0x0026E9E4u);
L_0026E9E4:;
    c.budget -= 2;
    li(c, a0, sp0 + 512u); CALL(fn::identity_return_self_00198E70, 0x0026E9ECu);
L_0026E9EC:;
    li(c, a0, sp0 + 512u);
    c.budget -= 3;
    li(c, a1, sp0 + 736u); CALL(fn::mat4_build_from_angles_a_003229D0, 0x0026E9F8u);
L_0026E9F8:;
    li(c, a0, sp0 + 448u);
    li(c, a1, sp0 + 512u);
    c.budget -= 4;
    li(c, a2, sp0 + 1024u); CALL(fn::math_matrix_multiply_twice_in_place_00198E10, 0x0026EA08u);
L_0026EA08:;
    li(c, a0, sp0 + 1024u);
    c.budget -= 3;
    li(c, a1, sp0 + 448u); CALL(fn::mat4_copy_plain_00159920, 0x0026EA14u);
L_0026EA14:;
    li(c, v1, ld32(reg(c, s0) + camara_menu_con_control::camara));
    ld128(align16(sp0 + 1024u), c.r[v0]);
    ld128(align16(reg(c, v1) + 800u), c.r[v1]);
    st128(align16(sp0 + 1072u), c.r[v1]);
    li(c, v1, ld32(reg(c, s0) + camara_menu_con_control::nodo_movido_3));
    st128(align16(reg(c, v1) + 288u), c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    ld128(align16(sp0 + 1040u), c.r[v0]);
    st128(align16(reg(c, v1) + 304u), c.r[v0]);
    ld128(align16(sp0 + 1056u), c.r[v0]);
    st128(align16(reg(c, v1) + 320u), c.r[v0]);
    ld128(align16(sp0 + 1072u), c.r[v0]);
    c.budget -= 14;
    st128(align16(reg(c, v1) + 336u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0026EA4Cu);
L_0026EA4C:;
    c.budget -= 2;
    li(c, a0, sp0 + 960u); CALL(fn::mat4_set_identity_00322CE0, 0x0026EA54u);
L_0026EA54:;
    li(c, t9, ld32(reg(c, s0) + camara_menu_con_control::tabla_virtual_animador_1));
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + camara_menu_con_control::angulo_giro_1); VCALL(0x0026EA64u);
L_0026EA64:;
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a0, sp0 + 384u);
    st32(sp0 + 708u, c.f[0]);
    st32(sp0 + 716u, reg(c, v0));
    st32(sp0 + 704u, 0u);
    c.budget -= 7;
    st32(sp0 + 712u, 0u); CALL(fn::object_set_identity_return_self_0017BD90, 0x0026EA80u);
L_0026EA80:;
    c.budget -= 2;
    li(c, a0, sp0 + 384u); CALL(fn::identity_return_self_00198E70, 0x0026EA88u);
L_0026EA88:;
    li(c, a0, sp0 + 384u);
    c.budget -= 3;
    li(c, a1, sp0 + 704u); CALL(fn::mat4_build_from_angles_a_003229D0, 0x0026EA94u);
L_0026EA94:;
    li(c, a0, sp0 + 320u);
    li(c, a1, sp0 + 384u);
    c.budget -= 4;
    li(c, a2, sp0 + 960u); CALL(fn::math_matrix_multiply_twice_in_place_00198E10, 0x0026EAA4u);
L_0026EAA4:;
    li(c, a0, sp0 + 960u);
    c.budget -= 3;
    li(c, a1, sp0 + 320u); CALL(fn::mat4_copy_plain_00159920, 0x0026EAB0u);
L_0026EAB0:;
    li(c, v1, ld32(reg(c, s0) + camara_menu_con_control::nodo_movido_2));
    ld128(align16(sp0 + 960u), c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    st128(align16(reg(c, v1) + 288u), c.r[v0]);
    ld128(align16(sp0 + 976u), c.r[v0]);
    st128(align16(reg(c, v1) + 304u), c.r[v0]);
    ld128(align16(sp0 + 992u), c.r[v0]);
    st128(align16(reg(c, v1) + 320u), c.r[v0]);
    ld128(align16(sp0 + 1008u), c.r[v0]);
    c.budget -= 11;
    st128(align16(reg(c, v1) + 336u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0026EADCu);
L_0026EADC:;
    li(c, v1, ld32(reg(c, s0) + camara_menu_con_control::nodo_movido_1));
    ld128(align16(sp0 + 960u), c.r[v0]);
    li(c, a0, reg(c, v1) + 64u);
    st128(align16(reg(c, v1) + 64u), c.r[v0]);
    ld128(align16(sp0 + 976u), c.r[v0]);
    st128(align16(reg(c, v1) + 80u), c.r[v0]);
    ld128(align16(sp0 + 992u), c.r[v0]);
    st128(align16(reg(c, v1) + 96u), c.r[v0]);
    ld128(align16(sp0 + 1008u), c.r[v0]);
    c.budget -= 11;
    st128(align16(reg(c, v1) + 112u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0026EB08u);
L_0026EB08:;
    li(c, t9, ld32(reg(c, s0) + camara_menu_con_control::tabla_virtual_animador_2));
    c.r[v0].sd[0] = sx(0x3A830000u);
    c.f[0] = ld32(sp0 + 60u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4719ull;  // = 0.001f
    c.f[1] = reg(c, v0);
    li(c, a0, reg(c, s0) + camara_menu_con_control::angulo_giro_2);
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 9;
    c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); VCALL(0x0026EB2Cu);
L_0026EB2C:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[12] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0026EDE0; } }
    c.r[v0].sd[0] = sx(0xC0490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0026EE08; } }
L_0026EB68:;
    li(c, t9, ld32(reg(c, s0) + camara_menu_con_control::tabla_virtual_animador_2));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + camara_menu_con_control::angulo_giro_2); VCALL(0x0026EB78u);
L_0026EB78:;
    c.budget -= 2;
    li(c, a0, sp0 + 896u); CALL(fn::mat4_set_identity_00322CE0, 0x0026EB80u);
L_0026EB80:;
    li(c, t9, ld32(reg(c, s0) + camara_menu_con_control::tabla_virtual_animador_2));
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + camara_menu_con_control::angulo_giro_2); VCALL(0x0026EB90u);
L_0026EB90:;
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a0, sp0 + 256u);
    st32(sp0 + 692u, c.f[0]);
    st32(sp0 + 700u, reg(c, v0));
    st32(sp0 + 688u, 0u);
    c.budget -= 7;
    st32(sp0 + 696u, 0u); CALL(fn::object_set_identity_return_self_0017BD90, 0x0026EBACu);
L_0026EBAC:;
    c.budget -= 2;
    li(c, a0, sp0 + 256u); CALL(fn::identity_return_self_00198E70, 0x0026EBB4u);
L_0026EBB4:;
    li(c, a0, sp0 + 256u);
    c.budget -= 3;
    li(c, a1, sp0 + 688u); CALL(fn::mat4_build_from_angles_a_003229D0, 0x0026EBC0u);
L_0026EBC0:;
    li(c, a0, sp0 + 192u);
    li(c, a1, sp0 + 256u);
    c.budget -= 4;
    li(c, a2, sp0 + 896u); CALL(fn::math_matrix_multiply_twice_in_place_00198E10, 0x0026EBD0u);
L_0026EBD0:;
    li(c, a0, sp0 + 896u);
    c.budget -= 3;
    li(c, a1, sp0 + 192u); CALL(fn::mat4_copy_plain_00159920, 0x0026EBDCu);
L_0026EBDC:;
    c.r[v0].sd[0] = sx(f32(-2.5f));
    st32(sp0 + 672u, 0u);
    st32(sp0 + 680u, reg(c, v0));
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 676u, 0u);
    st32(sp0 + 684u, reg(c, v0));
    ld128(align16(sp0 + 672u), c.r[v1]);
    ld128(align16(sp0 + 896u), c.r[v0]);
    st128(align16(sp0 + 944u), c.r[v1]);
    li(c, v1, ld32(reg(c, s0) + camara_menu_con_control::nodo_movido_4));
    st128(align16(reg(c, v1) + 288u), c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    ld128(align16(sp0 + 912u), c.r[v0]);
    st128(align16(reg(c, v1) + 304u), c.r[v0]);
    ld128(align16(sp0 + 928u), c.r[v0]);
    st128(align16(reg(c, v1) + 320u), c.r[v0]);
    ld128(align16(sp0 + 944u), c.r[v0]);
    c.budget -= 19;
    st128(align16(reg(c, v1) + 336u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0026EC28u);
L_0026EC28:;
    li(c, t9, ld32(reg(c, s0) + camara_menu_con_control::tabla_virtual_animador_3));
    c.r[v0].sd[0] = sx(0x3B830000u);
    c.f[0] = ld32(sp0 + 60u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4719ull;  // = 0.004f
    c.f[1] = reg(c, v0);
    li(c, a0, reg(c, s0) + camara_menu_con_control::angulo_giro_3);
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 9;
    c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); VCALL(0x0026EC4Cu);
L_0026EC4C:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[12] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0026EE30; } }
    c.r[v0].sd[0] = sx(0xC0490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0026EE58; } }
L_0026EC88:;
    li(c, t9, ld32(reg(c, s0) + camara_menu_con_control::tabla_virtual_animador_3));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + camara_menu_con_control::angulo_giro_3); VCALL(0x0026EC98u);
L_0026EC98:;
    c.budget -= 2;
    li(c, a0, sp0 + 832u); CALL(fn::mat4_set_identity_00322CE0, 0x0026ECA0u);
L_0026ECA0:;
    c.budget -= 2;
    li(c, a0, sp0 + 576u); CALL(fn::mat4_set_identity_00322CE0, 0x0026ECA8u);
L_0026ECA8:;
    c.budget -= 2;
    li(c, a0, sp0 + 576u); CALL(fn::mat4_set_identity_00322CE0, 0x0026ECB0u);
L_0026ECB0:;
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a0, sp0 + 832u);
    c.r[v1].sd[0] = sx(0x3F990000u);
    st32(sp0 + 596u, reg(c, v0));
    c.r[v0].d[0] = c.r[v1].d[0] | 39322ull;  // = 1.2f
    c.r[a1].d[0] = c.r[a0].d[0];
    st32(sp0 + 576u, reg(c, v0));
    li(c, a2, sp0 + 576u);
    c.budget -= 10;
    st32(sp0 + 616u, reg(c, v0)); CALL(fn::multiply_matrices_with_interrupts_off_001063A0, 0x0026ECD8u);
L_0026ECD8:;
    li(c, t9, ld32(reg(c, s0) + camara_menu_con_control::tabla_virtual_animador_3));
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + camara_menu_con_control::angulo_giro_3); VCALL(0x0026ECE8u);
L_0026ECE8:;
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a0, sp0 + 128u);
    st32(sp0 + 660u, c.f[0]);
    st32(sp0 + 668u, reg(c, v0));
    st32(sp0 + 656u, 0u);
    c.budget -= 7;
    st32(sp0 + 664u, 0u); CALL(fn::object_set_identity_return_self_0017BD90, 0x0026ED04u);
L_0026ED04:;
    c.budget -= 2;
    li(c, a0, sp0 + 128u); CALL(fn::identity_return_self_00198E70, 0x0026ED0Cu);
L_0026ED0C:;
    li(c, a0, sp0 + 128u);
    c.budget -= 3;
    li(c, a1, sp0 + 656u); CALL(fn::mat4_build_from_angles_a_003229D0, 0x0026ED18u);
L_0026ED18:;
    li(c, a0, sp0 + 64u);
    li(c, a1, sp0 + 128u);
    c.budget -= 4;
    li(c, a2, sp0 + 832u); CALL(fn::math_matrix_multiply_twice_in_place_00198E10, 0x0026ED28u);
L_0026ED28:;
    li(c, a0, sp0 + 832u);
    c.budget -= 3;
    li(c, a1, sp0 + 64u); CALL(fn::mat4_copy_plain_00159920, 0x0026ED34u);
L_0026ED34:;
    c.r[v0].sd[0] = sx(f32(-3.0f));
    st32(sp0 + 640u, 0u);
    st32(sp0 + 644u, reg(c, v0));
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 648u, 0u);
    st32(sp0 + 652u, reg(c, v0));
    ld128(align16(sp0 + 640u), c.r[v1]);
    ld128(align16(sp0 + 832u), c.r[v0]);
    st128(align16(sp0 + 880u), c.r[v1]);
    li(c, v1, ld32(reg(c, s0) + camara_menu_con_control::nodo_movido_5));
    st128(align16(reg(c, v1) + 288u), c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    ld128(align16(sp0 + 848u), c.r[v0]);
    st128(align16(reg(c, v1) + 304u), c.r[v0]);
    ld128(align16(sp0 + 864u), c.r[v0]);
    st128(align16(reg(c, v1) + 320u), c.r[v0]);
    ld128(align16(sp0 + 880u), c.r[v0]);
    c.budget -= 19;
    st128(align16(reg(c, v1) + 336u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0026ED80u);
L_0026ED80:;
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 32u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 4;
    RETURN_FRAME(1088);
L_0026ED88:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = 1ull;  if (t) { YIELD_AT(0x0026E788u); goto L_0026E788; } }
L_0026ED90:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026EDA4u);
L_0026EDA4:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);  if (t) { YIELD_AT(0x0026E9A0u); goto L_0026E9A0; } }
L_0026EDB8:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026EDCCu);
L_0026EDCC:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);  if (t) { YIELD_AT(0x0026E9A0u); goto L_0026E9A0; } }
L_0026EDE0:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026EDF4u);
L_0026EDF4:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);  if (t) { YIELD_AT(0x0026EB68u); goto L_0026EB68; } }
L_0026EE08:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026EE1Cu);
L_0026EE1C:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);  if (t) { YIELD_AT(0x0026EB68u); goto L_0026EB68; } }
L_0026EE30:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026EE44u);
L_0026EE44:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);  if (t) { YIELD_AT(0x0026EC88u); goto L_0026EC88; } }
L_0026EE58:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026EE6Cu);
L_0026EE6C:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);  if (t) { YIELD_AT(0x0026EC88u); goto L_0026EC88; } }
}

// FUN_0026EE90: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 2581D0, 258220, 258230, 26CA70. Evidencia: traduccion. Confianza: baja.
bool menu_two_points_move_animate_colors_0026EE90(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st64(sp0 + 48u, c.r[ra].d[0]);
    c.f[13] = ld32(reg(c, a1) + 4u);
    st128(align16(sp0 + 32u), c.r[s1]);
    c.f[14] = ld32(reg(c, a1) + 8u);
    st128(align16(sp0 + 16u), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    st32(sp0, c.f[20]);
    st32(sp0 + 92u, reg(c, v0));
    li(c, v0, ld32(reg(c, a0) + 4u));
    c.f[20] = c.f[12];
    st32(sp0 + 80u, 0u);
    c.f[12] = ld32(reg(c, a1));
    st32(sp0 + 84u, 0u);
    c.r[s0].d[0] = c.r[a2].d[0];
    st32(sp0 + 88u, 0u);
    ld128(align16(reg(c, v0) + 800u), c.r[v1]);
    st128(align16(sp0 + 80u), c.r[v1]);
    ld128(align16(reg(c, v0) + 816u), c.r[v0]);
    c.f[0] = ld32(sp0 + 80u);
    c.f[1] = ld32(sp0 + 84u);
    c.f[2] = ld32(sp0 + 88u);
    st32(reg(c, a0) + 176u, c.f[0]);
    st128(align16(sp0 + 64u), c.r[v0]);
    st32(reg(c, a0) + 180u, c.f[1]);
    st32(reg(c, a0) + 184u, c.f[2]);
    c.budget -= 29;
    li(c, a0, reg(c, s1) + camara_menu_con_control::animacion_posicion_camara); CALL(fn::menu_point_3d_move_with_delta_0026CA70, 0x0026EF04u);
    c.f[12] = 0u;
    c.budget -= 3;
    li(c, a0, reg(c, s1) + camara_menu_con_control::animacion_posicion_camara); CALL(fn::set_float_at_48_return_value_00258230, 0x0026EF10u);
    li(c, a0, reg(c, s1) + camara_menu_con_control::animacion_posicion_camara);
    c.budget -= 3;
    c.f[12] = c.f[20]; CALL(fn::set_float_at_52_return_value_00258220, 0x0026EF1Cu);
    li(c, a0, reg(c, s1) + camara_menu_con_control::animacion_posicion_camara);
    c.budget -= 3;
    li(c, a1, 1u); CALL(fn::set_bitmap_bit_002581D0, 0x0026EF28u);
    c.f[0] = ld32(sp0 + 64u);
    li(c, v0, 3u);
    c.f[1] = ld32(sp0 + 68u);
    st16(reg(c, s1) + 162u, u16(reg(c, v0)));
    c.f[2] = ld32(sp0 + 72u);
    li(c, a0, reg(c, s1) + camara_menu_con_control::animacion_objetivo_camara);
    c.f[12] = ld32(reg(c, s0));
    c.f[13] = ld32(reg(c, s0) + 4u);
    c.f[14] = ld32(reg(c, s0) + 8u);
    st32(reg(c, s1) + camara_menu_con_control::objetivo_camara_animado, c.f[0]);
    st32(reg(c, s1) + camara_menu_con_control::objetivo_camara_animado_y, c.f[1]);
    c.budget -= 13;
    st32(reg(c, s1) + camara_menu_con_control::objetivo_camara_animado_z, c.f[2]); CALL(fn::menu_point_3d_move_with_delta_0026CA70, 0x0026EF5Cu);
    c.f[12] = 0u;
    c.budget -= 3;
    li(c, a0, reg(c, s1) + camara_menu_con_control::animacion_objetivo_camara); CALL(fn::set_float_at_48_return_value_00258230, 0x0026EF68u);
    c.f[12] = c.f[20];
    c.budget -= 3;
    li(c, a0, reg(c, s1) + camara_menu_con_control::animacion_objetivo_camara); CALL(fn::set_float_at_52_return_value_00258220, 0x0026EF74u);
    li(c, a0, reg(c, s1) + camara_menu_con_control::animacion_objetivo_camara);
    c.budget -= 3;
    li(c, a1, 1u); CALL(fn::set_bitmap_bit_002581D0, 0x0026EF80u);
    li(c, v1, 3u);
    st16(reg(c, s1) + 242u, u16(reg(c, v1)));
    c.r[ra].d[0] = ld64(sp0 + 48u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 8;
    RETURN_FRAME(96);
}

// FUN_0026EFA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 1063A0, 11D2A0, 13EF40, 14CFD0, 14D5C0, 14D7B0, 14D940, 1500E0, 151450, 153FE0, 154110, 154CD0, 154D40, 1588C0, 158B80, 158BA0, 159920, 15A900, 15F010, 17BD90, 198E10, 198E70, 3189D0, 319160, 31A180, 31A290, 31C550, 321C40, 321E50, 3229D0, 322CE0, 327F40, 329C10; 11 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_scene_construct_layers_and_models_0026EFA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 1040u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    st32(reg(c, a0), reg(c, a1));
    li(c, v0, ld32(reg(c, a0)));
    li(c, v0, ld32(reg(c, v0) + 20u));
    st32(reg(c, a0) + 4u, reg(c, v0));
    li(c, v0, ld32(reg(c, a0)));
    li(c, v0, ld32(reg(c, v0) + 24u));
    st32(reg(c, a0) + 8u, reg(c, v0));
    li(c, v0, ld32(reg(c, a0)));
    li(c, v0, ld32(reg(c, v0) + 36u));
    st32(reg(c, a0) + 12u, reg(c, v0));
    st16(reg(c, a0) + 320u, u16(reg(c, a2)));
    st32(reg(c, a0) + 324u, reg(c, a3));
    li(c, v0, ld32(reg(c, a0)));
    li(c, v0, ld32(reg(c, v0) + 8u));
    st32(reg(c, a0) + 40u, reg(c, v0));
    c.budget -= 29;
    li(c, a0, 496u); CALL(fn::operator_new_00100590, 0x0026F014u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            li(c, a1, 500u);
            c.r[a0].d[0] = c.r[s1].d[0];
            c.r[a2].d[0] = c.r[a1].d[0];
            c.budget -= 5;
            c.r[a3].d[0] = c.r[a1].d[0]; CALL(fn::layer_owner_construct_with_three_lists_0031A290, 0x0026F6B8u);
            li(c, s0, reg(c, s1) + duenio_lista_nodos::bloque_lista_incrustado);
            li(c, a1, 16u);
            li(c, a0, reg(c, s0) + 4u);
            c.r[a2].d[0] = 0ull;
            c.budget -= 6;
            st32(reg(c, s1) + duenio_lista_nodos::bloque_lista_incrustado, reg(c, a0)); CALL(fn::pointer_array_construct_with_capacity_00321E50, 0x0026F6D0u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + 32u); CALL(fn::set_table_then_calls_0031C550, 0x0026F6D8u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            st32(reg(c, s0) + 240u, reg(c, s0));
            li(c, v0, reg(c, v0) - 27056u);
            c.r[a0].d[0] = c.r[s1].d[0];
            st32(reg(c, s1) + duenio_lista_nodos::tabla_virtual, reg(c, v0));
            c.budget -= 7;
            li(c, a1, reg(c, s1) + duenio_lista_nodos::objeto_incrustado_enlazado); CALL(fn::set_pointer_236_update_flag_0031A180, 0x0026F6F4u);
            c.budget -= 2;
            st32(reg(c, s4) + 16u, reg(c, s1));
            YIELD_AT(0x0026F020u);
        } else {
            st32(reg(c, s4) + 16u, reg(c, s1));
            c.budget -= 1;
        }
    }
    li(c, v0, ld32(reg(c, s4) + 4u));
    li(c, a0, ld32(reg(c, v0) + 560u));
    li(c, a2, ld32(reg(c, a0) + 16u));
    c.budget -= 5;
    li(c, a1, ld32(reg(c, s4) + 16u)); CALL(fn::pointer_array_insert_at_index_00321C40, 0x0026F034u);
    li(c, v0, ld32(reg(c, s4)));
    li(c, s7, ld32(reg(c, v0)));
    c.budget -= 4;
    li(c, a0, sp0 + 992u); CALL(fn::file_request_construct_00154D40, 0x0026F044u);
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, s5, sp0 + 1012u);
    li(c, s6, sp0 + 1016u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, v0, sp0 + 1008u);
    st32(sp0 + 1020u, 0u);
    st16(sp0 + 1024u, u16(0u));
    li(c, a0, sp0 + 992u);
    st32(reg(c, v0), reg(c, v1));
    st32(reg(c, s5), 0u);
    st32(reg(c, s6), 0u);
    st16(sp0 + 1026u, u16(0u));
    li(c, v0, ld32(reg(c, s7) + 20u));
    li(c, v1, ld32(reg(c, s7) + 24u));
    li(c, v0, ld32(reg(c, v0)));
    c.budget -= 17;
    li(c, a1, reg(c, v1) + reg(c, v0)); CALL(fn::request_bind_header_00153FE0, 0x0026F088u);
    c.budget -= 2;
    li(c, a0, 48u); CALL(fn::operator_new_00100590, 0x0026F090u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[v0].sd[0] = sx(f32(1.0f));
            c.r[v1].sd[0] = sx(0x3F7D0000u);
            st32(sp0 + 620u, reg(c, v0));
            c.r[a0].d[0] = c.r[s0].d[0];
            c.r[v0].d[0] = c.r[v1].d[0] | 28836ull;  // = 0.99f
            li(c, a1, sp0 + 608u);
            st32(sp0 + 608u, reg(c, v0));
            st32(sp0 + 612u, reg(c, v0));
            c.budget -= 10;
            st32(sp0 + 616u, reg(c, v0)); CALL(fn::construct_00329C10, 0x0026F724u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 10288u);
            c.budget -= 4;
            st32(reg(c, s0) + objeto_con_vector::tabla_virtual, reg(c, v0));
            YIELD_AT(0x0026F098u);
        }
    }
    li(c, a0, 16u);
    c.budget -= 3;
    st32(reg(c, s4) + 120u, reg(c, s0)); CALL(fn::operator_new_00100590, 0x0026F0A4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_0014D940, 0x0026F0B4u);
        }
    }
    st32(reg(c, s4) + 44u, reg(c, s0));
    li(c, a1, 256u);
    li(c, a0, ld32(reg(c, s4) + 44u));
    c.r[a2].d[0] = c.r[a1].d[0];
    c.r[a3].d[0] = 0ull;
    c.budget -= 7;
    li(c, t0, 1u); CALL(fn::texture_pair_create_buffers_0014D7B0, 0x0026F0D0u);
    c.r[s3].d[0] = 0ull;
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s4].d[0];
    c.budget -= 3;
    { bool again;
    do {
        li(c, v1, ld32(reg(c, s5)));
        li(c, a0, 64u);
        li(c, v0, ld32(reg(c, s6)));
        li(c, v1, reg(c, v1) + reg(c, s1));
        li(c, v1, ld32(reg(c, v1)));
        c.budget -= 7;
        li(c, s8, reg(c, v0) + reg(c, v1)); CALL(fn::operator_new_00100590, 0x0026F0F8u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0];
            if (t) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::texture_construct_0014D5C0, 0x0026F73Cu);
                c.budget -= 2;
                { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x0026F100u); goto L_0026F100; } }
            }
        }
L_0026F100:;
        st32(reg(c, s0) + 48u, reg(c, s2));
        c.r[v0].d[0] = ld16(reg(c, s8) + 36u);
        c.r[at].d[0] = c.r[v0].sd[0] < 257ll ? 1ull : 0ull;
        c.budget -= 5;
        if (c.r[at].d[0] == 0ull) {
            li(c, v1, ld32(reg(c, s5)));
            c.r[t0].d[0] = 0ull;
            li(c, v0, ld32(reg(c, s6)));
            li(c, a0, ld32(reg(c, s0) + 48u));
            li(c, a2, ld32(reg(c, s4) + 40u));
            li(c, v1, reg(c, v1) + reg(c, s1));
            li(c, v1, ld32(reg(c, v1)));
            li(c, a1, reg(c, v0) + reg(c, v1));
            c.budget -= 10;
            c.r[a3].d[0] = c.r[a1].d[0]; CALL(fn::call_0014cfd0_0014cd50_0014CFD0, 0x0026F13Cu);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { goto L_0026F170; } }
        }
        li(c, v1, ld32(reg(c, s5)));
        li(c, v0, ld32(reg(c, s6)));
        c.r[a3].d[0] = c.r[s3].d[0];
        li(c, a0, ld32(reg(c, s0) + 48u));
        c.r[t0].d[0] = 0ull;
        li(c, a2, ld32(reg(c, s4) + 44u));
        li(c, v1, reg(c, v1) + reg(c, s1));
        li(c, v1, ld32(reg(c, v1)));
        c.budget -= 10;
        li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::call_0014cfd0_0014cd50_0014CFD0, 0x0026F170u);
L_0026F170:;
        li(c, s3, reg(c, s3) + 1u);
        c.r[v0].d[0] = c.r[s3].sd[0] < 11ll ? 1ull : 0ull;
        li(c, s1, reg(c, s1) + 4u);
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { YIELD_AT(0x0026F0DCu); }
    } while (again); }
    c.r[s5].sd[0] = sx(0x00470000u);
    c.r[s6].sd[0] = sx(0x003E0000u);
    c.r[s3].d[0] = 0ull;
    c.r[s1].d[0] = c.r[s4].d[0];
    li(c, s5, reg(c, s5) - 4656u);
    li(c, s6, reg(c, s6) + 480u);
    c.budget -= 6;
    { bool again;
    do {
        c.budget -= 2;
        li(c, a0, 960u); CALL(fn::operator_new_00100590, 0x0026F1A4u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];
            if (!t) {
                c.r[a0].d[0] = c.r[s0].d[0];
                c.budget -= 3;
                li(c, a1, 1u); CALL(fn::model_full_construct_with_motion_slot_001500E0, 0x0026F1B8u);
            }
        }
        st32(reg(c, s1) + 24u, reg(c, s0));
        li(c, a0, ld32(reg(c, s1) + 24u));
        li(c, a2, 1u);
        c.r[a1].sd[0] = i16(ld16(reg(c, s5)));
        li(c, v1, ld32(reg(c, s7) + 20u));
        li(c, v0, ld32(reg(c, s7) + 24u));
        li(c, t9, ld32(reg(c, a0) + 276u));
        li(c, a1, reg(c, a1) << 2);
        li(c, v1, reg(c, v1) + reg(c, a1));
        li(c, v1, ld32(reg(c, v1)));
        li(c, t9, ld32(reg(c, t9) + 116u));
        c.budget -= 13;
        li(c, a1, reg(c, v0) + reg(c, v1)); VCALL(0x0026F1ECu);
        li(c, s0, ld32(reg(c, s6)));
        li(c, v0, 0u - 1u);
        c.r[v1].sd[0] = i16(ld16(reg(c, s0)));
        c.budget -= 5;
        { const bool t = c.r[v1].d[0] != c.r[v0].d[0]; c.r[s2].d[0] = 0ull;
            if (t) {
                { bool again;
                do {
                    li(c, a0, ld32(reg(c, s1) + 24u));
                    c.r[v0].sd[0] = i16(ld16(reg(c, s0)));
                    li(c, t9, ld32(reg(c, a0) + 276u));
                    li(c, v0, reg(c, v0) << 2);
                    li(c, v0, reg(c, s4) + reg(c, v0));
                    li(c, a1, ld32(reg(c, v0) + 48u));
                    li(c, t9, ld32(reg(c, t9) + 32u));
                    c.budget -= 9;
                    c.r[a2].d[0] = c.r[s2].d[0] & 65535ull; VCALL(0x0026F76Cu);
                    li(c, s0, reg(c, s0) + 2u);
                    li(c, v0, 0u - 1u);
                    c.r[v1].sd[0] = i16(ld16(reg(c, s0)));
                    c.budget -= 5;
                    again = c.r[v1].d[0] != c.r[v0].d[0]; li(c, s2, reg(c, s2) + 1u);
                    if (again) { YIELD_AT(0x0026F748u); }
                } while (again); }
                c.budget -= 2;
                { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x0026F200u); goto L_0026F200; } }
            }
        }
L_0026F200:;
        li(c, s3, reg(c, s3) + 1u);
        c.r[v0].d[0] = c.r[s3].sd[0] < 4ll ? 1ull : 0ull;
        li(c, s1, reg(c, s1) + 4u);
        li(c, s5, reg(c, s5) + 2u);
        c.budget -= 6;
        again = c.r[v0].d[0] != 0ull; li(c, s6, reg(c, s6) + 4u);
        if (again) { YIELD_AT(0x0026F19Cu); }
    } while (again); }
    li(c, v1, ld32(reg(c, s4) + 24u));
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    li(c, a0, 2u);
    c.f[1] = reg(c, v0);
    li(c, v0, ld32(reg(c, v1) + 256u));
    st32(reg(c, v0) + 4u, reg(c, a0));
    li(c, v0, ld32(reg(c, s4) + escena_menu_capas::modelo_primero));
    li(c, v0, ld32(reg(c, v0) + 256u));
    st32(reg(c, v0) + 4u, reg(c, a0));
    li(c, v0, ld32(reg(c, s4) + escena_menu_capas::modelo_segundo));
    li(c, v0, ld32(reg(c, v0) + 256u));
    st32(reg(c, v0) + 4u, 0u);
    li(c, v0, ld32(reg(c, s4) + escena_menu_capas::modelo_tercero));
    li(c, v0, ld32(reg(c, v0) + 256u));
    st32(reg(c, v0) + 4u, 0u);
    c.f[12] = ld32(reg(c, gp) - 30976u);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 20;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026F79Cu);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        YIELD_AT(0x0026F284u);
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026F7C4u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            YIELD_AT(0x0026F284u);
        }
    }
    li(c, t9, ld32(reg(c, s4) + escena_menu_capas::tabla_virtual_animador_1));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s4) + escena_menu_capas::animador_1); VCALL(0x0026F294u);
    c.f[12] = ld32(reg(c, gp) - 30972u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026F7ECu);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        YIELD_AT(0x0026F2D0u);
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026F814u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            YIELD_AT(0x0026F2D0u);
        }
    }
    li(c, t9, ld32(reg(c, s4) + escena_menu_capas::tabla_virtual_animador_2));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s4) + escena_menu_capas::animador_2); VCALL(0x0026F2E0u);
    c.f[12] = ld32(reg(c, gp) - 30968u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026F83Cu);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        YIELD_AT(0x0026F31Cu);
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0026F864u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            YIELD_AT(0x0026F31Cu);
        }
    }
    li(c, t9, ld32(reg(c, s4) + escena_menu_capas::tabla_virtual_animador_3));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s4) + escena_menu_capas::animador_3); VCALL(0x0026F32Cu);
    c.budget -= 2;
    li(c, a0, sp0 + 928u); CALL(fn::mat4_set_identity_00322CE0, 0x0026F334u);
    c.budget -= 2;
    li(c, a0, sp0 + 544u); CALL(fn::mat4_set_identity_00322CE0, 0x0026F33Cu);
    c.budget -= 2;
    li(c, a0, sp0 + 544u); CALL(fn::mat4_set_identity_00322CE0, 0x0026F344u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a0, sp0 + 928u);
    st32(sp0 + 544u, reg(c, v0));
    c.r[a1].d[0] = c.r[a0].d[0];
    st32(sp0 + 564u, reg(c, v0));
    li(c, a2, sp0 + 544u);
    c.budget -= 8;
    st32(sp0 + 584u, reg(c, v0)); CALL(fn::multiply_matrices_with_interrupts_off_001063A0, 0x0026F364u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 720u, 0u);
    st32(sp0 + 732u, reg(c, v0));
    st32(sp0 + 724u, 0u);
    st32(sp0 + 728u, 0u);
    ld128(align16(sp0 + 720u), c.r[v1]);
    ld128(align16(sp0 + 928u), c.r[v0]);
    st128(align16(sp0 + 976u), c.r[v1]);
    li(c, v1, ld32(reg(c, s4) + 24u));
    st128(align16(reg(c, v1) + 288u), c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    ld128(align16(sp0 + 944u), c.r[v0]);
    st128(align16(reg(c, v1) + 304u), c.r[v0]);
    ld128(align16(sp0 + 960u), c.r[v0]);
    st128(align16(reg(c, v1) + 320u), c.r[v0]);
    ld128(align16(sp0 + 976u), c.r[v0]);
    c.budget -= 18;
    st128(align16(reg(c, v1) + 336u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0026F3ACu);
    li(c, a0, ld32(reg(c, s4) + 24u));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 48u));
    c.budget -= 5;
    li(c, a1, 128u); VCALL(0x0026F3C0u);
    c.budget -= 2;
    li(c, a0, sp0 + 864u); CALL(fn::mat4_set_identity_00322CE0, 0x0026F3C8u);
    li(c, t9, ld32(reg(c, s4) + escena_menu_capas::tabla_virtual_animador_1));
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 4;
    li(c, a0, reg(c, s4) + escena_menu_capas::animador_1); VCALL(0x0026F3D8u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a0, sp0 + 480u);
    st32(sp0 + 708u, c.f[0]);
    st32(sp0 + 716u, reg(c, v0));
    st32(sp0 + 704u, 0u);
    c.budget -= 7;
    st32(sp0 + 712u, 0u); CALL(fn::object_set_identity_return_self_0017BD90, 0x0026F3F4u);
    c.budget -= 2;
    li(c, a0, sp0 + 480u); CALL(fn::identity_return_self_00198E70, 0x0026F3FCu);
    li(c, a0, sp0 + 480u);
    c.budget -= 3;
    li(c, a1, sp0 + 704u); CALL(fn::mat4_build_from_angles_a_003229D0, 0x0026F408u);
    li(c, a0, sp0 + 416u);
    li(c, a1, sp0 + 480u);
    c.budget -= 4;
    li(c, a2, sp0 + 864u); CALL(fn::math_matrix_multiply_twice_in_place_00198E10, 0x0026F418u);
    li(c, a0, sp0 + 864u);
    c.budget -= 3;
    li(c, a1, sp0 + 416u); CALL(fn::mat4_copy_plain_00159920, 0x0026F424u);
    li(c, v1, ld32(reg(c, s4) + escena_menu_capas::modelo_primero));
    ld128(align16(sp0 + 864u), c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    st128(align16(reg(c, v1) + 288u), c.r[v0]);
    ld128(align16(sp0 + 880u), c.r[v0]);
    st128(align16(reg(c, v1) + 304u), c.r[v0]);
    ld128(align16(sp0 + 896u), c.r[v0]);
    st128(align16(reg(c, v1) + 320u), c.r[v0]);
    ld128(align16(sp0 + 912u), c.r[v0]);
    c.budget -= 11;
    st128(align16(reg(c, v1) + 336u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0026F450u);
    li(c, a0, ld32(reg(c, s4) + escena_menu_capas::modelo_primero));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 48u));
    c.budget -= 5;
    li(c, a1, 128u); VCALL(0x0026F464u);
    c.budget -= 2;
    li(c, a0, sp0 + 800u); CALL(fn::mat4_set_identity_00322CE0, 0x0026F46Cu);
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a0, sp0 + 352u);
    st32(sp0 + 700u, reg(c, v0));
    st32(sp0 + 688u, 0u);
    st32(sp0 + 692u, 0u);
    c.budget -= 7;
    st32(sp0 + 696u, 0u); CALL(fn::object_set_identity_return_self_0017BD90, 0x0026F488u);
    c.budget -= 2;
    li(c, a0, sp0 + 352u); CALL(fn::identity_return_self_00198E70, 0x0026F490u);
    li(c, a0, sp0 + 352u);
    c.budget -= 3;
    li(c, a1, sp0 + 688u); CALL(fn::mat4_build_from_angles_a_003229D0, 0x0026F49Cu);
    li(c, a0, sp0 + 288u);
    li(c, a1, sp0 + 352u);
    c.budget -= 4;
    li(c, a2, sp0 + 800u); CALL(fn::math_matrix_multiply_twice_in_place_00198E10, 0x0026F4ACu);
    li(c, a0, sp0 + 800u);
    c.budget -= 3;
    li(c, a1, sp0 + 288u); CALL(fn::mat4_copy_plain_00159920, 0x0026F4B8u);
    li(c, v1, ld32(reg(c, s4) + escena_menu_capas::modelo_segundo));
    ld128(align16(sp0 + 800u), c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    st128(align16(reg(c, v1) + 288u), c.r[v0]);
    ld128(align16(sp0 + 816u), c.r[v0]);
    st128(align16(reg(c, v1) + 304u), c.r[v0]);
    ld128(align16(sp0 + 832u), c.r[v0]);
    st128(align16(reg(c, v1) + 320u), c.r[v0]);
    ld128(align16(sp0 + 848u), c.r[v0]);
    c.budget -= 11;
    st128(align16(reg(c, v1) + 336u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0026F4E4u);
    li(c, a0, ld32(reg(c, s4) + escena_menu_capas::modelo_segundo));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 48u));
    c.budget -= 5;
    li(c, a1, 128u); VCALL(0x0026F4F8u);
    c.budget -= 2;
    li(c, a0, sp0 + 736u); CALL(fn::mat4_set_identity_00322CE0, 0x0026F500u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a0, sp0 + 224u);
    st32(sp0 + 684u, reg(c, v0));
    st32(sp0 + 672u, 0u);
    st32(sp0 + 676u, 0u);
    c.budget -= 7;
    st32(sp0 + 680u, 0u); CALL(fn::object_set_identity_return_self_0017BD90, 0x0026F51Cu);
    c.budget -= 2;
    li(c, a0, sp0 + 224u); CALL(fn::identity_return_self_00198E70, 0x0026F524u);
    li(c, a0, sp0 + 224u);
    c.budget -= 3;
    li(c, a1, sp0 + 672u); CALL(fn::mat4_build_from_angles_a_003229D0, 0x0026F530u);
    li(c, a0, sp0 + 160u);
    li(c, a1, sp0 + 224u);
    c.budget -= 4;
    li(c, a2, sp0 + 736u); CALL(fn::math_matrix_multiply_twice_in_place_00198E10, 0x0026F540u);
    li(c, a0, sp0 + 736u);
    c.budget -= 3;
    li(c, a1, sp0 + 160u); CALL(fn::mat4_copy_plain_00159920, 0x0026F54Cu);
    li(c, v1, ld32(reg(c, s4) + escena_menu_capas::modelo_tercero));
    ld128(align16(sp0 + 736u), c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    st128(align16(reg(c, v1) + 288u), c.r[v0]);
    ld128(align16(sp0 + 752u), c.r[v0]);
    st128(align16(reg(c, v1) + 304u), c.r[v0]);
    ld128(align16(sp0 + 768u), c.r[v0]);
    st128(align16(reg(c, v1) + 320u), c.r[v0]);
    ld128(align16(sp0 + 784u), c.r[v0]);
    c.budget -= 11;
    st128(align16(reg(c, v1) + 336u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0026F578u);
    li(c, a0, ld32(reg(c, s4) + escena_menu_capas::modelo_tercero));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 48u));
    c.budget -= 5;
    li(c, a1, 128u); VCALL(0x0026F58Cu);
    st32(reg(c, s4) + escena_menu_capas::paso, 0u);
    li(c, v1, ld32(reg(c, s7) + 20u));
    li(c, a0, ld32(reg(c, s4) + 4u));
    li(c, v0, ld32(reg(c, s7) + 24u));
    li(c, v1, ld32(reg(c, v1) + 8u));
    li(c, a0, reg(c, a0) + 784u);
    c.budget -= 8;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::camera_rig_set_animation_00158BA0, 0x0026F5ACu);
    li(c, v0, ld32(reg(c, s4) + 4u));
    c.budget -= 3;
    li(c, a0, reg(c, v0) + 784u); CALL(fn::reset_rig_and_sample_00158B80, 0x0026F5B8u);
    li(c, v1, ld32(reg(c, s4) + 4u));
    c.r[v0].sd[0] = sx(f32(2.0f));
    c.f[1] = reg(c, v0);
    li(c, a1, sp0 + 1036u);
    li(c, v0, ld32(reg(c, v1) + 848u));
    c.f[0] = ld32(reg(c, v0) + 4u);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 1036u, c.f[0]);
    li(c, v0, ld32(reg(c, s4) + 4u));
    c.budget -= 11;
    li(c, a0, reg(c, v0) + 784u); CALL(fn::camera_rig_advance_animation_001588C0, 0x0026F5E4u);
    c.r[v0].sd[0] = sx(f32(45.0f));
    c.r[v1].sd[0] = sx(f32(1.0f));
    st32(sp0 + 660u, reg(c, v0));
    c.r[v0].sd[0] = sx(f32(100.0f));
    st32(sp0 + 656u, 0u);
    st32(sp0 + 664u, reg(c, v0));
    c.r[v0].sd[0] = sx(f32(10.0f));
    st32(sp0 + 668u, reg(c, v1));
    st32(sp0 + 644u, reg(c, v0));
    ld128(align16(sp0 + 656u), c.r[v0]);
    st32(sp0 + 624u, 0u);
    st32(sp0 + 628u, 0u);
    st32(sp0 + 632u, 0u);
    st32(sp0 + 636u, reg(c, v1));
    st32(sp0 + 652u, reg(c, v1));
    st128(align16(reg(c, s4) + 128u), c.r[v0]);
    li(c, v0, ld32(reg(c, s4) + 4u));
    st32(sp0 + 640u, 0u);
    ld128(align16(reg(c, v0) + 816u), c.r[v0]);
    st128(align16(sp0 + 624u), c.r[v0]);
    c.f[0] = ld32(sp0 + 632u);
    st32(sp0 + 648u, c.f[0]);
    ld128(align16(sp0 + 640u), c.r[v0]);
    st128(align16(reg(c, s4) + 144u), c.r[v0]);
    li(c, v0, ld32(reg(c, s4) + 4u));
    c.budget -= 27;
    li(c, a0, reg(c, v0) + 784u); CALL(fn::reset_rig_and_sample_00158B80, 0x0026F650u);
    c.budget -= 2;
    li(c, a0, 832u); CALL(fn::operator_new_00100590, 0x0026F658u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            li(c, a0, reg(c, s1) + 84u);
            li(c, v1, reg(c, s1) + 112u);
            st32(reg(c, s1) + 368u, reg(c, a0));
            li(c, v0, reg(c, s1) + 400u);
            st32(reg(c, s1), reg(c, v1));
            li(c, s0, 1u);
            c.budget -= 8;
            st32(reg(c, s1) + 4u, reg(c, v0)); CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x0026F898u);
            li(c, a0, reg(c, s1) + 112u);
            c.budget -= 3;
            c.r[a1].d[0] = 0ull; CALL(fn::model_base_construct_with_fields_00151450, 0x0026F8A4u);
            li(c, a0, reg(c, s1) + 400u);
            c.budget -= 3;
            c.r[a1].d[0] = c.r[s0].d[0]; CALL(fn::construct_00319160, 0x0026F8B0u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            c.r[t1].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22352u);
            c.r[t0].sd[0] = sx(0x004C0000u);
            st32(reg(c, s1) + 80u, reg(c, v0));
            c.r[a3].sd[0] = sx(0x004C0000u);
            li(c, a2, ld32(reg(c, s1)));
            li(c, t1, reg(c, t1) - 22280u);
            li(c, t0, reg(c, t0) - 22316u);
            li(c, a3, reg(c, a3) - 22208u);
            li(c, a1, reg(c, s1) + 84u);
            li(c, v1, reg(c, s1) + 112u);
            li(c, v0, reg(c, s1) + 400u);
            li(c, a0, reg(c, s1) + 16u);
            st32(reg(c, a2) + 276u, reg(c, t1));
            li(c, a2, ld32(reg(c, s1)));
            li(c, a2, ld32(reg(c, a2) + 256u));
            st32(reg(c, a2) + 16u, reg(c, t0));
            li(c, a2, ld32(reg(c, s1) + 4u));
            st32(reg(c, a2) + 144u, reg(c, a3));
            li(c, a2, ld32(reg(c, s1)));
            li(c, a2, ld32(reg(c, a2) + 256u));
            li(c, a1, reg(c, a1) - reg(c, a2));
            st32(reg(c, a2) + 20u, reg(c, a1));
            li(c, a1, ld32(reg(c, s1)));
            li(c, v1, reg(c, v1) - reg(c, a1));
            st32(reg(c, a1) + 280u, reg(c, v1));
            li(c, v1, ld32(reg(c, s1) + 4u));
            li(c, v0, reg(c, v0) - reg(c, v1));
            st32(reg(c, v1) + 416u, reg(c, v0));
            c.budget -= 32;
            st32(reg(c, s1) + 8u, 0u); CALL(fn::object_init_constants_00327F40, 0x0026F930u);
            st16(reg(c, s1) + 72u, u16(0u));
            st16(reg(c, s1) + 74u, u16(0u));
            st8(reg(c, s1) + 76u, u8(0u));
            c.budget -= 5;
            st8(reg(c, s1) + 77u, u8(0u));
            YIELD_AT(0x0026F660u);
        }
    }
    st32(reg(c, s4) + escena_menu_capas::sprite_fundido, reg(c, s1));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s4) + escena_menu_capas::sprite_fundido)); CALL(fn::sprite_fade_create_overlay_sprite_0015A900, 0x0026F66Cu);
    li(c, s0, ld32(reg(c, s4) + escena_menu_capas::sprite_fundido));
    c.f[12] = ld32(reg(c, gp) - 30964u);
    li(c, v0, ld32(reg(c, s0) + 8u));
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 192u); CALL(fn::set_float_at_12_0015F010, 0x0026F680u);
    li(c, a0, ld32(reg(c, s0) + 8u));
    li(c, t9, ld32(reg(c, a0) + 8u));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 5;
    VCALL(0x0026F694u);
    c.budget -= 2;
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, v0, sp0 + 1008u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, a0, sp0 + 992u);
    c.budget -= 5;
    st32(reg(c, v0), reg(c, v1)); CALL(fn::clear_fields_then_154ca0_00154110, 0x0026F958u);
    li(c, a0, sp0 + 992u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull; CALL(fn::file_request_destruct_00154CD0, 0x0026F964u);
    c.budget -= 2;
    YIELD_AT(0x0026F69Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 144u);
    ld128(align16(sp0 + 128u), c.r[s8]);
    ld128(align16(sp0 + 112u), c.r[s7]);
    ld128(align16(sp0 + 96u), c.r[s6]);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 11;
    RETURN_FRAME(1040);
}

// FUN_00363520: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 101F90, 1063A0, 11D2A0, 136940, 13EE30, 159920, 17BD90, 198E10, 198E70, 3189D0, 321AA0, 3229D0, 322CE0; 9 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_scene_rotate_nodes_then_destroy_00363520(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 336u); sp0 = reg(c, sp);
    li(c, v1, 1001u);
    st64(sp0 + 32u, c.r[ra].d[0]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0, c.f[20]);
    c.r[s0].d[0] = c.r[a0].d[0];
    c.r[a0].d[0] = ld16(reg(c, a0));
    c.budget -= 9;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 1000u);
        c.budget -= 3;
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            li(c, v0, ld32(reg(c, s0) + escena_menu_giratoria::modelo));
            c.budget -= 3;
            li(c, a0, ld32(reg(c, v0) + modelo_con_movimiento::puntero_base_virtual)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x003636C8u);
            li(c, v1, 1u);
            c.budget -= 3;
            if (c.r[v0].d[0] != c.r[v1].d[0]) {
                c.r[v1].d[0] = ld16(reg(c, s0));
                c.budget -= 1;
                li(c, v1, reg(c, v1) + 1u);
                c.budget -= 3;
                st16(reg(c, s0), u16(reg(c, v1)));
                YIELD_AT(0x003637D8u);
                c.budget -= 2;
                c.r[ra].d[0] = ld64(sp0 + 32u);
                c.f[20] = ld32(sp0);
                ld128(align16(sp0 + 16u), c.r[s0]);
                c.budget -= 4;
                RETURN_FRAME(336);
            }
            li(c, a1, ld32(reg(c, s0) + 92u));
            c.budget -= 3;
            { const bool t = c.r[a1].d[0] == 0ull;  if (t) { goto L_00363830; } }
            li(c, a0, ld32(reg(c, s0) + escena_menu_giratoria::modelo));
            li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
            li(c, t9, ld32(reg(c, t9) + 24u));
            c.budget -= 5;
            VCALL(0x003636F4u);
            c.budget -= 2;
            c.r[v1].d[0] = ld16(reg(c, s0));
            li(c, v1, reg(c, v1) + 1u);
            c.budget -= 3;
            st16(reg(c, s0), u16(reg(c, v1)));
            YIELD_AT(0x003637D8u);
        } else {
            c.budget -= 2;
            if (c.r[a0].d[0] != 0ull) {
                c.budget -= 2;
            } else {
                c.budget -= 2;
                li(c, a0, sp0 + 272u); CALL(fn::mat4_set_identity_00322CE0, 0x00363568u);
                c.r[v0].sd[0] = sx(0x00510000u);
                li(c, t9, ld32(reg(c, s0) + escena_menu_giratoria::tabla_virtual_incrustada));
                c.f[0] = ld32(reg(c, v0) + 5904u);
                c.r[v1].sd[0] = sx(0x3A030000u);
                c.r[v1].d[0] = c.r[v1].d[0] | 4719ull;  // = 0.0005f
                li(c, a0, reg(c, s0) + escena_menu_giratoria::angulo_giro);
                c.f[1] = reg(c, v1);
                li(c, t9, ld32(reg(c, t9) + 8u));
                c.budget -= 10;
                c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); VCALL(0x00363590u);
                c.r[v0].sd[0] = sx(0x40490000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
                c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
                c.f[1] = reg(c, v0);
                fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
                c.budget -= 8;
                if (!(c.fcr31 & kFpuCondition)) {
                    c.r[v0].sd[0] = sx(0x40C90000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
                    c.f[13] = reg(c, v0);
                    c.budget -= 5;
                    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x003637F4u);
                    c.r[v0].sd[0] = sx(0x40490000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
                    c.f[1] = reg(c, v0);
                    c.budget -= 5;
                    c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                    YIELD_AT(0x003635CCu);
                } else {
                    c.r[v0].sd[0] = sx(0xC0490000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
                    c.f[0] = reg(c, v0);
                    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
                    c.budget -= 7;
                    if ((c.fcr31 & kFpuCondition) != 0) {
                        c.r[v0].sd[0] = sx(0x40C90000u);
                        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
                        c.f[13] = reg(c, v0);
                        c.budget -= 5;
                        c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0036381Cu);
                        c.r[v0].sd[0] = sx(0x40490000u);
                        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
                        c.f[1] = reg(c, v0);
                        c.budget -= 5;
                        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                        YIELD_AT(0x003635CCu);
                    }
                }
                li(c, t9, ld32(reg(c, s0) + escena_menu_giratoria::tabla_virtual_incrustada));
                li(c, t9, ld32(reg(c, t9) + 12u));
                c.budget -= 4;
                li(c, a0, reg(c, s0) + escena_menu_giratoria::angulo_giro); VCALL(0x003635DCu);
                li(c, t9, ld32(reg(c, s0) + escena_menu_giratoria::tabla_virtual_incrustada));
                c.r[v0].sd[0] = sx(f32(-2000.0f));
                st32(sp0 + 260u, reg(c, v0));
                li(c, a0, reg(c, s0) + escena_menu_giratoria::angulo_giro);
                c.r[v0].sd[0] = sx(f32(1.0f));
                st32(sp0 + 256u, 0u);
                st32(sp0 + 268u, reg(c, v0));
                li(c, t9, ld32(reg(c, t9) + 8u));
                c.budget -= 10;
                st32(sp0 + 264u, 0u); VCALL(0x00363604u);
                c.r[v0].sd[0] = sx(f32(1.0f));
                li(c, a0, sp0 + 112u);
                st32(sp0 + 244u, c.f[0]);
                st32(sp0 + 252u, reg(c, v0));
                st32(sp0 + 240u, 0u);
                c.budget -= 7;
                st32(sp0 + 248u, 0u); CALL(fn::object_set_identity_return_self_0017BD90, 0x00363620u);
                c.budget -= 2;
                li(c, a0, sp0 + 112u); CALL(fn::identity_return_self_00198E70, 0x00363628u);
                li(c, a0, sp0 + 112u);
                c.budget -= 3;
                li(c, a1, sp0 + 240u); CALL(fn::mat4_build_from_angles_a_003229D0, 0x00363634u);
                li(c, a0, sp0 + 48u);
                li(c, a1, sp0 + 112u);
                c.budget -= 4;
                li(c, a2, sp0 + 272u); CALL(fn::math_matrix_multiply_twice_in_place_00198E10, 0x00363644u);
                li(c, a0, sp0 + 272u);
                c.budget -= 3;
                li(c, a1, sp0 + 48u); CALL(fn::mat4_copy_plain_00159920, 0x00363650u);
                c.budget -= 2;
                li(c, a0, sp0 + 176u); CALL(fn::mat4_set_identity_00322CE0, 0x00363658u);
                c.budget -= 2;
                li(c, a0, sp0 + 176u); CALL(fn::mat4_set_identity_00322CE0, 0x00363660u);
                c.r[v0].sd[0] = sx(f32(10.0f));
                li(c, a0, sp0 + 272u);
                st32(sp0 + 176u, reg(c, v0));
                c.r[a1].d[0] = c.r[a0].d[0];
                st32(sp0 + 196u, reg(c, v0));
                li(c, a2, sp0 + 176u);
                c.budget -= 8;
                st32(sp0 + 216u, reg(c, v0)); CALL(fn::multiply_matrices_with_interrupts_off_001063A0, 0x00363680u);
                ld128(align16(sp0 + 256u), c.r[v1]);
                ld128(align16(sp0 + 272u), c.r[v0]);
                st128(align16(sp0 + 320u), c.r[v1]);
                li(c, v1, ld32(reg(c, s0) + escena_menu_giratoria::modelo));
                st128(align16(reg(c, v1) + modelo_con_movimiento::nodo_raiz), c.r[v0]);
                li(c, a0, reg(c, v1) + modelo_con_movimiento::nodo_raiz);
                ld128(align16(sp0 + 288u), c.r[v0]);
                st128(align16(reg(c, v1) + modelo_con_movimiento::matriz_nodo_fila_1), c.r[v0]);
                ld128(align16(sp0 + 304u), c.r[v0]);
                st128(align16(reg(c, v1) + modelo_con_movimiento::matriz_nodo_fila_2), c.r[v0]);
                ld128(align16(sp0 + 320u), c.r[v0]);
                c.budget -= 13;
                st128(align16(reg(c, v1) + modelo_con_movimiento::posicion_nodo), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x003636B4u);
                c.budget -= 2;
            }
        }
    } else {
        li(c, a0, ld32(reg(c, s0) + escena_menu_giratoria::modelo));
        li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
        li(c, t9, ld32(reg(c, t9) + 28u));
        c.budget -= 5;
        VCALL(0x00363710u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.r[ra].d[0] = ld64(sp0 + 32u);
            c.budget -= 1;
            c.f[20] = ld32(sp0);
            ld128(align16(sp0 + 16u), c.r[s0]);
            c.budget -= 4;
            RETURN_FRAME(336);
        }
        li(c, v0, ld32(reg(c, s0) + 92u));
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            li(c, v0, ld32(reg(c, s0) + 88u));
            li(c, a0, ld32(reg(c, v0) + 560u));
            c.budget -= 4;
            li(c, a1, ld32(reg(c, s0) + escena_menu_giratoria::lista_nodos)); CALL(fn::pointer_array_find_and_remove_00321AA0, 0x00363734u);
        }
        li(c, a0, ld32(reg(c, s0) + escena_menu_giratoria::arreglo_buffers_textura));
        c.r[a1].sd[0] = sx(0x00150000u);
        c.budget -= 4;
        li(c, a1, reg(c, a1) - 10080u); CALL(fn::destroy_new_array_00101F90, 0x00363744u);
        st32(reg(c, s0) + escena_menu_giratoria::arreglo_buffers_textura, 0u);
        c.r[a1].sd[0] = sx(0x00150000u);
        li(c, a0, ld32(reg(c, s0) + escena_menu_giratoria::arreglo_texturas));
        c.budget -= 5;
        li(c, a1, reg(c, a1) - 10912u); CALL(fn::destroy_new_array_00101F90, 0x00363758u);
        st32(reg(c, s0) + escena_menu_giratoria::arreglo_texturas, 0u);
        li(c, a0, ld32(reg(c, s0) + escena_menu_giratoria::modelo));
        c.budget -= 4;
        if (c.r[a0].d[0] != 0ull) {
            li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
            li(c, t9, ld32(reg(c, t9) + 8u));
            c.budget -= 4;
            li(c, a1, 1u); VCALL(0x00363778u);
        }
        st32(reg(c, s0) + escena_menu_giratoria::modelo, 0u);
        li(c, a0, ld32(reg(c, s0) + escena_menu_giratoria::peticion_archivo));
        c.budget -= 4;
        if (c.r[a0].d[0] != 0ull) {
            li(c, t9, ld32(reg(c, a0) + 16u));
            li(c, t9, ld32(reg(c, t9) + 8u));
            c.budget -= 4;
            li(c, a1, 1u); VCALL(0x00363798u);
        }
        st32(reg(c, s0) + escena_menu_giratoria::peticion_archivo, 0u);
        li(c, a0, ld32(reg(c, s0) + escena_menu_giratoria::lista_nodos));
        c.budget -= 4;
        if (c.r[a0].d[0] != 0ull) {
            li(c, t9, ld32(reg(c, a0) + 144u));
            li(c, t9, ld32(reg(c, t9) + 8u));
            c.budget -= 4;
            li(c, a1, 1u); VCALL(0x003637B8u);
        }
        st32(reg(c, s0) + escena_menu_giratoria::lista_nodos, 0u);
        c.r[a0].d[0] = c.r[s0].d[0];
        st32(reg(c, s0) + 88u, 0u);
        c.budget -= 5;
        st32(reg(c, s0) + 92u, 0u); CALL(fn::call_136980_if_set_then_136cf0_00136940, 0x003637CCu);
        c.r[v1].d[0] = ld16(reg(c, s0));
        li(c, v1, reg(c, v1) + 1u);
        st16(reg(c, s0), u16(reg(c, v1)));
        c.budget -= 3;
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 32u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 4;
    RETURN_FRAME(336);
L_00363830:;
    li(c, a0, ld32(reg(c, s0) + escena_menu_giratoria::modelo));
    li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 5;
    li(c, a1, ld32(reg(c, s0) + escena_menu_giratoria::lista_nodos)); VCALL(0x00363844u);
    c.r[v1].d[0] = ld16(reg(c, s0));
    c.budget -= 1;
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 3;
    st16(reg(c, s0), u16(reg(c, v1)));
    YIELD_AT(0x003637D8u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 32u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 4;
    RETURN_FRAME(336);
}

// FUN_00363870: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 1063A0, 11D2A0, 13D0A0, 14CD50, 14D7B0, 1500E0, 153FE0, 154D40, 3189D0, 31A180, 31A290, 31C550, 321C40, 321E50, 322CE0; 6 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_scene_construct_models_and_textures_00363870(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 256u); sp0 = reg(c, sp);
    st64(sp0 + 96u, c.r[ra].d[0]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a2].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    st32(reg(c, a0) + 88u, reg(c, a3));
    st32(reg(c, a0) + 92u, reg(c, t0));
    c.budget -= 15;
    c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::lazy_start_0013D0A0, 0x003638ACu);
    c.budget -= 2;
    li(c, a0, 36u); CALL(fn::operator_new_00100590, 0x003638B4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::file_request_construct_00154D40, 0x00363A2Cu);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22960u);
            st32(reg(c, s2) + peticion_archivo::tabla_virtual, reg(c, v0));
            st32(reg(c, s2) + 20u, 0u);
            st32(reg(c, s2) + 24u, 0u);
            st32(reg(c, s2) + 28u, 0u);
            st16(reg(c, s2) + 32u, u16(0u));
            c.budget -= 9;
            st16(reg(c, s2) + 34u, u16(0u));
            YIELD_AT(0x003638BCu);
        }
    }
    st32(reg(c, s4) + escena_menu_giratoria::peticion_archivo, reg(c, s2));
    li(c, a0, ld32(reg(c, s4) + escena_menu_giratoria::peticion_archivo));
    c.budget -= 4;
    c.r[a1].d[0] = c.r[s5].d[0]; CALL(fn::request_bind_header_00153FE0, 0x003638CCu);
    c.budget -= 2;
    li(c, a0, 960u); CALL(fn::operator_new_00100590, 0x003638D4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (!t) {
            c.r[a0].d[0] = c.r[s2].d[0];
            c.budget -= 3;
            li(c, a1, 1u); CALL(fn::model_full_construct_with_motion_slot_001500E0, 0x003638E8u);
        }
    }
    st32(reg(c, s4) + escena_menu_giratoria::modelo, reg(c, s2));
    c.r[a1].d[0] = c.r[s3].d[0];
    li(c, a0, ld32(reg(c, s4) + escena_menu_giratoria::modelo));
    li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 116u));
    c.budget -= 7;
    li(c, a2, 1u); VCALL(0x00363904u);
    li(c, v0, ld32(reg(c, s4) + escena_menu_giratoria::modelo));
    li(c, v1, 2u);
    c.r[s3].d[0] = 0ull;
    li(c, v0, ld32(reg(c, v0) + modelo_con_movimiento::puntero_base_virtual));
    st32(reg(c, v0) + 4u, reg(c, v1));
    li(c, v0, ld32(reg(c, s4) + escena_menu_giratoria::peticion_archivo));
    c.r[s2].d[0] = ld16(reg(c, v0) + 32u);
    li(c, v0, reg(c, s2) << 6);
    c.budget -= 10;
    li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x0036392Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (!t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[a2].sd[0] = sx(0x00150000u);
            li(c, s3, 1u);
            c.r[a0].d[0] = c.r[s1].d[0];
            li(c, a1, reg(c, a1) - 10816u);
            li(c, a2, reg(c, a2) - 10912u);
            li(c, a3, 64u);
            c.budget -= 9;
            c.r[t0].d[0] = c.r[s2].d[0]; CALL(fn::construct_new_array_001022A0, 0x00363958u);
            c.r[s1].d[0] = c.r[v0].d[0];
            c.budget -= 1;
        }
    }
    st32(reg(c, s4) + escena_menu_giratoria::arreglo_texturas, reg(c, s1));
    li(c, v0, reg(c, s2) << 4);
    c.r[s1].d[0] = 0ull;
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x00363970u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[a2].sd[0] = sx(0x00150000u);
            li(c, s1, 1u);
            c.r[a0].d[0] = c.r[s0].d[0];
            li(c, a1, reg(c, a1) - 9920u);
            li(c, a2, reg(c, a2) - 10080u);
            li(c, a3, 16u);
            c.budget -= 9;
            c.r[t0].d[0] = c.r[s2].d[0]; CALL(fn::construct_new_array_001022A0, 0x00363A74u);
            c.budget -= 2;
            c.r[s0].d[0] = c.r[v0].d[0];
            YIELD_AT(0x00363978u);
        }
    }
    c.r[s5].d[0] = c.r[s2].d[0] & 65535ull;
    st32(reg(c, s4) + escena_menu_giratoria::arreglo_buffers_textura, reg(c, s0));
    c.r[at].d[0] = 0ll < c.r[s5].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s3].d[0] = 0ull;
        if (!t) {
            c.r[s2].d[0] = 0ull;
            c.r[s1].d[0] = 0ull;
            c.r[s0].d[0] = 0ull;
            c.budget -= 3;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s4) + escena_menu_giratoria::arreglo_buffers_textura));
                li(c, a1, 256u);
                c.r[a2].d[0] = c.r[a1].d[0];
                c.r[a3].d[0] = 0ull;
                li(c, t0, 1u);
                c.budget -= 7;
                li(c, a0, reg(c, v0) + reg(c, s2)); CALL(fn::texture_pair_create_buffers_0014D7B0, 0x003639B4u);
                li(c, v1, ld32(reg(c, s4) + escena_menu_giratoria::arreglo_texturas));
                c.r[a3].d[0] = c.r[s3].d[0];
                li(c, a2, ld32(reg(c, s4) + escena_menu_giratoria::peticion_archivo));
                c.r[t0].d[0] = 0ull;
                li(c, v0, ld32(reg(c, s4) + escena_menu_giratoria::arreglo_buffers_textura));
                li(c, a0, reg(c, v1) + reg(c, s0));
                li(c, a1, ld32(reg(c, a2) + 20u));
                li(c, v1, ld32(reg(c, a2) + 24u));
                li(c, a2, reg(c, v0) + reg(c, s2));
                li(c, v0, reg(c, a1) + reg(c, s1));
                li(c, v0, ld32(reg(c, v0)));
                c.budget -= 13;
                li(c, a1, reg(c, v1) + reg(c, v0)); CALL(fn::texture_setup_from_tim_header_0014CD50, 0x003639E8u);
                li(c, a0, ld32(reg(c, s4) + escena_menu_giratoria::modelo));
                c.r[a2].d[0] = c.r[s3].d[0] & 65535ull;
                li(c, v0, ld32(reg(c, s4) + escena_menu_giratoria::arreglo_texturas));
                li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
                li(c, t9, ld32(reg(c, t9) + 32u));
                c.budget -= 7;
                li(c, a1, reg(c, v0) + reg(c, s0)); VCALL(0x00363A04u);
                li(c, s3, reg(c, s3) + 1u);
                li(c, s2, reg(c, s2) + 16u);
                c.r[v0].d[0] = c.r[s3].sd[0] < c.r[s5].sd[0] ? 1ull : 0ull;
                li(c, s1, reg(c, s1) + 4u);
                c.budget -= 6;
                again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 64u);
                if (again) { YIELD_AT(0x00363998u); }
            } while (again); }
            c.budget -= 2;
            li(c, a0, sp0 + 192u);
        } else {
            li(c, a0, sp0 + 192u);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    CALL(fn::mat4_set_identity_00322CE0, 0x00363A88u);
    c.budget -= 2;
    li(c, a0, sp0 + 112u); CALL(fn::mat4_set_identity_00322CE0, 0x00363A90u);
    c.budget -= 2;
    li(c, a0, sp0 + 112u); CALL(fn::mat4_set_identity_00322CE0, 0x00363A98u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a0, sp0 + 192u);
    st32(sp0 + 112u, reg(c, v0));
    c.r[a1].d[0] = c.r[a0].d[0];
    st32(sp0 + 132u, reg(c, v0));
    li(c, a2, sp0 + 112u);
    c.budget -= 8;
    st32(sp0 + 152u, reg(c, v0)); CALL(fn::multiply_matrices_with_interrupts_off_001063A0, 0x00363AB8u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 176u, 0u);
    st32(sp0 + 188u, reg(c, v0));
    st32(sp0 + 180u, 0u);
    st32(sp0 + 184u, 0u);
    ld128(align16(sp0 + 176u), c.r[v1]);
    ld128(align16(sp0 + 192u), c.r[v0]);
    st128(align16(sp0 + 240u), c.r[v1]);
    li(c, v1, ld32(reg(c, s4) + escena_menu_giratoria::modelo));
    st128(align16(reg(c, v1) + modelo_con_movimiento::nodo_raiz), c.r[v0]);
    li(c, a0, reg(c, v1) + modelo_con_movimiento::nodo_raiz);
    ld128(align16(sp0 + 208u), c.r[v0]);
    st128(align16(reg(c, v1) + modelo_con_movimiento::matriz_nodo_fila_1), c.r[v0]);
    ld128(align16(sp0 + 224u), c.r[v0]);
    st128(align16(reg(c, v1) + modelo_con_movimiento::matriz_nodo_fila_2), c.r[v0]);
    ld128(align16(sp0 + 240u), c.r[v0]);
    c.budget -= 18;
    st128(align16(reg(c, v1) + modelo_con_movimiento::posicion_nodo), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00363B00u);
    li(c, a0, ld32(reg(c, s4) + escena_menu_giratoria::modelo));
    li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 48u));
    c.budget -= 5;
    li(c, a1, 128u); VCALL(0x00363B14u);
    li(c, a1, ld32(reg(c, s4) + 92u));
    c.budget -= 3;
    { const bool t = c.r[a1].d[0] == 0ull;  if (t) { goto L_00363B88; } }
    li(c, a0, ld32(reg(c, s4) + escena_menu_giratoria::modelo));
    li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 20u));
    c.budget -= 5;
    c.r[a2].d[0] = 0ull; VCALL(0x00363B34u);
    c.f[12] = ld32(reg(c, gp) - 29708u);
    c.budget -= 1;
L_00363B38:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 7;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x00363C3Cu);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        YIELD_AT(0x00363B70u);
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x00363C64u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            YIELD_AT(0x00363B70u);
        }
    }
    li(c, t9, ld32(reg(c, s4) + escena_menu_giratoria::tabla_virtual_incrustada));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s4) + escena_menu_giratoria::angulo_giro); VCALL(0x00363B80u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 96u);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 8;
    RETURN_FRAME(256);
L_00363B88:;
    c.budget -= 2;
    li(c, a0, 496u); CALL(fn::operator_new_00100590, 0x00363B90u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            li(c, a1, 100u);
            c.r[a0].d[0] = c.r[s1].d[0];
            c.r[a2].d[0] = c.r[a1].d[0];
            c.budget -= 5;
            c.r[a3].d[0] = c.r[a1].d[0]; CALL(fn::layer_owner_construct_with_three_lists_0031A290, 0x00363BE4u);
            li(c, s0, reg(c, s1) + duenio_lista_nodos::bloque_lista_incrustado);
            li(c, a1, 16u);
            li(c, a0, reg(c, s0) + 4u);
            c.r[a2].d[0] = 0ull;
            c.budget -= 6;
            st32(reg(c, s1) + duenio_lista_nodos::bloque_lista_incrustado, reg(c, a0)); CALL(fn::pointer_array_construct_with_capacity_00321E50, 0x00363BFCu);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + 32u); CALL(fn::set_table_then_calls_0031C550, 0x00363C04u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            st32(reg(c, s0) + 240u, reg(c, s0));
            li(c, v0, reg(c, v0) - 27056u);
            c.r[a0].d[0] = c.r[s1].d[0];
            st32(reg(c, s1) + duenio_lista_nodos::tabla_virtual, reg(c, v0));
            c.budget -= 7;
            li(c, a1, reg(c, s1) + duenio_lista_nodos::objeto_incrustado_enlazado); CALL(fn::set_pointer_236_update_flag_0031A180, 0x00363C20u);
            c.budget -= 2;
            st32(reg(c, s4) + escena_menu_giratoria::lista_nodos, reg(c, s1));
            YIELD_AT(0x00363B9Cu);
        } else {
            st32(reg(c, s4) + escena_menu_giratoria::lista_nodos, reg(c, s1));
            c.budget -= 1;
        }
    }
    li(c, a0, ld32(reg(c, s4) + escena_menu_giratoria::modelo));
    li(c, a1, ld32(reg(c, s4) + escena_menu_giratoria::lista_nodos));
    li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 20u));
    c.budget -= 6;
    c.r[a2].d[0] = 0ull; VCALL(0x00363BB4u);
    li(c, v0, ld32(reg(c, s4) + 88u));
    li(c, a0, ld32(reg(c, v0) + 560u));
    li(c, a2, ld32(reg(c, a0) + 16u));
    c.budget -= 5;
    li(c, a1, ld32(reg(c, s4) + escena_menu_giratoria::lista_nodos)); CALL(fn::pointer_array_insert_at_index_00321C40, 0x00363BC8u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.f[12] = ld32(reg(c, gp) - 29708u);  if (t) { YIELD_AT(0x00363B38u); goto L_00363B38; } }
}

// FUN_00363E30: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 1063A0, 11D2A0, 135C90, 1363C0, 136940, 13B1E0, 13D0A0, 13EE30, 14C240, 14C5F0, 14CD50, 14D5C0, 14D7B0, 14D940, 14E880, 153FE0, 154D40, 1597F0, 159920, 15F010, 17BD90, 198E10, 198E70, 1AF5B0, 1D8D30, 3189D0, 31A180, 31A290, 31C550, 321A30, 321C40, 321E50, 3229D0, 322CE0, 364F40, 365590, 365BE0; 19 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_3d_scene_screen_update_00363E30(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 800u); sp0 = reg(c, sp);
    li(c, v1, 1001u);
    st64(sp0 + 160u, c.r[ra].d[0]);
    st128(align16(sp0 + 144u), c.r[s8]);
    st128(align16(sp0 + 128u), c.r[s7]);
    st128(align16(sp0 + 112u), c.r[s6]);
    st128(align16(sp0 + 96u), c.r[s5]);
    st128(align16(sp0 + 80u), c.r[s4]);
    st128(align16(sp0 + 64u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0, c.f[20]);
    c.r[a0].d[0] = ld16(reg(c, a0));
    c.budget -= 17;
    { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00364AC8; } }
    li(c, v1, 1000u);
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00364A44; } }
    li(c, v1, 110u);
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_003649A0; } }
    li(c, v1, 100u);
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_003647E4; } }
    li(c, v1, 1u);
    c.budget -= 3;
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        li(c, v1, ld32(reg(c, s4) + 60u));
        c.r[v0].sd[0] = sx(f32(100.0f));
        c.f[0] = reg(c, v0);
        c.f[1] = ld32(reg(c, v1) + 28u);
        c.f[1] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32(reg(c, s4) + escena_menu_camara::posicion_camara + 8u, c.f[1]);
        st32(reg(c, s4) + escena_menu_camara::objetivo_camara + 8u, c.f[0]);
        li(c, v1, ld32(reg(c, s4) + 60u));
        ld128(align16(reg(c, s4) + escena_menu_camara::posicion_camara), c.r[v0]);
        li(c, v1, ld32(reg(c, v1) + 12u));
        st128(align16(reg(c, v1) + 800u), c.r[v0]);
        li(c, a0, reg(c, v1) + 784u);
        ld128(align16(reg(c, s4) + escena_menu_camara::objetivo_camara), c.r[v0]);
        st128(align16(reg(c, v1) + 816u), c.r[v0]);
        c.budget -= 17;
        st32(reg(c, v1) + 832u, 0u); CALL(fn::camera_rig_look_at_001597F0, 0x003647D4u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s4].d[0]; CALL(fn::menu_scene_animate_nodes_until_finished_00364F40, 0x003647DCu);
        c.budget -= 2;
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 160u);
        c.f[20] = ld32(sp0);
        ld128(align16(sp0 + 144u), c.r[s8]);
        ld128(align16(sp0 + 128u), c.r[s7]);
        ld128(align16(sp0 + 112u), c.r[s6]);
        ld128(align16(sp0 + 96u), c.r[s5]);
        ld128(align16(sp0 + 80u), c.r[s4]);
        ld128(align16(sp0 + 64u), c.r[s3]);
        ld128(align16(sp0 + 48u), c.r[s2]);
        ld128(align16(sp0 + 32u), c.r[s1]);
        ld128(align16(sp0 + 16u), c.r[s0]);
        c.budget -= 12;
        RETURN_FRAME(800);
    }
    c.budget -= 2;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 160u);
        c.f[20] = ld32(sp0);
        ld128(align16(sp0 + 144u), c.r[s8]);
        ld128(align16(sp0 + 128u), c.r[s7]);
        ld128(align16(sp0 + 112u), c.r[s6]);
        ld128(align16(sp0 + 96u), c.r[s5]);
        ld128(align16(sp0 + 80u), c.r[s4]);
        ld128(align16(sp0 + 64u), c.r[s3]);
        ld128(align16(sp0 + 48u), c.r[s2]);
        ld128(align16(sp0 + 32u), c.r[s1]);
        ld128(align16(sp0 + 16u), c.r[s0]);
        c.budget -= 12;
        RETURN_FRAME(800);
    }
    c.r[s1].sd[0] = sx(0x00480000u);
    c.r[s2].d[0] = 0ull;
    li(c, s1, reg(c, s1) - 23584u);
    li(c, s0, sp0 + 784u);
    c.budget -= 4;
    { bool again;
    do {
        li(c, v1, ld32(reg(c, s4) + 60u));
        li(c, v0, ld32(reg(c, s1)));
        li(c, a1, ld32(reg(c, v1)));
        li(c, a0, reg(c, v0) << 2);
        li(c, v1, ld32(reg(c, a1) + 20u));
        li(c, v0, ld32(reg(c, a1) + 24u));
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, ld32(reg(c, v1)));
        li(c, v0, reg(c, v0) + reg(c, v1));
        st32(reg(c, s0), reg(c, v0));
        c.budget -= 12;
        li(c, a0, ld32(reg(c, s0))); CALL(fn::lazy_start_0013D0A0, 0x00363EF4u);
        li(c, s2, reg(c, s2) + 1u);
        li(c, s1, reg(c, s1) + 4u);
        c.r[v0].d[0] = c.r[s2].sd[0] < 4ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { YIELD_AT(0x00363EC4u); }
    } while (again); }
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.r[v0].sd[0] = sx(f32(100.0f));
    st32(sp0 + 576u, 0u);
    c.f[0] = reg(c, v0);
    st32(sp0 + 580u, 0u);
    st32(sp0 + 584u, 0u);
    st32(sp0 + 588u, reg(c, v1));
    st32(sp0 + 572u, reg(c, v1));
    ld128(align16(sp0 + 576u), c.r[v1]);
    st32(sp0 + 560u, 0u);
    st32(sp0 + 564u, 0u);
    st32(sp0 + 568u, 0u);
    ld128(align16(sp0 + 560u), c.r[v0]);
    st128(align16(reg(c, s4) + escena_menu_camara::posicion_camara), c.r[v1]);
    st128(align16(reg(c, s4) + escena_menu_camara::objetivo_camara), c.r[v0]);
    li(c, v0, ld32(reg(c, s4) + 60u));
    c.f[1] = ld32(reg(c, v0) + 28u);
    c.f[1] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, s4) + escena_menu_camara::posicion_camara + 8u, c.f[1]);
    st32(reg(c, s4) + escena_menu_camara::objetivo_camara + 8u, c.f[0]);
    li(c, v1, ld32(reg(c, s4) + 60u));
    ld128(align16(reg(c, s4) + escena_menu_camara::posicion_camara), c.r[v0]);
    li(c, v1, ld32(reg(c, v1) + 12u));
    st128(align16(reg(c, v1) + 800u), c.r[v0]);
    li(c, a0, reg(c, v1) + 784u);
    ld128(align16(reg(c, s4) + escena_menu_camara::objetivo_camara), c.r[v0]);
    st128(align16(reg(c, v1) + 816u), c.r[v0]);
    c.budget -= 30;
    st32(reg(c, v1) + 832u, 0u); CALL(fn::camera_rig_look_at_001597F0, 0x00363F80u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x00363F88u);
    li(c, v1, ld32(reg(c, v0) + juego::camara_principal));
    ld128(align16(reg(c, s4) + escena_menu_camara::posicion_camara), c.r[v0]);
    li(c, a0, reg(c, v1) + camara::controlador);
    st128(align16(reg(c, v1) + camara::controlador + controlador_camara::ojo), c.r[v0]);
    ld128(align16(reg(c, s4) + escena_menu_camara::objetivo_camara), c.r[v0]);
    st128(align16(reg(c, v1) + camara::controlador + controlador_camara::objetivo), c.r[v0]);
    c.budget -= 8;
    st32(reg(c, v1) + camara::controlador + controlador_camara::giro, 0u); CALL(fn::camera_rig_look_at_001597F0, 0x00363FA8u);
    c.budget -= 2;
    li(c, a0, 16u); CALL(fn::operator_new_00100590, 0x00363FB0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_0014D940, 0x00363FC0u);
        }
    }
    st32(reg(c, s4) + 96u, reg(c, s0));
    li(c, a1, 256u);
    li(c, a0, ld32(reg(c, s4) + 96u));
    c.r[a2].d[0] = c.r[a1].d[0];
    c.r[a3].d[0] = 0ull;
    c.budget -= 7;
    li(c, t0, 1u); CALL(fn::texture_pair_create_buffers_0014D7B0, 0x00363FDCu);
    c.budget -= 2;
    li(c, a0, 64u); CALL(fn::operator_new_00100590, 0x00363FE4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::texture_construct_0014D5C0, 0x00363FF4u);
        }
    }
    st32(reg(c, s4) + escena_menu_camara::posicion_modelo + 16u, reg(c, s0));
    c.r[a3].d[0] = 0ull;
    li(c, v0, ld32(reg(c, s4) + 60u));
    c.budget -= 3;
    c.r[t0].d[0] = 0ull;
    li(c, a0, ld32(reg(c, s4) + escena_menu_camara::posicion_modelo + 16u));
    li(c, a2, ld32(reg(c, s4) + 96u));
    li(c, v0, ld32(reg(c, v0)));
    li(c, v1, ld32(reg(c, v0) + 20u));
    li(c, v0, ld32(reg(c, v0) + 24u));
    li(c, v1, ld32(reg(c, v1) + 16u));
    c.budget -= 9;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::texture_setup_from_tim_header_0014CD50, 0x00364024u);
    c.budget -= 2;
    li(c, a0, 496u); CALL(fn::operator_new_00100590, 0x0036402Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            li(c, a1, 100u);
            c.r[a0].d[0] = c.r[s1].d[0];
            c.r[a2].d[0] = c.r[a1].d[0];
            c.budget -= 5;
            c.r[a3].d[0] = c.r[a1].d[0]; CALL(fn::layer_owner_construct_with_three_lists_0031A290, 0x00364BB8u);
            li(c, s0, reg(c, s1) + duenio_lista_nodos::bloque_lista_incrustado);
            li(c, a1, 16u);
            li(c, a0, reg(c, s0) + 4u);
            c.r[a2].d[0] = 0ull;
            c.budget -= 6;
            st32(reg(c, s1) + duenio_lista_nodos::bloque_lista_incrustado, reg(c, a0)); CALL(fn::pointer_array_construct_with_capacity_00321E50, 0x00364BD0u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + 32u); CALL(fn::set_table_then_calls_0031C550, 0x00364BD8u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            st32(reg(c, s0) + 240u, reg(c, s0));
            li(c, v0, reg(c, v0) - 27056u);
            c.r[a0].d[0] = c.r[s1].d[0];
            st32(reg(c, s1) + duenio_lista_nodos::tabla_virtual, reg(c, v0));
            c.budget -= 7;
            li(c, a1, reg(c, s1) + duenio_lista_nodos::objeto_incrustado_enlazado); CALL(fn::set_pointer_236_update_flag_0031A180, 0x00364BF4u);
            c.budget -= 2;
            st32(reg(c, s4) + 100u, reg(c, s1));
            YIELD_AT(0x00364038u);
        } else {
            st32(reg(c, s4) + 100u, reg(c, s1));
            c.budget -= 1;
        }
    }
    li(c, v0, ld32(reg(c, s4) + 60u));
    li(c, v0, ld32(reg(c, v0) + 12u));
    li(c, a0, ld32(reg(c, v0) + 560u));
    li(c, a2, ld32(reg(c, a0) + 16u));
    c.budget -= 6;
    li(c, a1, ld32(reg(c, s4) + 100u)); CALL(fn::pointer_array_insert_at_index_00321C40, 0x00364050u);
    c.r[s3].d[0] = 0ull;
    c.r[s2].d[0] = c.r[s4].d[0];
    c.r[s1].d[0] = c.r[s4].d[0];
    c.r[s0].d[0] = c.r[s4].d[0];
    li(c, s6, sp0 + 644u);
    li(c, s7, sp0 + 648u);
    li(c, s8, sp0 + 652u);
    c.budget -= 7;
L_0036406C:;
    c.budget -= 2;
    li(c, a0, 768u); CALL(fn::operator_new_00100590, 0x00364074u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s5].d[0] = c.r[v0].d[0];
        if (!t) {
            c.r[a0].d[0] = c.r[s5].d[0];
            c.budget -= 3;
            li(c, a1, 1u); CALL(fn::model_instance_construct_with_members_0014E880, 0x00364088u);
        }
    }
    li(c, v0, 10u);
    st32(reg(c, s2) + 148u, reg(c, s5));
    mmi::div(c, 0, reg(c, s3), reg(c, v0));
    c.r[v1].d[0] = c.hi.d[0];
    li(c, a0, ld32(reg(c, s2) + 148u));
    c.r[v0].sd[0] = sx(0x00480000u);
    li(c, a2, 1u);
    li(c, v0, reg(c, v0) - 23568u);
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v0, ld32(reg(c, v0)));
    li(c, t9, ld32(reg(c, a0) + 12u));
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, v0) + sp0);
    li(c, t9, ld32(reg(c, t9) + 12u));
    li(c, a1, ld32(reg(c, v0) + 784u));
    c.budget -= 18;
    c.r[a3].d[0] = c.r[a2].d[0]; VCALL(0x003640D0u);
    c.budget -= 2;
    CALL(fn::random_next_mt19937_001AF5B0, 0x003640D8u);
    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.f[0] = ld32(reg(c, gp) - 29732u);
        c.budget -= 3;
        st32(reg(c, s1) + 480u, c.f[0]);
    } else {
        c.f[0] = ld32(reg(c, gp) - 29728u);
        st32(reg(c, s1) + 480u, c.f[0]);
        c.budget -= 2;
    }
    c.budget -= 2;
    CALL(fn::random_next_mt19937_001AF5B0, 0x00364100u);
    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.f[0] = ld32(reg(c, gp) - 29724u);
        c.budget -= 3;
        st32(reg(c, s1) + 484u, c.f[0]);
    } else {
        c.f[0] = ld32(reg(c, gp) - 29720u);
        st32(reg(c, s1) + 484u, c.f[0]);
        c.budget -= 2;
    }
    c.f[0] = ld32(reg(c, gp) - 29716u);
    c.budget -= 3;
    st32(reg(c, s1) + 488u, c.f[0]); CALL(fn::random_next_mt19937_001AF5B0, 0x0036412Cu);
    li(c, v1, 314u);
    mmi::divu(c, 0, reg(c, v0), reg(c, v1));
    c.r[v0].d[0] = c.hi.d[0];
    c.budget -= 5;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[2] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[2] = fp::cvt_s_w(c.f[0]);
        c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[2]);
        c.budget -= 7;
    }
    c.r[v1].sd[0] = sx(0x3C230000u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v1].d[0] = c.r[v1].d[0] | 55050ull;  // = 0.01f
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[0] = reg(c, v1);
    c.f[1] = reg(c, v0);
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[2]);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 11;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x00364C10u);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        YIELD_AT(0x003641B0u);
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00364C28; } }
    }
L_003641B0:;
    li(c, t9, ld32(reg(c, s0) + 1764u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 1760u); VCALL(0x003641C0u);
    c.budget -= 2;
    CALL(fn::random_next_mt19937_001AF5B0, 0x003641C8u);
    li(c, v1, 314u);
    mmi::divu(c, 0, reg(c, v0), reg(c, v1));
    c.r[v0].d[0] = c.hi.d[0];
    c.budget -= 5;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[2] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[2] = fp::cvt_s_w(c.f[0]);
        c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[2]);
        c.budget -= 7;
    }
    c.r[v1].sd[0] = sx(0x3C230000u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v1].d[0] = c.r[v1].d[0] | 55050ull;  // = 0.01f
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[0] = reg(c, v1);
    c.f[1] = reg(c, v0);
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[2]);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 11;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x00364C64u);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        YIELD_AT(0x00364250u);
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x00364C8Cu);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            YIELD_AT(0x00364250u);
        } else {
            c.budget -= 1;
        }
    }
    li(c, t9, ld32(reg(c, s0) + 1772u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 1768u); VCALL(0x00364260u);
    c.f[12] = ld32(reg(c, gp) - 29712u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x00364CB4u);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        YIELD_AT(0x003642A0u);
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x00364CDCu);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            YIELD_AT(0x003642A0u);
        } else {
            c.budget -= 1;
        }
    }
    li(c, t9, ld32(reg(c, s0) + 1780u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 1776u); VCALL(0x003642B0u);
    li(c, v1, ld32(reg(c, s2) + 148u));
    c.f[2] = ld32(reg(c, s0) + 1776u);
    c.f[1] = ld32(reg(c, s0) + 1768u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[0] = ld32(reg(c, s0) + 1760u);
    st32(reg(c, s8), reg(c, v0));
    li(c, v0, 0u - 5u);
    li(c, a0, ld32(reg(c, v1) + 4u));
    st32(reg(c, s7), c.f[2]);
    st32(reg(c, s6), c.f[1]);
    st32(sp0 + 640u, c.f[0]);
    ld128(align16(sp0 + 640u), c.r[v1]);
    st128(align16(reg(c, a0) + 176u), c.r[v1]);
    li(c, v1, ld32(reg(c, a0) + 140u));
    c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
    st32(reg(c, a0) + 140u, reg(c, v0));
    li(c, v0, ld32(reg(c, a0) + 140u));
    c.r[v0].d[0] = c.r[v0].d[0] | 1ull;
    c.budget -= 20;
    st32(reg(c, a0) + 140u, reg(c, v0)); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00364300u);
    c.r[a0].d[0] = c.r[s4].d[0];
    c.r[a1].d[0] = c.r[s3].d[0];
    c.budget -= 4;
    c.r[a2].d[0] = 0ull; CALL(fn::menu_compute_random_range_values_00365BE0, 0x00364310u);
    li(c, v1, ld32(reg(c, s2) + 148u));
    ld128(align16(reg(c, s1) + 3680u), c.r[v0]);
    li(c, a0, ld32(reg(c, v1) + 4u));
    st128(align16(reg(c, a0) + 192u), c.r[v0]);
    li(c, v0, ld32(reg(c, a0) + 140u));
    c.r[v0].d[0] = c.r[v0].d[0] | 1ull;
    c.budget -= 8;
    st32(reg(c, a0) + 140u, reg(c, v0)); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00364330u);
    li(c, v0, ld32(reg(c, s2) + 148u));
    c.r[a1].sd[0] = sx(0x00520000u);
    li(c, a0, ld32(reg(c, v0)));
    c.budget -= 5;
    li(c, a1, reg(c, a1) + 31472u); CALL(fn::call_001d8d30_00321c40_001D8D30, 0x00364344u);
    li(c, v0, ld32(reg(c, s2) + 148u));
    c.r[a1].sd[0] = sx(0x00520000u);
    li(c, a0, ld32(reg(c, v0)));
    c.budget -= 5;
    li(c, a1, reg(c, a1) + 31536u); CALL(fn::call_001d8d30_00321c40_001D8D30, 0x00364358u);
    li(c, v0, ld32(reg(c, s2) + 148u));
    li(c, a1, ld32(reg(c, s4) + escena_menu_camara::posicion_modelo + 16u));
    li(c, a0, ld32(reg(c, v0)));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull; VCALL(0x00364374u);
    li(c, v0, ld32(reg(c, s2) + 148u));
    li(c, a0, ld32(reg(c, v0)));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 44u));
    c.budget -= 6;
    li(c, a1, 64u); VCALL(0x0036438Cu);
    li(c, v0, ld32(reg(c, s2) + 148u));
    li(c, a0, ld32(reg(c, v0)));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 48u));
    c.budget -= 6;
    li(c, a1, 128u); VCALL(0x003643A4u);
    c.r[v0].sd[0] = sx(0x3DA30000u);
    c.r[a1].sd[0] = sx(f32(1.0f));
    c.r[v1].d[0] = c.r[v0].d[0] | 55050ull;  // = 0.08f
    li(c, a0, ld32(reg(c, s2) + 148u));
    li(c, v0, sp0 + 628u);
    st32(sp0 + 624u, reg(c, a1));
    st32(reg(c, v0), reg(c, a1));
    li(c, s3, reg(c, s3) + 1u);
    li(c, v0, sp0 + 632u);
    li(c, s1, reg(c, s1) + 16u);
    st32(reg(c, v0), reg(c, a1));
    li(c, s0, reg(c, s0) + 24u);
    li(c, v0, sp0 + 636u);
    st32(reg(c, v0), reg(c, a1));
    ld128(align16(sp0 + 624u), c.r[a1]);
    c.r[v0].d[0] = c.r[s3].sd[0] < 80ll ? 1ull : 0ull;
    li(c, a0, ld32(reg(c, a0) + 4u));
    st128(align16(reg(c, a0) + 224u), c.r[a1]);
    st32(reg(c, s2) + 4964u, reg(c, v1));
    c.budget -= 21;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s2, reg(c, s2) + 4u);  if (t) { YIELD_AT(0x0036406Cu); goto L_0036406C; } }
    c.budget -= 2;
    li(c, a0, 36u); CALL(fn::operator_new_00100590, 0x00364400u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::file_request_construct_00154D40, 0x00364CF8u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22960u);
            st32(reg(c, s3) + peticion_archivo::tabla_virtual, reg(c, v0));
            st32(reg(c, s3) + 20u, 0u);
            st32(reg(c, s3) + 24u, 0u);
            st32(reg(c, s3) + 28u, 0u);
            st16(reg(c, s3) + 32u, u16(0u));
            c.budget -= 9;
            st16(reg(c, s3) + 34u, u16(0u));
            YIELD_AT(0x00364408u);
        }
    }
    li(c, v0, ld32(reg(c, s4) + 60u));
    c.r[a0].d[0] = c.r[s3].d[0];
    li(c, v0, ld32(reg(c, v0)));
    li(c, v1, ld32(reg(c, v0) + 20u));
    li(c, v0, ld32(reg(c, v0) + 24u));
    li(c, v1, ld32(reg(c, v1) + 24u));
    c.budget -= 8;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::request_bind_header_00153FE0, 0x00364428u);
    c.r[s2].d[0] = 0ull;
    c.r[s1].d[0] = c.r[s4].d[0];
    c.r[s0].d[0] = 0ull;
    c.budget -= 3;
    { bool again;
    do {
        c.budget -= 2;
        li(c, a0, 64u); CALL(fn::operator_new_00100590, 0x0036443Cu);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[s5].d[0] = c.r[v0].d[0];
            if (!t) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::texture_construct_0014D5C0, 0x0036444Cu);
                c.budget -= 1;
            }
        }
        st32(reg(c, s1) + 104u, reg(c, s5));
        li(c, v1, ld32(reg(c, s3) + 20u));
        li(c, a3, reg(c, s2) + 1u);
        li(c, v0, ld32(reg(c, s3) + 24u));
        c.r[t0].d[0] = 0ull;
        li(c, a0, ld32(reg(c, s1) + 104u));
        li(c, a2, ld32(reg(c, s4) + 96u));
        li(c, v1, reg(c, v1) + reg(c, s0));
        li(c, v1, ld32(reg(c, v1)));
        c.budget -= 11;
        li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::texture_setup_from_tim_header_0014CD50, 0x0036447Cu);
        li(c, s2, reg(c, s2) + 1u);
        li(c, s1, reg(c, s1) + 4u);
        c.r[v0].d[0] = c.r[s2].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { YIELD_AT(0x00364434u); }
    } while (again); }
    c.budget -= 2;
    { const bool t = c.r[s3].d[0] == 0ull;  if (t) { goto L_00364D1C; } }
    li(c, t9, ld32(reg(c, s3) + 16u));
    c.r[a0].d[0] = c.r[s3].d[0];
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 5;
    li(c, a1, 1u); VCALL(0x003644ACu);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, a0, 768u);  if (t) { goto L_00364D20; } }
L_003644B8:;
    c.budget -= 2;
    li(c, a1, 1u); CALL(fn::model_instance_construct_with_members_0014E880, 0x003644C0u);
L_003644C0:;
    st32(reg(c, s4) + 112u, reg(c, s0));
    li(c, v0, ld32(reg(c, s4) + 60u));
    li(c, v0, ld32(reg(c, v0)));
    li(c, v1, ld32(reg(c, v0) + 20u));
    li(c, v0, ld32(reg(c, v0) + 24u));
    li(c, v1, ld32(reg(c, v1) + 20u));
    li(c, s0, reg(c, v0) + reg(c, v1));
    c.budget -= 9;
    c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::lazy_start_0013D0A0, 0x003644E4u);
    li(c, a0, ld32(reg(c, s4) + 112u));
    li(c, a2, 1u);
    c.r[a1].d[0] = c.r[s0].d[0];
    li(c, t9, ld32(reg(c, a0) + 12u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 7;
    c.r[a3].d[0] = c.r[a2].d[0]; VCALL(0x00364500u);
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s4].d[0];
    c.budget -= 2;
    { bool again;
    do {
        li(c, v0, ld32(reg(c, s4) + 112u));
        li(c, a1, ld32(reg(c, s0) + 104u));
        li(c, a0, ld32(reg(c, v0)));
        li(c, t9, ld32(reg(c, a0) + 276u));
        li(c, t9, ld32(reg(c, t9) + 32u));
        c.budget -= 7;
        c.r[a2].d[0] = c.r[s1].d[0] & 65535ull; VCALL(0x00364524u);
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { YIELD_AT(0x00364508u); }
    } while (again); }
    c.r[v0].sd[0] = sx(f32(10.0f));
    st32(sp0 + 608u, 0u);
    st32(sp0 + 612u, reg(c, v0));
    li(c, a0, sp0 + 720u);
    c.r[v0].sd[0] = sx(f32(80.0f));
    st32(sp0 + 616u, reg(c, v0));
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 620u, reg(c, v0));
    ld128(align16(sp0 + 608u), c.r[v0]);
    c.budget -= 11;
    st128(align16(reg(c, s4) + escena_menu_camara::posicion_modelo), c.r[v0]); CALL(fn::mat4_set_identity_00322CE0, 0x00364560u);
    c.budget -= 2;
    li(c, a0, sp0 + 496u); CALL(fn::mat4_set_identity_00322CE0, 0x00364568u);
    c.budget -= 2;
    li(c, a0, sp0 + 496u); CALL(fn::mat4_set_identity_00322CE0, 0x00364570u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a0, sp0 + 720u);
    st32(sp0 + 496u, reg(c, v0));
    c.r[a1].d[0] = c.r[a0].d[0];
    st32(sp0 + 516u, reg(c, v0));
    li(c, a2, sp0 + 496u);
    c.budget -= 8;
    st32(sp0 + 536u, reg(c, v0)); CALL(fn::multiply_matrices_with_interrupts_off_001063A0, 0x00364590u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a0, sp0 + 368u);
    st32(sp0 + 604u, reg(c, v0));
    st32(sp0 + 592u, 0u);
    st32(sp0 + 596u, 0u);
    c.budget -= 7;
    st32(sp0 + 600u, 0u); CALL(fn::object_set_identity_return_self_0017BD90, 0x003645ACu);
    c.budget -= 2;
    li(c, a0, sp0 + 368u); CALL(fn::identity_return_self_00198E70, 0x003645B4u);
    li(c, a0, sp0 + 368u);
    c.budget -= 3;
    li(c, a1, sp0 + 592u); CALL(fn::mat4_build_from_angles_a_003229D0, 0x003645C0u);
    li(c, a0, sp0 + 304u);
    li(c, a1, sp0 + 368u);
    c.budget -= 4;
    li(c, a2, sp0 + 720u); CALL(fn::math_matrix_multiply_twice_in_place_00198E10, 0x003645D0u);
    li(c, a0, sp0 + 720u);
    c.budget -= 3;
    li(c, a1, sp0 + 304u); CALL(fn::mat4_copy_plain_00159920, 0x003645DCu);
    ld128(align16(reg(c, s4) + escena_menu_camara::posicion_modelo), c.r[v1]);
    ld128(align16(sp0 + 720u), c.r[v0]);
    st128(align16(sp0 + 768u), c.r[v1]);
    li(c, v1, ld32(reg(c, s4) + 112u));
    li(c, a0, ld32(reg(c, v1) + 4u));
    st128(align16(reg(c, a0)), c.r[v0]);
    ld128(align16(sp0 + 736u), c.r[v0]);
    st128(align16(reg(c, a0) + 16u), c.r[v0]);
    ld128(align16(sp0 + 752u), c.r[v0]);
    st128(align16(reg(c, a0) + 32u), c.r[v0]);
    ld128(align16(sp0 + 768u), c.r[v0]);
    c.budget -= 13;
    st128(align16(reg(c, a0) + 48u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00364610u);
    li(c, v0, ld32(reg(c, s4) + 112u));
    c.r[a1].sd[0] = sx(0x00520000u);
    li(c, a0, ld32(reg(c, v0)));
    c.budget -= 5;
    li(c, a1, reg(c, a1) + 31472u); CALL(fn::call_001d8d30_00321c40_001D8D30, 0x00364624u);
    li(c, v0, ld32(reg(c, s4) + 112u));
    c.r[a1].sd[0] = sx(0x00520000u);
    li(c, a0, ld32(reg(c, v0)));
    c.budget -= 5;
    li(c, a1, reg(c, a1) + 31536u); CALL(fn::call_001d8d30_00321c40_001D8D30, 0x00364638u);
    li(c, a0, ld32(reg(c, s4) + 112u));
    li(c, a1, ld32(reg(c, s4) + 100u));
    li(c, t9, ld32(reg(c, a0) + 12u));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 6;
    c.r[a2].d[0] = 0ull; VCALL(0x00364650u);
    c.budget -= 2;
    li(c, a0, 64u); CALL(fn::operator_new_00100590, 0x00364658u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::texture_construct_0014D5C0, 0x00364668u);
        }
    }
    st32(reg(c, s4) + 468u, reg(c, s0));
    li(c, a3, 0u - 1u);
    li(c, v1, ld32(reg(c, s4) + 60u));
    c.r[t0].d[0] = 0ull;
    li(c, a0, ld32(reg(c, s4) + 468u));
    li(c, v0, ld32(reg(c, v1) + 4u));
    li(c, a2, ld32(reg(c, v1) + 8u));
    li(c, v1, ld32(reg(c, v0) + 20u));
    li(c, v0, ld32(reg(c, v0) + 24u));
    li(c, v1, ld32(reg(c, v1) + 20u));
    c.budget -= 12;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::texture_setup_from_tim_header_0014CD50, 0x00364698u);
    c.r[v0].sd[0] = sx(0x00480000u);
    c.r[s0].sd[0] = sx(0x00480000u);
    c.f[20] = ld32(reg(c, v0) - 23460u);
    c.r[s3].d[0] = 0ull;
    c.r[s1].d[0] = c.r[s4].d[0];
    li(c, s0, reg(c, s0) - 23520u);
    c.budget -= 6;
    { bool again;
    do {
        c.budget -= 2;
        li(c, a0, 384u); CALL(fn::operator_new_00100590, 0x003646B8u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0];
            if (!t) {
                c.r[a0].d[0] = c.r[s2].d[0];
                c.budget -= 3;
                li(c, a1, 1u); CALL(fn::sprite_construct_0014C240, 0x003646CCu);
                c.budget -= 1;
            }
        }
        st32(reg(c, s1) + 472u, reg(c, s2));
        li(c, s2, ld32(reg(c, s1) + 472u));
        li(c, t9, ld32(reg(c, s2) + 8u));
        li(c, t9, ld32(reg(c, t9) + 20u));
        c.budget -= 6;
        c.r[a0].d[0] = c.r[s2].d[0]; VCALL(0x003646E8u);
        li(c, v0, ld32(reg(c, s4) + 468u));
        c.f[1] = ld32(reg(c, s0));
        c.f[0] = ld32(reg(c, s0) + 4u);
        c.r[a0].d[0] = c.r[s2].d[0];
        st32(reg(c, s2) + 160u, reg(c, v0));
        st32(reg(c, s2) + 32u, c.f[1]);
        st32(reg(c, s2) + 36u, c.f[0]);
        li(c, v0, ld32(reg(c, s4) + 60u));
        c.f[0] = ld32(reg(c, v0) + 36u);
        c.budget -= 11;
        c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[20]); CALL(fn::sprite_set_depth_0014C5F0, 0x00364714u);
        c.f[1] = ld32(reg(c, s0) + 8u);
        c.f[0] = ld32(reg(c, s0) + 12u);
        st32(reg(c, s2) + 164u, c.f[1]);
        c.budget -= 5;
        { const bool t = c.r[s3].d[0] != 0ull; st32(reg(c, s2) + 168u, c.f[0]);
            if (!t) {
                st32(reg(c, s2) + 172u, 0u);
                c.budget -= 3;
                { const bool t = 0ull == 0ull; st32(reg(c, s2) + 180u, c.f[1]);  if (t) { goto L_00364740; } }
            }
        }
        st32(reg(c, s2) + 180u, 0u);
        st32(reg(c, s2) + 172u, c.f[1]);
        c.budget -= 2;
L_00364740:;
        c.r[v0].sd[0] = sx(f32(1.0f));
        c.f[0] = ld32(reg(c, s0) + 12u);
        st32(reg(c, s2) + 176u, 0u);
        c.f[12] = reg(c, v0);
        li(c, a0, reg(c, s2) + 192u);
        c.budget -= 7;
        st32(reg(c, s2) + 184u, c.f[0]); CALL(fn::set_float_at_12_0015F010, 0x0036475Cu);
        li(c, t9, ld32(reg(c, s2) + 8u));
        li(c, t9, ld32(reg(c, t9) + 36u));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0]; VCALL(0x0036476Cu);
        li(c, s3, reg(c, s3) + 1u);
        li(c, s1, reg(c, s1) + 4u);
        c.r[v1].d[0] = c.r[s3].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 16u);
        if (again) { YIELD_AT(0x003646B0u); }
    } while (again); }
    c.r[v1].d[0] = ld16(reg(c, s4));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    st16(reg(c, s4), u16(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 160u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 144u), c.r[s8]);
    ld128(align16(sp0 + 128u), c.r[s7]);
    ld128(align16(sp0 + 112u), c.r[s6]);
    ld128(align16(sp0 + 96u), c.r[s5]);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 12;
    RETURN_FRAME(800);
L_003647E4:;
    c.budget -= 2;
    CALL(fn::get_pads_00135C90, 0x003647ECu);
    c.r[a0].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(fn::pad_get_held_0013B1E0, 0x003647F8u);
    c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].sd[0] = i8(ld8(reg(c, gp) - 28604u));
    c.budget -= 4;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].sd[0] = sx(0x00520000u);
        c.r[v1].sd[0] = sx(0x00520000u);
        st32(reg(c, v0) + 31600u, 0u);
        c.r[v0].sd[0] = sx(0x00520000u);
        st32(reg(c, v1) + 31604u, 0u);
        st32(reg(c, v0) + 31608u, 0u);
        c.r[v1].sd[0] = sx(f32(1.0f));
        c.r[v0].sd[0] = sx(0x00520000u);
        st32(reg(c, v0) + 31612u, reg(c, v1));
        li(c, v0, 1u);
        c.budget -= 12;
        st8(reg(c, gp) - 28604u, u8(reg(c, v0)));
        YIELD_AT(0x00364808u);
    }
    c.r[v0].d[0] = c.r[a0].d[0] & 65535ull;
    c.r[v1].d[0] = c.r[v0].d[0] & 4096ull;
    c.budget -= 4;
    if (c.r[v1].d[0] != 0ull) {
        c.r[v1].d[0] = c.r[v0].d[0] & 32ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.r[a0].sd[0] = sx(0x00520000u);
            c.r[v1].sd[0] = sx(0x3C230000u);
            c.f[0] = ld32(reg(c, a0) + 31604u);
            c.r[a1].d[0] = c.r[v1].d[0] | 55050ull;  // = 0.01f
            c.f[1] = reg(c, a1);
            c.r[v1].sd[0] = sx(0x00520000u);
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 9;
            st32(reg(c, v1) + 31604u, c.f[0]);
            YIELD_AT(0x00364824u);
        }
        c.r[v1].d[0] = c.r[v0].d[0] & 128ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.r[v1].sd[0] = sx(0x00520000u);
            c.r[a0].sd[0] = sx(0x3C230000u);
            c.f[1] = ld32(reg(c, v1) + 31604u);
            c.r[v1].d[0] = c.r[a0].d[0] | 55050ull;  // = 0.01f
            c.f[0] = reg(c, v1);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            c.r[v1].sd[0] = sx(0x00520000u);
            c.budget -= 10;
            st32(reg(c, v1) + 31604u, c.f[0]);
            YIELD_AT(0x00364830u);
        }
        c.r[v1].d[0] = c.r[v0].d[0] & 16ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.r[a0].sd[0] = sx(0x00520000u);
            c.r[v1].sd[0] = sx(0x3C230000u);
            c.f[0] = ld32(reg(c, a0) + 31600u);
            c.r[a1].d[0] = c.r[v1].d[0] | 55050ull;  // = 0.01f
            c.f[1] = reg(c, a1);
            c.r[v1].sd[0] = sx(0x00520000u);
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 9;
            st32(reg(c, v1) + 31600u, c.f[0]);
            YIELD_AT(0x0036483Cu);
        }
        c.r[v1].d[0] = c.r[v0].d[0] & 64ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.r[v1].sd[0] = sx(0x00520000u);
            c.r[a0].sd[0] = sx(0x3C230000u);
            c.f[1] = ld32(reg(c, v1) + 31600u);
            c.r[v1].d[0] = c.r[a0].d[0] | 55050ull;  // = 0.01f
            c.f[0] = reg(c, v1);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            c.r[v1].sd[0] = sx(0x00520000u);
            c.budget -= 10;
            st32(reg(c, v1) + 31600u, c.f[0]);
        }
    } else {
        c.r[v1].d[0] = c.r[v0].d[0] & 32ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.f[1] = ld32(reg(c, s4) + escena_menu_camara::posicion_modelo);
            c.r[v1].sd[0] = sx(f32(0.5f));
            c.f[0] = reg(c, v1);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 7;
            st32(reg(c, s4) + escena_menu_camara::posicion_modelo, c.f[0]);
            YIELD_AT(0x0036487Cu);
        }
        c.r[v1].d[0] = c.r[v0].d[0] & 128ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.f[1] = ld32(reg(c, s4) + escena_menu_camara::posicion_modelo);
            c.r[v1].sd[0] = sx(f32(0.5f));
            c.f[0] = reg(c, v1);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 7;
            st32(reg(c, s4) + escena_menu_camara::posicion_modelo, c.f[0]);
            YIELD_AT(0x00364888u);
        }
        c.r[v1].d[0] = c.r[v0].d[0] & 16ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.f[1] = ld32(reg(c, s4) + escena_menu_camara::posicion_modelo + 4u);
            c.r[v1].sd[0] = sx(f32(0.5f));
            c.f[0] = reg(c, v1);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 7;
            st32(reg(c, s4) + escena_menu_camara::posicion_modelo + 4u, c.f[0]);
            YIELD_AT(0x00364894u);
        }
        c.r[v1].d[0] = c.r[v0].d[0] & 64ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.f[1] = ld32(reg(c, s4) + escena_menu_camara::posicion_modelo + 4u);
            c.r[v1].sd[0] = sx(f32(0.5f));
            c.f[0] = reg(c, v1);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            st32(reg(c, s4) + escena_menu_camara::posicion_modelo + 4u, c.f[0]);
            c.budget -= 6;
        }
    }
    c.r[v1].d[0] = c.r[v0].d[0] & 1024ull;
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.f[1] = ld32(reg(c, s4) + escena_menu_camara::posicion_modelo + 8u);
        c.r[v1].sd[0] = sx(f32(0.5f));
        c.f[0] = reg(c, v1);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 7;
        st32(reg(c, s4) + escena_menu_camara::posicion_modelo + 8u, c.f[0]);
        YIELD_AT(0x003648C4u);
    }
    c.r[v0].d[0] = c.r[v0].d[0] & 2048ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.f[1] = ld32(reg(c, s4) + escena_menu_camara::posicion_modelo + 8u);
        c.r[v0].sd[0] = sx(f32(0.5f));
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32(reg(c, s4) + escena_menu_camara::posicion_modelo + 8u, c.f[0]);
        c.budget -= 6;
    }
    c.budget -= 2;
    li(c, a0, sp0 + 656u); CALL(fn::mat4_set_identity_00322CE0, 0x003648F0u);
    c.budget -= 2;
    li(c, a0, sp0 + 432u); CALL(fn::mat4_set_identity_00322CE0, 0x003648F8u);
    c.budget -= 2;
    li(c, a0, sp0 + 432u); CALL(fn::mat4_set_identity_00322CE0, 0x00364900u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a0, sp0 + 656u);
    st32(sp0 + 432u, reg(c, v0));
    c.r[a1].d[0] = c.r[a0].d[0];
    st32(sp0 + 452u, reg(c, v0));
    li(c, a2, sp0 + 432u);
    c.budget -= 8;
    st32(sp0 + 472u, reg(c, v0)); CALL(fn::multiply_matrices_with_interrupts_off_001063A0, 0x00364920u);
    c.budget -= 2;
    li(c, a0, sp0 + 240u); CALL(fn::object_set_identity_return_self_0017BD90, 0x00364928u);
    c.budget -= 2;
    li(c, a0, sp0 + 240u); CALL(fn::identity_return_self_00198E70, 0x00364930u);
    c.r[a1].sd[0] = sx(0x00520000u);
    li(c, a0, sp0 + 240u);
    c.budget -= 4;
    li(c, a1, reg(c, a1) + 31600u); CALL(fn::mat4_build_from_angles_a_003229D0, 0x00364940u);
    li(c, a0, sp0 + 176u);
    li(c, a1, sp0 + 240u);
    c.budget -= 4;
    li(c, a2, sp0 + 656u); CALL(fn::math_matrix_multiply_twice_in_place_00198E10, 0x00364950u);
    li(c, a0, sp0 + 656u);
    c.budget -= 3;
    li(c, a1, sp0 + 176u); CALL(fn::mat4_copy_plain_00159920, 0x0036495Cu);
    ld128(align16(reg(c, s4) + escena_menu_camara::posicion_modelo), c.r[v1]);
    ld128(align16(sp0 + 656u), c.r[v0]);
    st128(align16(sp0 + 704u), c.r[v1]);
    li(c, v1, ld32(reg(c, s4) + 112u));
    li(c, a0, ld32(reg(c, v1) + 4u));
    st128(align16(reg(c, a0)), c.r[v0]);
    ld128(align16(sp0 + 672u), c.r[v0]);
    st128(align16(reg(c, a0) + 16u), c.r[v0]);
    ld128(align16(sp0 + 688u), c.r[v0]);
    st128(align16(reg(c, a0) + 32u), c.r[v0]);
    ld128(align16(sp0 + 704u), c.r[v0]);
    c.budget -= 13;
    st128(align16(reg(c, a0) + 48u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00364990u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s4].d[0]; CALL(fn::menu_scene_animate_nodes_until_finished_00364F40, 0x00364998u);
    c.budget -= 2;
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 160u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 144u), c.r[s8]);
    ld128(align16(sp0 + 128u), c.r[s7]);
    ld128(align16(sp0 + 112u), c.r[s6]);
    ld128(align16(sp0 + 96u), c.r[s5]);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 12;
    RETURN_FRAME(800);
L_003649A0:;
    c.budget -= 2;
    CALL(fn::get_pads_00135C90, 0x003649A8u);
    c.r[a0].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(fn::pad_get_held_0013B1E0, 0x003649B4u);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[v1].d[0] & 32ull;
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        c.f[1] = ld32(reg(c, s4) + 3680u);
        c.r[v0].sd[0] = sx(0x3D4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.05f
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 8;
        st32(reg(c, s4) + 3680u, c.f[0]);
        YIELD_AT(0x003649C4u);
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 128ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.f[1] = ld32(reg(c, s4) + 3680u);
        c.r[v0].sd[0] = sx(0x3D4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.05f
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.budget -= 8;
        st32(reg(c, s4) + 3680u, c.f[0]);
        YIELD_AT(0x003649D0u);
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 16ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.f[1] = ld32(reg(c, s4) + 3684u);
        c.r[v0].sd[0] = sx(0x3D4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.05f
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 8;
        st32(reg(c, s4) + 3684u, c.f[0]);
        YIELD_AT(0x003649DCu);
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 64ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.f[1] = ld32(reg(c, s4) + 3684u);
        c.r[v0].sd[0] = sx(0x3D4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.05f
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.budget -= 8;
        st32(reg(c, s4) + 3684u, c.f[0]);
        YIELD_AT(0x003649E8u);
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 1024ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.f[1] = ld32(reg(c, s4) + 3688u);
        c.r[v0].sd[0] = sx(0x3D4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.05f
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 8;
        st32(reg(c, s4) + 3688u, c.f[0]);
        YIELD_AT(0x003649F4u);
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 2048ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.f[1] = ld32(reg(c, s4) + 3688u);
        c.r[v0].sd[0] = sx(0x3D4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.05f
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32(reg(c, s4) + 3688u, c.f[0]);
        c.budget -= 7;
    }
    li(c, v1, ld32(reg(c, s4) + escena_menu_camara::posicion_modelo + 20u));
    ld128(align16(reg(c, s4) + 3680u), c.r[v0]);
    li(c, a0, ld32(reg(c, v1) + 4u));
    st128(align16(reg(c, a0) + 192u), c.r[v0]);
    li(c, v0, ld32(reg(c, a0) + 140u));
    c.r[v0].d[0] = c.r[v0].d[0] | 1ull;
    c.budget -= 8;
    st32(reg(c, a0) + 140u, reg(c, v0)); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00364A3Cu);
    c.budget -= 2;
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 160u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 144u), c.r[s8]);
    ld128(align16(sp0 + 128u), c.r[s7]);
    ld128(align16(sp0 + 112u), c.r[s6]);
    ld128(align16(sp0 + 96u), c.r[s5]);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 12;
    RETURN_FRAME(800);
L_00364A44:;
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s4].d[0];
    c.budget -= 2;
    { bool again;
    do {
        li(c, a0, ld32(reg(c, s0) + 148u));
        li(c, t9, ld32(reg(c, a0) + 12u));
        li(c, t9, ld32(reg(c, t9) + 28u));
        c.budget -= 5;
        li(c, a1, ld32(reg(c, s4) + 100u)); VCALL(0x00364A60u);
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 80ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { YIELD_AT(0x00364A4Cu); }
    } while (again); }
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s4].d[0];
    c.budget -= 2;
    { bool again;
    do {
        li(c, a0, ld32(reg(c, s0) + 472u));
        li(c, t9, ld32(reg(c, a0) + 8u));
        li(c, t9, ld32(reg(c, t9) + 44u));
        c.budget -= 5;
        VCALL(0x00364A8Cu);
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { YIELD_AT(0x00364A78u); }
    } while (again); }
    li(c, v0, ld32(reg(c, s4) + 112u));
    li(c, v0, ld32(reg(c, v0)));
    c.budget -= 4;
    li(c, a0, ld32(reg(c, v0) + 256u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x00364AACu);
    li(c, v1, 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, a0, ld32(reg(c, s4) + 112u));
        li(c, t9, ld32(reg(c, a0) + 12u));
        li(c, t9, ld32(reg(c, t9) + 28u));
        c.budget -= 5;
        li(c, a1, ld32(reg(c, s4) + 100u)); VCALL(0x00364EFCu);
        c.budget -= 2;
        c.r[v1].d[0] = ld16(reg(c, s4));
        YIELD_AT(0x00364ABCu);
    } else {
        c.r[v1].d[0] = ld16(reg(c, s4));
        c.budget -= 1;
    }
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 3;
    st16(reg(c, s4), u16(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 160u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 144u), c.r[s8]);
    ld128(align16(sp0 + 128u), c.r[s7]);
    ld128(align16(sp0 + 112u), c.r[s6]);
    ld128(align16(sp0 + 96u), c.r[s5]);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 12;
    RETURN_FRAME(800);
L_00364AC8:;
    c.r[s0].d[0] = 1ull;
    c.r[s2].d[0] = 0ull;
    c.r[s1].d[0] = c.r[s4].d[0];
    c.budget -= 3;
    for (;;) {
        li(c, v0, ld32(reg(c, s1) + 148u));
        li(c, a0, ld32(reg(c, v0)));
        li(c, t9, ld32(reg(c, a0) + 276u));
        li(c, t9, ld32(reg(c, t9) + 28u));
        c.budget -= 6;
        VCALL(0x00364AECu);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            c.r[s0].d[0] = 0ull;
        } else {
            li(c, s2, reg(c, s2) + 1u);
            c.r[v0].d[0] = c.r[s2].sd[0] < 80ll ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u); if (t) { YIELD_AT(0x00364AD4u); continue; } }
            c.budget -= 1;
        }
        break;
    }
    c.r[s2].d[0] = 0ull;
    c.r[s1].d[0] = c.r[s4].d[0];
    c.budget -= 2;
    for (;;) {
        li(c, v0, ld32(reg(c, s1) + 472u));
        li(c, a0, ld32(reg(c, v0) + 12u));
        li(c, t9, ld32(reg(c, a0) + 16u));
        li(c, t9, ld32(reg(c, t9) + 24u));
        c.budget -= 6;
        VCALL(0x00364B30u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            c.r[s0].d[0] = 0ull;
        } else {
            li(c, s2, reg(c, s2) + 1u);
            c.r[v0].d[0] = c.r[s2].sd[0] < 2ll ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u); if (t) { YIELD_AT(0x00364B18u); continue; } }
        }
        break;
    }
    li(c, v0, ld32(reg(c, s4) + 112u));
    li(c, a0, ld32(reg(c, v0)));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 28u));
    c.budget -= 6;
    VCALL(0x00364B68u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.r[s0].d[0] = 0ull;
        c.budget -= 1;
    }
    c.budget -= 2;
    if (c.r[s0].d[0] == 0ull) {
        c.r[ra].d[0] = ld64(sp0 + 160u);
        c.budget -= 1;
        c.f[20] = ld32(sp0);
        ld128(align16(sp0 + 144u), c.r[s8]);
        ld128(align16(sp0 + 128u), c.r[s7]);
        ld128(align16(sp0 + 112u), c.r[s6]);
        ld128(align16(sp0 + 96u), c.r[s5]);
        ld128(align16(sp0 + 80u), c.r[s4]);
        ld128(align16(sp0 + 64u), c.r[s3]);
        ld128(align16(sp0 + 48u), c.r[s2]);
        ld128(align16(sp0 + 32u), c.r[s1]);
        ld128(align16(sp0 + 16u), c.r[s0]);
        c.budget -= 12;
        RETURN_FRAME(800);
    }
    li(c, v0, ld32(reg(c, s4) + 60u));
    li(c, v0, ld32(reg(c, v0) + 12u));
    c.budget -= 4;
    li(c, a0, ld32(reg(c, v0) + 560u)); CALL(fn::pointer_array_reallocate_if_capacity_low_00321A30, 0x00364B8Cu);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s4].d[0]; CALL(fn::release_parts_00365590, 0x00364B94u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s4].d[0]; CALL(fn::call_136980_if_set_then_136cf0_00136940, 0x00364B9Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 160u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 144u), c.r[s8]);
    ld128(align16(sp0 + 128u), c.r[s7]);
    ld128(align16(sp0 + 112u), c.r[s6]);
    ld128(align16(sp0 + 96u), c.r[s5]);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 12;
    RETURN_FRAME(800);
L_00364C28:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x00364C3Cu);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);  if (t) { YIELD_AT(0x003641B0u); goto L_003641B0; } }
L_00364D1C:;
    li(c, a0, 768u);
    c.budget -= 1;
L_00364D20:;
    c.budget -= 2;
    CALL(fn::operator_new_00100590, 0x00364D28u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];  if (t) { YIELD_AT(0x003644C0u); goto L_003644C0; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[a0].d[0] = c.r[s0].d[0];  if (t) { YIELD_AT(0x003644B8u); goto L_003644B8; } }
}

// FUN_00364F40: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11D2A0, 13EE30, 3189D0, 365BE0; 10 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_scene_animate_nodes_until_finished_00364F40(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 208u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(f32(100.0f));
    st64(sp0 + 160u, c.r[ra].d[0]);
    c.f[0] = reg(c, v0);
    st128(align16(sp0 + 144u), c.r[s8]);
    st128(align16(sp0 + 128u), c.r[s7]);
    st128(align16(sp0 + 112u), c.r[s6]);
    st128(align16(sp0 + 96u), c.r[s5]);
    st128(align16(sp0 + 80u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 64u), c.r[s3]);
    c.r[s4].d[0] = 1ull;
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0 + 8u, c.f[22]);
    st32(sp0 + 4u, c.f[21]);
    st32(sp0, c.f[20]);
    li(c, v1, ld32(reg(c, a0) + 60u));
    c.f[1] = ld32(reg(c, v1) + 28u);
    c.r[v0].d[0] = ld8(reg(c, v1) + 32u);
    c.budget -= 23;
    { const bool t = c.r[v0].d[0] != 0ull; c.f[21] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        if (t) {
            c.r[v0].sd[0] = sx(0x00510000u);
            c.r[v1].sd[0] = sx(0x3B230000u);
            c.f[1] = ld32(reg(c, s5) + escena_menu_camara::factor_velocidad_animacion);
            c.r[v1].d[0] = c.r[v1].d[0] | 55050ull;  // = 0.0025f
            c.f[2] = ld32(reg(c, v0) + 5904u);
            c.f[0] = 0u;
            c.f[3] = reg(c, v1);
            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[2]);
            c.budget -= 11;
            st32(reg(c, s5) + escena_menu_camara::factor_velocidad_animacion, c.f[0]);
            YIELD_AT(0x00364F9Cu);
        }
    }
    c.f[1] = ld32(reg(c, s5) + escena_menu_camara::factor_velocidad_animacion);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 7;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        st32(reg(c, s5) + escena_menu_camara::factor_velocidad_animacion, c.f[0]);
        YIELD_AT(0x00364FB8u);
    }
    c.r[v0].sd[0] = sx(0x00510000u);
    li(c, v1, ld32(reg(c, s5) + 60u));
    c.f[3] = ld32(reg(c, v0) + 5904u);
    c.f[2] = ld32(reg(c, s5) + escena_menu_camara::factor_velocidad_animacion);
    c.f[1] = ld32(reg(c, v1) + 28u);
    c.r[v0].sd[0] = sx(0x00480000u);
    c.f[0] = ld32(reg(c, v0) - 23488u);
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
    c.budget -= 10;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; c.f[20] = fp::ee::mul(c.fcr31, c.f[2], c.f[3]);  if (t) { goto L_0036516C; } }
    c.r[v0].d[0] = ld8(reg(c, v1) + 32u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0036516C; } }
L_00364FEC:;
    c.r[v0].d[0] = ld8(reg(c, v1) + 32u);
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[s1].d[0] = 0ull;
        c.r[s0].d[0] = c.r[s5].d[0];
        c.budget -= 2;
        { bool again;
        do {
            li(c, v0, ld32(reg(c, s0) + 472u));
            c.budget -= 3;
            li(c, a0, ld32(reg(c, v0) + 12u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x0036500Cu);
            li(c, v1, 1u);
            c.budget -= 3;
            if (c.r[v0].d[0] != c.r[v1].d[0]) {
                li(c, a0, ld32(reg(c, s0) + 472u));
                li(c, t9, ld32(reg(c, a0) + 8u));
                li(c, t9, ld32(reg(c, t9) + 40u));
                c.budget -= 5;
                VCALL(0x00365188u);
                c.budget -= 2;
                { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x00365018u); goto L_00365018; } }
            }
L_00365018:;
            li(c, s1, reg(c, s1) + 1u);
            c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
            c.budget -= 4;
            again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
            if (again) { YIELD_AT(0x00365000u); }
        } while (again); }
        c.budget -= 2;
    } else {
        c.r[s1].d[0] = 0ull;
        c.r[s0].d[0] = c.r[s5].d[0];
        c.budget -= 2;
        { bool again;
        do {
            li(c, v0, ld32(reg(c, s0) + 472u));
            c.budget -= 3;
            li(c, a0, ld32(reg(c, v0) + 12u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x00365044u);
            li(c, v1, 1u);
            c.budget -= 3;
            if (c.r[v0].d[0] == c.r[v1].d[0]) {
                li(c, a0, ld32(reg(c, s0) + 472u));
                li(c, t9, ld32(reg(c, a0) + 8u));
                li(c, t9, ld32(reg(c, t9) + 44u));
                c.budget -= 5;
                VCALL(0x003651A4u);
                c.budget -= 2;
                { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x00365050u); goto L_00365050; } }
            }
L_00365050:;
            li(c, s1, reg(c, s1) + 1u);
            c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
            c.budget -= 4;
            again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
            if (again) { YIELD_AT(0x00365038u); }
        } while (again); }
    }
    c.r[s3].d[0] = 0ull;
    c.r[s2].d[0] = c.r[s5].d[0];
    c.r[s1].d[0] = c.r[s5].d[0];
    c.r[s0].d[0] = c.r[s5].d[0];
    li(c, s6, sp0 + 196u);
    li(c, s7, sp0 + 200u);
    li(c, s8, sp0 + 204u);
    c.budget -= 7;
L_0036507C:;
    c.budget -= 2;
    if (c.r[s4].d[0] == 0ull) {
        li(c, v0, ld32(reg(c, s2) + 148u));
        li(c, v0, ld32(reg(c, v0)));
        c.budget -= 4;
        li(c, a0, ld32(reg(c, v0) + 256u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x00365094u);
        li(c, v1, 1u);
        c.budget -= 3;
        if (c.r[v0].d[0] == c.r[v1].d[0]) {
            li(c, a0, ld32(reg(c, s2) + 148u));
            li(c, t9, ld32(reg(c, a0) + 12u));
            li(c, t9, ld32(reg(c, t9) + 28u));
            c.budget -= 5;
            li(c, a1, ld32(reg(c, s5) + 100u)); VCALL(0x003650B4u);
            c.budget -= 2;
        }
    } else {
        li(c, v0, ld32(reg(c, s2) + 148u));
        li(c, v0, ld32(reg(c, v0)));
        c.budget -= 4;
        li(c, a0, ld32(reg(c, v0) + 256u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x003650D0u);
        li(c, v1, 1u);
        c.budget -= 3;
        if (c.r[v0].d[0] != c.r[v1].d[0]) {
            li(c, a0, ld32(reg(c, s2) + 148u));
            li(c, a1, ld32(reg(c, s5) + 100u));
            li(c, t9, ld32(reg(c, a0) + 12u));
            li(c, t9, ld32(reg(c, t9) + 24u));
            c.budget -= 6;
            c.r[a2].d[0] = 0ull; VCALL(0x003650F4u);
            c.budget -= 1;
        }
    }
    li(c, v0, ld32(reg(c, s2) + 148u));
    li(c, v0, ld32(reg(c, v0)));
    c.budget -= 4;
    li(c, a0, ld32(reg(c, v0) + 256u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x00365108u);
    li(c, v1, 1u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_003651B0; } }
    c.budget -= 1;
L_00365118:;
    li(c, s3, reg(c, s3) + 1u);
    c.r[v1].d[0] = c.r[s3].sd[0] < 80ll ? 1ull : 0ull;
    li(c, s2, reg(c, s2) + 4u);
    li(c, s1, reg(c, s1) + 16u);
    c.budget -= 6;
    { const bool t = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 24u);  if (t) { YIELD_AT(0x0036507Cu); goto L_0036507C; } }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 160u);
    ld128(align16(sp0 + 144u), c.r[s8]);
    c.f[22] = ld32(sp0 + 8u);
    ld128(align16(sp0 + 128u), c.r[s7]);
    c.f[21] = ld32(sp0 + 4u);
    ld128(align16(sp0 + 112u), c.r[s6]);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 96u), c.r[s5]);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 15;
    RETURN_FRAME(208);
L_0036516C:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[s4].d[0] = 0ull;  if (t) { YIELD_AT(0x00364FECu); goto L_00364FEC; } }
L_003651B0:;
    li(c, t9, ld32(reg(c, s0) + 1764u));
    c.f[0] = ld32(reg(c, s1) + 480u);
    li(c, a0, reg(c, s0) + 1760u);
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 6;
    c.f[22] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]); VCALL(0x003651C8u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[12] = fp::ee::add(c.fcr31, c.f[22], c.f[0]);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x00365434u);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        YIELD_AT(0x00365208u);
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x0036545Cu);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            YIELD_AT(0x00365208u);
        } else {
            c.budget -= 1;
        }
    }
    li(c, t9, ld32(reg(c, s0) + 1764u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 1760u); VCALL(0x00365218u);
    li(c, t9, ld32(reg(c, s0) + 1772u));
    c.f[0] = ld32(reg(c, s1) + 484u);
    li(c, a0, reg(c, s0) + 1768u);
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 6;
    c.f[22] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]); VCALL(0x00365230u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[12] = fp::ee::add(c.fcr31, c.f[22], c.f[0]);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x00365484u);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        YIELD_AT(0x00365270u);
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x003654ACu);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            YIELD_AT(0x00365270u);
        } else {
            c.budget -= 1;
        }
    }
    li(c, t9, ld32(reg(c, s0) + 1772u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 1768u); VCALL(0x00365280u);
    li(c, t9, ld32(reg(c, s0) + 1780u));
    c.f[0] = ld32(reg(c, s1) + 488u);
    li(c, a0, reg(c, s0) + 1776u);
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 6;
    c.f[22] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]); VCALL(0x00365298u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[12] = fp::ee::add(c.fcr31, c.f[22], c.f[0]);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(fn::forward_to_fmodf_0011D2A0, 0x003654D4u);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        YIELD_AT(0x003652D8u);
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = -3.1415927f
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(fn::forward_to_fmodf_0011D2A0, 0x003654FCu);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            YIELD_AT(0x003652D8u);
        } else {
            c.budget -= 1;
        }
    }
    li(c, t9, ld32(reg(c, s0) + 1780u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 1776u); VCALL(0x003652E8u);
    li(c, v1, ld32(reg(c, s2) + 148u));
    c.f[2] = ld32(reg(c, s0) + 1776u);
    c.f[1] = ld32(reg(c, s0) + 1768u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[0] = ld32(reg(c, s0) + 1760u);
    st32(reg(c, s8), reg(c, v0));
    li(c, v0, 0u - 5u);
    li(c, a0, ld32(reg(c, v1) + 4u));
    st32(reg(c, s7), c.f[2]);
    st32(reg(c, s6), c.f[1]);
    st32(sp0 + 192u, c.f[0]);
    ld128(align16(sp0 + 192u), c.r[v1]);
    st128(align16(reg(c, a0) + 176u), c.r[v1]);
    li(c, v1, ld32(reg(c, a0) + 140u));
    c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
    st32(reg(c, a0) + 140u, reg(c, v0));
    li(c, v0, ld32(reg(c, a0) + 140u));
    c.r[v0].d[0] = c.r[v0].d[0] | 1ull;
    c.budget -= 20;
    st32(reg(c, a0) + 140u, reg(c, v0)); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00365338u);
    c.r[v0].sd[0] = sx(f32(70.0f));
    c.f[3] = reg(c, v0);
    c.f[4] = ld32(reg(c, s1) + 3684u);
    c.r[v0].sd[0] = sx(0x3EE60000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 26214ull;  // = 0.45f
    c.f[2] = 0u;
    c.r[v0].sd[0] = sx(f32(15.0f));
    c.f[5] = ld32(reg(c, s2) + 4964u);
    c.f[0] = reg(c, v0);
    c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[4]);
    c.f[1] = reg(c, v1);
    c.f[4] = fp::ee::msub(c.fcr31, c.facc, c.f[5], c.f[20]);
    c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
    st32(reg(c, s1) + 3684u, c.f[4]);
    c.f[0] = ld32(reg(c, s1) + 3688u);
    c.f[2] = ld32(reg(c, s1) + 3684u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[3]);
    c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[1], c.f[0]);
    c.f[0] = c.f[0] ^ fp::kSign;
    fpu_compare(c, fp::key(c.f[2]) < fp::key(c.f[0]));
    c.budget -= 22;
    if (!(!(c.fcr31 & kFpuCondition))) {
        c.r[a0].d[0] = c.r[s5].d[0];
        c.r[a1].d[0] = c.r[s3].d[0];
        c.budget -= 4;
        li(c, a2, 1u); CALL(fn::menu_compute_random_range_values_00365BE0, 0x003653A0u);
    }
    li(c, v1, ld32(reg(c, s2) + 148u));
    ld128(align16(reg(c, s1) + 3680u), c.r[v0]);
    li(c, a0, ld32(reg(c, v1) + 4u));
    st128(align16(reg(c, a0) + 192u), c.r[v0]);
    li(c, v0, ld32(reg(c, a0) + 140u));
    c.r[v0].d[0] = c.r[v0].d[0] | 1ull;
    c.budget -= 8;
    st32(reg(c, a0) + 140u, reg(c, v0)); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x003653C0u);
    c.r[v1].sd[0] = sx(f32(10.0f));
    c.r[a0].sd[0] = sx(f32(1.0f));
    c.f[1] = reg(c, v1);
    c.f[0] = ld32(reg(c, s1) + 3688u);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[21], c.f[1]);
    c.f[2] = reg(c, a0);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 9;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[1] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        c.r[v1].sd[0] = sx(f32(5.0f));
        c.f[0] = reg(c, v1);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 7;
        if (!(!(c.fcr31 & kFpuCondition))) {
            c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 7;
            c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]);
            li(c, v1, sp0 + 188u);
            st32(reg(c, v1), c.f[2]);
            c.r[a0].sd[0] = sx(f32(1.0f));
            li(c, v1, sp0 + 180u);
            st32(sp0 + 176u, reg(c, a0));
            st32(reg(c, v1), reg(c, a0));
            li(c, v1, sp0 + 184u);
            st32(reg(c, v1), reg(c, a0));
            li(c, v1, ld32(reg(c, s2) + 148u));
            ld128(align16(sp0 + 176u), c.r[a0]);
            li(c, v1, ld32(reg(c, v1) + 4u));
            c.budget -= 13;
            { const bool t = 0ull == 0ull; st128(align16(reg(c, v1) + 224u), c.r[a0]);  if (t) { YIELD_AT(0x00365118u); goto L_00365118; } }
        }
        c.f[2] = 0u;
        c.budget -= 2;
    }
    li(c, v1, sp0 + 188u);
    st32(reg(c, v1), c.f[2]);
    c.r[a0].sd[0] = sx(f32(1.0f));
    li(c, v1, sp0 + 180u);
    st32(sp0 + 176u, reg(c, a0));
    st32(reg(c, v1), reg(c, a0));
    li(c, v1, sp0 + 184u);
    st32(reg(c, v1), reg(c, a0));
    li(c, v1, ld32(reg(c, s2) + 148u));
    ld128(align16(sp0 + 176u), c.r[a0]);
    li(c, v1, ld32(reg(c, v1) + 4u));
    c.budget -= 13;
    { const bool t = 0ull == 0ull; st128(align16(reg(c, v1) + 224u), c.r[a0]);  if (t) { YIELD_AT(0x00365118u); goto L_00365118; } }
}

// FUN_00365BE0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1AF5B0. Evidencia: traduccion. Confianza: baja.
bool menu_compute_random_range_values_00365BE0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 16u), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    st32(sp0 + 4u, c.f[21]);
    c.r[s0].d[0] = c.r[a2].d[0];
    c.budget -= 11;
    st32(sp0, c.f[20]); CALL(fn::random_next_mt19937_001AF5B0, 0x00365C0Cu);
    li(c, v1, 200u);
    mmi::divu(c, 0, reg(c, v0), reg(c, v1));
    c.r[v1].d[0] = c.hi.d[0];
    c.r[v0].d[0] = c.r[v1].sd[0] < 100ll ? 1ull : 0ull;
    c.budget -= 6;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(f32(50.0f));
        c.f[21] = reg(c, v0);
        c.budget -= 4;
        YIELD_AT(0x00365C60u);
    } else {
        c.r[v0].d[0] = c.r[v1].sd[0] < 150ll ? 1ull : 0ull;
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x42810000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 64.9f
            c.f[21] = reg(c, v0);
            c.budget -= 5;
            YIELD_AT(0x00365C60u);
        } else {
            li(c, v1, reg(c, v1) - 150u);
            c.r[v0].sd[0] = sx(0x3DCC0000u);
            c.f[0] = reg(c, v1);
            c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.1f
            c.f[2] = reg(c, v0);
            c.f[3] = fp::cvt_s_w(c.f[0]);
            c.r[v0].sd[0] = sx(f32(85.0f));
            c.f[1] = reg(c, v0);
            c.f[0] = 0u;
            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            c.f[21] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]);
            c.budget -= 12;
        }
    }
    c.budget -= 2;
    CALL(fn::random_next_mt19937_001AF5B0, 0x00365C68u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[2] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, a0, reg(c, v0) >> 1);
        c.r[v1].d[0] = c.r[v0].d[0] & 1ull;
        c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
        c.f[0] = reg(c, a0);
        c.f[2] = fp::cvt_s_w(c.f[0]);
        c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[2]);
        c.budget -= 7;
    }
    c.r[v1].sd[0] = sx(0x4F800000u);
    c.r[a0].sd[0] = sx(f32(70.0f));
    c.f[1] = reg(c, v1);
    c.r[a1].sd[0] = sx(f32(20.0f));
    c.f[0] = reg(c, a0);
    c.f[6] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    c.r[v1].sd[0] = sx(0x3F1C0000u);
    c.r[a2].d[0] = c.r[v1].d[0] | 10486ull;  // = 0.61f
    c.r[a0].sd[0] = sx(f32(2.0f));
    c.r[v1].sd[0] = sx(f32(0.5f));
    c.f[5] = fp::ee::sub(c.fcr31, c.f[21], c.f[0]);
    c.f[0] = reg(c, v1);
    c.f[3] = reg(c, a1);
    c.f[2] = 0u;
    c.f[4] = reg(c, a2);
    c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[3]);
    c.f[1] = reg(c, a0);
    c.f[3] = fp::ee::msub(c.fcr31, c.facc, c.f[4], c.f[5]);
    c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[3]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[6], c.f[0]);
    c.budget -= 23;
    { const bool t = c.r[s0].d[0] == 0ull; c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
        if (!t) {
            c.r[a0].sd[0] = sx(0x3EE60000u);
            c.r[v1].sd[0] = sx(f32(15.0f));
            c.r[a0].d[0] = c.r[a0].d[0] | 26214ull;  // = 0.45f
            c.f[0] = reg(c, v1);
            c.f[1] = reg(c, a0);
            c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
            c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[1], c.f[5]);
            c.budget -= 8;
            c.r[a0].sd[0] = sx(f32(1.0f));
            li(c, v1, reg(c, s1) << 4);
            st32(sp0 + 80u, c.f[20]);
            st32(sp0 + 92u, reg(c, a0));
            st32(sp0 + 84u, c.f[0]);
            li(c, v1, reg(c, s2) + reg(c, v1));
            st32(sp0 + 88u, c.f[21]);
            ld128(align16(sp0 + 80u), c.r[a0]);
            c.budget -= 10;
            st128(align16(reg(c, v1) + 3680u), c.r[a0]);
            c.r[ra].d[0] = ld64(sp0 + 64u);
            c.f[21] = ld32(sp0 + 4u);
            ld128(align16(sp0 + 48u), c.r[s2]);
            c.f[20] = ld32(sp0);
            ld128(align16(sp0 + 32u), c.r[s1]);
            ld128(align16(sp0 + 16u), c.r[s0]);
            c.budget -= 8;
            RETURN_FRAME(96);
        }
    }
    c.budget -= 2;
    CALL(fn::random_next_mt19937_001AF5B0, 0x00365D68u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[2] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, a0, reg(c, v0) >> 1);
        c.r[v1].d[0] = c.r[v0].d[0] & 1ull;
        c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
        c.f[0] = reg(c, a0);
        c.f[2] = fp::cvt_s_w(c.f[0]);
        c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[2]);
        c.budget -= 7;
    }
    c.r[v1].sd[0] = sx(0x4F800000u);
    c.r[a0].sd[0] = sx(f32(70.0f));
    c.f[1] = reg(c, v1);
    c.r[a1].sd[0] = sx(f32(15.0f));
    c.f[0] = reg(c, a0);
    c.f[6] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    c.r[v1].sd[0] = sx(0x3EE60000u);
    c.r[a2].d[0] = c.r[v1].d[0] | 26214ull;  // = 0.45f
    c.r[a0].sd[0] = sx(f32(2.0f));
    c.r[v1].sd[0] = sx(f32(0.5f));
    c.f[5] = fp::ee::sub(c.fcr31, c.f[21], c.f[0]);
    c.f[0] = reg(c, v1);
    c.f[3] = reg(c, a1);
    c.f[2] = 0u;
    c.f[4] = reg(c, a2);
    c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[3]);
    c.f[1] = reg(c, a0);
    c.f[2] = fp::ee::msub(c.fcr31, c.facc, c.f[4], c.f[5]);
    c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[6], c.f[0]);
    c.budget -= 23;
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    YIELD_AT(0x00365D14u);
    c.r[a0].sd[0] = sx(f32(1.0f));
    li(c, v1, reg(c, s1) << 4);
    st32(sp0 + 80u, c.f[20]);
    st32(sp0 + 92u, reg(c, a0));
    st32(sp0 + 84u, c.f[0]);
    li(c, v1, reg(c, s2) + reg(c, v1));
    st32(sp0 + 88u, c.f[21]);
    ld128(align16(sp0 + 80u), c.r[a0]);
    c.budget -= 10;
    st128(align16(reg(c, v1) + 3680u), c.r[a0]);
    c.r[ra].d[0] = ld64(sp0 + 64u);
    c.f[21] = ld32(sp0 + 4u);
    ld128(align16(sp0 + 48u), c.r[s2]);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 8;
    RETURN_FRAME(96);
}
