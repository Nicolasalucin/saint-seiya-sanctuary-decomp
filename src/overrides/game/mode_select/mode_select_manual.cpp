// Modulo mode_select: funciones a mano. Lo incluye overrides_manual.cpp; rango de direcciones y evidencia en config/modules.csv.

// FUN_0018AA50: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 135C90, 1363C0, 136940, 13B120, 13B180, 14AD90, 14C5F0, 15F010, 188A10, 188AC0, 188CB0, 188E40, 189070, 18BAE0, 18BCE0, 18BEE0, 18C0C0, 18C2E0, 18C680, 1CC8C0; 35 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0018AA50(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 336u); sp0 = reg(c, sp);
    li(c, v0, 0u + 1001u);
    st64((sp0 + 128u), c.r[ra].d[0]);
    st128((sp0 + 112u) & ~15u, c.r[s6]);
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    c.r[v1].d[0] = ld16((reg(c, a0)));
    c.budget -= 14;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; c.r[s5].d[0] = c.r[a0].d[0] + 0ull;  if (t) { goto L_0018B2BC; } }
    li(c, v0, 0u + 1000u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        st8((reg(c, s5) + 208u), static_cast<std::uint8_t>(0u));
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v1, ld32((reg(c, s5) + 148u)));
        li(c, v0, reg(c, v0) + 24872u);
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, ld32((reg(c, v0))));
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 10;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s1].d[0] = 0ull + 0ull;  if (t) { goto L_0018B9B8; } }
        c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
        c.budget -= 1;
        { bool again;
        do {
            li(c, s2, ld32((reg(c, s0) + 64u)));
            li(c, a0, ld32((reg(c, s2) + 8u)));
            li(c, t9, ld32((reg(c, a0) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 44u)));
            c.budget -= 6;
            VCALL(0x0018B264u);
            li(c, a0, ld32((reg(c, s2) + 56u)));
            li(c, t9, ld32((reg(c, a0) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 44u)));
            c.budget -= 5;
            VCALL(0x0018B278u);
            li(c, a0, ld32((reg(c, s2) + 64u)));
            li(c, t9, ld32((reg(c, a0) + 16u)));
            li(c, t9, ld32((reg(c, t9) + 20u)));
            c.budget -= 5;
            VCALL(0x0018B28Cu);
            li(c, v1, ld32((reg(c, s5) + 148u)));
            c.r[v0].sd[0] = sx(0x00460000u);
            li(c, v0, reg(c, v0) + 24872u);
            li(c, s1, reg(c, s1) + 1u);
            li(c, v1, reg(c, v1) << 2);
            li(c, v0, reg(c, v0) + reg(c, v1));
            li(c, v0, ld32((reg(c, v0))));
            c.r[v0].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 10;
            again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018B24Cu | kUnwind; return true; } }
        } while (again); }
        c.budget -= 2;
        li(c, a0, ld32((reg(c, s5) + 200u)));
        li(c, t9, ld32((reg(c, a0) + 388u)));
        li(c, t9, ld32((reg(c, t9) + 12u)));
        c.budget -= 5;
        VCALL(0x0018B9CCu);
        li(c, a0, ld32((reg(c, s5) + 204u)));
        li(c, t9, ld32((reg(c, a0) + 388u)));
        li(c, t9, ld32((reg(c, t9) + 12u)));
        c.budget -= 5;
        VCALL(0x0018B9E0u);
        c.r[v0].d[0] = ld16((reg(c, s5)));
        li(c, v0, reg(c, v0) + 1u);
        c.budget -= 4;
        { const bool t = 0ull == 0ull; st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018B348u | kUnwind; return true; } goto L_0018B348; } }
    }
    li(c, v0, 0u + 100u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_0018B160; } }
    li(c, v0, 0u + 33u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_0018B124; } }
    li(c, v0, 0u + 32u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_0018B0E8; } }
    li(c, v0, 0u + 31u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_0018B0BC; } }
    li(c, v0, 0u + 30u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, v0, ld32((reg(c, s5) + 60u)));
        c.r[v0].d[0] = ld8((reg(c, v0) + 1364u));
        c.budget -= 4;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0018B7D4; } }
        li(c, v0, 0u + 10u);
        c.budget -= 3;
        st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0)));
        c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
        c.budget -= 1;
        c.budget -= 2;
        CALL(0x0018BAE0u, 0x0018B354u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x0018BEE0u, 0x0018B35Cu);
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 128u));
        c.f[20] = ld32((sp0));
        ld128((sp0 + 112u) & ~15u, c.r[s6]);
        ld128((sp0 + 96u) & ~15u, c.r[s5]);
        ld128((sp0 + 80u) & ~15u, c.r[s4]);
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 10;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
    }
    li(c, v0, 0u + 21u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].sd[0] = sx(0x00510000u);
        c.f[12] = ld32((reg(c, v0) + 5904u));
        c.budget -= 4;
        li(c, a0, ld32((reg(c, s5) + 204u))); CALL(0x00188AC0u, 0x0018B084u);
        c.budget -= 2;
        li(c, a0, ld32((reg(c, s5) + 204u))); CALL(0x00188A10u, 0x0018B08Cu);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0018B348; } }
        li(c, v0, 0u + 1000u);
        c.budget -= 3;
        st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0)));
        c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
        c.budget -= 1;
        c.budget -= 2;
        CALL(0x0018BAE0u, 0x0018B354u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x0018BEE0u, 0x0018B35Cu);
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 128u));
        c.f[20] = ld32((sp0));
        ld128((sp0 + 112u) & ~15u, c.r[s6]);
        ld128((sp0 + 96u) & ~15u, c.r[s5]);
        ld128((sp0 + 80u) & ~15u, c.r[s4]);
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 10;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
    }
    li(c, v0, 0u + 20u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, a0, ld32((reg(c, s5) + 204u)));
        st32((sp0 + 208u), 0u);
        st32((sp0 + 212u), 0u);
        st32((sp0 + 216u), 0u);
        st32((sp0 + 220u), 0u);
        ld128((sp0 + 208u) & ~15u, c.r[v0]);
        ld128((reg(c, a0) + 48u) & ~15u, c.r[v1]);
        st128((reg(c, a0) + 32u) & ~15u, c.r[v1]);
        st32((reg(c, a0)), 0u);
        st128((reg(c, a0) + 16u) & ~15u, c.r[v0]);
        st8((reg(c, s5) + 152u), static_cast<std::uint8_t>(0u));
        c.r[v0].d[0] = ld16((reg(c, s5)));
        li(c, v0, reg(c, v0) + 1u);
        c.budget -= 15;
        st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0)));
        c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
        c.budget -= 1;
        c.budget -= 2;
        CALL(0x0018BAE0u, 0x0018B354u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x0018BEE0u, 0x0018B35Cu);
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 128u));
        c.f[20] = ld32((sp0));
        ld128((sp0 + 112u) & ~15u, c.r[s6]);
        ld128((sp0 + 96u) & ~15u, c.r[s5]);
        ld128((sp0 + 80u) & ~15u, c.r[s4]);
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 10;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
    }
    li(c, v0, 0u + 11u);
    c.budget -= 3;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 0u + 10u);
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            c.budget -= 2;
            if (c.r[v1].d[0] != 0ull) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
                c.budget -= 2;
                CALL(0x0018BAE0u, 0x0018B354u);
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x0018BEE0u, 0x0018B35Cu);
                c.budget -= 2;
                c.r[ra].d[0] = ld64((sp0 + 128u));
                c.f[20] = ld32((sp0));
                ld128((sp0 + 112u) & ~15u, c.r[s6]);
                ld128((sp0 + 96u) & ~15u, c.r[s5]);
                ld128((sp0 + 80u) & ~15u, c.r[s4]);
                ld128((sp0 + 64u) & ~15u, c.r[s3]);
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 10;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
            }
            li(c, v1, ld32((reg(c, s5) + 148u)));
            c.r[v0].sd[0] = sx(0x00460000u);
            li(c, v0, reg(c, v0) + 24872u);
            li(c, v1, reg(c, v1) << 2);
            li(c, v0, reg(c, v0) + reg(c, v1));
            li(c, v0, ld32((reg(c, v0))));
            c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 9;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = 0ull + 0ull;
                if (t) {
                    c.r[s1].d[0] = c.r[s5].d[0] + 0ull;
                    c.budget -= 1;
                    { bool again;
                    do {
                        c.budget -= 2;
                        li(c, a0, 0u + 80u); CALL(0x00100590u, 0x0018B370u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            st32((reg(c, v0) + 4u), 0u);
                            c.r[v1].sd[0] = sx(0x3F800000u);
                            st32((reg(c, v0) + 8u), 0u);
                            st32((reg(c, v0) + 16u), 0u);
                            st32((reg(c, v0) + 20u), 0u);
                            st32((reg(c, v0) + 24u), 0u);
                            st32((reg(c, v0) + 28u), reg(c, v1));
                            st32((reg(c, v0) + 32u), 0u);
                            st32((reg(c, v0) + 36u), 0u);
                            st32((reg(c, v0) + 40u), 0u);
                            st32((reg(c, v0) + 44u), reg(c, v1));
                            st32((reg(c, v0) + 52u), 0u);
                            st32((reg(c, v0) + 56u), 0u);
                            c.budget -= 15;
                            st32((reg(c, v0) + 64u), 0u);
                            if (c.budget < 0 && preempt(c)) { c.pc = 0x0018B378u | kUnwind; return true; }
                        }
                        st32((reg(c, s1) + 64u), reg(c, v0));
                        li(c, v1, ld32((reg(c, s5) + 148u)));
                        c.r[v0].sd[0] = sx(0x00460000u);
                        li(c, s0, ld32((reg(c, s1) + 64u)));
                        li(c, v0, reg(c, v0) + 24896u);
                        li(c, a1, ld32((reg(c, s5) + 60u)));
                        c.r[a3].d[0] = 0ull + 0ull;
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v1, reg(c, s2) + reg(c, v1));
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        li(c, a2, ld32((reg(c, v0))));
                        c.budget -= 14;
                        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0018C680u, 0x0018B3B0u);
                        li(c, v0, ld32((reg(c, s5) + 148u)));
                        c.budget -= 3;
                        if (c.r[v0].d[0] != 0ull) {
                            li(c, v0, 0u + 1u);
                            c.budget -= 3;
                            { const bool t = 0ull == 0ull; st8((reg(c, s0) + 76u), static_cast<std::uint8_t>(reg(c, v0)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018B3C0u | kUnwind; return true; } goto L_0018B3C0; } }
                        }
                        c.budget -= 1;
L_0018B3C0:;
                        li(c, a0, ld32((reg(c, s0) + 8u)));
                        li(c, t9, ld32((reg(c, a0) + 8u)));
                        li(c, t9, ld32((reg(c, t9) + 40u)));
                        c.budget -= 5;
                        VCALL(0x0018B3D4u);
                        li(c, a0, ld32((reg(c, s0) + 56u)));
                        li(c, t9, ld32((reg(c, a0) + 8u)));
                        li(c, t9, ld32((reg(c, t9) + 40u)));
                        c.budget -= 5;
                        VCALL(0x0018B3E8u);
                        c.budget -= 2;
                        CALL(0x001363C0u, 0x0018B3F0u);
                        li(c, a1, ld32((reg(c, v0) + 8u)));
                        c.budget -= 3;
                        if (c.r[a1].d[0] != 0ull) {
                            li(c, a1, reg(c, a1) + 672u);
                            c.budget -= 1;
                        }
                        li(c, a0, ld32((reg(c, s0) + 64u)));
                        li(c, t9, ld32((reg(c, a0) + 16u)));
                        li(c, t9, ld32((reg(c, t9) + 36u)));
                        c.budget -= 5;
                        VCALL(0x0018B414u);
                        st32((reg(c, s1) + 160u), 0u);
                        c.r[v0].sd[0] = sx(0x3F800000u);
                        st32((reg(c, s1) + 184u), reg(c, v0));
                        li(c, s2, reg(c, s2) + 1u);
                        li(c, v1, ld32((reg(c, s5) + 148u)));
                        c.r[v0].sd[0] = sx(0x00460000u);
                        li(c, v0, reg(c, v0) + 24872u);
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        li(c, v0, ld32((reg(c, v0))));
                        c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                        c.budget -= 13;
                        again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);
                        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018B368u | kUnwind; return true; } }
                    } while (again); }
                    c.budget -= 2;
                    li(c, v0, ld32((reg(c, s5) + 148u)));
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x0018AB38u | kUnwind; return true; }
                } else {
                    li(c, v0, ld32((reg(c, s5) + 148u)));
                    c.budget -= 1;
                }
            }
            c.budget -= 2;
            if (c.r[v0].d[0] == 0ull) {
                li(c, v0, 0u + 1u);
                c.budget -= 3;
                st8((reg(c, s5) + 208u), static_cast<std::uint8_t>(reg(c, v0)));
                if (c.budget < 0 && preempt(c)) { c.pc = 0x0018AB40u | kUnwind; return true; }
            }
            li(c, v1, 0u + 1u);
            c.r[v0].sd[0] = sx(0x00460000u);
            st8((reg(c, s5) + 152u), static_cast<std::uint8_t>(reg(c, v1)));
            li(c, v0, reg(c, v0) + 24872u);
            st32((reg(c, s5) + 156u), 0u);
            st32((reg(c, s5) + 144u), reg(c, v1));
            li(c, v1, ld32((reg(c, s5) + 148u)));
            li(c, v1, reg(c, v1) << 2);
            li(c, v0, reg(c, v0) + reg(c, v1));
            li(c, v0, ld32((reg(c, v0))));
            c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 13;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s4].d[0] = 0ull + 0ull;
                if (!t) {
                    c.r[s3].d[0] = c.r[s5].d[0] + 0ull;
                    li(c, s2, sp0 + 324u);
                    li(c, s1, sp0 + 308u);
                    li(c, s0, sp0 + 328u);
                    li(c, s6, sp0 + 312u);
                    c.budget -= 5;
                    { bool again;
                    do {
                        c.budget -= 2;
                        li(c, a0, 0u + 124u); CALL(0x00100590u, 0x0018AB90u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            c.r[a0].sd[0] = sx(0x004C0000u);
                            c.r[v1].sd[0] = sx(0x004C0000u);
                            li(c, a0, reg(c, a0) - 20416u);
                            li(c, v1, reg(c, v1) - 25808u);
                            st32((reg(c, v0)), reg(c, a0));
                            st32((reg(c, v0) + 100u), reg(c, v1));
                            st32((reg(c, v0) + 4u), 0u);
                            st32((reg(c, v0) + 8u), 0u);
                            st32((reg(c, v0) + 12u), 0u);
                            st32((reg(c, v0) + 16u), 0u);
                            st32((reg(c, v0) + 24u), 0u);
                            st32((reg(c, v0) + 28u), 0u);
                            st32((reg(c, v0) + 32u), 0u);
                            st32((reg(c, v0) + 36u), 0u);
                            st8((reg(c, v0) + 40u), static_cast<std::uint8_t>(0u));
                            st32((reg(c, v0) + 76u), 0u);
                            st32((reg(c, v0) + 80u), 0u);
                            st32((reg(c, v0) + 84u), 0u);
                            c.budget -= 20;
                            st32((reg(c, v0) + 88u), 0u);
                            if (c.budget < 0 && preempt(c)) { c.pc = 0x0018AB98u | kUnwind; return true; }
                        }
                        st32((reg(c, s3) + 80u), reg(c, v0));
                        li(c, a0, ld32((reg(c, s3) + 80u)));
                        li(c, t9, ld32((reg(c, a0))));
                        li(c, t9, ld32((reg(c, t9) + 8u)));
                        c.budget -= 6;
                        VCALL(0x0018ABB0u);
                        c.budget -= 2;
                        li(c, a0, 0u + 124u); CALL(0x00100590u, 0x0018ABB8u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            c.r[v1].sd[0] = sx(0x004C0000u);
                            li(c, v1, reg(c, v1) - 20416u);
                            st32((reg(c, v0)), reg(c, v1));
                            c.r[v1].sd[0] = sx(0x004C0000u);
                            li(c, v1, reg(c, v1) - 25808u);
                            st32((reg(c, v0) + 100u), reg(c, v1));
                            st32((reg(c, v0) + 4u), 0u);
                            st32((reg(c, v0) + 8u), 0u);
                            st32((reg(c, v0) + 12u), 0u);
                            st32((reg(c, v0) + 16u), 0u);
                            st32((reg(c, v0) + 24u), 0u);
                            st32((reg(c, v0) + 28u), 0u);
                            st32((reg(c, v0) + 32u), 0u);
                            st32((reg(c, v0) + 36u), 0u);
                            st8((reg(c, v0) + 40u), static_cast<std::uint8_t>(0u));
                            st32((reg(c, v0) + 76u), 0u);
                            st32((reg(c, v0) + 80u), 0u);
                            st32((reg(c, v0) + 84u), 0u);
                            c.budget -= 20;
                            { const bool t = 0ull == 0ull; st32((reg(c, v0) + 88u), 0u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018ABC0u | kUnwind; return true; } goto L_0018ABC0; } }
                        }
L_0018ABC0:;
                        st32((reg(c, s3) + 96u), reg(c, v0));
                        li(c, a0, ld32((reg(c, s3) + 96u)));
                        li(c, t9, ld32((reg(c, a0))));
                        li(c, t9, ld32((reg(c, t9) + 8u)));
                        c.budget -= 6;
                        VCALL(0x0018ABD8u);
                        li(c, a0, sp0 + 320u);
                        c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
                        c.budget -= 4;
                        c.r[a2].d[0] = 0ull + 0ull; CALL(0x0018C2E0u, 0x0018ABE8u);
                        li(c, a0, sp0 + 304u);
                        c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
                        c.budget -= 4;
                        li(c, a2, 0u + 1u); CALL(0x0018C2E0u, 0x0018ABF8u);
                        li(c, a0, ld32((reg(c, s3) + 80u)));
                        c.f[12] = ld32((sp0 + 320u));
                        li(c, t9, ld32((reg(c, a0))));
                        li(c, t9, ld32((reg(c, t9) + 16u)));
                        c.budget -= 6;
                        c.f[13] = ld32((reg(c, s2))); VCALL(0x0018AC10u);
                        li(c, a0, ld32((reg(c, s3) + 80u)));
                        li(c, t9, ld32((reg(c, a0))));
                        li(c, t9, ld32((reg(c, t9) + 28u)));
                        c.budget -= 5;
                        li(c, a1, 0u + 2u); VCALL(0x0018AC24u);
                        li(c, a0, ld32((reg(c, s3) + 80u)));
                        c.r[v0].sd[0] = sx(0x41A00000u);
                        c.f[13] = ld32((reg(c, s1)));
                        c.f[14] = reg(c, v0);
                        li(c, t9, ld32((reg(c, a0))));
                        li(c, t9, ld32((reg(c, t9) + 40u)));
                        c.budget -= 8;
                        c.f[12] = ld32((sp0 + 304u)); VCALL(0x0018AC44u);
                        li(c, a0, ld32((reg(c, s3) + 96u)));
                        c.r[v0].sd[0] = sx(0x44610000u);
                        c.f[13] = reg(c, v0);
                        li(c, t9, ld32((reg(c, a0))));
                        li(c, t9, ld32((reg(c, t9) + 16u)));
                        c.budget -= 7;
                        c.f[12] = ld32((reg(c, s0))); VCALL(0x0018AC60u);
                        li(c, a0, ld32((reg(c, s3) + 96u)));
                        li(c, t9, ld32((reg(c, a0))));
                        li(c, t9, ld32((reg(c, t9) + 28u)));
                        c.budget -= 5;
                        li(c, a1, 0u + 2u); VCALL(0x0018AC74u);
                        li(c, a0, ld32((reg(c, s3) + 96u)));
                        c.r[v1].sd[0] = sx(0x42C80000u);
                        c.r[v0].sd[0] = sx(0x41A00000u);
                        c.f[13] = reg(c, v1);
                        c.f[14] = reg(c, v0);
                        li(c, t9, ld32((reg(c, a0))));
                        li(c, t9, ld32((reg(c, t9) + 40u)));
                        c.budget -= 9;
                        c.f[12] = ld32((reg(c, s6))); VCALL(0x0018AC98u);
                        c.f[0] = reg(c, s4);
                        c.r[v0].sd[0] = sx(0x41200000u);
                        c.f[1] = reg(c, v0);
                        c.r[v1].sd[0] = sx(0x3F800000u);
                        c.f[0] = fp::cvt_s_w(c.f[0]);
                        li(c, s4, reg(c, s4) + 1u);
                        c.r[v0].sd[0] = sx(0x00460000u);
                        li(c, v0, reg(c, v0) + 24872u);
                        c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
                        st32((reg(c, s3) + 112u), c.f[0]);
                        st32((reg(c, s3) + 128u), reg(c, v1));
                        li(c, v1, ld32((reg(c, s5) + 148u)));
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        li(c, v0, ld32((reg(c, v0))));
                        c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                        c.budget -= 18;
                        again = c.r[v0].d[0] != 0ull; li(c, s3, reg(c, s3) + 4u);
                        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018AB88u | kUnwind; return true; } }
                    } while (again); }
                }
            }
            st32((reg(c, s5) + 176u), 0u);
            li(c, a0, 0u + 400u);
            c.budget -= 4;
            st32((reg(c, s5) + 180u), 0u); CALL(0x00100590u, 0x0018ACF0u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                if (t) {
                    c.r[v0].sd[0] = sx(0x004C0000u);
                    li(c, v0, reg(c, v0) - 11504u);
                    li(c, a0, reg(c, s0) + 64u);
                    st32((reg(c, s0) + 388u), reg(c, v0));
                    li(c, a1, 0u + 1u);
                    st32((reg(c, s0) + 16u), 0u);
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    st32((reg(c, s0) + 20u), 0u);
                    st32((reg(c, s0) + 24u), 0u);
                    st32((reg(c, s0) + 28u), reg(c, v0));
                    st32((reg(c, s0) + 32u), 0u);
                    st32((reg(c, s0) + 36u), 0u);
                    st32((reg(c, s0) + 40u), 0u);
                    st32((reg(c, s0) + 44u), reg(c, v0));
                    st32((reg(c, s0) + 48u), 0u);
                    st32((reg(c, s0) + 52u), 0u);
                    st32((reg(c, s0) + 56u), 0u);
                    c.budget -= 19;
                    st32((reg(c, s0) + 60u), reg(c, v0)); CALL(0x0014AD90u, 0x0018B59Cu);
                    st32((reg(c, s0) + 368u), 0u);
                    st32((reg(c, s0) + 372u), 0u);
                    st32((reg(c, s0) + 376u), 0u);
                    st32((reg(c, s0) + 380u), 0u);
                    c.budget -= 6;
                    st8((reg(c, s0) + 384u), static_cast<std::uint8_t>(0u));
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x0018ACF8u | kUnwind; return true; }
                }
            }
            st32((reg(c, s5) + 200u), reg(c, s0));
            c.budget -= 3;
            li(c, a0, ld32((reg(c, s5) + 200u))); CALL(0x00189070u, 0x0018AD04u);
            c.budget -= 2;
            li(c, a0, 0u + 400u); CALL(0x00100590u, 0x0018AD0Cu);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                if (t) {
                    c.r[v1].sd[0] = sx(0x004C0000u);
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    li(c, v1, reg(c, v1) - 11504u);
                    li(c, a0, reg(c, s0) + 64u);
                    st32((reg(c, s0) + 388u), reg(c, v1));
                    li(c, a1, 0u + 1u);
                    st32((reg(c, s0) + 16u), 0u);
                    st32((reg(c, s0) + 20u), 0u);
                    st32((reg(c, s0) + 24u), 0u);
                    st32((reg(c, s0) + 28u), reg(c, v0));
                    st32((reg(c, s0) + 32u), 0u);
                    st32((reg(c, s0) + 36u), 0u);
                    st32((reg(c, s0) + 40u), 0u);
                    st32((reg(c, s0) + 44u), reg(c, v0));
                    st32((reg(c, s0) + 48u), 0u);
                    st32((reg(c, s0) + 52u), 0u);
                    st32((reg(c, s0) + 56u), 0u);
                    c.budget -= 19;
                    st32((reg(c, s0) + 60u), reg(c, v0)); CALL(0x0014AD90u, 0x0018B600u);
                    st32((reg(c, s0) + 368u), 0u);
                    st32((reg(c, s0) + 372u), 0u);
                    st32((reg(c, s0) + 376u), 0u);
                    st32((reg(c, s0) + 380u), 0u);
                    c.budget -= 6;
                    st8((reg(c, s0) + 384u), static_cast<std::uint8_t>(0u));
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x0018AD14u | kUnwind; return true; }
                }
            }
            st32((reg(c, s5) + 204u), reg(c, s0));
            c.budget -= 3;
            li(c, a0, ld32((reg(c, s5) + 204u))); CALL(0x00189070u, 0x0018AD20u);
            st32((sp0 + 256u), 0u);
            c.r[v0].sd[0] = sx(0x3F000000u);
            st32((sp0 + 260u), 0u);
            st32((sp0 + 264u), 0u);
            st32((sp0 + 268u), 0u);
            ld128((sp0 + 256u) & ~15u, c.r[a0]);
            li(c, v1, ld32((reg(c, s5) + 204u)));
            st32((sp0 + 252u), reg(c, v0));
            c.r[v0].sd[0] = sx(0x00460000u);
            st32((sp0 + 240u), 0u);
            c.f[1] = ld32((reg(c, v0) + 21944u));
            st32((sp0 + 244u), 0u);
            st32((sp0 + 248u), 0u);
            st128((reg(c, v1) + 48u) & ~15u, c.r[a0]);
            li(c, a0, ld32((reg(c, s5) + 204u)));
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.f[0] = reg(c, v0);
            ld128((sp0 + 240u) & ~15u, c.r[v0]);
            c.f[12] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            ld128((reg(c, a0) + 48u) & ~15u, c.r[v1]);
            st128((reg(c, a0) + 32u) & ~15u, c.r[v1]);
            st32((reg(c, a0)), 0u);
            st128((reg(c, a0) + 16u) & ~15u, c.r[v0]);
            li(c, v0, ld32((reg(c, s5) + 204u)));
            c.budget -= 26;
            li(c, a0, reg(c, v0) + 64u); CALL(0x0014C5F0u, 0x0018AD88u);
            c.budget -= 2;
            CALL(0x001363C0u, 0x0018AD90u);
            li(c, a1, ld32((reg(c, v0) + 8u)));
            c.budget -= 3;
            if (c.r[a1].d[0] != 0ull) {
                li(c, a1, reg(c, a1) + 672u);
                c.budget -= 1;
            }
            li(c, a0, ld32((reg(c, s5) + 204u)));
            li(c, t9, ld32((reg(c, a0) + 388u)));
            li(c, t9, ld32((reg(c, t9) + 8u)));
            c.budget -= 5;
            VCALL(0x0018ADB4u);
            st8((reg(c, s5) + 209u), static_cast<std::uint8_t>(0u));
            li(c, v0, 0u + 100u);
            c.budget -= 4;
            st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0)));
            c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
            c.budget -= 1;
            c.budget -= 2;
            CALL(0x0018BAE0u, 0x0018B354u);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x0018BEE0u, 0x0018B35Cu);
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 128u));
            c.f[20] = ld32((sp0));
            ld128((sp0 + 112u) & ~15u, c.r[s6]);
            ld128((sp0 + 96u) & ~15u, c.r[s5]);
            ld128((sp0 + 80u) & ~15u, c.r[s4]);
            ld128((sp0 + 64u) & ~15u, c.r[s3]);
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 10;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
        }
        li(c, v0, 0u + 1u);
        st8((reg(c, s5) + 209u), static_cast<std::uint8_t>(reg(c, v0)));
        c.r[v0].d[0] = ld16((reg(c, s5)));
        li(c, v0, reg(c, v0) + 1u);
        st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0)));
        c.budget -= 5;
    }
    c.budget -= 2;
    CALL(0x00135C90u, 0x0018ADE0u);
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(0x0013B180u, 0x0018ADECu);
    c.budget -= 2;
    c.r[s0].d[0] = c.r[v0].d[0] & 65535ull; CALL(0x00135C90u, 0x0018ADF4u);
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(0x0013B120u, 0x0018AE00u);
    c.r[s2].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, a0, ld32((reg(c, s5) + 204u)));
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[12] = ld32((reg(c, v0) + 5904u));
    c.budget -= 6;
    c.r[s1].d[0] = 0ull + 0ull; CALL(0x00188AC0u, 0x0018AE18u);
    c.r[v1].d[0] = c.r[s2].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[v1].d[0] & 16ull;
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, s1, 0u - 1u);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0018AE38u | kUnwind; return true; }
    } else {
        c.r[v0].d[0] = c.r[v1].d[0] & 64ull;
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            li(c, s1, 0u + 1u);
            c.budget -= 1;
        }
    }
    c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 3;
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x0018BCE0u, 0x0018AE44u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0018AF04; } }
    c.r[v1].d[0] = c.r[s0].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[v1].d[0] & 16384ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = 0ull + 0ull;  if (t) { goto L_0018B620; } }
    c.r[v0].d[0] = c.r[v1].d[0] & 8192ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a2].sd[0] = sx(0x003E0000u);
        li(c, a1, sp0 + 144u);
        li(c, a2, reg(c, a2) - 496u);
        li(c, a0, 0u + 8u);
        c.budget -= 4;
        { bool again;
        do {
            c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a2))));
            li(c, a0, reg(c, a0) - 1u);
            c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a2) + 2u)));
            st16((reg(c, a1)), static_cast<std::uint16_t>(reg(c, v1)));
            st16((reg(c, a1) + 2u), static_cast<std::uint16_t>(reg(c, v0)));
            li(c, a2, reg(c, a2) + 4u);
            c.budget -= 8;
            again = c.r[a0].sd[0] > 0; li(c, a1, reg(c, a1) + 4u);
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018AE78u | kUnwind; return true; } }
        } while (again); }
        li(c, v0, ld32((reg(c, s5) + 60u)));
        li(c, a0, ld32((reg(c, v0) + 1268u)));
        c.budget -= 4;
        if (c.r[a0].d[0] != 0ull) {
            c.r[a1].d[0] = ld16((sp0 + 148u));
            li(c, a2, 0u + 127u);
            c.budget -= 4;
            li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x0018AEB8u);
        }
        li(c, v0, 0u + 2u);
        c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        st32((reg(c, s5) + 180u), reg(c, v0));
        c.budget -= 3;
    }
L_0018AEC4:;
    c.budget -= 2;
    if (c.r[s0].d[0] != 0ull) {
        li(c, v0, 0u + 1u);
        st32((reg(c, s5) + 176u), reg(c, v0));
        li(c, v1, ld32((reg(c, s5) + 148u)));
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v0, reg(c, v0) + 24872u);
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, ld32((reg(c, v0))));
        c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 11;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s4].d[0] = 0ull + 0ull;
            if (t) {
                c.r[v0].sd[0] = sx(0x00460000u);
                c.r[s3].d[0] = c.r[s5].d[0] + 0ull;
                c.f[20] = ld32((reg(c, v0) + 24968u));
                li(c, s2, sp0 + 292u);
                li(c, s1, sp0 + 276u);
                li(c, s0, sp0 + 296u);
                li(c, s6, sp0 + 280u);
                c.budget -= 7;
                { bool again;
                do {
                    li(c, v0, ld32((reg(c, s3) + 64u)));
                    li(c, a2, 0u + 1u);
                    li(c, a0, sp0 + 288u);
                    c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
                    li(c, v0, ld32((reg(c, v0) + 64u)));
                    c.budget -= 7;
                    st8((reg(c, v0) + 76u), static_cast<std::uint8_t>(reg(c, a2))); CALL(0x0018C2E0u, 0x0018B6E0u);
                    li(c, a0, sp0 + 272u);
                    c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
                    c.budget -= 4;
                    li(c, a2, 0u + 2u); CALL(0x0018C2E0u, 0x0018B6F0u);
                    li(c, a0, ld32((reg(c, s3) + 80u)));
                    c.f[12] = ld32((sp0 + 288u));
                    li(c, t9, ld32((reg(c, a0))));
                    li(c, t9, ld32((reg(c, t9) + 16u)));
                    c.budget -= 6;
                    c.f[13] = ld32((reg(c, s2))); VCALL(0x0018B708u);
                    li(c, a0, ld32((reg(c, s3) + 80u)));
                    li(c, t9, ld32((reg(c, a0))));
                    li(c, t9, ld32((reg(c, t9) + 28u)));
                    c.budget -= 5;
                    li(c, a1, 0u + 1u); VCALL(0x0018B71Cu);
                    li(c, a0, ld32((reg(c, s3) + 80u)));
                    c.r[v0].sd[0] = sx(0x420C0000u);
                    c.f[13] = ld32((reg(c, s1)));
                    c.f[14] = reg(c, v0);
                    li(c, t9, ld32((reg(c, a0))));
                    li(c, t9, ld32((reg(c, t9) + 40u)));
                    c.budget -= 8;
                    c.f[12] = ld32((sp0 + 272u)); VCALL(0x0018B73Cu);
                    li(c, a0, ld32((reg(c, s3) + 96u)));
                    c.r[v0].sd[0] = sx(0x42C80000u);
                    c.f[13] = reg(c, v0);
                    li(c, t9, ld32((reg(c, a0))));
                    li(c, t9, ld32((reg(c, t9) + 16u)));
                    c.budget -= 7;
                    c.f[12] = ld32((reg(c, s0))); VCALL(0x0018B758u);
                    li(c, a0, ld32((reg(c, s3) + 96u)));
                    li(c, t9, ld32((reg(c, a0))));
                    li(c, t9, ld32((reg(c, t9) + 28u)));
                    c.budget -= 5;
                    li(c, a1, 0u + 1u); VCALL(0x0018B76Cu);
                    li(c, a0, ld32((reg(c, s3) + 96u)));
                    c.r[v0].sd[0] = sx(0x420C0000u);
                    c.f[13] = 0u;
                    c.f[14] = reg(c, v0);
                    li(c, t9, ld32((reg(c, a0))));
                    li(c, t9, ld32((reg(c, t9) + 40u)));
                    c.budget -= 8;
                    c.f[12] = ld32((reg(c, s6))); VCALL(0x0018B78Cu);
                    li(c, s4, reg(c, s4) + 1u);
                    c.r[v0].sd[0] = sx(0x00460000u);
                    c.f[0] = reg(c, s4);
                    c.r[v1].sd[0] = sx(0x3F800000u);
                    li(c, v0, reg(c, v0) + 24872u);
                    c.f[0] = fp::cvt_s_w(c.f[0]);
                    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]);
                    st32((reg(c, s3) + 112u), c.f[0]);
                    st32((reg(c, s3) + 128u), reg(c, v1));
                    li(c, v1, ld32((reg(c, s5) + 148u)));
                    li(c, v1, reg(c, v1) << 2);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, v0, ld32((reg(c, v0))));
                    c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 16;
                    again = c.r[v0].d[0] != 0ull; li(c, s3, reg(c, s3) + 4u);
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018B6C4u | kUnwind; return true; } }
                } while (again); }
                c.budget -= 2;
                st32((reg(c, s5) + 144u), 0u);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x0018AEFCu | kUnwind; return true; }
            } else {
                st32((reg(c, s5) + 144u), 0u);
                c.budget -= 1;
            }
        }
        li(c, v0, 0u + 100u);
        st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0)));
        c.budget -= 2;
    }
L_0018AF04:;
    li(c, v0, ld32((reg(c, s5) + 148u)));
    c.r[a1].sd[0] = sx(0x00460000u);
    li(c, a1, reg(c, a1) + 24872u);
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, a1) + reg(c, v0));
    li(c, v0, ld32((reg(c, v0))));
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 9;
    { const bool t = c.r[at].d[0] == 0ull; c.r[a3].d[0] = 0ull + 0ull;  if (t) { goto L_0018B348; } }
    c.r[t1].sd[0] = sx(0x3C230000u);
    c.r[a2].d[0] = c.r[s5].d[0] + 0ull;
    c.r[t2].d[0] = c.r[t1].d[0] | 55050ull;
    li(c, a0, sp0 + 228u);
    c.r[t1].sd[0] = sx(0x3E990000u);
    li(c, v1, sp0 + 232u);
    c.r[t1].d[0] = c.r[t1].d[0] | 39322ull;
    li(c, v0, sp0 + 236u);
    c.f[1] = reg(c, t1);
    c.r[t0].sd[0] = sx(0x00510000u);
    c.f[4] = reg(c, t2);
    c.r[t3].sd[0] = sx(0x3F800000u);
    c.r[t1].sd[0] = sx(0x43800000u);
    c.f[2] = 0u;
    c.f[5] = reg(c, t1);
    c.budget -= 15;
    { bool again;
    do {
        c.f[0] = ld32((reg(c, a2) + 160u));
        li(c, t1, ld32((reg(c, a2) + 64u)));
        c.f[0] = fp::ee::add(c.fcr31, c.f[5], c.f[0]);
        st32((reg(c, t1) + 16u), c.f[0]);
        li(c, t1, ld32((reg(c, s5) + 148u)));
        li(c, t1, reg(c, t1) << 2);
        li(c, t1, reg(c, a1) + reg(c, t1));
        li(c, t1, ld32((reg(c, t1))));
        c.r[at].d[0] = 0ll < c.r[t1].sd[0] ? 1ull : 0ull;
        c.budget -= 11;
        { const bool t = c.r[at].d[0] == 0ull; c.r[t4].d[0] = 0ull + 0ull;
            if (!t) {
                c.r[t2].d[0] = c.r[s5].d[0] + 0ull;
                c.budget -= 2;
                { bool again;
                do {
                    li(c, t1, ld32((reg(c, s5) + 156u)));
                    c.budget -= 3;
                    if (c.r[t4].d[0] == c.r[t1].d[0]) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; st32((reg(c, t2) + 184u), reg(c, t3));  if (t) { goto L_0018AFD0; } }
                    }
                    c.f[0] = ld32((reg(c, t2) + 184u));
                    c.f[3] = ld32((reg(c, t0) + 5904u));
                    c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
                    c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[4], c.f[3]);
                    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
                    c.budget -= 7;
                    { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, t2) + 184u), c.f[0]);
                        if (!t) {
                            st32((reg(c, t2) + 184u), c.f[1]);
                            c.budget -= 1;
                        }
                    }
L_0018AFD0:;
                    li(c, t1, ld32((reg(c, s5) + 148u)));
                    li(c, t4, reg(c, t4) + 1u);
                    li(c, t1, reg(c, t1) << 2);
                    li(c, t1, reg(c, a1) + reg(c, t1));
                    li(c, t1, ld32((reg(c, t1))));
                    c.r[t1].d[0] = c.r[t4].sd[0] < c.r[t1].sd[0] ? 1ull : 0ull;
                    c.budget -= 8;
                    again = c.r[t1].d[0] != 0ull; li(c, t2, reg(c, t2) + 4u);
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018AF98u | kUnwind; return true; } }
                } while (again); }
            }
        }
        st32((reg(c, v0)), reg(c, t3));
        c.f[0] = ld32((reg(c, a2) + 184u));
        li(c, t1, ld32((reg(c, a2) + 64u)));
        li(c, a3, reg(c, a3) + 1u);
        st32((sp0 + 224u), c.f[0]);
        st32((reg(c, a0)), c.f[0]);
        st32((reg(c, v1)), c.f[0]);
        ld128((sp0 + 224u) & ~15u, c.r[t2]);
        st128((reg(c, t1) + 32u) & ~15u, c.r[t2]);
        li(c, t1, ld32((reg(c, s5) + 148u)));
        li(c, t1, reg(c, t1) << 2);
        li(c, t1, reg(c, a1) + reg(c, t1));
        li(c, t1, ld32((reg(c, t1))));
        c.r[t1].d[0] = c.r[a3].sd[0] < c.r[t1].sd[0] ? 1ull : 0ull;
        c.budget -= 16;
        again = c.r[t1].d[0] != 0ull; li(c, a2, reg(c, a2) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018AF64u | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    CALL(0x0018BAE0u, 0x0018B354u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x0018BEE0u, 0x0018B35Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 128u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 10;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
L_0018B0BC:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[12] = ld32((reg(c, v0) + 5904u));
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s5) + 200u))); CALL(0x00188AC0u, 0x0018B0CCu);
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s5) + 200u))); CALL(0x00188A10u, 0x0018B0D4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0018B348; } }
    c.r[v0].d[0] = ld16((reg(c, s5)));
    li(c, v0, reg(c, v0) + 1u);
    st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 3;
L_0018B0E8:;
    li(c, v0, ld32((reg(c, s5) + 60u)));
    li(c, v1, 0u + 1u);
    c.budget -= 4;
    st8((reg(c, v0) + 1364u), static_cast<std::uint8_t>(reg(c, v1))); CALL(0x001363C0u, 0x0018B0F8u);
    li(c, a1, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[12] = ld32((reg(c, v0) + 21712u));
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s5) + 200u))); CALL(0x00188E40u, 0x0018B118u);
    c.r[v0].d[0] = ld16((reg(c, s5)));
    li(c, v0, reg(c, v0) + 1u);
    st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 3;
L_0018B124:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.r[v1].sd[0] = sx(0x3EAA0000u);
    c.f[0] = ld32((reg(c, v0) + 5904u));
    c.r[v1].d[0] = c.r[v1].d[0] | 43691ull;
    c.f[1] = reg(c, v1);
    li(c, a0, ld32((reg(c, s5) + 200u)));
    c.budget -= 8;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(0x00188AC0u, 0x0018B144u);
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s5) + 200u))); CALL(0x00188A10u, 0x0018B14Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0018B348; } }
    li(c, v0, 0u + 10u);
    c.budget -= 3;
    st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    CALL(0x0018BAE0u, 0x0018B354u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x0018BEE0u, 0x0018B35Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 128u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 10;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
L_0018B160:;
    li(c, v0, ld32((reg(c, s5) + 144u)));
    li(c, v1, 0u + 1u);
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != c.r[v1].d[0]; c.r[s3].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        if (t) {
            c.r[v0].sd[0] = sx(0x00510000u);
            c.r[v1].sd[0] = sx(0x3EAA0000u);
            c.f[0] = ld32((reg(c, v0) + 5904u));
            c.r[v1].d[0] = c.r[v1].d[0] | 43691ull;
            c.f[1] = reg(c, v1);
            li(c, a0, ld32((reg(c, s5) + 200u)));
            c.budget -= 8;
            c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(0x00188AC0u, 0x0018B82Cu);
            c.budget -= 2;
            li(c, v1, ld32((reg(c, s5) + 148u)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0018B174u | kUnwind; return true; }
        } else {
            li(c, v1, ld32((reg(c, s5) + 148u)));
            c.budget -= 1;
        }
    }
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, v0, reg(c, v0) + 24872u);
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v0, ld32((reg(c, v0))));
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 8;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull + 0ull;  if (t) { goto L_0018B1F0; } }
    c.r[v0].sd[0] = sx(0x00460000u);
    c.r[s1].d[0] = c.r[s5].d[0] + 0ull;
    c.f[20] = ld32((reg(c, v0) + 21960u));
    c.budget -= 3;
L_0018B1A0:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[2] = ld32((reg(c, s1) + 112u));
    c.f[1] = ld32((reg(c, v0) + 5904u));
    c.f[0] = 0u;
    c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 9;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s1) + 112u), c.f[1]);  if (t) { goto L_0018B834; } }
    c.r[s3].d[0] = 0ull + 0ull;
    c.budget -= 1;
L_0018B1C8:;
    li(c, v1, ld32((reg(c, s5) + 148u)));
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, s2, reg(c, s2) + 1u);
    li(c, v0, reg(c, v0) + 24872u);
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v0, ld32((reg(c, v0))));
    c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 10;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018B1A0u | kUnwind; return true; } goto L_0018B1A0; } }
L_0018B1F0:;
    c.budget -= 2;
    { const bool t = c.r[s3].d[0] == 0ull;  if (t) { goto L_0018B348; } }
    li(c, v1, ld32((reg(c, s5) + 144u)));
    li(c, v0, 0u + 1u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, v0, 0u + 30u);
        c.budget -= 3;
        st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0)));
        c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
        c.budget -= 1;
        c.budget -= 2;
        CALL(0x0018BAE0u, 0x0018B354u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x0018BEE0u, 0x0018B35Cu);
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 128u));
        c.f[20] = ld32((sp0));
        ld128((sp0 + 112u) & ~15u, c.r[s6]);
        ld128((sp0 + 96u) & ~15u, c.r[s5]);
        ld128((sp0 + 80u) & ~15u, c.r[s4]);
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 10;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
    }
    li(c, v0, 0u + 20u);
    c.budget -= 3;
    st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    CALL(0x0018BAE0u, 0x0018B354u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x0018BEE0u, 0x0018B35Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 128u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 10;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
L_0018B2BC:;
    li(c, v1, ld32((reg(c, s5) + 148u)));
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, v0, reg(c, v0) + 24872u);
    c.r[s3].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v0, ld32((reg(c, v0))));
    c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 10;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = 0ull + 0ull;  if (t) { goto L_0018B9F0; } }
L_0018B2E4:;
    c.budget -= 2;
    if (c.r[s3].d[0] != 0ull) {
        li(c, v0, ld32((reg(c, s5) + 200u)));
        li(c, a0, ld32((reg(c, v0) + 76u)));
        li(c, t9, ld32((reg(c, a0) + 16u)));
        li(c, t9, ld32((reg(c, t9) + 24u)));
        c.budget -= 6;
        VCALL(0x0018B304u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, ld32((reg(c, s5) + 204u)));
            li(c, a0, ld32((reg(c, v0) + 76u)));
            li(c, t9, ld32((reg(c, a0) + 16u)));
            li(c, t9, ld32((reg(c, t9) + 24u)));
            c.budget -= 6;
            VCALL(0x0018B324u);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x0018C0C0u, 0x0018B334u);
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x00136940u, 0x0018B33Cu);
                c.r[v0].d[0] = ld16((reg(c, s5)));
                li(c, v0, reg(c, v0) + 1u);
                st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0)));
                c.budget -= 3;
            }
        }
    }
L_0018B348:;
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    CALL(0x0018BAE0u, 0x0018B354u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x0018BEE0u, 0x0018B35Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 128u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 10;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
L_0018B620:;
    c.r[a2].sd[0] = sx(0x003E0000u);
    li(c, a1, sp0 + 176u);
    li(c, a2, reg(c, a2) - 496u);
    li(c, a0, 0u + 8u);
    c.budget -= 4;
    { bool again;
    do {
        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a2))));
        li(c, a0, reg(c, a0) - 1u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a2) + 2u)));
        st16((reg(c, a1)), static_cast<std::uint16_t>(reg(c, v1)));
        st16((reg(c, a1) + 2u), static_cast<std::uint16_t>(reg(c, v0)));
        li(c, a2, reg(c, a2) + 4u);
        c.budget -= 8;
        again = c.r[a0].sd[0] > 0; li(c, a1, reg(c, a1) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018B630u | kUnwind; return true; } }
    } while (again); }
    li(c, v0, ld32((reg(c, s5) + 60u)));
    li(c, a0, ld32((reg(c, v0) + 1268u)));
    c.budget -= 4;
    if (c.r[a0].d[0] != 0ull) {
        c.r[a1].d[0] = ld16((sp0 + 192u));
        li(c, a2, 0u + 127u);
        c.budget -= 4;
        li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x0018B670u);
    }
    li(c, v0, 0u + 1u);
    c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 4;
    st32((reg(c, s5) + 180u), reg(c, v0)); CALL(0x001363C0u, 0x0018B680u);
    li(c, a1, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[12] = ld32((reg(c, v0) + 21712u));
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s5) + 200u))); CALL(0x00188E40u, 0x0018B6A0u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018AEC4u | kUnwind; return true; } goto L_0018AEC4; } }
L_0018B7D4:;
    c.budget -= 2;
    CALL(0x001363C0u, 0x0018B7DCu);
    li(c, a1, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[12] = ld32((reg(c, v0) + 21712u));
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s5) + 200u))); CALL(0x00188CB0u, 0x0018B7FCu);
    c.r[v0].d[0] = ld16((reg(c, s5)));
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018B0BCu | kUnwind; return true; } goto L_0018B0BC; } }
L_0018B834:;
    li(c, a0, ld32((reg(c, s1) + 80u)));
    c.r[v0].sd[0] = sx(0x00510000u);
    li(c, t9, ld32((reg(c, a0))));
    li(c, t9, ld32((reg(c, t9) + 20u)));
    c.budget -= 6;
    c.f[12] = ld32((reg(c, v0) + 5904u)); VCALL(0x0018B84Cu);
    li(c, a0, ld32((reg(c, s1) + 96u)));
    c.r[v0].sd[0] = sx(0x00510000u);
    li(c, t9, ld32((reg(c, a0))));
    li(c, t9, ld32((reg(c, t9) + 20u)));
    c.budget -= 6;
    c.f[12] = ld32((reg(c, v0) + 5904u)); VCALL(0x0018B864u);
    li(c, v1, ld32((reg(c, s5) + 144u)));
    li(c, v0, 0u + 1u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].sd[0] = sx(0x00510000u);
        c.r[v1].sd[0] = sx(0x3D4C0000u);
        c.f[2] = ld32((reg(c, s1) + 128u));
        c.r[a0].d[0] = c.r[v1].d[0] | 52429ull;
        c.f[3] = ld32((reg(c, v0) + 5904u));
        c.r[v1].sd[0] = sx(0x3F800000u);
        c.f[1] = 0u;
        c.f[4] = reg(c, a0);
        c.f[0] = reg(c, v1);
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
        c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[3]);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 15;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s1) + 128u), c.f[1]);
            if (!t) {
                c.budget -= 2;
                st32((reg(c, s1) + 128u), c.f[0]);
            }
        }
    } else {
        c.r[v0].sd[0] = sx(0x3C230000u);
        c.r[v1].d[0] = c.r[v0].d[0] | 55051ull;
        c.r[v0].sd[0] = sx(0x00510000u);
        c.f[1] = ld32((reg(c, s1) + 128u));
        c.f[2] = ld32((reg(c, v0) + 5904u));
        c.f[0] = 0u;
        c.f[3] = reg(c, v1);
        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.f[1] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[2]);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 12;
        { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s1) + 128u), c.f[1]);
            if (!t) {
                st32((reg(c, s1) + 128u), c.f[0]);
                c.budget -= 2;
            }
        }
    }
    li(c, a0, ld32((reg(c, s1) + 80u)));
    li(c, t9, ld32((reg(c, a0))));
    li(c, t9, ld32((reg(c, t9) + 96u)));
    c.budget -= 5;
    li(c, s0, ld32((reg(c, s1) + 64u))); VCALL(0x0018B904u);
    c.f[1] = ld32((reg(c, s1) + 160u));
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((reg(c, s0) + 16u), c.f[0]);
    li(c, a0, ld32((reg(c, s1) + 80u)));
    li(c, t9, ld32((reg(c, a0))));
    li(c, t9, ld32((reg(c, t9) + 100u)));
    c.budget -= 8;
    VCALL(0x0018B924u);
    c.f[1] = ld32((reg(c, s1) + 160u));
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((reg(c, s0) + 20u), c.f[0]);
    li(c, a0, ld32((reg(c, s1) + 96u)));
    li(c, t9, ld32((reg(c, a0))));
    li(c, t9, ld32((reg(c, t9) + 96u)));
    c.budget -= 8;
    VCALL(0x0018B944u);
    c.r[v0].sd[0] = sx(0x42C80000u);
    c.f[1] = reg(c, v0);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
    st32((reg(c, s0) + 24u), c.f[0]);
    li(c, a0, ld32((reg(c, s1) + 96u)));
    li(c, t9, ld32((reg(c, a0))));
    li(c, t9, ld32((reg(c, t9) + 100u)));
    c.budget -= 11;
    VCALL(0x0018B970u);
    c.r[v0].sd[0] = sx(0x42C80000u);
    li(c, a0, reg(c, s0) + 32u);
    c.f[1] = reg(c, v0);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    st32((reg(c, s0) + 48u), c.f[0]);
    c.budget -= 9;
    c.f[12] = ld32((reg(c, s1) + 128u)); CALL(0x0015F010u, 0x0018B994u);
    li(c, a0, ld32((reg(c, s1) + 96u)));
    li(c, t9, ld32((reg(c, a0))));
    li(c, t9, ld32((reg(c, t9) + 136u)));
    c.budget -= 5;
    VCALL(0x0018B9A8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018B1C8u | kUnwind; return true; } goto L_0018B1C8; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[s3].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018B1C8u | kUnwind; return true; } goto L_0018B1C8; } }
L_0018B9B8:;
    li(c, a0, ld32((reg(c, s5) + 200u)));
    li(c, t9, ld32((reg(c, a0) + 388u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 5;
    VCALL(0x0018B9CCu);
    li(c, a0, ld32((reg(c, s5) + 204u)));
    li(c, t9, ld32((reg(c, a0) + 388u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 5;
    VCALL(0x0018B9E0u);
    c.r[v0].d[0] = ld16((reg(c, s5)));
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 4;
    st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0)));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0018B348u | kUnwind; return true; }
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    CALL(0x0018BAE0u, 0x0018B354u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x0018BEE0u, 0x0018B35Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 128u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 10;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
L_0018B9F0:;
    c.r[s1].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 1;
L_0018B9F4:;
    li(c, s0, ld32((reg(c, s1) + 64u)));
    li(c, v0, ld32((reg(c, s0) + 8u)));
    li(c, a0, ld32((reg(c, v0) + 12u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 7;
    VCALL(0x0018BA10u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0018BA58; } }
    c.r[v0].d[0] = 0ull + 0ull;
    c.budget -= 2;
L_0018BA20:;
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[s3].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018B2E4u | kUnwind; return true; } goto L_0018B2E4; } }
    }
    li(c, v1, ld32((reg(c, s5) + 148u)));
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, v0, reg(c, v0) + 24872u);
    li(c, s2, reg(c, s2) + 1u);
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v0, ld32((reg(c, v0))));
    c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 10;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018B9F4u | kUnwind; return true; } goto L_0018B9F4; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018B2E4u | kUnwind; return true; } goto L_0018B2E4; } }
L_0018BA58:;
    li(c, v0, ld32((reg(c, s0) + 56u)));
    li(c, a0, ld32((reg(c, v0) + 12u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 6;
    VCALL(0x0018BA70u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018BA20u | kUnwind; return true; } goto L_0018BA20; } }
    }
    li(c, a0, ld32((reg(c, s0) + 64u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 5;
    VCALL(0x0018BA94u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018BA20u | kUnwind; return true; } goto L_0018BA20; } }
    }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018BA20u | kUnwind; return true; } goto L_0018BA20; } }
}

// FUN_0018BEE0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14CC60, 18CA30, 3B1CC0, 3B2110. Evidencia: traduccion. Confianza: baja.
bool vec_func_0018BEE0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[v1].d[0] = ld8((reg(c, a0) + 152u));
    c.budget -= 8;
    { const bool t = c.r[v1].d[0] == 0ull; c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            li(c, a0, ld32((reg(c, s2) + 148u)));
            c.r[v1].sd[0] = sx(0x00460000u);
            li(c, v1, reg(c, v1) + 24872u);
            li(c, a0, reg(c, a0) << 2);
            li(c, v1, reg(c, v1) + reg(c, a0));
            li(c, v1, ld32((reg(c, v1))));
            c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
            c.budget -= 9;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s1].d[0] = 0ull + 0ull;
                if (!t) {
                    c.r[s0].d[0] = c.r[s2].d[0] + 0ull;
                    c.budget -= 1;
                    { bool again;
                    do {
                        li(c, v0, ld32((reg(c, s2) + 156u)));
                        c.budget -= 3;
                        if (c.r[v0].d[0] == c.r[s1].d[0]) {
                            li(c, v0, ld32((reg(c, s0) + 64u)));
                            li(c, a0, ld32((reg(c, v0) + 64u)));
                            c.budget -= 4;
                            li(c, a1, 0u + 1u); CALL(0x003B2110u, 0x0018BF44u);
                            li(c, a0, ld32((reg(c, s0) + 64u)));
                            c.r[v0].sd[0] = sx(0x00460000u);
                            li(c, a2, 0u + 1u);
                            li(c, v0, reg(c, v0) + 24800u);
                            c.r[a3].d[0] = c.r[a2].d[0] + 0ull;
                            st32((reg(c, a0) + 68u), 0u);
                            li(c, a1, ld32((reg(c, a0))));
                            li(c, t0, ld32((reg(c, a0) + 72u)));
                            li(c, v1, ld32((reg(c, a0) + 68u)));
                            li(c, t1, ld32((reg(c, a1) + 8u)));
                            li(c, a0, ld32((reg(c, a0) + 4u)));
                            li(c, a1, reg(c, t0) << 1);
                            li(c, a1, reg(c, a1) + reg(c, t0));
                            li(c, v1, reg(c, v1) + reg(c, a1));
                            li(c, v1, reg(c, v1) << 2);
                            li(c, v0, reg(c, v0) + reg(c, v1));
                            li(c, a1, ld32((reg(c, v0))));
                            li(c, v1, ld32((reg(c, t1) + 20u)));
                            li(c, a1, reg(c, a1) << 2);
                            li(c, v0, ld32((reg(c, t1) + 24u)));
                            li(c, v1, reg(c, v1) + reg(c, a1));
                            li(c, v1, ld32((reg(c, v1))));
                            c.budget -= 24;
                            li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x0014CC60u, 0x0018BFA4u);
                            c.budget -= 2;
                            { const bool t = 0ull == 0ull;  if (t) { goto L_0018C020; } }
                        }
                        li(c, v0, ld32((reg(c, s0) + 64u)));
                        li(c, a0, ld32((reg(c, v0) + 64u)));
                        c.budget -= 4;
                        c.r[a1].d[0] = 0ull + 0ull; CALL(0x003B2110u, 0x0018BFC0u);
                        li(c, a0, ld32((reg(c, s0) + 64u)));
                        li(c, a2, 0u + 1u);
                        c.r[v0].sd[0] = sx(0x00460000u);
                        c.r[a3].d[0] = c.r[a2].d[0] + 0ull;
                        li(c, v0, reg(c, v0) + 24800u);
                        st32((reg(c, a0) + 68u), reg(c, a2));
                        li(c, a1, ld32((reg(c, a0))));
                        li(c, t0, ld32((reg(c, a0) + 72u)));
                        li(c, v1, ld32((reg(c, a0) + 68u)));
                        li(c, t1, ld32((reg(c, a1) + 8u)));
                        li(c, a0, ld32((reg(c, a0) + 4u)));
                        li(c, a1, reg(c, t0) << 1);
                        li(c, a1, reg(c, a1) + reg(c, t0));
                        li(c, v1, reg(c, v1) + reg(c, a1));
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        c.budget -= 16;
                        li(c, a1, ld32((reg(c, v0))));
                        li(c, v1, ld32((reg(c, t1) + 20u)));
                        li(c, a1, reg(c, a1) << 2);
                        li(c, v0, ld32((reg(c, t1) + 24u)));
                        li(c, v1, reg(c, v1) + reg(c, a1));
                        li(c, v1, ld32((reg(c, v1))));
                        c.budget -= 8;
                        li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x0014CC60u, 0x0018C020u);
L_0018C020:;
                        c.r[v0].d[0] = ld8((reg(c, s2) + 209u));
                        c.budget -= 3;
                        if (c.r[v0].d[0] != 0ull) {
                            li(c, a0, ld32((reg(c, s0) + 64u)));
                            c.r[v0].sd[0] = sx(0x3F800000u);
                            c.f[12] = reg(c, v0);
                            ld128((reg(c, a0) + 16u) & ~15u, c.r[v1]);
                            li(c, v0, ld32((reg(c, a0) + 64u)));
                            st128((reg(c, v0) + 96u) & ~15u, c.r[v1]);
                            c.f[0] = ld32((reg(c, a0) + 48u));
                            li(c, v0, ld32((reg(c, a0) + 64u)));
                            st32((reg(c, v0) + 112u), c.f[0]);
                            c.budget -= 11;
                            li(c, a0, ld32((reg(c, a0) + 64u))); CALL(0x003B1CC0u, 0x0018C094u);
                            c.budget -= 2;
                            { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018C030u | kUnwind; return true; } goto L_0018C030; } }
                        }
                        c.budget -= 1;
L_0018C030:;
                        c.budget -= 2;
                        li(c, a0, ld32((reg(c, s0) + 64u))); CALL(0x0018CA30u, 0x0018C038u);
                        li(c, a0, ld32((reg(c, s2) + 148u)));
                        c.budget -= 1;
                        c.r[v1].sd[0] = sx(0x00460000u);
                        li(c, v1, reg(c, v1) + 24872u);
                        li(c, s1, reg(c, s1) + 1u);
                        li(c, a0, reg(c, a0) << 2);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, v1, ld32((reg(c, v1))));
                        c.r[v1].d[0] = c.r[s1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                        c.budget -= 9;
                        again = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
                        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018BF28u | kUnwind; return true; } }
                    } while (again); }
                }
            }
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 48u));
            ld128((sp0 + 32u) & ~15u, c.r[s2]);
            ld128((sp0 + 16u) & ~15u, c.r[s1]);
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 6;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
}

// FUN_0018C2E0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_0018C2E0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    c.r[v1].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 29076u)));
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.f[5] = ld32((reg(c, gp) - 32488u));
        c.r[v1].sd[0] = sx(0x43800000u);
        c.f[0] = reg(c, v1);
        c.r[t0].sd[0] = sx(0x3F800000u);
        c.r[t1].sd[0] = sx(0x00510000u);
        c.r[t2].sd[0] = sx(0x00510000u);
        c.f[1] = ld32((reg(c, gp) - 32480u));
        st32((reg(c, t1) + 8556u), reg(c, t0));
        c.r[t1].sd[0] = sx(0x00510000u);
        c.r[t3].sd[0] = sx(0x00510000u);
        st32((reg(c, t1) + 8572u), reg(c, t0));
        c.r[v1].sd[0] = sx(0x43600000u);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[0], c.f[5]);
        c.r[t1].sd[0] = sx(0x00510000u);
        st32((reg(c, t1) + 8588u), reg(c, t0));
        c.r[t5].sd[0] = sx(0x00510000u);
        c.r[t1].sd[0] = sx(0x00510000u);
        c.r[t9].sd[0] = sx(0x00510000u);
        st32((reg(c, t1) + 8604u), reg(c, t0));
        c.r[t4].sd[0] = sx(0x00510000u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[5]);
        c.r[t1].sd[0] = sx(0x44000000u);
        c.r[a3].sd[0] = sx(0x00510000u);
        c.r[t8].sd[0] = sx(0x00510000u);
        c.r[t7].sd[0] = sx(0x00510000u);
        c.r[t6].sd[0] = sx(0x00510000u);
        st32((reg(c, t2) + 8536u), c.f[1]);
        c.r[t2].sd[0] = sx(0x00510000u);
        st32((reg(c, t2) + 8568u), c.f[1]);
        c.r[t2].sd[0] = sx(0x00510000u);
        st32((reg(c, t2) + 8576u), c.f[2]);
        st32((reg(c, t9) + 8544u), c.f[0]);
        c.r[t2].sd[0] = sx(0x00510000u);
        st32((reg(c, t4) + 8560u), c.f[0]);
        li(c, t9, 0u + 1u);
        c.f[0] = reg(c, t1);
        c.r[t4].sd[0] = sx(0x00510000u);
        st32((reg(c, t3) + 8552u), c.f[1]);
        st8((reg(c, gp) - 29076u), static_cast<std::uint8_t>(reg(c, t9)));
        st32((reg(c, t2) + 8600u), c.f[1]);
        c.r[t3].sd[0] = sx(0x00510000u);
        c.f[3] = reg(c, v1);
        c.r[t2].sd[0] = sx(0x00510000u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[5]);
        c.r[t1].sd[0] = sx(0x00510000u);
        c.r[v1].sd[0] = sx(0x00510000u);
        st32((reg(c, t1) + 8620u), reg(c, t0));
        st32((reg(c, v1) + 8540u), reg(c, t0));
        c.r[v1].sd[0] = sx(0x00510000u);
        st32((reg(c, t5) + 8528u), c.f[2]);
        c.f[4] = ld32((reg(c, gp) - 32484u));
        c.r[t5].sd[0] = sx(0x00510000u);
        st32((reg(c, t3) + 8584u), c.f[1]);
        st32((reg(c, t2) + 8616u), c.f[1]);
        c.r[t3].sd[0] = sx(0x00510000u);
        st32((reg(c, t4) + 8608u), c.f[0]);
        c.f[0] = c.f[5] ^ fp::kSign;
        st32((reg(c, t6) + 8592u), c.f[0]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[4]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[3], c.f[4]);
        st32((reg(c, a3) + 8532u), c.f[2]);
        st32((reg(c, v1) + 8548u), c.f[2]);
        st32((reg(c, t8) + 8564u), c.f[1]);
        st32((reg(c, t7) + 8580u), c.f[1]);
        st32((reg(c, t5) + 8596u), c.f[0]);
        c.budget -= 67;
        st32((reg(c, t3) + 8612u), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0018C2ECu | kUnwind; return true; }
    }
    c.r[v1].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 29072u)));
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.r[t2].sd[0] = sx(0x43800000u);
        c.r[v1].sd[0] = sx(0x00510000u);
        st32((reg(c, v1) + 8624u), reg(c, t2));
        c.r[t3].sd[0] = sx(0x00510000u);
        c.r[t1].sd[0] = sx(0x43000000u);
        c.r[v1].sd[0] = sx(0x00510000u);
        st32((reg(c, v1) + 8628u), reg(c, t1));
        c.r[t0].sd[0] = sx(0x42C80000u);
        c.r[v1].sd[0] = sx(0x00510000u);
        st32((reg(c, t3) + 8640u), reg(c, t2));
        st32((reg(c, v1) + 8632u), reg(c, t0));
        c.r[t4].sd[0] = sx(0x00510000u);
        c.r[a3].sd[0] = sx(0x3F800000u);
        c.r[v1].sd[0] = sx(0x00510000u);
        st32((reg(c, v1) + 8636u), reg(c, a3));
        c.r[t3].sd[0] = sx(0x00510000u);
        c.r[v1].sd[0] = sx(0x43400000u);
        st32((reg(c, t4) + 8680u), reg(c, t0));
        st32((reg(c, t3) + 8644u), reg(c, v1));
        c.r[t4].sd[0] = sx(0x00510000u);
        c.r[t3].sd[0] = sx(0x00510000u);
        c.r[t5].sd[0] = sx(0x43A00000u);
        st32((reg(c, t3) + 8648u), reg(c, t0));
        c.r[t3].sd[0] = sx(0x00510000u);
        st32((reg(c, t4) + 8688u), reg(c, t2));
        st32((reg(c, t3) + 8652u), reg(c, a3));
        c.r[t3].sd[0] = sx(0x00510000u);
        st32((reg(c, t3) + 8656u), reg(c, t2));
        c.r[t3].sd[0] = sx(0x00510000u);
        st32((reg(c, t3) + 8660u), reg(c, t2));
        c.r[t3].sd[0] = sx(0x00510000u);
        st32((reg(c, t3) + 8664u), reg(c, t0));
        c.r[t3].sd[0] = sx(0x00510000u);
        st32((reg(c, t3) + 8668u), reg(c, a3));
        c.r[t3].sd[0] = sx(0x00510000u);
        st32((reg(c, t3) + 8672u), reg(c, t2));
        c.r[t3].sd[0] = sx(0x00510000u);
        st32((reg(c, t3) + 8676u), reg(c, t5));
        c.r[t3].sd[0] = sx(0x00510000u);
        st32((reg(c, t3) + 8684u), reg(c, a3));
        c.r[t3].sd[0] = sx(0x00510000u);
        st32((reg(c, t3) + 8692u), reg(c, t1));
        c.r[t1].sd[0] = sx(0x00510000u);
        c.r[t3].sd[0] = sx(0x00510000u);
        st32((reg(c, t1) + 8696u), reg(c, t0));
        c.r[t1].sd[0] = sx(0x00510000u);
        st32((reg(c, t3) + 8700u), reg(c, a3));
        st32((reg(c, t1) + 8704u), reg(c, t2));
        c.r[t1].sd[0] = sx(0x00510000u);
        st32((reg(c, t1) + 8708u), reg(c, v1));
        c.r[v1].sd[0] = sx(0x00510000u);
        st32((reg(c, v1) + 8712u), reg(c, t0));
        c.r[v1].sd[0] = sx(0x00510000u);
        li(c, t0, 0u + 1u);
        st32((reg(c, v1) + 8716u), reg(c, a3));
        c.budget -= 57;
        st8((reg(c, gp) - 29072u), static_cast<std::uint8_t>(reg(c, t0)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0018C2F8u | kUnwind; return true; }
    }
    c.r[v1].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 29068u)));
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.r[t0].sd[0] = sx(0x43800000u);
        c.r[v1].sd[0] = sx(0x00510000u);
        st32((reg(c, v1) + 8720u), reg(c, t0));
        c.r[t1].sd[0] = sx(0x43400000u);
        c.r[a3].sd[0] = sx(0x00510000u);
        c.r[v1].sd[0] = sx(0x00510000u);
        st32((reg(c, a3) + 8724u), reg(c, t1));
        c.r[t2].sd[0] = sx(0xC1800000u);
        st32((reg(c, v1) + 8728u), 0u);
        c.r[a3].sd[0] = sx(0x3F800000u);
        c.r[v1].sd[0] = sx(0x00510000u);
        c.r[t1].sd[0] = sx(0x00510000u);
        st32((reg(c, v1) + 8732u), reg(c, a3));
        c.r[t3].sd[0] = sx(0x43700000u);
        c.r[v1].sd[0] = sx(0x00510000u);
        st32((reg(c, v1) + 8736u), reg(c, t0));
        c.r[v1].sd[0] = sx(0x43600000u);
        st32((reg(c, t1) + 8740u), reg(c, v1));
        c.r[t1].sd[0] = sx(0x00510000u);
        st32((reg(c, t1) + 8744u), reg(c, t2));
        c.r[t1].sd[0] = sx(0x00510000u);
        c.r[t2].sd[0] = sx(0x00510000u);
        st32((reg(c, t1) + 8748u), reg(c, a3));
        c.r[t1].sd[0] = sx(0x00510000u);
        st32((reg(c, t2) + 8756u), reg(c, t3));
        st32((reg(c, t1) + 8752u), reg(c, t0));
        c.r[t2].sd[0] = sx(0x00510000u);
        c.r[t1].sd[0] = sx(0x00510000u);
        st32((reg(c, t2) + 8764u), reg(c, a3));
        st32((reg(c, t1) + 8760u), 0u);
        c.r[t2].sd[0] = sx(0x00510000u);
        c.r[t1].sd[0] = sx(0x00510000u);
        st32((reg(c, t2) + 8772u), reg(c, t0));
        st32((reg(c, t1) + 8768u), reg(c, t0));
        c.r[t2].sd[0] = sx(0x00510000u);
        c.r[t1].sd[0] = sx(0x00510000u);
        st32((reg(c, t2) + 8780u), reg(c, a3));
        st32((reg(c, t1) + 8776u), 0u);
        c.r[t2].sd[0] = sx(0x00510000u);
        c.r[t1].sd[0] = sx(0x00510000u);
        st32((reg(c, t2) + 8788u), reg(c, v1));
        st32((reg(c, t1) + 8784u), reg(c, t0));
        c.r[t2].sd[0] = sx(0x00510000u);
        c.r[t1].sd[0] = sx(0x00510000u);
        st32((reg(c, t2) + 8796u), reg(c, a3));
        st32((reg(c, t1) + 8792u), 0u);
        c.r[t1].sd[0] = sx(0x00510000u);
        st32((reg(c, t1) + 8800u), reg(c, t0));
        c.r[t0].sd[0] = sx(0x00510000u);
        st32((reg(c, t0) + 8804u), reg(c, v1));
        c.r[v1].sd[0] = sx(0x00510000u);
        c.r[t0].sd[0] = sx(0x00510000u);
        st32((reg(c, v1) + 8812u), reg(c, a3));
        li(c, v1, 0u + 1u);
        st32((reg(c, t0) + 8808u), 0u);
        c.budget -= 57;
        st8((reg(c, gp) - 29068u), static_cast<std::uint8_t>(reg(c, v1)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0018C304u | kUnwind; return true; }
    }
    c.budget -= 2;
    if (c.r[a2].d[0] != 0ull) {
        li(c, v1, 0u + 1u);
        c.budget -= 3;
        if (c.r[a2].d[0] == c.r[v1].d[0]) {
            c.r[v1].sd[0] = sx(0x00510000u);
            st32((reg(c, a0)), 0u);
            li(c, a1, reg(c, a1) << 4);
            li(c, v1, reg(c, v1) + 8624u);
            li(c, v1, reg(c, v1) + reg(c, a1));
            st32((reg(c, a0) + 4u), 0u);
            ld128((reg(c, v1)) & ~15u, c.r[v1]);
            c.r[a2].sd[0] = sx(0x3F800000u);
            st32((reg(c, a0) + 8u), 0u);
            st32((reg(c, a0) + 12u), reg(c, a2));
            c.budget -= 12;
            st128((reg(c, a0)) & ~15u, c.r[v1]);
        } else {
            c.r[v1].sd[0] = sx(0x00510000u);
            st32((reg(c, a0)), 0u);
            li(c, a1, reg(c, a1) << 4);
            li(c, v1, reg(c, v1) + 8720u);
            li(c, v1, reg(c, v1) + reg(c, a1));
            st32((reg(c, a0) + 4u), 0u);
            ld128((reg(c, v1)) & ~15u, c.r[v1]);
            c.r[a2].sd[0] = sx(0x3F800000u);
            st32((reg(c, a0) + 8u), 0u);
            st32((reg(c, a0) + 12u), reg(c, a2));
            c.budget -= 12;
            st128((reg(c, a0)) & ~15u, c.r[v1]);
        }
    } else {
        c.r[v1].sd[0] = sx(0x00510000u);
        st32((reg(c, a0)), 0u);
        li(c, a1, reg(c, a1) << 4);
        li(c, v1, reg(c, v1) + 8528u);
        li(c, v1, reg(c, v1) + reg(c, a1));
        st32((reg(c, a0) + 4u), 0u);
        ld128((reg(c, v1)) & ~15u, c.r[v1]);
        c.r[a2].sd[0] = sx(0x3F800000u);
        st32((reg(c, a0) + 8u), 0u);
        st32((reg(c, a0) + 12u), reg(c, a2));
        st128((reg(c, a0)) & ~15u, c.r[v1]);
        c.budget -= 11;
    }
    c.budget -= 2;
    { const std::uint32_t to = reg(c, ra);  c.pc = to; return true; }
}

// FUN_0018C680: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 14A0B0, 14A380, 14CD50, 14D5C0, 3B2180, 3B2490. Evidencia: traduccion. Confianza: baja.
bool vec_func_0018C680(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st64((sp0 + 32u), c.r[ra].d[0]);
    c.r[v0].sd[0] = sx(0x43200000u);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.f[1] = reg(c, v1);
    st128((sp0) & ~15u, c.r[s0]);
    st32((reg(c, a0)), reg(c, a1));
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 64u), reg(c, v0));
    c.r[a1].sd[0] = sx(0x00460000u);
    c.r[v0].sd[0] = sx(0x00460000u);
    st32((reg(c, a0) + 72u), reg(c, a2));
    c.f[0] = ld32((reg(c, v0) + 21960u));
    st32((reg(c, a0) + 68u), reg(c, a3));
    st32((reg(c, a0) + 60u), 0u);
    li(c, a1, reg(c, a1) + 24848u);
    st32((sp0 + 76u), reg(c, v1));
    st32((sp0 + 48u), reg(c, v1));
    st32((sp0 + 52u), reg(c, v1));
    st32((sp0 + 56u), reg(c, v1));
    li(c, v1, ld32((reg(c, a0) + 72u)));
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 60u), 0u);
    ld128((sp0 + 48u) & ~15u, c.r[v0]);
    st32((sp0 + 72u), c.f[0]);
    li(c, v1, reg(c, v1) << 2);
    li(c, a0, 0u + 64u);
    li(c, v1, reg(c, a1) + reg(c, v1));
    c.f[0] = ld32((reg(c, v1)));
    st32((sp0 + 68u), c.f[0]);
    ld128((sp0 + 64u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 16u) & ~15u, c.r[v1]);
    c.budget -= 35;
    st128((reg(c, s0) + 32u) & ~15u, c.r[v0]); CALL(0x00100590u, 0x0018C70Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0014D5C0u, 0x0018C71Cu);
        }
    }
    st32((reg(c, s0) + 4u), reg(c, s1));
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, a1, ld32((reg(c, s0))));
    li(c, v0, reg(c, v0) + 24800u);
    li(c, t1, ld32((reg(c, s0) + 72u)));
    li(c, a3, 0u - 1u);
    li(c, v1, ld32((reg(c, s0) + 68u)));
    c.r[t0].d[0] = 0ull + 0ull;
    li(c, a0, ld32((reg(c, s0) + 4u)));
    li(c, t2, ld32((reg(c, a1) + 8u)));
    li(c, a2, ld32((reg(c, a1) + 1264u)));
    li(c, a1, reg(c, t1) << 1);
    li(c, a1, reg(c, a1) + reg(c, t1));
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, a1, ld32((reg(c, v0))));
    li(c, v1, ld32((reg(c, t2) + 20u)));
    li(c, a1, reg(c, a1) << 2);
    li(c, v0, ld32((reg(c, t2) + 24u)));
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, ld32((reg(c, v1))));
    c.budget -= 24;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x0014CD50u, 0x0018C77Cu);
    c.budget -= 2;
    li(c, a0, 0u + 224u); CALL(0x00100590u, 0x0018C784u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 1u); CALL(0x0014A380u, 0x0018C798u);
        }
    }
    st32((reg(c, s0) + 8u), reg(c, s1));
    li(c, a0, ld32((reg(c, s0) + 8u)));
    c.budget -= 4;
    li(c, a1, 0u + 4u); CALL(0x0014A0B0u, 0x0018C7A8u);
    li(c, a2, ld32((reg(c, s0) + 4u)));
    c.r[t2].sd[0] = sx(0xC2E00000u);
    li(c, v0, ld32((reg(c, s0) + 8u)));
    c.r[t1].sd[0] = sx(0xC2000000u);
    c.r[t0].sd[0] = sx(0x42000000u);
    c.r[a3].sd[0] = sx(0x42E00000u);
    c.r[a1].sd[0] = sx(0x427C0000u);
    c.r[v1].sd[0] = sx(0x435F0000u);
    li(c, a0, 0u + 64u);
    st32((reg(c, v0) + 184u), reg(c, a2));
    li(c, a2, ld32((reg(c, s0) + 8u)));
    li(c, v0, ld32((reg(c, a2) + 160u)));
    st32((reg(c, v0)), reg(c, t2));
    li(c, v0, ld32((reg(c, a2) + 160u)));
    st32((reg(c, v0) + 4u), reg(c, t1));
    li(c, a2, ld32((reg(c, s0) + 8u)));
    li(c, v0, ld32((reg(c, a2) + 160u)));
    st32((reg(c, v0) + 8u), reg(c, t2));
    li(c, v0, ld32((reg(c, a2) + 160u)));
    st32((reg(c, v0) + 12u), reg(c, t0));
    li(c, a2, ld32((reg(c, s0) + 8u)));
    li(c, v0, ld32((reg(c, a2) + 160u)));
    st32((reg(c, v0) + 16u), reg(c, a3));
    li(c, v0, ld32((reg(c, a2) + 160u)));
    st32((reg(c, v0) + 20u), reg(c, t1));
    li(c, a2, ld32((reg(c, s0) + 8u)));
    li(c, v0, ld32((reg(c, a2) + 160u)));
    st32((reg(c, v0) + 24u), reg(c, a3));
    li(c, v0, ld32((reg(c, a2) + 160u)));
    st32((reg(c, v0) + 28u), reg(c, t0));
    li(c, v0, ld32((reg(c, s0) + 8u)));
    li(c, v0, ld32((reg(c, v0) + 188u)));
    st32((reg(c, v0)), 0u);
    li(c, v0, ld32((reg(c, s0) + 8u)));
    li(c, v0, ld32((reg(c, v0) + 188u)));
    st32((reg(c, v0) + 4u), 0u);
    li(c, v0, ld32((reg(c, s0) + 8u)));
    li(c, v0, ld32((reg(c, v0) + 188u)));
    st32((reg(c, v0) + 8u), 0u);
    li(c, v0, ld32((reg(c, s0) + 8u)));
    li(c, v0, ld32((reg(c, v0) + 188u)));
    st32((reg(c, v0) + 12u), reg(c, a1));
    li(c, v0, ld32((reg(c, s0) + 8u)));
    li(c, v0, ld32((reg(c, v0) + 188u)));
    st32((reg(c, v0) + 16u), reg(c, v1));
    li(c, v0, ld32((reg(c, s0) + 8u)));
    li(c, v0, ld32((reg(c, v0) + 188u)));
    st32((reg(c, v0) + 20u), 0u);
    li(c, v0, ld32((reg(c, s0) + 8u)));
    li(c, v0, ld32((reg(c, v0) + 188u)));
    st32((reg(c, v0) + 24u), reg(c, v1));
    li(c, v0, ld32((reg(c, s0) + 8u)));
    li(c, v0, ld32((reg(c, v0) + 188u)));
    c.budget -= 55;
    st32((reg(c, v0) + 28u), reg(c, a1)); CALL(0x00100590u, 0x0018C884u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0014D5C0u, 0x0018C894u);
        }
    }
    st32((reg(c, s0) + 52u), reg(c, s1));
    li(c, a3, 0u - 1u);
    li(c, v1, ld32((reg(c, s0))));
    c.r[t0].d[0] = 0ull + 0ull;
    li(c, a0, ld32((reg(c, s0) + 52u)));
    li(c, v0, ld32((reg(c, v1) + 8u)));
    li(c, a2, ld32((reg(c, v1) + 1264u)));
    li(c, v1, ld32((reg(c, v0) + 20u)));
    li(c, v0, ld32((reg(c, v0) + 24u)));
    li(c, v1, ld32((reg(c, v1) + 436u)));
    c.budget -= 12;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x0014CD50u, 0x0018C8C4u);
    c.budget -= 2;
    li(c, a0, 0u + 224u); CALL(0x00100590u, 0x0018C8CCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 1u); CALL(0x0014A380u, 0x0018C8E0u);
        }
    }
    st32((reg(c, s0) + 56u), reg(c, s1));
    li(c, a0, ld32((reg(c, s0) + 56u)));
    c.budget -= 4;
    li(c, a1, 0u + 4u); CALL(0x0014A0B0u, 0x0018C8F0u);
    li(c, a2, ld32((reg(c, s0) + 52u)));
    c.r[t2].sd[0] = sx(0xC2E00000u);
    li(c, v0, ld32((reg(c, s0) + 56u)));
    c.r[t1].sd[0] = sx(0xC2000000u);
    c.r[t0].sd[0] = sx(0x42000000u);
    c.r[a3].sd[0] = sx(0x42E00000u);
    c.r[a1].sd[0] = sx(0x427C0000u);
    c.r[v1].sd[0] = sx(0x435F0000u);
    li(c, a0, 0u + 128u);
    st32((reg(c, v0) + 184u), reg(c, a2));
    li(c, a2, ld32((reg(c, s0) + 56u)));
    li(c, v0, ld32((reg(c, a2) + 160u)));
    st32((reg(c, v0)), reg(c, t2));
    li(c, v0, ld32((reg(c, a2) + 160u)));
    st32((reg(c, v0) + 4u), reg(c, t1));
    li(c, a2, ld32((reg(c, s0) + 56u)));
    li(c, v0, ld32((reg(c, a2) + 160u)));
    st32((reg(c, v0) + 8u), reg(c, t2));
    li(c, v0, ld32((reg(c, a2) + 160u)));
    st32((reg(c, v0) + 12u), reg(c, t0));
    li(c, a2, ld32((reg(c, s0) + 56u)));
    li(c, v0, ld32((reg(c, a2) + 160u)));
    st32((reg(c, v0) + 16u), reg(c, a3));
    li(c, v0, ld32((reg(c, a2) + 160u)));
    st32((reg(c, v0) + 20u), reg(c, t1));
    li(c, a2, ld32((reg(c, s0) + 56u)));
    li(c, v0, ld32((reg(c, a2) + 160u)));
    st32((reg(c, v0) + 24u), reg(c, a3));
    li(c, v0, ld32((reg(c, a2) + 160u)));
    st32((reg(c, v0) + 28u), reg(c, t0));
    li(c, v0, ld32((reg(c, s0) + 56u)));
    li(c, v0, ld32((reg(c, v0) + 188u)));
    st32((reg(c, v0)), 0u);
    li(c, v0, ld32((reg(c, s0) + 56u)));
    li(c, v0, ld32((reg(c, v0) + 188u)));
    st32((reg(c, v0) + 4u), 0u);
    li(c, v0, ld32((reg(c, s0) + 56u)));
    li(c, v0, ld32((reg(c, v0) + 188u)));
    st32((reg(c, v0) + 8u), 0u);
    li(c, v0, ld32((reg(c, s0) + 56u)));
    li(c, v0, ld32((reg(c, v0) + 188u)));
    st32((reg(c, v0) + 12u), reg(c, a1));
    li(c, v0, ld32((reg(c, s0) + 56u)));
    li(c, v0, ld32((reg(c, v0) + 188u)));
    st32((reg(c, v0) + 16u), reg(c, v1));
    li(c, v0, ld32((reg(c, s0) + 56u)));
    li(c, v0, ld32((reg(c, v0) + 188u)));
    st32((reg(c, v0) + 20u), 0u);
    li(c, v0, ld32((reg(c, s0) + 56u)));
    li(c, v0, ld32((reg(c, v0) + 188u)));
    st32((reg(c, v0) + 24u), reg(c, v1));
    li(c, v0, ld32((reg(c, s0) + 56u)));
    li(c, v0, ld32((reg(c, v0) + 188u)));
    c.budget -= 55;
    st32((reg(c, v0) + 28u), reg(c, a1)); CALL(0x00100590u, 0x0018C9CCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x003B2490u, 0x0018C9DCu);
        }
    }
    st32((reg(c, s0) + 64u), reg(c, s1));
    c.r[v0].sd[0] = sx(0x43580000u);
    st32((sp0 + 88u), reg(c, v0));
    li(c, a3, sp0 + 88u);
    c.r[v0].sd[0] = sx(0x42600000u);
    st32((sp0 + 92u), reg(c, v0));
    li(c, v1, ld32((reg(c, s0))));
    li(c, a0, ld32((reg(c, s0) + 64u)));
    li(c, v0, ld32((reg(c, v1) + 8u)));
    li(c, a2, ld32((reg(c, v1) + 1264u)));
    li(c, v1, ld32((reg(c, v0) + 20u)));
    li(c, v0, ld32((reg(c, v0) + 24u)));
    li(c, v1, ld32((reg(c, v1) + 416u)));
    c.budget -= 15;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x003B2180u, 0x0018CA18u);
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
}

// FUN_0018CA30: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14C5C0, 14C5F0, 15F010; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0018CA30(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 144u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    li(c, a0, ld32((reg(c, a0) + 8u)));
    c.budget -= 10;
    li(c, a1, reg(c, s2) + 16u); CALL(0x0014C5C0u, 0x0018CA58u);
    li(c, a0, ld32((reg(c, s2) + 8u)));
    c.r[a2].d[0] = 0ull + 0ull;
    ld128((reg(c, s2) + 32u) & ~15u, c.r[a1]);
    c.r[v0].d[0] = ld16((reg(c, a0) + 168u));
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 7;
    { const bool t = c.r[at].d[0] == 0ull; st128((sp0 + 128u) & ~15u, c.r[a1]);
        if (!t) {
            { bool again;
            do {
                li(c, v0, ld32((reg(c, a0) + 164u)));
                c.r[v1].d[0] = c.r[a2].d[0] & 65535ull;
                li(c, v1, reg(c, v1) << 4);
                li(c, a2, reg(c, a2) + 1u);
                li(c, v0, reg(c, v0) + reg(c, v1));
                st128((reg(c, v0)) & ~15u, c.r[a1]);
                c.r[v0].d[0] = ld16((reg(c, a0) + 168u));
                c.r[v0].d[0] = c.r[a2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 10;
                again = c.r[v0].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018CA74u | kUnwind; return true; } }
            } while (again); }
            c.budget -= 1;
        }
    }
    li(c, v0, ld32((reg(c, s2) + 8u)));
    c.f[0] = ld32((reg(c, s2) + 48u));
    st32((reg(c, v0) + 176u), c.f[0]);
    li(c, a0, ld32((reg(c, s2) + 8u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 8;
    VCALL(0x0018CAC0u);
    c.f[1] = ld32((reg(c, s2) + 16u));
    li(c, v1, ld32((reg(c, s2) + 56u)));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[0] = reg(c, v0);
    st32((reg(c, v1) + 32u), c.f[1]);
    c.f[1] = ld32((reg(c, s2) + 20u));
    li(c, v0, ld32((reg(c, s2) + 56u)));
    st32((reg(c, v0) + 36u), c.f[1]);
    c.f[1] = ld32((reg(c, s2) + 24u));
    li(c, a0, ld32((reg(c, s2) + 56u)));
    c.budget -= 13;
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]); CALL(0x0014C5F0u, 0x0018CAF4u);
    li(c, a0, ld32((reg(c, s2) + 56u)));
    c.r[a2].d[0] = 0ull + 0ull;
    ld128((reg(c, s2) + 32u) & ~15u, c.r[a1]);
    c.r[v0].d[0] = ld16((reg(c, a0) + 168u));
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 7;
    { const bool t = c.r[at].d[0] == 0ull; st128((sp0 + 112u) & ~15u, c.r[a1]);
        if (!t) {
            { bool again;
            do {
                li(c, v0, ld32((reg(c, a0) + 164u)));
                c.r[v1].d[0] = c.r[a2].d[0] & 65535ull;
                li(c, v1, reg(c, v1) << 4);
                li(c, a2, reg(c, a2) + 1u);
                li(c, v0, reg(c, v0) + reg(c, v1));
                st128((reg(c, v0)) & ~15u, c.r[a1]);
                c.r[v0].d[0] = ld16((reg(c, a0) + 168u));
                c.r[v0].d[0] = c.r[a2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 10;
                again = c.r[v0].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018CB10u | kUnwind; return true; } }
            } while (again); }
        }
    }
    li(c, s0, ld32((reg(c, s2) + 56u)));
    c.f[1] = ld32((reg(c, s2) + 44u));
    c.r[s1].d[0] = 0ull + 0ull;
    c.f[0] = ld32((reg(c, s2) + 60u));
    c.r[v0].d[0] = ld16((reg(c, s0) + 168u));
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 8;
    { const bool t = c.r[at].d[0] == 0ull; c.f[20] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
        if (!t) {
            { bool again;
            do {
                li(c, v0, ld32((reg(c, s0) + 164u)));
                c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
                li(c, v1, reg(c, v1) << 4);
                c.f[12] = c.f[20];
                c.budget -= 6;
                li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x0015F010u, 0x0018CB70u);
                c.r[v0].d[0] = ld16((reg(c, s0) + 168u));
                li(c, s1, reg(c, s1) + 1u);
                c.r[v0].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018CB58u | kUnwind; return true; } }
            } while (again); }
            c.budget -= 1;
        }
    }
    li(c, v0, ld32((reg(c, s2) + 56u)));
    c.f[0] = ld32((reg(c, s2) + 48u));
    st32((reg(c, v0) + 176u), c.f[0]);
    li(c, a0, ld32((reg(c, s2) + 56u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 8;
    VCALL(0x0018CBA8u);
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
}

// FUN_0018E790: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CF48, 11D110, 14C5F0, 14CC60, 15F010; 6 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0018E790(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 192u); sp0 = reg(c, sp);
    st64((sp0 + 160u), c.r[ra].d[0]);
    st128((sp0 + 144u) & ~15u, c.r[s6]);
    st128((sp0 + 128u) & ~15u, c.r[s5]);
    st128((sp0 + 112u) & ~15u, c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 96u) & ~15u, c.r[s3]);
    st128((sp0 + 80u) & ~15u, c.r[s2]);
    st128((sp0 + 64u) & ~15u, c.r[s1]);
    st128((sp0 + 48u) & ~15u, c.r[s0]);
    st32((sp0 + 32u), c.f[28]);
    st32((sp0 + 28u), c.f[27]);
    st32((sp0 + 24u), c.f[26]);
    st32((sp0 + 20u), c.f[25]);
    st32((sp0 + 16u), c.f[24]);
    st32((sp0 + 12u), c.f[23]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    c.f[0] = ld32((reg(c, a0) + 80u));
    li(c, v0, ld32((reg(c, a0) + 100u)));
    st32((reg(c, v0) + 32u), c.f[0]);
    c.f[0] = ld32((reg(c, a0) + 84u));
    li(c, v0, ld32((reg(c, a0) + 100u)));
    st32((reg(c, v0) + 36u), c.f[0]);
    li(c, a0, ld32((reg(c, a0) + 100u)));
    li(c, v0, ld32((reg(c, a0) + 160u)));
    c.r[v0].d[0] = ld16((reg(c, v0) + 52u));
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
    st32((reg(c, a0) + 164u), c.f[0]);
    li(c, a0, ld32((reg(c, s5) + 100u)));
    li(c, v0, ld32((reg(c, a0) + 160u)));
    c.r[v0].d[0] = ld16((reg(c, v0) + 54u));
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
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[12] = reg(c, v0);
    st32((reg(c, a0) + 168u), c.f[0]);
    li(c, v0, ld32((reg(c, s5) + 100u)));
    c.budget -= 6;
    li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x0018E888u);
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, a0, ld32((reg(c, s5) + 100u)));
    c.f[23] = ld32((reg(c, v0) + 21952u));
    c.f[0] = ld32((reg(c, s5) + 88u));
    c.budget -= 6;
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[23]); CALL(0x0014C5F0u, 0x0018E8A0u);
    li(c, a0, ld32((reg(c, s5) + 100u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x0018E8B4u);
    c.f[2] = ld32((reg(c, s5) + 80u));
    c.r[v0].sd[0] = sx(0x40C00000u);
    c.f[1] = reg(c, v0);
    li(c, v1, ld32((reg(c, s5) + 112u)));
    c.r[v0].sd[0] = sx(0x42000000u);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
    st32((reg(c, v1) + 32u), c.f[1]);
    c.f[1] = ld32((reg(c, s5) + 84u));
    li(c, v0, ld32((reg(c, s5) + 112u)));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((reg(c, v0) + 36u), c.f[0]);
    li(c, a0, ld32((reg(c, s5) + 112u)));
    c.budget -= 14;
    li(c, v0, ld32((reg(c, a0) + 160u)));
    c.r[v0].d[0] = ld16((reg(c, v0) + 52u));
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
    st32((reg(c, a0) + 164u), c.f[0]);
    li(c, a0, ld32((reg(c, s5) + 112u)));
    li(c, v0, ld32((reg(c, a0) + 160u)));
    c.r[v0].d[0] = ld16((reg(c, v0) + 54u));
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
    st32((reg(c, a0) + 168u), c.f[0]);
    c.r[v0].sd[0] = sx(0x40400000u);
    c.f[1] = ld32((reg(c, s5) + 88u));
    li(c, a0, ld32((reg(c, s5) + 112u)));
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[23]);
    c.budget -= 9;
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]); CALL(0x0014C5F0u, 0x0018E988u);
    li(c, a0, ld32((reg(c, s5) + 112u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x0018E99Cu);
    c.r[v0].sd[0] = sx(0x00460000u);
    c.r[s2].d[0] = 0ull + 0ull;
    c.f[22] = ld32((reg(c, v0) + 21952u));
    c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 4;
    { bool again;
    do {
        c.r[v0].sd[0] = sx(0x41000000u);
        li(c, s1, ld32((reg(c, s0) + 432u)));
        c.f[0] = reg(c, v0);
        li(c, v0, ld32((reg(c, s5) + 100u)));
        c.f[1] = ld32((reg(c, v0) + 32u));
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.budget -= 8;
        { const bool t = c.r[s2].d[0] != 0ull; st32((reg(c, s1) + 32u), c.f[0]);
            if (!t) {
                c.f[2] = ld32((reg(c, s5) + 84u));
                c.r[v0].sd[0] = sx(0x41400000u);
                c.f[1] = reg(c, v0);
                c.f[0] = ld32((reg(c, s5) + 440u));
                c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                c.budget -= 8;
                { const bool t = 0ull == 0ull; st32((reg(c, s1) + 36u), c.f[0]);  if (t) { goto L_0018EA10; } }
            }
        }
        c.r[v0].sd[0] = sx(0x41E00000u);
        c.f[1] = ld32((reg(c, s5) + 84u));
        c.f[0] = reg(c, v0);
        c.f[2] = ld32((reg(c, s5) + 440u));
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
        st32((reg(c, s1) + 36u), c.f[0]);
        c.budget -= 8;
L_0018EA10:;
        li(c, v0, ld32((reg(c, s1) + 160u)));
        c.r[v0].d[0] = ld16((reg(c, v0) + 52u));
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
        st32((reg(c, s1) + 164u), c.f[0]);
        li(c, v0, ld32((reg(c, s1) + 160u)));
        c.r[v0].d[0] = ld16((reg(c, v0) + 54u));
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
        st32((reg(c, s1) + 168u), c.f[0]);
        c.r[v0].sd[0] = sx(0x40000000u);
        c.f[1] = ld32((reg(c, s5) + 88u));
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
        c.f[0] = reg(c, v0);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[22]);
        c.budget -= 9;
        c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]); CALL(0x0014C5F0u, 0x0018EAA8u);
        li(c, t9, ld32((reg(c, s1) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 36u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0018EAB8u);
        li(c, s2, reg(c, s2) + 1u);
        c.r[v0].d[0] = c.r[s2].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018E9ACu | kUnwind; return true; } }
    } while (again); }
    c.r[v0].d[0] = ld16((reg(c, s5) + 64u));
    li(c, a1, ld32((reg(c, s5) + 68u)));
    li(c, v0, reg(c, v0) << 1);
    li(c, v0, reg(c, v0) + reg(c, a1));
    c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v0) + 1428u)));
    c.r[at].d[0] = c.r[a0].sd[0] < 24ll ? 1ull : 0ull;
    c.budget -= 8;
    if (c.r[at].d[0] == 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0018EB20u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v1, reg(c, a0) << 2);
        li(c, v0, reg(c, v0) + 23104u);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v1, ld32((reg(c, v0))));
        c.budget -= 7;
        if (c.r[v1].d[0] == 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0018EB20u | kUnwind; return true; }
        } else {
            li(c, v0, ld32((reg(c, a1) + 1380u)));
            c.r[v0].d[0] = c.r[v0].d[0] & c.r[v1].d[0];
            c.budget -= 4;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            } else {
                c.r[v0].d[0] = 0ull + 0ull;
                c.budget -= 1;
            }
        }
    }
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = c.r[a0].d[0] << 48;
        li(c, a1, ld32((reg(c, a1) + 8u)));
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        li(c, v1, reg(c, v0) << 2);
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v0, reg(c, v0) + 24544u);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a0, ld32((reg(c, v0))));
        li(c, v1, ld32((reg(c, a1) + 20u)));
        li(c, a0, reg(c, a0) << 2);
        li(c, v0, ld32((reg(c, a1) + 24u)));
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, ld32((reg(c, v1))));
        c.budget -= 15;
        li(c, a1, reg(c, v0) + reg(c, v1));
    } else {
        li(c, v0, ld32((reg(c, a1) + 8u)));
        li(c, v1, ld32((reg(c, v0) + 20u)));
        li(c, v0, ld32((reg(c, v0) + 24u)));
        li(c, v1, ld32((reg(c, v1) + 216u)));
        li(c, a1, reg(c, v0) + reg(c, v1));
        c.budget -= 5;
    }
    li(c, a0, ld32((reg(c, s5) + 464u)));
    li(c, a2, 0u + 1u);
    c.budget -= 4;
    c.r[a3].d[0] = c.r[a2].d[0] + 0ull; CALL(0x0014CC60u, 0x0018EB88u);
    c.r[v0].d[0] = ld16((reg(c, s5) + 64u));
    li(c, a1, ld32((reg(c, s5) + 68u)));
    li(c, v0, reg(c, v0) << 1);
    li(c, v0, reg(c, v0) + reg(c, a1));
    c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v0) + 1428u)));
    c.r[at].d[0] = c.r[a0].sd[0] < 24ll ? 1ull : 0ull;
    c.budget -= 8;
    if (c.r[at].d[0] == 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0018EBE0u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v1, reg(c, a0) << 2);
        li(c, v0, reg(c, v0) + 23104u);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v1, ld32((reg(c, v0))));
        c.budget -= 7;
        if (c.r[v1].d[0] == 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0018EBE0u | kUnwind; return true; }
        } else {
            li(c, v0, ld32((reg(c, a1) + 1380u)));
            c.r[v0].d[0] = c.r[v0].d[0] & c.r[v1].d[0];
            c.budget -= 4;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            } else {
                c.r[v0].d[0] = 0ull + 0ull;
                c.budget -= 1;
            }
        }
    }
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = c.r[a0].d[0] << 48;
        li(c, a1, ld32((reg(c, a1) + 8u)));
        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
        li(c, v1, reg(c, v0) << 2);
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v0, reg(c, v0) + 24432u);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a0, ld32((reg(c, v0))));
        li(c, v1, ld32((reg(c, a1) + 20u)));
        li(c, a0, reg(c, a0) << 2);
        li(c, v0, ld32((reg(c, a1) + 24u)));
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, ld32((reg(c, v1))));
        c.budget -= 15;
        li(c, a1, reg(c, v0) + reg(c, v1));
    } else {
        li(c, v0, ld32((reg(c, a1) + 8u)));
        li(c, v1, ld32((reg(c, v0) + 20u)));
        li(c, v0, ld32((reg(c, v0) + 24u)));
        li(c, v1, ld32((reg(c, v1) + 116u)));
        li(c, a1, reg(c, v0) + reg(c, v1));
        c.budget -= 5;
    }
    li(c, a0, ld32((reg(c, s5) + 468u)));
    li(c, a2, 0u + 1u);
    c.budget -= 4;
    c.r[a3].d[0] = c.r[a2].d[0] + 0ull; CALL(0x0014CC60u, 0x0018EC48u);
    c.r[s0].sd[0] = sx(0x00460000u);
    c.r[s3].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = c.r[s5].d[0] + 0ull;
    li(c, s0, reg(c, s0) + 24704u);
    c.budget -= 4;
    { bool again;
    do {
        li(c, s2, ld32((reg(c, s1) + 472u)));
        li(c, v0, ld32((reg(c, s2) + 160u)));
        c.r[v0].d[0] = ld16((reg(c, v0) + 52u));
        c.budget -= 5;
        { const bool t = c.r[v0].sd[0] < 0; li(c, a1, ld32((reg(c, s1) + 432u)));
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
        st32((reg(c, s2) + 164u), c.f[0]);
        c.r[v0].sd[0] = sx(0x40000000u);
        c.f[4] = ld32((reg(c, a1) + 164u));
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
        c.f[5] = reg(c, v0);
        c.f[2] = ld32((reg(c, s2) + 164u));
        c.r[v0].sd[0] = sx(0x41000000u);
        c.f[6] = ld32((reg(c, a1) + 32u));
        c.f[3] = ld32((reg(c, s0) + 12u));
        c.f[4] = fp::ee::div(c.fcr31, c.f[4], c.f[5]);
        c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[5]);
        c.f[4] = fp::ee::add(c.fcr31, c.f[6], c.f[4]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[4], c.f[2]);
        st32((reg(c, s2) + 32u), c.f[2]);
        c.f[2] = ld32((reg(c, a1) + 36u));
        c.f[1] = ld32((reg(c, s0) + 4u));
        c.f[0] = reg(c, v0);
        c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
        st32((reg(c, s2) + 36u), c.f[2]);
        st32((reg(c, s2) + 168u), c.f[1]);
        c.f[1] = ld32((reg(c, s2) + 164u));
        st32((reg(c, s2) + 180u), c.f[1]);
        c.f[1] = ld32((reg(c, s5) + 88u));
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[22]);
        c.budget -= 26;
        c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]); CALL(0x0014C5F0u, 0x0018ECFCu);
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[12] = reg(c, v0);
        c.budget -= 4;
        li(c, a0, reg(c, s2) + 192u); CALL(0x0015F010u, 0x0018ED0Cu);
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 36u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x0018ED1Cu);
        li(c, s3, reg(c, s3) + 1u);
        li(c, s1, reg(c, s1) + 4u);
        c.r[v0].d[0] = c.r[s3].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 16u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018EC58u | kUnwind; return true; } }
    } while (again); }
    c.r[v1].sd[0] = sx(0x00460000u);
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[27] = ld32((reg(c, v1) + 24672u));
    c.r[s4].d[0] = 0ull + 0ull;
    c.f[26] = ld32((reg(c, v0) + 24680u));
    c.r[s2].d[0] = c.r[s5].d[0] + 0ull;
    li(c, s1, sp0 + 180u);
    li(c, s0, sp0 + 184u);
    li(c, s6, sp0 + 188u);
    c.r[v1].sd[0] = sx(0x00460000u);
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[25] = ld32((reg(c, v1) + 24688u));
    c.f[24] = ld32((reg(c, v0) + 24696u));
    c.budget -= 13;
    { bool again;
    do {
        c.f[1] = ld32((reg(c, s2) + 352u));
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[0] = reg(c, v0);
        c.f[28] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 7;
        c.f[12] = c.f[28]; CALL(0x0011CF48u, 0x0018ED80u);
        c.r[v0].sd[0] = sx(0x3F330000u);
        c.r[v1].sd[0] = sx(0x3F800000u);
        c.f[20] = c.f[0];
        c.r[v0].d[0] = c.r[v0].d[0] | 13107ull;
        c.f[0] = reg(c, v1);
        li(c, s3, ld32((reg(c, s2) + 316u)));
        c.f[4] = reg(c, v0);
        c.f[21] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
        c.r[v1].sd[0] = sx(0x40000000u);
        c.r[v0].sd[0] = sx(0x3E990000u);
        c.r[a0].d[0] = c.r[v0].d[0] | 39322ull;
        c.r[v0].sd[0] = sx(0x3FC90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[0] = reg(c, v0);
        c.f[3] = reg(c, a0);
        c.f[2] = 0u;
        c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[28]);
        c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[3]);
        c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[21]);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[27], c.f[2]);
        st32((reg(c, s3) + 164u), c.f[0]);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[26], c.f[2]);
        st32((reg(c, s3) + 168u), c.f[0]);
        c.f[0] = ld32((reg(c, s3) + 164u));
        c.f[1] = reg(c, v1);
        c.f[2] = ld32((reg(c, s5) + 80u));
        c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
        c.f[2] = fp::ee::add(c.fcr31, c.f[25], c.f[2]);
        c.budget -= 32;
        c.f[28] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]); CALL(0x0011D110u, 0x0018EE00u);
        c.r[v0].sd[0] = sx(0xC2DC0000u);
        c.r[v1].sd[0] = sx(0x40000000u);
        c.f[2] = reg(c, v0);
        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
        c.f[1] = reg(c, v1);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[2], c.f[0]);
        c.r[v0].sd[0] = sx(0x40A00000u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[28], c.f[0]);
        st32((reg(c, s3) + 32u), c.f[0]);
        c.f[2] = ld32((reg(c, s3) + 168u));
        c.f[3] = ld32((reg(c, s5) + 84u));
        c.f[0] = reg(c, v0);
        c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
        c.f[3] = fp::ee::add(c.fcr31, c.f[24], c.f[3]);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[3], c.f[1]);
        st32((reg(c, s3) + 36u), c.f[1]);
        c.f[1] = ld32((reg(c, s5) + 88u));
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[22]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 23;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]); CALL(0x0014C5F0u, 0x0018EE5Cu);
        c.r[v0].sd[0] = sx(0x3F000000u);
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[0]));
        c.budget -= 6;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.f[1] = reg(c, v0);
            c.budget -= 4;
            { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018EE98u | kUnwind; return true; } goto L_0018EE98; } }
        }
        c.f[2] = fp::ee::sub(c.fcr31, c.f[20], c.f[0]);
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.r[v1].sd[0] = sx(0x40A00000u);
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
        c.f[0] = ld32((reg(c, s5) + 104u));
        st32((sp0 + 176u), c.f[21]);
        st32((reg(c, s1)), c.f[21]);
        st32((reg(c, s0)), c.f[21]);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
        st32((reg(c, s6)), c.f[0]);
        ld128((sp0 + 176u) & ~15u, c.r[v0]);
        st128((reg(c, s3) + 192u) & ~15u, c.r[v0]);
        li(c, t9, ld32((reg(c, s3) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 36u)));
        c.budget -= 12;
        c.r[a0].d[0] = c.r[s3].d[0] + 0ull; VCALL(0x0018EEE0u);
        li(c, s4, reg(c, s4) + 1u);
        c.r[v0].d[0] = c.r[s4].sd[0] < 9ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s2, reg(c, s2) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018ED64u | kUnwind; return true; } }
    } while (again); }
    c.f[1] = ld32((reg(c, s5) + 460u));
    c.r[v0].sd[0] = sx(0x40800000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 7;
    if ((c.fcr31 & kFpuCondition) != 0) {
        li(c, v1, ld32((reg(c, s5) + 68u)));
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, a2, 0u + 1u);
        c.f[0] = fp::cvt_w_s(c.f[1]);
        li(c, v0, reg(c, v0) + 24656u);
        li(c, a0, ld32((reg(c, s5) + 452u)));
        c.r[a3].d[0] = c.r[a2].d[0] + 0ull;
        li(c, t0, ld32((reg(c, v1) + 8u)));
        li(c, v1, c.f[0]);
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a1, ld32((reg(c, v0))));
        li(c, v1, ld32((reg(c, t0) + 20u)));
        li(c, a1, reg(c, a1) << 2);
        li(c, v0, ld32((reg(c, t0) + 24u)));
        li(c, v1, reg(c, v1) + reg(c, a1));
        li(c, v1, ld32((reg(c, v1))));
        c.budget -= 20;
        li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x0014CC60u, 0x0018F008u);
        c.f[1] = ld32((reg(c, s5) + 460u));
        c.r[v1].sd[0] = sx(0x40800000u);
        c.f[2] = reg(c, v1);
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[0] = reg(c, v0);
        c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[2]);
        c.budget -= 11;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0018EF10u | kUnwind; return true; }
    } else {
        c.f[12] = 0u;
        c.budget -= 1;
    }
    c.f[2] = ld32((reg(c, s5) + 80u));
    c.r[v1].sd[0] = sx(0x41800000u);
    c.f[1] = reg(c, v1);
    li(c, s0, ld32((reg(c, s5) + 456u)));
    c.r[v0].sd[0] = sx(0x42200000u);
    c.f[0] = reg(c, v0);
    c.r[v1].sd[0] = sx(0x43600000u);
    c.r[v0].sd[0] = sx(0x43000000u);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
    li(c, a0, reg(c, s0) + 192u);
    st32((reg(c, s0) + 32u), c.f[1]);
    c.f[1] = ld32((reg(c, s5) + 84u));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((reg(c, s0) + 36u), c.f[0]);
    st32((reg(c, s0) + 164u), reg(c, v1));
    c.budget -= 17;
    st32((reg(c, s0) + 168u), reg(c, v0)); CALL(0x0015F010u, 0x0018EF54u);
    c.f[1] = ld32((reg(c, s5) + 88u));
    c.r[v0].sd[0] = sx(0x41000000u);
    c.f[0] = reg(c, v0);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[23]);
    c.budget -= 7;
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]); CALL(0x0014C5F0u, 0x0018EF70u);
    li(c, t9, ld32((reg(c, s0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0018EF80u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 160u));
    c.f[28] = ld32((sp0 + 32u));
    ld128((sp0 + 144u) & ~15u, c.r[s6]);
    c.f[27] = ld32((sp0 + 28u));
    ld128((sp0 + 128u) & ~15u, c.r[s5]);
    c.f[26] = ld32((sp0 + 24u));
    ld128((sp0 + 112u) & ~15u, c.r[s4]);
    c.f[25] = ld32((sp0 + 20u));
    ld128((sp0 + 96u) & ~15u, c.r[s3]);
    c.f[24] = ld32((sp0 + 16u));
    ld128((sp0 + 80u) & ~15u, c.r[s2]);
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 64u) & ~15u, c.r[s1]);
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 48u) & ~15u, c.r[s0]);
    c.f[21] = ld32((sp0 + 4u));
    c.f[20] = ld32((sp0));
    c.budget -= 18;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 192u);  c.pc = to; return true; }
}

// FUN_0018F490: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 136940, 13EE30, 14A0B0, 14A380, 14C240, 14C5F0, 14C710, 14CC40, 14CD50, 14D5C0, 1912D0, 191480, 1917C0, 191B50, 1920F0, 1923C0; 43 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0018F490(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 240u); sp0 = reg(c, sp);
    li(c, v1, 0u + 1001u);
    st64((sp0 + 112u), c.r[ra].d[0]);
    st128((sp0 + 96u) & ~15u, c.r[s6]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[a1].d[0] = ld16((reg(c, a0)));
    c.budget -= 13;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0]; c.r[s5].d[0] = c.r[a0].d[0] + 0ull;  if (t) { goto L_00190768; } }
    li(c, v1, 0u + 1000u);
    c.budget -= 3;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0];  if (t) { goto L_00190620; } }
    li(c, v1, 0u + 503u);
    c.budget -= 3;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0];  if (t) { goto L_00190570; } }
    li(c, v1, 0u + 502u);
    c.budget -= 3;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0];  if (t) { goto L_001904C8; } }
    li(c, v1, 0u + 501u);
    c.budget -= 3;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0];  if (t) { goto L_00190430; } }
    li(c, v1, 0u + 500u);
    c.budget -= 3;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0];  if (t) { goto L_001902BC; } }
    li(c, v1, 0u + 100u);
    c.budget -= 3;
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        li(c, v1, 0u + 10u);
        c.budget -= 3;
        if (c.r[a1].d[0] != c.r[v1].d[0]) {
            li(c, v1, 0u + 5u);
            c.budget -= 3;
            if (c.r[a1].d[0] == c.r[v1].d[0]) {
                c.budget -= 2;
                CALL(0x001912D0u, 0x0018FEB0u);
                c.f[1] = ld32((reg(c, s5) + 488u));
                c.r[v1].sd[0] = sx(0x3E800000u);
                c.f[0] = reg(c, v1);
                fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                c.budget -= 7;
                if ((c.fcr31 & kFpuCondition) != 0) {
                    c.r[ra].d[0] = ld64((sp0 + 112u));
                    c.budget -= 1;
                    ld128((sp0 + 96u) & ~15u, c.r[s6]);
                    ld128((sp0 + 80u) & ~15u, c.r[s5]);
                    ld128((sp0 + 64u) & ~15u, c.r[s4]);
                    ld128((sp0 + 48u) & ~15u, c.r[s3]);
                    ld128((sp0 + 32u) & ~15u, c.r[s2]);
                    ld128((sp0 + 16u) & ~15u, c.r[s1]);
                    ld128((sp0) & ~15u, c.r[s0]);
                    c.budget -= 9;
                    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
                }
                li(c, a0, ld32((reg(c, s5) + 196u)));
                c.r[v0].sd[0] = sx(0x42C80000u);
                c.f[12] = reg(c, v0);
                c.f[13] = 0u;
                li(c, t9, ld32((reg(c, a0))));
                li(c, t9, ld32((reg(c, t9) + 16u)));
                c.budget -= 8;
                VCALL(0x0018FEECu);
                li(c, a0, ld32((reg(c, s5) + 196u)));
                li(c, t9, ld32((reg(c, a0))));
                li(c, t9, ld32((reg(c, t9) + 28u)));
                c.budget -= 5;
                li(c, a1, 0u + 2u); VCALL(0x0018FF00u);
                li(c, a0, ld32((reg(c, s5) + 196u)));
                c.f[12] = 0u;
                c.r[v0].sd[0] = sx(0x41A00000u);
                c.f[14] = reg(c, v0);
                li(c, t9, ld32((reg(c, a0))));
                li(c, t9, ld32((reg(c, t9) + 40u)));
                c.budget -= 8;
                c.f[13] = c.f[12]; VCALL(0x0018FF20u);
                c.r[s3].d[0] = 0ull + 0ull;
                c.r[s2].d[0] = c.r[s5].d[0] + 0ull;
                c.budget -= 2;
                { bool again;
                do {
                    li(c, s1, ld32((reg(c, s2) + 88u)));
                    li(c, s0, ld32((reg(c, s2) + 108u)));
                    li(c, t9, ld32((reg(c, s1) + 8u)));
                    li(c, t9, ld32((reg(c, t9) + 36u)));
                    c.budget -= 6;
                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0018FF40u);
                    li(c, t9, ld32((reg(c, s1) + 8u)));
                    li(c, t9, ld32((reg(c, t9) + 40u)));
                    c.budget -= 4;
                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0018FF50u);
                    li(c, t9, ld32((reg(c, s0) + 8u)));
                    li(c, t9, ld32((reg(c, t9) + 36u)));
                    c.budget -= 4;
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0018FF60u);
                    li(c, t9, ld32((reg(c, s0) + 8u)));
                    li(c, t9, ld32((reg(c, t9) + 40u)));
                    c.budget -= 4;
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0018FF70u);
                    li(c, s3, reg(c, s3) + 1u);
                    c.r[v1].d[0] = c.r[s3].sd[0] < 5ll ? 1ull : 0ull;
                    c.budget -= 4;
                    again = c.r[v1].d[0] != 0ull; li(c, s2, reg(c, s2) + 4u);
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018FF28u | kUnwind; return true; } }
                } while (again); }
                li(c, v1, 0u + 10u);
                c.budget -= 3;
                st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v1)));
                c.budget -= 2;
                c.r[ra].d[0] = ld64((sp0 + 112u));
                ld128((sp0 + 96u) & ~15u, c.r[s6]);
                ld128((sp0 + 80u) & ~15u, c.r[s5]);
                ld128((sp0 + 64u) & ~15u, c.r[s4]);
                ld128((sp0 + 48u) & ~15u, c.r[s3]);
                ld128((sp0 + 32u) & ~15u, c.r[s2]);
                ld128((sp0 + 16u) & ~15u, c.r[s1]);
                ld128((sp0) & ~15u, c.r[s0]);
                c.budget -= 9;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
            }
            li(c, v1, 0u + 1u);
            c.budget -= 3;
            if (c.r[a1].d[0] != c.r[v1].d[0]) {
                c.budget -= 2;
                if (c.r[a1].d[0] != 0ull) {
                    c.budget -= 2;
                    c.budget -= 2;
                    c.r[ra].d[0] = ld64((sp0 + 112u));
                    ld128((sp0 + 96u) & ~15u, c.r[s6]);
                    ld128((sp0 + 80u) & ~15u, c.r[s5]);
                    ld128((sp0 + 64u) & ~15u, c.r[s4]);
                    ld128((sp0 + 48u) & ~15u, c.r[s3]);
                    ld128((sp0 + 32u) & ~15u, c.r[s2]);
                    ld128((sp0 + 16u) & ~15u, c.r[s1]);
                    ld128((sp0) & ~15u, c.r[s0]);
                    c.budget -= 9;
                    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
                }
                c.budget -= 2;
                li(c, a0, 0u + 124u); CALL(0x00100590u, 0x0018F548u);
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[a0].sd[0] = sx(0x004C0000u);
                    c.r[v1].sd[0] = sx(0x004C0000u);
                    li(c, a0, reg(c, a0) - 20416u);
                    li(c, v1, reg(c, v1) - 25808u);
                    st32((reg(c, v0)), reg(c, a0));
                    st32((reg(c, v0) + 100u), reg(c, v1));
                    st32((reg(c, v0) + 4u), 0u);
                    st32((reg(c, v0) + 8u), 0u);
                    st32((reg(c, v0) + 12u), 0u);
                    st32((reg(c, v0) + 16u), 0u);
                    st32((reg(c, v0) + 24u), 0u);
                    st32((reg(c, v0) + 28u), 0u);
                    st32((reg(c, v0) + 32u), 0u);
                    st32((reg(c, v0) + 36u), 0u);
                    st8((reg(c, v0) + 40u), static_cast<std::uint8_t>(0u));
                    st32((reg(c, v0) + 76u), 0u);
                    st32((reg(c, v0) + 80u), 0u);
                    st32((reg(c, v0) + 84u), 0u);
                    c.budget -= 20;
                    st32((reg(c, v0) + 88u), 0u);
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x0018F550u | kUnwind; return true; }
                }
                st32((reg(c, s5) + 196u), reg(c, v0));
                li(c, a0, ld32((reg(c, s5) + 196u)));
                li(c, t9, ld32((reg(c, a0))));
                li(c, t9, ld32((reg(c, t9) + 8u)));
                c.budget -= 6;
                VCALL(0x0018F568u);
                c.budget -= 2;
                li(c, a0, 0u + 64u); CALL(0x00100590u, 0x0018F570u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                    if (!t) {
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0014D5C0u, 0x0018F580u);
                    }
                }
                st32((reg(c, s5) + 72u), reg(c, s0));
                li(c, a3, 0u - 1u);
                li(c, v0, ld32((reg(c, s5) + 68u)));
                li(c, a0, ld32((reg(c, s5) + 72u)));
                li(c, a1, ld32((reg(c, v0) + 12u)));
                li(c, a2, ld32((reg(c, v0) + 1264u)));
                c.budget -= 8;
                c.r[t0].d[0] = 0ull + 0ull; CALL(0x0014CD50u, 0x0018F5A0u);
                c.budget -= 2;
                li(c, a0, 0u + 224u); CALL(0x00100590u, 0x0018F5A8u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                    if (!t) {
                        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                        c.budget -= 3;
                        li(c, a1, 0u + 1u); CALL(0x0014A380u, 0x0018F5BCu);
                    }
                }
                st32((reg(c, s5) + 76u), reg(c, s0));
                li(c, a0, ld32((reg(c, s5) + 76u)));
                c.budget -= 4;
                li(c, a1, 0u + 4u); CALL(0x0014A0B0u, 0x0018F5CCu);
                c.r[v0].sd[0] = sx(0x43A00000u);
                li(c, a1, ld32((reg(c, s5) + 72u)));
                c.f[5] = reg(c, v0);
                li(c, a0, ld32((reg(c, s5) + 76u)));
                c.f[3] = 0u;
                c.r[v1].sd[0] = sx(0x43E00000u);
                c.r[v0].sd[0] = sx(0x42C00000u);
                c.f[4] = reg(c, v0);
                c.r[v0].sd[0] = sx(0x40A00000u);
                c.f[2] = reg(c, v0);
                st32((reg(c, a0) + 184u), reg(c, a1));
                c.f[6] = ld32((reg(c, s5) + 60u));
                c.r[v0].sd[0] = sx(0x00460000u);
                c.f[1] = ld32((reg(c, v0) + 21940u));
                c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[4]);
                c.r[v0].sd[0] = sx(0x3F4C0000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
                c.f[0] = reg(c, v0);
                c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
                li(c, v0, ld32((reg(c, s5) + 76u)));
                c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                c.f[0] = fp::cvt_s_w(c.f[6]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[0]);
                st32((reg(c, v0) + 32u), c.f[0]);
                li(c, v0, ld32((reg(c, s5) + 76u)));
                st32((reg(c, v0) + 36u), reg(c, v1));
                c.budget -= 29;
                li(c, a0, ld32((reg(c, s5) + 76u))); CALL(0x0014C5F0u, 0x0018F640u);
                li(c, a1, ld32((reg(c, s5) + 76u)));
                c.r[v0].sd[0] = sx(0x3F800000u);
                c.r[t4].sd[0] = sx(0xC2C00000u);
                st32((sp0 + 176u), reg(c, v0));
                st32((sp0 + 180u), reg(c, v0));
                c.r[t3].sd[0] = sx(0xC3400000u);
                st32((sp0 + 184u), reg(c, v0));
                c.r[t2].sd[0] = sx(0x43400000u);
                st32((sp0 + 188u), 0u);
                c.r[t1].sd[0] = sx(0x42C00000u);
                st32((sp0 + 160u), reg(c, v0));
                c.r[a0].sd[0] = sx(0x433F0000u);
                li(c, a1, ld32((reg(c, a1) + 160u)));
                c.r[v1].sd[0] = sx(0x42BE0000u);
                st32((sp0 + 164u), reg(c, v0));
                st32((sp0 + 168u), reg(c, v0));
                st32((sp0 + 172u), 0u);
                st32((sp0 + 144u), reg(c, v0));
                st32((sp0 + 148u), reg(c, v0));
                st32((sp0 + 152u), reg(c, v0));
                st32((sp0 + 128u), reg(c, v0));
                st32((reg(c, a1)), reg(c, t4));
                st32((sp0 + 132u), reg(c, v0));
                st32((sp0 + 136u), reg(c, v0));
                li(c, v0, ld32((reg(c, s5) + 76u)));
                st32((sp0 + 156u), 0u);
                st32((sp0 + 140u), 0u);
                ld128((sp0 + 176u) & ~15u, c.r[t0]);
                ld128((sp0 + 160u) & ~15u, c.r[a3]);
                ld128((sp0 + 144u) & ~15u, c.r[a2]);
                li(c, v0, ld32((reg(c, v0) + 160u)));
                ld128((sp0 + 128u) & ~15u, c.r[a1]);
                st32((reg(c, v0) + 4u), reg(c, t3));
                li(c, v0, ld32((reg(c, s5) + 76u)));
                li(c, v0, ld32((reg(c, v0) + 160u)));
                st32((reg(c, v0) + 8u), reg(c, t4));
                li(c, v0, ld32((reg(c, s5) + 76u)));
                li(c, v0, ld32((reg(c, v0) + 160u)));
                st32((reg(c, v0) + 12u), reg(c, t2));
                li(c, v0, ld32((reg(c, s5) + 76u)));
                li(c, v0, ld32((reg(c, v0) + 160u)));
                st32((reg(c, v0) + 16u), reg(c, t1));
                li(c, v0, ld32((reg(c, s5) + 76u)));
                li(c, v0, ld32((reg(c, v0) + 160u)));
                st32((reg(c, v0) + 20u), reg(c, t3));
                li(c, v0, ld32((reg(c, s5) + 76u)));
                li(c, v0, ld32((reg(c, v0) + 160u)));
                st32((reg(c, v0) + 24u), reg(c, t1));
                li(c, v0, ld32((reg(c, s5) + 76u)));
                li(c, v0, ld32((reg(c, v0) + 160u)));
                st32((reg(c, v0) + 28u), reg(c, t2));
                li(c, v0, ld32((reg(c, s5) + 76u)));
                li(c, v0, ld32((reg(c, v0) + 164u)));
                st128((reg(c, v0)) & ~15u, c.r[t0]);
                li(c, v0, ld32((reg(c, s5) + 76u)));
                li(c, v0, ld32((reg(c, v0) + 164u)));
                st128((reg(c, v0) + 16u) & ~15u, c.r[a3]);
                li(c, v0, ld32((reg(c, s5) + 76u)));
                li(c, v0, ld32((reg(c, v0) + 164u)));
                st128((reg(c, v0) + 32u) & ~15u, c.r[a2]);
                li(c, v0, ld32((reg(c, s5) + 76u)));
                li(c, v0, ld32((reg(c, v0) + 164u)));
                st128((reg(c, v0) + 48u) & ~15u, c.r[a1]);
                li(c, v0, ld32((reg(c, s5) + 76u)));
                li(c, v0, ld32((reg(c, v0) + 188u)));
                st32((reg(c, v0)), 0u);
                li(c, v0, ld32((reg(c, s5) + 76u)));
                li(c, v0, ld32((reg(c, v0) + 188u)));
                st32((reg(c, v0) + 4u), 0u);
                li(c, v0, ld32((reg(c, s5) + 76u)));
                li(c, v0, ld32((reg(c, v0) + 188u)));
                st32((reg(c, v0) + 8u), 0u);
                li(c, v0, ld32((reg(c, s5) + 76u)));
                li(c, v0, ld32((reg(c, v0) + 188u)));
                st32((reg(c, v0) + 12u), reg(c, a0));
                li(c, v0, ld32((reg(c, s5) + 76u)));
                li(c, v0, ld32((reg(c, v0) + 188u)));
                st32((reg(c, v0) + 16u), reg(c, v1));
                li(c, v0, ld32((reg(c, s5) + 76u)));
                li(c, v0, ld32((reg(c, v0) + 188u)));
                st32((reg(c, v0) + 20u), 0u);
                li(c, v0, ld32((reg(c, s5) + 76u)));
                li(c, v0, ld32((reg(c, v0) + 188u)));
                st32((reg(c, v0) + 24u), reg(c, v1));
                li(c, v0, ld32((reg(c, s5) + 76u)));
                li(c, v0, ld32((reg(c, v0) + 188u)));
                st32((reg(c, v0) + 28u), reg(c, a0));
                c.budget -= 89;
                li(c, a0, ld32((reg(c, s5) + 76u))); CALL(0x0014C710u, 0x0018F7A4u);
                li(c, a0, ld32((reg(c, s5) + 76u)));
                li(c, t9, ld32((reg(c, a0) + 8u)));
                li(c, t9, ld32((reg(c, t9) + 36u)));
                c.budget -= 5;
                VCALL(0x0018F7B8u);
                li(c, a0, ld32((reg(c, s5) + 76u)));
                li(c, t9, ld32((reg(c, a0) + 8u)));
                li(c, t9, ld32((reg(c, t9) + 40u)));
                c.budget -= 5;
                VCALL(0x0018F7CCu);
                st32((reg(c, s5) + 84u), 0u);
                c.r[s4].d[0] = 0ull + 0ull;
                st32((reg(c, s5) + 80u), 0u);
                c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
                c.budget -= 4;
                { bool again;
                do {
                    li(c, a1, ld32((reg(c, s5) + 68u)));
                    li(c, v0, ld32((reg(c, s5) + 64u)));
                    c.r[v1].d[0] = ld16((reg(c, a1) + 1424u));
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
                    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v0) + 1428u)));
                    c.r[at].d[0] = c.r[v0].sd[0] < 24ll ? 1ull : 0ull;
                    c.budget -= 7;
                    if (c.r[at].d[0] == 0ull) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018F850u | kUnwind; return true; } goto L_0018F850; } }
                    }
                    li(c, v1, reg(c, v0) << 2);
                    c.r[v0].sd[0] = sx(0x00460000u);
                    li(c, v0, reg(c, v0) + 23104u);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, v1, ld32((reg(c, v0))));
                    c.budget -= 7;
                    if (c.r[v1].d[0] == 0ull) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018F850u | kUnwind; return true; } goto L_0018F850; } }
                    }
                    li(c, v0, ld32((reg(c, a1) + 1380u)));
                    c.r[v0].d[0] = c.r[v0].d[0] & c.r[v1].d[0];
                    c.budget -= 4;
                    if (c.r[v0].d[0] != 0ull) {
                        c.budget -= 2;
                        c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                    } else {
                        c.r[v1].d[0] = 0ull + 0ull;
                        c.budget -= 1;
                    }
L_0018F850:;
                    li(c, v0, reg(c, s5) + reg(c, s4));
                    st8((reg(c, v0) + 168u), static_cast<std::uint8_t>(reg(c, v1)));
                    c.budget -= 4;
                    { const bool t = c.r[s4].d[0] == 0ull; li(c, s6, reg(c, v0) + 168u);
                        if (!t) {
                            c.r[s1].d[0] = c.r[a0].d[0] & 65535ull;
                            c.budget -= 3;
                            { const bool t = c.r[s1].sd[0] < 0; c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                                if (t) {
                                    li(c, v1, ld32((reg(c, s5) + 68u)));
                                    c.r[a1].d[0] = ld16((reg(c, v1) + 1424u));
                                    c.budget -= 4;
                                    { const bool t = 0ull == 0ull; li(c, a0, reg(c, s1) + reg(c, a1));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018F884u | kUnwind; return true; } goto L_0018F884; } }
                                }
                            }
                            li(c, v1, ld32((reg(c, s5) + 68u)));
                            c.r[a1].d[0] = ld16((reg(c, v1) + 1424u));
                            c.r[v0].d[0] = c.r[s1].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
                            c.budget -= 5;
                            if (c.r[v0].d[0] == 0ull) {
                                li(c, a0, reg(c, s1) - reg(c, a1));
                                c.budget -= 1;
                            }
L_0018F884:;
                            c.r[v0].d[0] = c.r[a0].d[0] & 65535ull;
                            li(c, t0, ld32((reg(c, s5) + 60u)));
                            li(c, v0, reg(c, v0) << 1);
                            c.r[a0].sd[0] = sx(0x00460000u);
                            li(c, v0, reg(c, v1) + reg(c, v0));
                            li(c, a0, reg(c, a0) + 23952u);
                            c.r[a3].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v0) + 1428u)));
                            li(c, v0, reg(c, t0) << 2);
                            li(c, t0, reg(c, v0) + reg(c, t0));
                            li(c, v0, reg(c, t0) << 2);
                            li(c, v0, reg(c, t0) + reg(c, v0));
                            li(c, a3, reg(c, v0) + reg(c, a3));
                            li(c, a3, reg(c, a3) << 1);
                            li(c, a0, reg(c, a0) + reg(c, a3));
                            c.r[a0].d[0] = ld16((reg(c, a0)));
                            li(c, a0, reg(c, a0) << 2);
                            li(c, a0, reg(c, v1) + reg(c, a0));
                            li(c, a0, ld32((reg(c, a0) + 796u)));
                            c.budget -= 20;
                            { const bool t = c.r[s1].sd[0] < 0; c.r[a2].d[0] = c.r[s1].d[0] + 0ull;
                                if (t) {
                                    c.r[a1].d[0] = c.r[a1].d[0] & 65535ull;
                                    c.budget -= 3;
                                    { const bool t = 0ull == 0ull; li(c, a2, reg(c, s1) + reg(c, a1));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018F8E8u | kUnwind; return true; } goto L_0018F8E8; } }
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
                            c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a2) + 1428u)));
                            li(c, v0, reg(c, v0) + reg(c, a2));
                            li(c, v0, reg(c, v0) << 1);
                            li(c, v0, reg(c, a1) + reg(c, v0));
                            c.r[v0].d[0] = ld16((reg(c, v0)));
                            li(c, v0, reg(c, v0) << 2);
                            li(c, v0, reg(c, v1) + reg(c, v0));
                            c.budget -= 14;
                            li(c, a1, ld32((reg(c, v0) + 404u))); CALL(0x0014CC40u, 0x0018F920u);
                            c.budget -= 2;
                            li(c, a0, 0u + 224u);
                        } else {
                            c.r[s1].d[0] = c.r[a0].d[0] & 65535ull;
                            c.budget -= 3;
                            { const bool t = c.r[s1].sd[0] < 0; c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                                if (t) {
                                    li(c, v1, ld32((reg(c, s5) + 68u)));
                                    c.r[a1].d[0] = ld16((reg(c, v1) + 1424u));
                                    c.budget -= 4;
                                    { const bool t = 0ull == 0ull; li(c, a0, reg(c, s1) + reg(c, a1));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018F94Cu | kUnwind; return true; } goto L_0018F94C; } }
                                }
                            }
                            li(c, v1, ld32((reg(c, s5) + 68u)));
                            c.r[a1].d[0] = ld16((reg(c, v1) + 1424u));
                            c.r[v0].d[0] = c.r[s1].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
                            c.budget -= 5;
                            if (c.r[v0].d[0] == 0ull) {
                                li(c, a0, reg(c, s1) - reg(c, a1));
                                c.budget -= 1;
                            }
L_0018F94C:;
                            c.r[v0].d[0] = c.r[a0].d[0] & 65535ull;
                            li(c, t0, ld32((reg(c, s5) + 60u)));
                            li(c, v0, reg(c, v0) << 1);
                            c.r[a0].sd[0] = sx(0x00460000u);
                            li(c, v0, reg(c, v1) + reg(c, v0));
                            li(c, a0, reg(c, a0) + 23952u);
                            c.r[a3].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v0) + 1428u)));
                            li(c, a2, ld32((reg(c, s5) + 64u)));
                            li(c, v0, reg(c, t0) << 2);
                            li(c, t0, reg(c, v0) + reg(c, t0));
                            li(c, v0, reg(c, t0) << 2);
                            li(c, v0, reg(c, t0) + reg(c, v0));
                            li(c, a3, reg(c, v0) + reg(c, a3));
                            li(c, a3, reg(c, a3) << 1);
                            li(c, a0, reg(c, a0) + reg(c, a3));
                            c.r[a0].d[0] = ld16((reg(c, a0)));
                            li(c, a0, reg(c, a0) << 2);
                            li(c, a0, reg(c, v1) + reg(c, a0));
                            c.budget -= 20;
                            { const bool t = c.r[a2].sd[0] < 0; li(c, a0, ld32((reg(c, a0) + 796u)));
                                if (t) {
                                    c.r[a1].d[0] = c.r[a1].d[0] & 65535ull;
                                    c.budget -= 3;
                                    { const bool t = 0ull == 0ull; li(c, a2, reg(c, a2) + reg(c, a1));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018F9B0u | kUnwind; return true; } goto L_0018F9B0; } }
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
                            c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a2) + 1428u)));
                            li(c, v0, reg(c, v0) + reg(c, a2));
                            li(c, v0, reg(c, v0) << 1);
                            li(c, v0, reg(c, a1) + reg(c, v0));
                            c.r[v0].d[0] = ld16((reg(c, v0)));
                            li(c, v0, reg(c, v0) << 2);
                            li(c, v0, reg(c, v1) + reg(c, v0));
                            li(c, a1, ld32((reg(c, v0) + 12u)));
                            c.r[v0].d[0] = ld16((reg(c, a1) + 30u));
                            c.budget -= 16;
                            if (c.r[v0].d[0] != 0ull) {
                                c.r[v1].d[0] = ld16((reg(c, a1) + 28u));
                                li(c, v0, ld32((reg(c, a1) + 24u)));
                                li(c, v1, reg(c, v1) + 8u);
                                li(c, v1, reg(c, a1) + reg(c, v1));
                                li(c, v1, reg(c, v1) + 8u);
                                c.budget -= 7;
                                li(c, a1, reg(c, v0) + reg(c, v1));
                            } else {
                                c.r[a1].d[0] = 0ull + 0ull;
                                c.budget -= 1;
                            }
                            c.budget -= 2;
                            CALL(0x0014CC40u, 0x0018FA18u);
                            li(c, a0, 0u + 224u);
                            c.budget -= 1;
                        }
                    }
                    c.budget -= 2;
                    CALL(0x00100590u, 0x0018FA24u);
                    c.budget -= 2;
                    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
                        if (!t) {
                            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                            c.budget -= 3;
                            li(c, a1, 0u + 1u); CALL(0x0014A380u, 0x0018FA38u);
                        }
                    }
                    li(c, a0, 0u + 224u);
                    c.budget -= 3;
                    st32((reg(c, s0) + 88u), reg(c, s2)); CALL(0x00100590u, 0x0018FA44u);
                    c.budget -= 2;
                    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
                        if (!t) {
                            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                            c.budget -= 3;
                            li(c, a1, 0u + 1u); CALL(0x0014A380u, 0x0018FA58u);
                        }
                    }
                    st32((reg(c, s0) + 108u), reg(c, s2));
                    li(c, a1, 0u + 4u);
                    li(c, s3, ld32((reg(c, s0) + 88u)));
                    li(c, s2, ld32((reg(c, s0) + 108u)));
                    c.budget -= 6;
                    c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x0014A0B0u, 0x0018FA70u);
                    c.budget -= 2;
                    { const bool t = c.r[s1].sd[0] < 0; c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
                        if (t) {
                            li(c, v0, ld32((reg(c, s5) + 68u)));
                            c.r[v1].d[0] = ld16((reg(c, v0) + 1424u));
                            c.budget -= 4;
                            { const bool t = 0ull == 0ull; li(c, a1, reg(c, s1) + reg(c, v1));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018FA90u | kUnwind; return true; } goto L_0018FA90; } }
                        }
                    }
                    li(c, v0, ld32((reg(c, s5) + 68u)));
                    c.r[a0].d[0] = ld16((reg(c, v0) + 1424u));
                    c.r[v1].d[0] = c.r[s1].sd[0] < c.r[a0].sd[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    if (c.r[v1].d[0] == 0ull) {
                        li(c, a1, reg(c, s1) - reg(c, a0));
                        c.budget -= 1;
                    }
L_0018FA90:;
                    li(c, a3, ld32((reg(c, s5) + 60u)));
                    c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
                    li(c, a0, reg(c, v1) << 1);
                    li(c, a1, reg(c, v0) + reg(c, a0));
                    c.r[v1].sd[0] = sx(0x00460000u);
                    c.r[t0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a1) + 1428u)));
                    li(c, v1, reg(c, v1) + 23952u);
                    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                    li(c, a2, reg(c, a3) << 2);
                    li(c, a3, reg(c, a2) + reg(c, a3));
                    li(c, a2, reg(c, a3) << 2);
                    li(c, a2, reg(c, a3) + reg(c, a2));
                    li(c, a1, 0u + 4u);
                    li(c, a2, reg(c, a2) + reg(c, t0));
                    li(c, a2, reg(c, a2) << 1);
                    li(c, v1, reg(c, v1) + reg(c, a2));
                    c.r[v1].d[0] = ld16((reg(c, v1)));
                    li(c, v1, reg(c, v1) << 2);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, v0, ld32((reg(c, v0) + 796u)));
                    c.budget -= 22;
                    st32((reg(c, s3) + 184u), reg(c, v0)); CALL(0x0014A0B0u, 0x0018FAE8u);
                    c.budget -= 2;
                    if (c.r[s1].sd[0] < 0) {
                        li(c, v0, ld32((reg(c, s5) + 68u)));
                        c.r[v1].d[0] = ld16((reg(c, v0) + 1424u));
                        c.budget -= 4;
                        { const bool t = 0ull == 0ull; li(c, s1, reg(c, s1) + reg(c, v1));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018FB08u | kUnwind; return true; } goto L_0018FB08; } }
                    }
                    li(c, v0, ld32((reg(c, s5) + 68u)));
                    c.r[a0].d[0] = ld16((reg(c, v0) + 1424u));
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
                    li(c, a3, ld32((reg(c, s5) + 60u)));
                    li(c, v1, reg(c, v0) + reg(c, v1));
                    li(c, a2, reg(c, a2) + 23952u);
                    c.r[t0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v1) + 1428u)));
                    c.f[0] = reg(c, s4);
                    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                    c.f[2] = fp::cvt_s_w(c.f[0]);
                    c.r[v1].sd[0] = sx(0x3E800000u);
                    c.f[3] = reg(c, v1);
                    c.f[0] = 0u;
                    c.r[v1].sd[0] = sx(0x3F800000u);
                    c.f[1] = reg(c, v1);
                    li(c, v1, reg(c, a3) << 2);
                    li(c, a3, reg(c, v1) + reg(c, a3));
                    li(c, v1, reg(c, a3) << 2);
                    li(c, v1, reg(c, a3) + reg(c, v1));
                    li(c, v1, reg(c, v1) + reg(c, t0));
                    li(c, v1, reg(c, v1) << 1);
                    li(c, v1, reg(c, a2) + reg(c, v1));
                    c.r[v1].d[0] = ld16((reg(c, v1)));
                    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                    c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[2]);
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                    li(c, v1, reg(c, v1) << 2);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, v0, ld32((reg(c, v0) + 796u)));
                    st32((reg(c, s2) + 184u), reg(c, v0));
                    st32((reg(c, s0) + 128u), c.f[0]);
                    st32((reg(c, s0) + 148u), reg(c, s4));
                    li(c, v0, ld32((reg(c, s5) + 68u)));
                    c.f[12] = ld32((reg(c, s0) + 128u));
                    c.r[a3].d[0] = ld8((reg(c, s6)));
                    li(c, a2, ld32((reg(c, s5) + 60u)));
                    c.f[13] = ld32((reg(c, v0) + 1328u));
                    c.budget -= 39;
                    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00191B50u, 0x0018FBA4u);
                    li(c, s4, reg(c, s4) + 1u);
                    c.r[v0].d[0] = c.r[s4].sd[0] < 5ll ? 1ull : 0ull;
                    c.budget -= 4;
                    again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018F7DCu | kUnwind; return true; } }
                } while (again); }
                c.budget -= 2;
                li(c, a0, 0u + 1552u); CALL(0x00100480u, 0x0018FBBCu);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                    if (t) {
                        c.r[a1].sd[0] = sx(0x00150000u);
                        c.r[a2].sd[0] = sx(0x00150000u);
                        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                        li(c, a1, reg(c, a1) - 10816u);
                        li(c, a2, reg(c, a2) - 10912u);
                        li(c, a3, 0u + 64u);
                        c.budget -= 8;
                        li(c, t0, 0u + 24u); CALL(0x001022A0u, 0x0019099Cu);
                        c.budget -= 2;
                        c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                        if (c.budget < 0 && preempt(c)) { c.pc = 0x0018FBC4u | kUnwind; return true; }
                    }
                }
                st32((reg(c, s5) + 300u), reg(c, s0));
                c.r[s1].d[0] = 0ull + 0ull;
                c.r[s0].d[0] = 0ull + 0ull;
                c.budget -= 3;
                { bool again;
                do {
                    c.budget -= 2;
                    { const bool t = c.r[s1].sd[0] < 0; c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
                        if (t) {
                            li(c, v0, ld32((reg(c, s5) + 68u)));
                            c.r[v1].d[0] = ld16((reg(c, v0) + 1424u));
                            c.budget -= 4;
                            { const bool t = 0ull == 0ull; li(c, a1, reg(c, s1) + reg(c, v1));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018FBF0u | kUnwind; return true; } goto L_0018FBF0; } }
                        }
                    }
                    li(c, v0, ld32((reg(c, s5) + 68u)));
                    c.r[a0].d[0] = ld16((reg(c, v0) + 1424u));
                    c.r[v1].d[0] = c.r[s1].sd[0] < c.r[a0].sd[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    if (c.r[v1].d[0] == 0ull) {
                        li(c, a1, reg(c, s1) - reg(c, a0));
                        c.budget -= 1;
                    }
L_0018FBF0:;
                    li(c, t1, ld32((reg(c, s5) + 60u)));
                    c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
                    li(c, a0, ld32((reg(c, s5) + 300u)));
                    li(c, v1, reg(c, v1) << 1);
                    li(c, a2, ld32((reg(c, v0) + 1264u)));
                    li(c, v1, reg(c, v0) + reg(c, v1));
                    c.r[t0].d[0] = 0ull + 0ull;
                    c.r[t2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v1) + 1428u)));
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
                    c.r[v1].d[0] = ld16((reg(c, v1)));
                    li(c, v1, reg(c, v1) << 2);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, a1, ld32((reg(c, v0) + 12u)));
                    c.budget -= 24;
                    c.r[a3].d[0] = c.r[a0].d[0] + 0ull; CALL(0x0014CD50u, 0x0018FC50u);
                    li(c, s1, reg(c, s1) + 1u);
                    c.r[v1].d[0] = c.r[s1].sd[0] < 24ll ? 1ull : 0ull;
                    c.budget -= 4;
                    again = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 64u);
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018FBD0u | kUnwind; return true; } }
                } while (again); }
                li(c, a0, ld32((reg(c, s5) + 64u)));
                li(c, v1, 0u - 1u);
                st32((reg(c, s5) + 312u), reg(c, a0));
                st32((reg(c, s5) + 184u), reg(c, a0));
                st8((reg(c, s5) + 308u), static_cast<std::uint8_t>(0u));
                st32((reg(c, s5) + 304u), reg(c, v1));
                c.r[v1].d[0] = ld16((reg(c, s5)));
                li(c, v1, reg(c, v1) + 1u);
                c.budget -= 10;
                st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v1)));
                c.budget -= 2;
                c.r[ra].d[0] = ld64((sp0 + 112u));
                ld128((sp0 + 96u) & ~15u, c.r[s6]);
                ld128((sp0 + 80u) & ~15u, c.r[s5]);
                ld128((sp0 + 64u) & ~15u, c.r[s4]);
                ld128((sp0 + 48u) & ~15u, c.r[s3]);
                ld128((sp0 + 32u) & ~15u, c.r[s2]);
                ld128((sp0 + 16u) & ~15u, c.r[s1]);
                ld128((sp0) & ~15u, c.r[s0]);
                c.budget -= 9;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
            }
            li(c, s2, sp0 + 192u);
            c.r[a0].d[0] = 0ull + 0ull;
            c.r[v1].d[0] = c.r[s2].d[0] + 0ull;
            c.budget -= 3;
            { bool again;
            do {
                st32((reg(c, v1)), reg(c, a0));
                li(c, v0, reg(c, a0) + 1u);
                st32((reg(c, v1) + 4u), reg(c, v0));
                li(c, v0, reg(c, a0) + 2u);
                st32((reg(c, v1) + 8u), reg(c, v0));
                li(c, v0, reg(c, a0) + 3u);
                st32((reg(c, v1) + 12u), reg(c, v0));
                li(c, v0, reg(c, a0) + 4u);
                st32((reg(c, v1) + 16u), reg(c, v0));
                li(c, a0, reg(c, a0) + 5u);
                c.r[v0].d[0] = c.r[a0].sd[0] < 10ll ? 1ull : 0ull;
                c.budget -= 13;
                again = c.r[v0].d[0] != 0ull; li(c, v1, reg(c, v1) + 20u);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018FC94u | kUnwind; return true; } }
            } while (again); }
            li(c, a0, sp0 + 192u);
            li(c, a2, 0u + 10u);
            c.budget -= 4;
            c.r[a1].d[0] = c.r[a0].d[0] + 0ull; CALL(0x00191480u, 0x0018FCD8u);
            c.r[s4].d[0] = 0ull + 0ull;
            c.r[s3].d[0] = c.r[s5].d[0] + 0ull;
            c.budget -= 2;
            { bool again;
            do {
                c.budget -= 2;
                li(c, a0, 0u + 64u); CALL(0x00100590u, 0x0018FCE8u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                    if (t) {
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0014D5C0u, 0x001909C0u);
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; st32((reg(c, s3) + 320u), reg(c, s0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018FCF4u | kUnwind; return true; } goto L_0018FCF4; } }
                    }
                }
                st32((reg(c, s3) + 320u), reg(c, s0));
                c.budget -= 1;
L_0018FCF4:;
                li(c, a1, ld32((reg(c, s2))));
                c.budget -= 3;
                if (c.r[a1].sd[0] < 0) {
                    li(c, v0, ld32((reg(c, s5) + 68u)));
                    c.r[v1].d[0] = ld16((reg(c, v0) + 1424u));
                    c.budget -= 4;
                    li(c, a1, reg(c, a1) + reg(c, v1));
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x0018FD18u | kUnwind; return true; }
                } else {
                    li(c, v0, ld32((reg(c, s5) + 68u)));
                    c.r[a0].d[0] = ld16((reg(c, v0) + 1424u));
                    c.r[v1].d[0] = c.r[a1].sd[0] < c.r[a0].sd[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    if (c.r[v1].d[0] == 0ull) {
                        li(c, a1, reg(c, a1) - reg(c, a0));
                        c.budget -= 1;
                    }
                }
                li(c, t2, ld32((reg(c, s5) + 60u)));
                c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
                li(c, v1, reg(c, v1) << 1);
                c.r[t1].sd[0] = sx(0x00460000u);
                li(c, a3, ld32((reg(c, s5) + 60u)));
                li(c, v1, reg(c, v0) + reg(c, v1));
                c.r[t4].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v1) + 1428u)));
                li(c, t1, reg(c, t1) + 23952u);
                li(c, a2, ld32((reg(c, v0) + 1264u)));
                li(c, a0, ld32((reg(c, s3) + 320u)));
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
                c.r[v1].d[0] = ld16((reg(c, v1)));
                li(c, v1, reg(c, v1) << 2);
                li(c, v0, reg(c, v0) + reg(c, v1));
                li(c, a1, ld32((reg(c, v0) + 12u)));
                c.budget -= 28;
                c.r[t0].d[0] = 0ull + 0ull; CALL(0x0014CD50u, 0x0018FD88u);
                c.budget -= 2;
                li(c, a0, 0u + 224u); CALL(0x00100590u, 0x0018FD90u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                    if (!t) {
                        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                        c.budget -= 3;
                        li(c, a1, 0u + 1u); CALL(0x0014A380u, 0x0018FDA4u);
                    }
                }
                li(c, a0, 0u + 224u);
                c.budget -= 3;
                st32((reg(c, s3) + 360u), reg(c, s0)); CALL(0x00100590u, 0x0018FDB0u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                    if (t) {
                        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                        c.budget -= 3;
                        li(c, a1, 0u + 1u); CALL(0x0014A380u, 0x001909E4u);
                        c.budget -= 2;
                        st32((reg(c, s3) + 400u), reg(c, s0));
                        if (c.budget < 0 && preempt(c)) { c.pc = 0x0018FDBCu | kUnwind; return true; }
                    } else {
                        st32((reg(c, s3) + 400u), reg(c, s0));
                        c.budget -= 1;
                    }
                }
                li(c, v0, ld32((reg(c, s2))));
                c.r[at].d[0] = c.r[v0].sd[0] < 24ll ? 1ull : 0ull;
                c.budget -= 4;
                { const bool t = c.r[at].d[0] == 0ull; li(c, a0, ld32((reg(c, s5) + 68u)));
                    if (t) {
                        c.budget -= 2;
                        c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                        if (c.budget < 0 && preempt(c)) { c.pc = 0x0018FE04u | kUnwind; return true; }
                    } else {
                        li(c, v1, reg(c, v0) << 2);
                        c.r[v0].sd[0] = sx(0x00460000u);
                        li(c, v0, reg(c, v0) + 23104u);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        li(c, v1, ld32((reg(c, v0))));
                        c.budget -= 7;
                        if (c.r[v1].d[0] == 0ull) {
                            c.budget -= 2;
                            c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                            if (c.budget < 0 && preempt(c)) { c.pc = 0x0018FE04u | kUnwind; return true; }
                        } else {
                            li(c, v0, ld32((reg(c, a0) + 1380u)));
                            c.r[v0].d[0] = c.r[v0].d[0] & c.r[v1].d[0];
                            c.budget -= 4;
                            if (c.r[v0].d[0] != 0ull) {
                                c.budget -= 2;
                                c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                            } else {
                                c.r[v0].d[0] = 0ull + 0ull;
                                c.budget -= 1;
                            }
                        }
                    }
                }
                li(c, s6, reg(c, s5) + reg(c, s4));
                li(c, a1, 0u + 4u);
                st8((reg(c, s6) + 440u), static_cast<std::uint8_t>(reg(c, v0)));
                li(c, s1, ld32((reg(c, s3) + 360u)));
                li(c, s0, ld32((reg(c, s3) + 400u)));
                c.budget -= 7;
                c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0014A0B0u, 0x0018FE20u);
                li(c, v0, ld32((reg(c, s3) + 320u)));
                c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                li(c, a1, 0u + 4u);
                c.budget -= 5;
                st32((reg(c, s1) + 184u), reg(c, v0)); CALL(0x0014A0B0u, 0x0018FE34u);
                c.f[0] = reg(c, s4);
                c.r[v0].sd[0] = sx(0xBE800000u);
                li(c, v1, ld32((reg(c, s3) + 320u)));
                c.f[1] = reg(c, v0);
                c.f[0] = fp::cvt_s_w(c.f[0]);
                c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                st32((reg(c, s0) + 184u), reg(c, v1));
                c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
                st32((reg(c, s3) + 452u), c.f[0]);
                li(c, v0, ld32((reg(c, s5) + 68u)));
                c.f[12] = ld32((reg(c, s3) + 452u));
                c.r[a3].d[0] = ld8((reg(c, s6) + 168u));
                li(c, a2, ld32((reg(c, s5) + 60u)));
                c.f[13] = ld32((reg(c, v0) + 1328u));
                c.budget -= 17;
                c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00191B50u, 0x0018FE78u);
                li(c, t9, ld32((reg(c, s1) + 8u)));
                li(c, t9, ld32((reg(c, t9) + 36u)));
                c.budget -= 4;
                c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0018FE88u);
                li(c, s4, reg(c, s4) + 1u);
                li(c, s3, reg(c, s3) + 4u);
                c.r[v1].d[0] = c.r[s4].sd[0] < 10ll ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull; li(c, s2, reg(c, s2) + 4u);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018FCE0u | kUnwind; return true; } }
            } while (again); }
            li(c, v1, 0u + 5u);
            c.budget -= 3;
            st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v1)));
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 112u));
            ld128((sp0 + 96u) & ~15u, c.r[s6]);
            ld128((sp0 + 80u) & ~15u, c.r[s5]);
            ld128((sp0 + 64u) & ~15u, c.r[s4]);
            ld128((sp0 + 48u) & ~15u, c.r[s3]);
            ld128((sp0 + 32u) & ~15u, c.r[s2]);
            ld128((sp0 + 16u) & ~15u, c.r[s1]);
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 9;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
        }
        c.budget -= 2;
        CALL(0x001912D0u, 0x0018FF94u);
        li(c, a0, ld32((reg(c, s5) + 196u)));
        c.r[v0].sd[0] = sx(0x00510000u);
        li(c, t9, ld32((reg(c, a0))));
        li(c, t9, ld32((reg(c, t9) + 20u)));
        c.budget -= 6;
        c.f[12] = ld32((reg(c, v0) + 5904u)); VCALL(0x0018FFACu);
        c.r[s1].d[0] = 0ull + 0ull;
        c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
        c.budget -= 2;
        { bool again;
        do {
            li(c, a0, ld32((reg(c, s5) + 196u)));
            li(c, t9, ld32((reg(c, a0))));
            li(c, t9, ld32((reg(c, t9) + 96u)));
            c.budget -= 5;
            VCALL(0x0018FFC8u);
            c.r[v0].sd[0] = sx(0x42C80000u);
            c.r[v1].sd[0] = sx(0x3E800000u);
            c.f[1] = reg(c, v0);
            c.f[2] = reg(c, s1);
            c.f[4] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
            c.r[v0].sd[0] = sx(0x3F800000u);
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
            st32((reg(c, s0) + 128u), c.f[0]);
            c.budget -= 4;
            again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0018FFB4u | kUnwind; return true; } }
        } while (again); }
        li(c, a0, ld32((reg(c, s5) + 196u)));
        c.budget -= 1;
        li(c, t9, ld32((reg(c, a0))));
        c.budget -= 1;
        li(c, t9, ld32((reg(c, t9) + 136u)));
        c.budget -= 3;
        VCALL(0x00190024u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.r[v1].sd[0] = sx(0x3F400000u);
            st32((reg(c, s5) + 128u), reg(c, v0));
            c.r[s1].d[0] = 0ull + 0ull;
            st32((reg(c, s5) + 132u), reg(c, v1));
            c.r[v0].sd[0] = sx(0x3F000000u);
            st32((reg(c, s5) + 136u), reg(c, v0));
            c.r[v1].sd[0] = sx(0x3E800000u);
            st32((reg(c, s5) + 140u), reg(c, v1));
            li(c, v0, 0u + 1u);
            st32((reg(c, s5) + 144u), 0u);
            c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
            st8((reg(c, s5) + 192u), static_cast<std::uint8_t>(reg(c, v0)));
            st32((reg(c, s5) + 188u), 0u);
            st32((reg(c, s5) + 84u), reg(c, v0));
            c.budget -= 15;
            { bool again;
            do {
                li(c, v0, ld32((reg(c, s0) + 360u)));
                c.budget -= 3;
                li(c, a0, ld32((reg(c, v0) + 12u))); CALL(0x0013EE30u, 0x00190A44u);
                li(c, v1, 0u + 1u);
                c.budget -= 3;
                if (c.r[v0].d[0] == c.r[v1].d[0]) {
                    li(c, a0, ld32((reg(c, s0) + 360u)));
                    li(c, t9, ld32((reg(c, a0) + 8u)));
                    li(c, t9, ld32((reg(c, t9) + 44u)));
                    c.budget -= 5;
                    VCALL(0x00190A64u);
                    c.budget -= 1;
                }
                li(c, v0, ld32((reg(c, s0) + 400u)));
                c.budget -= 3;
                li(c, a0, ld32((reg(c, v0) + 12u))); CALL(0x0013EE30u, 0x00190A74u);
                li(c, v1, 0u + 1u);
                c.budget -= 3;
                if (c.r[v0].d[0] == c.r[v1].d[0]) {
                    li(c, a0, ld32((reg(c, s0) + 400u)));
                    li(c, t9, ld32((reg(c, a0) + 8u)));
                    li(c, t9, ld32((reg(c, t9) + 44u)));
                    c.budget -= 5;
                    VCALL(0x00190AB0u);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190A80u | kUnwind; return true; } goto L_00190A80; } }
                }
L_00190A80:;
                li(c, s1, reg(c, s1) + 1u);
                c.r[v0].d[0] = c.r[s1].sd[0] < 10ll ? 1ull : 0ull;
                c.budget -= 4;
                again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190A38u | kUnwind; return true; } }
            } while (again); }
            li(c, v0, 0u + 100u);
            c.budget -= 3;
            st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0019002Cu | kUnwind; return true; }
        }
        c.r[s0].d[0] = 0ull + 0ull;
        c.r[s1].d[0] = c.r[s5].d[0] + 0ull;
        c.budget -= 2;
        { bool again;
        do {
            li(c, v1, ld32((reg(c, s5) + 68u)));
            li(c, v0, reg(c, s5) + reg(c, s0));
            c.f[12] = ld32((reg(c, s1) + 128u));
            c.budget -= 3;
            li(c, a0, ld32((reg(c, s1) + 88u)));
            li(c, a1, ld32((reg(c, s1) + 108u)));
            li(c, a2, ld32((reg(c, s5) + 60u)));
            c.f[13] = ld32((reg(c, v1) + 1328u));
            c.budget -= 6;
            c.r[a3].d[0] = ld8((reg(c, v0) + 168u)); CALL(0x00191B50u, 0x00190058u);
            li(c, a0, ld32((reg(c, s1) + 88u)));
            li(c, t9, ld32((reg(c, a0) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 36u)));
            c.budget -= 5;
            VCALL(0x0019006Cu);
            li(c, a0, ld32((reg(c, s1) + 108u)));
            li(c, t9, ld32((reg(c, a0) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 36u)));
            c.budget -= 5;
            VCALL(0x00190080u);
            li(c, s0, reg(c, s0) + 1u);
            c.r[v1].d[0] = c.r[s0].sd[0] < 5ll ? 1ull : 0ull;
            c.budget -= 4;
            again = c.r[v1].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190034u | kUnwind; return true; } }
        } while (again); }
        c.budget -= 2;
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 112u));
        ld128((sp0 + 96u) & ~15u, c.r[s6]);
        ld128((sp0 + 80u) & ~15u, c.r[s5]);
        ld128((sp0 + 64u) & ~15u, c.r[s4]);
        ld128((sp0 + 48u) & ~15u, c.r[s3]);
        ld128((sp0 + 32u) & ~15u, c.r[s2]);
        ld128((sp0 + 16u) & ~15u, c.r[s1]);
        ld128((sp0) & ~15u, c.r[s0]);
        c.budget -= 9;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
    }
    li(c, v0, ld32((reg(c, s5) + 188u)));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_00190AB8; } }
L_001900A4:;
    li(c, v1, ld32((reg(c, s5) + 188u)));
    li(c, v0, 0u + 10u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00190BE8; } }
    li(c, v0, 0u + 20u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].d[0] = ld8((reg(c, s5) + 180u));
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.r[a1].d[0] = 0ull + 0ull;
            c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
            li(c, v1, 0u + 1u);
            c.budget -= 3;
            for (;;) {
                li(c, v0, ld32((reg(c, a0) + 148u)));
                c.budget -= 3;
                if (c.r[v0].d[0] == c.r[v1].d[0]) {
                    c.budget -= 2;
                    li(c, v0, reg(c, a1) << 2);
                } else {
                    li(c, a1, reg(c, a1) + 1u);
                    c.r[v0].d[0] = c.r[a1].sd[0] < 5ll ? 1ull : 0ull;
                    c.budget -= 4;
                    { const bool t = c.r[v0].d[0] != 0ull; li(c, a0, reg(c, a0) + 4u); if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001900D8u | kUnwind; return true; } continue; } }
                    c.r[a1].d[0] = 0ull + 0ull;
                    li(c, v0, reg(c, a1) << 2);
                    c.budget -= 2;
                }
                break;
            }
            li(c, a2, ld32((reg(c, s5) + 64u)));
            li(c, v0, reg(c, v0) + reg(c, s5));
            li(c, v0, ld32((reg(c, v0) + 88u)));
            c.budget -= 5;
            { const bool t = c.r[a2].sd[0] < 0; li(c, a0, ld32((reg(c, v0) + 184u)));
                if (t) {
                    li(c, a1, ld32((reg(c, s5) + 68u)));
                    c.r[v0].d[0] = ld16((reg(c, a1) + 1424u));
                    c.budget -= 4;
                    li(c, a2, reg(c, a2) + reg(c, v0));
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x00190130u | kUnwind; return true; }
                } else {
                    li(c, a1, ld32((reg(c, s5) + 68u)));
                    c.r[v1].d[0] = ld16((reg(c, a1) + 1424u));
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
            li(c, a2, ld32((reg(c, s5) + 60u)));
            li(c, a1, reg(c, v0) + reg(c, a1));
            li(c, v1, reg(c, v1) + 23952u);
            c.r[a3].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a1) + 1428u)));
            li(c, v0, ld32((reg(c, s5) + 68u)));
            li(c, a1, reg(c, a2) << 2);
            li(c, a2, reg(c, a1) + reg(c, a2));
            li(c, a1, reg(c, a2) << 2);
            li(c, a1, reg(c, a2) + reg(c, a1));
            li(c, a1, reg(c, a1) + reg(c, a3));
            li(c, a1, reg(c, a1) << 1);
            li(c, v1, reg(c, v1) + reg(c, a1));
            c.r[v1].d[0] = ld16((reg(c, v1)));
            li(c, v1, reg(c, v1) << 2);
            li(c, v0, reg(c, v1) + reg(c, v0));
            li(c, a1, ld32((reg(c, v0) + 12u)));
            c.r[v0].d[0] = ld16((reg(c, a1) + 30u));
            c.budget -= 22;
            if (c.r[v0].d[0] != 0ull) {
                c.r[v1].d[0] = ld16((reg(c, a1) + 28u));
                li(c, v0, ld32((reg(c, a1) + 24u)));
                li(c, v1, reg(c, v1) + 8u);
                li(c, v1, reg(c, a1) + reg(c, v1));
                li(c, v1, reg(c, v1) + 8u);
                c.budget -= 7;
                li(c, a1, reg(c, v0) + reg(c, v1));
            } else {
                c.r[a1].d[0] = 0ull + 0ull;
                c.budget -= 1;
            }
            c.budget -= 2;
            CALL(0x0014CC40u, 0x001901B0u);
            li(c, v0, 0u + 1u);
            st8((reg(c, s5) + 180u), static_cast<std::uint8_t>(reg(c, v0)));
            c.budget -= 2;
        }
        c.r[v0].sd[0] = sx(0x00510000u);
        c.f[1] = ld32((reg(c, v0) + 5904u));
        c.f[0] = ld32((reg(c, s5) + 176u));
        c.f[4] = ld32((reg(c, s5) + 316u));
        c.f[2] = 0u;
        c.r[v0].sd[0] = sx(0x3E800000u);
        c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[1]);
        c.f[3] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[3]));
        c.budget -= 13;
        { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s5) + 176u), c.f[0]);
            if (t) {
                st32((reg(c, s5) + 176u), c.f[3]);
                c.r[s1].d[0] = 0ull + 0ull;
                c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
                c.budget -= 3;
                { bool again;
                do {
                    li(c, v0, ld32((reg(c, s0) + 148u)));
                    li(c, v0, reg(c, v0) - 1u);
                    c.budget -= 4;
                    { const bool t = c.r[v0].sd[0] >= 0; st32((reg(c, s0) + 148u), reg(c, v0));
                        if (!t) {
                            li(c, v0, ld32((reg(c, s5) + 64u)));
                            li(c, a0, reg(c, v0) + 4u);
                            c.budget -= 4;
                            if (c.r[a0].sd[0] < 0) {
                                li(c, a3, ld32((reg(c, s5) + 68u)));
                                c.r[v0].d[0] = ld16((reg(c, a3) + 1424u));
                                c.budget -= 4;
                                { const bool t = 0ull == 0ull; li(c, a0, reg(c, a0) + reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190FCCu | kUnwind; return true; } goto L_00190FCC; } }
                            }
                            li(c, a3, ld32((reg(c, s5) + 68u)));
                            c.r[v1].d[0] = ld16((reg(c, a3) + 1424u));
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
                            li(c, a1, ld32((reg(c, s5) + 60u)));
                            li(c, a0, reg(c, a3) + reg(c, v0));
                            li(c, v1, reg(c, v1) + 23952u);
                            c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a0) + 1428u)));
                            li(c, v0, ld32((reg(c, s0) + 88u)));
                            li(c, a0, reg(c, a1) << 2);
                            li(c, a1, reg(c, a0) + reg(c, a1));
                            li(c, a0, reg(c, a1) << 2);
                            li(c, a0, reg(c, a1) + reg(c, a0));
                            li(c, a0, reg(c, a0) + reg(c, a2));
                            li(c, a0, reg(c, a0) << 1);
                            li(c, v1, reg(c, v1) + reg(c, a0));
                            c.r[a1].d[0] = ld16((reg(c, v1)));
                            li(c, v1, reg(c, a1) << 2);
                            li(c, v1, reg(c, a3) + reg(c, v1));
                            li(c, v1, ld32((reg(c, v1) + 796u)));
                            st32((reg(c, v0) + 184u), reg(c, v1));
                            li(c, a0, ld32((reg(c, s5) + 68u)));
                            li(c, v0, ld32((reg(c, s5) + 64u)));
                            c.r[v1].d[0] = ld16((reg(c, a0) + 1424u));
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
                            c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v0) + 1428u)));
                            c.r[at].d[0] = c.r[v0].sd[0] < 24ll ? 1ull : 0ull;
                            c.budget -= 7;
                            if (c.r[at].d[0] == 0ull) {
                                c.budget -= 2;
                                { const bool t = 0ull == 0ull; c.r[a0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00191090u | kUnwind; return true; } goto L_00191090; } }
                            }
                            li(c, v1, reg(c, v0) << 2);
                            c.r[v0].sd[0] = sx(0x00460000u);
                            li(c, v0, reg(c, v0) + 23104u);
                            li(c, v0, reg(c, v0) + reg(c, v1));
                            li(c, v1, ld32((reg(c, v0))));
                            c.budget -= 7;
                            if (c.r[v1].d[0] == 0ull) {
                                c.budget -= 2;
                                { const bool t = 0ull == 0ull; c.r[a0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00191090u | kUnwind; return true; } goto L_00191090; } }
                            }
                            li(c, v0, ld32((reg(c, a0) + 1380u)));
                            c.r[v0].d[0] = c.r[v0].d[0] & c.r[v1].d[0];
                            c.budget -= 4;
                            if (c.r[v0].d[0] != 0ull) {
                                c.budget -= 2;
                                c.r[a0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                            } else {
                                c.r[a0].d[0] = 0ull + 0ull;
                                c.budget -= 1;
                            }
L_00191090:;
                            li(c, v0, reg(c, s5) + reg(c, s1));
                            li(c, v1, reg(c, a1) << 2);
                            st8((reg(c, v0) + 168u), static_cast<std::uint8_t>(reg(c, a0)));
                            li(c, v0, ld32((reg(c, s5) + 68u)));
                            li(c, a0, ld32((reg(c, s0) + 88u)));
                            li(c, v0, reg(c, v0) + reg(c, v1));
                            li(c, a1, ld32((reg(c, v0) + 404u)));
                            c.budget -= 9;
                            li(c, a0, ld32((reg(c, a0) + 184u))); CALL(0x0014CC40u, 0x001910B4u);
                            li(c, v0, 0u + 4u);
                            st32((reg(c, s0) + 148u), reg(c, v0));
                            c.budget -= 2;
                        }
                    }
                    li(c, s1, reg(c, s1) + 1u);
                    c.r[v0].d[0] = c.r[s1].sd[0] < 5ll ? 1ull : 0ull;
                    c.budget -= 4;
                    again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190F94u | kUnwind; return true; } }
                } while (again); }
                li(c, v0, 0u + 40u);
                c.budget -= 3;
                st32((reg(c, s5) + 188u), reg(c, v0));
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00190238u | kUnwind; return true; }
            } else {
                c.r[v1].sd[0] = sx(0x3F800000u);
                c.r[v0].sd[0] = sx(0x3FA00000u);
                c.f[0] = reg(c, v1);
                c.r[a1].d[0] = 0ull + 0ull;
                c.f[1] = reg(c, v0);
                c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
                c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
                c.budget -= 7;
                { bool again;
                do {
                    c.f[2] = ld32((reg(c, a0) + 148u));
                    c.f[0] = ld32((reg(c, s5) + 176u));
                    c.f[2] = fp::cvt_s_w(c.f[2]);
                    c.f[2] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[2]);
                    c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
                    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
                    c.budget -= 8;
                    { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, a0) + 128u), c.f[0]);
                        if (t) {
                            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                            c.budget -= 3;
                            { const bool t = 0ull == 0ull; st32((reg(c, a0) + 128u), c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190228u | kUnwind; return true; } goto L_00190228; } }
                        }
                    }
L_00190228:;
                    li(c, a1, reg(c, a1) + 1u);
                    c.r[v0].d[0] = c.r[a1].sd[0] < 5ll ? 1ull : 0ull;
                    c.budget -= 4;
                    again = c.r[v0].d[0] != 0ull; li(c, a0, reg(c, a0) + 4u);
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190208u | kUnwind; return true; } }
                } while (again); }
            }
        }
    }
L_00190238:;
    li(c, v1, ld32((reg(c, s5) + 188u)));
    li(c, v0, 0u + 40u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].sd[0] = sx(0x3E800000u);
        c.f[0] = ld32((reg(c, s5) + 148u));
        c.f[3] = reg(c, v0);
        c.f[1] = 0u;
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[2] = reg(c, v0);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        li(c, v0, 0u + 1u);
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
        c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[0]);
        st32((reg(c, s5) + 128u), c.f[0]);
        c.f[0] = ld32((reg(c, s5) + 152u));
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[0]);
        st32((reg(c, s5) + 132u), c.f[0]);
        c.f[0] = ld32((reg(c, s5) + 156u));
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[0]);
        st32((reg(c, s5) + 136u), c.f[0]);
        c.f[0] = ld32((reg(c, s5) + 160u));
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[0]);
        st32((reg(c, s5) + 140u), c.f[0]);
        c.f[0] = ld32((reg(c, s5) + 164u));
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[0]);
        st32((reg(c, s5) + 144u), c.f[0]);
        st32((reg(c, s5) + 84u), reg(c, v0));
        st32((reg(c, s5) + 188u), 0u);
        c.budget -= 35;
        st8((reg(c, s5) + 192u), static_cast<std::uint8_t>(reg(c, v0)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00190248u | kUnwind; return true; }
    }
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 2;
    { bool again;
    do {
        li(c, v1, ld32((reg(c, s5) + 68u)));
        li(c, v0, reg(c, s5) + reg(c, s1));
        c.f[12] = ld32((reg(c, s0) + 128u));
        li(c, a0, ld32((reg(c, s0) + 88u)));
        li(c, a1, ld32((reg(c, s0) + 108u)));
        li(c, a2, ld32((reg(c, s5) + 60u)));
        c.f[13] = ld32((reg(c, v1) + 1328u));
        c.budget -= 9;
        c.r[a3].d[0] = ld8((reg(c, v0) + 168u)); CALL(0x00191B50u, 0x00190274u);
        li(c, a0, ld32((reg(c, s0) + 88u)));
        li(c, t9, ld32((reg(c, a0) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 36u)));
        c.budget -= 5;
        VCALL(0x00190288u);
        li(c, a0, ld32((reg(c, s0) + 108u)));
        li(c, t9, ld32((reg(c, a0) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 36u)));
        c.budget -= 5;
        VCALL(0x0019029Cu);
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 5ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190250u | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x001917C0u, 0x001902B4u);
    c.budget -= 2;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 112u));
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
L_001902BC:;
    c.r[a0].d[0] = 0ull + 0ull;
    c.r[v1].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 2;
    for (;;) {
        li(c, v0, ld32((reg(c, v1) + 148u)));
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            li(c, v0, reg(c, a0) << 2);
        } else {
            li(c, a0, reg(c, a0) + 1u);
            c.r[v0].d[0] = c.r[a0].sd[0] < 5ll ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[v0].d[0] != 0ull; li(c, v1, reg(c, v1) + 4u); if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001902C4u | kUnwind; return true; } continue; } }
            c.r[a0].d[0] = 0ull + 0ull;
            li(c, v0, reg(c, a0) << 2);
            c.budget -= 2;
        }
        break;
    }
    c.r[s3].d[0] = 0ull + 0ull;
    li(c, v0, reg(c, v0) + reg(c, s5));
    c.r[s2].d[0] = c.r[s5].d[0] + 0ull;
    li(c, v0, ld32((reg(c, v0) + 88u)));
    li(c, s1, ld32((reg(c, v0) + 184u)));
    st8((reg(c, s5) + 296u), static_cast<std::uint8_t>(0u));
    c.budget -= 6;
    { bool again;
    do {
        c.f[2] = reg(c, s3);
        c.r[v0].sd[0] = sx(0x42700000u);
        c.r[v1].sd[0] = sx(0x40A00000u);
        li(c, a0, 0u + 384u);
        c.f[2] = fp::cvt_s_w(c.f[2]);
        c.f[1] = reg(c, v0);
        c.f[0] = 0u;
        c.f[3] = reg(c, v1);
        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[2]);
        c.budget -= 12;
        st32((reg(c, s2) + 256u), c.f[0]); CALL(0x00100590u, 0x00190338u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
            if (!t) {
                c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                c.budget -= 3;
                li(c, a1, 0u + 1u); CALL(0x0014C240u, 0x0019034Cu);
                c.budget -= 1;
            }
        }
        st32((reg(c, s2) + 216u), reg(c, s0));
        li(c, s0, ld32((reg(c, s2) + 216u)));
        li(c, t9, ld32((reg(c, s0) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 20u)));
        c.budget -= 6;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x00190368u);
        st32((reg(c, s0) + 160u), reg(c, s1));
        st32((reg(c, s0) + 172u), 0u);
        st32((reg(c, s0) + 176u), 0u);
        c.r[v0].d[0] = ld16((reg(c, s1) + 52u));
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
        st32((reg(c, s0) + 180u), c.f[0]);
        c.r[v0].d[0] = ld16((reg(c, s1) + 54u));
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
        st32((reg(c, s0) + 184u), c.f[0]);
        c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
        c.budget -= 4;
        c.r[a1].d[0] = c.r[s3].d[0] + 0ull; CALL(0x001920F0u, 0x001903F0u);
        li(c, a0, ld32((reg(c, s2) + 216u)));
        li(c, t9, ld32((reg(c, a0) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 40u)));
        c.budget -= 5;
        VCALL(0x00190404u);
        li(c, s3, reg(c, s3) + 1u);
        c.r[v0].d[0] = c.r[s3].sd[0] < 10ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s2, reg(c, s2) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190308u | kUnwind; return true; } }
    } while (again); }
    c.r[v0].d[0] = ld16((reg(c, s5)));
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 5;
    st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0))); CALL(0x001917C0u, 0x00190428u);
    c.budget -= 2;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 112u));
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
L_00190430:;
    c.r[s2].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 3;
    { bool again;
    do {
        c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
        c.budget -= 3;
        c.r[a1].d[0] = c.r[s1].d[0] + 0ull; CALL(0x001920F0u, 0x00190448u);
        c.f[1] = ld32((reg(c, s0) + 256u));
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
        c.budget -= 6;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.r[s2].d[0] = 0ull + 0ull;
            c.budget -= 2;
        }
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 10ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0019043Cu | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        c.r[s1].d[0] = 0ull + 0ull;
        c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
        c.budget -= 2;
        { bool again;
        do {
            li(c, a0, ld32((reg(c, s0) + 216u)));
            li(c, t9, ld32((reg(c, a0) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 44u)));
            c.budget -= 5;
            VCALL(0x0019049Cu);
            li(c, s1, reg(c, s1) + 1u);
            c.r[v0].d[0] = c.r[s1].sd[0] < 10ll ? 1ull : 0ull;
            c.budget -= 4;
            again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190488u | kUnwind; return true; } }
        } while (again); }
        c.r[v0].d[0] = ld16((reg(c, s5)));
        li(c, v0, reg(c, v0) + 1u);
        st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0)));
        c.budget -= 3;
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x001917C0u, 0x001904C0u);
    c.budget -= 2;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 112u));
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
L_001904C8:;
    c.r[s2].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 3;
    { bool again;
    do {
        li(c, v0, ld32((reg(c, s0) + 216u)));
        li(c, a0, ld32((reg(c, v0) + 12u)));
        li(c, t9, ld32((reg(c, a0) + 16u)));
        li(c, t9, ld32((reg(c, t9) + 24u)));
        c.budget -= 6;
        VCALL(0x001904ECu);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.r[s2].d[0] = 0ull + 0ull;
            c.budget -= 1;
        }
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 10ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001904D4u | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        c.r[s1].d[0] = 0ull + 0ull;
        c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
        c.budget -= 2;
        { bool again;
        do {
            li(c, a0, ld32((reg(c, s0) + 216u)));
            c.budget -= 3;
            if (c.r[a0].d[0] != 0ull) {
                li(c, t9, ld32((reg(c, a0) + 8u)));
                li(c, t9, ld32((reg(c, t9) + 8u)));
                c.budget -= 4;
                li(c, a1, 0u + 1u); VCALL(0x00190534u);
                c.budget -= 1;
            }
            li(c, s1, reg(c, s1) + 1u);
            st32((reg(c, s0) + 216u), 0u);
            c.r[v0].d[0] = c.r[s1].sd[0] < 10ll ? 1ull : 0ull;
            c.budget -= 5;
            again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190518u | kUnwind; return true; } }
        } while (again); }
        li(c, v0, 0u + 1u);
        st8((reg(c, s5) + 296u), static_cast<std::uint8_t>(reg(c, v0)));
        c.r[v0].d[0] = ld16((reg(c, s5)));
        li(c, v0, reg(c, v0) + 1u);
        st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v0)));
        c.budget -= 5;
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x001917C0u, 0x00190568u);
    c.budget -= 2;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 112u));
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
L_00190570:;
    c.r[s3].d[0] = 0ull + 0ull;
    c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 2;
L_00190578:;
    c.r[v0].sd[0] = sx(0xC2480000u);
    c.f[0] = reg(c, v0);
    li(c, s1, ld32((reg(c, s0) + 108u)));
    li(c, v0, ld32((reg(c, s5) + 68u)));
    c.f[1] = ld32((reg(c, v0) + 1328u));
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
    c.budget -= 8;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; li(c, s2, ld32((reg(c, s0) + 88u)));  if (t) { goto L_00191194; } }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s2) + 12u))); CALL(0x0013EE30u, 0x001905A0u);
    li(c, v1, 0u + 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 40u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001905BCu);
        c.budget -= 1;
    }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s1) + 12u))); CALL(0x0013EE30u, 0x001905C8u);
    li(c, v1, 0u + 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        li(c, t9, ld32((reg(c, s1) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 40u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x001905E4u);
        c.budget -= 1;
    }
L_001905E8:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s2) + 12u))); CALL(0x0013EE30u, 0x001905F0u);
    li(c, v1, 0u + 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, v1, ld32((reg(c, s5) + 68u)));
        li(c, v0, reg(c, s5) + reg(c, s3));
        li(c, a2, ld32((reg(c, s5) + 60u)));
        c.r[a3].d[0] = ld8((reg(c, v0) + 168u));
        c.f[12] = ld32((reg(c, s0) + 128u));
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
        c.budget -= 6;
        c.f[13] = ld32((reg(c, v1) + 1328u));
        c.budget -= 3;
        c.r[a1].d[0] = c.r[s1].d[0] + 0ull; CALL(0x00191B50u, 0x0019120Cu);
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 36u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x0019121Cu);
        li(c, t9, ld32((reg(c, s1) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 36u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0019122Cu);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00190600u | kUnwind; return true; }
    } else {
        c.budget -= 1;
    }
    li(c, s3, reg(c, s3) + 1u);
    c.r[v0].d[0] = c.r[s3].sd[0] < 5ll ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190578u | kUnwind; return true; } goto L_00190578; } }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x001917C0u, 0x00190618u);
    c.budget -= 2;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 112u));
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
L_00190620:;
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 2;
    { bool again;
    do {
        li(c, v0, ld32((reg(c, s0) + 216u)));
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            c.budget -= 2;
            li(c, a0, ld32((reg(c, v0) + 12u))); CALL(0x0013EE30u, 0x0019063Cu);
            li(c, v1, 0u + 1u);
            c.budget -= 3;
            if (c.r[v0].d[0] == c.r[v1].d[0]) {
                li(c, a0, ld32((reg(c, s0) + 216u)));
                li(c, t9, ld32((reg(c, a0) + 8u)));
                li(c, t9, ld32((reg(c, t9) + 44u)));
                c.budget -= 5;
                VCALL(0x0019065Cu);
                c.budget -= 1;
            }
        }
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 10ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190628u | kUnwind; return true; } }
    } while (again); }
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 2;
    { bool again;
    do {
        li(c, v0, ld32((reg(c, s0) + 88u)));
        c.budget -= 3;
        li(c, a0, ld32((reg(c, v0) + 12u))); CALL(0x0013EE30u, 0x00190684u);
        li(c, v1, 0u + 1u);
        c.budget -= 3;
        if (c.r[v0].d[0] == c.r[v1].d[0]) {
            li(c, a0, ld32((reg(c, s0) + 88u)));
            li(c, t9, ld32((reg(c, a0) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 44u)));
            c.budget -= 5;
            VCALL(0x001906A4u);
            c.budget -= 1;
        }
        li(c, v0, ld32((reg(c, s0) + 108u)));
        c.budget -= 3;
        li(c, a0, ld32((reg(c, v0) + 12u))); CALL(0x0013EE30u, 0x001906B4u);
        li(c, v1, 0u + 1u);
        c.budget -= 3;
        if (c.r[v0].d[0] == c.r[v1].d[0]) {
            li(c, a0, ld32((reg(c, s0) + 108u)));
            li(c, t9, ld32((reg(c, a0) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 44u)));
            c.budget -= 5;
            VCALL(0x0019124Cu);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001906C0u | kUnwind; return true; } goto L_001906C0; } }
        }
L_001906C0:;
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 5ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190678u | kUnwind; return true; } }
    } while (again); }
    li(c, v0, ld32((reg(c, s5) + 76u)));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, v0) + 12u))); CALL(0x0013EE30u, 0x001906DCu);
    li(c, v1, 0u + 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, a0, ld32((reg(c, s5) + 76u)));
        li(c, t9, ld32((reg(c, a0) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 44u)));
        c.budget -= 5;
        VCALL(0x001906FCu);
    }
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 2;
    { bool again;
    do {
        li(c, v0, ld32((reg(c, s0) + 360u)));
        c.budget -= 3;
        li(c, a0, ld32((reg(c, v0) + 12u))); CALL(0x0013EE30u, 0x00190710u);
        li(c, v1, 0u + 1u);
        c.budget -= 3;
        if (c.r[v0].d[0] == c.r[v1].d[0]) {
            li(c, a0, ld32((reg(c, s0) + 360u)));
            li(c, t9, ld32((reg(c, a0) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 44u)));
            c.budget -= 5;
            VCALL(0x00190730u);
        }
        li(c, v0, ld32((reg(c, s0) + 400u)));
        c.budget -= 3;
        li(c, a0, ld32((reg(c, v0) + 12u))); CALL(0x0013EE30u, 0x0019073Cu);
        li(c, v1, 0u + 1u);
        c.budget -= 3;
        if (c.r[v0].d[0] == c.r[v1].d[0]) {
            li(c, a0, ld32((reg(c, s0) + 400u)));
            li(c, t9, ld32((reg(c, a0) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 44u)));
            c.budget -= 5;
            VCALL(0x0019126Cu);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190748u | kUnwind; return true; } goto L_00190748; } }
        }
L_00190748:;
        li(c, s1, reg(c, s1) + 1u);
        c.r[v1].d[0] = c.r[s1].sd[0] < 10ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190704u | kUnwind; return true; } }
    } while (again); }
    c.r[v1].d[0] = ld16((reg(c, s5)));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 112u));
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
L_00190768:;
    c.r[s2].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 3;
    for (;;) {
        li(c, v0, ld32((reg(c, s0) + 88u)));
        li(c, a0, ld32((reg(c, v0) + 12u)));
        li(c, t9, ld32((reg(c, a0) + 16u)));
        li(c, t9, ld32((reg(c, t9) + 24u)));
        c.budget -= 6;
        VCALL(0x0019078Cu);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            c.r[s2].d[0] = 0ull + 0ull;
        } else {
            li(c, v0, ld32((reg(c, s0) + 108u)));
            li(c, a0, ld32((reg(c, v0) + 12u)));
            li(c, t9, ld32((reg(c, a0) + 16u)));
            li(c, t9, ld32((reg(c, t9) + 24u)));
            c.budget -= 6;
            VCALL(0x001907B4u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00191278; } }
            li(c, s1, reg(c, s1) + 1u);
            c.r[v1].d[0] = c.r[s1].sd[0] < 5ll ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u); if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190774u | kUnwind; return true; } continue; } }
            c.budget -= 1;
        }
        break;
    }
L_001907D0:;
    c.budget -= 2;
    if (c.r[s2].d[0] == 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 112u));
        c.budget -= 1;
        ld128((sp0 + 96u) & ~15u, c.r[s6]);
        ld128((sp0 + 80u) & ~15u, c.r[s5]);
        ld128((sp0 + 64u) & ~15u, c.r[s4]);
        ld128((sp0 + 48u) & ~15u, c.r[s3]);
        ld128((sp0 + 32u) & ~15u, c.r[s2]);
        ld128((sp0 + 16u) & ~15u, c.r[s1]);
        ld128((sp0) & ~15u, c.r[s0]);
        c.budget -= 9;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
    }
    c.r[s0].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 2;
L_001907E0:;
    li(c, v1, ld32((reg(c, s1) + 216u)));
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_00191280; } }
    li(c, a0, ld32((reg(c, v1) + 12u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 5;
    VCALL(0x00190800u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00191280; } }
    c.r[s2].d[0] = 0ull + 0ull;
    c.budget -= 1;
L_0019080C:;
    c.budget -= 2;
    if (c.r[s2].d[0] == 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 112u));
        c.budget -= 1;
        ld128((sp0 + 96u) & ~15u, c.r[s6]);
        ld128((sp0 + 80u) & ~15u, c.r[s5]);
        ld128((sp0 + 64u) & ~15u, c.r[s4]);
        ld128((sp0 + 48u) & ~15u, c.r[s3]);
        ld128((sp0 + 32u) & ~15u, c.r[s2]);
        ld128((sp0 + 16u) & ~15u, c.r[s1]);
        ld128((sp0) & ~15u, c.r[s0]);
        c.budget -= 9;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
    }
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 2;
    for (;;) {
        li(c, v0, ld32((reg(c, s0) + 360u)));
        li(c, a0, ld32((reg(c, v0) + 12u)));
        li(c, t9, ld32((reg(c, a0) + 16u)));
        li(c, t9, ld32((reg(c, t9) + 24u)));
        c.budget -= 6;
        VCALL(0x00190834u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            c.r[s2].d[0] = 0ull + 0ull;
        } else {
            li(c, v0, ld32((reg(c, s0) + 400u)));
            li(c, a0, ld32((reg(c, v0) + 12u)));
            li(c, t9, ld32((reg(c, a0) + 16u)));
            li(c, t9, ld32((reg(c, t9) + 24u)));
            c.budget -= 6;
            VCALL(0x0019085Cu);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00191298; } }
            li(c, s1, reg(c, s1) + 1u);
            c.r[v1].d[0] = c.r[s1].sd[0] < 10ll ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u); if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0019081Cu | kUnwind; return true; } continue; } }
            c.budget -= 1;
        }
        break;
    }
L_00190878:;
    c.budget -= 2;
    if (c.r[s2].d[0] == 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 112u));
        c.budget -= 1;
        ld128((sp0 + 96u) & ~15u, c.r[s6]);
        ld128((sp0 + 80u) & ~15u, c.r[s5]);
        ld128((sp0 + 64u) & ~15u, c.r[s4]);
        ld128((sp0 + 48u) & ~15u, c.r[s3]);
        ld128((sp0 + 32u) & ~15u, c.r[s2]);
        ld128((sp0 + 16u) & ~15u, c.r[s1]);
        ld128((sp0) & ~15u, c.r[s0]);
        c.budget -= 9;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
    }
    li(c, v0, ld32((reg(c, s5) + 76u)));
    li(c, a0, ld32((reg(c, v0) + 12u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 6;
    VCALL(0x00190898u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 112u));
        c.budget -= 1;
        ld128((sp0 + 96u) & ~15u, c.r[s6]);
        ld128((sp0 + 80u) & ~15u, c.r[s5]);
        ld128((sp0 + 64u) & ~15u, c.r[s4]);
        ld128((sp0 + 48u) & ~15u, c.r[s3]);
        ld128((sp0 + 32u) & ~15u, c.r[s2]);
        ld128((sp0 + 16u) & ~15u, c.r[s1]);
        ld128((sp0) & ~15u, c.r[s0]);
        c.budget -= 9;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x001923C0u, 0x001908A8u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x00136940u, 0x001908B0u);
    c.r[v1].d[0] = ld16((reg(c, s5)));
    li(c, v1, reg(c, v1) + 1u);
    st16((reg(c, s5)), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 3;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 112u));
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
L_00190AB8:;
    li(c, v0, 0u + 1u);
    st32((reg(c, s5) + 84u), reg(c, v0));
    st8((reg(c, s5) + 308u), static_cast<std::uint8_t>(reg(c, v0)));
    li(c, a2, ld32((reg(c, s5) + 68u)));
    li(c, a0, ld32((reg(c, s5) + 304u)));
    c.r[v0].d[0] = ld16((reg(c, a2) + 1426u));
    c.budget -= 8;
    if (c.r[a0].d[0] != c.r[v0].d[0]) {
        li(c, v0, ld32((reg(c, s5) + 300u)));
        li(c, v1, reg(c, a0) << 6);
        c.r[a1].d[0] = 0ull + 0ull;
        c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
        li(c, v1, reg(c, v0) + reg(c, v1));
        c.budget -= 5;
        for (;;) {
            li(c, v0, ld32((reg(c, a0) + 148u)));
            c.budget -= 3;
            if (c.r[v0].d[0] == 0ull) {
                c.budget -= 2;
                li(c, v0, reg(c, a1) << 2);
            } else {
                li(c, a1, reg(c, a1) + 1u);
                c.r[v0].d[0] = c.r[a1].sd[0] < 5ll ? 1ull : 0ull;
                c.budget -= 4;
                { const bool t = c.r[v0].d[0] != 0ull; li(c, a0, reg(c, a0) + 4u); if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190AECu | kUnwind; return true; } continue; } }
                c.r[a1].d[0] = 0ull + 0ull;
                li(c, v0, reg(c, a1) << 2);
                c.budget -= 2;
            }
            break;
        }
        li(c, v0, reg(c, v0) + reg(c, s5));
        li(c, v0, ld32((reg(c, v0) + 88u)));
        st32((reg(c, v0) + 184u), reg(c, v1));
        c.budget -= 3;
        c.budget -= 2;
        { const bool t = 0ull == 0ull; st32((reg(c, s5) + 188u), 0u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001900A4u | kUnwind; return true; } goto L_001900A4; } }
    }
    c.budget -= 2;
    if (c.r[a0].sd[0] < 0) {
        li(c, a1, ld32((reg(c, s5) + 68u)));
        c.r[v0].d[0] = ld16((reg(c, a1) + 1424u));
        c.budget -= 4;
        li(c, a0, reg(c, a0) + reg(c, v0));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00190B4Cu | kUnwind; return true; }
    } else {
        li(c, a1, ld32((reg(c, s5) + 68u)));
        c.r[v1].d[0] = ld16((reg(c, a1) + 1424u));
        c.r[v0].d[0] = c.r[a0].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
        c.budget -= 5;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, reg(c, a0) - reg(c, v1));
            c.budget -= 1;
        }
    }
    c.r[v0].d[0] = c.r[a0].d[0] & 65535ull;
    c.r[t0].d[0] = 0ull + 0ull;
    li(c, v1, reg(c, v0) << 1);
    li(c, a0, ld32((reg(c, s5) + 60u)));
    li(c, v1, reg(c, v1) + reg(c, a1));
    c.r[v0].sd[0] = sx(0x00460000u);
    c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v1) + 1428u)));
    li(c, v0, reg(c, v0) + 23952u);
    c.r[a3].d[0] = c.r[s5].d[0] + 0ull;
    li(c, v1, reg(c, a0) << 2);
    li(c, a0, reg(c, v1) + reg(c, a0));
    li(c, v1, reg(c, a0) << 2);
    li(c, v1, reg(c, a0) + reg(c, v1));
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, reg(c, v1) << 1);
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.r[v0].d[0] = ld16((reg(c, v0)));
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, v0) + reg(c, a2));
    li(c, v1, ld32((reg(c, v0) + 796u)));
    c.budget -= 20;
    for (;;) {
        li(c, v0, ld32((reg(c, a3) + 148u)));
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            li(c, v0, reg(c, t0) << 2);
        } else {
            li(c, t0, reg(c, t0) + 1u);
            c.r[v0].d[0] = c.r[t0].sd[0] < 5ll ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[v0].d[0] != 0ull; li(c, a3, reg(c, a3) + 4u); if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190B9Cu | kUnwind; return true; } continue; } }
            c.r[t0].d[0] = 0ull + 0ull;
            li(c, v0, reg(c, t0) << 2);
            c.budget -= 2;
        }
        break;
    }
    li(c, v0, reg(c, v0) + reg(c, s5));
    li(c, v0, ld32((reg(c, v0) + 88u)));
    c.budget -= 4;
    st32((reg(c, v0) + 184u), reg(c, v1));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00190B24u | kUnwind; return true; }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s5) + 188u), 0u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001900A4u | kUnwind; return true; } goto L_001900A4; } }
L_00190BE8:;
    c.r[v0].d[0] = ld8((reg(c, s5) + 180u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00190ED0; } }
    c.r[a0].d[0] = 0ull + 0ull;
    c.r[v1].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 2;
    for (;;) {
        li(c, v0, ld32((reg(c, v1) + 148u)));
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            li(c, v0, reg(c, a0) << 2);
        } else {
            li(c, a0, reg(c, a0) + 1u);
            c.r[v0].d[0] = c.r[a0].sd[0] < 5ll ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[v0].d[0] != 0ull; li(c, v1, reg(c, v1) + 4u); if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190BFCu | kUnwind; return true; } continue; } }
            c.r[a0].d[0] = 0ull + 0ull;
            li(c, v0, reg(c, a0) << 2);
            c.budget -= 2;
        }
        break;
    }
    li(c, a2, ld32((reg(c, s5) + 184u)));
    li(c, v0, reg(c, v0) + reg(c, s5));
    li(c, v0, ld32((reg(c, v0) + 88u)));
    c.budget -= 5;
    { const bool t = c.r[a2].sd[0] < 0; li(c, a0, ld32((reg(c, v0) + 184u)));
        if (t) {
            li(c, a1, ld32((reg(c, s5) + 68u)));
            c.r[v0].d[0] = ld16((reg(c, a1) + 1424u));
            c.budget -= 4;
            li(c, a2, reg(c, a2) + reg(c, v0));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00190C54u | kUnwind; return true; }
        } else {
            li(c, a1, ld32((reg(c, s5) + 68u)));
            c.r[v1].d[0] = ld16((reg(c, a1) + 1424u));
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
    li(c, a2, ld32((reg(c, s5) + 60u)));
    li(c, a1, reg(c, v0) + reg(c, a1));
    li(c, v1, reg(c, v1) + 23952u);
    c.r[a3].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a1) + 1428u)));
    li(c, v0, ld32((reg(c, s5) + 68u)));
    li(c, a1, reg(c, a2) << 2);
    li(c, a2, reg(c, a1) + reg(c, a2));
    li(c, a1, reg(c, a2) << 2);
    li(c, a1, reg(c, a2) + reg(c, a1));
    li(c, a1, reg(c, a1) + reg(c, a3));
    li(c, a1, reg(c, a1) << 1);
    li(c, v1, reg(c, v1) + reg(c, a1));
    c.r[v1].d[0] = ld16((reg(c, v1)));
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v1) + reg(c, v0));
    c.budget -= 20;
    li(c, a1, ld32((reg(c, v0) + 404u))); CALL(0x0014CC40u, 0x00190CA4u);
    li(c, v0, 0u + 1u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st8((reg(c, s5) + 180u), static_cast<std::uint8_t>(reg(c, v0)));  if (t) { goto L_00190ED0; } }
L_00190CB4:;
    c.r[v0].d[0] = c.r[v0].d[0] | 63963ull;
    c.f[2] = reg(c, v0);
    c.budget -= 2;
L_00190CBC:;
    c.f[1] = ld32((reg(c, s5) + 176u));
    c.r[v0].sd[0] = sx(0x3E800000u);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s5) + 176u), c.f[1]);
        if (t) {
            st32((reg(c, s5) + 176u), c.f[0]);
            c.r[a0].d[0] = 0ull + 0ull;
            c.r[v1].d[0] = c.r[s5].d[0] + 0ull;
            c.budget -= 3;
            { bool again;
            do {
                li(c, v0, ld32((reg(c, v1) + 148u)));
                li(c, v0, reg(c, v0) + 1u);
                c.r[at].d[0] = c.r[v0].sd[0] < 5ll ? 1ull : 0ull;
                c.budget -= 5;
                { const bool t = c.r[at].d[0] == 0ull; st32((reg(c, v1) + 148u), reg(c, v0));
                    if (t) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; st32((reg(c, v1) + 148u), 0u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190F20u | kUnwind; return true; } goto L_00190F20; } }
                    }
                }
L_00190F20:;
                li(c, a0, reg(c, a0) + 1u);
                c.r[v0].d[0] = c.r[a0].sd[0] < 5ll ? 1ull : 0ull;
                c.budget -= 4;
                again = c.r[v0].d[0] != 0ull; li(c, v1, reg(c, v1) + 4u);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190F0Cu | kUnwind; return true; } }
            } while (again); }
            li(c, v0, 0u + 40u);
            c.budget -= 3;
            { const bool t = 0ull == 0ull; st32((reg(c, s5) + 188u), reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190238u | kUnwind; return true; } goto L_00190238; } }
        }
    }
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 2;
    { bool again;
    do {
        c.r[v0].sd[0] = sx(0x3E800000u);
        c.f[3] = reg(c, v0);
        c.f[4] = ld32((reg(c, s0) + 148u));
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[2] = reg(c, v0);
        c.f[1] = 0u;
        c.f[0] = ld32((reg(c, s5) + 176u));
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
        c.f[2] = fp::cvt_s_w(c.f[4]);
        c.f[2] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[2]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 14;
        { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s0) + 128u), c.f[0]);
            if (!t) {
                li(c, a0, ld32((reg(c, s5) + 64u)));
                c.budget -= 3;
                if (c.r[a0].sd[0] < 0) {
                    li(c, a3, ld32((reg(c, s5) + 68u)));
                    c.r[v0].d[0] = ld16((reg(c, a3) + 1424u));
                    c.budget -= 4;
                    { const bool t = 0ull == 0ull; li(c, a0, reg(c, a0) + reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190D40u | kUnwind; return true; } goto L_00190D40; } }
                }
                li(c, a3, ld32((reg(c, s5) + 68u)));
                c.r[v1].d[0] = ld16((reg(c, a3) + 1424u));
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
                li(c, a1, ld32((reg(c, s5) + 60u)));
                li(c, a0, reg(c, a3) + reg(c, v0));
                li(c, v1, reg(c, v1) + 23952u);
                c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a0) + 1428u)));
                li(c, v0, ld32((reg(c, s0) + 88u)));
                li(c, a0, reg(c, a1) << 2);
                li(c, a1, reg(c, a0) + reg(c, a1));
                li(c, a0, reg(c, a1) << 2);
                li(c, a0, reg(c, a1) + reg(c, a0));
                li(c, a0, reg(c, a0) + reg(c, a2));
                li(c, a0, reg(c, a0) << 1);
                li(c, v1, reg(c, v1) + reg(c, a0));
                c.r[v1].d[0] = ld16((reg(c, v1)));
                li(c, v1, reg(c, v1) << 2);
                li(c, v1, reg(c, a3) + reg(c, v1));
                li(c, v1, ld32((reg(c, v1) + 796u)));
                st32((reg(c, v0) + 184u), reg(c, v1));
                li(c, v0, ld32((reg(c, s0) + 88u)));
                li(c, a1, ld32((reg(c, s5) + 64u)));
                c.budget -= 24;
                { const bool t = c.r[a1].sd[0] < 0; li(c, a0, ld32((reg(c, v0) + 184u)));
                    if (t) {
                        li(c, a3, ld32((reg(c, s5) + 68u)));
                        c.r[v0].d[0] = ld16((reg(c, a3) + 1424u));
                        c.budget -= 4;
                        li(c, a1, reg(c, a1) + reg(c, v0));
                        if (c.budget < 0 && preempt(c)) { c.pc = 0x00190DB8u | kUnwind; return true; }
                    } else {
                        li(c, a3, ld32((reg(c, s5) + 68u)));
                        c.r[v1].d[0] = ld16((reg(c, a3) + 1424u));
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
                li(c, a1, ld32((reg(c, s5) + 60u)));
                li(c, v1, reg(c, a3) + reg(c, v1));
                c.r[v0].sd[0] = sx(0x00460000u);
                c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v1) + 1428u)));
                li(c, v0, reg(c, v0) + 23952u);
                li(c, v1, reg(c, a1) << 2);
                li(c, a1, reg(c, v1) + reg(c, a1));
                li(c, v1, reg(c, a1) << 2);
                li(c, v1, reg(c, a1) + reg(c, v1));
                li(c, v1, reg(c, v1) + reg(c, a2));
                li(c, v1, reg(c, v1) << 1);
                li(c, v0, reg(c, v0) + reg(c, v1));
                c.r[v0].d[0] = ld16((reg(c, v0)));
                li(c, v0, reg(c, v0) << 2);
                li(c, v0, reg(c, a3) + reg(c, v0));
                li(c, a1, ld32((reg(c, v0) + 12u)));
                c.r[v0].d[0] = ld16((reg(c, a1) + 30u));
                c.budget -= 21;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[v1].d[0] = ld16((reg(c, a1) + 28u));
                    li(c, v0, ld32((reg(c, a1) + 24u)));
                    li(c, v1, reg(c, v1) + 8u);
                    li(c, v1, reg(c, a1) + reg(c, v1));
                    li(c, v1, reg(c, v1) + 8u);
                    c.budget -= 7;
                    li(c, a1, reg(c, v0) + reg(c, v1));
                } else {
                    c.r[a1].d[0] = 0ull + 0ull;
                    c.budget -= 1;
                }
                c.budget -= 2;
                CALL(0x0014CC40u, 0x00190E34u);
                c.r[v0].d[0] = ld16((reg(c, s5) + 64u));
                li(c, a0, ld32((reg(c, s5) + 68u)));
                li(c, v0, reg(c, v0) << 1);
                li(c, v0, reg(c, a0) + reg(c, v0));
                c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v0) + 1428u)));
                c.r[at].d[0] = c.r[v0].sd[0] < 24ll ? 1ull : 0ull;
                c.budget -= 8;
                if (c.r[at].d[0] == 0ull) {
                    c.budget -= 2;
                    c.r[a0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x00190E8Cu | kUnwind; return true; }
                } else {
                    li(c, v1, reg(c, v0) << 2);
                    c.r[v0].sd[0] = sx(0x00460000u);
                    li(c, v0, reg(c, v0) + 23104u);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, v1, ld32((reg(c, v0))));
                    c.budget -= 7;
                    if (c.r[v1].d[0] == 0ull) {
                        c.budget -= 2;
                        c.r[a0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                        if (c.budget < 0 && preempt(c)) { c.pc = 0x00190E8Cu | kUnwind; return true; }
                    } else {
                        li(c, v0, ld32((reg(c, a0) + 1380u)));
                        c.r[v0].d[0] = c.r[v0].d[0] & c.r[v1].d[0];
                        c.budget -= 4;
                        if (c.r[v0].d[0] != 0ull) {
                            c.budget -= 2;
                            c.r[a0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                        } else {
                            c.r[a0].d[0] = 0ull + 0ull;
                            c.budget -= 1;
                        }
                    }
                }
                li(c, v1, reg(c, s5) + reg(c, s1));
                c.r[v0].sd[0] = sx(0x3FA00000u);
                st8((reg(c, v1) + 168u), static_cast<std::uint8_t>(reg(c, a0)));
                c.f[0] = reg(c, v0);
                c.f[1] = ld32((reg(c, s0) + 128u));
                c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                st32((reg(c, s0) + 128u), c.f[0]);
                c.budget -= 7;
            }
        }
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 5ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190CE4u | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190238u | kUnwind; return true; } goto L_00190238; } }
L_00190ED0:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.r[v1].sd[0] = sx(0x3E800000u);
    c.f[2] = ld32((reg(c, v0) + 5904u));
    c.f[1] = ld32((reg(c, s5) + 316u));
    c.f[0] = reg(c, v1);
    c.f[2] = fp::ee::mul(c.fcr31, c.f[1], c.f[2]);
    fpu_compare(c, fp::key(c.f[2]) <= fp::key(c.f[0]));
    c.budget -= 10;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190CBCu | kUnwind; return true; } goto L_00190CBC; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].sd[0] = sx(0x3E7E0000u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190CB4u | kUnwind; return true; } goto L_00190CB4; } }
L_00191194:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s2) + 12u))); CALL(0x0013EE30u, 0x0019119Cu);
    li(c, v1, 0u + 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 44u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001911B8u);
    }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s1) + 12u))); CALL(0x0013EE30u, 0x001911C0u);
    li(c, v1, 0u + 1u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != c.r[v1].d[0];  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001905E8u | kUnwind; return true; } goto L_001905E8; } }
    li(c, t9, ld32((reg(c, s1) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 44u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x001911DCu);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001905E8u | kUnwind; return true; } goto L_001905E8; } }
L_00191278:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[s2].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001907D0u | kUnwind; return true; } goto L_001907D0; } }
L_00191280:;
    li(c, s0, reg(c, s0) + 1u);
    c.r[v1].d[0] = c.r[s0].sd[0] < 10ll ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001907E0u | kUnwind; return true; } goto L_001907E0; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0019080Cu | kUnwind; return true; } goto L_0019080C; } }
L_00191298:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[s2].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00190878u | kUnwind; return true; } goto L_00190878; } }
}

// FUN_00191B50: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14C5C0, 14C5F0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00191B50(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 352u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0] + 0ull;
    st32((sp0 + 12u), c.f[23]);
    c.r[s0].d[0] = c.r[a3].d[0] + 0ull;
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    li(c, a0, ld32((reg(c, a0) + 184u)));
    c.r[v0].d[0] = ld16((reg(c, a0) + 52u));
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
    c.r[v0].d[0] = ld16((reg(c, a0) + 54u));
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
    c.f[1] = ld32((reg(c, v0) - 432u));
    li(c, a3, reg(c, a1) + 320u);
    c.f[4] = ld32((reg(c, v1) - 416u));
    c.r[a1].sd[0] = sx(0x3D750000u);
    c.r[a2].d[0] = c.r[a1].d[0] | 49807ull;
    c.f[6] = ld32((reg(c, a0) - 396u));
    c.r[a1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 296u), c.f[22]);
    st32((sp0 + 300u), c.f[21]);
    c.r[v0].sd[0] = sx(0x003E0000u);
    c.f[5] = ld32((reg(c, v0) - 428u));
    c.r[v1].sd[0] = sx(0x3EAA0000u);
    st32((sp0 + 320u), c.f[1]);
    st32((sp0 + 336u), c.f[4]);
    st32((sp0 + 312u), c.f[22]);
    st32((sp0 + 316u), c.f[21]);
    st32((sp0 + 292u), c.f[6]);
    c.r[v0].sd[0] = sx(0x003E0000u);
    c.f[0] = ld32((reg(c, v0) - 412u));
    st32((sp0 + 324u), c.f[5]);
    c.r[v0].d[0] = c.r[v1].d[0] | 42572ull;
    c.f[3] = reg(c, v0);
    c.r[v1].sd[0] = sx(0x003E0000u);
    c.f[5] = ld32((reg(c, v1) - 384u));
    c.r[v0].sd[0] = sx(0x003E0000u);
    c.f[1] = ld32((reg(c, v0) - 400u));
    c.f[2] = fp::ee::mul(c.fcr31, c.f[3], c.f[22]);
    st32((sp0 + 288u), c.f[1]);
    c.r[v0].sd[0] = sx(0x003E0000u);
    c.f[1] = fp::ee::mul(c.fcr31, c.f[3], c.f[21]);
    c.f[4] = ld32((reg(c, v0) - 380u));
    st32((sp0 + 340u), c.f[0]);
    st32((sp0 + 328u), c.f[2]);
    st32((sp0 + 344u), c.f[2]);
    c.f[2] = 0u;
    st32((sp0 + 332u), c.f[1]);
    st32((sp0 + 348u), c.f[1]);
    c.f[3] = reg(c, a2);
    c.f[0] = c.f[23];
    c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[23]);
    c.f[1] = reg(c, a1);
    c.f[23] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[13]);
    fpu_compare(c, fp::key(c.f[23]) <= fp::key(c.f[1]));
    st32((sp0 + 304u), c.f[5]);
    c.budget -= 52;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((sp0 + 308u), c.f[4]);
        if (!t) {
            c.f[1] = fp::ee::sub(c.fcr31, c.f[23], c.f[1]);
            c.r[v0].sd[0] = sx(0x40400000u);
            c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[23]);
            c.f[2] = reg(c, v0);
            c.budget -= 6;
            c.f[20] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[1]);
        } else {
            c.f[20] = c.f[23];
            c.budget -= 1;
        }
    }
    c.r[v0].sd[0] = sx(0x40000000u);
    c.f[9] = reg(c, v0);
    c.f[4] = ld32((reg(c, a3) + 4u));
    c.r[v0].sd[0] = sx(0x3EE60000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 26214ull;
    c.r[v0].sd[0] = sx(0x3F4C0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    c.f[1] = reg(c, v0);
    c.f[3] = ld32((reg(c, t0) + 4u));
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
    c.f[7] = ld32((reg(c, a3) + 8u));
    c.f[5] = ld32((reg(c, t0) + 8u));
    c.f[8] = 0u;
    c.f[1] = fp::ee::sub(c.fcr31, c.f[3], c.f[4]);
    c.facc = fp::ee::add(c.fcr31, c.f[8], c.f[4]);
    c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[20], c.f[1]);
    c.f[1] = fp::ee::msub(c.fcr31, c.facc, c.f[9], c.f[13]);
    c.f[5] = fp::ee::sub(c.fcr31, c.f[5], c.f[7]);
    c.facc = fp::ee::add(c.fcr31, c.f[8], c.f[7]);
    c.f[5] = fp::ee::madd(c.fcr31, c.facc, c.f[20], c.f[5]);
    c.f[5] = fp::ee::div(c.fcr31, c.f[5], c.f[9]);
    c.f[6] = ld32((reg(c, a3) + 12u));
    c.f[4] = ld32((reg(c, t0) + 12u));
    st32((reg(c, s2) + 36u), c.f[1]);
    c.f[3] = ld32((reg(c, a3)));
    c.f[1] = ld32((reg(c, t0)));
    c.f[2] = reg(c, v1);
    c.facc = fp::ee::add(c.fcr31, c.f[8], c.f[6]);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[4], c.f[6]);
    c.f[6] = fp::ee::madd(c.fcr31, c.facc, c.f[20], c.f[4]);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[3]);
    c.facc = fp::ee::add(c.fcr31, c.f[8], c.f[3]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[23], c.f[1]);
    st32((reg(c, s2) + 32u), c.f[1]);
    c.f[3] = c.f[6] ^ fp::kSign;
    li(c, v0, ld32((reg(c, s2) + 160u)));
    c.f[4] = c.f[5] ^ fp::kSign;
    c.facc = fp::ee::add(c.fcr31, c.f[8], c.f[3]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[6]);
    st32((reg(c, v0)), c.f[4]);
    li(c, v0, ld32((reg(c, s2) + 160u)));
    st32((reg(c, v0) + 4u), c.f[3]);
    li(c, v0, ld32((reg(c, s2) + 160u)));
    st32((reg(c, v0) + 8u), c.f[4]);
    li(c, v0, ld32((reg(c, s2) + 160u)));
    st32((reg(c, v0) + 12u), c.f[1]);
    li(c, v0, ld32((reg(c, s2) + 160u)));
    st32((reg(c, v0) + 16u), c.f[5]);
    li(c, v0, ld32((reg(c, s2) + 160u)));
    st32((reg(c, v0) + 20u), c.f[3]);
    li(c, v0, ld32((reg(c, s2) + 160u)));
    st32((reg(c, v0) + 24u), c.f[5]);
    li(c, v0, ld32((reg(c, s2) + 160u)));
    st32((reg(c, v0) + 28u), c.f[1]);
    li(c, v0, ld32((reg(c, s1) + 160u)));
    st32((reg(c, v0)), c.f[4]);
    li(c, v0, ld32((reg(c, s1) + 160u)));
    st32((reg(c, v0) + 4u), c.f[1]);
    li(c, v0, ld32((reg(c, s1) + 160u)));
    st32((reg(c, v0) + 8u), c.f[4]);
    li(c, v0, ld32((reg(c, s1) + 160u)));
    st32((reg(c, v0) + 12u), 0u);
    li(c, v0, ld32((reg(c, s1) + 160u)));
    st32((reg(c, v0) + 16u), c.f[5]);
    li(c, v0, ld32((reg(c, s1) + 160u)));
    st32((reg(c, v0) + 20u), c.f[1]);
    li(c, v0, ld32((reg(c, s1) + 160u)));
    st32((reg(c, v0) + 24u), c.f[5]);
    li(c, v0, ld32((reg(c, s1) + 160u)));
    c.budget -= 71;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, v0) + 28u), 0u);
        if (!t) {
            c.r[v0].sd[0] = sx(0x00460000u);
            c.r[v1].sd[0] = sx(0x40A00000u);
            c.f[1] = ld32((reg(c, v0) + 21940u));
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.f[2] = reg(c, v1);
            c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
            c.budget -= 9;
            c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]); CALL(0x0014C5F0u, 0x00191E18u);
            c.budget -= 2;
            c.r[v0].sd[0] = sx(0x3F800000u);
        } else {
            c.r[v0].sd[0] = sx(0x00460000u);
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.f[1] = ld32((reg(c, v0) + 21940u));
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]); CALL(0x0014C5F0u, 0x00191E34u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.budget -= 1;
        }
    }
    st32((sp0 + 208u), 0u);
    st32((sp0 + 220u), reg(c, v0));
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    st32((sp0 + 212u), 0u);
    li(c, a1, sp0 + 208u);
    st32((sp0 + 216u), 0u);
    ld128((reg(c, s2) + 32u) & ~15u, c.r[v0]);
    c.budget -= 9;
    st128((sp0 + 208u) & ~15u, c.r[v0]); CALL(0x0014C5C0u, 0x00191E5Cu);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[6] = reg(c, v1);
    fpu_compare(c, fp::key(c.f[6]) == fp::key(c.f[20]));
    c.budget -= 6;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.f[20] = c.f[6];
        c.budget -= 3;
        c.f[5] = c.f[6];
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00191EC4u | kUnwind; return true; }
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
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00191EC0u | kUnwind; return true; }
        } else {
            c.r[v1].sd[0] = sx(0x3E4C0000u);
            c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
            c.f[0] = reg(c, v1);
            fpu_compare(c, fp::key(c.f[20]) < fp::key(c.f[0]));
            c.budget -= 7;
            if (!(!(c.fcr31 & kFpuCondition))) {
                c.r[v1].sd[0] = sx(0x40A00000u);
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
        c.r[v1].sd[0] = sx(0x3F800000u);
        c.f[4] = reg(c, v1);
        c.budget -= 5;
        c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[5]);
    } else {
        c.f[4] = c.f[20];
        c.budget -= 1;
    }
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[3] = reg(c, v1);
    st32((sp0 + 272u), c.f[5]);
    c.r[v1].sd[0] = sx(0x3EE60000u);
    c.r[v1].d[0] = c.r[v1].d[0] | 26214ull;
    c.f[1] = reg(c, v1);
    st32((sp0 + 276u), c.f[5]);
    st32((sp0 + 280u), c.f[5]);
    li(c, v1, ld32((reg(c, s2) + 164u)));
    st32((sp0 + 284u), c.f[6]);
    ld128((sp0 + 272u) & ~15u, c.r[a3]);
    c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[21]);
    st32((sp0 + 256u), c.f[20]);
    st128((reg(c, v1)) & ~15u, c.r[a3]);
    st32((sp0 + 260u), c.f[20]);
    li(c, v1, ld32((reg(c, s2) + 164u)));
    st32((sp0 + 264u), c.f[20]);
    st32((sp0 + 268u), c.f[6]);
    ld128((sp0 + 256u) & ~15u, c.r[a2]);
    st32((sp0 + 240u), c.f[5]);
    st32((sp0 + 244u), c.f[5]);
    st32((sp0 + 248u), c.f[5]);
    st32((sp0 + 252u), c.f[6]);
    st128((reg(c, v1) + 32u) & ~15u, c.r[a3]);
    st32((sp0 + 236u), c.f[6]);
    li(c, v1, ld32((reg(c, s2) + 164u)));
    st32((sp0 + 224u), c.f[4]);
    ld128((sp0 + 240u) & ~15u, c.r[a1]);
    st32((sp0 + 228u), c.f[4]);
    st32((sp0 + 232u), c.f[4]);
    ld128((sp0 + 224u) & ~15u, c.r[a0]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[22], c.f[3]);
    st128((reg(c, v1) + 16u) & ~15u, c.r[a2]);
    li(c, v1, ld32((reg(c, s2) + 164u)));
    c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[3]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[21], c.f[3]);
    st128((reg(c, v1) + 48u) & ~15u, c.r[a2]);
    li(c, v1, ld32((reg(c, s1) + 164u)));
    st128((reg(c, v1)) & ~15u, c.r[a1]);
    li(c, v1, ld32((reg(c, s1) + 164u)));
    st128((reg(c, v1) + 32u) & ~15u, c.r[a1]);
    li(c, v1, ld32((reg(c, s1) + 164u)));
    st128((reg(c, v1) + 16u) & ~15u, c.r[a0]);
    li(c, v1, ld32((reg(c, s1) + 164u)));
    st128((reg(c, v1) + 48u) & ~15u, c.r[a0]);
    li(c, v1, ld32((reg(c, s2) + 188u)));
    st32((reg(c, v1)), 0u);
    li(c, v1, ld32((reg(c, s2) + 188u)));
    st32((reg(c, v1) + 4u), 0u);
    li(c, v1, ld32((reg(c, s2) + 188u)));
    st32((reg(c, v1) + 24u), c.f[2]);
    li(c, v1, ld32((reg(c, s2) + 188u)));
    st32((reg(c, v1) + 28u), c.f[1]);
    li(c, a0, ld32((reg(c, s2) + 188u)));
    li(c, v1, ld32((reg(c, s2) + 188u)));
    c.f[1] = ld32((reg(c, a0)));
    st32((reg(c, v1) + 8u), c.f[1]);
    li(c, a0, ld32((reg(c, s2) + 188u)));
    li(c, v1, ld32((reg(c, s2) + 188u)));
    c.f[1] = ld32((reg(c, a0) + 28u));
    st32((reg(c, v1) + 12u), c.f[1]);
    li(c, a0, ld32((reg(c, s2) + 188u)));
    li(c, v1, ld32((reg(c, s2) + 188u)));
    c.f[1] = ld32((reg(c, a0) + 24u));
    st32((reg(c, v1) + 16u), c.f[1]);
    li(c, a0, ld32((reg(c, s2) + 188u)));
    li(c, v1, ld32((reg(c, s2) + 188u)));
    c.f[1] = ld32((reg(c, a0) + 4u));
    st32((reg(c, v1) + 20u), c.f[1]);
    li(c, v1, ld32((reg(c, s2) + 184u)));
    st32((reg(c, s1) + 184u), reg(c, v1));
    li(c, v1, ld32((reg(c, s1) + 188u)));
    st32((reg(c, v1)), 0u);
    li(c, a0, ld32((reg(c, s2) + 188u)));
    li(c, v1, ld32((reg(c, s1) + 188u)));
    c.f[1] = ld32((reg(c, a0) + 28u));
    st32((reg(c, v1) + 4u), c.f[1]);
    li(c, v1, ld32((reg(c, s1) + 188u)));
    st32((reg(c, v1) + 24u), c.f[2]);
    li(c, v1, ld32((reg(c, s1) + 188u)));
    st32((reg(c, v1) + 28u), c.f[0]);
    li(c, a0, ld32((reg(c, s1) + 188u)));
    li(c, v1, ld32((reg(c, s1) + 188u)));
    c.f[0] = ld32((reg(c, a0)));
    st32((reg(c, v1) + 8u), c.f[0]);
    li(c, a0, ld32((reg(c, s1) + 188u)));
    li(c, v1, ld32((reg(c, s1) + 188u)));
    c.f[0] = ld32((reg(c, a0) + 28u));
    st32((reg(c, v1) + 12u), c.f[0]);
    li(c, a0, ld32((reg(c, s1) + 188u)));
    li(c, v1, ld32((reg(c, s1) + 188u)));
    c.f[0] = ld32((reg(c, a0) + 24u));
    st32((reg(c, v1) + 16u), c.f[0]);
    li(c, a0, ld32((reg(c, s1) + 188u)));
    li(c, v1, ld32((reg(c, s1) + 188u)));
    c.f[0] = ld32((reg(c, a0) + 4u));
    c.budget -= 98;
    st32((reg(c, v1) + 20u), c.f[0]);
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.f[20] = ld32((sp0));
    c.budget -= 10;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 352u);  c.pc = to; return true; }
L_00192084:;
    c.f[0] = fp::ee::sub(c.fcr31, c.f[23], c.f[6]);
    c.r[v1].sd[0] = sx(0x40800000u);
    c.f[1] = reg(c, v1);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[6]));
    c.budget -= 8;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = c.f[6];
        c.budget -= 1;
    }
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[20] = reg(c, v1);
    c.f[6] = fp::ee::sub(c.fcr31, c.f[20], c.f[0]);
    c.budget -= 6;
    { const bool t = 0ull == 0ull; c.f[5] = c.f[20];  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00191EC4u | kUnwind; return true; } goto L_00191EC4; } }
}

// FUN_001948A0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 135C90, 1363C0, 136940, 13B120, 13B180, 13B1E0, 13EE30, 13EF40, 148BC0, 14AD90, 14C240, 14C5F0, 14CC60, 14CD50, 14D5C0, 151450, 1588C0, 158B80, 1597F0, 15A280, 15A900, 15F010, 188AC0, 188E40, 189070, 194720, 194870, 194880, 194890, 1968C0, 1968E0, 1968F0, 196930, 196C10, 196D20, 196E80, 197080, 1974C0, 197CE0, 197EC0, 198470, 198B20, 19D000, 1CC8C0, 223580, 2238E0, 25D790, 319160, 31A180, 31A290, 31C550, 321AA0, 321C40, 321E50, 323B10, 327F40, 329B50, 329C10, 3AE660, 3AE680, 3AE690, 3AE6D0, 3AE8C0; 35 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_001948A0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 768u); sp0 = reg(c, sp);
    st64((sp0 + 96u), c.r[ra].d[0]);
    st128((sp0 + 80u) & ~15u, c.r[s3]);
    st128((sp0 + 64u) & ~15u, c.r[s2]);
    st128((sp0 + 48u) & ~15u, c.r[s1]);
    st128((sp0 + 32u) & ~15u, c.r[s0]);
    st32((sp0 + 20u), c.f[25]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 16u), c.f[24]);
    st32((sp0 + 12u), c.f[23]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    c.budget -= 14;
    st32((sp0), c.f[20]); CALL(0x00135C90u, 0x001948D8u);
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(0x0013B1E0u, 0x001948E4u);
    c.budget -= 2;
    c.r[s2].d[0] = c.r[v0].d[0] & 65535ull; CALL(0x00135C90u, 0x001948ECu);
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(0x0013B120u, 0x001948F8u);
    c.budget -= 2;
    CALL(0x00135C90u, 0x00194900u);
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(0x0013B180u, 0x0019490Cu);
    c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 29092u)));
    c.budget -= 4;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v1].sd[0] = sx(0x00460000u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32((reg(c, v1) + 23744u), 0u);
        c.r[a0].sd[0] = sx(0x3F800000u);
        st32((reg(c, v0) + 23748u), 0u);
        c.r[v1].sd[0] = sx(0x437A0000u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32((reg(c, v0) + 23752u), reg(c, v1));
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v1, 0u + 1u);
        st32((reg(c, v0) + 23756u), reg(c, a0));
        c.budget -= 13;
        st8((reg(c, gp) - 29092u), static_cast<std::uint8_t>(reg(c, v1)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0019491Cu | kUnwind; return true; }
    }
    c.r[v0].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 29088u)));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].sd[0] = sx(0x3DCC0000u);
        c.r[a1].sd[0] = sx(0x00460000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
        li(c, a0, sp0 + 672u);
        c.f[12] = reg(c, v0);
        c.budget -= 7;
        li(c, a1, reg(c, a1) + 23744u); CALL(0x00323B10u, 0x001962BCu);
        ld128((sp0 + 672u) & ~15u, c.r[a0]);
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v1, 0u + 1u);
        st8((reg(c, gp) - 29088u), static_cast<std::uint8_t>(reg(c, v1)));
        c.budget -= 6;
        st128((reg(c, v0) + 23760u) & ~15u, c.r[a0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00194928u | kUnwind; return true; }
    }
    c.r[v0].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 29084u)));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v1].sd[0] = sx(0x00460000u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32((reg(c, v1) + 23776u), 0u);
        c.r[a0].sd[0] = sx(0x3F800000u);
        st32((reg(c, v0) + 23780u), 0u);
        c.r[v1].sd[0] = sx(0x44FA0000u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32((reg(c, v0) + 23784u), reg(c, v1));
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v1, 0u + 1u);
        st32((reg(c, v0) + 23788u), reg(c, a0));
        c.budget -= 13;
        st8((reg(c, gp) - 29084u), static_cast<std::uint8_t>(reg(c, v1)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00194934u | kUnwind; return true; }
    }
    c.r[v0].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 29080u)));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].sd[0] = sx(0x00460000u);
        c.r[v1].sd[0] = sx(0x00460000u);
        st32((reg(c, v0) + 23792u), 0u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32((reg(c, v1) + 23796u), 0u);
        st32((reg(c, v0) + 23800u), 0u);
        c.r[v1].sd[0] = sx(0x3F800000u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32((reg(c, v0) + 23804u), reg(c, v1));
        li(c, v0, 0u + 1u);
        c.budget -= 12;
        st8((reg(c, gp) - 29080u), static_cast<std::uint8_t>(reg(c, v0)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00194940u | kUnwind; return true; }
    }
    c.r[v0].sd[0] = sx(0x00510000u);
    c.r[v1].d[0] = ld16((reg(c, s0)));
    c.f[20] = ld32((reg(c, v0) + 5904u));
    li(c, v0, 0u + 1001u);
    c.budget -= 6;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_001960A4; } }
    li(c, v0, 0u + 1000u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00195EFC; } }
    li(c, v0, 0u + 101u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00195E48; } }
    li(c, v0, 0u + 100u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00195C88; } }
    li(c, v0, 0u + 41u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00195BC4; } }
    li(c, v0, 0u + 40u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00195B60; } }
    li(c, v0, 0u + 30u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00195890; } }
    li(c, v0, 0u + 20u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00195670; } }
    li(c, v0, 0u + 10u);
    c.budget -= 3;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 0u + 5u);
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            li(c, v0, 0u + 1u);
            c.budget -= 3;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                c.budget -= 2;
                if (c.r[v1].d[0] != 0ull) {
                    c.budget -= 2;
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                    c.budget -= 2;
                    CALL(0x00196930u, 0x00196264u);
                    c.budget -= 2;
                    c.r[ra].d[0] = ld64((sp0 + 96u));
                    ld128((sp0 + 80u) & ~15u, c.r[s3]);
                    c.f[25] = ld32((sp0 + 20u));
                    ld128((sp0 + 64u) & ~15u, c.r[s2]);
                    c.f[24] = ld32((sp0 + 16u));
                    ld128((sp0 + 48u) & ~15u, c.r[s1]);
                    c.f[23] = ld32((sp0 + 12u));
                    ld128((sp0 + 32u) & ~15u, c.r[s0]);
                    c.f[22] = ld32((sp0 + 8u));
                    c.f[21] = ld32((sp0 + 4u));
                    c.f[20] = ld32((sp0));
                    c.budget -= 13;
                    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 768u);  c.pc = to; return true; }
                }
                c.budget -= 2;
                li(c, a0, 0u + 64u); CALL(0x00100590u, 0x001949E8u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
                    if (!t) {
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0014D5C0u, 0x001949F8u);
                    }
                }
                st32((reg(c, s0) + 108u), reg(c, s1));
                li(c, a3, 0u - 1u);
                li(c, v0, ld32((reg(c, s0) + 140u)));
                li(c, a0, ld32((reg(c, s0) + 108u)));
                li(c, a1, ld32((reg(c, v0) + 1252u)));
                li(c, a2, ld32((reg(c, v0) + 1264u)));
                c.budget -= 8;
                c.r[t0].d[0] = 0ull + 0ull; CALL(0x0014CD50u, 0x00194A18u);
                c.budget -= 2;
                li(c, a0, 0u + 384u); CALL(0x00100590u, 0x00194A20u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
                    if (!t) {
                        c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                        c.budget -= 3;
                        li(c, a1, 0u + 1u); CALL(0x0014C240u, 0x00194A34u);
                    }
                }
                st32((reg(c, s0) + 112u), reg(c, s1));
                li(c, a0, ld32((reg(c, s0) + 112u)));
                li(c, t9, ld32((reg(c, a0) + 8u)));
                li(c, t9, ld32((reg(c, t9) + 20u)));
                c.budget -= 6;
                VCALL(0x00194A4Cu);
                c.r[v0].sd[0] = sx(0x00460000u);
                c.r[v1].sd[0] = sx(0x00460000u);
                c.f[2] = ld32((reg(c, v0) + 23808u));
                li(c, a1, ld32((reg(c, s0) + 108u)));
                li(c, a0, ld32((reg(c, s0) + 112u)));
                c.f[1] = ld32((reg(c, v1) + 23812u));
                c.r[v0].sd[0] = sx(0x00460000u);
                c.f[20] = ld32((reg(c, v0) + 21964u));
                st32((reg(c, a0) + 160u), reg(c, a1));
                c.r[v1].sd[0] = sx(0x41200000u);
                c.f[0] = reg(c, v1);
                li(c, v0, ld32((reg(c, s0) + 112u)));
                st32((reg(c, v0) + 32u), c.f[2]);
                li(c, v0, ld32((reg(c, s0) + 112u)));
                st32((reg(c, v0) + 36u), c.f[1]);
                li(c, a0, ld32((reg(c, s0) + 112u)));
                c.budget -= 18;
                c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[20]); CALL(0x0014C5F0u, 0x00194A94u);
                li(c, v0, ld32((reg(c, s0) + 108u)));
                c.r[v0].d[0] = ld16((reg(c, v0) + 52u));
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
                li(c, v0, ld32((reg(c, s0) + 112u)));
                st32((reg(c, v0) + 164u), c.f[0]);
                li(c, v0, ld32((reg(c, s0) + 108u)));
                c.r[v0].d[0] = ld16((reg(c, v0) + 54u));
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
                li(c, v0, ld32((reg(c, s0) + 112u)));
                c.f[12] = 0u;
                st32((reg(c, v0) + 168u), c.f[0]);
                li(c, v0, ld32((reg(c, s0) + 112u)));
                st32((reg(c, v0) + 172u), 0u);
                li(c, v0, ld32((reg(c, s0) + 112u)));
                st32((reg(c, v0) + 176u), 0u);
                li(c, v1, ld32((reg(c, s0) + 108u)));
                li(c, v0, ld32((reg(c, s0) + 112u)));
                c.r[v1].d[0] = ld16((reg(c, v1) + 52u));
                li(c, v1, reg(c, v1) - 1u);
                c.f[0] = reg(c, v1);
                c.f[0] = fp::cvt_s_w(c.f[0]);
                st32((reg(c, v0) + 180u), c.f[0]);
                li(c, v1, ld32((reg(c, s0) + 108u)));
                li(c, v0, ld32((reg(c, s0) + 112u)));
                c.r[v1].d[0] = ld16((reg(c, v1) + 54u));
                li(c, v1, reg(c, v1) - 1u);
                c.f[0] = reg(c, v1);
                c.f[0] = fp::cvt_s_w(c.f[0]);
                st32((reg(c, v0) + 184u), c.f[0]);
                li(c, v0, ld32((reg(c, s0) + 112u)));
                c.budget -= 26;
                li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x00194B74u);
                li(c, a0, ld32((reg(c, s0) + 112u)));
                li(c, t9, ld32((reg(c, a0) + 8u)));
                li(c, t9, ld32((reg(c, t9) + 36u)));
                c.budget -= 5;
                VCALL(0x00194B88u);
                li(c, a0, 0u + 1040u);
                c.budget -= 3;
                st32((reg(c, s0) + 144u), 0u); CALL(0x00100480u, 0x00194B94u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
                    if (!t) {
                        c.r[a1].sd[0] = sx(0x00150000u);
                        c.r[a2].sd[0] = sx(0x00150000u);
                        c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                        li(c, a1, reg(c, a1) - 10816u);
                        li(c, a2, reg(c, a2) - 10912u);
                        li(c, a3, 0u + 64u);
                        c.budget -= 8;
                        li(c, t0, 0u + 16u); CALL(0x001022A0u, 0x00194BBCu);
                        c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
                        c.budget -= 1;
                    }
                }
                st32((reg(c, s0) + 116u), reg(c, s1));
                c.r[s2].sd[0] = sx(0x00460000u);
                c.r[s3].d[0] = 0ull + 0ull;
                li(c, s2, reg(c, s2) + 23296u);
                c.r[s1].d[0] = 0ull + 0ull;
                c.budget -= 5;
                { bool again;
                do {
                    li(c, v1, ld32((reg(c, s2))));
                    c.r[t0].d[0] = 0ull + 0ull;
                    li(c, a0, ld32((reg(c, s0) + 140u)));
                    li(c, v0, ld32((reg(c, s0) + 116u)));
                    li(c, v1, reg(c, v1) << 2);
                    li(c, v1, reg(c, a0) + reg(c, v1));
                    li(c, a2, ld32((reg(c, a0) + 1264u)));
                    li(c, a1, ld32((reg(c, v1) + 1192u)));
                    li(c, a0, reg(c, v0) + reg(c, s1));
                    c.budget -= 11;
                    c.r[a3].d[0] = c.r[a1].d[0] + 0ull; CALL(0x0014CD50u, 0x00194C00u);
                    li(c, s3, reg(c, s3) + 1u);
                    li(c, s2, reg(c, s2) + 4u);
                    c.r[v0].d[0] = c.r[s3].sd[0] < 16ll ? 1ull : 0ull;
                    c.budget -= 5;
                    again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 64u);
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00194BD4u | kUnwind; return true; } }
                } while (again); }
                c.r[v0].sd[0] = sx(0x00460000u);
                c.r[v1].sd[0] = sx(0x00460000u);
                c.f[24] = ld32((reg(c, v0) + 23828u));
                c.r[s3].d[0] = 0ull + 0ull;
                c.f[25] = ld32((reg(c, v1) + 23824u));
                c.r[s2].d[0] = c.r[s0].d[0] + 0ull;
                c.r[v0].sd[0] = sx(0x00460000u);
                c.f[0] = ld32((reg(c, v0) + 21964u));
                c.r[v1].sd[0] = sx(0x40A00000u);
                c.f[1] = reg(c, v1);
                c.r[v1].sd[0] = sx(0x00460000u);
                c.f[22] = ld32((reg(c, v1) + 23832u));
                c.r[v0].sd[0] = sx(0x00460000u);
                c.f[21] = ld32((reg(c, v0) + 23836u));
                c.f[23] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                c.budget -= 15;
                { bool again;
                do {
                    c.budget -= 2;
                    li(c, a0, 0u + 384u); CALL(0x00100590u, 0x00194C58u);
                    c.budget -= 2;
                    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
                        if (!t) {
                            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                            c.budget -= 3;
                            li(c, a1, 0u + 1u); CALL(0x0014C240u, 0x00194C6Cu);
                            c.budget -= 1;
                        }
                    }
                    st32((reg(c, s2) + 120u), reg(c, s1));
                    li(c, s1, ld32((reg(c, s2) + 120u)));
                    li(c, t9, ld32((reg(c, s1) + 8u)));
                    li(c, t9, ld32((reg(c, t9) + 20u)));
                    c.budget -= 6;
                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x00194C88u);
                    li(c, v1, ld32((reg(c, s0) + 148u)));
                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                    li(c, v0, ld32((reg(c, s0) + 116u)));
                    c.f[12] = c.f[23];
                    li(c, v1, reg(c, v1) << 6);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    st32((reg(c, s1) + 160u), reg(c, v0));
                    st32((reg(c, s1) + 32u), c.f[25]);
                    c.budget -= 10;
                    st32((reg(c, s1) + 36u), c.f[24]); CALL(0x0014C5F0u, 0x00194CB0u);
                    st32((reg(c, s1) + 164u), c.f[22]);
                    li(c, a0, reg(c, s1) + 192u);
                    st32((reg(c, s1) + 168u), c.f[21]);
                    st32((reg(c, s1) + 172u), 0u);
                    c.f[12] = 0u;
                    st32((reg(c, s1) + 176u), 0u);
                    st32((reg(c, s1) + 180u), c.f[22]);
                    c.budget -= 9;
                    st32((reg(c, s1) + 184u), c.f[21]); CALL(0x0015F010u, 0x00194CD4u);
                    li(c, t9, ld32((reg(c, s1) + 8u)));
                    li(c, t9, ld32((reg(c, t9) + 36u)));
                    c.budget -= 4;
                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x00194CE4u);
                    li(c, s3, reg(c, s3) + 1u);
                    st32((reg(c, s2) + 168u), 0u);
                    c.r[v0].d[0] = c.r[s3].sd[0] < 2ll ? 1ull : 0ull;
                    c.budget -= 5;
                    again = c.r[v0].d[0] != 0ull; li(c, s2, reg(c, s2) + 4u);
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00194C50u | kUnwind; return true; } }
                } while (again); }
                c.budget -= 2;
                li(c, a0, 0u + 64u); CALL(0x00100590u, 0x00194D00u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
                    if (t) {
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0014D5C0u, 0x00196340u);
                        c.budget -= 2;
                        st32((reg(c, s0) + 128u), reg(c, s1));
                        if (c.budget < 0 && preempt(c)) { c.pc = 0x00194D0Cu | kUnwind; return true; }
                    } else {
                        st32((reg(c, s0) + 128u), reg(c, s1));
                        c.budget -= 1;
                    }
                }
                li(c, v0, ld32((reg(c, s0) + 140u)));
                li(c, v1, ld32((reg(c, s0) + 148u)));
                c.r[at].d[0] = c.r[v1].sd[0] < 16ll ? 1ull : 0ull;
                c.budget -= 5;
                { const bool t = c.r[at].d[0] == 0ull; li(c, a2, ld32((reg(c, v0) + 1264u)));
                    if (t) {
                        c.budget -= 2;
                        li(c, v1, reg(c, v1) - 16u);
                        if (c.budget < 0 && preempt(c)) { c.pc = 0x00194D2Cu | kUnwind; return true; }
                    } else {
                        c.budget -= 2;
                        if (c.r[v1].sd[0] < 0) {
                            li(c, v1, reg(c, v1) + 16u);
                            c.budget -= 1;
                        }
                    }
                }
                li(c, t1, ld32((reg(c, v0) + 8u)));
                li(c, v1, reg(c, v1) << 2);
                li(c, a0, ld32((reg(c, s0) + 128u)));
                li(c, a3, 0u - 1u);
                c.r[t0].d[0] = 0ull + 0ull;
                c.r[v0].sd[0] = sx(0x00460000u);
                li(c, v0, reg(c, v0) + 23360u);
                li(c, v0, reg(c, v0) + reg(c, v1));
                li(c, a1, ld32((reg(c, v0))));
                li(c, v1, ld32((reg(c, t1) + 20u)));
                li(c, a1, reg(c, a1) << 2);
                li(c, v0, ld32((reg(c, t1) + 24u)));
                li(c, v1, reg(c, v1) + reg(c, a1));
                li(c, v1, ld32((reg(c, v1))));
                c.budget -= 16;
                li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x0014CD50u, 0x00194D6Cu);
                li(c, a0, 0u + 384u);
                c.budget -= 3;
                st32((reg(c, s0) + 136u), 0u); CALL(0x00100590u, 0x00194D78u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
                    if (!t) {
                        c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                        c.budget -= 3;
                        li(c, a1, 0u + 1u); CALL(0x0014C240u, 0x00194D8Cu);
                    }
                }
                st32((reg(c, s0) + 132u), reg(c, s1));
                li(c, a0, ld32((reg(c, s0) + 132u)));
                li(c, t9, ld32((reg(c, a0) + 8u)));
                li(c, t9, ld32((reg(c, t9) + 20u)));
                c.budget -= 6;
                VCALL(0x00194DA4u);
                li(c, a2, ld32((reg(c, s0) + 128u)));
                c.r[v0].sd[0] = sx(0x41700000u);
                li(c, a1, ld32((reg(c, s0) + 132u)));
                c.f[0] = reg(c, v0);
                c.r[a0].sd[0] = sx(0x41C80000u);
                c.r[v1].sd[0] = sx(0x43AA0000u);
                st32((reg(c, a1) + 160u), reg(c, a2));
                li(c, v0, ld32((reg(c, s0) + 132u)));
                st32((reg(c, v0) + 32u), reg(c, a0));
                li(c, v0, ld32((reg(c, s0) + 132u)));
                st32((reg(c, v0) + 36u), reg(c, v1));
                li(c, a0, ld32((reg(c, s0) + 132u)));
                c.budget -= 14;
                c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[20]); CALL(0x0014C5F0u, 0x00194DDCu);
                li(c, v0, ld32((reg(c, s0) + 128u)));
                c.r[v0].d[0] = ld16((reg(c, v0) + 52u));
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
                li(c, a1, ld32((reg(c, s0) + 132u)));
                c.r[v0].sd[0] = sx(0x3F800000u);
                c.f[0] = reg(c, v0);
                c.r[a0].sd[0] = sx(0x42800000u);
                c.r[v1].sd[0] = sx(0x427C0000u);
                st32((reg(c, a1) + 164u), c.f[1]);
                li(c, v0, ld32((reg(c, s0) + 132u)));
                st32((reg(c, v0) + 168u), reg(c, a0));
                li(c, v0, ld32((reg(c, s0) + 132u)));
                st32((reg(c, v0) + 172u), 0u);
                li(c, v0, ld32((reg(c, s0) + 132u)));
                st32((reg(c, v0) + 176u), 0u);
                li(c, v0, ld32((reg(c, s0) + 132u)));
                c.f[1] = ld32((reg(c, v0) + 164u));
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                st32((reg(c, v0) + 180u), c.f[0]);
                li(c, v0, ld32((reg(c, s0) + 132u)));
                st32((reg(c, v0) + 184u), reg(c, v1));
                li(c, v0, ld32((reg(c, s0) + 132u)));
                c.f[12] = ld32((reg(c, s0) + 136u));
                c.budget -= 22;
                li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x00194E6Cu);
                li(c, a0, ld32((reg(c, s0) + 132u)));
                li(c, t9, ld32((reg(c, a0) + 8u)));
                li(c, t9, ld32((reg(c, t9) + 36u)));
                c.budget -= 5;
                VCALL(0x00194E80u);
                li(c, a0, ld32((reg(c, s0) + 132u)));
                li(c, t9, ld32((reg(c, a0) + 8u)));
                li(c, t9, ld32((reg(c, t9) + 40u)));
                c.budget -= 5;
                VCALL(0x00194E94u);
                c.budget -= 2;
                li(c, a0, 0u + 8u); CALL(0x00100480u, 0x00194E9Cu);
                st32((reg(c, s0) + 588u), reg(c, v0));
                li(c, a0, 0u + 124u);
                li(c, v1, ld32((reg(c, s0) + 140u)));
                li(c, v0, ld32((reg(c, s0) + 588u)));
                li(c, v1, ld32((reg(c, v1) + 8u)));
                li(c, a1, ld32((reg(c, v1) + 20u)));
                li(c, v1, ld32((reg(c, v1) + 24u)));
                li(c, a1, ld32((reg(c, a1) + 440u)));
                li(c, v1, reg(c, v1) + reg(c, a1));
                c.budget -= 11;
                st32((reg(c, v0)), reg(c, v1)); CALL(0x00100590u, 0x00194EC8u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
                    if (!t) {
                        c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                        c.budget -= 3;
                        li(c, a1, 0u + 1u); CALL(0x003AE8C0u, 0x00194EDCu);
                    }
                }
                st32((reg(c, s0) + 584u), reg(c, s1));
                li(c, v0, ld32((reg(c, s0) + 140u)));
                li(c, a2, ld32((reg(c, s0) + 588u)));
                li(c, a1, ld32((reg(c, v0) + 1404u)));
                li(c, a3, ld32((reg(c, v0) + 1264u)));
                c.budget -= 7;
                li(c, a0, ld32((reg(c, s0) + 584u))); CALL(0x003AE6D0u, 0x00194EF8u);
                c.budget -= 2;
                li(c, a0, ld32((reg(c, s0) + 584u))); CALL(0x003AE690u, 0x00194F00u);
                c.r[v0].d[0] = ld16((reg(c, s0)));
                li(c, v0, reg(c, v0) + 1u);
                c.budget -= 4;
                st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v0)));
                c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                c.budget -= 1;
                c.budget -= 2;
                CALL(0x00196930u, 0x00196264u);
                c.budget -= 2;
                c.r[ra].d[0] = ld64((sp0 + 96u));
                ld128((sp0 + 80u) & ~15u, c.r[s3]);
                c.f[25] = ld32((sp0 + 20u));
                ld128((sp0 + 64u) & ~15u, c.r[s2]);
                c.f[24] = ld32((sp0 + 16u));
                ld128((sp0 + 48u) & ~15u, c.r[s1]);
                c.f[23] = ld32((sp0 + 12u));
                ld128((sp0 + 32u) & ~15u, c.r[s0]);
                c.f[22] = ld32((sp0 + 8u));
                c.f[21] = ld32((sp0 + 4u));
                c.f[20] = ld32((sp0));
                c.budget -= 13;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 768u);  c.pc = to; return true; }
            }
            c.budget -= 2;
            li(c, a0, 0u + 496u); CALL(0x00100590u, 0x00194F18u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
                if (t) {
                    li(c, a1, 0u + 500u);
                    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                    c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
                    c.budget -= 5;
                    c.r[a3].d[0] = c.r[a1].d[0] + 0ull; CALL(0x0031A290u, 0x00196364u);
                    li(c, s1, reg(c, s2) + 240u);
                    li(c, a1, 0u + 16u);
                    li(c, a0, reg(c, s1) + 4u);
                    c.r[a2].d[0] = 0ull + 0ull;
                    c.budget -= 6;
                    st32((reg(c, s2) + 240u), reg(c, a0)); CALL(0x00321E50u, 0x0019637Cu);
                    c.budget -= 2;
                    li(c, a0, reg(c, s1) + 32u); CALL(0x0031C550u, 0x00196384u);
                    c.r[v0].sd[0] = sx(0x004C0000u);
                    st32((reg(c, s1) + 240u), reg(c, s1));
                    li(c, v0, reg(c, v0) - 27056u);
                    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                    st32((reg(c, s2) + 144u), reg(c, v0));
                    c.budget -= 7;
                    li(c, a1, reg(c, s2) + 272u); CALL(0x0031A180u, 0x001963A0u);
                    c.budget -= 2;
                    li(c, a0, 0u + 496u);
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x00194F24u | kUnwind; return true; }
                } else {
                    li(c, a0, 0u + 496u);
                    c.budget -= 1;
                }
            }
            c.budget -= 2;
            st32((reg(c, s0) + 60u), reg(c, s2)); CALL(0x00100590u, 0x00194F2Cu);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
                if (t) {
                    li(c, a1, 0u + 500u);
                    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                    c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
                    c.budget -= 5;
                    c.r[a3].d[0] = c.r[a1].d[0] + 0ull; CALL(0x0031A290u, 0x001963BCu);
                    li(c, s1, reg(c, s2) + 240u);
                    li(c, a1, 0u + 16u);
                    li(c, a0, reg(c, s1) + 4u);
                    c.r[a2].d[0] = 0ull + 0ull;
                    c.budget -= 6;
                    st32((reg(c, s2) + 240u), reg(c, a0)); CALL(0x00321E50u, 0x001963D4u);
                    c.budget -= 2;
                    li(c, a0, reg(c, s1) + 32u); CALL(0x0031C550u, 0x001963DCu);
                    c.r[v0].sd[0] = sx(0x004C0000u);
                    st32((reg(c, s1) + 240u), reg(c, s1));
                    li(c, v0, reg(c, v0) - 27056u);
                    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                    st32((reg(c, s2) + 144u), reg(c, v0));
                    c.budget -= 7;
                    li(c, a1, reg(c, s2) + 272u); CALL(0x0031A180u, 0x001963F8u);
                    c.budget -= 2;
                    st32((reg(c, s0) + 64u), reg(c, s2));
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x00194F38u | kUnwind; return true; }
                } else {
                    st32((reg(c, s0) + 64u), reg(c, s2));
                    c.budget -= 1;
                }
            }
            li(c, v0, ld32((reg(c, s0) + 140u)));
            li(c, v0, ld32((reg(c, v0) + 1276u)));
            li(c, a0, ld32((reg(c, v0) + 560u)));
            li(c, a2, ld32((reg(c, a0) + 16u)));
            c.budget -= 6;
            li(c, a1, ld32((reg(c, s0) + 60u))); CALL(0x00321C40u, 0x00194F50u);
            li(c, v0, ld32((reg(c, s0) + 140u)));
            li(c, v0, ld32((reg(c, v0) + 1280u)));
            li(c, a0, ld32((reg(c, v0) + 560u)));
            li(c, a2, ld32((reg(c, a0) + 16u)));
            c.budget -= 6;
            li(c, a1, ld32((reg(c, s0) + 64u))); CALL(0x00321C40u, 0x00194F68u);
            c.budget -= 2;
            li(c, a0, 0u + 48u); CALL(0x00100590u, 0x00194F70u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
                if (t) {
                    c.r[v0].sd[0] = sx(0x3F000000u);
                    c.r[v1].sd[0] = sx(0x3ECC0000u);
                    st32((sp0 + 216u), reg(c, v0));
                    c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    st32((sp0 + 208u), reg(c, v1));
                    st32((sp0 + 212u), reg(c, v1));
                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                    st32((sp0 + 220u), reg(c, v0));
                    c.budget -= 11;
                    li(c, a1, sp0 + 208u); CALL(0x00329C10u, 0x0019642Cu);
                    c.r[v0].sd[0] = sx(0x004C0000u);
                    li(c, v0, reg(c, v0) - 10288u);
                    c.budget -= 4;
                    st32((reg(c, s1) + 32u), reg(c, v0));
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x00194F78u | kUnwind; return true; }
                }
            }
            li(c, a0, 0u + 64u);
            c.budget -= 3;
            st32((reg(c, s0) + 72u), reg(c, s1)); CALL(0x00100590u, 0x00194F84u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
                if (t) {
                    c.r[v0].sd[0] = sx(0x3E990000u);
                    c.r[v1].sd[0] = sx(0x3F800000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;
                    st32((sp0 + 668u), reg(c, v1));
                    st32((sp0 + 656u), reg(c, v0));
                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                    c.r[v0].sd[0] = sx(0xBE990000u);
                    li(c, a1, sp0 + 192u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;
                    li(c, a2, sp0 + 656u);
                    st32((sp0 + 660u), reg(c, v0));
                    c.r[v0].sd[0] = sx(0x3F000000u);
                    st32((sp0 + 664u), 0u);
                    st32((sp0 + 192u), reg(c, v0));
                    st32((sp0 + 196u), reg(c, v0));
                    st32((sp0 + 200u), reg(c, v0));
                    c.budget -= 18;
                    st32((sp0 + 204u), 0u); CALL(0x00329B50u, 0x00196484u);
                    c.r[v0].sd[0] = sx(0x004C0000u);
                    li(c, v0, reg(c, v0) - 10320u);
                    c.budget -= 4;
                    st32((reg(c, s1) + 32u), reg(c, v0));
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x00194F8Cu | kUnwind; return true; }
                }
            }
            li(c, a0, 0u + 64u);
            c.budget -= 3;
            st32((reg(c, s0) + 76u), reg(c, s1)); CALL(0x00100590u, 0x00194F98u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
                if (!t) {
                    c.r[v0].sd[0] = sx(0x3E990000u);
                    c.r[v1].sd[0] = sx(0x3F800000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;
                    st32((sp0 + 652u), reg(c, v1));
                    st32((sp0 + 640u), reg(c, v0));
                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                    st32((sp0 + 644u), reg(c, v0));
                    li(c, a1, sp0 + 176u);
                    c.r[v0].sd[0] = sx(0x3E4C0000u);
                    li(c, a2, sp0 + 640u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
                    st32((sp0 + 648u), 0u);
                    st32((sp0 + 176u), reg(c, v0));
                    st32((sp0 + 180u), reg(c, v0));
                    st32((sp0 + 184u), reg(c, v0));
                    c.budget -= 17;
                    st32((sp0 + 188u), 0u); CALL(0x00329B50u, 0x00194FE4u);
                    c.r[v0].sd[0] = sx(0x004C0000u);
                    li(c, v0, reg(c, v0) - 10320u);
                    st32((reg(c, s1) + 32u), reg(c, v0));
                    c.budget -= 3;
                }
            }
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 3;
            st32((reg(c, s0) + 80u), reg(c, s1)); CALL(0x00196E80u, 0x00194FFCu);
            li(c, v0, ld32((reg(c, s0) + 140u)));
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.r[a1].d[0] = 0ull + 0ull;
            li(c, a2, 0u + 1u);
            li(c, v0, ld32((reg(c, v0) + 1276u)));
            ld128((reg(c, v0) + 800u) & ~15u, c.r[v1]);
            ld128((reg(c, v0) + 816u) & ~15u, c.r[v0]);
            st128((sp0 + 704u) & ~15u, c.r[v1]);
            c.budget -= 10;
            st128((sp0 + 688u) & ~15u, c.r[v0]); CALL(0x00197CE0u, 0x00195024u);
            li(c, v0, ld32((reg(c, s0) + 140u)));
            li(c, v0, ld32((reg(c, v0) + 1276u)));
            c.budget -= 4;
            li(c, a0, reg(c, v0) + 784u); CALL(0x00158B80u, 0x00195034u);
            li(c, v0, ld32((reg(c, s0) + 140u)));
            li(c, a1, reg(c, s0) + 104u);
            li(c, v0, ld32((reg(c, v0) + 1276u)));
            c.budget -= 5;
            li(c, a0, reg(c, v0) + 784u); CALL(0x001588C0u, 0x00195048u);
            li(c, a1, ld32((reg(c, s0) + 140u)));
            ld128((sp0 + 704u) & ~15u, c.r[v1]);
            ld128((sp0 + 688u) & ~15u, c.r[v0]);
            li(c, a0, ld32((reg(c, a1) + 1276u)));
            ld128((reg(c, a0) + 800u) & ~15u, c.r[a0]);
            st128((reg(c, a1) + 1296u) & ~15u, c.r[a0]);
            li(c, a1, ld32((reg(c, s0) + 140u)));
            li(c, a0, ld32((reg(c, a1) + 1276u)));
            ld128((reg(c, a0) + 816u) & ~15u, c.r[a0]);
            st128((reg(c, a1) + 1312u) & ~15u, c.r[a0]);
            li(c, a0, ld32((reg(c, s0) + 140u)));
            li(c, a1, ld32((reg(c, a0) + 1276u)));
            st128((reg(c, a1) + 800u) & ~15u, c.r[v1]);
            li(c, a0, reg(c, a1) + 784u);
            st128((reg(c, a1) + 816u) & ~15u, c.r[v0]);
            c.budget -= 17;
            st32((reg(c, a1) + 832u), 0u); CALL(0x001597F0u, 0x0019508Cu);
            c.r[v0].sd[0] = sx(0x00460000u);
            li(c, a0, ld32((reg(c, s0) + 140u)));
            ld128((reg(c, v0) + 23776u) & ~15u, c.r[v1]);
            li(c, a1, ld32((reg(c, a0) + 1280u)));
            c.r[v0].sd[0] = sx(0x00460000u);
            ld128((reg(c, v0) + 23792u) & ~15u, c.r[v0]);
            st128((reg(c, a1) + 800u) & ~15u, c.r[v1]);
            li(c, a0, reg(c, a1) + 784u);
            st128((reg(c, a1) + 816u) & ~15u, c.r[v0]);
            c.budget -= 11;
            st32((reg(c, a1) + 832u), 0u); CALL(0x001597F0u, 0x001950B8u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + 176u); CALL(0x002238E0u, 0x001950C0u);
            c.r[v0].sd[0] = sx(0x42C80000u);
            li(c, v1, 0u + 1u);
            st32((reg(c, s0) + 192u), reg(c, v0));
            c.f[12] = 0u;
            st32((reg(c, s0) + 196u), reg(c, v0));
            li(c, a0, reg(c, s0) + 176u);
            c.r[v0].sd[0] = sx(0x42740000u);
            st16((reg(c, s0) + 178u), static_cast<std::uint16_t>(reg(c, v1)));
            c.f[14] = reg(c, v0);
            c.budget -= 11;
            c.f[13] = c.f[12]; CALL(0x001968F0u, 0x001950ECu);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + 256u); CALL(0x002238E0u, 0x001950F4u);
            c.r[v0].sd[0] = sx(0xC2480000u);
            st32((reg(c, s0) + 272u), 0u);
            c.f[12] = reg(c, v0);
            li(c, v1, 0u + 1u);
            st32((reg(c, s0) + 276u), 0u);
            li(c, a0, reg(c, s0) + 256u);
            c.r[v0].sd[0] = sx(0x42700000u);
            st16((reg(c, s0) + 258u), static_cast<std::uint16_t>(reg(c, v1)));
            c.f[14] = reg(c, v0);
            c.budget -= 11;
            c.f[13] = c.f[12]; CALL(0x001968F0u, 0x00195120u);
            st32((reg(c, s0) + 92u), 0u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 604u), 0u);
            st32((sp0 + 592u), reg(c, v0));
            st32((sp0 + 596u), reg(c, v0));
            st32((sp0 + 600u), reg(c, v0));
            li(c, a0, ld32((reg(c, s0) + 140u)));
            c.r[a1].d[0] = ld16((reg(c, s0) + 152u));
            c.budget -= 10;
            li(c, a2, sp0 + 592u); CALL(0x00198B20u, 0x00195148u);
            li(c, v0, 0u + 5u);
            c.budget -= 3;
            st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v0)));
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 1;
            c.budget -= 2;
            CALL(0x00196930u, 0x00196264u);
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 96u));
            ld128((sp0 + 80u) & ~15u, c.r[s3]);
            c.f[25] = ld32((sp0 + 20u));
            ld128((sp0 + 64u) & ~15u, c.r[s2]);
            c.f[24] = ld32((sp0 + 16u));
            ld128((sp0 + 48u) & ~15u, c.r[s1]);
            c.f[23] = ld32((sp0 + 12u));
            ld128((sp0 + 32u) & ~15u, c.r[s0]);
            c.f[22] = ld32((sp0 + 8u));
            c.f[21] = ld32((sp0 + 4u));
            c.f[20] = ld32((sp0));
            c.budget -= 13;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 768u);  c.pc = to; return true; }
        }
        c.f[12] = c.f[20];
        c.budget -= 3;
        li(c, a0, reg(c, s0) + 176u); CALL(0x00223580u, 0x00195160u);
        c.f[2] = ld32((reg(c, s0) + 192u));
        c.r[v0].sd[0] = sx(0x42C80000u);
        c.f[1] = reg(c, v0);
        li(c, a1, ld32((reg(c, s0) + 140u)));
        c.f[3] = 0u;
        li(c, a0, sp0 + 576u);
        c.r[v0].sd[0] = sx(0x41000000u);
        c.f[0] = reg(c, v0);
        c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
        ld128((reg(c, a1) + 1312u) & ~15u, c.r[v0]);
        c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[0]);
        st128((sp0 + 560u) & ~15u, c.r[v0]);
        c.budget -= 16;
        c.f[12] = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[1]); CALL(0x0019D000u, 0x001951A0u);
        li(c, a0, ld32((reg(c, s0) + 140u)));
        ld128((sp0 + 576u) & ~15u, c.r[v1]);
        ld128((sp0 + 560u) & ~15u, c.r[v0]);
        li(c, a1, ld32((reg(c, a0) + 1276u)));
        st128((reg(c, a1) + 800u) & ~15u, c.r[v1]);
        li(c, a0, reg(c, a1) + 784u);
        st128((reg(c, a1) + 816u) & ~15u, c.r[v0]);
        c.budget -= 9;
        st32((reg(c, a1) + 832u), 0u); CALL(0x001597F0u, 0x001951C4u);
        c.r[v0].sd[0] = sx(0x00510000u);
        c.f[12] = ld32((reg(c, v0) + 5904u));
        c.budget -= 4;
        li(c, a0, reg(c, s0) + 256u); CALL(0x00223580u, 0x001951D4u);
        c.f[0] = ld32((reg(c, s0) + 272u));
        li(c, v0, ld32((reg(c, s0) + 140u)));
        st32((reg(c, v0) + 1328u), c.f[0]);
        c.r[v0].d[0] = ld8((reg(c, s0) + 256u));
        c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
        c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
        c.budget -= 8;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00196258; } }
        li(c, v0, 0u + 1u);
        c.r[v1].sd[0] = sx(0xC2480000u);
        st32((reg(c, s0) + 416u), reg(c, v0));
        li(c, v0, ld32((reg(c, s0) + 140u)));
        st32((reg(c, v0) + 1328u), reg(c, v1));
        li(c, v1, ld32((reg(c, s0) + 64u)));
        li(c, a1, ld32((reg(c, s0) + 60u)));
        c.r[v0].d[0] = ld16((reg(c, s0) + 152u));
        li(c, t1, ld32((reg(c, s0) + 140u)));
        if (c.r[v0].d[0] != 0) c.r[a1].d[0] = c.r[v1].d[0];
        c.r[t0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32536u)));
        c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[a3].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32534u)));
        li(c, v1, reg(c, a0) << 1);
        c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32532u)));
        li(c, v0, reg(c, v1) + sp0);
        st16((sp0 + 760u), static_cast<std::uint16_t>(reg(c, t0)));
        st16((sp0 + 762u), static_cast<std::uint16_t>(reg(c, a3)));
        st16((sp0 + 764u), static_cast<std::uint16_t>(reg(c, a2)));
        c.r[v0].d[0] = ld16((reg(c, v0) + 760u));
        c.budget -= 22;
        if (c.r[v0].d[0] == 0ull) {
            li(c, v0, reg(c, a0) << 2);
            li(c, v0, reg(c, v0) + reg(c, t1));
            li(c, a0, ld32((reg(c, v0) + 1352u)));
            li(c, t9, ld32((reg(c, a0) + 56u)));
            li(c, t9, ld32((reg(c, t9) + 128u)));
            c.budget -= 7;
            c.r[a2].d[0] = c.r[a1].d[0] + 0ull; VCALL(0x00195268u);
            c.budget -= 2;
            li(c, a0, ld32((reg(c, s0) + 112u)));
        } else {
            li(c, v0, ld32((reg(c, t1) + 1332u)));
            li(c, v1, reg(c, v1) + reg(c, a0));
            li(c, v1, reg(c, v1) << 8);
            li(c, a0, reg(c, v0) + reg(c, v1));
            li(c, t9, ld32((reg(c, a0) + 12u)));
            li(c, t9, ld32((reg(c, t9) + 24u)));
            c.budget -= 8;
            c.r[a2].d[0] = 0ull + 0ull; VCALL(0x00195290u);
            li(c, a0, ld32((reg(c, s0) + 112u)));
            c.budget -= 1;
        }
        li(c, v0, ld32((reg(c, s0) + 144u)));
        li(c, t9, ld32((reg(c, a0) + 8u)));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, v0) + reg(c, s0));
        li(c, t9, ld32((reg(c, t9) + 40u)));
        c.budget -= 7;
        li(c, s1, ld32((reg(c, v0) + 120u))); VCALL(0x001952B0u);
        li(c, t9, ld32((reg(c, s1) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 40u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x001952C0u);
        c.budget -= 2;
        li(c, a0, reg(c, s0) + 336u); CALL(0x002238E0u, 0x001952C8u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 544u), 0u);
        st32((sp0 + 556u), reg(c, v0));
        li(c, a0, sp0 + 544u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32((sp0 + 548u), 0u);
        ld128((reg(c, v0) + 23776u) & ~15u, c.r[v0]);
        st32((sp0 + 552u), 0u);
        c.budget -= 10;
        st128((sp0 + 544u) & ~15u, c.r[v0]); CALL(0x00194890u, 0x001952F0u);
        c.f[21] = c.f[0];
        c.budget -= 3;
        li(c, a0, sp0 + 544u); CALL(0x00194880u, 0x001952FCu);
        c.f[20] = c.f[0];
        c.budget -= 3;
        li(c, a0, sp0 + 544u); CALL(0x00194870u, 0x00195308u);
        c.f[12] = c.f[21];
        li(c, a0, reg(c, s0) + 336u);
        c.f[13] = c.f[20];
        c.budget -= 5;
        c.f[14] = c.f[0]; CALL(0x001968E0u, 0x0019531Cu);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 528u), 0u);
        st32((sp0 + 540u), reg(c, v0));
        li(c, a0, sp0 + 528u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32((sp0 + 532u), 0u);
        ld128((reg(c, v0) + 23744u) & ~15u, c.r[v0]);
        st32((sp0 + 536u), 0u);
        c.budget -= 10;
        st128((sp0 + 528u) & ~15u, c.r[v0]); CALL(0x00194890u, 0x00195344u);
        c.f[21] = c.f[0];
        c.budget -= 3;
        li(c, a0, sp0 + 528u); CALL(0x00194880u, 0x00195350u);
        c.f[20] = c.f[0];
        c.budget -= 3;
        li(c, a0, sp0 + 528u); CALL(0x00194870u, 0x0019535Cu);
        c.r[v0].sd[0] = sx(0x42740000u);
        li(c, a0, reg(c, s0) + 336u);
        c.f[15] = reg(c, v0);
        c.f[12] = c.f[21];
        c.f[13] = c.f[20];
        c.budget -= 7;
        c.f[14] = c.f[0]; CALL(0x00194720u, 0x00195378u);
        li(c, a0, 0u + 2u);
        c.r[v0].sd[0] = sx(0x42740000u);
        c.r[v1].sd[0] = sx(0x42C80000u);
        st16((reg(c, s0) + 338u), static_cast<std::uint16_t>(reg(c, a0)));
        st32((reg(c, s0) + 192u), reg(c, v1));
        c.f[12] = 0u;
        st32((reg(c, s0) + 196u), reg(c, v1));
        c.f[14] = reg(c, v0);
        st16((reg(c, s0) + 178u), static_cast<std::uint16_t>(reg(c, a0)));
        c.f[13] = c.f[12];
        c.budget -= 12;
        li(c, a0, reg(c, s0) + 176u); CALL(0x001968F0u, 0x001953A8u);
        st32((reg(c, s0) + 420u), 0u);
        li(c, v0, 0u + 1u);
        st8((reg(c, s0) + 424u), static_cast<std::uint8_t>(reg(c, v0)));
        li(c, v0, 0u + 10u);
        c.budget -= 6;
        st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v0)));
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 1;
        c.budget -= 2;
        CALL(0x00196930u, 0x00196264u);
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 96u));
        ld128((sp0 + 80u) & ~15u, c.r[s3]);
        c.f[25] = ld32((sp0 + 20u));
        ld128((sp0 + 64u) & ~15u, c.r[s2]);
        c.f[24] = ld32((sp0 + 16u));
        ld128((sp0 + 48u) & ~15u, c.r[s1]);
        c.f[23] = ld32((sp0 + 12u));
        ld128((sp0 + 32u) & ~15u, c.r[s0]);
        c.f[22] = ld32((sp0 + 8u));
        c.f[21] = ld32((sp0 + 4u));
        c.f[20] = ld32((sp0));
        c.budget -= 13;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 768u);  c.pc = to; return true; }
    }
    c.f[12] = c.f[20];
    li(c, a0, reg(c, s0) + 176u);
    c.budget -= 4;
    c.r[s2].d[0] = 0ull + static_cast<std::uint64_t>(1ll); CALL(0x00223580u, 0x001953D0u);
    c.f[2] = ld32((reg(c, s0) + 192u));
    c.r[v1].sd[0] = sx(0x42C80000u);
    c.f[1] = reg(c, v1);
    c.r[v0].sd[0] = sx(0x41000000u);
    li(c, a1, ld32((reg(c, s0) + 140u)));
    c.f[0] = reg(c, v0);
    li(c, a0, sp0 + 512u);
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    ld128((reg(c, a1) + 1312u) & ~15u, c.r[v0]);
    st128((sp0 + 496u) & ~15u, c.r[v0]);
    c.budget -= 12;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]); CALL(0x0019D000u, 0x00195400u);
    li(c, a0, ld32((reg(c, s0) + 140u)));
    ld128((sp0 + 512u) & ~15u, c.r[v1]);
    ld128((sp0 + 496u) & ~15u, c.r[v0]);
    li(c, a1, ld32((reg(c, a0) + 1276u)));
    st128((reg(c, a1) + 800u) & ~15u, c.r[v1]);
    li(c, a0, reg(c, a1) + 784u);
    st128((reg(c, a1) + 816u) & ~15u, c.r[v0]);
    c.budget -= 9;
    st32((reg(c, a1) + 832u), 0u); CALL(0x001597F0u, 0x00195424u);
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[12] = ld32((reg(c, v0) + 5904u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 336u); CALL(0x00223580u, 0x00195434u);
    li(c, a0, ld32((reg(c, s0) + 140u)));
    c.r[v0].sd[0] = sx(0x00460000u);
    ld128((reg(c, s0) + 352u) & ~15u, c.r[v1]);
    ld128((reg(c, v0) + 23792u) & ~15u, c.r[v0]);
    li(c, a1, ld32((reg(c, a0) + 1280u)));
    st128((reg(c, a1) + 800u) & ~15u, c.r[v1]);
    li(c, a0, reg(c, a1) + 784u);
    st128((reg(c, a1) + 816u) & ~15u, c.r[v0]);
    c.budget -= 10;
    st32((reg(c, a1) + 832u), 0u); CALL(0x001597F0u, 0x0019545Cu);
    c.r[v0].d[0] = ld8((reg(c, s0) + 176u));
    c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    if (c.r[v0].d[0] != 0ull) {
        c.r[s2].d[0] = 0ull + 0ull;
        c.budget -= 1;
    }
    c.f[4] = ld32((reg(c, s0) + 92u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[3] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[4]) < fp::key(c.f[3]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00196494; } }
L_00195490:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[1] = ld32((reg(c, v0) + 5904u));
    c.f[2] = ld32((reg(c, s0) + 420u));
    c.r[v0].sd[0] = sx(0x41F80000u);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 10;
    { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s0) + 420u), c.f[1]);  if (t) { goto L_00195568; } }
    c.f[4] = ld32((reg(c, s0) + 136u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[3] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[4]) < fp::key(c.f[3]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00196514; } }
    c.r[v0].sd[0] = sx(0x3D080000u);
    c.budget -= 1;
L_001954D8:;
    li(c, v1, ld32((reg(c, s0) + 112u)));
    c.r[v0].d[0] = c.r[v0].d[0] | 34953ull;
    li(c, a0, ld32((reg(c, s0) + 144u)));
    c.f[3] = reg(c, v0);
    c.f[0] = 0u;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[2] = ld32((reg(c, v0) + 5904u));
    c.f[1] = ld32((reg(c, v1) + 204u));
    li(c, v0, reg(c, a0) << 2);
    li(c, v0, reg(c, v0) + reg(c, s0));
    li(c, a0, reg(c, v1) + 192u);
    li(c, s1, ld32((reg(c, v0) + 120u)));
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 15;
    c.f[12] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[2]); CALL(0x0015F010u, 0x00195514u);
    li(c, v1, ld32((reg(c, s0) + 112u)));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[12] = reg(c, v0);
    c.f[0] = ld32((reg(c, v1) + 204u));
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[12]));
    c.budget -= 7;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        li(c, a0, reg(c, v1) + 192u); CALL(0x0015F010u, 0x00196580u);
        c.budget -= 2;
        li(c, v0, ld32((reg(c, s0) + 112u)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00195538u | kUnwind; return true; }
    } else {
        c.r[s2].d[0] = 0ull + 0ull;
        li(c, v0, ld32((reg(c, s0) + 112u)));
        c.budget -= 2;
    }
    c.f[12] = ld32((reg(c, v0) + 204u));
    c.budget -= 3;
    li(c, a0, reg(c, s1) + 192u); CALL(0x0015F010u, 0x00195544u);
    li(c, a0, ld32((reg(c, s0) + 112u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x00195558u);
    li(c, t9, ld32((reg(c, s1) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x00195568u);
L_00195568:;
    c.budget -= 2;
    { const bool t = c.r[s2].d[0] == 0ull;  if (t) { goto L_00196258; } }
    c.r[v0].d[0] = ld16((reg(c, s0) + 152u));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        li(c, a1, 0u + 1u);
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 4;
        c.r[a2].d[0] = c.r[a1].d[0] + 0ull; CALL(0x00196C10u, 0x0019558Cu);
        li(c, v0, ld32((reg(c, s0) + 140u)));
        c.r[v1].d[0] = ld16((reg(c, v0) + 1384u));
        c.r[v0].d[0] = c.r[v1].d[0] & 1ull;
        c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
        c.budget -= 6;
        if (c.r[v0].d[0] == 0ull) {
            c.r[v0].d[0] = c.r[v1].d[0] & 2ull;
            c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001955DC; } }
        }
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        li(c, a1, 0u + 1u);
        c.budget -= 4;
        li(c, a2, 0u + 2u); CALL(0x00196C10u, 0x001955C4u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull; li(c, a0, ld32((reg(c, s0) + 584u)));  if (t) { goto L_001955E0; } }
    }
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    li(c, a1, 0u + 1u);
    c.budget -= 4;
    li(c, a2, 0u + 2u); CALL(0x00196C10u, 0x001955DCu);
L_001955DC:;
    li(c, a0, ld32((reg(c, s0) + 584u)));
    c.budget -= 1;
L_001955E0:;
    c.r[a1].d[0] = 0ull + 0ull;
    c.budget -= 3;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x0025D790u, 0x001955ECu);
    li(c, a0, ld32((reg(c, s0) + 584u)));
    li(c, a1, 0u + 1u);
    c.budget -= 4;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x0025D790u, 0x001955FCu);
    li(c, a0, ld32((reg(c, s0) + 584u)));
    li(c, a1, 0u + 2u);
    c.budget -= 4;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x0025D790u, 0x0019560Cu);
    li(c, a0, ld32((reg(c, s0) + 584u)));
    li(c, a1, 0u + 3u);
    c.budget -= 4;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x0025D790u, 0x0019561Cu);
    li(c, a0, ld32((reg(c, s0) + 584u)));
    li(c, a1, 0u + 4u);
    c.budget -= 4;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x0025D790u, 0x0019562Cu);
    li(c, a0, ld32((reg(c, s0) + 584u)));
    li(c, a1, 0u + 5u);
    c.budget -= 4;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x0025D790u, 0x0019563Cu);
    li(c, a0, ld32((reg(c, s0) + 584u)));
    li(c, a1, 0u + 6u);
    c.budget -= 4;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x0025D790u, 0x0019564Cu);
    li(c, a0, ld32((reg(c, s0) + 584u)));
    li(c, a1, 0u + 7u);
    c.budget -= 4;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x0025D790u, 0x0019565Cu);
    li(c, v0, 0u + 20u);
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v0)));
    st32((reg(c, s0) + 164u), 0u);
    c.budget -= 5;
    st8((reg(c, s0) + 88u), static_cast<std::uint8_t>(0u));
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    CALL(0x00196930u, 0x00196264u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 96u));
    ld128((sp0 + 80u) & ~15u, c.r[s3]);
    c.f[25] = ld32((sp0 + 20u));
    ld128((sp0 + 64u) & ~15u, c.r[s2]);
    c.f[24] = ld32((sp0 + 16u));
    ld128((sp0 + 48u) & ~15u, c.r[s1]);
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 32u) & ~15u, c.r[s0]);
    c.f[22] = ld32((sp0 + 8u));
    c.f[21] = ld32((sp0 + 4u));
    c.f[20] = ld32((sp0));
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 768u);  c.pc = to; return true; }
L_00195670:;
    c.f[12] = c.f[20];
    c.budget -= 3;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x001974C0u, 0x0019567Cu);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00197EC0u, 0x00195684u);
    li(c, v0, ld32((reg(c, s0) + 148u)));
    c.r[at].d[0] = c.r[v0].sd[0] < 16ll ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[at].d[0] == 0ull) {
        c.budget -= 2;
        li(c, v0, reg(c, v0) - 16u);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x001956A0u | kUnwind; return true; }
    } else {
        c.budget -= 2;
        if (c.r[v0].sd[0] < 0) {
            li(c, v0, reg(c, v0) + 16u);
            c.budget -= 1;
        }
    }
    li(c, a1, ld32((reg(c, s0) + 140u)));
    li(c, v1, reg(c, v0) << 2);
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, a2, 0u + 1u);
    li(c, v0, reg(c, v0) + 23360u);
    li(c, a0, ld32((reg(c, s0) + 128u)));
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.r[a3].d[0] = c.r[a2].d[0] + 0ull;
    li(c, v0, ld32((reg(c, v0))));
    li(c, t0, ld32((reg(c, a1) + 8u)));
    li(c, v1, ld32((reg(c, t0) + 20u)));
    li(c, a1, reg(c, v0) << 2);
    li(c, v0, ld32((reg(c, t0) + 24u)));
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, ld32((reg(c, v1))));
    c.budget -= 17;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x0014CC60u, 0x001956E4u);
    li(c, v0, ld32((reg(c, s0) + 164u)));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00196590; } }
    c.r[v0].d[0] = ld8((reg(c, s0) + 88u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00196590; } }
    c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 1;
L_00195700:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00196258; } }
    c.r[v1].d[0] = c.r[s2].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[v1].d[0] & 16ull;
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 3;
        c.r[a1].d[0] = 0ull + 0ull; CALL(0x00197080u, 0x001965A4u);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00196258u | kUnwind; return true; }
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 1;
        c.budget -= 2;
        CALL(0x00196930u, 0x00196264u);
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 96u));
        ld128((sp0 + 80u) & ~15u, c.r[s3]);
        c.f[25] = ld32((sp0 + 20u));
        ld128((sp0 + 64u) & ~15u, c.r[s2]);
        c.f[24] = ld32((sp0 + 16u));
        ld128((sp0 + 48u) & ~15u, c.r[s1]);
        c.f[23] = ld32((sp0 + 12u));
        ld128((sp0 + 32u) & ~15u, c.r[s0]);
        c.f[22] = ld32((sp0 + 8u));
        c.f[21] = ld32((sp0 + 4u));
        c.f[20] = ld32((sp0));
        c.budget -= 13;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 768u);  c.pc = to; return true; }
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 64ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 3;
        li(c, a1, 0u + 1u); CALL(0x00197080u, 0x001965B8u);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00196258u | kUnwind; return true; }
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 1;
        c.budget -= 2;
        CALL(0x00196930u, 0x00196264u);
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 96u));
        ld128((sp0 + 80u) & ~15u, c.r[s3]);
        c.f[25] = ld32((sp0 + 20u));
        ld128((sp0 + 64u) & ~15u, c.r[s2]);
        c.f[24] = ld32((sp0 + 16u));
        ld128((sp0 + 48u) & ~15u, c.r[s1]);
        c.f[23] = ld32((sp0 + 12u));
        ld128((sp0 + 32u) & ~15u, c.r[s0]);
        c.f[22] = ld32((sp0 + 8u));
        c.f[21] = ld32((sp0 + 4u));
        c.f[20] = ld32((sp0));
        c.budget -= 13;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 768u);  c.pc = to; return true; }
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 128ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 3;
        li(c, a1, 0u + 2u); CALL(0x00197080u, 0x001965CCu);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00196258u | kUnwind; return true; }
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 1;
        c.budget -= 2;
        CALL(0x00196930u, 0x00196264u);
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 96u));
        ld128((sp0 + 80u) & ~15u, c.r[s3]);
        c.f[25] = ld32((sp0 + 20u));
        ld128((sp0 + 64u) & ~15u, c.r[s2]);
        c.f[24] = ld32((sp0 + 16u));
        ld128((sp0 + 48u) & ~15u, c.r[s1]);
        c.f[23] = ld32((sp0 + 12u));
        ld128((sp0 + 32u) & ~15u, c.r[s0]);
        c.f[22] = ld32((sp0 + 8u));
        c.f[21] = ld32((sp0 + 4u));
        c.f[20] = ld32((sp0));
        c.budget -= 13;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 768u);  c.pc = to; return true; }
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 32ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 3;
        li(c, a1, 0u + 3u); CALL(0x00197080u, 0x001965E0u);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00196258u | kUnwind; return true; }
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 1;
        c.budget -= 2;
        CALL(0x00196930u, 0x00196264u);
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 96u));
        ld128((sp0 + 80u) & ~15u, c.r[s3]);
        c.f[25] = ld32((sp0 + 20u));
        ld128((sp0 + 64u) & ~15u, c.r[s2]);
        c.f[24] = ld32((sp0 + 16u));
        ld128((sp0 + 48u) & ~15u, c.r[s1]);
        c.f[23] = ld32((sp0 + 12u));
        ld128((sp0 + 32u) & ~15u, c.r[s0]);
        c.f[22] = ld32((sp0 + 8u));
        c.f[21] = ld32((sp0 + 4u));
        c.f[20] = ld32((sp0));
        c.budget -= 13;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 768u);  c.pc = to; return true; }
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
    li(c, a0, 0u + 8u);
    c.budget -= 4;
    { bool again;
    do {
        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a2))));
        li(c, a0, reg(c, a0) - 1u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a2) + 2u)));
        st16((reg(c, a1)), static_cast<std::uint16_t>(reg(c, v1)));
        st16((reg(c, a1) + 2u), static_cast<std::uint16_t>(reg(c, v0)));
        li(c, a2, reg(c, a2) + 4u);
        c.budget -= 8;
        again = c.r[a0].sd[0] > 0; li(c, a1, reg(c, a1) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00195768u | kUnwind; return true; } }
    } while (again); }
    li(c, v0, ld32((reg(c, s0) + 140u)));
    li(c, a0, ld32((reg(c, v0) + 1268u)));
    c.budget -= 4;
    if (c.r[a0].d[0] != 0ull) {
        c.r[a1].d[0] = ld16((sp0 + 116u));
        li(c, a2, 0u + 127u);
        c.budget -= 4;
        li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x001957A8u);
    }
    c.r[v0].sd[0] = sx(0x42C80000u);
    st32((reg(c, s0) + 192u), 0u);
    c.f[12] = reg(c, v0);
    li(c, v1, 0u + 1u);
    st32((reg(c, s0) + 196u), 0u);
    li(c, a0, reg(c, s0) + 176u);
    c.r[v0].sd[0] = sx(0x42740000u);
    st16((reg(c, s0) + 178u), static_cast<std::uint16_t>(reg(c, v1)));
    c.f[14] = reg(c, v0);
    c.budget -= 11;
    c.f[13] = c.f[12]; CALL(0x001968F0u, 0x001957D4u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 448u), 0u);
    st32((sp0 + 460u), reg(c, v0));
    li(c, a0, sp0 + 448u);
    c.r[v0].sd[0] = sx(0x00460000u);
    st32((sp0 + 452u), 0u);
    ld128((reg(c, v0) + 23776u) & ~15u, c.r[v0]);
    st32((sp0 + 456u), 0u);
    c.budget -= 10;
    st128((sp0 + 448u) & ~15u, c.r[v0]); CALL(0x00194890u, 0x001957FCu);
    c.f[21] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 448u); CALL(0x00194880u, 0x00195808u);
    c.f[20] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 448u); CALL(0x00194870u, 0x00195814u);
    c.r[v0].sd[0] = sx(0x42740000u);
    li(c, a0, reg(c, s0) + 336u);
    c.f[15] = reg(c, v0);
    c.f[12] = c.f[21];
    c.f[13] = c.f[20];
    c.budget -= 7;
    c.f[14] = c.f[0]; CALL(0x00194720u, 0x00195830u);
    li(c, v0, 0u + 1u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    st16((reg(c, s0) + 338u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[a1].d[0] = 0ull + 0ull;
    li(c, v1, ld32((reg(c, s0) + 140u)));
    c.r[a2].d[0] = 0ull + 0ull;
    li(c, v0, ld32((reg(c, v1) + 1276u)));
    ld128((reg(c, v0) + 800u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 1296u) & ~15u, c.r[v0]);
    li(c, v1, ld32((reg(c, s0) + 140u)));
    li(c, v0, ld32((reg(c, v1) + 1276u)));
    ld128((reg(c, v0) + 816u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 1312u) & ~15u, c.r[v0]);
    st32((reg(c, s0) + 420u), 0u);
    li(c, v1, ld32((reg(c, s0) + 148u)));
    li(c, v0, ld32((reg(c, s0) + 140u)));
    st32((reg(c, v0) + 1372u), reg(c, v1));
    li(c, v1, ld32((reg(c, s0) + 160u)));
    li(c, v0, ld32((reg(c, s0) + 140u)));
    c.budget -= 21;
    st32((reg(c, v0) + 1376u), reg(c, v1)); CALL(0x00196C10u, 0x00195884u);
    li(c, v0, 0u + 30u);
    c.budget -= 3;
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    CALL(0x00196930u, 0x00196264u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 96u));
    ld128((sp0 + 80u) & ~15u, c.r[s3]);
    c.f[25] = ld32((sp0 + 20u));
    ld128((sp0 + 64u) & ~15u, c.r[s2]);
    c.f[24] = ld32((sp0 + 16u));
    ld128((sp0 + 48u) & ~15u, c.r[s1]);
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 32u) & ~15u, c.r[s0]);
    c.f[22] = ld32((sp0 + 8u));
    c.f[21] = ld32((sp0 + 4u));
    c.f[20] = ld32((sp0));
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 768u);  c.pc = to; return true; }
L_00195890:;
    li(c, a0, reg(c, s0) + 176u);
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 4;
    c.f[12] = c.f[20]; CALL(0x00223580u, 0x001958A0u);
    c.f[2] = ld32((reg(c, s0) + 192u));
    c.r[v1].sd[0] = sx(0x42C80000u);
    c.f[1] = reg(c, v1);
    c.r[v0].sd[0] = sx(0x41000000u);
    li(c, a1, ld32((reg(c, s0) + 140u)));
    c.f[0] = reg(c, v0);
    li(c, a0, sp0 + 400u);
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    ld128((reg(c, a1) + 1312u) & ~15u, c.r[v0]);
    st128((sp0 + 384u) & ~15u, c.r[v0]);
    c.budget -= 12;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]); CALL(0x0019D000u, 0x001958D0u);
    li(c, a0, ld32((reg(c, s0) + 140u)));
    ld128((sp0 + 400u) & ~15u, c.r[v1]);
    ld128((sp0 + 384u) & ~15u, c.r[v0]);
    li(c, a1, ld32((reg(c, a0) + 1276u)));
    st128((reg(c, a1) + 800u) & ~15u, c.r[v1]);
    li(c, a0, reg(c, a1) + 784u);
    st128((reg(c, a1) + 816u) & ~15u, c.r[v0]);
    c.budget -= 9;
    st32((reg(c, a1) + 832u), 0u); CALL(0x001597F0u, 0x001958F4u);
    li(c, a0, reg(c, s0) + 336u);
    c.budget -= 3;
    c.f[12] = c.f[20]; CALL(0x00223580u, 0x00195900u);
    li(c, a0, ld32((reg(c, s0) + 140u)));
    c.r[v0].sd[0] = sx(0x00460000u);
    ld128((reg(c, s0) + 352u) & ~15u, c.r[v1]);
    ld128((reg(c, v0) + 23792u) & ~15u, c.r[v0]);
    li(c, a1, ld32((reg(c, a0) + 1280u)));
    st128((reg(c, a1) + 800u) & ~15u, c.r[v1]);
    li(c, a0, reg(c, a1) + 784u);
    st128((reg(c, a1) + 816u) & ~15u, c.r[v0]);
    c.budget -= 10;
    st32((reg(c, a1) + 832u), 0u); CALL(0x001597F0u, 0x00195928u);
    c.r[v0].d[0] = ld8((reg(c, s0) + 176u));
    c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    if (c.r[v0].d[0] != 0ull) {
        c.r[s1].d[0] = 0ull + 0ull;
        c.budget -= 1;
    }
    c.f[0] = ld32((reg(c, s0) + 136u));
    c.f[1] = 0u;
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 6;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0019665C; } }
    c.f[0] = ld32((reg(c, s0) + 92u));
    c.budget -= 1;
L_0019595C:;
    c.f[2] = 0u;
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[2]));
    c.budget -= 5;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[1] = ld32((reg(c, s0) + 420u));
        c.r[v0].sd[0] = sx(0x42240000u);
        c.f[0] = reg(c, v0);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
        c.budget -= 8;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s0) + 420u), c.f[1]);
            if (t) {
                c.f[0] = ld32((reg(c, s0) + 92u));
                c.r[v0].sd[0] = sx(0x3D4C0000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
                c.f[1] = reg(c, v0);
                c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
                c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[1], c.f[20]);
                c.budget -= 9;
                st32((reg(c, s0) + 92u), c.f[0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00195990u | kUnwind; return true; }
            }
        }
        c.f[1] = ld32((reg(c, s0) + 92u));
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 6;
        if (!(!(c.fcr31 & kFpuCondition))) {
            st32((reg(c, s0) + 92u), c.f[0]);
            c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32534u)));
            c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32532u)));
            c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32536u)));
            c.r[a0].d[0] = ld16((reg(c, s0) + 152u));
            st16((sp0 + 754u), static_cast<std::uint16_t>(reg(c, v1)));
            st16((sp0 + 756u), static_cast<std::uint16_t>(reg(c, v0)));
            st16((sp0 + 752u), static_cast<std::uint16_t>(reg(c, a1)));
            li(c, v1, reg(c, a0) << 1);
            li(c, v0, reg(c, v1) + sp0);
            c.r[v0].d[0] = ld16((reg(c, v0) + 752u));
            c.budget -= 13;
            { const bool t = c.r[v0].d[0] != 0ull; li(c, a2, ld32((reg(c, s0) + 140u)));
                if (t) {
                    li(c, v0, ld32((reg(c, a2) + 1332u)));
                    li(c, v1, reg(c, v1) + reg(c, a0));
                    li(c, v1, reg(c, v1) << 8);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, v0, ld32((reg(c, v0))));
                    c.budget -= 7;
                    li(c, a0, ld32((reg(c, v0) + 256u))); CALL(0x0013EE30u, 0x001966F8u);
                    c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
                    c.budget -= 3;
                    c.r[v0].d[0] = c.r[v0].d[0] < static_cast<std::uint64_t>(1ll) ? 1ull : 0ull;
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x001959E0u | kUnwind; return true; }
                } else {
                    c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                    c.budget -= 1;
                }
            }
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                li(c, v1, ld32((reg(c, s0) + 64u)));
                li(c, a1, ld32((reg(c, s0) + 60u)));
                c.r[v0].d[0] = ld16((reg(c, s0) + 152u));
                li(c, t1, ld32((reg(c, s0) + 140u)));
                if (c.r[v0].d[0] != 0) c.r[a1].d[0] = c.r[v1].d[0];
                c.r[t0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32536u)));
                c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[a3].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32534u)));
                li(c, v1, reg(c, a0) << 1);
                c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32532u)));
                li(c, v0, reg(c, v1) + sp0);
                st16((sp0 + 744u), static_cast<std::uint16_t>(reg(c, t0)));
                st16((sp0 + 746u), static_cast<std::uint16_t>(reg(c, a3)));
                st16((sp0 + 748u), static_cast<std::uint16_t>(reg(c, a2)));
                c.r[v0].d[0] = ld16((reg(c, v0) + 744u));
                c.budget -= 17;
                if (c.r[v0].d[0] == 0ull) {
                    li(c, v0, reg(c, a0) << 2);
                    li(c, v0, reg(c, v0) + reg(c, t1));
                    li(c, a0, ld32((reg(c, v0) + 1352u)));
                    li(c, t9, ld32((reg(c, a0) + 56u)));
                    li(c, t9, ld32((reg(c, t9) + 136u)));
                    c.budget -= 7;
                    c.r[a2].d[0] = c.r[a1].d[0] + 0ull; VCALL(0x00195A48u);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; c.f[0] = ld32((reg(c, s0) + 92u));  if (t) { goto L_00195A74; } }
                }
                li(c, v0, ld32((reg(c, t1) + 1332u)));
                li(c, v1, reg(c, v1) + reg(c, a0));
                li(c, v1, reg(c, v1) << 8);
                li(c, a0, reg(c, v0) + reg(c, v1));
                li(c, t9, ld32((reg(c, a0) + 12u)));
                li(c, t9, ld32((reg(c, t9) + 28u)));
                c.budget -= 8;
                VCALL(0x00195A70u);
            }
        }
        c.f[0] = ld32((reg(c, s0) + 92u));
        c.budget -= 1;
L_00195A74:;
        c.r[v1].sd[0] = sx(0x3F800000u);
        st32((sp0 + 368u), reg(c, v1));
        st32((sp0 + 372u), reg(c, v1));
        st32((sp0 + 376u), reg(c, v1));
        st32((sp0 + 380u), c.f[0]);
        ld128((sp0 + 368u) & ~15u, c.r[v0]);
        st128((reg(c, s0) + 464u) & ~15u, c.r[v0]);
        c.f[0] = ld32((reg(c, s0) + 92u));
        st32((sp0 + 364u), c.f[0]);
        st32((sp0 + 352u), reg(c, v1));
        st32((sp0 + 356u), reg(c, v1));
        st32((sp0 + 360u), reg(c, v1));
        li(c, a0, ld32((reg(c, s0) + 140u)));
        c.r[a1].d[0] = ld16((reg(c, s0) + 152u));
        c.budget -= 16;
        li(c, a2, sp0 + 352u); CALL(0x00198B20u, 0x00195AB4u);
        c.r[s1].d[0] = 0ull + 0ull;
        c.budget -= 1;
    }
    li(c, v1, ld32((reg(c, s0) + 112u)));
    c.r[v0].sd[0] = sx(0x3D080000u);
    li(c, a0, ld32((reg(c, s0) + 144u)));
    c.r[v0].d[0] = c.r[v0].d[0] | 34953ull;
    c.f[2] = reg(c, v0);
    c.f[0] = 0u;
    c.f[1] = ld32((reg(c, v1) + 204u));
    li(c, v0, reg(c, a0) << 2);
    li(c, v0, reg(c, v0) + reg(c, s0));
    li(c, a0, reg(c, v1) + 192u);
    li(c, s2, ld32((reg(c, v0) + 120u)));
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 14;
    c.f[12] = fp::ee::msub(c.fcr31, c.facc, c.f[2], c.f[20]); CALL(0x0015F010u, 0x00195AF0u);
    li(c, v0, ld32((reg(c, s0) + 112u)));
    c.f[12] = 0u;
    c.f[0] = ld32((reg(c, v0) + 204u));
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[12]));
    c.budget -= 6;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.budget -= 2;
        li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x0019670Cu);
        c.budget -= 2;
        li(c, v0, ld32((reg(c, s0) + 112u)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00195B10u | kUnwind; return true; }
    } else {
        c.r[s1].d[0] = 0ull + 0ull;
        li(c, v0, ld32((reg(c, s0) + 112u)));
        c.budget -= 2;
    }
    c.f[12] = ld32((reg(c, v0) + 204u));
    c.budget -= 3;
    li(c, a0, reg(c, s2) + 192u); CALL(0x0015F010u, 0x00195B1Cu);
    li(c, a0, ld32((reg(c, s0) + 112u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x00195B30u);
    li(c, t9, ld32((reg(c, s2) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x00195B40u);
    c.budget -= 2;
    { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_00196258; } }
    st8((reg(c, s0) + 424u), static_cast<std::uint8_t>(0u));
    li(c, v0, 0u + 40u);
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v0)));
    st32((reg(c, s0) + 164u), 0u);
    c.budget -= 6;
    st8((reg(c, s0) + 88u), static_cast<std::uint8_t>(0u));
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    CALL(0x00196930u, 0x00196264u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 96u));
    ld128((sp0 + 80u) & ~15u, c.r[s3]);
    c.f[25] = ld32((sp0 + 20u));
    ld128((sp0 + 64u) & ~15u, c.r[s2]);
    c.f[24] = ld32((sp0 + 16u));
    ld128((sp0 + 48u) & ~15u, c.r[s1]);
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 32u) & ~15u, c.r[s0]);
    c.f[22] = ld32((sp0 + 8u));
    c.f[21] = ld32((sp0 + 4u));
    c.f[20] = ld32((sp0));
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 768u);  c.pc = to; return true; }
L_00195B60:;
    c.r[v0].sd[0] = sx(0x42C80000u);
    st32((reg(c, s0) + 192u), 0u);
    c.f[12] = reg(c, v0);
    li(c, v1, 0u + 2u);
    st32((reg(c, s0) + 196u), 0u);
    li(c, a0, reg(c, s0) + 176u);
    c.r[v0].sd[0] = sx(0x42700000u);
    st16((reg(c, s0) + 178u), static_cast<std::uint16_t>(reg(c, v1)));
    c.f[14] = reg(c, v0);
    c.budget -= 11;
    c.f[13] = c.f[12]; CALL(0x001968F0u, 0x00195B8Cu);
    c.r[v0].sd[0] = sx(0xC2480000u);
    li(c, v1, 0u + 2u);
    st32((reg(c, s0) + 272u), reg(c, v0));
    c.f[12] = 0u;
    st32((reg(c, s0) + 276u), reg(c, v0));
    li(c, a0, reg(c, s0) + 256u);
    c.r[v0].sd[0] = sx(0x42700000u);
    st16((reg(c, s0) + 258u), static_cast<std::uint16_t>(reg(c, v1)));
    c.f[14] = reg(c, v0);
    c.budget -= 11;
    c.f[13] = c.f[12]; CALL(0x001968F0u, 0x00195BB8u);
    c.r[v0].d[0] = ld16((reg(c, s0)));
    li(c, v0, reg(c, v0) + 1u);
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 3;
L_00195BC4:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[12] = ld32((reg(c, v0) + 5904u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 176u); CALL(0x00223580u, 0x00195BD4u);
    c.f[2] = ld32((reg(c, s0) + 192u));
    c.r[v0].sd[0] = sx(0x42C80000u);
    c.f[1] = reg(c, v0);
    li(c, a1, ld32((reg(c, s0) + 140u)));
    c.f[3] = 0u;
    li(c, a0, sp0 + 336u);
    c.r[v0].sd[0] = sx(0x41000000u);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    ld128((reg(c, a1) + 1312u) & ~15u, c.r[v0]);
    c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[0]);
    st128((sp0 + 320u) & ~15u, c.r[v0]);
    c.budget -= 16;
    c.f[12] = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[1]); CALL(0x0019D000u, 0x00195C14u);
    li(c, a0, ld32((reg(c, s0) + 140u)));
    ld128((sp0 + 336u) & ~15u, c.r[v1]);
    ld128((sp0 + 320u) & ~15u, c.r[v0]);
    li(c, a1, ld32((reg(c, a0) + 1276u)));
    st128((reg(c, a1) + 800u) & ~15u, c.r[v1]);
    li(c, a0, reg(c, a1) + 784u);
    st128((reg(c, a1) + 816u) & ~15u, c.r[v0]);
    c.budget -= 9;
    st32((reg(c, a1) + 832u), 0u); CALL(0x001597F0u, 0x00195C38u);
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[12] = ld32((reg(c, v0) + 5904u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 256u); CALL(0x00223580u, 0x00195C48u);
    c.f[0] = ld32((reg(c, s0) + 272u));
    li(c, v0, ld32((reg(c, s0) + 140u)));
    st32((reg(c, v0) + 1328u), c.f[0]);
    c.r[v0].d[0] = ld8((reg(c, s0) + 256u));
    c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 8;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00196258; } }
    li(c, v1, ld32((reg(c, s0) + 140u)));
    li(c, v0, 0u + 3u);
    st32((reg(c, v1) + 1328u), 0u);
    st32((reg(c, s0) + 416u), reg(c, v0));
    c.r[v0].d[0] = ld16((reg(c, s0)));
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 8;
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    CALL(0x00196930u, 0x00196264u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 96u));
    ld128((sp0 + 80u) & ~15u, c.r[s3]);
    c.f[25] = ld32((sp0 + 20u));
    ld128((sp0 + 64u) & ~15u, c.r[s2]);
    c.f[24] = ld32((sp0 + 16u));
    ld128((sp0 + 48u) & ~15u, c.r[s1]);
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 32u) & ~15u, c.r[s0]);
    c.f[22] = ld32((sp0 + 8u));
    c.f[21] = ld32((sp0 + 4u));
    c.f[20] = ld32((sp0));
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 768u);  c.pc = to; return true; }
L_00195C88:;
    c.budget -= 2;
    li(c, a0, 0u + 400u); CALL(0x00100590u, 0x00195C90u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, a0, reg(c, s1) + 16u);
            li(c, v0, reg(c, v0) - 11504u);
            c.budget -= 5;
            st32((reg(c, s1) + 388u), reg(c, v0)); CALL(0x00148BC0u, 0x00196728u);
            c.budget -= 2;
            li(c, a0, reg(c, s1) + 32u); CALL(0x00148BC0u, 0x00196730u);
            c.budget -= 2;
            li(c, a0, reg(c, s1) + 48u); CALL(0x00148BC0u, 0x00196738u);
            li(c, a0, reg(c, s1) + 64u);
            c.budget -= 3;
            li(c, a1, 0u + 1u); CALL(0x0014AD90u, 0x00196744u);
            c.budget -= 2;
            li(c, a0, reg(c, s1) + 368u); CALL(0x001968C0u, 0x0019674Cu);
            c.budget -= 2;
            st8((reg(c, s1) + 384u), static_cast<std::uint8_t>(0u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00195C98u | kUnwind; return true; }
        }
    }
    st32((reg(c, s0) + 580u), reg(c, s1));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s0) + 580u))); CALL(0x00189070u, 0x00195CA4u);
    c.budget -= 2;
    CALL(0x001363C0u, 0x00195CACu);
    li(c, a1, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[12] = ld32((reg(c, v0) + 21712u));
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s0) + 580u))); CALL(0x00188E40u, 0x00195CCCu);
    c.budget -= 2;
    li(c, a0, 0u + 832u); CALL(0x00100590u, 0x00195CD4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            li(c, a0, reg(c, s2) + 84u);
            li(c, v1, reg(c, s2) + 112u);
            st32((reg(c, s2) + 368u), reg(c, a0));
            li(c, v0, reg(c, s2) + 400u);
            st32((reg(c, s2)), reg(c, v1));
            li(c, s1, 0u + 1u);
            c.budget -= 8;
            st32((reg(c, s2) + 4u), reg(c, v0)); CALL(0x0013EF40u, 0x00196774u);
            li(c, a0, reg(c, s2) + 112u);
            c.budget -= 3;
            c.r[a1].d[0] = 0ull + 0ull; CALL(0x00151450u, 0x00196780u);
            li(c, a0, reg(c, s2) + 400u);
            c.budget -= 3;
            c.r[a1].d[0] = c.r[s1].d[0] + 0ull; CALL(0x00319160u, 0x0019678Cu);
            c.r[v0].sd[0] = sx(0x004C0000u);
            c.r[t1].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22352u);
            c.r[t0].sd[0] = sx(0x004C0000u);
            st32((reg(c, s2) + 80u), reg(c, v0));
            c.r[a3].sd[0] = sx(0x004C0000u);
            li(c, a2, ld32((reg(c, s2))));
            li(c, t1, reg(c, t1) - 22280u);
            li(c, t0, reg(c, t0) - 22316u);
            li(c, a3, reg(c, a3) - 22208u);
            li(c, a1, reg(c, s2) + 84u);
            li(c, v1, reg(c, s2) + 112u);
            li(c, v0, reg(c, s2) + 400u);
            li(c, a0, reg(c, s2) + 16u);
            st32((reg(c, a2) + 276u), reg(c, t1));
            li(c, a2, ld32((reg(c, s2))));
            li(c, a2, ld32((reg(c, a2) + 256u)));
            st32((reg(c, a2) + 16u), reg(c, t0));
            li(c, a2, ld32((reg(c, s2) + 4u)));
            st32((reg(c, a2) + 144u), reg(c, a3));
            li(c, a2, ld32((reg(c, s2))));
            li(c, a2, ld32((reg(c, a2) + 256u)));
            li(c, a1, reg(c, a1) - reg(c, a2));
            st32((reg(c, a2) + 20u), reg(c, a1));
            li(c, a1, ld32((reg(c, s2))));
            li(c, v1, reg(c, v1) - reg(c, a1));
            st32((reg(c, a1) + 280u), reg(c, v1));
            li(c, v1, ld32((reg(c, s2) + 4u)));
            li(c, v0, reg(c, v0) - reg(c, v1));
            st32((reg(c, v1) + 416u), reg(c, v0));
            c.budget -= 32;
            st32((reg(c, s2) + 8u), 0u); CALL(0x00327F40u, 0x0019680Cu);
            st16((reg(c, s2) + 72u), static_cast<std::uint16_t>(0u));
            st16((reg(c, s2) + 74u), static_cast<std::uint16_t>(0u));
            st8((reg(c, s2) + 76u), static_cast<std::uint8_t>(0u));
            c.budget -= 5;
            st8((reg(c, s2) + 77u), static_cast<std::uint8_t>(0u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00195CDCu | kUnwind; return true; }
        }
    }
    st32((reg(c, s0) + 576u), reg(c, s2));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s0) + 576u))); CALL(0x0015A900u, 0x00195CE8u);
    li(c, s1, ld32((reg(c, s0) + 576u)));
    c.f[12] = ld32((reg(c, gp) - 32512u));
    li(c, v0, ld32((reg(c, s1) + 8u)));
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x00195CFCu);
    li(c, a0, ld32((reg(c, s1) + 8u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x00195D10u);
    li(c, a0, ld32((reg(c, s0) + 576u)));
    c.budget -= 3;
    li(c, a1, reg(c, gp) - 32508u); CALL(0x0015A280u, 0x00195D1Cu);
    li(c, a0, ld32((reg(c, s0) + 576u)));
    li(c, t9, ld32((reg(c, a0) + 80u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 5;
    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x00195D30u);
    c.r[v0].sd[0] = sx(0x42C80000u);
    st32((reg(c, s0) + 192u), 0u);
    c.f[12] = reg(c, v0);
    li(c, v1, 0u + 1u);
    st32((reg(c, s0) + 196u), 0u);
    li(c, a0, reg(c, s0) + 176u);
    c.r[v0].sd[0] = sx(0x43480000u);
    st16((reg(c, s0) + 178u), static_cast<std::uint16_t>(reg(c, v1)));
    c.f[14] = reg(c, v0);
    c.budget -= 11;
    c.f[13] = c.f[12]; CALL(0x001968F0u, 0x00195D5Cu);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 304u), 0u);
    st32((sp0 + 316u), reg(c, v0));
    li(c, a0, sp0 + 304u);
    c.r[v0].sd[0] = sx(0x00460000u);
    st32((sp0 + 308u), 0u);
    ld128((reg(c, v0) + 23744u) & ~15u, c.r[v0]);
    st32((sp0 + 312u), 0u);
    c.budget -= 10;
    st128((sp0 + 304u) & ~15u, c.r[v0]); CALL(0x00194890u, 0x00195D84u);
    c.f[22] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 304u); CALL(0x00194880u, 0x00195D90u);
    c.f[21] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 304u); CALL(0x00194870u, 0x00195D9Cu);
    c.r[v0].sd[0] = sx(0x42740000u);
    li(c, a0, reg(c, s0) + 336u);
    c.f[15] = reg(c, v0);
    c.f[12] = c.f[22];
    c.f[13] = c.f[21];
    c.budget -= 7;
    c.f[14] = c.f[0]; CALL(0x00194720u, 0x00195DB8u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 288u), 0u);
    st32((sp0 + 300u), reg(c, v0));
    li(c, a0, sp0 + 288u);
    c.r[v0].sd[0] = sx(0x00460000u);
    st32((sp0 + 292u), 0u);
    ld128((reg(c, v0) + 23760u) & ~15u, c.r[v0]);
    st32((sp0 + 296u), 0u);
    c.budget -= 10;
    st128((sp0 + 288u) & ~15u, c.r[v0]); CALL(0x00194890u, 0x00195DE0u);
    c.f[22] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 288u); CALL(0x00194880u, 0x00195DECu);
    c.f[21] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 288u); CALL(0x00194870u, 0x00195DF8u);
    c.r[v0].sd[0] = sx(0x43480000u);
    li(c, a0, reg(c, s0) + 336u);
    c.f[15] = reg(c, v0);
    c.f[12] = c.f[22];
    c.f[13] = c.f[21];
    c.budget -= 7;
    c.f[14] = c.f[0]; CALL(0x00194720u, 0x00195E14u);
    li(c, v0, 0u + 1u);
    st16((reg(c, s0) + 338u), static_cast<std::uint16_t>(reg(c, v0)));
    li(c, v1, ld32((reg(c, s0) + 140u)));
    li(c, v0, ld32((reg(c, v1) + 1276u)));
    ld128((reg(c, v0) + 800u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 1296u) & ~15u, c.r[v0]);
    li(c, v1, ld32((reg(c, s0) + 140u)));
    li(c, v0, ld32((reg(c, v1) + 1276u)));
    ld128((reg(c, v0) + 816u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 1312u) & ~15u, c.r[v0]);
    c.r[v0].d[0] = ld16((reg(c, s0)));
    li(c, v0, reg(c, v0) + 1u);
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 13;
L_00195E48:;
    c.r[v0].sd[0] = sx(0x3E990000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;
    c.f[12] = reg(c, v0);
    c.budget -= 5;
    li(c, a0, ld32((reg(c, s0) + 580u))); CALL(0x00188AC0u, 0x00195E5Cu);
    c.f[12] = c.f[20];
    c.budget -= 3;
    li(c, a0, reg(c, s0) + 176u); CALL(0x00223580u, 0x00195E68u);
    c.f[2] = ld32((reg(c, s0) + 192u));
    c.r[v1].sd[0] = sx(0x42C80000u);
    c.f[1] = reg(c, v1);
    c.r[v0].sd[0] = sx(0xBF400000u);
    li(c, a1, ld32((reg(c, s0) + 140u)));
    c.f[0] = reg(c, v0);
    li(c, a0, sp0 + 240u);
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    ld128((reg(c, a1) + 1312u) & ~15u, c.r[v0]);
    st128((sp0 + 224u) & ~15u, c.r[v0]);
    c.budget -= 12;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]); CALL(0x0019D000u, 0x00195E98u);
    li(c, a0, ld32((reg(c, s0) + 140u)));
    ld128((sp0 + 240u) & ~15u, c.r[v1]);
    ld128((sp0 + 224u) & ~15u, c.r[v0]);
    li(c, a1, ld32((reg(c, a0) + 1276u)));
    st128((reg(c, a1) + 800u) & ~15u, c.r[v1]);
    li(c, a0, reg(c, a1) + 784u);
    st128((reg(c, a1) + 816u) & ~15u, c.r[v0]);
    c.budget -= 9;
    st32((reg(c, a1) + 832u), 0u); CALL(0x001597F0u, 0x00195EBCu);
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[12] = ld32((reg(c, v0) + 5904u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 336u); CALL(0x00223580u, 0x00195ECCu);
    li(c, a0, ld32((reg(c, s0) + 140u)));
    c.r[v0].sd[0] = sx(0x00460000u);
    ld128((reg(c, s0) + 352u) & ~15u, c.r[v1]);
    ld128((reg(c, v0) + 23792u) & ~15u, c.r[v0]);
    li(c, a1, ld32((reg(c, a0) + 1280u)));
    st128((reg(c, a1) + 800u) & ~15u, c.r[v1]);
    li(c, a0, reg(c, a1) + 784u);
    st128((reg(c, a1) + 816u) & ~15u, c.r[v0]);
    c.budget -= 10;
    st32((reg(c, a1) + 832u), 0u); CALL(0x001597F0u, 0x00195EF4u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    CALL(0x00196930u, 0x00196264u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 96u));
    ld128((sp0 + 80u) & ~15u, c.r[s3]);
    c.f[25] = ld32((sp0 + 20u));
    ld128((sp0 + 64u) & ~15u, c.r[s2]);
    c.f[24] = ld32((sp0 + 16u));
    ld128((sp0 + 48u) & ~15u, c.r[s1]);
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 32u) & ~15u, c.r[s0]);
    c.f[22] = ld32((sp0 + 8u));
    c.f[21] = ld32((sp0 + 4u));
    c.f[20] = ld32((sp0));
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 768u);  c.pc = to; return true; }
L_00195EFC:;
    st8((reg(c, s0) + 424u), static_cast<std::uint8_t>(0u));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s0) + 584u))); CALL(0x003AE680u, 0x00195F08u);
    li(c, v0, ld32((reg(c, s0) + 132u)));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, v0) + 12u))); CALL(0x0013EE30u, 0x00195F14u);
    li(c, v1, 0u + 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, a0, ld32((reg(c, s0) + 132u)));
        li(c, t9, ld32((reg(c, a0) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 44u)));
        c.budget -= 5;
        VCALL(0x00196834u);
        c.budget -= 2;
        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32534u)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00195F24u | kUnwind; return true; }
    } else {
        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32534u)));
        c.budget -= 1;
    }
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32532u)));
    c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32536u)));
    c.r[a0].d[0] = ld16((reg(c, s0) + 152u));
    st16((sp0 + 738u), static_cast<std::uint16_t>(reg(c, v1)));
    st16((sp0 + 740u), static_cast<std::uint16_t>(reg(c, v0)));
    st16((sp0 + 736u), static_cast<std::uint16_t>(reg(c, a1)));
    li(c, v1, reg(c, a0) << 1);
    li(c, v0, reg(c, v1) + sp0);
    c.r[v0].d[0] = ld16((reg(c, v0) + 736u));
    c.budget -= 11;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, a2, ld32((reg(c, s0) + 140u)));
        if (t) {
            li(c, v0, ld32((reg(c, a2) + 1332u)));
            li(c, v1, reg(c, v1) + reg(c, a0));
            li(c, v1, reg(c, v1) << 8);
            li(c, v0, reg(c, v0) + reg(c, v1));
            li(c, v0, ld32((reg(c, v0))));
            c.budget -= 7;
            li(c, a0, ld32((reg(c, v0) + 256u))); CALL(0x0013EE30u, 0x00196858u);
            c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
            c.budget -= 3;
            c.r[v0].d[0] = c.r[v0].d[0] < static_cast<std::uint64_t>(1ll) ? 1ull : 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00195F54u | kUnwind; return true; }
        } else {
            c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, ld32((reg(c, s0) + 64u)));
        li(c, a1, ld32((reg(c, s0) + 60u)));
        c.r[v0].d[0] = ld16((reg(c, s0) + 152u));
        li(c, t1, ld32((reg(c, s0) + 140u)));
        if (c.r[v0].d[0] != 0) c.r[a1].d[0] = c.r[v1].d[0];
        c.r[t0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32536u)));
        c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[a3].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32534u)));
        li(c, v1, reg(c, a0) << 1);
        c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32532u)));
        li(c, v0, reg(c, v1) + sp0);
        st16((sp0 + 728u), static_cast<std::uint16_t>(reg(c, t0)));
        st16((sp0 + 730u), static_cast<std::uint16_t>(reg(c, a3)));
        st16((sp0 + 732u), static_cast<std::uint16_t>(reg(c, a2)));
        c.r[v0].d[0] = ld16((reg(c, v0) + 728u));
        c.budget -= 17;
        if (c.r[v0].d[0] == 0ull) {
            li(c, v0, reg(c, a0) << 2);
            li(c, v0, reg(c, v0) + reg(c, t1));
            li(c, a0, ld32((reg(c, v0) + 1352u)));
            li(c, t9, ld32((reg(c, a0) + 56u)));
            li(c, t9, ld32((reg(c, t9) + 136u)));
            c.budget -= 7;
            c.r[a2].d[0] = c.r[a1].d[0] + 0ull; VCALL(0x00195FBCu);
            c.budget -= 2;
            { const bool t = 0ull == 0ull; li(c, v0, ld32((reg(c, s0) + 112u)));  if (t) { goto L_00195FE8; } }
        }
        li(c, v0, ld32((reg(c, t1) + 1332u)));
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, reg(c, v1) << 8);
        li(c, a0, reg(c, v0) + reg(c, v1));
        li(c, t9, ld32((reg(c, a0) + 12u)));
        li(c, t9, ld32((reg(c, t9) + 28u)));
        c.budget -= 8;
        VCALL(0x00195FE4u);
    }
    li(c, v0, ld32((reg(c, s0) + 112u)));
    c.budget -= 1;
L_00195FE8:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, v0) + 12u))); CALL(0x0013EE30u, 0x00195FF0u);
    li(c, v1, 0u + 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, a0, ld32((reg(c, s0) + 112u)));
        li(c, t9, ld32((reg(c, a0) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 44u)));
        c.budget -= 5;
        VCALL(0x00196010u);
    }
    c.r[s2].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 2;
    { bool again;
    do {
        li(c, v0, ld32((reg(c, s1) + 120u)));
        c.budget -= 3;
        li(c, a0, ld32((reg(c, v0) + 12u))); CALL(0x0013EE30u, 0x00196024u);
        li(c, v1, 0u + 1u);
        c.budget -= 3;
        if (c.r[v0].d[0] == c.r[v1].d[0]) {
            li(c, a0, ld32((reg(c, s1) + 120u)));
            li(c, t9, ld32((reg(c, a0) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 44u)));
            c.budget -= 5;
            VCALL(0x00196878u);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00196030u | kUnwind; return true; } goto L_00196030; } }
        }
L_00196030:;
        li(c, s2, reg(c, s2) + 1u);
        c.r[v0].d[0] = c.r[s2].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00196018u | kUnwind; return true; } }
    } while (again); }
    li(c, v0, ld32((reg(c, s0) + 576u)));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, ld32((reg(c, v0))));
        c.budget -= 3;
        li(c, a0, ld32((reg(c, v0) + 256u))); CALL(0x0013EE30u, 0x00196058u);
        li(c, v1, 0u + 1u);
        c.budget -= 3;
        if (c.r[v0].d[0] == c.r[v1].d[0]) {
            li(c, a0, ld32((reg(c, s0) + 576u)));
            li(c, t9, ld32((reg(c, a0) + 80u)));
            li(c, t9, ld32((reg(c, t9) + 20u)));
            c.budget -= 5;
            c.r[a1].d[0] = 0ull + 0ull; VCALL(0x00196078u);
        }
    }
    li(c, a0, ld32((reg(c, s0) + 580u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, a0) + 388u)));
        li(c, t9, ld32((reg(c, t9) + 12u)));
        c.budget -= 4;
        VCALL(0x00196094u);
    }
    c.r[v0].d[0] = ld16((reg(c, s0)));
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 4;
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    CALL(0x00196930u, 0x00196264u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 96u));
    ld128((sp0 + 80u) & ~15u, c.r[s3]);
    c.f[25] = ld32((sp0 + 20u));
    ld128((sp0 + 64u) & ~15u, c.r[s2]);
    c.f[24] = ld32((sp0 + 16u));
    ld128((sp0 + 48u) & ~15u, c.r[s1]);
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 32u) & ~15u, c.r[s0]);
    c.f[22] = ld32((sp0 + 8u));
    c.f[21] = ld32((sp0 + 4u));
    c.f[20] = ld32((sp0));
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 768u);  c.pc = to; return true; }
L_001960A4:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 584u))); CALL(0x003AE660u, 0x001960ACu);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, ld32((reg(c, s0) + 132u)));
        li(c, a0, ld32((reg(c, v0) + 12u)));
        li(c, t9, ld32((reg(c, a0) + 16u)));
        li(c, t9, ld32((reg(c, t9) + 24u)));
        c.budget -= 6;
        VCALL(0x001960CCu);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32534u)));
            c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32532u)));
            c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32536u)));
            c.r[a0].d[0] = ld16((reg(c, s0) + 152u));
            st16((sp0 + 722u), static_cast<std::uint16_t>(reg(c, v1)));
            st16((sp0 + 724u), static_cast<std::uint16_t>(reg(c, v0)));
            st16((sp0 + 720u), static_cast<std::uint16_t>(reg(c, a1)));
            li(c, v1, reg(c, a0) << 1);
            li(c, v0, reg(c, v1) + sp0);
            c.r[v0].d[0] = ld16((reg(c, v0) + 720u));
            c.budget -= 12;
            { const bool t = c.r[v0].d[0] != 0ull; li(c, a2, ld32((reg(c, s0) + 140u)));
                if (!t) {
                    li(c, v0, reg(c, a0) << 2);
                    li(c, v0, reg(c, v0) + reg(c, a2));
                    li(c, a0, ld32((reg(c, v0) + 1352u)));
                    li(c, t9, ld32((reg(c, a0) + 56u)));
                    li(c, t9, ld32((reg(c, t9) + 124u)));
                    c.budget -= 7;
                    VCALL(0x00196120u);
                    c.budget -= 2;
                    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                } else {
                    li(c, v0, ld32((reg(c, a2) + 1332u)));
                    li(c, v1, reg(c, v1) + reg(c, a0));
                    li(c, v1, reg(c, v1) << 8);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, a0, ld32((reg(c, v0))));
                    li(c, t9, ld32((reg(c, a0) + 276u)));
                    li(c, t9, ld32((reg(c, t9) + 28u)));
                    c.budget -= 9;
                    VCALL(0x0019614Cu);
                    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                    c.budget -= 1;
                }
            }
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                li(c, v0, ld32((reg(c, s0) + 112u)));
                li(c, a0, ld32((reg(c, v0) + 12u)));
                li(c, t9, ld32((reg(c, a0) + 16u)));
                li(c, t9, ld32((reg(c, t9) + 24u)));
                c.budget -= 6;
                VCALL(0x00196170u);
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[s3].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                    c.r[s2].d[0] = 0ull + 0ull;
                    c.r[s1].d[0] = c.r[s0].d[0] + 0ull;
                    c.budget -= 3;
                    for (;;) {
                        li(c, v0, ld32((reg(c, s1) + 120u)));
                        li(c, a0, ld32((reg(c, v0) + 12u)));
                        li(c, t9, ld32((reg(c, a0) + 16u)));
                        li(c, t9, ld32((reg(c, t9) + 24u)));
                        c.budget -= 6;
                        VCALL(0x0019619Cu);
                        c.budget -= 2;
                        if (c.r[v0].d[0] == 0ull) {
                            c.budget -= 2;
                            c.r[s3].d[0] = 0ull + 0ull;
                        } else {
                            li(c, s2, reg(c, s2) + 1u);
                            c.r[v0].d[0] = c.r[s2].sd[0] < 2ll ? 1ull : 0ull;
                            c.budget -= 4;
                            { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u); if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00196184u | kUnwind; return true; } continue; } }
                            c.budget -= 1;
                        }
                        break;
                    }
                    c.budget -= 2;
                    if (c.r[s3].d[0] != 0ull) {
                        li(c, v0, ld32((reg(c, s0) + 576u)));
                        c.budget -= 3;
                        if (c.r[v0].d[0] != 0ull) {
                            li(c, a0, ld32((reg(c, v0))));
                            li(c, t9, ld32((reg(c, a0) + 276u)));
                            li(c, t9, ld32((reg(c, t9) + 28u)));
                            c.budget -= 5;
                            VCALL(0x001961E8u);
                            c.budget -= 2;
                            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00196258; } }
                        }
                        li(c, v0, ld32((reg(c, s0) + 580u)));
                        c.budget -= 3;
                        if (c.r[v0].d[0] != 0ull) {
                            li(c, a0, ld32((reg(c, v0) + 76u)));
                            li(c, t9, ld32((reg(c, a0) + 16u)));
                            li(c, t9, ld32((reg(c, t9) + 24u)));
                            c.budget -= 5;
                            VCALL(0x00196210u);
                            c.budget -= 2;
                            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00196258; } }
                        }
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00196D20u, 0x00196220u);
                        li(c, v0, ld32((reg(c, s0) + 140u)));
                        li(c, v0, ld32((reg(c, v0) + 1280u)));
                        li(c, a0, ld32((reg(c, v0) + 560u)));
                        c.budget -= 5;
                        li(c, a1, ld32((reg(c, s0) + 64u))); CALL(0x00321AA0u, 0x00196234u);
                        li(c, v0, ld32((reg(c, s0) + 140u)));
                        li(c, v0, ld32((reg(c, v0) + 1276u)));
                        li(c, a0, ld32((reg(c, v0) + 560u)));
                        c.budget -= 5;
                        li(c, a1, ld32((reg(c, s0) + 60u))); CALL(0x00321AA0u, 0x00196248u);
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00198470u, 0x00196250u);
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00136940u, 0x00196258u);
                    }
                }
            }
        }
    }
L_00196258:;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    CALL(0x00196930u, 0x00196264u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 96u));
    ld128((sp0 + 80u) & ~15u, c.r[s3]);
    c.f[25] = ld32((sp0 + 20u));
    ld128((sp0 + 64u) & ~15u, c.r[s2]);
    c.f[24] = ld32((sp0 + 16u));
    ld128((sp0 + 48u) & ~15u, c.r[s1]);
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 32u) & ~15u, c.r[s0]);
    c.f[22] = ld32((sp0 + 8u));
    c.f[21] = ld32((sp0 + 4u));
    c.f[20] = ld32((sp0));
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 768u);  c.pc = to; return true; }
L_00196494:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.r[v1].sd[0] = sx(0x3D4C0000u);
    c.f[1] = ld32((reg(c, v0) + 5904u));
    c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
    c.f[0] = 0u;
    c.f[2] = reg(c, v1);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[4]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[3]));
    c.budget -= 11;
    { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s0) + 92u), c.f[0]);
        if (t) {
            c.budget -= 2;
            st32((reg(c, s0) + 92u), c.f[3]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x001964C0u | kUnwind; return true; }
        }
    }
    c.f[0] = ld32((reg(c, s0) + 92u));
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 480u), reg(c, v1));
    st32((sp0 + 484u), reg(c, v1));
    st32((sp0 + 488u), reg(c, v1));
    st32((sp0 + 492u), c.f[0]);
    ld128((sp0 + 480u) & ~15u, c.r[v0]);
    st128((reg(c, s0) + 464u) & ~15u, c.r[v0]);
    c.f[0] = ld32((reg(c, s0) + 92u));
    st32((sp0 + 476u), c.f[0]);
    st32((sp0 + 464u), reg(c, v1));
    st32((sp0 + 468u), reg(c, v1));
    st32((sp0 + 472u), reg(c, v1));
    li(c, a0, ld32((reg(c, s0) + 140u)));
    c.r[a1].d[0] = ld16((reg(c, s0) + 152u));
    c.budget -= 17;
    li(c, a2, sp0 + 464u); CALL(0x00198B20u, 0x00196504u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[s2].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00195490u | kUnwind; return true; } goto L_00195490; } }
L_00196514:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.r[v1].sd[0] = sx(0x3D080000u);
    c.f[1] = ld32((reg(c, v0) + 5904u));
    c.r[v1].d[0] = c.r[v1].d[0] | 34953ull;
    c.f[0] = 0u;
    c.f[2] = reg(c, v1);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[4]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[3]));
    c.budget -= 11;
    { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s0) + 136u), c.f[0]);
        if (t) {
            c.budget -= 2;
            st32((reg(c, s0) + 136u), c.f[3]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00196540u | kUnwind; return true; }
        }
    }
    li(c, v0, ld32((reg(c, s0) + 132u)));
    c.f[12] = ld32((reg(c, s0) + 136u));
    c.r[s2].d[0] = 0ull + 0ull;
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x00196554u);
    li(c, a0, ld32((reg(c, s0) + 132u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x00196568u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].sd[0] = sx(0x3D080000u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001954D8u | kUnwind; return true; } goto L_001954D8; } }
L_00196590:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00195700u | kUnwind; return true; } goto L_00195700; } }
L_001965E8:;
    c.r[a2].sd[0] = sx(0x003E0000u);
    li(c, a1, sp0 + 144u);
    li(c, a2, reg(c, a2) - 496u);
    li(c, a0, 0u + 8u);
    c.budget -= 4;
    { bool again;
    do {
        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a2))));
        li(c, a0, reg(c, a0) - 1u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a2) + 2u)));
        st16((reg(c, a1)), static_cast<std::uint16_t>(reg(c, v1)));
        st16((reg(c, a1) + 2u), static_cast<std::uint16_t>(reg(c, v0)));
        li(c, a2, reg(c, a2) + 4u);
        c.budget -= 8;
        again = c.r[a0].sd[0] > 0; li(c, a1, reg(c, a1) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001965F8u | kUnwind; return true; } }
    } while (again); }
    li(c, v0, ld32((reg(c, s0) + 140u)));
    li(c, a0, ld32((reg(c, v0) + 1268u)));
    c.budget -= 4;
    if (c.r[a0].d[0] != 0ull) {
        c.r[a1].d[0] = ld16((sp0 + 160u));
        li(c, a2, 0u + 127u);
        c.budget -= 4;
        li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x00196638u);
    }
    li(c, v0, 0u + 2u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    st32((reg(c, s0) + 416u), reg(c, v0));
    c.r[a1].d[0] = 0ull + 0ull;
    c.budget -= 6;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x00196C10u, 0x00196650u);
    li(c, v0, 0u + 100u);
    c.budget -= 3;
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v0)));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00196258u | kUnwind; return true; }
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    CALL(0x00196930u, 0x00196264u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 96u));
    ld128((sp0 + 80u) & ~15u, c.r[s3]);
    c.f[25] = ld32((sp0 + 20u));
    ld128((sp0 + 64u) & ~15u, c.r[s2]);
    c.f[24] = ld32((sp0 + 16u));
    ld128((sp0 + 48u) & ~15u, c.r[s1]);
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 32u) & ~15u, c.r[s0]);
    c.f[22] = ld32((sp0 + 8u));
    c.f[21] = ld32((sp0 + 4u));
    c.f[20] = ld32((sp0));
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 768u);  c.pc = to; return true; }
L_0019665C:;
    c.r[v0].sd[0] = sx(0x3D080000u);
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    c.r[v0].d[0] = c.r[v0].d[0] | 34953ull;
    c.f[0] = reg(c, v0);
    c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[0], c.f[20]);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 9;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s0) + 136u), c.f[0]);
        if (t) {
            c.budget -= 2;
            st32((reg(c, s0) + 136u), c.f[1]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00196680u | kUnwind; return true; }
        }
    }
    li(c, v0, ld32((reg(c, s0) + 132u)));
    c.f[12] = ld32((reg(c, s0) + 136u));
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x00196694u);
    li(c, a0, ld32((reg(c, s0) + 132u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x001966A8u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.f[0] = ld32((reg(c, s0) + 92u));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0019595Cu | kUnwind; return true; } goto L_0019595C; } }
}

// FUN_00196930: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11D2A0, 198BD0; 7 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00196930(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    c.r[v1].d[0] = ld8((reg(c, a0) + 424u));
    c.budget -= 7;
    { const bool t = c.r[v1].d[0] == 0ull; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            c.r[v0].sd[0] = sx(0x00510000u);
            li(c, t9, ld32((reg(c, s0) + 432u)));
            c.f[0] = ld32((reg(c, v0) + 5904u));
            c.r[v1].sd[0] = sx(0x3BA30000u);
            c.r[v1].d[0] = c.r[v1].d[0] | 55050ull;
            li(c, a0, reg(c, s0) + 428u);
            c.f[1] = reg(c, v1);
            li(c, t9, ld32((reg(c, t9) + 8u)));
            c.budget -= 10;
            c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); VCALL(0x00196974u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[12] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
            c.f[1] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
            c.budget -= 8;
            if (!(c.fcr31 & kFpuCondition)) {
                c.r[v0].sd[0] = sx(0x40C90000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                c.f[13] = reg(c, v0);
                c.budget -= 5;
                c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x00196B14u);
                c.r[v0].sd[0] = sx(0x40490000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                c.f[1] = reg(c, v0);
                c.budget -= 5;
                c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x001969B0u | kUnwind; return true; }
            } else {
                c.r[v0].sd[0] = sx(0xC0490000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                c.f[0] = reg(c, v0);
                fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
                c.budget -= 7;
                if ((c.fcr31 & kFpuCondition) != 0) {
                    c.r[v0].sd[0] = sx(0x40C90000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                    c.f[13] = reg(c, v0);
                    c.budget -= 5;
                    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x00196B3Cu);
                    c.r[v0].sd[0] = sx(0x40490000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                    c.f[1] = reg(c, v0);
                    c.budget -= 5;
                    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x001969B0u | kUnwind; return true; }
                }
            }
            li(c, t9, ld32((reg(c, s0) + 432u)));
            li(c, t9, ld32((reg(c, t9) + 12u)));
            c.budget -= 4;
            li(c, a0, reg(c, s0) + 428u); VCALL(0x001969C0u);
            c.r[v0].sd[0] = sx(0x00510000u);
            li(c, t9, ld32((reg(c, s0) + 440u)));
            c.f[0] = ld32((reg(c, v0) + 5904u));
            c.r[v1].sd[0] = sx(0x3B230000u);
            c.r[v1].d[0] = c.r[v1].d[0] | 55050ull;
            li(c, a0, reg(c, s0) + 436u);
            c.f[1] = reg(c, v1);
            li(c, t9, ld32((reg(c, t9) + 8u)));
            c.budget -= 10;
            c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); VCALL(0x001969E8u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[12] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
            c.f[1] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
            c.budget -= 8;
            if (!(c.fcr31 & kFpuCondition)) {
                c.r[v0].sd[0] = sx(0x40C90000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                c.f[13] = reg(c, v0);
                c.budget -= 5;
                c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x00196B64u);
                c.r[v0].sd[0] = sx(0x40490000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                c.f[1] = reg(c, v0);
                c.budget -= 5;
                c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00196A24u | kUnwind; return true; }
            } else {
                c.r[v0].sd[0] = sx(0xC0490000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                c.f[0] = reg(c, v0);
                fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
                c.budget -= 7;
                if ((c.fcr31 & kFpuCondition) != 0) {
                    c.r[v0].sd[0] = sx(0x40C90000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                    c.f[13] = reg(c, v0);
                    c.budget -= 5;
                    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x00196B8Cu);
                    c.r[v0].sd[0] = sx(0x40490000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                    c.f[1] = reg(c, v0);
                    c.budget -= 5;
                    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x00196A24u | kUnwind; return true; }
                }
            }
            li(c, t9, ld32((reg(c, s0) + 440u)));
            li(c, t9, ld32((reg(c, t9) + 12u)));
            c.budget -= 4;
            li(c, a0, reg(c, s0) + 436u); VCALL(0x00196A34u);
            c.r[v1].d[0] = ld16((reg(c, s0) + 152u));
            c.f[0] = 0u;
            li(c, v0, 0u + 1u);
            c.budget -= 5;
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                li(c, t9, ld32((reg(c, s0) + 432u)));
                li(c, t9, ld32((reg(c, t9) + 8u)));
                c.budget -= 4;
                li(c, a0, reg(c, s0) + 428u); VCALL(0x00196BB0u);
                c.budget -= 2;
                c.r[v1].d[0] = ld16((reg(c, s0) + 152u));
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00196A4Cu | kUnwind; return true; }
            } else {
                c.r[v1].d[0] = ld16((reg(c, s0) + 152u));
                c.budget -= 1;
            }
            li(c, v0, 0u + 2u);
            c.budget -= 3;
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                li(c, t9, ld32((reg(c, s0) + 440u)));
                li(c, t9, ld32((reg(c, t9) + 8u)));
                c.budget -= 4;
                li(c, a0, reg(c, s0) + 436u); VCALL(0x00196A68u);
            }
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 80u), 0u);
            st32((sp0 + 84u), 0u);
            c.f[12] = c.f[0];
            st32((sp0 + 92u), reg(c, v0));
            st32((sp0 + 88u), 0u);
            ld128((reg(c, s0) + 448u) & ~15u, c.r[v0]);
            st128((sp0 + 80u) & ~15u, c.r[v0]);
            li(c, a0, ld32((reg(c, s0) + 140u)));
            c.r[a1].d[0] = ld16((reg(c, s0) + 152u));
            c.budget -= 12;
            li(c, a2, sp0 + 80u); CALL(0x00198BD0u, 0x00196A98u);
            c.r[v1].sd[0] = sx(0x3F800000u);
            c.r[a1].d[0] = ld16((reg(c, s0) + 152u));
            c.f[0] = reg(c, v1);
            c.r[a3].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32534u)));
            c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32532u)));
            c.f[1] = 0u;
            c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32536u)));
            ld128((reg(c, s0) + 464u) & ~15u, c.r[t1]);
            li(c, t0, ld32((reg(c, s0) + 140u)));
            li(c, a0, reg(c, a1) << 1);
            st16((sp0 + 106u), static_cast<std::uint16_t>(reg(c, a3)));
            st16((sp0 + 108u), static_cast<std::uint16_t>(reg(c, a2)));
            st16((sp0 + 104u), static_cast<std::uint16_t>(reg(c, v1)));
            li(c, v1, reg(c, a0) + sp0);
            c.r[v1].d[0] = ld16((reg(c, v1) + 104u));
            c.budget -= 17;
            { const bool t = c.r[v1].d[0] == 0ull; st128((sp0 + 64u) & ~15u, c.r[t1]);
                if (t) {
                    li(c, v0, reg(c, a1) << 2);
                    st32((sp0 + 60u), c.f[0]);
                    li(c, v0, reg(c, v0) + reg(c, t0));
                    st32((sp0 + 48u), c.f[1]);
                    st32((sp0 + 52u), c.f[1]);
                    st32((sp0 + 56u), c.f[1]);
                    st128((sp0 + 48u) & ~15u, c.r[t1]);
                    li(c, a0, ld32((reg(c, v0) + 1352u)));
                    li(c, t9, ld32((reg(c, a0) + 56u)));
                    li(c, t9, ld32((reg(c, t9) + 148u)));
                    c.budget -= 12;
                    li(c, a1, sp0 + 48u); VCALL(0x00196BE8u);
                    c.budget -= 2;
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x00196AF8u | kUnwind; return true; }
                } else {
                    li(c, v1, ld32((reg(c, t0) + 1332u)));
                    li(c, a0, reg(c, a0) + reg(c, a1));
                    li(c, a0, reg(c, a0) << 8);
                    ld128((sp0 + 64u) & ~15u, c.r[a1]);
                    li(c, v1, reg(c, v1) + reg(c, a0));
                    li(c, v1, ld32((reg(c, v1) + 4u)));
                    st128((reg(c, v1) + 224u) & ~15u, c.r[a1]);
                    c.budget -= 7;
                }
            }
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 32u));
        } else {
            c.r[ra].d[0] = ld64((sp0 + 32u));
            c.budget -= 1;
        }
    }
    c.f[20] = ld32((sp0));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 112u);  c.pc = to; return true; }
}

// FUN_00196F90: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137D00, 137DB0, 3239D0, 323F00. Evidencia: traduccion. Confianza: baja.
bool vec_func_00196F90(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 256u); sp0 = reg(c, sp);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    st32((sp0 + 44u), c.f[12]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    li(c, v0, ld32((reg(c, a1) + 140u)));
    li(c, a0, sp0 + 240u);
    st32((sp0 + 208u), 0u);
    st32((sp0 + 212u), 0u);
    st32((sp0 + 216u), 0u);
    st32((sp0 + 224u), 0u);
    st32((sp0 + 228u), 0u);
    ld128((reg(c, v0) + 1312u) & ~15u, c.r[v1]);
    c.r[a1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 220u), reg(c, a1));
    st32((sp0 + 232u), 0u);
    st32((sp0 + 236u), reg(c, a1));
    ld128((reg(c, v0) + 1296u) & ~15u, c.r[v0]);
    st128((sp0 + 208u) & ~15u, c.r[v1]);
    c.f[4] = ld32((sp0 + 208u));
    c.f[2] = ld32((sp0 + 212u));
    c.f[0] = ld32((sp0 + 216u));
    st128((sp0 + 224u) & ~15u, c.r[v0]);
    c.f[5] = ld32((sp0 + 224u));
    st32((sp0 + 252u), reg(c, a1));
    c.f[3] = ld32((sp0 + 228u));
    c.f[1] = ld32((sp0 + 232u));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 240u), c.f[4]);
    st32((sp0 + 244u), c.f[2]);
    c.budget -= 34;
    st32((sp0 + 248u), c.f[0]); CALL(0x00323F00u, 0x00197018u);
    c.budget -= 2;
    li(c, a0, sp0 + 48u); CALL(0x00137DB0u, 0x00197020u);
    li(c, a0, sp0 + 48u);
    c.budget -= 3;
    li(c, a1, sp0 + 44u); CALL(0x00137D00u, 0x0019702Cu);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 112u); CALL(0x00137CA0u, 0x00197038u);
    li(c, a0, sp0 + 176u);
    li(c, a1, sp0 + 240u);
    c.budget -= 4;
    li(c, a2, sp0 + 112u); CALL(0x003239D0u, 0x00197048u);
    ld128((sp0 + 176u) & ~15u, c.r[v1]);
    c.r[a0].sd[0] = sx(0x3F800000u);
    st128((sp0 + 240u) & ~15u, c.r[v1]);
    st32((reg(c, s0)), 0u);
    st32((reg(c, s0) + 4u), 0u);
    st32((reg(c, s0) + 8u), 0u);
    st32((reg(c, s0) + 12u), reg(c, a0));
    ld128((sp0 + 240u) & ~15u, c.r[v1]);
    st128((reg(c, s0)) & ~15u, c.r[v1]);
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 256u);  c.pc = to; return true; }
}

// FUN_00197080: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1CC8C0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00197080(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
    c.r[at].d[0] = c.r[a1].d[0] < static_cast<std::uint64_t>(2ll) ? 1ull : 0ull;
    st64((sp0), c.r[ra].d[0]);
    li(c, a2, 0u + 9u);
    li(c, v1, ld32((reg(c, a0) + 148u)));
    st32((reg(c, a0) + 84u), reg(c, v1));
    li(c, a3, ld32((reg(c, a0) + 140u)));
    li(c, v1, ld32((reg(c, a3) + 1276u)));
    ld128((reg(c, v1) + 800u) & ~15u, c.r[v1]);
    st128((reg(c, a3) + 1296u) & ~15u, c.r[v1]);
    li(c, a3, ld32((reg(c, a0) + 140u)));
    li(c, v1, ld32((reg(c, a3) + 1276u)));
    ld128((reg(c, v1) + 816u) & ~15u, c.r[v1]);
    c.budget -= 15;
    { const bool t = c.r[at].d[0] != 0ull; st128((reg(c, a3) + 1312u) & ~15u, c.r[v1]);  if (t) { goto L_00197200; } }
    li(c, v1, reg(c, a1) - 2u);
    c.r[at].d[0] = c.r[v1].d[0] < static_cast<std::uint64_t>(2ll) ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[at].d[0] != 0ull) {
        li(c, v1, ld32((reg(c, a0) + 140u)));
        c.r[a3].d[0] = ld16((reg(c, v1) + 1384u));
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
        c.r[v1].d[0] = ld16((reg(c, a0) + 152u));
        c.budget -= 3;
        if (c.r[v1].d[0] == 0ull) {
            li(c, v1, ld32((reg(c, a0) + 148u)));
            c.budget -= 3;
            st32((reg(c, a0) + 160u), reg(c, v1));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00197108u | kUnwind; return true; }
        }
        li(c, a3, 0u + 1u);
        li(c, t0, ld32((reg(c, a0) + 160u)));
        li(c, t1, reg(c, a3) + 1u);
        li(c, v1, sp0 + 82u);
        li(c, a3, ld32((reg(c, a0) + 140u)));
        c.r[a3].d[0] = ld16((reg(c, a3) + 1384u));
        c.r[a3].d[0] = c.r[a3].d[0] & 1ull;
        c.r[a3].d[0] = 0ull < c.r[a3].d[0] ? 1ull : 0ull;
        c.budget -= 10;
        { const bool t = c.r[a3].d[0] != 0ull; st16((reg(c, v1)), static_cast<std::uint16_t>(reg(c, t0)));
            if (t) {
                li(c, a3, reg(c, t1) << 1);
                li(c, t0, 0u + 14u);
                li(c, a3, reg(c, a3) + sp0);
                li(c, t1, reg(c, t1) + 1u);
                c.budget -= 6;
                st16((reg(c, a3) + 80u), static_cast<std::uint16_t>(reg(c, t0)));
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00197130u | kUnwind; return true; }
            }
        }
        li(c, a3, ld32((reg(c, a0) + 140u)));
        c.r[a3].d[0] = ld16((reg(c, a3) + 1384u));
        c.r[a3].d[0] = c.r[a3].d[0] & 2ull;
        c.r[a3].d[0] = 0ull < c.r[a3].d[0] ? 1ull : 0ull;
        c.budget -= 6;
        if (c.r[a3].d[0] != 0ull) {
            li(c, a3, reg(c, t1) << 1);
            li(c, t0, 0u + 15u);
            li(c, a3, reg(c, a3) + sp0);
            li(c, t1, reg(c, t1) + 1u);
            c.budget -= 6;
            st16((reg(c, a3) + 80u), static_cast<std::uint16_t>(reg(c, t0)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00197148u | kUnwind; return true; }
        }
        li(c, a3, reg(c, t1) << 1);
        li(c, t0, ld32((reg(c, a0) + 148u)));
        c.r[t1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v1))));
        li(c, a3, reg(c, a3) + sp0);
        li(c, t2, 0u + 1u);
        st16((reg(c, a3) + 80u), static_cast<std::uint16_t>(reg(c, t1)));
        c.r[t1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 78u)));
        c.r[a3].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v1))));
        c.budget -= 10;
        { const bool t = c.r[t0].d[0] == c.r[a3].d[0]; st16((sp0 + 80u), static_cast<std::uint16_t>(reg(c, t1)));  if (t) { goto L_00197478; } }
        { bool again;
        do {
            li(c, v1, reg(c, v1) + 2u);
            li(c, t2, reg(c, t2) + 1u);
            c.r[a3].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v1))));
            c.budget -= 7;
            again = c.r[t0].d[0] != c.r[a3].d[0];
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00197170u | kUnwind; return true; } }
        } while (again); }
        c.budget -= 2;
        { const bool t = 0ull == 0ull; li(c, v1, 0u + 2u);  if (t) { goto L_0019747C; } }
    }
L_00197194:;
    li(c, v1, 0u - 1u);
    c.budget -= 3;
    if (c.r[a2].d[0] == c.r[v1].d[0]) {
        c.r[ra].d[0] = ld64((sp0));
        c.budget -= 1;
        c.budget -= 2;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 112u);  c.pc = to; return true; }
    }
    c.r[t1].sd[0] = sx(0x003E0000u);
    li(c, t0, sp0 + 16u);
    li(c, t1, reg(c, t1) - 496u);
    li(c, a3, 0u + 8u);
    c.budget -= 4;
    { bool again;
    do {
        c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, t1))));
        li(c, a3, reg(c, a3) - 1u);
        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, t1) + 2u)));
        st16((reg(c, t0)), static_cast<std::uint16_t>(reg(c, a1)));
        st16((reg(c, t0) + 2u), static_cast<std::uint16_t>(reg(c, v1)));
        li(c, t1, reg(c, t1) + 4u);
        c.budget -= 8;
        again = c.r[a3].sd[0] > 0; li(c, t0, reg(c, t0) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001971B0u | kUnwind; return true; } }
    } while (again); }
    li(c, v1, ld32((reg(c, a0) + 140u)));
    li(c, a0, ld32((reg(c, v1) + 1268u)));
    c.budget -= 4;
    if (c.r[a0].d[0] == 0ull) {
        c.r[ra].d[0] = ld64((sp0));
        c.budget -= 1;
        c.budget -= 2;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 112u);  c.pc = to; return true; }
    }
    li(c, v0, reg(c, a2) << 1);
    li(c, a3, 0u + 64u);
    li(c, v0, reg(c, v0) + sp0);
    c.r[a1].d[0] = ld16((reg(c, v0) + 16u));
    c.budget -= 6;
    li(c, a2, 0u + 127u); CALL(0x001CC8C0u, 0x001971F8u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0));
    c.budget -= 2;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 112u);  c.pc = to; return true; }
L_00197200:;
    c.r[v1].d[0] = ld16((reg(c, a0) + 152u));
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        { const bool t = 0ull == 0ull; li(c, a2, 0u - 1u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00197194u | kUnwind; return true; } goto L_00197194; } }
    }
    c.budget -= 2;
    if (c.r[a1].d[0] == 0ull) {
        li(c, v1, ld32((reg(c, a0) + 148u)));
        li(c, v1, reg(c, v1) + 1u);
        st32((reg(c, a0) + 148u), reg(c, v1));
        li(c, v1, ld32((reg(c, a0) + 148u)));
        c.r[v1].d[0] = c.r[v1].sd[0] < 14ll ? 1ull : 0ull;
        c.budget -= 7;
        { const bool t = c.r[v1].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00197240u | kUnwind; return true; } goto L_00197240; } }
        c.budget -= 2;
        st32((reg(c, a0) + 148u), 0u);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00197240u | kUnwind; return true; }
    } else {
        li(c, v1, 0u + 1u);
        c.budget -= 3;
        if (c.r[a1].d[0] == c.r[v1].d[0]) {
            li(c, v1, ld32((reg(c, a0) + 148u)));
            li(c, v1, reg(c, v1) - 1u);
            st32((reg(c, a0) + 148u), reg(c, v1));
            li(c, v1, ld32((reg(c, a0) + 148u)));
            c.budget -= 6;
            if (c.r[v1].sd[0] < 0) {
                li(c, v1, 0u + 13u);
                st32((reg(c, a0) + 148u), reg(c, v1));
                c.budget -= 2;
            }
        }
    }
L_00197240:;
    li(c, a3, ld32((reg(c, a0) + 148u)));
    li(c, v1, 0u + 1u);
    st32((reg(c, a0) + 160u), reg(c, a3));
    st8((reg(c, a0) + 89u), static_cast<std::uint8_t>(reg(c, a1)));
    c.r[a1].d[0] = ld8((reg(c, a0) + 89u));
    c.budget -= 7;
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        c.budget -= 2;
        if (c.r[a1].d[0] == 0ull) {
            li(c, a1, ld32((reg(c, a0) + 84u)));
            c.r[v1].sd[0] = sx(0x00460000u);
            li(c, v1, reg(c, v1) + 23488u);
            li(c, a1, reg(c, a1) << 1);
            li(c, v1, reg(c, v1) + reg(c, a1));
            c.r[v1].d[0] = ld16((reg(c, v1)));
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
            c.r[a1].sd[0] = sx(0x40000000u);
            c.r[v1].sd[0] = sx(0x00460000u);
            c.f[0] = reg(c, a1);
            li(c, v1, reg(c, v1) + 23520u);
            c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
            st32((reg(c, a0) + 104u), c.f[0]);
            li(c, a1, ld32((reg(c, a0) + 84u)));
            li(c, a1, reg(c, a1) << 1);
            li(c, v1, reg(c, v1) + reg(c, a1));
            c.r[v1].d[0] = ld16((reg(c, v1)));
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
            c.r[a1].sd[0] = sx(0x40000000u);
            c.r[v1].sd[0] = sx(0x00460000u);
            c.f[0] = reg(c, a1);
            li(c, v1, reg(c, v1) + 23616u);
            c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
            st32((reg(c, a0) + 100u), c.f[0]);
            li(c, a1, ld32((reg(c, a0) + 84u)));
            li(c, a1, reg(c, a1) << 2);
            li(c, v1, reg(c, v1) + reg(c, a1));
            c.f[0] = ld32((reg(c, v1)));
            st32((reg(c, a0) + 96u), c.f[0]);
            c.budget -= 11;
        }
        li(c, v1, 0u + 1u);
        c.budget -= 3;
        { const bool t = 0ull == 0ull; st8((reg(c, a0) + 88u), static_cast<std::uint8_t>(reg(c, v1)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00197194u | kUnwind; return true; } goto L_00197194; } }
    }
    li(c, a1, ld32((reg(c, a0) + 84u)));
    c.r[v1].sd[0] = sx(0x00460000u);
    li(c, v1, reg(c, v1) + 23424u);
    li(c, a1, reg(c, a1) << 1);
    li(c, v1, reg(c, v1) + reg(c, a1));
    c.r[v1].d[0] = ld16((reg(c, v1)));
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
    c.r[a1].sd[0] = sx(0x40000000u);
    c.r[v1].sd[0] = sx(0x00460000u);
    c.f[0] = reg(c, a1);
    li(c, v1, reg(c, v1) + 23456u);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
    st32((reg(c, a0) + 104u), c.f[0]);
    li(c, a1, ld32((reg(c, a0) + 84u)));
    li(c, a1, reg(c, a1) << 1);
    li(c, v1, reg(c, v1) + reg(c, a1));
    c.r[v1].d[0] = ld16((reg(c, v1)));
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
    c.r[a1].sd[0] = sx(0x40000000u);
    c.r[v1].sd[0] = sx(0x00460000u);
    c.f[0] = reg(c, a1);
    li(c, v1, reg(c, v1) + 23552u);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
    st32((reg(c, a0) + 100u), c.f[0]);
    li(c, a1, ld32((reg(c, a0) + 84u)));
    li(c, a1, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a1));
    c.f[0] = ld32((reg(c, v1)));
    c.f[0] = c.f[0] ^ fp::kSign;
    c.budget -= 13;
    st32((reg(c, a0) + 96u), c.f[0]);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00197330u | kUnwind; return true; }
    li(c, v1, 0u + 1u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st8((reg(c, a0) + 88u), static_cast<std::uint8_t>(reg(c, v1)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00197194u | kUnwind; return true; } goto L_00197194; } }
L_00197478:;
    li(c, v1, 0u + 2u);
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
    li(c, v1, 0u + 2u);
    li(c, a3, reg(c, a3) + sp0);
    c.r[a3].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 80u)));
    st32((reg(c, a0) + 148u), reg(c, a3));
    st8((reg(c, a0) + 89u), static_cast<std::uint8_t>(reg(c, a1)));
    st16((reg(c, a0) + 480u), static_cast<std::uint16_t>(0u));
    c.budget -= 9;
    { const bool t = 0ull == 0ull; st8((reg(c, a0) + 88u), static_cast<std::uint8_t>(reg(c, v1)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00197194u | kUnwind; return true; } goto L_00197194; } }
}

// FUN_001975C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 135C90, 13B1E0, 194720, 194870, 194880, 194890, 196C10, 196F90, 198EA0, 223580, 323B10; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_001975C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 464u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = 0ull + 0ull;
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    c.budget -= 12;
    c.f[20] = c.f[12]; CALL(0x00135C90u, 0x001975F0u);
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(0x0013B1E0u, 0x001975FCu);
    c.r[v1].d[0] = ld16((reg(c, s2) + 480u));
    li(c, v0, 0u + 21u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00197B18; } }
    li(c, v0, 0u + 20u);
    c.budget -= 3;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 0u + 11u);
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            li(c, v0, 0u + 10u);
            c.budget -= 3;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                c.budget -= 2;
                if (c.r[v1].d[0] != 0ull) {
                    c.budget -= 2;
                    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
                    c.budget -= 2;
                    c.r[ra].d[0] = ld64((sp0 + 64u));
                    c.f[22] = ld32((sp0 + 8u));
                    ld128((sp0 + 48u) & ~15u, c.r[s2]);
                    c.f[21] = ld32((sp0 + 4u));
                    ld128((sp0 + 32u) & ~15u, c.r[s1]);
                    c.f[20] = ld32((sp0));
                    ld128((sp0 + 16u) & ~15u, c.r[s0]);
                    c.budget -= 8;
                    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 464u);  c.pc = to; return true; }
                }
                st16((reg(c, s2) + 480u), static_cast<std::uint16_t>(reg(c, v0)));
                c.budget -= 1;
            }
            c.r[a2].d[0] = ld16((reg(c, s2) + 152u));
            c.budget -= 3;
            { const bool t = c.r[a2].d[0] != 0ull; li(c, s0, sp0 + 420u);
                if (!t) {
                    li(c, a1, ld32((reg(c, s2) + 140u)));
                    c.budget -= 3;
                    li(c, a0, sp0 + 368u); CALL(0x00198EA0u, 0x0019765Cu);
                    ld128((sp0 + 368u) & ~15u, c.r[a0]);
                    li(c, v0, 0u + 2u);
                    c.r[v1].d[0] = ld8((reg(c, s2) + 89u));
                    c.budget -= 5;
                    { const bool t = c.r[v1].d[0] != c.r[v0].d[0]; st128((sp0 + 432u) & ~15u, c.r[a0]);
                        if (!t) {
                            c.r[v0].sd[0] = sx(0xBFC90000u);
                            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                            c.f[12] = reg(c, v0);
                            c.budget -= 5;
                            li(c, a0, sp0 + 320u);
                        } else {
                            c.r[v0].sd[0] = sx(0x3FC90000u);
                            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                            c.f[12] = reg(c, v0);
                            li(c, a0, sp0 + 320u);
                            c.budget -= 4;
                        }
                    }
                    c.budget -= 2;
                    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00196F90u, 0x0019769Cu);
                    c.r[v0].sd[0] = sx(0x43FA0000u);
                    li(c, a0, sp0 + 336u);
                    c.f[12] = reg(c, v0);
                    c.budget -= 5;
                    li(c, a1, sp0 + 320u); CALL(0x00323B10u, 0x001976B0u);
                    ld128((sp0 + 336u) & ~15u, c.r[v0]);
                    c.f[0] = ld32((reg(c, gp) - 32520u));
                    st128((sp0 + 416u) & ~15u, c.r[v0]);
                    c.budget -= 5;
                    st32((reg(c, s0)), c.f[0]);
                } else {
                    li(c, a1, ld32((reg(c, s2) + 140u)));
                    c.budget -= 3;
                    li(c, a0, sp0 + 304u); CALL(0x00198EA0u, 0x001976D0u);
                    ld128((sp0 + 304u) & ~15u, c.r[a0]);
                    li(c, v0, 0u + 2u);
                    c.r[v1].d[0] = ld8((reg(c, s2) + 89u));
                    c.budget -= 5;
                    { const bool t = c.r[v1].d[0] != c.r[v0].d[0]; st128((sp0 + 432u) & ~15u, c.r[a0]);
                        if (!t) {
                            c.r[a0].d[0] = ld16((reg(c, s2) + 152u));
                            c.r[v0].sd[0] = sx(0xC3FA0000u);
                            c.f[0] = reg(c, v0);
                            c.r[v1].sd[0] = sx(0x00460000u);
                            li(c, v1, reg(c, v1) + 23680u);
                            c.r[v0].sd[0] = sx(0x3F800000u);
                            st32((sp0 + 300u), reg(c, v0));
                            c.f[4] = 0u;
                            li(c, v0, reg(c, a0) << 4);
                            li(c, v0, reg(c, v1) + reg(c, v0));
                            c.f[3] = ld32((reg(c, v0) + 8u));
                            c.f[2] = ld32((reg(c, v0) + 4u));
                            c.f[1] = ld32((reg(c, v0)));
                            c.f[3] = fp::ee::add(c.fcr31, c.f[3], c.f[4]);
                            c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[4]);
                            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                            st32((sp0 + 296u), c.f[3]);
                            st32((sp0 + 292u), c.f[2]);
                            st32((sp0 + 288u), c.f[0]);
                            ld128((sp0 + 288u) & ~15u, c.r[v0]);
                            c.budget -= 22;
                            st128((sp0 + 416u) & ~15u, c.r[v0]);
                        } else {
                            c.r[a0].d[0] = ld16((reg(c, s2) + 152u));
                            c.r[v0].sd[0] = sx(0x43FA0000u);
                            c.f[0] = reg(c, v0);
                            c.r[v1].sd[0] = sx(0x00460000u);
                            li(c, v1, reg(c, v1) + 23680u);
                            c.r[v0].sd[0] = sx(0x3F800000u);
                            st32((sp0 + 284u), reg(c, v0));
                            c.f[4] = 0u;
                            li(c, v0, reg(c, a0) << 4);
                            li(c, v0, reg(c, v1) + reg(c, v0));
                            c.f[3] = ld32((reg(c, v0) + 8u));
                            c.f[2] = ld32((reg(c, v0) + 4u));
                            c.f[1] = ld32((reg(c, v0)));
                            c.f[3] = fp::ee::add(c.fcr31, c.f[3], c.f[4]);
                            c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[4]);
                            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                            st32((sp0 + 280u), c.f[3]);
                            st32((sp0 + 276u), c.f[2]);
                            st32((sp0 + 272u), c.f[0]);
                            ld128((sp0 + 272u) & ~15u, c.r[v0]);
                            st128((sp0 + 416u) & ~15u, c.r[v0]);
                            c.budget -= 21;
                        }
                    }
                }
            }
            ld128((sp0 + 432u) & ~15u, c.r[v1]);
            c.r[a1].sd[0] = sx(0x3F800000u);
            st32((sp0 + 256u), 0u);
            li(c, a0, sp0 + 240u);
            st32((sp0 + 260u), 0u);
            st32((sp0 + 264u), 0u);
            st32((sp0 + 268u), reg(c, a1));
            ld128((sp0 + 416u) & ~15u, c.r[v0]);
            st128((sp0 + 256u) & ~15u, c.r[v1]);
            c.f[0] = ld32((sp0 + 256u));
            c.f[1] = ld32((sp0 + 260u));
            c.f[2] = ld32((sp0 + 264u));
            st32((reg(c, s2) + 512u), c.f[0]);
            st32((reg(c, s2) + 516u), c.f[1]);
            st32((reg(c, s2) + 520u), c.f[2]);
            st32((sp0 + 252u), reg(c, a1));
            st32((sp0 + 240u), 0u);
            st32((sp0 + 244u), 0u);
            st32((sp0 + 248u), 0u);
            c.budget -= 21;
            st128((sp0 + 240u) & ~15u, c.r[v0]); CALL(0x00194890u, 0x001977E4u);
            c.f[22] = c.f[0];
            c.budget -= 3;
            li(c, a0, sp0 + 240u); CALL(0x00194880u, 0x001977F0u);
            c.f[21] = c.f[0];
            c.budget -= 3;
            li(c, a0, sp0 + 240u); CALL(0x00194870u, 0x001977FCu);
            c.r[v0].sd[0] = sx(0x41700000u);
            li(c, a0, reg(c, s2) + 496u);
            c.f[15] = reg(c, v0);
            c.f[12] = c.f[22];
            c.f[13] = c.f[21];
            c.budget -= 7;
            c.f[14] = c.f[0]; CALL(0x00194720u, 0x00197818u);
            li(c, v1, 0u + 1u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            st16((reg(c, s2) + 498u), static_cast<std::uint16_t>(reg(c, v1)));
            st32((reg(c, s2) + 92u), reg(c, v0));
            c.r[v0].d[0] = ld16((reg(c, s2) + 480u));
            li(c, v0, reg(c, v0) + 1u);
            st16((reg(c, s2) + 480u), static_cast<std::uint16_t>(reg(c, v0)));
            c.budget -= 7;
        }
        li(c, a0, reg(c, s2) + 496u);
        c.budget -= 3;
        c.f[12] = c.f[20]; CALL(0x00223580u, 0x00197840u);
        c.f[1] = ld32((reg(c, s2) + 92u));
        c.r[v0].sd[0] = sx(0x3D880000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 34953ull;
        c.f[0] = 0u;
        c.f[2] = reg(c, v0);
        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.f[1] = fp::ee::msub(c.fcr31, c.facc, c.f[2], c.f[20]);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 10;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s2) + 92u), c.f[1]);
            if (t) {
                c.budget -= 2;
                st32((reg(c, s2) + 92u), c.f[0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00197868u | kUnwind; return true; }
            }
        }
        ld128((reg(c, s2) + 512u) & ~15u, c.r[v1]);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 224u), reg(c, v0));
        st32((sp0 + 228u), reg(c, v0));
        st32((sp0 + 232u), reg(c, v0));
        st128((reg(c, s2) + 448u) & ~15u, c.r[v1]);
        c.f[0] = ld32((reg(c, s2) + 92u));
        st32((sp0 + 236u), c.f[0]);
        ld128((sp0 + 224u) & ~15u, c.r[v0]);
        st128((reg(c, s2) + 464u) & ~15u, c.r[v0]);
        c.r[v0].d[0] = ld8((reg(c, s2) + 496u));
        c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
        c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
        c.budget -= 15;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 1;
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 64u));
            c.f[22] = ld32((sp0 + 8u));
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            c.f[21] = ld32((sp0 + 4u));
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            c.f[20] = ld32((sp0));
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 8;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 464u);  c.pc = to; return true; }
        }
        li(c, v1, ld32((reg(c, s2) + 64u)));
        li(c, a1, ld32((reg(c, s2) + 60u)));
        c.r[v0].d[0] = ld16((reg(c, s2) + 152u));
        li(c, t1, ld32((reg(c, s2) + 140u)));
        if (c.r[v0].d[0] != 0) c.r[a1].d[0] = c.r[v1].d[0];
        c.r[t0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32536u)));
        c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[a3].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32534u)));
        li(c, v1, reg(c, a0) << 1);
        c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32532u)));
        li(c, v0, reg(c, v1) + sp0);
        st16((sp0 + 456u), static_cast<std::uint16_t>(reg(c, t0)));
        st16((sp0 + 458u), static_cast<std::uint16_t>(reg(c, a3)));
        st16((sp0 + 460u), static_cast<std::uint16_t>(reg(c, a2)));
        c.r[v0].d[0] = ld16((reg(c, v0) + 456u));
        c.budget -= 17;
        if (c.r[v0].d[0] == 0ull) {
            li(c, v0, reg(c, a0) << 2);
            li(c, v0, reg(c, v0) + reg(c, t1));
            li(c, a0, ld32((reg(c, v0) + 1352u)));
            li(c, t9, ld32((reg(c, a0) + 56u)));
            li(c, t9, ld32((reg(c, t9) + 136u)));
            c.budget -= 7;
            c.r[a2].d[0] = c.r[a1].d[0] + 0ull; VCALL(0x00197904u);
            c.budget -= 2;
            st32((reg(c, s2) + 92u), 0u);
        } else {
            li(c, v0, ld32((reg(c, t1) + 1332u)));
            li(c, v1, reg(c, v1) + reg(c, a0));
            li(c, v1, reg(c, v1) << 8);
            li(c, a0, reg(c, v0) + reg(c, v1));
            li(c, t9, ld32((reg(c, a0) + 12u)));
            li(c, t9, ld32((reg(c, t9) + 28u)));
            c.budget -= 8;
            VCALL(0x0019792Cu);
            st32((reg(c, s2) + 92u), 0u);
            c.budget -= 1;
        }
        li(c, v0, 0u + 20u);
        c.budget -= 3;
        st16((reg(c, s2) + 480u), static_cast<std::uint16_t>(reg(c, v0)));
        c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
        c.budget -= 1;
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 64u));
        c.f[22] = ld32((sp0 + 8u));
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        c.f[21] = ld32((sp0 + 4u));
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        c.f[20] = ld32((sp0));
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 8;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 464u);  c.pc = to; return true; }
    }
    li(c, v1, ld32((reg(c, s2) + 148u)));
    li(c, v0, 0u + 14u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; li(c, s0, sp0 + 404u);
        if (t) {
            li(c, v0, 0u + 2u);
            c.budget -= 3;
            st16((reg(c, s2) + 152u), static_cast<std::uint16_t>(reg(c, v0)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00197968u | kUnwind; return true; }
        } else {
            li(c, v0, 0u + 15u);
            c.budget -= 3;
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                li(c, v0, 0u + 1u);
                c.budget -= 3;
                st16((reg(c, s2) + 152u), static_cast<std::uint16_t>(reg(c, v0)));
            } else {
                st16((reg(c, s2) + 152u), static_cast<std::uint16_t>(0u));
                c.budget -= 1;
            }
        }
    }
    li(c, v1, ld32((reg(c, s2) + 64u)));
    li(c, a1, ld32((reg(c, s2) + 60u)));
    c.r[v0].d[0] = ld16((reg(c, s2) + 152u));
    li(c, t1, ld32((reg(c, s2) + 140u)));
    if (c.r[v0].d[0] != 0) c.r[a1].d[0] = c.r[v1].d[0];
    c.r[t0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32536u)));
    c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[a3].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32534u)));
    li(c, v1, reg(c, a0) << 1);
    c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32532u)));
    li(c, v0, reg(c, v1) + sp0);
    st16((sp0 + 448u), static_cast<std::uint16_t>(reg(c, t0)));
    st16((sp0 + 450u), static_cast<std::uint16_t>(reg(c, a3)));
    st16((sp0 + 452u), static_cast<std::uint16_t>(reg(c, a2)));
    c.r[v0].d[0] = ld16((reg(c, v0) + 448u));
    c.budget -= 17;
    if (c.r[v0].d[0] == 0ull) {
        li(c, v0, reg(c, a0) << 2);
        li(c, v0, reg(c, v0) + reg(c, t1));
        li(c, a0, ld32((reg(c, v0) + 1352u)));
        li(c, t9, ld32((reg(c, a0) + 56u)));
        li(c, t9, ld32((reg(c, t9) + 128u)));
        c.budget -= 7;
        c.r[a2].d[0] = c.r[a1].d[0] + 0ull; VCALL(0x001979C8u);
        c.budget -= 2;
        c.r[v0].d[0] = ld16((reg(c, s2) + 152u));
    } else {
        li(c, v0, ld32((reg(c, t1) + 1332u)));
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, reg(c, v1) << 8);
        li(c, a0, reg(c, v0) + reg(c, v1));
        li(c, t9, ld32((reg(c, a0) + 12u)));
        li(c, t9, ld32((reg(c, t9) + 24u)));
        c.budget -= 8;
        c.r[a2].d[0] = 0ull + 0ull; VCALL(0x001979F0u);
        c.r[v0].d[0] = ld16((reg(c, s2) + 152u));
        c.budget -= 1;
    }
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00197C08; } }
    c.r[v1].d[0] = ld8((reg(c, s2) + 89u));
    li(c, v0, 0u + 2u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].sd[0] = sx(0x3FC90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[12] = reg(c, v0);
        c.budget -= 5;
        li(c, a0, sp0 + 176u);
    } else {
        c.r[v0].sd[0] = sx(0xBFC90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[12] = reg(c, v0);
        li(c, a0, sp0 + 176u);
        c.budget -= 4;
    }
    c.budget -= 2;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00196F90u, 0x00197A38u);
    c.r[v0].sd[0] = sx(0x43FA0000u);
    li(c, a0, sp0 + 192u);
    c.f[12] = reg(c, v0);
    c.budget -= 5;
    li(c, a1, sp0 + 176u); CALL(0x00323B10u, 0x00197A4Cu);
    c.r[v0].sd[0] = sx(0x3F800000u);
    ld128((sp0 + 192u) & ~15u, c.r[v1]);
    st32((sp0 + 160u), 0u);
    c.f[0] = ld32((reg(c, gp) - 32516u));
    st32((sp0 + 172u), reg(c, v0));
    st32((sp0 + 164u), 0u);
    st32((sp0 + 168u), 0u);
    ld128((sp0 + 160u) & ~15u, c.r[v0]);
    st128((sp0 + 400u) & ~15u, c.r[v1]);
    st32((reg(c, s0)), c.f[0]);
    st128((sp0 + 384u) & ~15u, c.r[v0]);
    c.budget -= 11;
L_00197A78:;
    ld128((sp0 + 400u) & ~15u, c.r[v1]);
    c.r[a1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 112u), 0u);
    li(c, a0, sp0 + 96u);
    st32((sp0 + 116u), 0u);
    st32((sp0 + 120u), 0u);
    st32((sp0 + 124u), reg(c, a1));
    ld128((sp0 + 384u) & ~15u, c.r[v0]);
    st128((sp0 + 112u) & ~15u, c.r[v1]);
    c.f[0] = ld32((sp0 + 112u));
    c.f[1] = ld32((sp0 + 116u));
    c.f[2] = ld32((sp0 + 120u));
    st32((reg(c, s2) + 512u), c.f[0]);
    st32((reg(c, s2) + 516u), c.f[1]);
    st32((reg(c, s2) + 520u), c.f[2]);
    st32((sp0 + 108u), reg(c, a1));
    st32((sp0 + 96u), 0u);
    st32((sp0 + 100u), 0u);
    st32((sp0 + 104u), 0u);
    c.budget -= 21;
    st128((sp0 + 96u) & ~15u, c.r[v0]); CALL(0x00194890u, 0x00197ACCu);
    c.f[22] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 96u); CALL(0x00194880u, 0x00197AD8u);
    c.f[21] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 96u); CALL(0x00194870u, 0x00197AE4u);
    c.r[v0].sd[0] = sx(0x41700000u);
    li(c, a0, reg(c, s2) + 496u);
    c.f[15] = reg(c, v0);
    c.f[12] = c.f[22];
    c.f[13] = c.f[21];
    c.budget -= 7;
    c.f[14] = c.f[0]; CALL(0x00194720u, 0x00197B00u);
    li(c, v0, 0u + 2u);
    st16((reg(c, s2) + 498u), static_cast<std::uint16_t>(reg(c, v0)));
    st32((reg(c, s2) + 92u), 0u);
    c.r[v0].d[0] = ld16((reg(c, s2) + 480u));
    li(c, v0, reg(c, v0) + 1u);
    st16((reg(c, s2) + 480u), static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 6;
L_00197B18:;
    li(c, a0, reg(c, s2) + 496u);
    c.budget -= 3;
    c.f[12] = c.f[20]; CALL(0x00223580u, 0x00197B24u);
    c.f[2] = ld32((reg(c, s2) + 92u));
    c.r[v1].sd[0] = sx(0x3D880000u);
    c.r[v1].d[0] = c.r[v1].d[0] | 34953ull;
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[1] = 0u;
    c.f[3] = reg(c, v1);
    c.f[0] = reg(c, v0);
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[20]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 13;
    { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s2) + 92u), c.f[1]);
        if (t) {
            c.budget -= 2;
            st32((reg(c, s2) + 92u), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00197B58u | kUnwind; return true; }
        }
    }
    ld128((reg(c, s2) + 512u) & ~15u, c.r[v1]);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 80u), reg(c, v0));
    st32((sp0 + 84u), reg(c, v0));
    st32((sp0 + 88u), reg(c, v0));
    st128((reg(c, s2) + 448u) & ~15u, c.r[v1]);
    c.f[0] = ld32((reg(c, s2) + 92u));
    st32((sp0 + 92u), c.f[0]);
    ld128((sp0 + 80u) & ~15u, c.r[v0]);
    st128((reg(c, s2) + 464u) & ~15u, c.r[v0]);
    c.r[v0].d[0] = ld8((reg(c, s2) + 496u));
    c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 15;
    if (c.r[v0].d[0] == 0ull) {
        li(c, v0, ld32((reg(c, s2) + 148u)));
        li(c, v0, reg(c, v0) - 14u);
        c.r[at].d[0] = c.r[v0].d[0] < static_cast<std::uint64_t>(2ll) ? 1ull : 0ull;
        c.budget -= 5;
        if (c.r[at].d[0] != 0ull) {
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.r[a1].d[0] = 0ull + 0ull;
            c.budget -= 4;
            li(c, a2, 0u + 1u); CALL(0x00196C10u, 0x00197BB8u);
            c.budget -= 2;
            c.r[v0].sd[0] = sx(0x3F800000u);
        } else {
            li(c, a1, 0u + 1u);
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.budget -= 4;
            c.r[a2].d[0] = c.r[a1].d[0] + 0ull; CALL(0x00196C10u, 0x00197BD0u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.budget -= 1;
        }
        c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        st32((reg(c, s2) + 92u), reg(c, v0));
        c.r[v0].d[0] = ld16((reg(c, s2) + 480u));
        li(c, v0, reg(c, v0) + 1u);
        st16((reg(c, s2) + 480u), static_cast<std::uint16_t>(reg(c, v0)));
        c.budget -= 5;
    }
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 8;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 464u);  c.pc = to; return true; }
L_00197C08:;
    li(c, v1, reg(c, v0) << 4);
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, v0, reg(c, v0) + 23680u);
    li(c, a1, reg(c, v0) + reg(c, v1));
    ld128((reg(c, a1)) & ~15u, c.r[a0]);
    li(c, v0, 0u + 2u);
    c.r[v1].d[0] = ld8((reg(c, s2) + 89u));
    c.budget -= 9;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0]; st128((sp0 + 384u) & ~15u, c.r[a0]);
        if (!t) {
            c.f[3] = ld32((reg(c, a1) + 8u));
            c.r[v0].sd[0] = sx(0x43FA0000u);
            c.f[2] = ld32((reg(c, a1) + 4u));
            c.f[1] = ld32((reg(c, a1)));
            c.f[0] = reg(c, v0);
            c.f[4] = 0u;
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.f[3] = fp::ee::add(c.fcr31, c.f[3], c.f[4]);
            st32((sp0 + 156u), reg(c, v0));
            c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[4]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            st32((sp0 + 152u), c.f[3]);
            st32((sp0 + 148u), c.f[2]);
            st32((sp0 + 144u), c.f[0]);
            ld128((sp0 + 144u) & ~15u, c.r[v0]);
            c.budget -= 17;
            { const bool t = 0ull == 0ull; st128((sp0 + 400u) & ~15u, c.r[v0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00197A78u | kUnwind; return true; } goto L_00197A78; } }
        }
    }
    c.f[3] = ld32((reg(c, a1) + 8u));
    c.r[v0].sd[0] = sx(0xC3FA0000u);
    c.f[2] = ld32((reg(c, a1) + 4u));
    c.f[1] = ld32((reg(c, a1)));
    c.f[0] = reg(c, v0);
    c.f[4] = 0u;
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[3] = fp::ee::add(c.fcr31, c.f[3], c.f[4]);
    st32((sp0 + 140u), reg(c, v0));
    c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[4]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 136u), c.f[3]);
    st32((sp0 + 132u), c.f[2]);
    st32((sp0 + 128u), c.f[0]);
    ld128((sp0 + 128u) & ~15u, c.r[v0]);
    c.budget -= 17;
    { const bool t = 0ull == 0ull; st128((sp0 + 400u) & ~15u, c.r[v0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00197A78u | kUnwind; return true; } goto L_00197A78; } }
}

// FUN_00198780: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11D2A0; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00198780(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    li(c, v0, 0u + 14u);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    st32((reg(c, a0) + 140u), reg(c, a1));
    li(c, v1, ld32((reg(c, a0) + 140u)));
    li(c, v1, ld32((reg(c, v1) + 1372u)));
    st32((reg(c, a0) + 148u), reg(c, v1));
    st32((reg(c, a0) + 156u), reg(c, v1));
    li(c, v1, ld32((reg(c, a0) + 140u)));
    li(c, v1, ld32((reg(c, v1) + 1376u)));
    st32((reg(c, a0) + 160u), reg(c, v1));
    st32((reg(c, a0) + 84u), reg(c, v1));
    li(c, v1, ld32((reg(c, a0) + 148u)));
    c.budget -= 16;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (t) {
            li(c, v0, 0u + 2u);
            c.budget -= 3;
            st16((reg(c, s0) + 152u), static_cast<std::uint16_t>(reg(c, v0)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x001987D4u | kUnwind; return true; }
        } else {
            li(c, v0, 0u + 15u);
            c.budget -= 3;
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                li(c, v0, 0u + 1u);
                c.budget -= 3;
                st16((reg(c, s0) + 152u), static_cast<std::uint16_t>(reg(c, v0)));
                if (c.budget < 0 && preempt(c)) { c.pc = 0x001987D4u | kUnwind; return true; }
            } else {
                st32((reg(c, s0) + 160u), reg(c, v1));
                st16((reg(c, s0) + 152u), static_cast<std::uint16_t>(0u));
                c.budget -= 2;
            }
        }
    }
    c.r[a1].d[0] = ld16((reg(c, s0) + 152u));
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.r[a0].sd[0] = sx(0x00460000u);
    c.f[1] = reg(c, v0);
    li(c, a0, reg(c, a0) + 23680u);
    li(c, v1, 0u - 1u);
    li(c, v0, reg(c, a1) << 4);
    li(c, v0, reg(c, a0) + reg(c, v0));
    ld128((reg(c, v0)) & ~15u, c.r[v0]);
    st128((reg(c, s0) + 448u) & ~15u, c.r[v0]);
    st32((reg(c, s0) + 164u), reg(c, v1));
    c.f[12] = ld32((reg(c, gp) - 32528u));
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 16;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x001988DCu);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00198830u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x00198904u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00198830u | kUnwind; return true; }
        }
    }
    li(c, t9, ld32((reg(c, s0) + 432u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 428u); VCALL(0x00198840u);
    c.f[12] = ld32((reg(c, gp) - 32524u));
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x0019892Cu);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0019887Cu | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x00198954u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0019887Cu | kUnwind; return true; }
        }
    }
    li(c, t9, ld32((reg(c, s0) + 440u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 436u); VCALL(0x0019888Cu);
    st32((sp0 + 32u), 0u);
    st32((sp0 + 36u), 0u);
    st32((sp0 + 40u), 0u);
    st32((sp0 + 44u), 0u);
    ld128((sp0 + 32u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 464u) & ~15u, c.r[v1]);
    st8((reg(c, s0) + 424u), static_cast<std::uint8_t>(0u));
    c.budget -= 9;
    st32((reg(c, s0) + 416u), 0u);
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 48u);  c.pc = to; return true; }
}

// FUN_00198B20: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00198B20(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    c.r[a3].d[0] = c.r[a1].d[0] & 65535ull;
    st64((sp0), c.r[ra].d[0]);
    li(c, a1, reg(c, a3) << 1);
    c.r[t2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32536u)));
    li(c, v1, reg(c, a1) + sp0);
    c.r[t1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32534u)));
    c.r[t0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32532u)));
    st16((sp0 + 40u), static_cast<std::uint16_t>(reg(c, t2)));
    st16((sp0 + 42u), static_cast<std::uint16_t>(reg(c, t1)));
    st16((sp0 + 44u), static_cast<std::uint16_t>(reg(c, t0)));
    c.r[v1].d[0] = ld16((reg(c, v1) + 40u));
    c.budget -= 14;
    if (c.r[v1].d[0] == 0ull) {
        ld128((reg(c, a2)) & ~15u, c.r[v1]);
        li(c, v0, reg(c, a3) << 2);
        li(c, v0, reg(c, v0) + reg(c, a0));
        st32((sp0 + 16u), 0u);
        c.r[a0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 20u), 0u);
        st32((sp0 + 28u), reg(c, a0));
        st32((sp0 + 24u), 0u);
        st128((sp0 + 16u) & ~15u, c.r[v1]);
        li(c, a0, ld32((reg(c, v0) + 1352u)));
        li(c, t9, ld32((reg(c, a0) + 56u)));
        li(c, t9, ld32((reg(c, t9) + 148u)));
        c.budget -= 14;
        li(c, a1, sp0 + 16u); VCALL(0x00198BB4u);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00198B74u | kUnwind; return true; }
    } else {
        li(c, v1, reg(c, a1) + reg(c, a3));
        ld128((reg(c, a2)) & ~15u, c.r[a2]);
        li(c, a1, reg(c, v1) << 8);
        li(c, v1, ld32((reg(c, a0) + 1332u)));
        li(c, v1, reg(c, v1) + reg(c, a1));
        li(c, v1, ld32((reg(c, v1) + 4u)));
        st128((reg(c, v1) + 224u) & ~15u, c.r[a2]);
        c.budget -= 7;
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0));
    c.budget -= 2;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 48u);  c.pc = to; return true; }
}

// FUN_00198BD0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 159920, 17BD90, 198E10, 198E70, 3189D0, 3229D0, 322CE0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00198BD0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 448u); sp0 = reg(c, sp);
    st64((sp0 + 80u), c.r[ra].d[0]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a2].d[0] + 0ull;
    st32((sp0), c.f[20]);
    li(c, a0, sp0 + 368u);
    c.budget -= 13;
    c.f[20] = c.f[12]; CALL(0x00322CE0u, 0x00198C04u);
    c.r[v0].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 29096u)));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].sd[0] = sx(0x00460000u);
        c.r[v1].sd[0] = sx(0x00460000u);
        st32((reg(c, v0) + 23248u), 0u);
        c.r[a0].sd[0] = sx(0x3F800000u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32((reg(c, v1) + 23252u), 0u);
        st32((reg(c, v0) + 23256u), 0u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32((reg(c, v0) + 23260u), reg(c, a0));
        c.r[v0].sd[0] = sx(0x00460000u);
        st32((reg(c, v0) + 23264u), 0u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32((reg(c, v0) + 23268u), 0u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32((reg(c, v0) + 23272u), 0u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32((reg(c, v0) + 23276u), reg(c, a0));
        c.r[v0].sd[0] = sx(0xBE4C0000u);
        c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;
        c.r[v0].sd[0] = sx(0x00460000u);
        st32((reg(c, v0) + 23280u), reg(c, v1));
        c.r[v0].sd[0] = sx(0x00460000u);
        st32((reg(c, v0) + 23284u), 0u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32((reg(c, v0) + 23288u), 0u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32((reg(c, v0) + 23292u), reg(c, a0));
        li(c, v0, 0u + 1u);
        c.budget -= 30;
        st8((reg(c, gp) - 29096u), static_cast<std::uint8_t>(reg(c, v0)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00198C10u | kUnwind; return true; }
    }
    c.budget -= 2;
    li(c, a0, sp0 + 288u); CALL(0x0017BD90u, 0x00198C18u);
    c.budget -= 2;
    li(c, a0, sp0 + 288u); CALL(0x00198E70u, 0x00198C20u);
    c.r[s0].d[0] = c.r[s2].d[0] & 65535ull;
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, v0, reg(c, v0) + 23248u);
    li(c, v1, reg(c, s0) << 4);
    li(c, a0, sp0 + 288u);
    c.budget -= 7;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x003229D0u, 0x00198C3Cu);
    li(c, a0, sp0 + 224u);
    li(c, a1, sp0 + 288u);
    c.budget -= 4;
    li(c, a2, sp0 + 368u); CALL(0x00198E10u, 0x00198C4Cu);
    li(c, a0, sp0 + 368u);
    c.budget -= 3;
    li(c, a1, sp0 + 224u); CALL(0x00159920u, 0x00198C58u);
    c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x3F800000u);
        li(c, a0, sp0 + 160u);
        st32((sp0 + 364u), reg(c, v0));
        st32((sp0 + 356u), c.f[20]);
        st32((sp0 + 352u), 0u);
        c.budget -= 7;
        st32((sp0 + 360u), 0u); CALL(0x0017BD90u, 0x00198DB0u);
        c.budget -= 2;
        li(c, a0, sp0 + 160u); CALL(0x00198E70u, 0x00198DB8u);
        li(c, a0, sp0 + 160u);
        c.budget -= 3;
        li(c, a1, sp0 + 352u); CALL(0x003229D0u, 0x00198DC4u);
        li(c, a0, sp0 + 96u);
        li(c, a1, sp0 + 160u);
        c.budget -= 4;
        li(c, a2, sp0 + 368u); CALL(0x00198E10u, 0x00198DD4u);
        li(c, a0, sp0 + 368u);
        c.budget -= 3;
        li(c, a1, sp0 + 96u); CALL(0x00159920u, 0x00198DE0u);
        c.budget -= 2;
        c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32536u)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00198C68u | kUnwind; return true; }
    } else {
        c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32536u)));
        c.budget -= 1;
    }
    li(c, v1, reg(c, s0) << 1);
    c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32534u)));
    li(c, v0, reg(c, v1) + sp0);
    c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32532u)));
    st16((sp0 + 440u), static_cast<std::uint16_t>(reg(c, a2)));
    st16((sp0 + 442u), static_cast<std::uint16_t>(reg(c, a1)));
    st16((sp0 + 444u), static_cast<std::uint16_t>(reg(c, a0)));
    c.r[v0].d[0] = ld16((reg(c, v0) + 440u));
    c.budget -= 10;
    if (c.r[v0].d[0] == 0ull) {
        ld128((reg(c, s1)) & ~15u, c.r[a0]);
        li(c, v0, reg(c, s0) << 2);
        li(c, v1, reg(c, v0) + reg(c, s3));
        ld128((sp0 + 368u) & ~15u, c.r[v0]);
        st128((sp0 + 416u) & ~15u, c.r[a0]);
        li(c, v1, ld32((reg(c, v1) + 1352u)));
        st128((reg(c, v1) + 64u) & ~15u, c.r[v0]);
        li(c, a0, reg(c, v1) + 64u);
        ld128((sp0 + 384u) & ~15u, c.r[v0]);
        st128((reg(c, v1) + 80u) & ~15u, c.r[v0]);
        ld128((sp0 + 400u) & ~15u, c.r[v0]);
        st128((reg(c, v1) + 96u) & ~15u, c.r[v0]);
        ld128((sp0 + 416u) & ~15u, c.r[v0]);
        c.budget -= 15;
        st128((reg(c, v1) + 112u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x00198CCCu);
        c.budget -= 2;
    } else {
        li(c, v0, reg(c, v1) + reg(c, s0));
        ld128((reg(c, s1)) & ~15u, c.r[v1]);
        li(c, a0, reg(c, v0) << 8);
        ld128((sp0 + 368u) & ~15u, c.r[v0]);
        st128((sp0 + 416u) & ~15u, c.r[v1]);
        li(c, v1, ld32((reg(c, s3) + 1332u)));
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, a0, ld32((reg(c, v1) + 4u)));
        st128((reg(c, a0)) & ~15u, c.r[v0]);
        ld128((sp0 + 384u) & ~15u, c.r[v0]);
        st128((reg(c, a0) + 16u) & ~15u, c.r[v0]);
        ld128((sp0 + 400u) & ~15u, c.r[v0]);
        st128((reg(c, a0) + 32u) & ~15u, c.r[v0]);
        ld128((sp0 + 416u) & ~15u, c.r[v0]);
        c.budget -= 16;
        st128((reg(c, a0) + 48u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x00198D14u);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
}

// FUN_00198EA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 322CE0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00198EA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 176u); sp0 = reg(c, sp);
    c.r[a2].d[0] = c.r[a2].d[0] & 65535ull;
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[t1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32536u)));
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    c.r[t0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32534u)));
    li(c, a0, reg(c, a2) << 1);
    c.r[a3].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 32532u)));
    li(c, v1, reg(c, a0) + sp0);
    st16((sp0 + 168u), static_cast<std::uint16_t>(reg(c, t1)));
    st16((sp0 + 170u), static_cast<std::uint16_t>(reg(c, t0)));
    st16((sp0 + 172u), static_cast<std::uint16_t>(reg(c, a3)));
    c.r[v1].d[0] = ld16((reg(c, v1) + 168u));
    c.budget -= 17;
    if (c.r[v1].d[0] == 0ull) {
        li(c, v0, reg(c, a2) << 2);
        li(c, a0, sp0 + 64u);
        li(c, v0, reg(c, v0) + reg(c, a1));
        li(c, v0, ld32((reg(c, v0) + 1352u)));
        c.budget -= 6;
        li(c, s1, reg(c, v0) + 64u); CALL(0x00322CE0u, 0x00198F38u);
        ld128((reg(c, s1)) & ~15u, c.r[v1]);
        li(c, a0, sp0 + 64u);
        st128((reg(c, a0)) & ~15u, c.r[v1]);
        ld128((reg(c, s1) + 16u) & ~15u, c.r[v1]);
        st128((reg(c, a0) + 16u) & ~15u, c.r[v1]);
        ld128((reg(c, s1) + 32u) & ~15u, c.r[v1]);
        st128((reg(c, a0) + 32u) & ~15u, c.r[v1]);
        ld128((reg(c, s1) + 48u) & ~15u, c.r[v1]);
        st128((reg(c, a0) + 48u) & ~15u, c.r[v1]);
        ld128((sp0 + 112u) & ~15u, c.r[v1]);
        c.budget -= 12;
        st128((sp0 + 144u) & ~15u, c.r[v1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00198F00u | kUnwind; return true; }
    } else {
        li(c, v1, ld32((reg(c, a1) + 1332u)));
        li(c, a0, reg(c, a0) + reg(c, a2));
        li(c, a0, reg(c, a0) << 8);
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, ld32((reg(c, v1) + 4u)));
        ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
        st128((sp0 + 144u) & ~15u, c.r[v1]);
        c.budget -= 7;
    }
    st32((reg(c, s0)), 0u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((reg(c, s0) + 4u), 0u);
    st32((reg(c, s0) + 8u), 0u);
    st32((reg(c, s0) + 12u), reg(c, v1));
    ld128((sp0 + 144u) & ~15u, c.r[v1]);
    c.budget -= 8;
    st128((reg(c, s0)) & ~15u, c.r[v1]);
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 176u);  c.pc = to; return true; }
}

// FUN_0019AB10: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100270, 100380, 100400, 100480, 100590, 1022A0, 1363C0, 136940, 136ED0, 137320, 13D0A0, 14AC40, 14AD90, 14CD50, 14D5C0, 14D7B0, 14D940, 153FE0, 154110, 154CD0, 154D40, 158B80, 158BA0, 1597F0, 15E640, 15E800, 15E850, 15E9E0, 163F60, 188A10, 188AC0, 188F20, 189000, 189070, 1892C0, 19C5E0, 19CB60, 19D000, 1CC980, 1CCB90, 1CCFA0, 1CE930, 1CEA60, 1CF210, 1CF3B0, 1CF5B0, 25D510, 2B7680, 3526C0, 3526F0, 362350, 362360, 362D40, 3BD460, 3BD470, 3BD480; 59 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool character_select_update_0019AB10(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 432u); sp0 = reg(c, sp);
    st64((sp0 + 144u), c.r[ra].d[0]);
    st128((sp0 + 128u) & ~15u, c.r[s8]);
    st128((sp0 + 112u) & ~15u, c.r[s7]);
    st128((sp0 + 96u) & ~15u, c.r[s6]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[v1].d[0] = ld16((reg(c, a0)));
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    li(c, a0, 0u + 404u);
    c.budget -= 16;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019BE5C; } }
    li(c, a0, 0u + 403u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019BE4C; } }
    li(c, a0, 0u + 402u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019BE4C; } }
    li(c, a0, 0u + 401u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019BDD0; } }
    li(c, a0, 0u + 400u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        li(c, a0, ld32((reg(c, s0) + 60u)));
        c.budget -= 3;
        { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_0019BED0; } }
        li(c, v1, 0u + 1000u);
        st16((reg(c, a0)), static_cast<std::uint16_t>(reg(c, v1)));
        c.r[v1].d[0] = ld16((reg(c, s0)));
        li(c, v1, reg(c, v1) + 1u);
        c.budget -= 6;
        { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    li(c, a0, 0u + 302u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019BD18; } }
    li(c, a0, 0u + 301u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        c.r[v0].sd[0] = sx(0x00510000u);
        c.r[v1].sd[0] = sx(0x3E190000u);
        c.f[0] = ld32((reg(c, v0) + 5904u));
        c.r[v1].d[0] = c.r[v1].d[0] | 39322ull;
        c.f[1] = reg(c, v1);
        li(c, a0, ld32((reg(c, s0) + 120u)));
        c.budget -= 8;
        c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(0x00188AC0u, 0x0019BCE8u);
        c.budget -= 2;
        li(c, a0, ld32((reg(c, s0) + 120u))); CALL(0x00188A10u, 0x0019BCF0u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0019BED0; } }
        li(c, v0, ld32((reg(c, s0) + 68u)));
        c.budget -= 3;
        li(c, a0, ld32((reg(c, v0) + 1400u))); CALL(0x00362350u, 0x0019BD04u);
        st8((reg(c, s0) + 64u), static_cast<std::uint8_t>(0u));
        c.r[v1].d[0] = ld16((reg(c, s0)));
        li(c, v1, reg(c, v1) + 1u);
        c.budget -= 5;
        { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    li(c, a0, 0u + 300u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019BC34; } }
    li(c, a0, 0u + 200u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019BBFC; } }
    li(c, a0, 0u + 51u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        li(c, t9, ld32((reg(c, s0) + 92u)));
        li(c, t9, ld32((reg(c, t9) + 24u)));
        c.budget -= 4;
        li(c, a0, reg(c, s0) + 76u); VCALL(0x0019BBC0u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
        li(c, t9, ld32((reg(c, s0) + 92u)));
        li(c, t9, ld32((reg(c, t9) + 28u)));
        c.budget -= 4;
        li(c, a0, reg(c, s0) + 76u); VCALL(0x0019BBD8u);
        li(c, v0, ld32((reg(c, s0) + 68u)));
        c.budget -= 3;
        li(c, a0, ld32((reg(c, v0) + 1404u))); CALL(0x0025D510u, 0x0019BBE4u);
        li(c, a0, ld32((reg(c, s0) + 68u)));
        li(c, a1, 0u + 1u);
        li(c, v1, 0u + 200u);
        st8((reg(c, a0) + 1408u), static_cast<std::uint8_t>(reg(c, a1)));
        c.budget -= 6;
        { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    li(c, a0, 0u + 50u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        li(c, t9, ld32((reg(c, s0) + 92u)));
        li(c, a0, reg(c, s0) + 76u);
        li(c, t9, ld32((reg(c, t9) + 12u)));
        c.budget -= 5;
        li(c, a1, 0u + 2421u); VCALL(0x0019BB60u);
        li(c, t9, ld32((reg(c, s0) + 92u)));
        li(c, t9, ld32((reg(c, t9) + 32u)));
        c.budget -= 4;
        li(c, a0, reg(c, s0) + 76u); VCALL(0x0019BB70u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00100480u, 0x0019BB78u);
        li(c, v1, ld32((reg(c, s0) + 68u)));
        li(c, a0, reg(c, s0) + 76u);
        c.r[a2].d[0] = 0ull + 0ull;
        st32((reg(c, v1) + 1404u), reg(c, v0));
        li(c, v0, ld32((reg(c, s0) + 68u)));
        li(c, t9, ld32((reg(c, s0) + 92u)));
        li(c, a1, ld32((reg(c, v0) + 1404u)));
        li(c, t9, ld32((reg(c, t9) + 20u)));
        c.budget -= 10;
        c.r[a3].d[0] = 0ull + 0ull; VCALL(0x0019BBA0u);
        c.r[v1].d[0] = ld16((reg(c, s0)));
        li(c, v1, reg(c, v1) + 1u);
        c.budget -= 4;
        { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    li(c, a0, 0u + 32u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019BA84; } }
    li(c, a0, 0u + 31u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019BA3C; } }
    li(c, a0, 0u + 30u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B9E0; } }
    li(c, a0, 0u + 25u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B9A8; } }
    li(c, a0, 0u + 24u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B920; } }
    li(c, a0, 0u + 23u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        c.r[v0].sd[0] = sx(0x00510000u);
        c.f[12] = ld32((reg(c, v0) + 5904u));
        c.budget -= 4;
        li(c, a0, ld32((reg(c, s0) + 120u))); CALL(0x00188AC0u, 0x0019B8ECu);
        c.budget -= 2;
        li(c, a0, ld32((reg(c, s0) + 120u))); CALL(0x00188A10u, 0x0019B8F4u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0019BED0; } }
        li(c, a0, ld32((reg(c, s0) + 120u)));
        li(c, t9, ld32((reg(c, a0) + 388u)));
        li(c, t9, ld32((reg(c, t9) + 12u)));
        c.budget -= 5;
        VCALL(0x0019B910u);
        c.r[v1].d[0] = ld16((reg(c, s0)));
        li(c, v1, reg(c, v1) + 1u);
        c.budget -= 4;
        { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    li(c, a0, 0u + 22u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B888; } }
    li(c, a0, 0u + 21u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B7F0; } }
    li(c, a0, 0u + 20u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B7B0; } }
    li(c, a0, 0u + 19u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B6EC; } }
    li(c, a0, 0u + 18u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B654; } }
    li(c, a0, 0u + 17u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B4D8; } }
    li(c, a0, 0u + 16u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B450; } }
    li(c, a0, 0u + 15u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        li(c, t9, ld32((reg(c, s0) + 92u)));
        li(c, t9, ld32((reg(c, t9) + 24u)));
        c.budget -= 4;
        li(c, a0, reg(c, s0) + 76u); VCALL(0x0019B420u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
        li(c, t9, ld32((reg(c, s0) + 92u)));
        li(c, t9, ld32((reg(c, t9) + 28u)));
        c.budget -= 4;
        li(c, a0, reg(c, s0) + 76u); VCALL(0x0019B438u);
        c.budget -= 2;
        CALL(0x003BD470u, 0x0019B440u);
        c.r[v1].d[0] = ld16((reg(c, s0)));
        li(c, v1, reg(c, v1) + 1u);
        c.budget -= 4;
        { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    li(c, a0, 0u + 14u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        li(c, v0, ld32((reg(c, gp) - 29100u)));
        c.budget -= 3;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0019C36C; } }
        c.budget -= 2;
        CALL(0x003BD470u, 0x0019B400u);
        c.r[v1].d[0] = ld16((reg(c, s0)));
        li(c, v1, reg(c, v1) + 2u);
        c.budget -= 4;
        { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    li(c, a0, 0u + 13u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        c.r[v0].d[0] = ld16((reg(c, s0) + 72u));
        li(c, v1, ld32((reg(c, s0) + 68u)));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a0, ld32((reg(c, v0) + 1352u)));
        li(c, t9, ld32((reg(c, a0) + 56u)));
        li(c, t9, ld32((reg(c, t9) + 120u)));
        c.budget -= 9;
        VCALL(0x0019B3CCu);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
        c.r[a0].d[0] = ld16((reg(c, s0) + 72u));
        li(c, v1, 0u + 11u);
        li(c, a0, reg(c, a0) + 1u);
        st16((reg(c, s0) + 72u), static_cast<std::uint16_t>(reg(c, a0)));
        c.budget -= 6;
        { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    li(c, a0, 0u + 12u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[a0].d[0]) {
        c.r[v0].d[0] = ld16((reg(c, s0) + 72u));
        li(c, v1, ld32((reg(c, s0) + 68u)));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a0, ld32((reg(c, v0) + 1352u)));
        li(c, t9, ld32((reg(c, a0) + 56u)));
        li(c, t9, ld32((reg(c, t9) + 120u)));
        c.budget -= 9;
        VCALL(0x0019B370u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
        c.r[v0].d[0] = ld16((reg(c, s0) + 72u));
        c.r[a1].d[0] = 0ull + 0ull;
        li(c, v1, ld32((reg(c, s0) + 68u)));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a0, ld32((reg(c, v0) + 1352u)));
        c.budget -= 8;
        li(c, a2, 0u + 1u); CALL(0x00163F60u, 0x0019B398u);
        c.r[v1].d[0] = ld16((reg(c, s0)));
        li(c, v1, reg(c, v1) + 1u);
        c.budget -= 4;
        { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    li(c, a0, 0u + 11u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_0019B310; } }
    li(c, a0, 0u + 10u);
    c.budget -= 3;
    if (c.r[v1].d[0] != c.r[a0].d[0]) {
        li(c, a0, 0u + 3u);
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[a0].d[0]) {
            li(c, a0, 0u + 2u);
            c.budget -= 3;
            if (c.r[v1].d[0] != c.r[a0].d[0]) {
                li(c, a0, 0u + 1u);
                c.budget -= 3;
                if (c.r[v1].d[0] != c.r[a0].d[0]) {
                    c.budget -= 2;
                    if (c.r[v1].d[0] != 0ull) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[v1].d[0] = ld8((reg(c, s0) + 64u));  if (t) { goto L_0019BED4; } }
                    }
                    c.budget -= 2;
                    CALL(0x003BD480u, 0x0019ACE8u);
                    c.budget -= 2;
                    li(c, a0, 0u + 72u); CALL(0x00100590u, 0x0019ACF0u);
                    c.budget -= 2;
                    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
                        if (!t) {
                            c.budget -= 2;
                            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x001CCFA0u, 0x0019AD00u);
                        }
                    }
                    li(c, v0, ld32((reg(c, s0) + 68u)));
                    st32((reg(c, v0) + 1268u), reg(c, s1));
                    li(c, v0, ld32((reg(c, s0) + 68u)));
                    li(c, a0, ld32((reg(c, v0) + 1268u)));
                    li(c, t9, ld32((reg(c, a0) + 68u)));
                    li(c, t9, ld32((reg(c, t9) + 12u)));
                    c.budget -= 8;
                    li(c, a1, 0u + 4u); VCALL(0x0019AD20u);
                    li(c, v0, ld32((reg(c, s0) + 68u)));
                    li(c, a1, 0u + 8214u);
                    li(c, a0, ld32((reg(c, v0) + 1268u)));
                    c.budget -= 5;
                    li(c, a2, 0u - 1u); CALL(0x001CCB90u, 0x0019AD34u);
                    li(c, v1, ld32((reg(c, s0) + 68u)));
                    st32((reg(c, v1) + 1328u), 0u);
                    c.r[v1].d[0] = ld16((reg(c, s0)));
                    li(c, v1, reg(c, v1) + 1u);
                    c.budget -= 6;
                    { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
                }
                li(c, v0, ld32((reg(c, s0) + 68u)));
                c.budget -= 3;
                li(c, a0, ld32((reg(c, v0) + 1268u))); CALL(0x001CC980u, 0x0019AD58u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
                li(c, t9, ld32((reg(c, s0) + 92u)));
                li(c, a0, reg(c, s0) + 76u);
                li(c, t9, ld32((reg(c, t9) + 12u)));
                c.budget -= 5;
                li(c, a1, 0u + 2422u); VCALL(0x0019AD74u);
                li(c, t9, ld32((reg(c, s0) + 92u)));
                li(c, t9, ld32((reg(c, t9) + 32u)));
                c.budget -= 4;
                li(c, a0, reg(c, s0) + 76u); VCALL(0x0019AD84u);
                c.budget -= 2;
                c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00100270u, 0x0019AD8Cu);
                st32((reg(c, s0) + 96u), reg(c, v0));
                li(c, a0, reg(c, s0) + 76u);
                li(c, t9, ld32((reg(c, s0) + 92u)));
                c.r[a2].d[0] = 0ull + 0ull;
                li(c, a1, ld32((reg(c, s0) + 96u)));
                li(c, t9, ld32((reg(c, t9) + 20u)));
                c.budget -= 8;
                c.r[a3].d[0] = 0ull + 0ull; VCALL(0x0019ADACu);
                c.r[v0].d[0] = ld16((reg(c, s0)));
                li(c, v0, reg(c, v0) + 1u);
                st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v0)));
                c.budget -= 3;
            }
            li(c, t9, ld32((reg(c, s0) + 92u)));
            li(c, t9, ld32((reg(c, t9) + 24u)));
            c.budget -= 4;
            li(c, a0, reg(c, s0) + 76u); VCALL(0x0019ADC8u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
            li(c, t9, ld32((reg(c, s0) + 92u)));
            li(c, t9, ld32((reg(c, t9) + 28u)));
            c.budget -= 4;
            li(c, a0, reg(c, s0) + 76u); VCALL(0x0019ADE0u);
            li(c, s1, ld32((reg(c, s0) + 96u)));
            c.budget -= 3;
            li(c, a0, ld32((reg(c, s1) + 8u))); CALL(0x00100480u, 0x0019ADECu);
            st32((reg(c, s0) + 108u), reg(c, v0));
            li(c, a1, ld32((reg(c, s0) + 108u)));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x001892C0u, 0x0019ADFCu);
            c.budget -= 2;
            li(c, a0, ld32((reg(c, s0) + 96u))); CALL(0x00100380u, 0x0019AE04u);
            c.r[a1].sd[0] = sx(0x003E0000u);
            st32((reg(c, s0) + 96u), 0u);
            li(c, a1, reg(c, a1) - 368u);
            li(c, a0, sp0 + 408u);
            li(c, v1, 0u + 7u);
            c.budget -= 5;
            { bool again;
            do {
                c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a1))));
                li(c, v1, reg(c, v1) - 1u);
                st16((reg(c, a0)), static_cast<std::uint16_t>(reg(c, v0)));
                li(c, a1, reg(c, a1) + 2u);
                li(c, a0, reg(c, a0) + 2u);
                c.budget -= 7;
                again = c.r[v1].sd[0] > 0;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0019AE18u | kUnwind; return true; } }
            } while (again); }
            c.r[v0].d[0] = ld16((reg(c, gp) - 28960u));
            li(c, a0, reg(c, s0) + 76u);
            li(c, t9, ld32((reg(c, s0) + 92u)));
            li(c, v0, reg(c, v0) << 1);
            li(c, v0, reg(c, v0) + sp0);
            li(c, t9, ld32((reg(c, t9) + 12u)));
            c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v0) + 408u)));
            c.budget -= 9;
            li(c, a1, reg(c, v0) + 2414u); VCALL(0x0019AE58u);
            li(c, t9, ld32((reg(c, s0) + 92u)));
            li(c, t9, ld32((reg(c, t9) + 32u)));
            c.budget -= 4;
            li(c, a0, reg(c, s0) + 76u); VCALL(0x0019AE68u);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00100270u, 0x0019AE70u);
            st32((reg(c, s0) + 96u), reg(c, v0));
            li(c, a0, reg(c, s0) + 76u);
            li(c, t9, ld32((reg(c, s0) + 92u)));
            c.r[a2].d[0] = 0ull + 0ull;
            li(c, a1, ld32((reg(c, s0) + 96u)));
            li(c, t9, ld32((reg(c, t9) + 20u)));
            c.budget -= 8;
            c.r[a3].d[0] = 0ull + 0ull; VCALL(0x0019AE90u);
            c.r[v1].d[0] = ld16((reg(c, s0)));
            li(c, v1, reg(c, v1) + 1u);
            c.budget -= 4;
            { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
        }
        li(c, t9, ld32((reg(c, s0) + 92u)));
        li(c, t9, ld32((reg(c, t9) + 24u)));
        c.budget -= 4;
        li(c, a0, reg(c, s0) + 76u); VCALL(0x0019AEB0u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
        li(c, s1, ld32((reg(c, s0) + 96u)));
        c.budget -= 3;
        li(c, a0, ld32((reg(c, s1) + 8u))); CALL(0x00100480u, 0x0019AEC4u);
        st32((reg(c, s0) + 112u), reg(c, v0));
        li(c, a1, ld32((reg(c, s0) + 112u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x001892C0u, 0x0019AED4u);
        c.budget -= 2;
        li(c, a0, 0u + 36u); CALL(0x00100590u, 0x0019AEDCu);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
            if (t) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x00154D40u, 0x0019BEECu);
                c.r[v0].sd[0] = sx(0x004C0000u);
                li(c, v0, reg(c, v0) - 22960u);
                st32((reg(c, s1) + 16u), reg(c, v0));
                st32((reg(c, s1) + 20u), 0u);
                st32((reg(c, s1) + 24u), 0u);
                st32((reg(c, s1) + 28u), 0u);
                st16((reg(c, s1) + 32u), static_cast<std::uint16_t>(0u));
                c.budget -= 9;
                st16((reg(c, s1) + 34u), static_cast<std::uint16_t>(0u));
                if (c.budget < 0 && preempt(c)) { c.pc = 0x0019AEE4u | kUnwind; return true; }
            }
        }
        li(c, v0, ld32((reg(c, s0) + 68u)));
        st32((reg(c, v0) + 8u), reg(c, s1));
        li(c, v0, ld32((reg(c, s0) + 68u)));
        li(c, a0, ld32((reg(c, v0) + 8u)));
        c.budget -= 6;
        li(c, a1, ld32((reg(c, s0) + 112u))); CALL(0x00153FE0u, 0x0019AEFCu);
        li(c, t9, ld32((reg(c, s0) + 92u)));
        li(c, t9, ld32((reg(c, t9) + 28u)));
        c.budget -= 4;
        li(c, a0, reg(c, s0) + 76u); VCALL(0x0019AF0Cu);
        c.budget -= 2;
        li(c, a0, ld32((reg(c, s0) + 96u))); CALL(0x00100380u, 0x0019AF14u);
        li(c, a0, 0u + 36u);
        c.budget -= 3;
        st32((reg(c, s0) + 96u), 0u); CALL(0x00100590u, 0x0019AF20u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
            if (t) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x00154D40u, 0x0019BF18u);
                c.r[v0].sd[0] = sx(0x004C0000u);
                li(c, v0, reg(c, v0) - 22960u);
                st32((reg(c, s1) + 16u), reg(c, v0));
                st32((reg(c, s1) + 20u), 0u);
                st32((reg(c, s1) + 24u), 0u);
                st32((reg(c, s1) + 28u), 0u);
                st16((reg(c, s1) + 32u), static_cast<std::uint16_t>(0u));
                c.budget -= 9;
                st16((reg(c, s1) + 34u), static_cast<std::uint16_t>(0u));
                if (c.budget < 0 && preempt(c)) { c.pc = 0x0019AF28u | kUnwind; return true; }
            }
        }
        li(c, v0, ld32((reg(c, s0) + 68u)));
        st32((reg(c, v0) + 4u), reg(c, s1));
        li(c, v0, ld32((reg(c, s0) + 68u)));
        li(c, a0, ld32((reg(c, v0) + 4u)));
        c.budget -= 6;
        li(c, a1, ld32((reg(c, s0) + 108u))); CALL(0x00153FE0u, 0x0019AF40u);
        li(c, v1, 0u + 10u);
        c.budget -= 3;
        { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
    }
    c.budget -= 2;
    li(c, a0, 0u + 928u); CALL(0x00100590u, 0x0019AF54u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            li(c, a1, ld32((reg(c, gp) - 28672u)));
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 4;
            li(c, a2, 0u + 8192u); CALL(0x0015E9E0u, 0x0019AF6Cu);
        }
    }
    li(c, v0, ld32((reg(c, s0) + 68u)));
    c.budget -= 3;
    st32((reg(c, v0) + 1280u), reg(c, s1)); CALL(0x003526C0u, 0x0019AF78u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, s1, c.f[0]);
    c.budget -= 4;
    CALL(0x003526F0u, 0x0019AF88u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    st32((sp0 + 348u), reg(c, s1));
    st32((sp0 + 336u), 0u);
    st32((sp0 + 340u), 0u);
    li(c, v0, c.f[0]);
    st32((sp0 + 344u), reg(c, v0));
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, a0, ld32((reg(c, v0) + 1280u)));
    c.budget -= 11;
    li(c, a1, sp0 + 336u); CALL(0x0015E640u, 0x0019AFB4u);
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, v0, ld32((reg(c, v0) + 1280u)));
    li(c, v0, ld32((reg(c, v0) + 236u)));
    st8((reg(c, v0) + 324u), static_cast<std::uint8_t>(0u));
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, a0, ld32((reg(c, v0) + 1280u)));
    c.budget -= 8;
    li(c, a1, 0u + 1u); CALL(0x0015E850u, 0x0019AFD4u);
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, v1, 0u + 1u);
    li(c, a0, 0u + 928u);
    li(c, v0, ld32((reg(c, v0) + 1280u)));
    c.budget -= 6;
    st8((reg(c, v0) + 228u), static_cast<std::uint8_t>(reg(c, v1))); CALL(0x00100590u, 0x0019AFECu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            li(c, a1, ld32((reg(c, gp) - 28672u)));
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 4;
            li(c, a2, 0u + 12288u); CALL(0x0015E9E0u, 0x0019B004u);
        }
    }
    li(c, v0, ld32((reg(c, s0) + 68u)));
    c.budget -= 3;
    st32((reg(c, v0) + 1272u), reg(c, s1)); CALL(0x003526C0u, 0x0019B010u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, s1, c.f[0]);
    c.budget -= 4;
    CALL(0x003526F0u, 0x0019B020u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    st32((sp0 + 332u), reg(c, s1));
    st32((sp0 + 320u), 0u);
    st32((sp0 + 324u), 0u);
    li(c, v0, c.f[0]);
    st32((sp0 + 328u), reg(c, v0));
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, a0, ld32((reg(c, v0) + 1272u)));
    c.budget -= 11;
    li(c, a1, sp0 + 320u); CALL(0x0015E640u, 0x0019B04Cu);
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, v0, ld32((reg(c, v0) + 1272u)));
    li(c, v0, ld32((reg(c, v0) + 236u)));
    st8((reg(c, v0) + 324u), static_cast<std::uint8_t>(0u));
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, a0, ld32((reg(c, v0) + 1272u)));
    c.budget -= 8;
    li(c, a1, 0u + 1u); CALL(0x0015E850u, 0x0019B06Cu);
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, v1, 0u + 1u);
    li(c, a0, 0u + 928u);
    li(c, v0, ld32((reg(c, v0) + 1272u)));
    c.budget -= 6;
    st8((reg(c, v0) + 228u), static_cast<std::uint8_t>(reg(c, v1))); CALL(0x00100590u, 0x0019B084u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            li(c, a1, ld32((reg(c, gp) - 28672u)));
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 4;
            li(c, a2, 0u + 12288u); CALL(0x0015E9E0u, 0x0019B09Cu);
        }
    }
    li(c, v0, ld32((reg(c, s0) + 68u)));
    c.budget -= 3;
    st32((reg(c, v0) + 1276u), reg(c, s1)); CALL(0x003526C0u, 0x0019B0A8u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, s1, c.f[0]);
    c.budget -= 4;
    CALL(0x003526F0u, 0x0019B0B8u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    st32((sp0 + 316u), reg(c, s1));
    st32((sp0 + 304u), 0u);
    st32((sp0 + 308u), 0u);
    li(c, v0, c.f[0]);
    st32((sp0 + 312u), reg(c, v0));
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, a0, ld32((reg(c, v0) + 1276u)));
    c.budget -= 11;
    li(c, a1, sp0 + 304u); CALL(0x0015E640u, 0x0019B0E4u);
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, v0, ld32((reg(c, v0) + 1276u)));
    li(c, v0, ld32((reg(c, v0) + 236u)));
    st8((reg(c, v0) + 324u), static_cast<std::uint8_t>(0u));
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, a0, ld32((reg(c, v0) + 1276u)));
    c.budget -= 8;
    li(c, a1, 0u + 1u); CALL(0x0015E850u, 0x0019B104u);
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, v1, 0u + 1u);
    li(c, v0, ld32((reg(c, v0) + 1276u)));
    c.budget -= 5;
    st8((reg(c, v0) + 228u), static_cast<std::uint8_t>(reg(c, v1))); CALL(0x001363C0u, 0x0019B118u);
    li(c, v0, ld32((reg(c, v0) + 8u)));
    li(c, v0, ld32((reg(c, v0) + 236u)));
    st8((reg(c, v0) + 324u), static_cast<std::uint8_t>(0u));
    li(c, v1, ld32((reg(c, s0) + 68u)));
    li(c, a0, ld32((reg(c, v1) + 1276u)));
    li(c, v0, ld32((reg(c, v1) + 4u)));
    li(c, a0, reg(c, a0) + 784u);
    li(c, v1, ld32((reg(c, v0) + 24u)));
    li(c, v0, ld32((reg(c, v0) + 20u)));
    li(c, v0, ld32((reg(c, v0))));
    c.budget -= 12;
    li(c, a1, reg(c, v1) + reg(c, v0)); CALL(0x00158BA0u, 0x0019B148u);
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, v0, ld32((reg(c, v0) + 1276u)));
    c.budget -= 4;
    li(c, a0, reg(c, v0) + 784u); CALL(0x00158B80u, 0x0019B158u);
    c.r[v0].sd[0] = sx(0x40000000u);
    li(c, v1, ld32((reg(c, s0) + 68u)));
    c.f[1] = reg(c, v0);
    li(c, a0, sp0 + 256u);
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[0] = ld32((reg(c, v0) + 23728u));
    li(c, v0, ld32((reg(c, v1) + 1276u)));
    c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    ld128((reg(c, v0) + 800u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 1296u) & ~15u, c.r[v0]);
    li(c, v1, ld32((reg(c, s0) + 68u)));
    li(c, v0, ld32((reg(c, v1) + 1276u)));
    ld128((reg(c, v0) + 816u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 1312u) & ~15u, c.r[v0]);
    li(c, a1, ld32((reg(c, s0) + 68u)));
    ld128((reg(c, a1) + 1312u) & ~15u, c.r[v0]);
    c.budget -= 18;
    st128((sp0 + 240u) & ~15u, c.r[v0]); CALL(0x0019D000u, 0x0019B1A0u);
    li(c, a0, ld32((reg(c, s0) + 68u)));
    ld128((sp0 + 256u) & ~15u, c.r[v1]);
    ld128((sp0 + 240u) & ~15u, c.r[v0]);
    li(c, a1, ld32((reg(c, a0) + 1276u)));
    st128((reg(c, a1) + 800u) & ~15u, c.r[v1]);
    li(c, a0, reg(c, a1) + 784u);
    st128((reg(c, a1) + 816u) & ~15u, c.r[v0]);
    c.budget -= 9;
    st32((reg(c, a1) + 832u), 0u); CALL(0x001597F0u, 0x0019B1C4u);
    c.budget -= 2;
    li(c, a0, 0u + 16u); CALL(0x00100590u, 0x0019B1CCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0014D940u, 0x0019B1DCu);
        }
    }
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, a1, 0u + 512u);
    c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
    c.r[a3].d[0] = 0ull + 0ull;
    st32((reg(c, v0) + 1264u), reg(c, s1));
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, a0, ld32((reg(c, v0) + 1264u)));
    c.budget -= 9;
    li(c, t0, 0u + 1u); CALL(0x0014D7B0u, 0x0019B200u);
    c.budget -= 2;
    li(c, a0, 0u + 104u); CALL(0x00100590u, 0x0019B208u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x00362D40u, 0x0019B218u);
        }
    }
    li(c, v0, ld32((reg(c, s0) + 68u)));
    st32((reg(c, v0) + 1400u), reg(c, s1));
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, a1, ld32((reg(c, v0) + 1400u)));
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00137320u, 0x0019B230u);
    c.budget -= 2;
    li(c, a0, 0u + 16u); CALL(0x00100590u, 0x0019B238u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0014D940u, 0x0019B248u);
        }
    }
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, a1, 0u + 256u);
    c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
    c.r[a3].d[0] = 0ull + 0ull;
    st32((reg(c, v0) + 1336u), reg(c, s1));
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, a0, ld32((reg(c, v0) + 1336u)));
    c.budget -= 9;
    li(c, t0, 0u + 1u); CALL(0x0014D7B0u, 0x0019B26Cu);
    c.budget -= 2;
    li(c, a0, 0u + 2320u); CALL(0x00100480u, 0x0019B274u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[a2].sd[0] = sx(0x00150000u);
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            li(c, a1, reg(c, a1) - 6016u);
            li(c, a2, reg(c, a2) - 5744u);
            li(c, a3, 0u + 768u);
            c.budget -= 8;
            li(c, t0, 0u + 3u); CALL(0x001022A0u, 0x0019BF5Cu);
            c.budget -= 2;
            c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0019B27Cu | kUnwind; return true; }
        }
    }
    li(c, a0, ld32((reg(c, s0) + 68u)));
    c.r[v1].sd[0] = sx(0x00460000u);
    li(c, v1, reg(c, v1) + 23224u);
    c.r[s8].d[0] = 0ull + 0ull;
    st32((sp0 + 208u), reg(c, v1));
    c.r[s3].d[0] = 0ull + 0ull;
    c.r[v1].sd[0] = sx(0x00460000u);
    st32((sp0 + 192u), 0u);
    li(c, v1, reg(c, v1) + 23232u);
    st32((sp0 + 160u), 0u);
    st32((sp0 + 176u), reg(c, v1));
    st32((reg(c, a0) + 1332u), reg(c, s1));
    c.budget -= 12;
L_0019B2AC:;
    li(c, v1, ld32((sp0 + 208u)));
    c.r[v1].d[0] = ld16((reg(c, v1)));
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_0019BF64; } }
    c.budget -= 1;
L_0019B2C0:;
    li(c, v1, ld32((sp0 + 208u)));
    li(c, s8, reg(c, s8) + 1u);
    li(c, v1, reg(c, v1) + 2u);
    st32((sp0 + 208u), reg(c, v1));
    li(c, v1, ld32((sp0 + 192u)));
    li(c, v1, reg(c, v1) + 768u);
    st32((sp0 + 192u), reg(c, v1));
    li(c, v1, ld32((sp0 + 176u)));
    li(c, v1, reg(c, v1) + 2u);
    st32((sp0 + 176u), reg(c, v1));
    li(c, v1, ld32((sp0 + 160u)));
    li(c, v1, reg(c, v1) + 100u);
    st32((sp0 + 160u), reg(c, v1));
    c.r[v1].d[0] = c.r[s8].sd[0] < 3ll ? 1ull : 0ull;
    c.budget -= 16;
    { const bool t = c.r[v1].d[0] != 0ull; li(c, s3, reg(c, s3) + 4u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0019B2ACu | kUnwind; return true; } goto L_0019B2AC; } }
    st16((reg(c, s0) + 72u), static_cast<std::uint16_t>(0u));
    c.r[v1].d[0] = ld16((reg(c, s0)));
    li(c, v1, reg(c, v1) + 1u);
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 4;
L_0019B310:;
    c.r[v1].d[0] = ld16((reg(c, s0) + 72u));
    c.r[at].d[0] = c.r[v1].sd[0] < 3ll ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[at].d[0] == 0ull) {
        li(c, v1, 0u + 14u);
        c.budget -= 3;
        { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0019BED0u | kUnwind; return true; } goto L_0019BED0; } }
    }
    li(c, a0, reg(c, v1) << 1);
    c.r[v1].sd[0] = sx(0x00460000u);
    li(c, v1, reg(c, v1) + 23240u);
    li(c, v1, reg(c, v1) + reg(c, a0));
    c.r[v1].d[0] = ld16((reg(c, v1)));
    c.budget -= 7;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_0019C1CC; } }
    c.r[v1].d[0] = ld16((reg(c, s0) + 72u));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16((reg(c, s0) + 72u), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019B450:;
    c.budget -= 2;
    li(c, a0, 0u + 36u); CALL(0x00100590u, 0x0019B458u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x00154D40u, 0x0019C3D0u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22960u);
            st32((reg(c, s1) + 16u), reg(c, v0));
            st32((reg(c, s1) + 20u), 0u);
            st32((reg(c, s1) + 24u), 0u);
            st32((reg(c, s1) + 28u), 0u);
            st16((reg(c, s1) + 32u), static_cast<std::uint16_t>(0u));
            c.budget -= 9;
            st16((reg(c, s1) + 34u), static_cast<std::uint16_t>(0u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0019B460u | kUnwind; return true; }
        }
    }
    st32((reg(c, s0) + 100u), reg(c, s1));
    li(c, a1, ld32((reg(c, gp) - 29100u)));
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s0) + 100u))); CALL(0x00153FE0u, 0x0019B470u);
    st32((reg(c, s0) + 104u), 0u);
    li(c, a0, reg(c, s0) + 76u);
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 6;
    li(c, a1, 0u + 2410u); VCALL(0x0019B488u);
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 76u); VCALL(0x0019B498u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00100480u, 0x0019B4A0u);
    li(c, v1, ld32((reg(c, s0) + 68u)));
    li(c, a0, reg(c, s0) + 76u);
    c.r[a2].d[0] = 0ull + 0ull;
    st32((reg(c, v1) + 1412u), reg(c, v0));
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, a1, ld32((reg(c, v0) + 1412u)));
    li(c, t9, ld32((reg(c, t9) + 20u)));
    c.budget -= 10;
    c.r[a3].d[0] = 0ull + 0ull; VCALL(0x0019B4C8u);
    c.r[v1].d[0] = ld16((reg(c, s0)));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019B4D8:;
    c.budget -= 2;
    CALL(0x003BD460u, 0x0019B4E0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
    c.r[s3].d[0] = 0ull + 0ull;
    c.budget -= 1;
    for (;;) {
        li(c, a1, ld32((reg(c, s0) + 100u)));
        li(c, v0, ld32((reg(c, s0) + 104u)));
        li(c, v1, ld32((reg(c, a1) + 20u)));
        li(c, a0, reg(c, v0) << 2);
        li(c, v0, ld32((reg(c, a1) + 24u)));
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, ld32((reg(c, v1))));
        li(c, s1, reg(c, v0) + reg(c, v1));
        c.budget -= 10;
        li(c, a0, ld32((reg(c, s1) + 8u))); CALL(0x00100480u, 0x0019B514u);
        li(c, a1, ld32((reg(c, s0) + 104u)));
        li(c, v1, ld32((reg(c, s0) + 68u)));
        li(c, a1, reg(c, a1) << 2);
        li(c, v1, reg(c, v1) + reg(c, a1));
        st32((reg(c, v1) + 12u), reg(c, v0));
        li(c, v1, ld32((reg(c, s0) + 104u)));
        li(c, v0, ld32((reg(c, s0) + 68u)));
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a1, ld32((reg(c, v0) + 12u)));
        c.budget -= 12;
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x001892C0u, 0x0019B544u);
        li(c, v1, ld32((reg(c, s0) + 104u)));
        li(c, v0, ld32((reg(c, s0) + 68u)));
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, s2, ld32((reg(c, v0) + 12u)));
        c.budget -= 7;
        li(c, a0, ld32((reg(c, s2) + 20u))); CALL(0x00100480u, 0x0019B560u);
        li(c, a0, ld32((reg(c, s0) + 104u)));
        li(c, v1, ld32((reg(c, s0) + 68u)));
        li(c, a0, reg(c, a0) << 2);
        li(c, v1, reg(c, v1) + reg(c, a0));
        st32((reg(c, v1) + 404u), reg(c, v0));
        li(c, v1, ld32((reg(c, s0) + 104u)));
        li(c, v0, ld32((reg(c, s0) + 68u)));
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a0, ld32((reg(c, v0) + 404u)));
        c.budget -= 12;
        c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0019C5E0u, 0x0019B590u);
        c.budget -= 2;
        li(c, a0, 0u + 64u); CALL(0x00100590u, 0x0019B598u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
            if (!t) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0014D5C0u, 0x0019B5A8u);
            }
        }
        li(c, v1, ld32((reg(c, s0) + 104u)));
        li(c, v0, ld32((reg(c, s0) + 68u)));
        c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
        c.r[a3].d[0] = c.r[s2].d[0] + 0ull;
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        st32((reg(c, v0) + 796u), reg(c, s1));
        li(c, v0, ld32((reg(c, s0) + 104u)));
        li(c, v1, ld32((reg(c, s0) + 68u)));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, v1) + reg(c, v0));
        li(c, a2, ld32((reg(c, v1) + 1264u)));
        li(c, a0, ld32((reg(c, v0) + 796u)));
        c.budget -= 15;
        c.r[t0].d[0] = 0ull + 0ull; CALL(0x0014CD50u, 0x0019B5E4u);
        li(c, v1, ld32((reg(c, s0) + 104u)));
        li(c, v1, reg(c, v1) + 1u);
        st32((reg(c, s0) + 104u), reg(c, v1));
        li(c, a0, ld32((reg(c, s0) + 104u)));
        c.r[at].d[0] = c.r[a0].sd[0] < 98ll ? 1ull : 0ull;
        c.budget -= 7;
        if (c.r[at].d[0] != 0ull) {
            li(c, s3, reg(c, s3) + 1u);
            c.r[v1].d[0] = c.r[s3].sd[0] < 98ll ? 1ull : 0ull;
            c.budget -= 4;
            if (c.r[v1].d[0] != 0ull) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0019B4ECu | kUnwind; return true; } continue; }
        }
        break;
    }
    c.r[v1].d[0] = c.r[a0].sd[0] < 98ll ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
    li(c, a0, ld32((reg(c, s0) + 100u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, a0) + 16u)));
        li(c, t9, ld32((reg(c, t9) + 8u)));
        c.budget -= 4;
        li(c, a1, 0u + 1u); VCALL(0x0019B638u);
    }
    st32((reg(c, s0) + 100u), 0u);
    c.budget -= 3;
    li(c, a0, ld32((reg(c, gp) - 29100u))); CALL(0x00100380u, 0x0019B644u);
    st32((reg(c, gp) - 29100u), 0u);
    c.r[v0].d[0] = ld16((reg(c, s0)));
    li(c, v0, reg(c, v0) + 1u);
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 4;
L_0019B654:;
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 76u); VCALL(0x0019B664u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 76u); VCALL(0x0019B67Cu);
    li(c, v0, ld32((reg(c, s0) + 68u)));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, v0) + 1412u))); CALL(0x0025D510u, 0x0019B688u);
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, a0, reg(c, s0) + 76u);
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 5;
    li(c, a1, 0u + 2402u); VCALL(0x0019B69Cu);
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 76u); VCALL(0x0019B6ACu);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00100480u, 0x0019B6B4u);
    li(c, v1, ld32((reg(c, s0) + 68u)));
    li(c, a0, reg(c, s0) + 76u);
    c.r[a2].d[0] = 0ull + 0ull;
    st32((reg(c, v1) + 1416u), reg(c, v0));
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, a1, ld32((reg(c, v0) + 1416u)));
    li(c, t9, ld32((reg(c, t9) + 20u)));
    c.budget -= 10;
    c.r[a3].d[0] = 0ull + 0ull; VCALL(0x0019B6DCu);
    c.r[v1].d[0] = ld16((reg(c, s0)));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019B6EC:;
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 76u); VCALL(0x0019B6FCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 76u); VCALL(0x0019B714u);
    c.r[a1].sd[0] = sx(0x003E0000u);
    li(c, a0, sp0 + 392u);
    li(c, a1, reg(c, a1) - 368u);
    li(c, v1, 0u + 7u);
    c.budget -= 4;
    { bool again;
    do {
        c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a1))));
        li(c, v1, reg(c, v1) - 1u);
        st16((reg(c, a0)), static_cast<std::uint16_t>(reg(c, v0)));
        li(c, a1, reg(c, a1) + 2u);
        li(c, a0, reg(c, a0) + 2u);
        c.budget -= 7;
        again = c.r[v1].sd[0] > 0;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0019B724u | kUnwind; return true; } }
    } while (again); }
    c.r[v0].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, a0, reg(c, s0) + 76u);
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, v0, reg(c, v0) << 1);
    li(c, v0, reg(c, v0) + sp0);
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v0) + 392u)));
    c.budget -= 9;
    li(c, a1, reg(c, v0) + 2406u); VCALL(0x0019B764u);
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 76u); VCALL(0x0019B774u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00100480u, 0x0019B77Cu);
    li(c, v1, ld32((reg(c, s0) + 68u)));
    li(c, a0, reg(c, s0) + 76u);
    c.r[a2].d[0] = 0ull + 0ull;
    st32((reg(c, v1) + 1420u), reg(c, v0));
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, a1, ld32((reg(c, v0) + 1420u)));
    li(c, t9, ld32((reg(c, t9) + 20u)));
    c.budget -= 10;
    c.r[a3].d[0] = 0ull + 0ull; VCALL(0x0019B7A4u);
    c.r[v0].d[0] = ld16((reg(c, s0)));
    li(c, v0, reg(c, v0) + 1u);
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 3;
L_0019B7B0:;
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 76u); VCALL(0x0019B7C0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 76u); VCALL(0x0019B7D8u);
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, v1, 0u + 1u);
    st8((reg(c, v0) + 1188u), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[v0].d[0] = ld16((reg(c, s0)));
    li(c, v0, reg(c, v0) + 1u);
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 6;
L_0019B7F0:;
    c.budget -= 2;
    li(c, a0, 0u + 400u); CALL(0x00100590u, 0x0019B7F8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[v1].sd[0] = sx(0x004C0000u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            li(c, v1, reg(c, v1) - 11504u);
            li(c, a0, reg(c, s1) + 64u);
            st32((reg(c, s1) + 388u), reg(c, v1));
            li(c, a1, 0u + 1u);
            st32((reg(c, s1) + 16u), 0u);
            st32((reg(c, s1) + 20u), 0u);
            st32((reg(c, s1) + 24u), 0u);
            st32((reg(c, s1) + 28u), reg(c, v0));
            st32((reg(c, s1) + 32u), 0u);
            st32((reg(c, s1) + 36u), 0u);
            st32((reg(c, s1) + 40u), 0u);
            st32((reg(c, s1) + 44u), reg(c, v0));
            st32((reg(c, s1) + 48u), 0u);
            st32((reg(c, s1) + 52u), 0u);
            st32((reg(c, s1) + 56u), 0u);
            c.budget -= 19;
            st32((reg(c, s1) + 60u), reg(c, v0)); CALL(0x0014AD90u, 0x0019C440u);
            st32((reg(c, s1) + 368u), 0u);
            st32((reg(c, s1) + 372u), 0u);
            st32((reg(c, s1) + 376u), 0u);
            st32((reg(c, s1) + 380u), 0u);
            c.budget -= 6;
            st8((reg(c, s1) + 384u), static_cast<std::uint8_t>(0u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0019B800u | kUnwind; return true; }
        }
    }
    st32((reg(c, s0) + 120u), reg(c, s1));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s0) + 120u))); CALL(0x00189070u, 0x0019B80Cu);
    c.budget -= 2;
    CALL(0x001363C0u, 0x0019B814u);
    li(c, a1, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    c.r[v0].sd[0] = sx(0x00460000u);
    c.r[v1].sd[0] = sx(0x3F000000u);
    c.f[0] = ld32((reg(c, v0) + 21712u));
    li(c, a0, ld32((reg(c, s0) + 120u)));
    c.f[1] = reg(c, v1);
    c.budget -= 7;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(0x00189000u, 0x0019B840u);
    li(c, v0, ld32((reg(c, s0) + 68u)));
    c.f[12] = 0u;
    li(c, a1, ld32((reg(c, v0) + 1416u)));
    li(c, a2, ld32((reg(c, v0) + 1420u)));
    li(c, a3, ld32((reg(c, v0) + 1272u)));
    li(c, t0, ld32((reg(c, v0) + 1276u)));
    li(c, t1, ld32((reg(c, v0) + 1264u)));
    c.budget -= 9;
    li(c, a0, ld32((reg(c, v0) + 1400u))); CALL(0x00362360u, 0x0019B864u);
    li(c, a0, 0u + 1u);
    li(c, v0, 0u - 1u);
    st8((reg(c, s0) + 64u), static_cast<std::uint8_t>(reg(c, a0)));
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, gp) - 29104u)));
    c.budget -= 6;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, ld32((reg(c, s0) + 68u)));
        c.budget -= 3;
        st8((reg(c, v0) + 1364u), static_cast<std::uint8_t>(reg(c, a0)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0019B87Cu | kUnwind; return true; }
    }
    c.r[v0].d[0] = ld16((reg(c, s0)));
    li(c, v0, reg(c, v0) + 1u);
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 3;
L_0019B888:;
    c.budget -= 2;
    CALL(0x001363C0u, 0x0019B890u);
    c.budget -= 2;
    CALL(0x001363C0u, 0x0019B898u);
    li(c, a0, ld32((reg(c, v0) + juego::reproductor_flujos)));
    c.r[a1].sd[0] = sx(0x00460000u);
    c.budget -= 4;
    li(c, a1, reg(c, a1) + 24976u); CALL(0x001CEA60u, 0x0019B8A8u);
    li(c, v1, ld32((reg(c, s0) + 68u)));
    st32((reg(c, v1) + 1368u), reg(c, v0));
    li(c, v0, ld32((reg(c, s0) + 68u)));
    c.budget -= 5;
    li(c, s2, ld32((reg(c, v0) + 1368u))); CALL(0x001363C0u, 0x0019B8BCu);
    c.budget -= 2;
    CALL(0x001363C0u, 0x0019B8C4u);
    c.budget -= 2;
    { const bool t = c.r[s2].sd[0] >= 0; li(c, s1, ld32((reg(c, v0) + juego::reproductor_flujos)));
        if (t) {
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.f[12] = reg(c, v0);
            c.budget -= 5;
            c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x001CE930u, 0x0019C478u);
            li(c, v0, ld32((reg(c, s1) + 4u)));
            li(c, v1, reg(c, s2) << 2);
            li(c, v1, reg(c, v1) + reg(c, s2));
            li(c, a1, 0u + 1u);
            li(c, v1, reg(c, v1) << 3);
            c.f[12] = 0u;
            c.budget -= 8;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF5B0u, 0x0019C498u);
            c.budget -= 2;
            c.r[v1].d[0] = ld16((reg(c, s0)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0019B8D0u | kUnwind; return true; }
        } else {
            c.r[v1].d[0] = ld16((reg(c, s0)));
            c.budget -= 1;
        }
    }
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019B920:;
    li(c, v0, ld32((reg(c, s0) + 120u)));
    li(c, a0, ld32((reg(c, v0) + 76u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 6;
    VCALL(0x0019B938u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0019BED0; } }
    li(c, s1, ld32((reg(c, s0) + 120u)));
    li(c, t9, ld32((reg(c, s1) + 72u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 5;
    li(c, a0, reg(c, s1) + 64u); VCALL(0x0019B954u);
    st8((reg(c, s1) + 384u), static_cast<std::uint8_t>(0u));
    li(c, s1, ld32((reg(c, s0) + 120u)));
    c.budget -= 4;
    if (c.r[s1].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x004C0000u);
        li(c, v0, reg(c, v0) - 11504u);
        st32((reg(c, s1) + 388u), reg(c, v0));
        li(c, t9, ld32((reg(c, s1) + 72u)));
        li(c, t9, ld32((reg(c, t9) + 24u)));
        c.budget -= 7;
        li(c, a0, reg(c, s1) + 64u); VCALL(0x0019B980u);
        li(c, a0, reg(c, s1) + 64u);
        li(c, a1, 0u - 1u);
        c.budget -= 4;
        st8((reg(c, s1) + 384u), static_cast<std::uint8_t>(0u)); CALL(0x0014AC40u, 0x0019B990u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x00100400u, 0x0019B998u);
    }
    st32((reg(c, s0) + 120u), 0u);
    li(c, v1, 0u + 25u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019B9A8:;
    c.budget -= 2;
    li(c, a0, 0u + 104u); CALL(0x00100590u, 0x0019B9B0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 1536u); CALL(0x00136ED0u, 0x0019C4ACu);
            c.r[v0].sd[0] = sx(0x004C0000u);
            c.r[v1].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 9856u);
            li(c, v1, reg(c, v1) - 9848u);
            st32((reg(c, s1) + 56u), reg(c, v0));
            c.r[v0].sd[0] = sx(0x004C0000u);
            st32((reg(c, s1) + 20u), reg(c, v1));
            li(c, v0, reg(c, v0) - 9836u);
            st32((reg(c, s1) + 36u), reg(c, v0));
            st32((reg(c, s1) + 68u), 0u);
            st32((reg(c, s1) + 72u), 0u);
            st32((reg(c, s1) + 76u), 0u);
            st32((reg(c, s1) + 80u), 0u);
            st32((reg(c, s1) + 84u), 0u);
            st32((reg(c, s1) + 60u), 0u);
            c.budget -= 17;
            st32((reg(c, s1) + 64u), 0u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0019B9B8u | kUnwind; return true; }
        }
    }
    st32((reg(c, s0) + 60u), reg(c, s1));
    li(c, v1, ld32((reg(c, s0) + 68u)));
    li(c, v0, ld32((reg(c, s0) + 60u)));
    st32((reg(c, v0) + 92u), 0u);
    st32((reg(c, v0) + 88u), reg(c, v1));
    li(c, a1, ld32((reg(c, s0) + 60u)));
    c.budget -= 8;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00137320u, 0x0019B9D8u);
    li(c, v0, 0u + 30u);
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 2;
L_0019B9E0:;
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, a0, reg(c, s0) + 76u);
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 5;
    li(c, a1, 0u + 2420u); VCALL(0x0019B9F4u);
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 76u); VCALL(0x0019BA04u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00100270u, 0x0019BA0Cu);
    st32((reg(c, s0) + 96u), reg(c, v0));
    li(c, a0, reg(c, s0) + 76u);
    li(c, t9, ld32((reg(c, s0) + 92u)));
    c.r[a2].d[0] = 0ull + 0ull;
    li(c, a1, ld32((reg(c, s0) + 96u)));
    li(c, t9, ld32((reg(c, t9) + 20u)));
    c.budget -= 8;
    c.r[a3].d[0] = 0ull + 0ull; VCALL(0x0019BA2Cu);
    c.r[v1].d[0] = ld16((reg(c, s0)));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019BA3C:;
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 76u); VCALL(0x0019BA4Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
    c.budget -= 2;
    li(c, a0, 0u + 36u); CALL(0x00100590u, 0x0019BA5Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x00154D40u, 0x0019C4F8u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22960u);
            st32((reg(c, s1) + 16u), reg(c, v0));
            st32((reg(c, s1) + 20u), 0u);
            st32((reg(c, s1) + 24u), 0u);
            st32((reg(c, s1) + 28u), 0u);
            st16((reg(c, s1) + 32u), static_cast<std::uint16_t>(0u));
            c.budget -= 9;
            st16((reg(c, s1) + 34u), static_cast<std::uint16_t>(0u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0019BA64u | kUnwind; return true; }
        }
    }
    st32((reg(c, s0) + 100u), reg(c, s1));
    li(c, a1, ld32((reg(c, s0) + 96u)));
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s0) + 100u))); CALL(0x00153FE0u, 0x0019BA74u);
    st32((reg(c, s0) + 104u), 0u);
    c.r[v0].d[0] = ld16((reg(c, s0)));
    li(c, v0, reg(c, v0) + 1u);
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 4;
L_0019BA84:;
    li(c, a1, ld32((reg(c, s0) + 100u)));
    li(c, v0, ld32((reg(c, s0) + 104u)));
    li(c, v1, ld32((reg(c, a1) + 20u)));
    li(c, a0, reg(c, v0) << 2);
    li(c, v0, ld32((reg(c, a1) + 24u)));
    li(c, v1, reg(c, v1) + reg(c, a0));
    li(c, v1, ld32((reg(c, v1))));
    li(c, s1, reg(c, v0) + reg(c, v1));
    c.budget -= 10;
    li(c, a0, ld32((reg(c, s1) + 8u))); CALL(0x00100480u, 0x0019BAACu);
    li(c, a1, ld32((reg(c, s0) + 104u)));
    li(c, v1, ld32((reg(c, s0) + 68u)));
    li(c, a1, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a1));
    st32((reg(c, v1) + 1192u), reg(c, v0));
    li(c, v1, ld32((reg(c, s0) + 104u)));
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, a1, ld32((reg(c, v0) + 1192u)));
    c.budget -= 12;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x001892C0u, 0x0019BADCu);
    li(c, v1, ld32((reg(c, s0) + 104u)));
    li(c, v1, reg(c, v1) + 1u);
    st32((reg(c, s0) + 104u), reg(c, v1));
    li(c, v1, ld32((reg(c, s0) + 104u)));
    c.r[v1].d[0] = c.r[v1].sd[0] < 17ll ? 1ull : 0ull;
    c.budget -= 7;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_0019BED0; } }
    li(c, a0, ld32((reg(c, s0) + 100u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, a0) + 16u)));
        li(c, t9, ld32((reg(c, t9) + 8u)));
        c.budget -= 4;
        li(c, a1, 0u + 1u); VCALL(0x0019BB14u);
    }
    st32((reg(c, s0) + 100u), 0u);
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s0) + 96u))); CALL(0x00100380u, 0x0019BB20u);
    st32((reg(c, s0) + 96u), 0u);
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 5;
    li(c, a0, reg(c, s0) + 76u); VCALL(0x0019BB34u);
    li(c, a0, ld32((reg(c, s0) + 68u)));
    li(c, a1, 0u + 1u);
    li(c, v1, 0u + 50u);
    st8((reg(c, a0) + 1260u), static_cast<std::uint8_t>(reg(c, a1)));
    c.budget -= 6;
    { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019BBFC:;
    li(c, v1, ld32((reg(c, s0) + 60u)));
    li(c, a0, ld32((reg(c, v1) + 92u)));
    c.budget -= 4;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_0019BED0; } }
    li(c, v1, 0u + 2u);
    c.budget -= 3;
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        c.budget -= 2;
        st32((reg(c, s0) + 124u), reg(c, v1));
    } else {
        li(c, v1, 0u + 1u);
        st32((reg(c, s0) + 124u), reg(c, v1));
        c.budget -= 2;
    }
    li(c, v1, 0u + 300u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019BC34:;
    c.r[v0].sd[0] = sx(0x40400000u);
    st32((sp0 + 428u), reg(c, v0));
    li(c, v0, ld32((reg(c, s0) + 68u)));
    c.budget -= 5;
    li(c, s1, ld32((reg(c, v0) + 1368u))); CALL(0x001363C0u, 0x0019BC48u);
    c.budget -= 2;
    CALL(0x001363C0u, 0x0019BC50u);
    c.budget -= 2;
    { const bool t = c.r[s1].sd[0] < 0; li(c, v0, ld32((reg(c, v0) + juego::reproductor_flujos)));
        if (!t) {
            li(c, v0, ld32((reg(c, v0) + 4u)));
            li(c, v1, reg(c, s1) << 2);
            li(c, v1, reg(c, v1) + reg(c, s1));
            li(c, a1, sp0 + 428u);
            li(c, v1, reg(c, v1) << 3);
            c.budget -= 7;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF3B0u, 0x0019BC74u);
        }
    }
    c.budget -= 2;
    li(c, a0, 0u + 400u); CALL(0x00100590u, 0x0019BC7Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[v1].sd[0] = sx(0x004C0000u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            li(c, v1, reg(c, v1) - 11504u);
            li(c, a0, reg(c, s1) + 64u);
            st32((reg(c, s1) + 388u), reg(c, v1));
            li(c, a1, 0u + 1u);
            st32((reg(c, s1) + 16u), 0u);
            st32((reg(c, s1) + 20u), 0u);
            st32((reg(c, s1) + 24u), 0u);
            st32((reg(c, s1) + 28u), reg(c, v0));
            st32((reg(c, s1) + 32u), 0u);
            st32((reg(c, s1) + 36u), 0u);
            st32((reg(c, s1) + 40u), 0u);
            st32((reg(c, s1) + 44u), reg(c, v0));
            st32((reg(c, s1) + 48u), 0u);
            st32((reg(c, s1) + 52u), 0u);
            st32((reg(c, s1) + 56u), 0u);
            c.budget -= 19;
            st32((reg(c, s1) + 60u), reg(c, v0)); CALL(0x0014AD90u, 0x0019C568u);
            st32((reg(c, s1) + 368u), 0u);
            st32((reg(c, s1) + 372u), 0u);
            st32((reg(c, s1) + 376u), 0u);
            st32((reg(c, s1) + 380u), 0u);
            c.budget -= 6;
            st8((reg(c, s1) + 384u), static_cast<std::uint8_t>(0u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0019BC84u | kUnwind; return true; }
        }
    }
    st32((reg(c, s0) + 120u), reg(c, s1));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s0) + 120u))); CALL(0x00189070u, 0x0019BC90u);
    c.budget -= 2;
    CALL(0x001363C0u, 0x0019BC98u);
    li(c, a1, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[12] = ld32((reg(c, v0) + 21712u));
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s0) + 120u))); CALL(0x00188F20u, 0x0019BCB8u);
    c.r[v1].d[0] = ld16((reg(c, s0)));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019BD18:;
    c.budget -= 2;
    CALL(0x001363C0u, 0x0019BD20u);
    c.budget -= 2;
    CALL(0x001363C0u, 0x0019BD28u);
    li(c, v1, ld32((reg(c, s0) + 68u)));
    li(c, a0, ld32((reg(c, v1) + 1368u)));
    c.budget -= 4;
    { const bool t = c.r[a0].sd[0] < 0; li(c, a1, ld32((reg(c, v0) + juego::reproductor_flujos)));
        if (!t) {
            li(c, v0, ld32((reg(c, a1) + 4u)));
            li(c, v1, reg(c, a0) << 2);
            li(c, v1, reg(c, v1) + reg(c, a0));
            li(c, v1, reg(c, v1) << 3);
            c.budget -= 6;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF210u, 0x0019BD50u);
            c.budget -= 2;
            c.r[v1].d[0] = c.r[v0].d[0] + 0ull;
        } else {
            li(c, v1, 0u + 1u);
            c.budget -= 1;
        }
    }
    c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_0019BED0; } }
    li(c, a1, ld32((reg(c, s0) + 68u)));
    li(c, v1, 0u + 4u);
    li(c, a0, ld32((reg(c, a1) + 1400u)));
    li(c, a0, ld32((reg(c, a0) + 48u)));
    c.budget -= 6;
    { const bool t = c.r[a0].d[0] != c.r[v1].d[0];  if (t) { goto L_0019BED0; } }
    li(c, a0, ld32((reg(c, a1) + 1272u)));
    li(c, v1, 0u + 400u);
    st8((reg(c, a0) + 228u), static_cast<std::uint8_t>(0u));
    li(c, a0, ld32((reg(c, s0) + 68u)));
    li(c, a0, ld32((reg(c, a0) + 1276u)));
    st8((reg(c, a0) + 228u), static_cast<std::uint8_t>(0u));
    li(c, a0, ld32((reg(c, s0) + 68u)));
    li(c, a0, ld32((reg(c, a0) + 1280u)));
    st8((reg(c, a0) + 228u), static_cast<std::uint8_t>(0u));
    c.budget -= 11;
    { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019BDD0:;
    li(c, a0, ld32((reg(c, s0) + 60u)));
    li(c, v1, 0u + 4u);
    li(c, a0, ld32((reg(c, a0) + 48u)));
    c.budget -= 5;
    { const bool t = c.r[a0].d[0] != c.r[v1].d[0];  if (t) { goto L_0019BED0; } }
    li(c, v0, ld32((reg(c, s0) + 68u)));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, v0) + 1280u))); CALL(0x0015E800u, 0x0019BDF0u);
    li(c, v0, ld32((reg(c, s0) + 68u)));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, v0) + 1276u))); CALL(0x0015E800u, 0x0019BDFCu);
    li(c, v0, ld32((reg(c, s0) + 68u)));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, v0) + 1272u))); CALL(0x0015E800u, 0x0019BE08u);
    li(c, a0, ld32((reg(c, s0) + 60u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, a0) + 56u)));
        li(c, t9, ld32((reg(c, t9) + 44u)));
        c.budget -= 4;
        li(c, a1, 0u + 1u); VCALL(0x0019BE24u);
    }
    st32((reg(c, s0) + 60u), 0u);
    li(c, a0, ld32((reg(c, s0) + 120u)));
    li(c, t9, ld32((reg(c, a0) + 388u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 6;
    VCALL(0x0019BE3Cu);
    c.r[v1].d[0] = ld16((reg(c, s0)));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019BE4C:;
    c.r[v1].d[0] = ld16((reg(c, s0)));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_0019BED0; } }
L_0019BE5C:;
    li(c, v0, ld32((reg(c, s0) + 120u)));
    li(c, a0, ld32((reg(c, v0) + 76u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 6;
    VCALL(0x0019BE74u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        li(c, s1, ld32((reg(c, s0) + 120u)));
        c.budget -= 3;
        if (c.r[s1].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 11504u);
            st32((reg(c, s1) + 388u), reg(c, v0));
            li(c, t9, ld32((reg(c, s1) + 72u)));
            li(c, t9, ld32((reg(c, t9) + 24u)));
            c.budget -= 7;
            li(c, a0, reg(c, s1) + 64u); VCALL(0x0019BEA4u);
            li(c, a0, reg(c, s1) + 64u);
            li(c, a1, 0u - 1u);
            c.budget -= 4;
            st8((reg(c, s1) + 384u), static_cast<std::uint8_t>(0u)); CALL(0x0014AC40u, 0x0019BEB4u);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x00100400u, 0x0019BEBCu);
        }
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 3;
        st32((reg(c, s0) + 120u), 0u); CALL(0x0019CB60u, 0x0019BEC8u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00136940u, 0x0019BED0u);
    }
L_0019BED0:;
    c.r[v1].d[0] = ld8((reg(c, s0) + 64u));
    c.budget -= 1;
L_0019BED4:;
    c.budget -= 2;
    if (c.r[v1].d[0] != 0ull) {
        li(c, v1, ld32((reg(c, s0) + 68u)));
        c.r[a0].d[0] = ld8((reg(c, v1) + 1364u));
        li(c, v1, ld32((reg(c, v1) + 1400u)));
        li(c, v1, ld32((reg(c, v1) + 100u)));
        st8((reg(c, v1) + 32u), static_cast<std::uint8_t>(reg(c, a0)));
        li(c, v1, ld32((reg(c, s0) + 68u)));
        c.f[0] = ld32((reg(c, v1) + 1328u));
        li(c, v1, ld32((reg(c, v1) + 1400u)));
        li(c, v1, ld32((reg(c, v1) + 100u)));
        c.budget -= 11;
        st32((reg(c, v1) + 28u), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0019BEDCu | kUnwind; return true; }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    ld128((sp0 + 128u) & ~15u, c.r[s8]);
    ld128((sp0 + 112u) & ~15u, c.r[s7]);
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 11;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 432u);  c.pc = to; return true; }
L_0019BF64:;
    li(c, v0, ld32((reg(c, s0) + 68u)));
    li(c, a0, reg(c, v1) << 2);
    li(c, v1, ld32((reg(c, v0) + 1332u)));
    li(c, a1, ld32((reg(c, v0) + 4u)));
    li(c, v0, ld32((sp0 + 192u)));
    li(c, s5, reg(c, v1) + reg(c, v0));
    li(c, v1, ld32((reg(c, a1) + 20u)));
    li(c, v0, ld32((reg(c, a1) + 24u)));
    li(c, v1, reg(c, v1) + reg(c, a0));
    li(c, v1, ld32((reg(c, v1))));
    li(c, s1, reg(c, v0) + reg(c, v1));
    c.budget -= 13;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0013D0A0u, 0x0019BF98u);
    li(c, t9, ld32((reg(c, s5) + 12u)));
    li(c, a2, 0u + 1u);
    c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 7;
    c.r[a3].d[0] = c.r[a2].d[0] + 0ull; VCALL(0x0019BFB4u);
    li(c, a0, ld32((reg(c, s5))));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 44u)));
    c.budget -= 5;
    li(c, a1, 0u + 64u); VCALL(0x0019BFC8u);
    li(c, a0, ld32((reg(c, s5))));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 5;
    li(c, a1, 0u + 128u); VCALL(0x0019BFDCu);
    c.r[a2].sd[0] = sx(0x3F800000u);
    li(c, v0, sp0 + 228u);
    st32((reg(c, v0)), reg(c, a2));
    li(c, v1, 0u + 1u);
    li(c, v0, sp0 + 232u);
    st32((sp0 + 224u), reg(c, a2));
    st32((reg(c, v0)), reg(c, a2));
    li(c, v0, sp0 + 236u);
    li(c, a0, ld32((reg(c, s5) + 4u)));
    c.budget -= 9;
    st32((reg(c, v0)), reg(c, a2));
    ld128((sp0 + 224u) & ~15u, c.r[v0]);
    st128((reg(c, a0) + 224u) & ~15u, c.r[v0]);
    li(c, v0, ld32((reg(c, s5))));
    li(c, v0, ld32((reg(c, v0) + 256u)));
    st32((reg(c, v0) + 4u), reg(c, v1));
    li(c, a0, ld32((reg(c, s5))));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 52u)));
    c.budget -= 11;
    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x0019C02Cu);
    c.budget -= 2;
    li(c, a0, sp0 + 352u); CALL(0x00154D40u, 0x0019C034u);
    li(c, v0, sp0 + 372u);
    c.r[v1].sd[0] = sx(0x004C0000u);
    st32((reg(c, v0)), 0u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, v0, sp0 + 368u);
    li(c, a0, sp0 + 352u);
    st32((reg(c, v0)), reg(c, v1));
    li(c, v0, sp0 + 376u);
    st32((reg(c, v0)), 0u);
    li(c, v0, sp0 + 380u);
    st32((reg(c, v0)), 0u);
    li(c, v0, sp0 + 384u);
    st16((reg(c, v0)), static_cast<std::uint16_t>(0u));
    li(c, v0, sp0 + 386u);
    st16((reg(c, v0)), static_cast<std::uint16_t>(0u));
    li(c, v1, ld32((reg(c, s0) + 68u)));
    li(c, v0, ld32((sp0 + 176u)));
    li(c, a2, ld32((reg(c, v1) + 4u)));
    c.r[v0].d[0] = ld16((reg(c, v0)));
    li(c, v1, ld32((reg(c, a2) + 20u)));
    li(c, a1, reg(c, v0) << 2);
    li(c, v0, ld32((reg(c, a2) + 24u)));
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, ld32((reg(c, v1))));
    c.budget -= 26;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x00153FE0u, 0x0019C09Cu);
    li(c, v0, sp0 + 384u);
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[s6].d[0] = ld16((reg(c, v0)));
    li(c, v0, reg(c, s6) << 6);
    c.budget -= 6;
    li(c, a0, reg(c, v0) + 16u); CALL(0x00100480u, 0x0019C0B4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s7].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[a2].sd[0] = sx(0x00150000u);
            li(c, s1, 0u + 1u);
            c.r[a0].d[0] = c.r[s7].d[0] + 0ull;
            li(c, a1, reg(c, a1) - 10816u);
            li(c, a2, reg(c, a2) - 10912u);
            li(c, a3, 0u + 64u);
            c.budget -= 9;
            c.r[t0].d[0] = c.r[s6].d[0] + 0ull; CALL(0x001022A0u, 0x0019C12Cu);
            c.budget -= 2;
            c.r[s7].d[0] = c.r[v0].d[0] + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0019C0C0u | kUnwind; return true; }
        } else {
            c.budget -= 1;
        }
    }
    li(c, v1, ld32((reg(c, s0) + 68u)));
    c.r[v0].d[0] = 0ll < c.r[s6].sd[0] ? 1ull : 0ull;
    c.r[s4].d[0] = 0ull + 0ull;
    li(c, v1, reg(c, v1) + reg(c, s3));
    c.budget -= 6;
    { const bool t = c.r[v0].d[0] != 0ull; st32((reg(c, v1) + 1340u), reg(c, s7));
        if (!t) {
            c.r[v1].sd[0] = sx(0x004C0000u);
            li(c, v1, reg(c, v1) - 22960u);
            li(c, v0, sp0 + 368u);
            st32((reg(c, v0)), reg(c, v1));
            c.budget -= 6;
            li(c, a0, sp0 + 352u); CALL(0x00154110u, 0x0019C0F0u);
            li(c, a0, sp0 + 352u);
            c.budget -= 3;
            c.r[a1].d[0] = 0ull + 0ull; CALL(0x00154CD0u, 0x0019C0FCu);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0019B2C0u | kUnwind; return true; } goto L_0019B2C0; } }
        }
    }
    c.r[s2].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 2;
    { bool again;
    do {
        li(c, v0, sp0 + 372u);
        li(c, v1, ld32((reg(c, v0))));
        c.r[t0].d[0] = 0ull + 0ull;
        li(c, a1, ld32((reg(c, s0) + 68u)));
        li(c, v0, ld32((sp0 + 160u)));
        li(c, v1, reg(c, v1) + reg(c, s2));
        li(c, a0, reg(c, s3) + reg(c, a1));
        li(c, a2, ld32((reg(c, a1) + 1336u)));
        li(c, a0, ld32((reg(c, a0) + 1340u)));
        li(c, v1, ld32((reg(c, v1))));
        li(c, a3, reg(c, s4) + reg(c, v0));
        li(c, v0, sp0 + 376u);
        li(c, v0, ld32((reg(c, v0))));
        li(c, a0, reg(c, a0) + reg(c, s1));
        c.budget -= 16;
        li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x0014CD50u, 0x0019C180u);
        li(c, a0, ld32((reg(c, s5))));
        c.r[a2].d[0] = c.r[s4].d[0] & 65535ull;
        li(c, v0, ld32((reg(c, s0) + 68u)));
        li(c, t9, ld32((reg(c, a0) + 276u)));
        li(c, v0, reg(c, s3) + reg(c, v0));
        li(c, v0, ld32((reg(c, v0) + 1340u)));
        li(c, t9, ld32((reg(c, t9) + 32u)));
        c.budget -= 9;
        li(c, a1, reg(c, v0) + reg(c, s1)); VCALL(0x0019C1A4u);
        li(c, s4, reg(c, s4) + 1u);
        li(c, s2, reg(c, s2) + 4u);
        c.r[v0].d[0] = c.r[s4].sd[0] < c.r[s6].sd[0] ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 64u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0019C140u | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0019C0D8u | kUnwind; return true; }
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, v0, sp0 + 368u);
    st32((reg(c, v0)), reg(c, v1));
    c.budget -= 6;
    li(c, a0, sp0 + 352u); CALL(0x00154110u, 0x0019C0F0u);
    li(c, a0, sp0 + 352u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x00154CD0u, 0x0019C0FCu);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0019B2C0u | kUnwind; return true; } goto L_0019B2C0; } }
L_0019C1CC:;
    c.budget -= 2;
    li(c, a0, 0u + 400u); CALL(0x00100590u, 0x0019C1D4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 1536u); CALL(0x00136ED0u, 0x0019C264u);
            c.budget -= 2;
            li(c, a0, reg(c, s1) + 64u); CALL(0x002B7680u, 0x0019C26Cu);
            c.r[v0].sd[0] = sx(0x004C0000u);
            c.r[v1].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 21424u);
            li(c, v1, reg(c, v1) - 21416u);
            st32((reg(c, s1) + 56u), reg(c, v0));
            c.r[v0].sd[0] = sx(0x004C0000u);
            st32((reg(c, s1) + 20u), reg(c, v1));
            li(c, v0, reg(c, v0) - 21404u);
            c.r[v1].sd[0] = sx(0x004C0000u);
            st32((reg(c, s1) + 36u), reg(c, v0));
            li(c, v1, reg(c, v1) - 21344u);
            st32((reg(c, s1) + 208u), reg(c, v1));
            c.r[v0].d[0] = 0ull | 65535ull;
            st32((reg(c, s1) + 224u), 0u);
            st32((reg(c, s1) + 228u), 0u);
            st32((reg(c, s1) + 232u), 0u);
            st32((reg(c, s1) + 236u), 0u);
            st32((reg(c, s1) + 240u), 0u);
            st16((reg(c, s1) + 244u), static_cast<std::uint16_t>(0u));
            st16((reg(c, s1) + 246u), static_cast<std::uint16_t>(0u));
            st16((reg(c, s1) + 248u), static_cast<std::uint16_t>(0u));
            st8((reg(c, s1) + 250u), static_cast<std::uint8_t>(0u));
            st8((reg(c, s1) + 251u), static_cast<std::uint8_t>(0u));
            st8((reg(c, s1) + 252u), static_cast<std::uint8_t>(0u));
            st32((reg(c, s1) + 256u), 0u);
            st32((reg(c, s1) + 260u), 0u);
            st32((reg(c, s1) + 264u), 0u);
            st16((reg(c, s1) + 268u), static_cast<std::uint16_t>(0u));
            st16((reg(c, s1) + 270u), static_cast<std::uint16_t>(0u));
            st16((reg(c, s1) + 272u), static_cast<std::uint16_t>(0u));
            st16((reg(c, s1) + 274u), static_cast<std::uint16_t>(reg(c, v0)));
            st32((reg(c, s1) + 276u), 0u);
            st32((reg(c, s1) + 280u), 0u);
            st32((reg(c, s1) + 284u), 0u);
            st32((reg(c, s1) + 288u), 0u);
            st32((reg(c, s1) + 292u), 0u);
            st32((reg(c, s1) + 296u), 0u);
            st32((reg(c, s1) + 300u), 0u);
            st32((reg(c, s1) + 304u), 0u);
            st16((reg(c, s1) + 308u), static_cast<std::uint16_t>(0u));
            st32((reg(c, s1) + 312u), 0u);
            st32((reg(c, s1) + 316u), 0u);
            st16((reg(c, s1) + 320u), static_cast<std::uint16_t>(0u));
            st32((reg(c, s1) + 324u), 0u);
            st32((reg(c, s1) + 328u), 0u);
            st16((reg(c, s1) + 332u), static_cast<std::uint16_t>(0u));
            st32((reg(c, s1) + 336u), 0u);
            st32((reg(c, s1) + 340u), 0u);
            st16((reg(c, s1) + 344u), static_cast<std::uint16_t>(0u));
            st32((reg(c, s1) + 348u), 0u);
            st16((reg(c, s1) + 352u), static_cast<std::uint16_t>(0u));
            st32((reg(c, s1) + 356u), 0u);
            st32((reg(c, s1) + 360u), 0u);
            st32((reg(c, s1) + 364u), 0u);
            st32((reg(c, s1) + 368u), 0u);
            st32((reg(c, s1) + 372u), 0u);
            st8((reg(c, s1) + 376u), static_cast<std::uint8_t>(0u));
            st8((reg(c, s1) + 377u), static_cast<std::uint8_t>(0u));
            st8((reg(c, s1) + 378u), static_cast<std::uint8_t>(0u));
            st32((reg(c, s1) + 380u), 0u);
            st8((reg(c, s1) + 384u), static_cast<std::uint8_t>(0u));
            st32((reg(c, s1) + 388u), 0u);
            c.budget -= 64;
            st32((reg(c, s1) + 392u), 0u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0019C1DCu | kUnwind; return true; }
        }
    }
    c.r[v1].d[0] = ld16((reg(c, s0) + 72u));
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, a0, ld32((reg(c, s0) + 68u)));
    li(c, v0, reg(c, v0) + 23240u);
    c.r[a2].d[0] = 0ull + 0ull;
    li(c, v1, reg(c, v1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a0));
    st32((reg(c, v1) + 1352u), reg(c, s1));
    c.r[v1].d[0] = ld16((reg(c, s0) + 72u));
    li(c, a1, ld32((reg(c, s0) + 68u)));
    li(c, v1, reg(c, v1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, a0, ld32((reg(c, a1) + 1336u)));
    li(c, v1, ld32((reg(c, v1) + 1352u)));
    st32((reg(c, v1) + 388u), reg(c, a0));
    c.r[v1].d[0] = ld16((reg(c, s0) + 72u));
    li(c, a1, ld32((reg(c, s0) + 68u)));
    li(c, a0, reg(c, v1) << 2);
    li(c, a0, reg(c, a0) + reg(c, a1));
    li(c, v1, reg(c, v1) << 1);
    li(c, a0, ld32((reg(c, a0) + 1352u)));
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.r[a1].d[0] = ld16((reg(c, v0)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 104u)));
    c.budget -= 27;
    c.r[a3].d[0] = 0ull + 0ull; VCALL(0x0019C248u);
    c.r[v1].d[0] = ld16((reg(c, s0)));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0019BED0u | kUnwind; return true; } goto L_0019BED0; } }
L_0019C36C:;
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, a0, reg(c, s0) + 76u);
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 5;
    li(c, a1, 0u + 2419u); VCALL(0x0019C380u);
    li(c, t9, ld32((reg(c, s0) + 92u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 76u); VCALL(0x0019C390u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00100270u, 0x0019C398u);
    st32((reg(c, gp) - 29100u), reg(c, v0));
    li(c, a0, reg(c, s0) + 76u);
    li(c, t9, ld32((reg(c, s0) + 92u)));
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.r[a2].d[0] = 0ull + 0ull;
    li(c, t9, ld32((reg(c, t9) + 20u)));
    c.budget -= 8;
    c.r[a3].d[0] = 0ull + 0ull; VCALL(0x0019C3B8u);
    c.r[v1].d[0] = ld16((reg(c, s0)));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0019BED0u | kUnwind; return true; } goto L_0019BED0; } }
}

// FUN_0019D000: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323B10. Evidencia: traduccion. Confianza: baja.
bool vec_func_0019D000(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    c.r[a2].sd[0] = sx(0x3F800000u);
    st64((sp0 + 32u), c.r[ra].d[0]);
    c.f[0] = reg(c, a2);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull;
    st32((sp0 + 96u), 0u);
    ld128((reg(c, s0) + 1312u) & ~15u, c.r[v1]);
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[12]);
    ld128((reg(c, s0) + 1296u) & ~15u, c.r[v0]);
    li(c, a0, sp0 + 64u);
    st32((sp0 + 100u), 0u);
    li(c, a1, sp0 + 144u);
    st32((sp0 + 104u), 0u);
    st32((sp0 + 108u), reg(c, a2));
    st32((sp0 + 112u), 0u);
    st128((sp0 + 96u) & ~15u, c.r[v1]);
    st32((sp0 + 116u), 0u);
    c.f[4] = ld32((sp0 + 96u));
    st32((sp0 + 120u), 0u);
    c.f[2] = ld32((sp0 + 100u));
    st32((sp0 + 124u), reg(c, a2));
    c.f[0] = ld32((sp0 + 104u));
    st128((sp0 + 112u) & ~15u, c.r[v0]);
    c.f[5] = ld32((sp0 + 112u));
    st32((sp0 + 156u), reg(c, a2));
    c.f[3] = ld32((sp0 + 116u));
    c.f[1] = ld32((sp0 + 120u));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 144u), c.f[4]);
    st32((sp0 + 148u), c.f[2]);
    c.budget -= 37;
    st32((sp0 + 152u), c.f[0]); CALL(0x00323B10u, 0x0019D094u);
    ld128((sp0 + 64u) & ~15u, c.r[v1]);
    c.r[a0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 48u), 0u);
    st32((sp0 + 52u), 0u);
    st32((sp0 + 56u), 0u);
    st32((sp0 + 60u), reg(c, a0));
    st32((sp0 + 140u), reg(c, a0));
    st128((sp0 + 144u) & ~15u, c.r[v1]);
    ld128((reg(c, s0) + 1312u) & ~15u, c.r[v1]);
    c.f[4] = ld32((sp0 + 144u));
    c.f[3] = ld32((sp0 + 148u));
    c.f[1] = ld32((sp0 + 152u));
    st128((sp0 + 48u) & ~15u, c.r[v1]);
    c.f[0] = ld32((sp0 + 48u));
    c.f[2] = ld32((sp0 + 52u));
    st32((reg(c, s1)), 0u);
    st32((reg(c, s1) + 4u), 0u);
    st32((reg(c, s1) + 8u), 0u);
    st32((reg(c, s1) + 12u), reg(c, a0));
    c.f[4] = fp::ee::add(c.fcr31, c.f[4], c.f[0]);
    c.f[0] = ld32((sp0 + 56u));
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    st32((sp0 + 128u), c.f[4]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 132u), c.f[2]);
    st32((sp0 + 136u), c.f[0]);
    ld128((sp0 + 128u) & ~15u, c.r[v1]);
    st128((reg(c, s1)) & ~15u, c.r[v1]);
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 33;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 160u);  c.pc = to; return true; }
}

// FUN_00267310: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 135C90, 13B1E0, 13D0A0, 13D2B0, 14CFD0, 14D5C0, 14D7B0, 14D940, 153FE0, 154110, 154CD0, 154D40, 15E640, 15E850, 15E9E0, 268230, 31A180, 31A290, 31C550, 321C40, 321E50, 329B50, 329C10, 3526C0, 3526F0, 379960. Evidencia: traduccion. Confianza: baja.
bool vec_func_00267310(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 320u); sp0 = reg(c, sp);
    st64((sp0 + 144u), c.r[ra].d[0]);
    st128((sp0 + 128u) & ~15u, c.r[s8]);
    st128((sp0 + 112u) & ~15u, c.r[s7]);
    c.r[s8].d[0] = c.r[a3].d[0] + 0ull;
    st128((sp0 + 96u) & ~15u, c.r[s6]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[t0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    c.budget -= 17;
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull; CALL(0x00135C90u, 0x00267354u);
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(0x0013B1E0u, 0x00267360u);
    c.budget -= 2;
    { const bool t = c.r[s4].d[0] == 0ull;  if (t) { goto L_00267520; } }
    li(c, v0, ld32((reg(c, s4))));
    st32((reg(c, s0) + 60u), reg(c, v0));
    li(c, v0, ld32((reg(c, s4) + 4u)));
    st32((reg(c, s0) + 64u), reg(c, v0));
    li(c, v0, ld32((reg(c, s4) + 8u)));
    st32((reg(c, s0) + 68u), reg(c, v0));
    c.budget -= 6;
L_00267380:;
    st32((reg(c, s0) + 356u), reg(c, s3));
    li(c, a0, 0u + 36u);
    c.budget -= 4;
    st16((reg(c, s0) + 332u), static_cast<std::uint16_t>(reg(c, s2))); CALL(0x00100590u, 0x00267390u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00154D40u, 0x002675B0u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22960u);
            st32((reg(c, s2) + 16u), reg(c, v0));
            st32((reg(c, s2) + 20u), 0u);
            st32((reg(c, s2) + 24u), 0u);
            st32((reg(c, s2) + 28u), 0u);
            st16((reg(c, s2) + 32u), static_cast<std::uint16_t>(0u));
            c.budget -= 9;
            st16((reg(c, s2) + 34u), static_cast<std::uint16_t>(0u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00267398u | kUnwind; return true; }
        }
    }
    st32((reg(c, s0) + 72u), reg(c, s2));
    li(c, a1, ld32((reg(c, s0) + 60u)));
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s0) + 72u))); CALL(0x00153FE0u, 0x002673A8u);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v0) - 4208u)));
    li(c, v0, 0u - 1u);
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0]; c.r[s3].d[0] = 0ull + 0ull;
        if (t) {
            c.r[s2].sd[0] = sx(0x00470000u);
            li(c, s2, reg(c, s2) - 4208u);
            c.budget -= 2;
            { bool again;
            do {
                c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2))));
                li(c, s3, reg(c, s3) + 1u);
                li(c, v0, ld32((reg(c, s0) + 72u)));
                li(c, a0, reg(c, v1) << 2);
                li(c, s2, reg(c, s2) + 2u);
                li(c, v1, ld32((reg(c, v0) + 20u)));
                li(c, v1, reg(c, v1) + reg(c, a0));
                li(c, v0, ld32((reg(c, v0) + 24u)));
                li(c, v1, ld32((reg(c, v1))));
                c.budget -= 11;
                li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x0013D0A0u, 0x00267608u);
                c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2))));
                li(c, v0, 0u - 1u);
                c.budget -= 4;
                again = c.r[v1].d[0] != c.r[v0].d[0];
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002675DCu | kUnwind; return true; } }
            } while (again); }
            c.budget -= 2;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002673BCu | kUnwind; return true; }
        }
    }
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v0) - 4160u)));
    li(c, v0, 0u - 1u);
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0]; c.r[s2].d[0] = 0ull + 0ull;
        if (t) {
            c.r[s3].sd[0] = sx(0x00470000u);
            li(c, s3, reg(c, s3) - 4160u);
            c.budget -= 2;
            { bool again;
            do {
                c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s3))));
                li(c, s2, reg(c, s2) + 1u);
                li(c, v0, ld32((reg(c, s0) + 72u)));
                li(c, a0, reg(c, v1) << 2);
                li(c, s3, reg(c, s3) + 2u);
                li(c, v1, ld32((reg(c, v0) + 20u)));
                li(c, v1, reg(c, v1) + reg(c, a0));
                li(c, v0, ld32((reg(c, v0) + 24u)));
                li(c, v1, ld32((reg(c, v1))));
                c.budget -= 11;
                li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x0013D2B0u, 0x00267654u);
                c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s3))));
                li(c, v0, 0u - 1u);
                c.budget -= 4;
                again = c.r[v1].d[0] != c.r[v0].d[0];
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00267628u | kUnwind; return true; } }
            } while (again); }
            c.budget -= 2;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002673D0u | kUnwind; return true; }
        }
    }
    c.r[a0].sd[0] = sx(0x00470000u);
    li(c, v0, 0u - 1u);
    c.r[s4].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a0) - 4128u)));
    c.r[v1].d[0] = 0ull + 0ull;
    c.budget -= 6;
    { const bool t = c.r[s4].d[0] == c.r[v0].d[0]; st16((reg(c, s0) + 270u), static_cast<std::uint16_t>(0u));
        if (!t) {
            c.r[a0].sd[0] = sx(0x00470000u);
            li(c, t0, 0u + 1u);
            li(c, a0, reg(c, a0) - 4128u);
            c.budget -= 3;
            { bool again;
            do {
                c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a0))));
                li(c, v1, reg(c, v1) + 1u);
                li(c, a1, ld32((reg(c, s0) + 72u)));
                li(c, a3, reg(c, a2) << 2);
                li(c, a2, ld32((reg(c, a1) + 20u)));
                li(c, a2, reg(c, a2) + reg(c, a3));
                li(c, a1, ld32((reg(c, a1) + 24u)));
                li(c, a2, ld32((reg(c, a2))));
                li(c, a2, reg(c, a1) + reg(c, a2));
                li(c, a1, ld32((reg(c, a2) + 16u)));
                c.r[a1].d[0] = 0ull < c.r[a1].d[0] ? 1ull : 0ull;
                c.budget -= 13;
                { const bool t = c.r[a1].d[0] != 0ull; li(c, a0, reg(c, a0) + 2u);
                    if (!t) {
                        li(c, a1, ld32((reg(c, a2) + 12u)));
                        c.budget -= 3;
                        if (c.r[a1].d[0] != 0ull) {
                            li(c, a1, reg(c, a2) + reg(c, a1));
                            c.budget -= 3;
                            { const bool t = 0ull == 0ull; st32((reg(c, a2) + 12u), reg(c, a1));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00267434u | kUnwind; return true; } goto L_00267434; } }
                        }
L_00267434:;
                        st32((reg(c, a2) + 16u), reg(c, t0));
                        c.budget -= 1;
                    }
                }
                c.r[a3].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a2) + 8u)));
                c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a0))));
                c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 270u)));
                li(c, a2, reg(c, a2) + reg(c, a3));
                c.budget -= 6;
                again = c.r[a1].d[0] != c.r[v0].d[0]; st16((reg(c, s0) + 270u), static_cast<std::uint16_t>(reg(c, a2)));
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002673F4u | kUnwind; return true; } }
            } while (again); }
        }
    }
    c.r[s6].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 270u)));
    c.r[s5].d[0] = 0ull + 0ull;
    c.r[s3].d[0] = 0ull + 0ull;
    c.r[s2].d[0] = 0ull + 0ull;
    li(c, v0, reg(c, s6) << 6);
    c.budget -= 7;
    li(c, a0, reg(c, v0) + 16u); CALL(0x00100480u, 0x0026746Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[a1].sd[0] = sx(0x00180000u);
            c.r[t0].d[0] = c.r[s6].d[0] + 0ull;
            li(c, s5, 0u + 1u);
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            li(c, a1, reg(c, a1) - 17008u);
            c.r[a2].d[0] = 0ull + 0ull;
            c.budget -= 8;
            li(c, a3, 0u + 64u); CALL(0x001022A0u, 0x00267698u);
            c.budget -= 2;
            c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00267474u | kUnwind; return true; }
        }
    }
    li(c, v0, 0u - 1u);
    c.budget -= 3;
    { const bool t = c.r[s4].d[0] == c.r[v0].d[0]; st32((reg(c, s0) + 272u), reg(c, s1));  if (t) { goto L_002676B0; } }
    c.r[a0].sd[0] = sx(0x00470000u);
    c.r[v1].d[0] = 0ull + 0ull;
    li(c, a0, reg(c, a0) - 4128u);
    c.budget -= 3;
L_0026748C:;
    c.r[a3].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a0))));
    li(c, s3, reg(c, s3) + 1u);
    li(c, a2, ld32((reg(c, s0) + 72u)));
    c.r[a1].d[0] = 0ull + 0ull;
    li(c, t0, reg(c, a3) << 2);
    li(c, a3, ld32((reg(c, a2) + 20u)));
    li(c, a3, reg(c, a3) + reg(c, t0));
    li(c, a2, ld32((reg(c, a2) + 24u)));
    li(c, a3, ld32((reg(c, a3))));
    li(c, t1, reg(c, a2) + reg(c, a3));
    li(c, a2, ld32((reg(c, t1) + 8u)));
    c.r[at].d[0] = 0ull < c.r[a2].d[0] ? 1ull : 0ull;
    c.budget -= 14;
    { const bool t = c.r[at].d[0] == 0ull; li(c, a0, reg(c, a0) + 2u);  if (t) { goto L_002676A0; } }
    c.r[t2].d[0] = 0ull + 0ull;
    c.budget -= 1;
    { bool again;
    do {
        li(c, a3, ld32((reg(c, t1) + 12u)));
        li(c, a2, ld32((reg(c, s0) + 272u)));
        li(c, a1, reg(c, a1) + 1u);
        li(c, s2, reg(c, s2) + 1u);
        li(c, t0, reg(c, a3) + reg(c, t2));
        li(c, a3, reg(c, a2) + reg(c, v1));
        li(c, t2, reg(c, t2) + 96u);
        ld128((reg(c, t0)) & ~15u, c.r[a2]);
        st128((reg(c, a3)) & ~15u, c.r[a2]);
        ld128((reg(c, t0) + 16u) & ~15u, c.r[a2]);
        st128((reg(c, a3) + 16u) & ~15u, c.r[a2]);
        ld128((reg(c, t0) + 32u) & ~15u, c.r[a2]);
        st128((reg(c, a3) + 32u) & ~15u, c.r[a2]);
        ld128((reg(c, t0) + 48u) & ~15u, c.r[a2]);
        st128((reg(c, a3) + 48u) & ~15u, c.r[a2]);
        li(c, a2, ld32((reg(c, t1) + 8u)));
        c.r[a2].d[0] = c.r[a1].d[0] < c.r[a2].d[0] ? 1ull : 0ull;
        c.budget -= 19;
        again = c.r[a2].d[0] != 0ull; li(c, v1, reg(c, v1) + 64u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002674C8u | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a0))));  if (t) { goto L_002676A4; } }
L_00267520:;
    c.budget -= 2;
    li(c, a0, 0u + 36u); CALL(0x00100590u, 0x00267528u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s4].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s4].d[0] + 0ull; CALL(0x00154D40u, 0x00267584u);
            st32((reg(c, s4) + 20u), 0u);
            st32((reg(c, s4) + 24u), 0u);
            st32((reg(c, s4) + 28u), 0u);
            c.budget -= 5;
            st16((reg(c, s4) + 32u), static_cast<std::uint16_t>(0u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00267530u | kUnwind; return true; }
        }
    }
    st32((reg(c, s0) + 344u), reg(c, s4));
    li(c, v0, 0u + 1u);
    li(c, v1, ld32((reg(c, s0) + 344u)));
    st16((reg(c, v1) + 32u), static_cast<std::uint16_t>(0u));
    st8((reg(c, v1) + 34u), static_cast<std::uint8_t>(reg(c, v0)));
    li(c, a0, ld32((reg(c, s0) + 344u)));
    c.budget -= 6;
    for (;;) {
        li(c, v0, 0u + 1000u);
        c.r[v1].d[0] = ld16((reg(c, a0) + 32u));
        c.budget -= 4;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            c.budget -= 2;
            CALL(0x00268230u, 0x002675A0u);
            c.budget -= 2;
            li(c, a0, ld32((reg(c, s0) + 344u)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00267548u | kUnwind; return true; } continue;
        }
        break;
    }
    li(c, v0, ld32((reg(c, a0) + 20u)));
    st32((reg(c, s0) + 60u), reg(c, v0));
    li(c, v0, ld32((reg(c, s0) + 344u)));
    li(c, v0, ld32((reg(c, v0) + 24u)));
    st32((reg(c, s0) + 64u), reg(c, v0));
    li(c, v0, ld32((reg(c, s0) + 344u)));
    li(c, v0, ld32((reg(c, v0) + 28u)));
    c.budget -= 9;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 68u), reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00267380u | kUnwind; return true; } goto L_00267380; } }
L_002676A0:;
    c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a0))));
    c.budget -= 1;
L_002676A4:;
    c.budget -= 2;
    { const bool t = c.r[a1].d[0] != c.r[v0].d[0];  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026748Cu | kUnwind; return true; } goto L_0026748C; } }
    c.budget -= 1;
L_002676B0:;
    c.budget -= 2;
    li(c, a0, 0u + 496u); CALL(0x00100590u, 0x002676B8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            li(c, a1, 0u + 100u);
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
            c.budget -= 5;
            c.r[a3].d[0] = c.r[a1].d[0] + 0ull; CALL(0x0031A290u, 0x00267AD8u);
            li(c, s1, reg(c, s2) + 240u);
            li(c, a1, 0u + 16u);
            li(c, a0, reg(c, s1) + 4u);
            c.r[a2].d[0] = 0ull + 0ull;
            c.budget -= 6;
            st32((reg(c, s2) + 240u), reg(c, a0)); CALL(0x00321E50u, 0x00267AF0u);
            c.budget -= 2;
            li(c, a0, reg(c, s1) + 32u); CALL(0x0031C550u, 0x00267AF8u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            st32((reg(c, s1) + 240u), reg(c, s1));
            li(c, v0, reg(c, v0) - 27056u);
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            st32((reg(c, s2) + 144u), reg(c, v0));
            c.budget -= 7;
            li(c, a1, reg(c, s2) + 272u); CALL(0x0031A180u, 0x00267B14u);
            c.budget -= 2;
            li(c, a0, 0u + 496u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002676C4u | kUnwind; return true; }
        } else {
            li(c, a0, 0u + 496u);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    st32((reg(c, s0) + 112u), reg(c, s2)); CALL(0x00100590u, 0x002676CCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            li(c, a1, 0u + 100u);
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
            c.budget -= 5;
            c.r[a3].d[0] = c.r[a1].d[0] + 0ull; CALL(0x0031A290u, 0x00267B30u);
            li(c, s1, reg(c, s2) + 240u);
            li(c, a1, 0u + 16u);
            li(c, a0, reg(c, s1) + 4u);
            c.r[a2].d[0] = 0ull + 0ull;
            c.budget -= 6;
            st32((reg(c, s2) + 240u), reg(c, a0)); CALL(0x00321E50u, 0x00267B48u);
            c.budget -= 2;
            li(c, a0, reg(c, s1) + 32u); CALL(0x0031C550u, 0x00267B50u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            st32((reg(c, s1) + 240u), reg(c, s1));
            li(c, v0, reg(c, v0) - 27056u);
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            st32((reg(c, s2) + 144u), reg(c, v0));
            c.budget -= 7;
            li(c, a1, reg(c, s2) + 272u); CALL(0x0031A180u, 0x00267B6Cu);
            c.budget -= 2;
            li(c, a0, 0u + 928u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002676D8u | kUnwind; return true; }
        } else {
            li(c, a0, 0u + 928u);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    st32((reg(c, s0) + 116u), reg(c, s2)); CALL(0x00100590u, 0x002676E0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            li(c, a1, ld32((reg(c, gp) - 28672u)));
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 4;
            li(c, a2, 0u + 16384u); CALL(0x0015E9E0u, 0x002676F8u);
        }
    }
    c.budget -= 2;
    st32((reg(c, s0) + 108u), reg(c, s1)); CALL(0x003526C0u, 0x00267700u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, s1, c.f[0]);
    c.budget -= 4;
    CALL(0x003526F0u, 0x00267710u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    st32((sp0 + 220u), reg(c, s1));
    st32((sp0 + 208u), 0u);
    st32((sp0 + 212u), 0u);
    li(c, v0, c.f[0]);
    st32((sp0 + 216u), reg(c, v0));
    li(c, a0, ld32((reg(c, s0) + 108u)));
    c.budget -= 10;
    li(c, a1, sp0 + 208u); CALL(0x0015E640u, 0x00267738u);
    li(c, v0, ld32((reg(c, s0) + 108u)));
    li(c, v0, ld32((reg(c, v0) + 236u)));
    st8((reg(c, v0) + 324u), static_cast<std::uint8_t>(0u));
    li(c, a0, ld32((reg(c, s0) + 108u)));
    c.budget -= 6;
    li(c, a1, 0u + 1u); CALL(0x0015E850u, 0x00267750u);
    li(c, v0, ld32((reg(c, s0) + 108u)));
    li(c, v1, 0u + 1u);
    st8((reg(c, v0) + 228u), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, v0, ld32((reg(c, s0) + 108u)));
    li(c, a0, ld32((reg(c, v0) + 560u)));
    li(c, a2, ld32((reg(c, a0) + 16u)));
    c.budget -= 8;
    li(c, a1, ld32((reg(c, s0) + 112u))); CALL(0x00321C40u, 0x00267770u);
    li(c, v0, ld32((reg(c, s0) + 108u)));
    li(c, a0, ld32((reg(c, v0) + 560u)));
    li(c, a2, ld32((reg(c, a0) + 16u)));
    c.budget -= 5;
    li(c, a1, ld32((reg(c, s0) + 116u))); CALL(0x00321C40u, 0x00267784u);
    li(c, v0, ld32((reg(c, gp) - 28984u)));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00267B74; } }
L_00267790:;
    li(c, v0, ld32((reg(c, gp) - 28980u)));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00267BC4; } }
L_0026779C:;
    c.budget -= 2;
    li(c, a0, 0u + 80u); CALL(0x00100480u, 0x002677A4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[a2].sd[0] = sx(0x00150000u);
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            li(c, a1, reg(c, a1) - 9920u);
            li(c, a2, reg(c, a2) - 10080u);
            li(c, a3, 0u + 16u);
            c.budget -= 8;
            li(c, t0, 0u + 4u); CALL(0x001022A0u, 0x002677CCu);
            c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 1;
        }
    }
    st32((reg(c, s0) + 120u), reg(c, s1));
    c.r[s2].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 3;
    { bool again;
    do {
        li(c, v0, ld32((reg(c, s0) + 120u)));
        li(c, a1, 0u + 256u);
        c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
        c.r[a3].d[0] = 0ull + 0ull;
        li(c, t0, 0u + 1u);
        c.budget -= 7;
        li(c, a0, reg(c, v0) + reg(c, s1)); CALL(0x0014D7B0u, 0x002677F8u);
        li(c, s2, reg(c, s2) + 1u);
        c.r[v0].d[0] = c.r[s2].sd[0] < 4ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 16u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002677DCu | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    li(c, a0, sp0 + 272u); CALL(0x00154D40u, 0x00267810u);
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, s6, sp0 + 292u);
    li(c, s7, sp0 + 296u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, v0, sp0 + 288u);
    st32((sp0 + 300u), 0u);
    st16((sp0 + 304u), static_cast<std::uint16_t>(0u));
    li(c, a0, sp0 + 272u);
    st32((reg(c, v0)), reg(c, v1));
    st32((reg(c, s6)), 0u);
    st32((reg(c, s7)), 0u);
    st16((sp0 + 306u), static_cast<std::uint16_t>(0u));
    li(c, v0, ld32((reg(c, s0) + 72u)));
    li(c, v1, ld32((reg(c, v0) + 20u)));
    li(c, v0, ld32((reg(c, v0) + 24u)));
    li(c, v1, ld32((reg(c, v1) + 4u)));
    c.budget -= 18;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x00153FE0u, 0x00267858u);
    c.r[s1].sd[0] = sx(0x00470000u);
    c.r[s5].d[0] = 0ull + 0ull;
    c.r[s3].d[0] = c.r[s0].d[0] + 0ull;
    c.r[s2].d[0] = 0ull + 0ull;
    li(c, s1, reg(c, s1) - 4112u);
    c.budget -= 5;
    { bool again;
    do {
        c.budget -= 2;
        li(c, a0, 0u + 64u); CALL(0x00100590u, 0x00267874u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[s4].d[0] = c.r[v0].d[0] + 0ull;
            if (!t) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s4].d[0] + 0ull; CALL(0x0014D5C0u, 0x00267884u);
                c.budget -= 1;
            }
        }
        st32((reg(c, s3) + 128u), reg(c, s4));
        li(c, a2, ld32((reg(c, s6))));
        c.r[a3].d[0] = c.r[s5].d[0] + 0ull;
        c.r[v1].d[0] = ld16((reg(c, s1)));
        c.r[t0].d[0] = 0ull + 0ull;
        li(c, a1, ld32((reg(c, s7))));
        li(c, v0, ld32((reg(c, s0) + 120u)));
        li(c, a0, ld32((reg(c, s3) + 128u)));
        li(c, a2, reg(c, a2) + reg(c, s2));
        li(c, t1, ld32((reg(c, a2))));
        li(c, v1, reg(c, v1) << 4);
        li(c, a2, reg(c, v0) + reg(c, v1));
        c.budget -= 14;
        li(c, a1, reg(c, a1) + reg(c, t1)); CALL(0x0014CFD0u, 0x002678C0u);
        li(c, s5, reg(c, s5) + 1u);
        li(c, s3, reg(c, s3) + 4u);
        c.r[v0].d[0] = c.r[s5].sd[0] < 18ll ? 1ull : 0ull;
        li(c, s2, reg(c, s2) + 4u);
        c.budget -= 6;
        again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 2u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026786Cu | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, v0, sp0 + 288u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, a0, sp0 + 272u);
    c.budget -= 5;
    st32((reg(c, v0)), reg(c, v1)); CALL(0x00154110u, 0x00267C3Cu);
    li(c, a0, sp0 + 272u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x00154CD0u, 0x00267C48u);
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x002678E0u | kUnwind; return true; }
    c.budget -= 2;
    li(c, a0, 0u + 16u); CALL(0x00100590u, 0x002678E8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0014D940u, 0x002678F8u);
        }
    }
    st32((reg(c, s0) + 124u), reg(c, s1));
    li(c, a1, 0u + 256u);
    li(c, a0, ld32((reg(c, s0) + 124u)));
    c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
    c.r[a3].d[0] = 0ull + 0ull;
    c.budget -= 7;
    li(c, t0, 0u + 1u); CALL(0x0014D7B0u, 0x00267914u);
    c.budget -= 2;
    li(c, a0, sp0 + 224u); CALL(0x00154D40u, 0x0026791Cu);
    c.r[v0].sd[0] = sx(0x004C0000u);
    li(c, s1, sp0 + 244u);
    li(c, s6, sp0 + 248u);
    li(c, s7, sp0 + 240u);
    li(c, v0, reg(c, v0) - 22960u);
    st32((sp0 + 252u), 0u);
    st16((sp0 + 256u), static_cast<std::uint16_t>(0u));
    st32((reg(c, s7)), reg(c, v0));
    st32((reg(c, s1)), 0u);
    st32((reg(c, s6)), 0u);
    st16((sp0 + 258u), static_cast<std::uint16_t>(0u));
    li(c, a1, ld32((reg(c, s0) + 68u)));
    c.budget -= 14;
    li(c, a0, sp0 + 224u); CALL(0x00153FE0u, 0x00267954u);
    c.r[s5].d[0] = 0ull + 0ull;
    c.r[s3].d[0] = c.r[s0].d[0] + 0ull;
    c.r[s2].d[0] = 0ull + 0ull;
    c.budget -= 3;
    { bool again;
    do {
        c.budget -= 2;
        li(c, a0, 0u + 64u); CALL(0x00100590u, 0x00267968u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[s4].d[0] = c.r[v0].d[0] + 0ull;
            if (!t) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s4].d[0] + 0ull; CALL(0x0014D5C0u, 0x00267978u);
            }
        }
        st32((reg(c, s3) + 200u), reg(c, s4));
        li(c, v1, ld32((reg(c, s1))));
        li(c, a3, reg(c, s5) + 1000u);
        li(c, v0, ld32((reg(c, s6))));
        c.r[t0].d[0] = 0ull + 0ull;
        li(c, a0, ld32((reg(c, s3) + 200u)));
        li(c, a2, ld32((reg(c, s0) + 124u)));
        li(c, v1, reg(c, v1) + reg(c, s2));
        li(c, v1, ld32((reg(c, v1))));
        c.budget -= 11;
        li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x0014CFD0u, 0x002679A4u);
        li(c, s5, reg(c, s5) + 1u);
        li(c, s3, reg(c, s3) + 4u);
        c.r[v0].d[0] = c.r[s5].sd[0] < 12ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull; li(c, s2, reg(c, s2) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00267960u | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    c.r[v0].sd[0] = sx(0x004C0000u);
    li(c, a0, sp0 + 224u);
    li(c, v0, reg(c, v0) - 22960u);
    c.budget -= 4;
    st32((reg(c, s7)), reg(c, v0)); CALL(0x00154110u, 0x00267C60u);
    li(c, a0, sp0 + 224u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x00154CD0u, 0x00267C6Cu);
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x002679C0u | kUnwind; return true; }
    c.budget -= 2;
    st8((reg(c, s0) + 248u), static_cast<std::uint8_t>(0u)); CALL(0x00379960u, 0x002679C8u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        li(c, v1, 0u + 2u);
        c.budget -= 3;
        st16((reg(c, s0) + 328u), static_cast<std::uint16_t>(reg(c, v1)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00267A00u | kUnwind; return true; }
    } else {
        c.r[v1].sd[0] = sx(0x00520000u);
        li(c, a1, 0u + 2u);
        c.r[v1].d[0] = ld8((reg(c, v1) + 32444u));
        c.budget -= 5;
        if (c.r[v1].d[0] == c.r[a1].d[0]) {
            c.budget -= 2;
            st16((reg(c, s0) + 328u), static_cast<std::uint16_t>(0u));
        } else {
            c.r[v1].sd[0] = sx(0x00520000u);
            li(c, a0, 0u + 1u);
            st8((reg(c, v1) + 32444u), static_cast<std::uint8_t>(reg(c, a1)));
            st16((reg(c, s0) + 332u), static_cast<std::uint16_t>(0u));
            st16((reg(c, s0) + 328u), static_cast<std::uint16_t>(reg(c, a0)));
            c.budget -= 5;
        }
    }
    st16((reg(c, s0) + 250u), static_cast<std::uint16_t>(0u));
    li(c, a0, 0u + 1u);
    st16((reg(c, s0) + 252u), static_cast<std::uint16_t>(reg(c, a0)));
    li(c, v1, 0u + 3u);
    st16((reg(c, s0) + 254u), static_cast<std::uint16_t>(reg(c, v1)));
    li(c, v1, 0u + 2u);
    st16((reg(c, s0) + 256u), static_cast<std::uint16_t>(reg(c, v1)));
    li(c, v1, 0u + 4u);
    st16((reg(c, s0) + 258u), static_cast<std::uint16_t>(reg(c, v1)));
    st16((reg(c, s0) + 260u), static_cast<std::uint16_t>(reg(c, a0)));
    st16((reg(c, s0) + 262u), static_cast<std::uint16_t>(reg(c, a0)));
    st16((reg(c, s0) + 264u), static_cast<std::uint16_t>(reg(c, a0)));
    c.r[v1].d[0] = ld16((reg(c, s0) + 328u));
    c.budget -= 15;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        st16((reg(c, s0) + 266u), static_cast<std::uint16_t>(0u));
    } else {
        st16((reg(c, s0) + 266u), static_cast<std::uint16_t>(reg(c, a0)));
        c.budget -= 1;
    }
    li(c, v1, 0u + 1u);
    li(c, a1, reg(c, s0) + 128u);
    st16((reg(c, s0) + 268u), static_cast<std::uint16_t>(reg(c, v1)));
    li(c, a0, reg(c, s0) + 200u);
    li(c, a2, ld32((reg(c, s0) + 72u)));
    li(c, v1, 0u - 2u);
    st32((reg(c, s0) + 284u), reg(c, a2));
    st32((reg(c, s0) + 296u), reg(c, a1));
    st32((reg(c, s0) + 300u), reg(c, a0));
    li(c, a0, ld32((reg(c, s0) + 108u)));
    st32((reg(c, s0) + 304u), reg(c, a0));
    li(c, a0, ld32((reg(c, s0) + 112u)));
    st32((reg(c, s0) + 308u), reg(c, a0));
    li(c, a0, ld32((reg(c, s0) + 116u)));
    st32((reg(c, s0) + 312u), reg(c, a0));
    c.r[a0].d[0] = ld16((reg(c, s0) + 328u));
    st16((reg(c, s0) + 316u), static_cast<std::uint16_t>(reg(c, a0)));
    li(c, a0, ld32((reg(c, s0) + 64u)));
    st32((reg(c, s0) + 320u), reg(c, a0));
    li(c, a0, ld32((reg(c, s0) + 356u)));
    st32((reg(c, s0) + 324u), reg(c, a0));
    c.r[a0].d[0] = ld16((reg(c, s0) + 332u));
    st16((reg(c, s0) + 318u), static_cast<std::uint16_t>(reg(c, a0)));
    li(c, a0, ld32((reg(c, s0) + 124u)));
    st32((reg(c, s0) + 288u), reg(c, a0));
    st32((reg(c, s0) + 292u), reg(c, s8));
    st8((reg(c, s0) + 336u), static_cast<std::uint8_t>(0u));
    st16((reg(c, s0) + 334u), static_cast<std::uint16_t>(reg(c, v1)));
    st8((reg(c, s0) + 340u), static_cast<std::uint8_t>(0u));
    c.budget -= 31;
    st8((reg(c, s0) + 360u), static_cast<std::uint8_t>(0u));
    c.r[ra].d[0] = ld64((sp0 + 144u));
    ld128((sp0 + 128u) & ~15u, c.r[s8]);
    ld128((sp0 + 112u) & ~15u, c.r[s7]);
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 12;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 320u);  c.pc = to; return true; }
L_00267B74:;
    c.budget -= 2;
    li(c, a0, 0u + 48u); CALL(0x00100590u, 0x00267B7Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.r[v1].sd[0] = sx(0x3ECC0000u);
            st32((sp0 + 188u), reg(c, v0));
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.r[v0].d[0] = c.r[v1].d[0] | 52429ull;
            li(c, a1, sp0 + 176u);
            st32((sp0 + 176u), reg(c, v0));
            st32((sp0 + 180u), reg(c, v0));
            c.budget -= 10;
            st32((sp0 + 184u), reg(c, v0)); CALL(0x00329C10u, 0x00267BB4u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 10288u);
            c.budget -= 4;
            st32((reg(c, s1) + 32u), reg(c, v0));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00267B84u | kUnwind; return true; }
        }
    }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, gp) - 28984u), reg(c, s1));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00267790u | kUnwind; return true; } goto L_00267790; } }
L_00267BC4:;
    c.budget -= 2;
    li(c, a0, 0u + 64u); CALL(0x00100590u, 0x00267BCCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[v0].sd[0] = sx(0x3F000000u);
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            st32((sp0 + 196u), reg(c, v0));
            li(c, a1, sp0 + 160u);
            c.r[v0].sd[0] = sx(0xBF800000u);
            li(c, a2, sp0 + 192u);
            st32((sp0 + 200u), reg(c, v0));
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 192u), 0u);
            st32((sp0 + 204u), reg(c, v0));
            st32((sp0 + 160u), reg(c, v0));
            st32((sp0 + 164u), reg(c, v0));
            st32((sp0 + 168u), reg(c, v0));
            c.budget -= 15;
            st32((sp0 + 172u), 0u); CALL(0x00329B50u, 0x00267C18u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 10320u);
            c.budget -= 4;
            st32((reg(c, s1) + 32u), reg(c, v0));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00267BD4u | kUnwind; return true; }
        }
    }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, gp) - 28980u), reg(c, s1));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026779Cu | kUnwind; return true; } goto L_0026779C; } }
}

// FUN_00268820: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1363C0, 1408C0, 140900, 142380, 142CC0, 142DF0, 1CC8C0, 268D80, 3B14B0, 3B1740, 3B17B0, 3B1890, 3B18A0; 3 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00268820(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
L_00268820:;
    for (;;) {
        li(c, sp, reg(c, sp) - 128u); sp0 = reg(c, sp);
        st64((sp0 + 32u), c.r[ra].d[0]);
        st128((sp0 + 16u) & ~15u, c.r[s0]);
        st32((sp0), c.f[20]);
        c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        li(c, v0, ld32((reg(c, a0) + 20u)));
        c.r[at].d[0] = c.r[v0].d[0] < static_cast<std::uint64_t>(9ll) ? 1ull : 0ull;
        c.budget -= 9;
        { const bool t = c.r[at].d[0] == 0ull; c.f[20] = c.f[12];  if (t) { goto L_00268CD8; } }
        c.r[v1].sd[0] = sx(0x00470000u);
        li(c, v0, reg(c, v0) << 2);
        li(c, v1, reg(c, v1) - 4048u);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, ld32((reg(c, v0))));
        c.budget -= 7;
        { const std::uint32_t tt = reg(c, v0); c.pc = tt; switch (tt) { case 0x00268820u: goto L_00268820; case 0x00268860u: goto L_00268860; case 0x00268918u: goto L_00268918; case 0x0026892Cu: goto L_0026892C; case 0x0026893Cu: goto L_0026893C; case 0x00268948u: goto L_00268948; case 0x002689A8u: goto L_002689A8; case 0x002689BCu: goto L_002689BC; case 0x002689C4u: goto L_002689C4; case 0x002689D0u: goto L_002689D0; case 0x002689F4u: goto L_002689F4; case 0x00268AA4u: goto L_00268AA4; case 0x00268AB0u: goto L_00268AB0; case 0x00268AB8u: goto L_00268AB8; case 0x00268AC4u: goto L_00268AC4; case 0x00268AD4u: goto L_00268AD4; case 0x00268B00u: goto L_00268B00; case 0x00268B08u: goto L_00268B08; case 0x00268B10u: goto L_00268B10; case 0x00268B1Cu: goto L_00268B1C; case 0x00268B28u: goto L_00268B28; case 0x00268B58u: goto L_00268B58; case 0x00268B94u: goto L_00268B94; case 0x00268BD4u: goto L_00268BD4; case 0x00268BE4u: goto L_00268BE4; case 0x00268BECu: goto L_00268BEC; case 0x00268C00u: goto L_00268C00; case 0x00268C14u: goto L_00268C14; case 0x00268C54u: goto L_00268C54; case 0x00268C64u: goto L_00268C64; case 0x00268C6Cu: goto L_00268C6C; case 0x00268C80u: goto L_00268C80; case 0x00268CC8u: goto L_00268CC8; case 0x00268CD8u: goto L_00268CD8; case 0x00268CECu: goto L_00268CEC; case 0x00268D18u: goto L_00268D18; case 0x00268D28u: goto L_00268D28; case 0x00268D34u: goto L_00268D34; case 0x00268D3Cu: goto L_00268D3C; default: break; } return tail(c, tt, depth); }
        break;
    }
L_00268860:;
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[1] = ld32((reg(c, v0) - 4232u));
    c.f[2] = ld32((reg(c, s0) + 28u));
    c.r[v0].sd[0] = sx(0x42B40000u);
    c.f[0] = reg(c, v0);
    c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[20]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    fpu_compare(c, fp::key(c.f[2]) <= fp::key(c.f[0]));
    c.budget -= 10;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s0) + 28u), c.f[2]);  if (t) { goto L_00268CD8; } }
    c.f[2] = ld32((reg(c, s0) + 24u));
    c.r[v1].sd[0] = sx(0x3C360000u);
    c.r[v1].d[0] = c.r[v1].d[0] | 2913ull;
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[1] = 0u;
    c.f[3] = reg(c, v1);
    c.f[0] = reg(c, v0);
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[20]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 13;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s0) + 24u), c.f[1]);  if (t) { goto L_00268CD8; } }
    st32((reg(c, s0) + 24u), c.f[0]);
    li(c, v0, 0u + 1u);
    li(c, v1, ld32((reg(c, s0))));
    c.r[v1].d[0] = ld16((reg(c, v1) + 32u));
    c.budget -= 6;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].d[0] = ld8((reg(c, s0) + 88u));
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            c.r[a1].d[0] = 0ull + static_cast<std::uint64_t>(6ll);
            li(c, a0, ld32((reg(c, s0) + 52u)));
            li(c, t9, ld32((reg(c, a0) + 768u)));
            li(c, t9, ld32((reg(c, t9) + 180u)));
            c.budget -= 5;
            VCALL(0x0026892Cu);
            li(c, v0, 0u + 1u);
            st8((reg(c, s0) + 88u), static_cast<std::uint8_t>(reg(c, v0)));
            c.budget -= 4;
            li(c, a0, ld32((reg(c, s0) + 52u))); CALL(0x00140900u, 0x0026893Cu);
            li(c, v0, 0u + 3u);
            c.budget -= 3;
            { const bool t = 0ull == 0ull; st32((reg(c, s0) + 20u), reg(c, v0));  if (t) { goto L_00268CD8; } }
        }
    }
    li(c, a0, ld32((reg(c, s0) + 40u)));
    li(c, v0, 0u + 1u);
    li(c, v1, ld32((reg(c, s0) + 84u)));
    li(c, a0, reg(c, a0) << 1);
    li(c, v1, reg(c, v1) + reg(c, a0));
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v1))));
    c.budget -= 8;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        c.budget -= 2;
        c.r[a1].d[0] = 0ull + static_cast<std::uint64_t>(5ll);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00268918u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0x00470000u);
        li(c, v0, reg(c, v0) - 4264u);
        li(c, v0, reg(c, v0) + reg(c, a0));
        c.r[a1].d[0] = ld16((reg(c, v0)));
        c.budget -= 4;
    }
L_00268918:;
    li(c, a0, ld32((reg(c, s0) + 52u)));
    li(c, t9, ld32((reg(c, a0) + 768u)));
    li(c, t9, ld32((reg(c, t9) + 180u)));
    c.budget -= 5;
    VCALL(0x0026892Cu);
L_0026892C:;
    li(c, v0, 0u + 1u);
    st8((reg(c, s0) + 88u), static_cast<std::uint8_t>(reg(c, v0)));
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s0) + 52u))); CALL(0x00140900u, 0x0026893Cu);
L_0026893C:;
    li(c, v0, 0u + 3u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 20u), reg(c, v0));  if (t) { goto L_00268CD8; } }
L_00268948:;
    c.r[v1].sd[0] = sx(0x3F800000u);
    li(c, v0, 0u + 1u);
    st32((reg(c, s0) + 24u), reg(c, v1));
    li(c, v1, ld32((reg(c, s0))));
    c.r[v1].d[0] = ld16((reg(c, v1) + 32u));
    c.budget -= 7;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].d[0] = ld8((reg(c, s0) + 88u));
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            c.r[a1].d[0] = 0ull + static_cast<std::uint64_t>(6ll);
            li(c, a0, ld32((reg(c, s0) + 52u)));
            li(c, t9, ld32((reg(c, a0) + 768u)));
            li(c, t9, ld32((reg(c, t9) + 180u)));
            c.budget -= 5;
            VCALL(0x002689BCu);
            c.budget -= 2;
            li(c, a0, ld32((reg(c, s0) + 52u))); CALL(0x00140900u, 0x002689C4u);
            li(c, v0, 0u + 3u);
            c.budget -= 3;
            { const bool t = 0ull == 0ull; st32((reg(c, s0) + 20u), reg(c, v0));  if (t) { goto L_00268CD8; } }
        }
    }
    li(c, a0, ld32((reg(c, s0) + 40u)));
    li(c, v0, 0u + 1u);
    li(c, v1, ld32((reg(c, s0) + 84u)));
    li(c, a0, reg(c, a0) << 1);
    li(c, v1, reg(c, v1) + reg(c, a0));
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v1))));
    c.budget -= 8;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        c.budget -= 2;
        c.r[a1].d[0] = 0ull + static_cast<std::uint64_t>(5ll);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002689A8u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0x00470000u);
        li(c, v0, reg(c, v0) - 4264u);
        li(c, v0, reg(c, v0) + reg(c, a0));
        c.r[a1].d[0] = ld16((reg(c, v0)));
        c.budget -= 4;
    }
L_002689A8:;
    li(c, a0, ld32((reg(c, s0) + 52u)));
    li(c, t9, ld32((reg(c, a0) + 768u)));
    li(c, t9, ld32((reg(c, t9) + 180u)));
    c.budget -= 5;
    VCALL(0x002689BCu);
L_002689BC:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 52u))); CALL(0x00140900u, 0x002689C4u);
L_002689C4:;
    li(c, v0, 0u + 3u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 20u), reg(c, v0));  if (t) { goto L_00268CD8; } }
L_002689D0:;
    li(c, v0, ld32((reg(c, s0) + 52u)));
    c.r[v0].d[0] = ld8((reg(c, v0) + 504u));
    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00268CD8; } }
    li(c, v0, 0u + 4u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 20u), reg(c, v0));  if (t) { goto L_00268CD8; } }
L_002689F4:;
    li(c, v0, ld32((reg(c, s0) + 32u)));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        li(c, v0, ld32((reg(c, s0) + 40u)));
        li(c, v0, reg(c, v0) + 1u);
        st32((reg(c, s0) + 40u), reg(c, v0));
        li(c, v1, ld32((reg(c, s0) + 40u)));
        c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 44u)));
        c.r[v0].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 8;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            st32((reg(c, s0) + 40u), 0u);
        }
    } else {
        li(c, v0, ld32((reg(c, s0) + 40u)));
        li(c, v0, reg(c, v0) - 1u);
        st32((reg(c, s0) + 40u), reg(c, v0));
        li(c, v0, ld32((reg(c, s0) + 40u)));
        c.budget -= 6;
        if (c.r[v0].sd[0] < 0) {
            c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 44u)));
            li(c, v0, reg(c, v0) - 1u);
            st32((reg(c, s0) + 40u), reg(c, v0));
            c.budget -= 3;
        }
    }
    li(c, v1, ld32((reg(c, s0))));
    li(c, v0, 0u + 1u);
    c.r[v1].d[0] = ld16((reg(c, v1) + 32u));
    c.budget -= 5;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].d[0] = ld8((reg(c, s0) + 88u));
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            c.r[a1].d[0] = 0ull + static_cast<std::uint64_t>(6ll);
            li(c, a0, ld32((reg(c, s0) + 52u)));
            c.budget -= 3;
            li(c, a2, 0u + 1u); CALL(0x00142380u, 0x00268AB0u);
            c.budget -= 2;
            li(c, a0, ld32((reg(c, s0) + 52u))); CALL(0x00140900u, 0x00268AB8u);
            li(c, v0, 0u + 4u);
            c.budget -= 3;
            { const bool t = 0ull == 0ull; st32((reg(c, s0) + 20u), reg(c, v0));  if (t) { goto L_00268CD8; } }
        }
    }
    li(c, a0, ld32((reg(c, s0) + 40u)));
    li(c, v0, 0u + 1u);
    li(c, v1, ld32((reg(c, s0) + 84u)));
    li(c, a0, reg(c, a0) << 1);
    li(c, v1, reg(c, v1) + reg(c, a0));
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v1))));
    c.budget -= 8;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        c.budget -= 2;
        c.r[a1].d[0] = 0ull + static_cast<std::uint64_t>(5ll);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00268AA4u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0x00470000u);
        li(c, v0, reg(c, v0) - 4264u);
        li(c, v0, reg(c, v0) + reg(c, a0));
        c.r[a1].d[0] = ld16((reg(c, v0)));
        c.budget -= 4;
    }
L_00268AA4:;
    li(c, a0, ld32((reg(c, s0) + 52u)));
    c.budget -= 3;
    li(c, a2, 0u + 1u); CALL(0x00142380u, 0x00268AB0u);
L_00268AB0:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 52u))); CALL(0x00140900u, 0x00268AB8u);
L_00268AB8:;
    li(c, v0, 0u + 4u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 20u), reg(c, v0));  if (t) { goto L_00268CD8; } }
L_00268AC4:;
    li(c, v0, ld32((reg(c, s0) + 8u)));
    li(c, a1, ld32((reg(c, v0) + 544u)));
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s0) + 4u))); CALL(0x003B18A0u, 0x00268AD4u);
L_00268AD4:;
    li(c, v1, ld32((reg(c, s0) + 8u)));
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 124u), reg(c, v0));
    st32((sp0 + 112u), 0u);
    st32((sp0 + 116u), 0u);
    st32((sp0 + 120u), 0u);
    ld128((reg(c, v1) + 416u) & ~15u, c.r[v0]);
    st128((sp0 + 112u) & ~15u, c.r[v0]);
    li(c, a0, ld32((reg(c, s0) + 4u)));
    c.budget -= 11;
    li(c, a1, sp0 + 112u); CALL(0x003B1890u, 0x00268B00u);
L_00268B00:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 4u))); CALL(0x003B17B0u, 0x00268B08u);
L_00268B08:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 4u))); CALL(0x003B14B0u, 0x00268B10u);
L_00268B10:;
    st32((reg(c, s0) + 28u), 0u);
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s0) + 52u))); CALL(0x001408C0u, 0x00268B1Cu);
L_00268B1C:;
    li(c, v0, 0u + 8u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 20u), reg(c, v0));  if (t) { goto L_00268CD8; } }
L_00268B28:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.r[v1].sd[0] = sx(0x3C750000u);
    c.f[1] = ld32((reg(c, s0) + 24u));
    c.r[v1].d[0] = c.r[v1].d[0] | 49807ull;
    c.f[2] = ld32((reg(c, v0) + 5904u));
    c.f[0] = 0u;
    c.f[3] = reg(c, v1);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[1] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[2]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 12;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s0) + 24u), c.f[1]);
        if (t) {
            c.budget -= 2;
            st32((reg(c, s0) + 24u), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00268B58u | kUnwind; return true; }
        }
    }
L_00268B58:;
    c.f[1] = ld32((reg(c, s0) + 28u));
    c.r[v0].sd[0] = sx(0x43340000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 7;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
        c.budget -= 3;
        { const bool t = 0ull == 0ull; st32((reg(c, s0) + 28u), c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00268CC8u | kUnwind; return true; } goto L_00268CC8; } }
    }
    c.r[v0].d[0] = ld8((reg(c, s0) + 89u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00268C88; } }
    li(c, a3, ld32((reg(c, s0))));
    c.r[a2].sd[0] = sx(0x003E0000u);
    li(c, a2, reg(c, a2) + 448u);
    li(c, a1, sp0 + 80u);
    li(c, a0, 0u + 7u);
    c.budget -= 5;
L_00268B94:;
    { bool again;
    do {
        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a2))));
        li(c, a0, reg(c, a0) - 1u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a2) + 2u)));
        st16((reg(c, a1)), static_cast<std::uint16_t>(reg(c, v1)));
        st16((reg(c, a1) + 2u), static_cast<std::uint16_t>(reg(c, v0)));
        li(c, a2, reg(c, a2) + 4u);
        c.budget -= 8;
        again = c.r[a0].sd[0] > 0; li(c, a1, reg(c, a1) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00268B94u | kUnwind; return true; } }
    } while (again); }
    c.r[v0].d[0] = ld16((sp0 + 96u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00268BDC; } }
    li(c, a0, ld32((reg(c, a3) + 40u)));
    li(c, a2, 0u + 127u);
    c.r[a1].d[0] = ld16((sp0 + 98u));
    c.budget -= 5;
    li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x00268BD4u);
L_00268BD4:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, a3, ld32((reg(c, s0))));  if (t) { goto L_00268C04; } }
L_00268BDC:;
    c.budget -= 2;
    CALL(0x001363C0u, 0x00268BE4u);
L_00268BE4:;
    c.budget -= 2;
    CALL(0x001363C0u, 0x00268BECu);
L_00268BEC:;
    li(c, a0, ld32((reg(c, v0) + 16u)));
    li(c, a2, 0u + 127u);
    c.r[a1].d[0] = ld16((sp0 + 98u));
    c.budget -= 5;
    li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x00268C00u);
L_00268C00:;
    li(c, a3, ld32((reg(c, s0))));
    c.budget -= 1;
L_00268C04:;
    c.r[a2].sd[0] = sx(0x003E0000u);
    li(c, a2, reg(c, a2) + 448u);
    li(c, a1, sp0 + 48u);
    li(c, a0, 0u + 7u);
    c.budget -= 4;
L_00268C14:;
    { bool again;
    do {
        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a2))));
        li(c, a0, reg(c, a0) - 1u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a2) + 2u)));
        st16((reg(c, a1)), static_cast<std::uint16_t>(reg(c, v1)));
        st16((reg(c, a1) + 2u), static_cast<std::uint16_t>(reg(c, v0)));
        li(c, a2, reg(c, a2) + 4u);
        c.budget -= 8;
        again = c.r[a0].sd[0] > 0; li(c, a1, reg(c, a1) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00268C14u | kUnwind; return true; } }
    } while (again); }
    c.r[v0].d[0] = ld16((sp0 + 60u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00268C5C; } }
    li(c, a0, ld32((reg(c, a3) + 40u)));
    li(c, a2, 0u + 127u);
    c.r[a1].d[0] = ld16((sp0 + 62u));
    c.budget -= 5;
    li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x00268C54u);
L_00268C54:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, v0, 0u + 1u);  if (t) { goto L_00268C84; } }
L_00268C5C:;
    c.budget -= 2;
    CALL(0x001363C0u, 0x00268C64u);
L_00268C64:;
    c.budget -= 2;
    CALL(0x001363C0u, 0x00268C6Cu);
L_00268C6C:;
    li(c, a0, ld32((reg(c, v0) + 16u)));
    li(c, a2, 0u + 127u);
    c.r[a1].d[0] = ld16((sp0 + 62u));
    c.budget -= 5;
    li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x00268C80u);
L_00268C80:;
    li(c, v0, 0u + 1u);
    c.budget -= 1;
L_00268C84:;
    st8((reg(c, s0) + 89u), static_cast<std::uint8_t>(reg(c, v0)));
    c.budget -= 1;
L_00268C88:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.r[v1].sd[0] = sx(0x3C030000u);
    c.f[2] = ld32((reg(c, s0) + 36u));
    c.r[a0].d[0] = c.r[v1].d[0] | 4719ull;
    c.f[3] = ld32((reg(c, v0) + 5904u));
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[1] = 0u;
    c.f[4] = reg(c, a0);
    c.f[0] = reg(c, v1);
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[3]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 15;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s0) + 36u), c.f[1]);
        if (!t) {
            st32((reg(c, s0) + 36u), c.f[0]);
            c.budget -= 1;
        }
    }
L_00268CC8:;
    li(c, a0, ld32((reg(c, s0) + 4u)));
    c.f[13] = ld32((reg(c, s0) + 24u));
    c.budget -= 4;
    c.f[12] = c.f[20]; CALL(0x003B1740u, 0x00268CD8u);
L_00268CD8:;
    li(c, a0, ld32((reg(c, s0) + 52u)));
    li(c, t9, ld32((reg(c, a0) + 768u)));
    li(c, t9, ld32((reg(c, t9) + 184u)));
    c.budget -= 5;
    VCALL(0x00268CECu);
L_00268CEC:;
    li(c, a0, ld32((reg(c, s0) + 60u)));
    c.budget -= 3;
    if (c.r[a0].d[0] == 0ull) {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00268D80u, 0x00268D3Cu);
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 32u));
        c.f[20] = ld32((sp0));
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 4;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
    }
    li(c, v0, ld32((reg(c, s0) + 52u)));
    c.r[v0].d[0] = ld8((reg(c, v0) + 505u));
    c.r[v0].d[0] = c.r[v0].d[0] & 64ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 6;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        c.r[a1].d[0] = 0ull + 0ull; CALL(0x00142DF0u, 0x00268D28u);
        li(c, a0, ld32((reg(c, s0) + 60u)));
        c.budget -= 1;
        c.budget -= 2;
        c.f[12] = c.f[20]; CALL(0x00142CC0u, 0x00268D34u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00268D80u, 0x00268D3Cu);
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 32u));
        c.f[20] = ld32((sp0));
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 4;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    li(c, a1, 0u + 1u); CALL(0x00142DF0u, 0x00268D18u);
L_00268D18:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 60u)));
    c.budget -= 2;
    c.f[12] = c.f[20]; CALL(0x00142CC0u, 0x00268D34u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00268D80u, 0x00268D3Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
L_00268D28:;
    li(c, a0, ld32((reg(c, s0) + 60u)));
    c.budget -= 1;
    c.budget -= 2;
    c.f[12] = c.f[20]; CALL(0x00142CC0u, 0x00268D34u);
L_00268D34:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00268D80u, 0x00268D3Cu);
L_00268D3C:;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
}

// FUN_00269810: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 1363C0, 1CC8C0, 1D8D00, 1D8D30, 269D80, 26A9C0, 26B8B0, 329D40. Evidencia: traduccion. Confianza: baja.
bool vec_func_00269810(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 128u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x41A00000u);
    st64((sp0 + 32u), c.r[ra].d[0]);
    c.f[3] = reg(c, v0);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[v0].sd[0] = sx(0xC0A00000u);
    st32((reg(c, a0)), reg(c, a1));
    c.f[1] = reg(c, v0);
    st32((reg(c, a0) + 4u), reg(c, a2));
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    li(c, a1, ld32((reg(c, a0) + 4u)));
    c.f[5] = 0u;
    st32((sp0 + 108u), reg(c, v1));
    ld128((reg(c, a1) + 336u) & ~15u, c.r[v0]);
    st128((reg(c, s0) + 16u) & ~15u, c.r[v0]);
    st32((reg(c, a0) + 64u), reg(c, v1));
    c.f[4] = ld32((reg(c, a0) + 24u));
    c.f[2] = ld32((reg(c, a0) + 20u));
    c.f[0] = ld32((reg(c, a0) + 16u));
    c.f[3] = fp::ee::add(c.fcr31, c.f[4], c.f[3]);
    li(c, a0, 0u + 80u);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[5]);
    st32((sp0 + 104u), c.f[3]);
    st32((sp0 + 100u), c.f[1]);
    st32((sp0 + 96u), c.f[0]);
    ld128((sp0 + 96u) & ~15u, c.r[v0]);
    c.budget -= 31;
    st128((reg(c, s0) + 48u) & ~15u, c.r[v0]); CALL(0x00100590u, 0x0026988Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.f[12] = ld32((reg(c, s0) + 64u));
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            li(c, a1, sp0 + 80u);
            li(c, a2, reg(c, s0) + 48u);
            st32((sp0 + 80u), reg(c, v0));
            st32((sp0 + 84u), reg(c, v0));
            st32((sp0 + 88u), reg(c, v0));
            c.budget -= 10;
            st32((sp0 + 92u), 0u); CALL(0x00329D40u, 0x0026997Cu);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 1568u);
            c.budget -= 4;
            st32((reg(c, s1) + 32u), reg(c, v0));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00269894u | kUnwind; return true; }
        }
    }
    st32((reg(c, s0) + 32u), reg(c, s1));
    li(c, a1, ld32((reg(c, s0) + 32u)));
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s0) + 4u))); CALL(0x001D8D30u, 0x002698A4u);
    li(c, a0, ld32((reg(c, s0) + 4u)));
    c.budget -= 3;
    li(c, a1, 0u + 1u); CALL(0x001D8D00u, 0x002698B0u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0026B8B0u, 0x002698B8u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0026A9C0u, 0x002698C0u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00269D80u, 0x002698C8u);
    li(c, a3, ld32((reg(c, s0))));
    c.r[a2].sd[0] = sx(0x003E0000u);
    li(c, a2, reg(c, a2) + 448u);
    li(c, a1, sp0 + 48u);
    li(c, a0, 0u + 7u);
    c.budget -= 5;
    { bool again;
    do {
        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a2))));
        li(c, a0, reg(c, a0) - 1u);
        c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a2) + 2u)));
        st16((reg(c, a1)), static_cast<std::uint16_t>(reg(c, v1)));
        st16((reg(c, a1) + 2u), static_cast<std::uint16_t>(reg(c, v0)));
        li(c, a2, reg(c, a2) + 4u);
        c.budget -= 8;
        again = c.r[a0].sd[0] > 0; li(c, a1, reg(c, a1) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002698DCu | kUnwind; return true; } }
    } while (again); }
    c.r[v0].d[0] = ld16((sp0 + 68u));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        li(c, a0, ld32((reg(c, a3) + 40u)));
        li(c, a2, 0u + 127u);
        c.r[a1].d[0] = ld16((sp0 + 70u));
        c.budget -= 5;
        li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x0026991Cu);
        c.budget -= 2;
        st16((reg(c, s0) + 126u), static_cast<std::uint16_t>(0u));
    } else {
        c.budget -= 2;
        CALL(0x001363C0u, 0x0026992Cu);
        c.budget -= 2;
        CALL(0x001363C0u, 0x00269934u);
        li(c, a0, ld32((reg(c, v0) + juego::banco_sonidos)));
        li(c, a2, 0u + 127u);
        c.r[a1].d[0] = ld16((sp0 + 70u));
        c.budget -= 5;
        li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x00269948u);
        st16((reg(c, s0) + 126u), static_cast<std::uint16_t>(0u));
        c.budget -= 1;
    }
    c.budget -= 2;
    st16((reg(c, s0) + 124u), static_cast<std::uint16_t>(0u));
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
}

// FUN_00269D80: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 14AD90, 14C5F0, 14C710, 15F010, 15F020, 15F030, 15F040; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00269D80(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 176u); sp0 = reg(c, sp);
    st64((sp0 + 144u), c.r[ra].d[0]);
    st128((sp0 + 128u) & ~15u, c.r[s8]);
    st128((sp0 + 112u) & ~15u, c.r[s7]);
    st128((sp0 + 96u) & ~15u, c.r[s6]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    li(c, a0, 0u + 784u);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.budget -= 14;
    st128((sp0) & ~15u, c.r[s0]); CALL(0x00100480u, 0x00269DB8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[a2].sd[0] = sx(0x00150000u);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            li(c, a1, reg(c, a1) - 15808u);
            li(c, a2, reg(c, a2) - 16208u);
            li(c, a3, 0u + 384u);
            c.budget -= 8;
            li(c, t0, 0u + 2u); CALL(0x001022A0u, 0x00269DE0u);
            c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 1;
        }
    }
    li(c, a0, 0u + 112u);
    c.budget -= 3;
    st32((reg(c, s5) + 100u), reg(c, s0)); CALL(0x00100480u, 0x00269DF0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a1].sd[0] = sx(0x00270000u);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            li(c, a1, reg(c, a1) - 24176u);
            c.r[a2].d[0] = 0ull + 0ull;
            li(c, a3, 0u + 48u);
            c.budget -= 7;
            li(c, t0, 0u + 2u); CALL(0x001022A0u, 0x00269E14u);
            c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 1;
        }
    }
    st32((reg(c, s5) + 104u), reg(c, s0));
    c.r[s6].sd[0] = sx(0x00470000u);
    c.r[s4].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[s0].d[0] = 0ull + 0ull;
    li(c, s6, reg(c, s6) - 4288u);
    li(c, s7, sp0 + 164u);
    li(c, s8, sp0 + 168u);
    c.budget -= 8;
    { bool again;
    do {
        li(c, v1, ld32((reg(c, s5) + 100u)));
        li(c, v0, ld32((reg(c, s5) + 104u)));
        li(c, s3, reg(c, v1) + reg(c, s1));
        li(c, t9, ld32((reg(c, s3) + 8u)));
        li(c, s2, reg(c, v0) + reg(c, s0));
        li(c, t9, ld32((reg(c, t9) + 20u)));
        c.budget -= 8;
        c.r[a0].d[0] = c.r[s3].d[0] + 0ull; VCALL(0x00269E58u);
        li(c, v0, ld32((reg(c, s5))));
        c.r[v1].d[0] = ld16((reg(c, s6)));
        li(c, v0, ld32((reg(c, v0) + 16u)));
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, ld32((reg(c, v0))));
        st32((reg(c, s3) + 160u), reg(c, v0));
        st32((reg(c, s3) + 172u), 0u);
        st32((reg(c, s3) + 176u), 0u);
        li(c, v0, ld32((reg(c, s3) + 160u)));
        c.r[v0].d[0] = ld16((reg(c, v0) + 52u));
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
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32((reg(c, s3) + 180u), c.f[0]);
        li(c, v0, ld32((reg(c, s3) + 160u)));
        c.r[v0].d[0] = ld16((reg(c, v0) + 54u));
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
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.budget -= 7;
        st32((reg(c, s3) + 184u), c.f[0]); CALL(0x0014C710u, 0x00269F1Cu);
        c.r[v0].sd[0] = sx(0x43800000u);
        c.r[v1].sd[0] = sx(0x43340000u);
        st32((sp0 + 160u), reg(c, v0));
        c.r[v0].sd[0] = sx(0x42C80000u);
        st32((reg(c, s7)), reg(c, v1));
        st32((reg(c, s8)), reg(c, v0));
        c.r[v1].sd[0] = sx(0x3F800000u);
        li(c, v0, sp0 + 172u);
        st32((reg(c, v0)), reg(c, v1));
        ld128((sp0 + 160u) & ~15u, c.r[v0]);
        st128((reg(c, s2) + 16u) & ~15u, c.r[v0]);
        st32((reg(c, s2)), reg(c, v1));
        st32((reg(c, s2) + 4u), reg(c, v1));
        li(c, v0, ld32((reg(c, s3) + 160u)));
        c.r[v0].d[0] = ld16((reg(c, v0) + 52u));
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
        st32((reg(c, s2) + 32u), c.f[0]);
        li(c, v0, ld32((reg(c, s3) + 160u)));
        c.r[v0].d[0] = ld16((reg(c, v0) + 54u));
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
        st32((reg(c, s2) + 36u), c.f[0]);
        c.r[v0].sd[0] = sx(0x40000000u);
        c.f[3] = ld32((reg(c, s2) + 32u));
        c.f[2] = ld32((reg(c, s2) + 4u));
        c.f[4] = reg(c, v0);
        c.f[1] = ld32((reg(c, s2) + 16u));
        c.f[0] = 0u;
        c.f[2] = fp::ee::mul(c.fcr31, c.f[2], c.f[3]);
        c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[4]);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[2]);
        st32((reg(c, s3) + 32u), c.f[1]);
        c.f[3] = ld32((reg(c, s2) + 36u));
        c.f[2] = ld32((reg(c, s2) + 4u));
        c.f[1] = ld32((reg(c, s2) + 20u));
        c.f[2] = fp::ee::mul(c.fcr31, c.f[2], c.f[3]);
        c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[4]);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[2]);
        st32((reg(c, s3) + 36u), c.f[1]);
        c.f[2] = ld32((reg(c, s2) + 32u));
        c.f[1] = ld32((reg(c, s2) + 4u));
        c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[2]);
        st32((reg(c, s3) + 164u), c.f[1]);
        c.f[2] = ld32((reg(c, s2) + 36u));
        c.f[1] = ld32((reg(c, s2) + 4u));
        c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[2]);
        st32((reg(c, s3) + 168u), c.f[1]);
        c.f[12] = ld32((reg(c, s2)));
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 30;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.f[12] = c.f[0];
            c.budget -= 3;
            li(c, a0, reg(c, s3) + 192u); CALL(0x0015F010u, 0x0026A150u);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026A048u | kUnwind; return true; } goto L_0026A048; } }
        }
        c.budget -= 2;
        li(c, a0, reg(c, s3) + 192u); CALL(0x0015F010u, 0x0026A044u);
        c.budget -= 1;
L_0026A048:;
        li(c, t9, ld32((reg(c, s3) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 36u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s3].d[0] + 0ull; VCALL(0x0026A058u);
        li(c, s4, reg(c, s4) + 1u);
        li(c, s1, reg(c, s1) + 384u);
        c.r[v0].d[0] = c.r[s4].sd[0] < 2ll ? 1ull : 0ull;
        li(c, s0, reg(c, s0) + 48u);
        c.budget -= 6;
        again = c.r[v0].d[0] != 0ull; li(c, s6, reg(c, s6) + 2u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00269E38u | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    li(c, a0, 0u + 304u); CALL(0x00100590u, 0x0026A078u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 1u); CALL(0x0014AD90u, 0x0026A08Cu);
        }
    }
    st32((reg(c, s5) + 108u), reg(c, s0));
    li(c, a0, ld32((reg(c, s5) + 108u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 20u)));
    c.budget -= 6;
    VCALL(0x0026A0A4u);
    li(c, v0, ld32((reg(c, s5) + 108u)));
    c.f[12] = 0u;
    st32((reg(c, v0) + 32u), 0u);
    li(c, v0, ld32((reg(c, s5) + 108u)));
    st32((reg(c, v0) + 36u), 0u);
    c.budget -= 7;
    li(c, a0, ld32((reg(c, s5) + 108u))); CALL(0x0014C5F0u, 0x0026A0C0u);
    li(c, a0, ld32((reg(c, s5) + 108u)));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[a1].sd[0] = sx(0x44200000u);
    c.r[v1].sd[0] = sx(0x43E00000u);
    c.f[12] = reg(c, v0);
    st32((reg(c, a0) + 240u), reg(c, a1));
    li(c, v0, ld32((reg(c, s5) + 108u)));
    st32((reg(c, v0) + 244u), reg(c, v1));
    li(c, v0, ld32((reg(c, s5) + 108u)));
    c.budget -= 11;
    li(c, a0, reg(c, v0) + 256u); CALL(0x0015F040u, 0x0026A0ECu);
    li(c, v1, ld32((reg(c, s5) + 108u)));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[12] = reg(c, v0);
    c.budget -= 5;
    li(c, a0, reg(c, v1) + 256u); CALL(0x0015F030u, 0x0026A100u);
    li(c, v1, ld32((reg(c, s5) + 108u)));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[12] = reg(c, v0);
    c.budget -= 5;
    li(c, a0, reg(c, v1) + 256u); CALL(0x0015F020u, 0x0026A114u);
    li(c, v0, ld32((reg(c, s5) + 108u)));
    c.f[12] = 0u;
    c.budget -= 4;
    li(c, a0, reg(c, v0) + 256u); CALL(0x0015F010u, 0x0026A124u);
    st32((reg(c, s5) + 112u), 0u);
    li(c, a0, ld32((reg(c, s5) + 108u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 6;
    VCALL(0x0026A13Cu);
    c.budget -= 2;
    st16((reg(c, s5) + 116u), static_cast<std::uint16_t>(0u));
    c.r[ra].d[0] = ld64((sp0 + 144u));
    ld128((sp0 + 128u) & ~15u, c.r[s8]);
    ld128((sp0 + 112u) & ~15u, c.r[s7]);
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 12;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 176u);  c.pc = to; return true; }
}

// FUN_0026A1C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1AF5B0, 1E0AA0, 323B10, 323F00, 32F1C0, 32F300, 32F580, 32F6A0. Evidencia: traduccion. Confianza: baja.
bool vec_func_0026A1C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 336u); sp0 = reg(c, sp);
    st64((sp0 + 160u), c.r[ra].d[0]);
    st128((sp0 + 144u) & ~15u, c.r[s8]);
    st128((sp0 + 128u) & ~15u, c.r[s7]);
    st128((sp0 + 112u) & ~15u, c.r[s6]);
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 12u), c.f[23]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    c.r[v1].d[0] = ld16((reg(c, a0) + 88u));
    c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 20;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s3].d[0] = 0ull + 0ull;  if (t) { goto L_0026A4C0; } }
    c.r[v1].sd[0] = sx(0x3CA30000u);
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[v1].d[0] = c.r[v1].d[0] | 55050ull;
    li(c, s8, sp0 + 196u);
    c.f[0] = reg(c, v1);
    li(c, s0, sp0 + 308u);
    li(c, s5, sp0 + 312u);
    li(c, s6, sp0 + 260u);
    c.f[21] = fp::ee::mul(c.fcr31, c.f[0], c.f[12]);
    c.r[v1].sd[0] = sx(0x3E4C0000u);
    c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
    li(c, s7, sp0 + 264u);
    c.f[0] = reg(c, v1);
    c.f[20] = fp::ee::mul(c.fcr31, c.f[0], c.f[12]);
    c.budget -= 15;
L_0026A24C:;
    li(c, a0, ld32((reg(c, s4) + 84u)));
    li(c, v1, 0u + 100u);
    li(c, s2, reg(c, a0) + reg(c, s1));
    c.r[a0].d[0] = ld16((reg(c, s2)));
    c.budget -= 6;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 0u + 1u);
        c.budget -= 3;
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            c.budget -= 2;
            if (c.r[a0].d[0] != 0ull) {
                c.budget -= 2;
                { const bool t = 0ull == 0ull;  if (t) { goto L_0026A4A8; } }
            }
            c.budget -= 2;
            CALL(0x001AF5B0u, 0x0026A288u);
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
            CALL(0x001AF5B0u, 0x0026A2D8u);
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
            CALL(0x001AF5B0u, 0x0026A328u);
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
            c.r[a0].sd[0] = sx(0x3F000000u);
            c.f[0] = reg(c, v0);
            c.r[v1].sd[0] = sx(0x3F800000u);
            c.f[2] = reg(c, a0);
            c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
            li(c, v0, sp0 + 204u);
            st32((reg(c, v0)), reg(c, v1));
            li(c, a0, reg(c, s2) + 16u);
            li(c, v0, sp0 + 200u);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[2]);
            st32((sp0 + 192u), c.f[0]);
            c.f[0] = fp::ee::mul(c.fcr31, c.f[2], c.f[22]);
            c.f[1] = fp::ee::sub(c.fcr31, c.f[23], c.f[2]);
            st32((reg(c, s8)), c.f[1]);
            st32((reg(c, v0)), c.f[0]);
            ld128((sp0 + 192u) & ~15u, c.r[v0]);
            c.budget -= 19;
            st128((reg(c, s2) + 16u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x0026A3A4u);
            c.budget -= 2;
            CALL(0x001AF5B0u, 0x0026A3ACu);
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
            st32((reg(c, s2) + 36u), c.f[0]); CALL(0x001AF5B0u, 0x0026A3FCu);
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
            c.r[v1].sd[0] = sx(0x3F800000u);
            c.f[1] = reg(c, a0);
            c.f[0] = reg(c, v1);
            c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            st32((reg(c, s2) + 32u), c.f[0]);
            c.r[v1].d[0] = ld16((reg(c, s2)));
            li(c, v1, reg(c, v1) + 1u);
            st16((reg(c, s2)), static_cast<std::uint16_t>(reg(c, v1)));
            c.budget -= 11;
        }
        c.f[1] = ld32((reg(c, s2) + 32u));
        c.f[0] = 0u;
        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[21]);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 7;
        { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s2) + 32u), c.f[1]);  if (t) { goto L_0026A648; } }
        c.r[v1].d[0] = ld16((reg(c, s4) + 124u));
        c.budget -= 3;
        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_0026A4C8; } }
        li(c, v1, 0u + 100u);
        c.budget -= 3;
        st16((reg(c, s2)), static_cast<std::uint16_t>(reg(c, v1)));
    } else {
        li(c, v0, ld32((reg(c, s4) + 96u)));
        c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
        li(c, a2, reg(c, gp) - 30900u);
        c.budget -= 5;
        li(c, a0, reg(c, v0) + 112u); CALL(0x0032F1C0u, 0x0026A4A4u);
        c.budget -= 1;
    }
L_0026A4A8:;
    c.r[v1].d[0] = ld16((reg(c, s4) + 88u));
    li(c, s3, reg(c, s3) + 1u);
    c.r[v1].d[0] = c.r[s3].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull; li(c, s1, reg(c, s1) + 48u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026A24Cu | kUnwind; return true; } goto L_0026A24C; } }
    c.budget -= 1;
L_0026A4C0:;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 160u));
    ld128((sp0 + 144u) & ~15u, c.r[s8]);
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 128u) & ~15u, c.r[s7]);
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 16;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
L_0026A4C8:;
    c.budget -= 2;
    CALL(0x001AF5B0u, 0x0026A4D0u);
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
    CALL(0x001AF5B0u, 0x0026A520u);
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
    CALL(0x001AF5B0u, 0x0026A570u);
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
    c.r[a0].sd[0] = sx(0x3F000000u);
    c.f[0] = reg(c, v0);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[2] = reg(c, a0);
    c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    li(c, v0, sp0 + 188u);
    st32((reg(c, v0)), reg(c, v1));
    li(c, a0, reg(c, s2) + 16u);
    li(c, v0, sp0 + 180u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[2]);
    st32((sp0 + 176u), c.f[0]);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[23], c.f[2]);
    st32((reg(c, v0)), c.f[1]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[2], c.f[22]);
    li(c, v0, sp0 + 184u);
    st32((reg(c, v0)), c.f[0]);
    ld128((sp0 + 176u) & ~15u, c.r[v0]);
    c.budget -= 20;
    st128((reg(c, s2) + 16u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x0026A5F0u);
    c.budget -= 2;
    CALL(0x001AF5B0u, 0x0026A5F8u);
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
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[0] = reg(c, v1);
    c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    st32((reg(c, s2) + 36u), c.f[0]);
    st32((reg(c, s2) + 32u), reg(c, v0));
    c.budget -= 8;
L_0026A648:;
    c.r[v1].sd[0] = sx(0x3F800000u);
    li(c, v0, sp0 + 316u);
    li(c, a0, sp0 + 224u);
    st32((reg(c, v0)), reg(c, v1));
    li(c, a1, reg(c, s2) + 16u);
    c.r[v0].sd[0] = sx(0x41C80000u);
    st32((sp0 + 304u), 0u);
    c.f[12] = reg(c, v0);
    st32((reg(c, s0)), 0u);
    c.budget -= 11;
    st32((reg(c, s5)), 0u); CALL(0x00323B10u, 0x0026A674u);
    c.f[12] = ld32((reg(c, s2) + 32u));
    li(c, a0, sp0 + 240u);
    c.budget -= 4;
    li(c, a1, sp0 + 224u); CALL(0x00323B10u, 0x0026A684u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    li(c, v0, sp0 + 268u);
    st32((reg(c, v0)), reg(c, v1));
    c.f[5] = ld32((reg(c, s4) + 20u));
    li(c, v0, sp0 + 284u);
    st32((sp0 + 256u), 0u);
    st32((reg(c, v0)), reg(c, v1));
    c.f[7] = ld32((reg(c, s4) + 24u));
    ld128((sp0 + 240u) & ~15u, c.r[v1]);
    c.r[v0].sd[0] = sx(0xC0400000u);
    c.f[2] = reg(c, v0);
    st32((reg(c, s6)), 0u);
    st32((reg(c, s7)), 0u);
    c.f[3] = ld32((reg(c, s4) + 16u));
    c.r[v0].sd[0] = sx(0x40800000u);
    li(c, a0, sp0 + 320u);
    c.f[0] = reg(c, v0);
    li(c, a1, sp0 + 304u);
    c.f[8] = 0u;
    st128((sp0 + 256u) & ~15u, c.r[v1]);
    li(c, v0, sp0 + 276u);
    c.f[4] = ld32((reg(c, s6)));
    c.f[6] = ld32((reg(c, s7)));
    c.f[1] = ld32((sp0 + 256u));
    c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[3], c.f[1]);
    st32((reg(c, v0)), c.f[4]);
    c.f[6] = fp::ee::add(c.fcr31, c.f[7], c.f[6]);
    li(c, v0, sp0 + 280u);
    st32((sp0 + 272u), c.f[1]);
    st32((reg(c, v0)), c.f[6]);
    ld128((sp0 + 272u) & ~15u, c.r[v0]);
    st128((sp0 + 304u) & ~15u, c.r[v0]);
    c.f[4] = ld32((sp0 + 304u));
    c.f[3] = ld32((reg(c, s0)));
    c.f[1] = ld32((reg(c, s5)));
    c.f[4] = fp::ee::add(c.fcr31, c.f[4], c.f[8]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 304u), c.f[4]);
    st32((reg(c, s0)), c.f[2]);
    c.budget -= 43;
    st32((reg(c, s5)), c.f[0]); CALL(0x001E0AA0u, 0x0026A730u);
    li(c, v0, ld32((reg(c, s4) + 96u)));
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    li(c, a2, sp0 + 320u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F6A0u, 0x0026A744u);
    c.f[1] = ld32((reg(c, s2) + 36u));
    c.r[v0].sd[0] = sx(0x40800000u);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s2) + 36u), c.f[1]);
        if (t) {
            c.budget -= 2;
            st32((reg(c, s2) + 36u), 0u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0026A768u | kUnwind; return true; }
        } else {
            c.budget -= 1;
        }
    }
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[0] = ld32((reg(c, s2) + 36u));
    li(c, v0, reg(c, v0) - 4352u);
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    li(c, a2, sp0 + 288u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, v1, c.f[0]);
    li(c, v1, reg(c, v1) << 4);
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.f[3] = ld32((reg(c, v0)));
    c.f[2] = ld32((reg(c, v0) + 4u));
    c.f[1] = ld32((reg(c, v0) + 8u));
    c.f[0] = ld32((reg(c, v0) + 12u));
    st32((sp0 + 208u), c.f[3]);
    li(c, v0, sp0 + 212u);
    st32((reg(c, v0)), c.f[2]);
    li(c, v0, sp0 + 216u);
    st32((reg(c, v0)), c.f[1]);
    li(c, v0, sp0 + 220u);
    st32((reg(c, v0)), c.f[0]);
    ld128((sp0 + 208u) & ~15u, c.r[v0]);
    st128((sp0 + 288u) & ~15u, c.r[v0]);
    li(c, v0, ld32((reg(c, s4) + 96u)));
    c.budget -= 26;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F300u, 0x0026A7D0u);
    c.f[2] = ld32((reg(c, s2) + 32u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[5] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[2]) <= fp::key(c.f[5]));
    c.budget -= 7;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        c.r[v1].d[0] = 0ull + 0ull;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0026A910u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0x3E4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52428ull;
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[2]) < fp::key(c.f[0]));
        c.budget -= 7;
        if (!(!(c.fcr31 & kFpuCondition))) {
            c.r[v1].sd[0] = sx(0x40A00000u);
            c.r[v0].sd[0] = sx(0x3CCC0000u);
            c.r[a0].d[0] = c.r[v1].d[0] | 1ull;
            c.f[1] = reg(c, a0);
            c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;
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
            c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
            c.f[0] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[2]) < fp::key(c.f[0]));
            c.budget -= 7;
            { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0026A970; } }
            c.f[4] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]);
            c.r[v0].sd[0] = sx(0x40A00000u);
            c.r[a0].d[0] = c.r[v0].d[0] | 1ull;
            c.r[v0].sd[0] = sx(0x3CCC0000u);
            c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;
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
    st8((reg(c, v0)), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    li(c, v1, 0u + 255u);
    li(c, v0, sp0 + 333u);
    st8((reg(c, v0)), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, a2, sp0 + 332u);
    li(c, v0, sp0 + 334u);
    st8((sp0 + 332u), static_cast<std::uint8_t>(reg(c, v1)));
    st8((reg(c, v0)), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, v0, ld32((reg(c, s4) + 96u)));
    c.budget -= 13;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F580u, 0x0026A944u);
    li(c, v0, ld32((reg(c, s4) + 96u)));
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    li(c, a2, reg(c, gp) - 30904u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F1C0u, 0x0026A958u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026A4A8u | kUnwind; return true; } goto L_0026A4A8; } }
L_0026A970:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(40ll);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026A910u | kUnwind; return true; } goto L_0026A910; } }
}

// FUN_0026AC50: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1AF5B0, 1E0AA0, 323B10, 323F00, 32F1C0, 32F2C0, 32F300, 32F3E0, 32F580, 32F6A0. Evidencia: traduccion. Confianza: baja.
bool vec_func_0026AC50(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 464u); sp0 = reg(c, sp);
    st64((sp0 + 160u), c.r[ra].d[0]);
    st128((sp0 + 144u) & ~15u, c.r[s8]);
    st128((sp0 + 128u) & ~15u, c.r[s7]);
    st128((sp0 + 112u) & ~15u, c.r[s6]);
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 12u), c.f[23]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    c.r[v1].d[0] = ld16((reg(c, a0) + 72u));
    c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 20;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s3].d[0] = 0ull + 0ull;  if (t) { goto L_0026B018; } }
    c.r[v0].sd[0] = sx(0x3CA30000u);
    c.r[s0].d[0] = 0ull + 0ull;
    c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
    li(c, s5, sp0 + 404u);
    c.f[0] = reg(c, v0);
    li(c, s6, sp0 + 408u);
    li(c, s7, sp0 + 388u);
    li(c, s8, sp0 + 392u);
    c.f[21] = fp::ee::mul(c.fcr31, c.f[0], c.f[12]);
    c.r[v0].sd[0] = sx(0x3E4C0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    c.f[0] = reg(c, v0);
    c.f[20] = fp::ee::mul(c.fcr31, c.f[0], c.f[12]);
    c.budget -= 14;
L_0026ACD8:;
    li(c, v1, ld32((reg(c, s4) + 68u)));
    li(c, v0, 0u + 201u);
    li(c, s2, reg(c, v1) + reg(c, s0));
    c.r[v1].d[0] = ld16((reg(c, s2)));
    c.budget -= 6;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 0u + 200u);
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            li(c, v0, 0u + 100u);
            c.budget -= 3;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                li(c, v0, 0u + 1u);
                c.budget -= 3;
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    c.budget -= 2;
                    if (c.r[v1].d[0] != 0ull) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_0026AFE8; } }
                    }
                    c.budget -= 2;
                    CALL(0x001AF5B0u, 0x0026AD30u);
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
                    CALL(0x001AF5B0u, 0x0026AD80u);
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
                    CALL(0x001AF5B0u, 0x0026ADD0u);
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
                    c.r[v1].sd[0] = sx(0x3F800000u);
                    c.f[1] = reg(c, v0);
                    c.f[0] = 0u;
                    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
                    c.r[v0].sd[0] = sx(0x3F000000u);
                    c.f[3] = reg(c, v0);
                    c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[3]);
                    li(c, v0, sp0 + 220u);
                    st32((reg(c, v0)), reg(c, v1));
                    li(c, v0, sp0 + 212u);
                    st32((sp0 + 208u), c.f[1]);
                    c.f[2] = fp::ee::sub(c.fcr31, c.f[23], c.f[3]);
                    st32((reg(c, v0)), c.f[2]);
                    c.f[1] = fp::ee::mul(c.fcr31, c.f[3], c.f[22]);
                    li(c, v0, sp0 + 216u);
                    st32((reg(c, v0)), c.f[1]);
                    ld128((sp0 + 208u) & ~15u, c.r[v0]);
                    st128((reg(c, s2) + 16u) & ~15u, c.r[v0]);
                    c.f[1] = ld32((reg(c, s2) + 24u));
                    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                    c.budget -= 25;
                    if ((c.fcr31 & kFpuCondition) != 0) {
                        c.f[0] = c.f[1] ^ fp::kSign;
                        c.budget -= 3;
                        st32((reg(c, s2) + 24u), c.f[0]);
                        if (c.budget < 0 && preempt(c)) { c.pc = 0x0026AE68u | kUnwind; return true; }
                    } else {
                        c.budget -= 1;
                    }
                    c.budget -= 2;
                    li(c, a0, reg(c, s2) + 16u); CALL(0x00323F00u, 0x0026AE70u);
                    c.budget -= 2;
                    CALL(0x001AF5B0u, 0x0026AE78u);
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
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    c.f[1] = reg(c, v1);
                    c.f[0] = reg(c, v0);
                    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
                    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                    c.budget -= 10;
                    st32((reg(c, s2) + 32u), c.f[0]); CALL(0x001AF5B0u, 0x0026AED0u);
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
                    c.r[v0].sd[0] = sx(0x40800000u);
                    c.f[1] = reg(c, v1);
                    c.f[0] = reg(c, v0);
                    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
                    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
                    st32((reg(c, s2) + 36u), c.f[0]);
                    c.r[v0].d[0] = ld16((reg(c, s2)));
                    li(c, v0, reg(c, v0) + 1u);
                    st16((reg(c, s2)), static_cast<std::uint16_t>(reg(c, v0)));
                    c.budget -= 12;
                }
                c.f[1] = ld32((reg(c, s2) + 32u));
                c.f[0] = 0u;
                c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[21]);
                fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                c.budget -= 7;
                { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s2) + 32u), c.f[1]);  if (t) { goto L_0026B1D8; } }
                c.r[v0].d[0] = ld16((reg(c, s4) + 124u));
                c.budget -= 3;
                { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0026B030; } }
                li(c, v0, 0u + 100u);
                c.budget -= 3;
                { const bool t = 0ull == 0ull; st16((reg(c, s2)), static_cast<std::uint16_t>(reg(c, v0)));  if (t) { goto L_0026AFE8; } }
            }
            li(c, v0, ld32((reg(c, s4) + 80u)));
            c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
            li(c, a2, reg(c, gp) - 30916u);
            c.budget -= 5;
            li(c, a0, reg(c, v0) + 112u); CALL(0x0032F1C0u, 0x0026AF7Cu);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { goto L_0026AFE8; } }
        }
        c.r[v0].d[0] = c.r[s3].sd[0] < 10ll ? 1ull : 0ull;
        c.budget -= 3;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0026B3F8; } }
        li(c, v0, 0u + 100u);
        c.r[s1].d[0] = 0ull + 0ull;
        c.budget -= 4;
        { const bool t = 0ull == 0ull; st16((reg(c, s2)), static_cast<std::uint16_t>(reg(c, v0)));  if (t) { goto L_0026AFE8; } }
    }
L_0026AFA8:;
    c.r[v0].sd[0] = sx(0x40800000u);
    c.f[1] = ld32((reg(c, s2) + 36u));
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 8;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s2) + 36u), c.f[1]);  if (t) { goto L_0026B620; } }
    c.r[v1].d[0] = ld16((reg(c, s4) + 124u));
    li(c, v0, 0u + 3u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_0026B438; } }
    li(c, v0, 0u + 100u);
    c.r[s1].d[0] = 0ull + 0ull;
    st16((reg(c, s2)), static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 4;
L_0026AFE8:;
    li(c, v0, ld32((reg(c, s4) + 80u)));
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 4;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F2C0u, 0x0026AFF8u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v1].sd[0] = sx(0x3C000000u);
        c.f[0] = ld32((reg(c, s2) + 36u));
        li(c, v0, sp0 + 228u);
        st32((reg(c, v0)), reg(c, v1));
        c.f[2] = reg(c, v1);
        c.r[a0].sd[0] = sx(0x00470000u);
        li(c, v0, sp0 + 236u);
        c.r[v1].sd[0] = sx(0x3F3E0000u);
        li(c, a0, reg(c, a0) - 4384u);
        st32((reg(c, v0)), reg(c, v1));
        c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
        li(c, a2, sp0 + 368u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v0, c.f[0]);
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, a0) + reg(c, v0));
        c.f[1] = ld32((reg(c, v0)));
        c.f[0] = ld32((reg(c, v0) + 4u));
        c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
        li(c, v0, sp0 + 232u);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[2]);
        st32((sp0 + 224u), c.f[1]);
        st32((reg(c, v0)), c.f[0]);
        ld128((sp0 + 224u) & ~15u, c.r[v0]);
        st128((sp0 + 368u) & ~15u, c.r[v0]);
        li(c, v0, ld32((reg(c, s4) + 80u)));
        c.budget -= 29;
        li(c, a0, reg(c, v0) + 112u); CALL(0x0032F300u, 0x0026B834u);
        li(c, v0, sp0 + 463u);
        li(c, v1, 0u + 255u);
        st8((reg(c, v0)), static_cast<std::uint8_t>(reg(c, s1)));
        c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
        li(c, v0, sp0 + 461u);
        st8((sp0 + 460u), static_cast<std::uint8_t>(reg(c, v1)));
        st8((reg(c, v0)), static_cast<std::uint8_t>(reg(c, v1)));
        li(c, a2, sp0 + 460u);
        li(c, v0, sp0 + 462u);
        st8((reg(c, v0)), static_cast<std::uint8_t>(reg(c, v1)));
        li(c, v0, ld32((reg(c, s4) + 80u)));
        c.budget -= 13;
        li(c, a0, reg(c, v0) + 112u); CALL(0x0032F580u, 0x0026B868u);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0026B000u | kUnwind; return true; }
    }
    c.r[v1].d[0] = ld16((reg(c, s4) + 72u));
    li(c, s3, reg(c, s3) + 1u);
    c.r[v1].d[0] = c.r[s3].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 48u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026ACD8u | kUnwind; return true; } goto L_0026ACD8; } }
    c.budget -= 1;
L_0026B018:;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 160u));
    ld128((sp0 + 144u) & ~15u, c.r[s8]);
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 128u) & ~15u, c.r[s7]);
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 16;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 464u);  c.pc = to; return true; }
L_0026B030:;
    c.budget -= 2;
    CALL(0x001AF5B0u, 0x0026B038u);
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
    CALL(0x001AF5B0u, 0x0026B088u);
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
    CALL(0x001AF5B0u, 0x0026B0D8u);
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
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[1] = reg(c, v0);
    c.f[0] = 0u;
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    c.r[v0].sd[0] = sx(0x3F000000u);
    c.f[3] = reg(c, v0);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[3]);
    li(c, v0, sp0 + 204u);
    st32((reg(c, v0)), reg(c, v1));
    li(c, v0, sp0 + 196u);
    st32((sp0 + 192u), c.f[1]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[23], c.f[3]);
    st32((reg(c, v0)), c.f[2]);
    c.f[1] = fp::ee::mul(c.fcr31, c.f[3], c.f[22]);
    li(c, v0, sp0 + 200u);
    st32((reg(c, v0)), c.f[1]);
    ld128((sp0 + 192u) & ~15u, c.r[v0]);
    st128((reg(c, s2) + 16u) & ~15u, c.r[v0]);
    c.f[1] = ld32((reg(c, s2) + 24u));
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 25;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.f[0] = c.f[1] ^ fp::kSign;
        c.budget -= 3;
        st32((reg(c, s2) + 24u), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0026B170u | kUnwind; return true; }
    } else {
        c.budget -= 1;
    }
    c.budget -= 2;
    li(c, a0, reg(c, s2) + 16u); CALL(0x00323F00u, 0x0026B178u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.budget -= 3;
    st32((reg(c, s2) + 32u), reg(c, v0)); CALL(0x001AF5B0u, 0x0026B184u);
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
    c.r[v0].sd[0] = sx(0x40800000u);
    c.f[1] = reg(c, v1);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
    st32((reg(c, s2) + 36u), c.f[0]);
    c.budget -= 9;
L_0026B1D8:;
    c.r[v1].sd[0] = sx(0x3F800000u);
    li(c, v0, sp0 + 412u);
    li(c, a0, sp0 + 304u);
    st32((reg(c, v0)), reg(c, v1));
    li(c, a1, reg(c, s2) + 16u);
    c.r[v0].sd[0] = sx(0x41C80000u);
    st32((sp0 + 400u), 0u);
    c.f[12] = reg(c, v0);
    st32((reg(c, s5)), 0u);
    c.budget -= 11;
    st32((reg(c, s6)), 0u); CALL(0x00323B10u, 0x0026B204u);
    c.f[12] = ld32((reg(c, s2) + 32u));
    li(c, a0, sp0 + 320u);
    c.budget -= 4;
    li(c, a1, sp0 + 304u); CALL(0x00323B10u, 0x0026B214u);
    li(c, v0, sp0 + 340u);
    c.r[v1].sd[0] = sx(0xC0A00000u);
    st32((reg(c, v0)), 0u);
    c.r[a0].sd[0] = sx(0x3F800000u);
    li(c, v0, sp0 + 344u);
    st32((sp0 + 336u), 0u);
    st32((reg(c, v0)), 0u);
    c.f[4] = ld32((reg(c, s4) + 20u));
    li(c, v0, sp0 + 348u);
    li(c, a1, sp0 + 400u);
    st32((reg(c, v0)), reg(c, a0));
    c.f[6] = ld32((reg(c, s4) + 24u));
    li(c, v0, sp0 + 364u);
    st32((reg(c, v0)), reg(c, a0));
    c.f[1] = ld32((reg(c, s4) + 16u));
    ld128((sp0 + 320u) & ~15u, c.r[v0]);
    c.f[7] = 0u;
    c.f[2] = reg(c, v1);
    li(c, a0, sp0 + 448u);
    st128((sp0 + 336u) & ~15u, c.r[v0]);
    li(c, v0, sp0 + 344u);
    c.f[5] = ld32((reg(c, v0)));
    c.f[0] = ld32((sp0 + 336u));
    li(c, v0, sp0 + 340u);
    c.f[3] = ld32((reg(c, v0)));
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    c.f[5] = fp::ee::add(c.fcr31, c.f[6], c.f[5]);
    li(c, v0, sp0 + 356u);
    c.f[3] = fp::ee::add(c.fcr31, c.f[4], c.f[3]);
    st32((reg(c, v0)), c.f[3]);
    li(c, v0, sp0 + 360u);
    st32((sp0 + 352u), c.f[0]);
    st32((reg(c, v0)), c.f[5]);
    ld128((sp0 + 352u) & ~15u, c.r[v0]);
    st128((sp0 + 400u) & ~15u, c.r[v0]);
    c.f[3] = ld32((sp0 + 400u));
    c.f[1] = ld32((reg(c, s5)));
    c.f[0] = ld32((reg(c, s6)));
    c.f[3] = fp::ee::add(c.fcr31, c.f[3], c.f[7]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
    st32((sp0 + 400u), c.f[3]);
    st32((reg(c, s5)), c.f[1]);
    c.budget -= 45;
    st32((reg(c, s6)), c.f[0]); CALL(0x001E0AA0u, 0x0026B2C8u);
    li(c, v0, ld32((reg(c, s4) + 80u)));
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    li(c, a2, sp0 + 448u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F6A0u, 0x0026B2DCu);
    c.f[1] = ld32((reg(c, s2) + 32u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[5] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[5]));
    c.budget -= 7;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        c.r[s1].d[0] = 0ull + 0ull;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0026B390u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0x3F4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.budget -= 2;
            c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(128ll);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0026B390u | kUnwind; return true; }
        } else {
            c.f[4] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            c.r[v0].sd[0] = sx(0x40A00000u);
            c.r[a0].d[0] = c.r[v0].d[0] | 1ull;
            c.r[v1].sd[0] = sx(0x3C000000u);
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
    c.r[v0].sd[0] = sx(0x40800000u);
    c.f[1] = ld32((reg(c, s2) + 36u));
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s2) + 36u), c.f[1]);
        if (t) {
            c.budget -= 2;
            st32((reg(c, s2) + 36u), 0u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0026B3B0u | kUnwind; return true; }
        }
    }
    li(c, v0, ld32((reg(c, s4) + 80u)));
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    li(c, a2, reg(c, gp) - 30920u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F1C0u, 0x0026B3C4u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026AFE8u | kUnwind; return true; } goto L_0026AFE8; } }
L_0026B3F8:;
    c.r[v0].sd[0] = sx(0x3F990000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 39322ull;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    li(c, v0, sp0 + 444u);
    st32((sp0 + 440u), reg(c, v1));
    st32((reg(c, v0)), reg(c, v1));
    li(c, a2, sp0 + 440u);
    li(c, v0, ld32((reg(c, s4) + 80u)));
    c.budget -= 10;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F3E0u, 0x0026B420u);
    c.r[v0].sd[0] = sx(0x40A00000u);
    st32((reg(c, s2) + 36u), reg(c, v0));
    c.r[v0].d[0] = ld16((reg(c, s2)));
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 6;
    { const bool t = 0ull == 0ull; st16((reg(c, s2)), static_cast<std::uint16_t>(reg(c, v0)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026AFA8u | kUnwind; return true; } goto L_0026AFA8; } }
L_0026B438:;
    c.budget -= 2;
    CALL(0x001AF5B0u, 0x0026B440u);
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
    c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;
    c.r[v0].sd[0] = sx(0x3E4C0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    c.f[1] = reg(c, v0);
    c.f[2] = reg(c, v1);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]);
    c.budget -= 14;
    st32((reg(c, s2) + 32u), c.f[0]); CALL(0x001AF5B0u, 0x0026B4A8u);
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
    CALL(0x001AF5B0u, 0x0026B4F8u);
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
    CALL(0x001AF5B0u, 0x0026B548u);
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
    c.r[a0].sd[0] = sx(0x3F000000u);
    c.f[0] = reg(c, v0);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[2] = reg(c, a0);
    c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    li(c, v0, sp0 + 188u);
    st32((reg(c, v0)), reg(c, v1));
    li(c, a0, reg(c, s2) + 16u);
    li(c, v0, sp0 + 180u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[2]);
    st32((sp0 + 176u), c.f[0]);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[23], c.f[2]);
    st32((reg(c, v0)), c.f[1]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[2], c.f[22]);
    li(c, v0, sp0 + 184u);
    st32((reg(c, v0)), c.f[0]);
    ld128((sp0 + 176u) & ~15u, c.r[v0]);
    c.budget -= 20;
    st128((reg(c, s2) + 16u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x0026B5C8u);
    c.budget -= 2;
    CALL(0x001AF5B0u, 0x0026B5D0u);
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
    c.r[v0].sd[0] = sx(0x40800000u);
    c.f[1] = reg(c, v1);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
    st32((reg(c, s2) + 36u), c.f[0]);
    c.budget -= 8;
L_0026B620:;
    c.r[v1].sd[0] = sx(0x3F800000u);
    li(c, v0, sp0 + 396u);
    li(c, a0, sp0 + 240u);
    st32((reg(c, v0)), reg(c, v1));
    li(c, a1, reg(c, s2) + 16u);
    c.r[v0].sd[0] = sx(0x41C80000u);
    st32((sp0 + 384u), 0u);
    c.f[12] = reg(c, v0);
    st32((reg(c, s7)), 0u);
    c.budget -= 11;
    st32((reg(c, s8)), 0u); CALL(0x00323B10u, 0x0026B64Cu);
    c.f[12] = ld32((reg(c, s2) + 32u));
    li(c, a0, sp0 + 256u);
    c.budget -= 4;
    li(c, a1, sp0 + 240u); CALL(0x00323B10u, 0x0026B65Cu);
    li(c, v0, sp0 + 276u);
    c.r[v1].sd[0] = sx(0xC0800000u);
    st32((reg(c, v0)), 0u);
    c.r[a0].sd[0] = sx(0x3F800000u);
    li(c, v0, sp0 + 280u);
    st32((sp0 + 272u), 0u);
    st32((reg(c, v0)), 0u);
    c.f[4] = ld32((reg(c, s4) + 20u));
    li(c, v0, sp0 + 284u);
    li(c, a1, sp0 + 384u);
    st32((reg(c, v0)), reg(c, a0));
    c.f[6] = ld32((reg(c, s4) + 24u));
    li(c, v0, sp0 + 300u);
    st32((reg(c, v0)), reg(c, a0));
    c.f[2] = ld32((reg(c, s4) + 16u));
    ld128((sp0 + 256u) & ~15u, c.r[v0]);
    c.f[1] = reg(c, v1);
    c.f[7] = 0u;
    li(c, a0, sp0 + 424u);
    st128((sp0 + 272u) & ~15u, c.r[v0]);
    li(c, v0, sp0 + 280u);
    c.f[5] = ld32((reg(c, v0)));
    c.f[0] = ld32((sp0 + 272u));
    li(c, v0, sp0 + 276u);
    c.f[3] = ld32((reg(c, v0)));
    c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
    c.f[5] = fp::ee::add(c.fcr31, c.f[6], c.f[5]);
    li(c, v0, sp0 + 292u);
    c.f[3] = fp::ee::add(c.fcr31, c.f[4], c.f[3]);
    st32((reg(c, v0)), c.f[3]);
    li(c, v0, sp0 + 296u);
    st32((sp0 + 288u), c.f[0]);
    st32((reg(c, v0)), c.f[5]);
    ld128((sp0 + 288u) & ~15u, c.r[v0]);
    st128((sp0 + 384u) & ~15u, c.r[v0]);
    c.f[2] = ld32((reg(c, s7)));
    c.f[0] = ld32((reg(c, s8)));
    c.f[3] = ld32((sp0 + 384u));
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    st32((reg(c, s7)), c.f[1]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[3], c.f[7]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[7]);
    st32((sp0 + 384u), c.f[1]);
    c.budget -= 45;
    st32((reg(c, s8)), c.f[0]); CALL(0x001E0AA0u, 0x0026B710u);
    li(c, v0, ld32((reg(c, s4) + 80u)));
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    li(c, a2, sp0 + 424u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F6A0u, 0x0026B724u);
    c.f[3] = ld32((reg(c, s2) + 36u));
    c.r[v0].sd[0] = sx(0x40800000u);
    c.f[4] = reg(c, v0);
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[2] = reg(c, v0);
    c.f[3] = fp::ee::div(c.fcr31, c.f[3], c.f[4]);
    c.r[v0].sd[0] = sx(0x3C000000u);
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
    li(c, v0, ld32((reg(c, s4) + 80u)));
    c.r[s1].d[0] = c.r[v1].d[0] & 255ull;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    li(c, a2, reg(c, gp) - 30912u);
    c.budget -= 6;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F1C0u, 0x0026B7B4u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026AFE8u | kUnwind; return true; } goto L_0026AFE8; } }
}

// FUN_0026BC90: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100400, 100590, 11D2A0, 135C90, 13B120, 13B180, 13B1E0, 14F130, 1CF790, 1CFBA0, 223580, 2581D0, 258220, 258230, 2695E0, 269810, 26BB20, 26CA70, 26CAB0, 26D000, 32F1C0; 29 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0026BC90(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
L_0026BC90:;
    for (;;) {
        li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
        st64((sp0 + 64u), c.r[ra].d[0]);
        st128((sp0 + 48u) & ~15u, c.r[s3]);
        st128((sp0 + 32u) & ~15u, c.r[s2]);
        st128((sp0 + 16u) & ~15u, c.r[s1]);
        st128((sp0) & ~15u, c.r[s0]);
        st32((sp0 + 92u), c.f[12]);
        c.budget -= 9;
        c.r[s0].d[0] = c.r[a0].d[0] + 0ull; CALL(0x00135C90u, 0x0026BCB4u);
L_0026BCB4:;
        for (;;) {
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u - 1u); CALL(0x0013B180u, 0x0026BCC0u);
L_0026BCC0:;
            for (;;) {
                c.budget -= 2;
                CALL(0x00135C90u, 0x0026BCC8u);
L_0026BCC8:;
                for (;;) {
                    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
                    c.budget -= 3;
                    li(c, a1, 0u - 1u); CALL(0x0013B120u, 0x0026BCD4u);
L_0026BCD4:;
                    for (;;) {
                        c.budget -= 2;
                        CALL(0x00135C90u, 0x0026BCDCu);
L_0026BCDC:;
                        for (;;) {
                            c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
                            c.budget -= 3;
                            li(c, a1, 0u - 1u); CALL(0x0013B1E0u, 0x0026BCE8u);
L_0026BCE8:;
                            for (;;) {
                                li(c, v0, ld32((reg(c, s0) + 264u)));
                                c.r[at].d[0] = c.r[v0].d[0] < static_cast<std::uint64_t>(13ll) ? 1ull : 0ull;
                                c.budget -= 4;
                                { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_0026C710; } }
                                c.r[v1].sd[0] = sx(0x00470000u);
                                li(c, v0, reg(c, v0) << 2);
                                li(c, v1, reg(c, v1) - 3968u);
                                li(c, v0, reg(c, v0) + reg(c, v1));
                                li(c, v0, ld32((reg(c, v0))));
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
    st32((reg(c, s0) + 288u), 0u);
    c.f[13] = 0u;
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[12] = reg(c, v0);
    st32((reg(c, s0) + 292u), 0u);
    li(c, a0, reg(c, s0) + 272u);
    st32((reg(c, s0) + 296u), 0u);
    c.budget -= 10;
    c.f[14] = c.f[13]; CALL(0x0026CA70u, 0x0026BD3Cu);
L_0026BD3C:;
    c.f[12] = 0u;
    c.budget -= 3;
    li(c, a0, reg(c, s0) + 272u); CALL(0x00258230u, 0x0026BD48u);
L_0026BD48:;
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[12] = ld32((reg(c, v0) - 4232u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 272u); CALL(0x00258220u, 0x0026BD58u);
L_0026BD58:;
    li(c, a0, reg(c, s0) + 272u);
    c.budget -= 3;
    li(c, a1, 0u + 1u); CALL(0x002581D0u, 0x0026BD64u);
L_0026BD64:;
    li(c, v1, 0u + 2u);
    c.r[v0].sd[0] = sx(0x40C90000u);
    st16((reg(c, s0) + 274u), static_cast<std::uint16_t>(reg(c, v1)));
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[0] = ld32((reg(c, s0) + 184u));
    li(c, a0, ld32((reg(c, s0) + 180u)));
    c.f[13] = reg(c, v0);
    li(c, v1, ld32((reg(c, s0) + 192u)));
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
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
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0026C7C4; } }
L_0026BDDC:;
    li(c, t9, ld32((reg(c, s0) + 248u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 244u); VCALL(0x0026BDECu);
L_0026BDEC:;
    st8((reg(c, s0) + 368u), static_cast<std::uint8_t>(0u));
    li(c, v0, 0u + 2u);
    st32((reg(c, s0) + 376u), 0u);
    st32((reg(c, s0) + 264u), reg(c, v0));
    c.budget -= 4;
L_0026BDFC:;
    li(c, t9, ld32((reg(c, s0) + 248u)));
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 244u); VCALL(0x0026BE0Cu);
L_0026BE0C:;
    c.f[12] = ld32((sp0 + 92u));
    c.budget -= 3;
    li(c, a0, reg(c, s0) + 272u); CALL(0x00223580u, 0x0026BE18u);
L_0026BE18:;
    c.f[0] = ld32((reg(c, s0) + 184u));
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    li(c, a0, ld32((reg(c, s0) + 180u)));
    c.f[13] = reg(c, v0);
    li(c, v1, ld32((reg(c, s0) + 192u)));
    c.f[2] = ld32((reg(c, s0) + 288u));
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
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
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0026C7FC; } }
L_0026BE90:;
    li(c, t9, ld32((reg(c, s0) + 248u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 244u); VCALL(0x0026BEA0u);
L_0026BEA0:;
    c.f[2] = ld32((reg(c, s0) + 376u));
    c.r[v0].sd[0] = sx(0x42B40000u);
    c.f[1] = ld32((sp0 + 92u));
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 9;
    { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s0) + 376u), c.f[1]);  if (t) { goto L_0026C818; } }
L_0026BEC4:;
    c.r[v0].d[0] = ld8((reg(c, s0) + 368u));
    c.budget -= 1;
L_0026BEC8:;
    c.budget -= 2;
    { const bool t = c.r[v0].sd[0] < 0; li(c, a0, reg(c, s0) + 368u);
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
    c.f[1] = ld32((sp0 + 92u));
    c.r[v0].sd[0] = sx(0x4F000000u);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[1]);
        li(c, v1, c.f[0]);
        c.budget -= 4;
        st8((reg(c, a0)), static_cast<std::uint8_t>(reg(c, v1)));
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.r[v0].sd[0] = sx(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        st8((reg(c, a0)), static_cast<std::uint8_t>(reg(c, v1)));
        c.budget -= 7;
    }
    c.r[v0].d[0] = ld8((reg(c, s0) + 368u));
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
    c.r[v0].sd[0] = sx(0x43080000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 6;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0026C8A4; } }
L_0026BF90:;
    c.r[v0].d[0] = ld8((reg(c, s0) + 272u));
    c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0026C710; } }
    li(c, v0, 0u + 4u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 264u), reg(c, v0));  if (t) { goto L_0026C710; } }
L_0026BFB0:;
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 240u)));
    li(c, v0, 0u + 1u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0026BFE0; } }
    li(c, v0, ld32((reg(c, s0) + 4u)));
    li(c, a0, ld32((reg(c, v0) + 256u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 6;
    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x0026BFD8u);
L_0026BFD8:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].sd[0] = sx(0x3CF50000u);  if (t) { goto L_0026BFFC; } }
L_0026BFE0:;
    li(c, v0, ld32((reg(c, s0) + 12u)));
    li(c, a0, ld32((reg(c, v0) + 256u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 6;
    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x0026BFF8u);
L_0026BFF8:;
    c.r[v0].sd[0] = sx(0x3CF50000u);
    c.budget -= 1;
L_0026BFFC:;
    c.r[v0].d[0] = c.r[v0].d[0] | 49807ull;
    c.budget -= 1;
L_0026C000:;
    st32((reg(c, s0) + 372u), reg(c, v0));
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 362u)));
    c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = 0ull + 0ull;  if (t) { goto L_0026C8AC; } }
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 360u)));
    c.budget -= 1;
L_0026C018:;
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[at].d[0] == 0ull; c.r[a0].d[0] = 0ull + 0ull;  if (t) { goto L_0026C8DC; } }
    c.r[v1].d[0] = 0ull + 0ull;
    c.budget -= 1;
L_0026C028:;
    { bool again;
    do {
        li(c, v0, ld32((reg(c, s0) + 364u)));
        li(c, a0, reg(c, a0) + 1u);
        li(c, v0, reg(c, v0) + reg(c, v1));
        st16((reg(c, v0) + 24u), static_cast<std::uint16_t>(0u));
        c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 360u)));
        c.r[v0].d[0] = c.r[a0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 8;
        again = c.r[v0].d[0] != 0ull; li(c, v1, reg(c, v1) + 32u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C028u | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    li(c, v0, 0u + 4u);
    c.budget -= 2;
    st32((reg(c, s0) + 264u), reg(c, v0));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C050u | kUnwind; return true; }
L_0026C050:;
    c.f[0] = ld32((reg(c, s0) + 184u));
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    li(c, a0, ld32((reg(c, s0) + 180u)));
    c.f[13] = reg(c, v0);
    li(c, v1, ld32((reg(c, s0) + 192u)));
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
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
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0026C904; } }
L_0026C0C0:;
    li(c, t9, ld32((reg(c, s0) + 248u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 244u); VCALL(0x0026C0D0u);
L_0026C0D0:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld8((reg(c, s0) + 260u));  if (t) { goto L_0026C714; } }
L_0026C0D8:;
    st8((reg(c, s0) + 368u), static_cast<std::uint8_t>(0u));
    c.f[13] = 0u;
    st32((reg(c, s0) + 288u), 0u);
    st32((reg(c, s0) + 292u), 0u);
    st32((reg(c, s0) + 296u), 0u);
    li(c, v0, ld32((reg(c, s0) + 200u)));
    c.budget -= 8;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0026C158; } }
    c.f[1] = ld32((reg(c, s0) + 184u));
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    li(c, a0, reg(c, s0) + 272u);
    c.f[0] = reg(c, v0);
    c.f[14] = c.f[13];
    c.f[1] = fp::cvt_s_w(c.f[1]);
    c.f[12] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 12;
    CALL(0x0026CA70u, 0x0026C128u);
L_0026C128:;
    c.f[12] = 0u;
    c.budget -= 3;
    li(c, a0, reg(c, s0) + 272u); CALL(0x00258230u, 0x0026C134u);
L_0026C134:;
    c.r[v0].sd[0] = sx(0x42480000u);
    c.f[12] = reg(c, v0);
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 272u); CALL(0x00258220u, 0x0026C144u);
L_0026C144:;
    li(c, a0, reg(c, s0) + 272u);
    c.budget -= 3;
    li(c, a1, 0u + 1u); CALL(0x002581D0u, 0x0026C150u);
L_0026C150:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, v1, 0u + 2u);  if (t) { goto L_0026C1B4; } }
L_0026C158:;
    c.f[1] = ld32((reg(c, s0) + 184u));
    c.r[v0].sd[0] = sx(0xC0C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    li(c, a0, reg(c, s0) + 272u);
    c.f[0] = reg(c, v0);
    c.f[14] = c.f[13];
    c.f[1] = fp::cvt_s_w(c.f[1]);
    c.f[12] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 12;
    CALL(0x0026CA70u, 0x0026C188u);
L_0026C188:;
    c.f[12] = 0u;
    c.budget -= 3;
    li(c, a0, reg(c, s0) + 272u); CALL(0x00258230u, 0x0026C194u);
L_0026C194:;
    c.r[v0].sd[0] = sx(0x42480000u);
    c.f[12] = reg(c, v0);
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 272u); CALL(0x00258220u, 0x0026C1A4u);
L_0026C1A4:;
    li(c, a0, reg(c, s0) + 272u);
    c.budget -= 3;
    li(c, a1, 0u + 1u); CALL(0x002581D0u, 0x0026C1B0u);
L_0026C1B0:;
    li(c, v1, 0u + 2u);
    c.budget -= 1;
L_0026C1B4:;
    li(c, v0, 0u + 6u);
    st16((reg(c, s0) + 274u), static_cast<std::uint16_t>(reg(c, v1)));
    st32((reg(c, s0) + 264u), reg(c, v0));
    c.budget -= 3;
L_0026C1C0:;
    c.r[v0].d[0] = ld8((reg(c, s0) + 368u));
    c.budget -= 3;
    { const bool t = c.r[v0].sd[0] < 0; li(c, a0, reg(c, s0) + 368u);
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
    c.f[1] = ld32((sp0 + 92u));
    c.r[v0].sd[0] = sx(0x4F000000u);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[1]);
        li(c, v1, c.f[0]);
        c.budget -= 4;
        st8((reg(c, a0)), static_cast<std::uint8_t>(reg(c, v1)));
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.r[v0].sd[0] = sx(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        st8((reg(c, a0)), static_cast<std::uint8_t>(reg(c, v1)));
        c.budget -= 7;
    }
    c.r[a0].d[0] = ld8((reg(c, s0) + 368u));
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
    c.r[v0].sd[0] = sx(0x41F00000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 6;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        st8((reg(c, s0) + 369u), static_cast<std::uint8_t>(0u));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C2F0u | kUnwind; return true; }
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
        c.r[v0].sd[0] = sx(0x40000000u);
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 6;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 240u)));
            li(c, v0, 0u + 1u);
            c.budget -= 4;
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                c.budget -= 2;
                st8((reg(c, s0) + 369u), static_cast<std::uint8_t>(reg(c, v0)));
            } else {
                st8((reg(c, s0) + 369u), static_cast<std::uint8_t>(0u));
                c.budget -= 1;
            }
        }
    }
L_0026C2F0:;
    c.f[12] = ld32((sp0 + 92u));
    c.budget -= 3;
    li(c, a0, reg(c, s0) + 272u); CALL(0x00223580u, 0x0026C2FCu);
L_0026C2FC:;
    c.f[0] = ld32((reg(c, s0) + 184u));
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    li(c, a0, ld32((reg(c, s0) + 180u)));
    c.f[13] = reg(c, v0);
    li(c, v1, ld32((reg(c, s0) + 196u)));
    c.f[2] = ld32((reg(c, s0) + 288u));
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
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
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0026C944; } }
L_0026C374:;
    li(c, t9, ld32((reg(c, s0) + 248u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 244u); VCALL(0x0026C384u);
L_0026C384:;
    c.r[v0].d[0] = ld8((reg(c, s0) + 272u));
    c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0026C710; } }
    li(c, v0, 0u + 4u);
    st32((reg(c, s0) + 264u), reg(c, v0));
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st8((reg(c, s0) + 369u), static_cast<std::uint8_t>(0u));  if (t) { goto L_0026C710; } }
L_0026C3A8:;
    c.budget -= 2;
    li(c, a0, 0u + 144u); CALL(0x00100590u, 0x0026C3B0u);
L_0026C3B0:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        st32((reg(c, v0) + 16u), 0u);
        c.r[v1].sd[0] = sx(0x3F800000u);
        st32((reg(c, v0) + 20u), 0u);
        st32((reg(c, v0) + 24u), 0u);
        st32((reg(c, v0) + 28u), reg(c, v1));
        st32((reg(c, v0) + 32u), 0u);
        st32((reg(c, v0) + 48u), 0u);
        st32((reg(c, v0) + 52u), 0u);
        st32((reg(c, v0) + 56u), 0u);
        st32((reg(c, v0) + 60u), reg(c, v1));
        st32((reg(c, v0) + 68u), 0u);
        st32((reg(c, v0) + 76u), 0u);
        st32((reg(c, v0) + 80u), 0u);
        st32((reg(c, v0) + 92u), 0u);
        st32((reg(c, v0) + 96u), 0u);
        st32((reg(c, v0) + 100u), 0u);
        st32((reg(c, v0) + 104u), 0u);
        c.budget -= 19;
        st32((reg(c, v0) + 108u), 0u);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C3B8u | kUnwind; return true; }
    }
L_0026C3B8:;
    st32((reg(c, s0) + 380u), reg(c, v0));
    li(c, a1, ld32((reg(c, s0))));
    li(c, a2, ld32((reg(c, s0) + 12u)));
    c.budget -= 5;
    li(c, a0, ld32((reg(c, s0) + 380u))); CALL(0x00269810u, 0x0026C3CCu);
L_0026C3CC:;
    li(c, s3, ld32((reg(c, s0) + 380u)));
    c.r[s2].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 3;
L_0026C3D8:;
    li(c, v0, ld32((reg(c, s3) + 100u)));
    li(c, a0, reg(c, v0) + reg(c, s1));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 40u)));
    c.budget -= 6;
    VCALL(0x0026C3F0u);
L_0026C3F0:;
    li(c, v0, ld32((reg(c, s3) + 100u)));
    li(c, v0, reg(c, v0) + reg(c, s1));
    li(c, a0, ld32((reg(c, v0) + 12u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 7;
    li(c, a1, 0u + 1u); VCALL(0x0026C40Cu);
L_0026C40C:;
    li(c, s2, reg(c, s2) + 1u);
    c.r[v0].d[0] = c.r[s2].sd[0] < 2ll ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 384u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C3D8u | kUnwind; return true; } goto L_0026C3D8; } }
    li(c, a0, ld32((reg(c, s3) + 108u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 40u)));
    c.budget -= 5;
    VCALL(0x0026C430u);
L_0026C430:;
    li(c, v0, ld32((reg(c, s3) + 108u)));
    li(c, a0, ld32((reg(c, v0) + 12u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 6;
    li(c, a1, 0u + 1u); VCALL(0x0026C448u);
L_0026C448:;
    li(c, a0, ld32((reg(c, s3) + 76u)));
    li(c, v0, ld32((reg(c, s3))));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, a1, ld32((reg(c, v0) + 24u)));
    li(c, t9, ld32((reg(c, t9) + 108u)));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x0026C464u);
L_0026C464:;
    li(c, a0, ld32((reg(c, s3) + 92u)));
    li(c, v0, ld32((reg(c, s3))));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, a1, ld32((reg(c, v0) + 24u)));
    li(c, t9, ld32((reg(c, t9) + 108u)));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x0026C480u);
L_0026C480:;
    li(c, v0, 0u + 8u);
    st32((reg(c, s0) + 264u), reg(c, v0));
    c.budget -= 2;
L_0026C488:;
    c.f[12] = ld32((sp0 + 92u));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s0) + 380u))); CALL(0x002695E0u, 0x0026C494u);
L_0026C494:;
    li(c, v1, ld32((reg(c, s0) + 380u)));
    li(c, v0, 0u + 2u);
    c.r[v1].d[0] = ld16((reg(c, v1) + 124u));
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0026C710; } }
    li(c, v0, ld32((reg(c, s0) + 4u)));
    li(c, a0, ld32((reg(c, v0) + 256u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 6;
    li(c, a1, 0u + 1u); VCALL(0x0026C4C0u);
L_0026C4C0:;
    li(c, v0, ld32((reg(c, s0) + 12u)));
    li(c, a0, ld32((reg(c, v0) + 256u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 6;
    li(c, a1, 0u + 1u); VCALL(0x0026C4D8u);
L_0026C4D8:;
    li(c, v1, 0u + 1u);
    st16((reg(c, s0) + 240u), static_cast<std::uint16_t>(reg(c, v1)));
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 240u)));
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != c.r[v1].d[0];  if (t) { goto L_0026C50C; } }
    li(c, v0, ld32((reg(c, s0) + 4u)));
    li(c, a0, ld32((reg(c, v0) + 256u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 6;
    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x0026C504u);
L_0026C504:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { goto L_0026C524; } }
L_0026C50C:;
    li(c, v0, ld32((reg(c, s0) + 12u)));
    li(c, a0, ld32((reg(c, v0) + 256u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 6;
    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x0026C524u);
L_0026C524:;
    c.r[v1].sd[0] = sx(0x00470000u);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[12] = ld32((reg(c, v1) - 4392u));
    c.f[0] = ld32((reg(c, v0) - 4392u));
    c.r[v1].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v1].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 11;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0026C9AC; } }
    c.r[v0].sd[0] = sx(0xC0490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0026C9D4; } }
L_0026C56C:;
    li(c, t9, ld32((reg(c, s0) + 256u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 252u); VCALL(0x0026C57Cu);
L_0026C57C:;
    li(c, a0, ld32((reg(c, s0) + 380u)));
    li(c, v0, 0u + 9u);
    c.r[v1].d[0] = ld16((reg(c, a0) + 126u));
    li(c, v1, reg(c, v1) + 1u);
    st16((reg(c, a0) + 126u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 7;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 264u), reg(c, v0));  if (t) { goto L_0026C710; } }
L_0026C598:;
    c.f[12] = ld32((sp0 + 92u));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s0) + 380u))); CALL(0x002695E0u, 0x0026C5A4u);
L_0026C5A4:;
    li(c, s1, ld32((reg(c, s0) + 380u)));
    li(c, v0, 0u + 7u);
    c.r[v1].d[0] = ld16((reg(c, s1) + 124u));
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0026C710; } }
    c.r[s3].d[0] = 0ull + 0ull;
    c.r[s2].d[0] = 0ull + 0ull;
    c.budget -= 2;
L_0026C5C0:;
    li(c, v0, ld32((reg(c, s1) + 100u)));
    li(c, a0, reg(c, v0) + reg(c, s2));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 44u)));
    c.budget -= 6;
    VCALL(0x0026C5D8u);
L_0026C5D8:;
    li(c, s3, reg(c, s3) + 1u);
    c.r[v0].d[0] = c.r[s3].sd[0] < 2ll ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s2, reg(c, s2) + 384u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C5C0u | kUnwind; return true; } goto L_0026C5C0; } }
    li(c, a0, ld32((reg(c, s1) + 108u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 44u)));
    c.budget -= 5;
    VCALL(0x0026C5FCu);
L_0026C5FC:;
    li(c, a0, ld32((reg(c, s1) + 76u)));
    li(c, v0, ld32((reg(c, s1))));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 112u)));
    c.budget -= 6;
    li(c, a1, ld32((reg(c, v0) + 24u))); VCALL(0x0026C614u);
L_0026C614:;
    li(c, a0, ld32((reg(c, s1) + 92u)));
    li(c, v0, ld32((reg(c, s1))));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 112u)));
    c.budget -= 6;
    li(c, a1, ld32((reg(c, v0) + 24u))); VCALL(0x0026C62Cu);
L_0026C62C:;
    li(c, v0, 0u + 10u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 264u), reg(c, v0));  if (t) { goto L_0026C710; } }
L_0026C638:;
    li(c, s3, ld32((reg(c, s0) + 380u)));
    c.r[s2].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 3;
L_0026C644:;
    li(c, v0, ld32((reg(c, s3) + 100u)));
    li(c, v0, reg(c, v0) + reg(c, s1));
    li(c, a0, ld32((reg(c, v0) + 12u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 7;
    VCALL(0x0026C660u);
L_0026C660:;
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull + 0ull;  if (t) { goto L_0026C6A4; } }
    }
    li(c, s2, reg(c, s2) + 1u);
    c.r[v0].d[0] = c.r[s2].sd[0] < 2ll ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 384u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C644u | kUnwind; return true; } goto L_0026C644; } }
    li(c, v0, ld32((reg(c, s3) + 108u)));
    li(c, a0, ld32((reg(c, v0) + 12u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 6;
    VCALL(0x0026C698u);
L_0026C698:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0026C9FC; } }
    c.r[v0].d[0] = 0ull + 0ull;
    c.budget -= 1;
L_0026C6A4:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0026C710; } }
    li(c, s1, ld32((reg(c, s0) + 380u)));
    c.budget -= 3;
    { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_0026C6C8; } }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0026BB20u, 0x0026C6C0u);
L_0026C6C0:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x00100400u, 0x0026C6C8u);
L_0026C6C8:;
    st32((reg(c, s0) + 380u), 0u);
    li(c, v0, 0u + 4u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 264u), reg(c, v0));  if (t) { goto L_0026C710; } }
L_0026C6D8:;
    li(c, v0, 0u + 12u);
    st32((reg(c, s0) + 264u), reg(c, v0));
    c.budget -= 2;
L_0026C6E0:;
    c.f[2] = ld32((reg(c, s0) + 204u));
    c.r[v0].sd[0] = sx(0x3BA30000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 55050ull;
    c.f[1] = reg(c, v1);
    c.r[v0].sd[0] = sx(0x40400000u);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 11;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s0) + 204u), c.f[1]);
        if (!t) {
            st32((reg(c, s0) + 204u), c.f[0]);
            c.budget -= 1;
        }
    }
L_0026C710:;
    c.r[v0].d[0] = ld8((reg(c, s0) + 260u));
    c.budget -= 1;
L_0026C714:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0026C778; } }
    li(c, a0, ld32((reg(c, s0) + 4u)));
    c.f[12] = ld32((sp0 + 92u));
    c.budget -= 4;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x0014F130u, 0x0026C72Cu);
L_0026C72C:;
    c.r[s2].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 2;
L_0026C734:;
    li(c, a0, ld32((reg(c, s1) + 120u)));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_0026C758; } }
    c.budget -= 2;
    li(c, a1, sp0 + 92u); CALL(0x001CFBA0u, 0x0026C748u);
L_0026C748:;
    li(c, a1, ld32((reg(c, s1) + 16u)));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s1) + 120u))); CALL(0x001CF790u, 0x0026C754u);
L_0026C754:;
    c.budget -= 1;
L_0026C758:;
    li(c, a0, ld32((reg(c, s1) + 16u)));
    c.f[12] = ld32((sp0 + 92u));
    c.budget -= 4;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x0014F130u, 0x0026C768u);
L_0026C768:;
    li(c, s2, reg(c, s2) + 1u);
    c.r[v0].d[0] = c.r[s2].sd[0] < 13ll ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C734u | kUnwind; return true; } goto L_0026C734; } }
L_0026C778:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0026CAB0u, 0x0026C780u);
L_0026C780:;
    ld128((reg(c, s0) + 208u) & ~15u, c.r[v0]);
    st128((reg(c, s0) + 224u) & ~15u, c.r[v0]);
    li(c, v0, ld32((reg(c, s0) + 4u)));
    ld128((reg(c, v0) + 336u) & ~15u, c.r[v0]);
    st128((reg(c, s0) + 208u) & ~15u, c.r[v0]);
    c.f[12] = ld32((sp0 + 92u));
    c.budget -= 8;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0026D000u, 0x0026C7A0u);
L_0026C7A0:;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 112u);  c.pc = to; return true; }
L_0026C7A8:;
    c.budget -= 2;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x0026C7B0u);
L_0026C7B0:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026BDDCu | kUnwind; return true; } goto L_0026BDDC; } }
L_0026C7C4:;
    c.budget -= 2;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x0026C7CCu);
L_0026C7CC:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026BDDCu | kUnwind; return true; } goto L_0026BDDC; } }
L_0026C7E0:;
    c.budget -= 2;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x0026C7E8u);
L_0026C7E8:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026BE90u | kUnwind; return true; } goto L_0026BE90; } }
L_0026C7FC:;
    c.budget -= 2;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x0026C804u);
L_0026C804:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026BE90u | kUnwind; return true; } goto L_0026BE90; } }
L_0026C818:;
    li(c, v0, ld32((reg(c, s0) + 4u)));
    li(c, a0, ld32((reg(c, v0) + 256u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 6;
    VCALL(0x0026C830u);
L_0026C830:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026BEC4u | kUnwind; return true; } goto L_0026BEC4; } }
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 240u)));
    li(c, v0, 0u + 1u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.budget -= 2;
        st8((reg(c, s0) + 369u), static_cast<std::uint8_t>(reg(c, v0)));
    } else {
        st8((reg(c, s0) + 369u), static_cast<std::uint8_t>(0u));
        c.budget -= 1;
    }
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 240u)));
    li(c, v0, 0u + 1u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0026C884; } }
    li(c, v0, ld32((reg(c, s0) + 4u)));
    li(c, a0, ld32((reg(c, v0) + 256u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 6;
    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x0026C87Cu);
L_0026C87C:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld8((reg(c, s0) + 368u));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026BEC8u | kUnwind; return true; } goto L_0026BEC8; } }
L_0026C884:;
    li(c, v0, ld32((reg(c, s0) + 12u)));
    li(c, a0, ld32((reg(c, v0) + 256u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 6;
    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x0026C89Cu);
L_0026C89C:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026BEC4u | kUnwind; return true; } goto L_0026BEC4; } }
L_0026C8A4:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st8((reg(c, s0) + 369u), static_cast<std::uint8_t>(0u));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026BF90u | kUnwind; return true; } goto L_0026BF90; } }
L_0026C8AC:;
    li(c, v0, ld32((reg(c, s0) + 356u)));
    c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
    li(c, a2, reg(c, gp) - 30952u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F1C0u, 0x0026C8C0u);
L_0026C8C0:;
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 362u)));
    li(c, s1, reg(c, s1) + 1u);
    c.r[v0].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C8ACu | kUnwind; return true; } goto L_0026C8AC; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 360u)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C018u | kUnwind; return true; } goto L_0026C018; } }
L_0026C8DC:;
    li(c, v0, 0u + 4u);
    c.budget -= 1;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 264u), reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C050u | kUnwind; return true; } goto L_0026C050; } }
L_0026C8E8:;
    c.budget -= 2;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x0026C8F0u);
L_0026C8F0:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C0C0u | kUnwind; return true; }
    li(c, t9, ld32((reg(c, s0) + 248u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 244u); VCALL(0x0026C0D0u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld8((reg(c, s0) + 260u));  if (t) { goto L_0026C714; } }
L_0026C904:;
    c.budget -= 2;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x0026C90Cu);
L_0026C90C:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C0C0u | kUnwind; return true; }
    li(c, t9, ld32((reg(c, s0) + 248u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 244u); VCALL(0x0026C0D0u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld8((reg(c, s0) + 260u));  if (t) { goto L_0026C714; } }
L_0026C928:;
    c.budget -= 2;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x0026C930u);
L_0026C930:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C374u | kUnwind; return true; } goto L_0026C374; } }
L_0026C944:;
    c.budget -= 2;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x0026C94Cu);
L_0026C94C:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C374u | kUnwind; return true; } goto L_0026C374; } }
L_0026C9AC:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x0026C9C0u);
L_0026C9C0:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C56Cu | kUnwind; return true; }
    li(c, t9, ld32((reg(c, s0) + 256u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 252u); VCALL(0x0026C57Cu);
    li(c, a0, ld32((reg(c, s0) + 380u)));
    li(c, v0, 0u + 9u);
    c.r[v1].d[0] = ld16((reg(c, a0) + 126u));
    li(c, v1, reg(c, v1) + 1u);
    st16((reg(c, a0) + 126u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 7;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 264u), reg(c, v0));  if (t) { goto L_0026C710; } }
L_0026C9D4:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x0026C9E8u);
L_0026C9E8:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C56Cu | kUnwind; return true; }
    li(c, t9, ld32((reg(c, s0) + 256u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 252u); VCALL(0x0026C57Cu);
    li(c, a0, ld32((reg(c, s0) + 380u)));
    li(c, v0, 0u + 9u);
    c.r[v1].d[0] = ld16((reg(c, a0) + 126u));
    li(c, v1, reg(c, v1) + 1u);
    st16((reg(c, a0) + 126u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 7;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 264u), reg(c, v0));  if (t) { goto L_0026C710; } }
L_0026C9FC:;
    li(c, a0, ld32((reg(c, s3) + 76u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 5;
    VCALL(0x0026CA10u);
L_0026CA10:;
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C6A4u | kUnwind; return true; } goto L_0026C6A4; } }
    }
    li(c, a0, ld32((reg(c, s3) + 92u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 5;
    VCALL(0x0026CA34u);
L_0026CA34:;
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C6A4u | kUnwind; return true; } goto L_0026C6A4; } }
    }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026C6A4u | kUnwind; return true; } goto L_0026C6A4; } }
}

// FUN_0026CAB0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1063A0, 11D2A0, 137CA0, 137D00, 137DB0, 159920, 17BD90, 198E10, 198E70, 3189D0, 3229D0, 322CE0, 3239D0; 8 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0026CAB0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 1056u); sp0 = reg(c, sp);
    st64((sp0 + 160u), c.r[ra].d[0]);
    st128((sp0 + 144u) & ~15u, c.r[s8]);
    st128((sp0 + 128u) & ~15u, c.r[s7]);
    st128((sp0 + 112u) & ~15u, c.r[s6]);
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    c.r[v0].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 28988u)));
    c.budget -= 15;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (t) {
            c.r[v1].sd[0] = sx(0x3F190000u);
            c.r[v0].sd[0] = sx(0x00470000u);
            c.r[a0].d[0] = c.r[v1].d[0] | 39322ull;
            st32((reg(c, v0) - 4416u), reg(c, a0));
            c.r[v1].sd[0] = sx(0x00470000u);
            c.r[v0].sd[0] = sx(0x00470000u);
            st32((reg(c, v1) - 4412u), reg(c, a0));
            st32((reg(c, v0) - 4408u), reg(c, a0));
            c.r[v1].sd[0] = sx(0x3F800000u);
            c.r[v0].sd[0] = sx(0x00470000u);
            st32((reg(c, v0) - 4404u), reg(c, v1));
            li(c, v0, 0u + 1u);
            c.budget -= 14;
            st8((reg(c, gp) - 28988u), static_cast<std::uint8_t>(reg(c, v0)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0026CAECu | kUnwind; return true; }
        }
    }
    c.r[v0].sd[0] = sx(0x00510000u);
    li(c, t9, ld32((reg(c, s0) + 256u)));
    c.f[0] = ld32((reg(c, v0) + 5904u));
    c.r[v1].sd[0] = sx(0x3BA30000u);
    c.r[v1].d[0] = c.r[v1].d[0] | 55050ull;
    li(c, a0, reg(c, s0) + 252u);
    c.f[1] = reg(c, v1);
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 10;
    c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); VCALL(0x0026CB14u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[12] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x0026CDD8u);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0026CB50u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x0026CE00u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0026CB50u | kUnwind; return true; }
        }
    }
    li(c, t9, ld32((reg(c, s0) + 256u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 252u); VCALL(0x0026CB60u);
    c.budget -= 2;
    li(c, a0, sp0 + 976u); CALL(0x00322CE0u, 0x0026CB68u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, s2, sp0 + 964u);
    st32((sp0 + 944u), 0u);
    li(c, s1, sp0 + 968u);
    st32((sp0 + 948u), 0u);
    li(c, a0, reg(c, s0) + 244u);
    st32((sp0 + 952u), reg(c, v0));
    st32((sp0 + 956u), reg(c, v0));
    li(c, t9, ld32((reg(c, s0) + 248u)));
    st32((sp0 + 972u), reg(c, v0));
    st32((sp0 + 960u), 0u);
    st32((reg(c, s2)), 0u);
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 15;
    st32((reg(c, s1)), 0u); VCALL(0x0026CBA4u);
    st32((sp0 + 1052u), c.f[0]);
    c.budget -= 3;
    li(c, a0, sp0 + 560u); CALL(0x00137DB0u, 0x0026CBB0u);
    li(c, a0, sp0 + 560u);
    c.budget -= 3;
    li(c, a1, sp0 + 1052u); CALL(0x00137D00u, 0x0026CBBCu);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 816u); CALL(0x00137CA0u, 0x0026CBC8u);
    li(c, a0, sp0 + 752u);
    li(c, a1, sp0 + 944u);
    c.budget -= 4;
    li(c, a2, sp0 + 816u); CALL(0x003239D0u, 0x0026CBD8u);
    c.r[v0].sd[0] = sx(0x42700000u);
    ld128((sp0 + 752u) & ~15u, c.r[v1]);
    c.f[8] = reg(c, v0);
    li(c, a0, sp0 + 688u);
    c.r[v0].sd[0] = sx(0x428C0000u);
    c.f[5] = reg(c, v0);
    c.r[v0].sd[0] = sx(0x41700000u);
    st128((sp0 + 944u) & ~15u, c.r[v1]);
    c.f[3] = reg(c, v0);
    c.f[9] = ld32((sp0 + 944u));
    c.r[v0].sd[0] = sx(0x41480000u);
    c.f[0] = reg(c, v0);
    c.f[7] = ld32((reg(c, s0) + 204u));
    c.r[v0].sd[0] = sx(0x41F80000u);
    c.f[2] = c.f[0] ^ fp::kSign;
    c.f[1] = reg(c, v0);
    c.f[0] = 0u;
    c.f[6] = ld32((sp0 + 944u));
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[9]);
    st32((reg(c, s2)), c.f[0]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[8], c.f[7]);
    c.f[1] = fp::ee::mul(c.fcr31, c.f[0], c.f[6]);
    c.f[4] = ld32((sp0 + 952u));
    c.f[0] = fp::ee::mul(c.fcr31, c.f[5], c.f[7]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[4]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[3]);
    st32((sp0 + 960u), c.f[1]);
    c.budget -= 30;
    st32((reg(c, s1)), c.f[0]); CALL(0x00322CE0u, 0x0026CC50u);
    c.budget -= 2;
    li(c, a0, sp0 + 688u); CALL(0x00322CE0u, 0x0026CC58u);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v1].sd[0] = sx(0x00470000u);
    c.f[2] = ld32((reg(c, v0) - 4416u));
    li(c, a0, sp0 + 976u);
    c.f[1] = ld32((reg(c, v1) - 4412u));
    c.r[a1].d[0] = c.r[a0].d[0] + 0ull;
    li(c, a2, sp0 + 688u);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[0] = ld32((reg(c, v0) - 4408u));
    st32((sp0 + 688u), c.f[2]);
    st32((sp0 + 708u), c.f[1]);
    c.budget -= 13;
    st32((sp0 + 728u), c.f[0]); CALL(0x001063A0u, 0x0026CC8Cu);
    li(c, t9, ld32((reg(c, s0) + 248u)));
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 244u); VCALL(0x0026CC9Cu);
    li(c, t9, ld32((reg(c, s0) + 256u)));
    c.f[20] = c.f[0];
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 5;
    li(c, a0, reg(c, s0) + 252u); VCALL(0x0026CCB0u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 812u), reg(c, v0));
    li(c, a0, sp0 + 496u);
    st32((sp0 + 800u), 0u);
    st32((sp0 + 808u), 0u);
    c.budget -= 8;
    st32((sp0 + 804u), c.f[0]); CALL(0x0017BD90u, 0x0026CCD0u);
    c.budget -= 2;
    li(c, a0, sp0 + 496u); CALL(0x00198E70u, 0x0026CCD8u);
    li(c, a0, sp0 + 496u);
    c.budget -= 3;
    li(c, a1, sp0 + 800u); CALL(0x003229D0u, 0x0026CCE4u);
    li(c, a0, sp0 + 432u);
    li(c, a1, sp0 + 496u);
    c.budget -= 4;
    li(c, a2, sp0 + 976u); CALL(0x00198E10u, 0x0026CCF4u);
    li(c, a0, sp0 + 976u);
    c.budget -= 3;
    li(c, a1, sp0 + 432u); CALL(0x00159920u, 0x0026CD00u);
    ld128((sp0 + 960u) & ~15u, c.r[v1]);
    li(c, v0, 0u + 1u);
    st128((sp0 + 1024u) & ~15u, c.r[v1]);
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 240u)));
    c.budget -= 6;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, v1, ld32((reg(c, s0) + 4u)));
        ld128((sp0 + 976u) & ~15u, c.r[v0]);
        li(c, a0, reg(c, v1) + 288u);
        st128((reg(c, v1) + 288u) & ~15u, c.r[v0]);
        ld128((sp0 + 992u) & ~15u, c.r[v0]);
        st128((reg(c, v1) + 304u) & ~15u, c.r[v0]);
        ld128((sp0 + 1008u) & ~15u, c.r[v0]);
        st128((reg(c, v1) + 320u) & ~15u, c.r[v0]);
        ld128((sp0 + 1024u) & ~15u, c.r[v0]);
        c.budget -= 11;
        st128((reg(c, v1) + 336u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x0026CD44u);
        c.budget -= 2;
        c.r[v1].d[0] = ld8((reg(c, s0) + 260u));
    } else {
        li(c, v1, ld32((reg(c, s0) + 12u)));
        ld128((sp0 + 976u) & ~15u, c.r[v0]);
        li(c, a0, reg(c, v1) + 288u);
        st128((reg(c, v1) + 288u) & ~15u, c.r[v0]);
        ld128((sp0 + 992u) & ~15u, c.r[v0]);
        st128((reg(c, v1) + 304u) & ~15u, c.r[v0]);
        ld128((sp0 + 1008u) & ~15u, c.r[v0]);
        st128((reg(c, v1) + 320u) & ~15u, c.r[v0]);
        ld128((sp0 + 1024u) & ~15u, c.r[v0]);
        c.budget -= 11;
        st128((reg(c, v1) + 336u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x0026CD78u);
        c.r[v1].d[0] = ld8((reg(c, s0) + 260u));
        c.budget -= 1;
    }
    c.budget -= 2;
    if (c.r[v1].d[0] != 0ull) {
        c.r[s5].d[0] = 0ull + 0ull;
        c.r[s4].d[0] = c.r[s0].d[0] + 0ull;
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
            li(c, a0, sp0 + 880u); CALL(0x00322CE0u, 0x0026CE3Cu);
            c.budget -= 2;
            li(c, a0, sp0 + 624u); CALL(0x00322CE0u, 0x0026CE44u);
            c.budget -= 2;
            li(c, a0, sp0 + 624u); CALL(0x00322CE0u, 0x0026CE4Cu);
            c.r[v0].sd[0] = sx(0x00470000u);
            c.r[v1].sd[0] = sx(0x00470000u);
            c.f[2] = ld32((reg(c, v0) - 4416u));
            li(c, a0, sp0 + 880u);
            c.f[1] = ld32((reg(c, v1) - 4412u));
            c.r[a1].d[0] = c.r[a0].d[0] + 0ull;
            li(c, a2, sp0 + 624u);
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 4408u));
            st32((sp0 + 624u), c.f[2]);
            st32((reg(c, s3)), c.f[1]);
            c.budget -= 13;
            st32((reg(c, s2)), c.f[0]); CALL(0x001063A0u, 0x0026CE80u);
            li(c, v0, 0u + 6u);
            c.budget -= 3;
            if (c.r[s5].d[0] == c.r[v0].d[0]) {
                li(c, t9, ld32((reg(c, s0) + 248u)));
                li(c, t9, ld32((reg(c, t9) + 8u)));
                c.budget -= 4;
                li(c, a0, reg(c, s0) + 244u); VCALL(0x0026CE9Cu);
                c.r[v0].sd[0] = sx(0x3F800000u);
                li(c, a0, sp0 + 368u);
                st32((reg(c, s6)), c.f[0]);
                st32((reg(c, s8)), reg(c, v0));
                st32((sp0 + 784u), 0u);
                c.budget -= 7;
                st32((reg(c, s7)), 0u); CALL(0x0017BD90u, 0x0026CEB8u);
                c.budget -= 2;
                li(c, a0, sp0 + 368u); CALL(0x00198E70u, 0x0026CEC0u);
                li(c, a0, sp0 + 368u);
                c.budget -= 3;
                li(c, a1, sp0 + 784u); CALL(0x003229D0u, 0x0026CECCu);
                li(c, a0, sp0 + 304u);
                li(c, a1, sp0 + 368u);
                c.budget -= 4;
                li(c, a2, sp0 + 880u); CALL(0x00198E10u, 0x0026CEDCu);
                li(c, a0, sp0 + 880u);
                c.budget -= 3;
                li(c, a1, sp0 + 304u); CALL(0x00159920u, 0x0026CEE8u);
                c.budget -= 2;
            } else {
                li(c, t9, ld32((reg(c, s0) + 248u)));
                li(c, t9, ld32((reg(c, t9) + 8u)));
                c.budget -= 4;
                li(c, a0, reg(c, s0) + 244u); VCALL(0x0026CF00u);
                li(c, t9, ld32((reg(c, s0) + 256u)));
                c.f[20] = c.f[0];
                li(c, t9, ld32((reg(c, t9) + 8u)));
                c.budget -= 5;
                li(c, a0, reg(c, s0) + 252u); VCALL(0x0026CF14u);
                li(c, v0, sp0 + 776u);
                c.r[v1].sd[0] = sx(0x3F800000u);
                st32((reg(c, v0)), 0u);
                c.f[0] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
                li(c, v0, sp0 + 780u);
                li(c, a0, sp0 + 240u);
                st32((reg(c, v0)), reg(c, v1));
                li(c, v0, sp0 + 772u);
                st32((sp0 + 768u), 0u);
                c.budget -= 11;
                st32((reg(c, v0)), c.f[0]); CALL(0x0017BD90u, 0x0026CF40u);
                c.budget -= 2;
                li(c, a0, sp0 + 240u); CALL(0x00198E70u, 0x0026CF48u);
                li(c, a0, sp0 + 240u);
                c.budget -= 3;
                li(c, a1, sp0 + 768u); CALL(0x003229D0u, 0x0026CF54u);
                li(c, a0, sp0 + 176u);
                li(c, a1, sp0 + 240u);
                c.budget -= 4;
                li(c, a2, sp0 + 880u); CALL(0x00198E10u, 0x0026CF64u);
                li(c, a0, sp0 + 880u);
                c.budget -= 3;
                li(c, a1, sp0 + 176u); CALL(0x00159920u, 0x0026CF70u);
            }
            ld128((sp0 + 960u) & ~15u, c.r[v1]);
            ld128((sp0 + 880u) & ~15u, c.r[v0]);
            st128((reg(c, s1)) & ~15u, c.r[v1]);
            li(c, v1, ld32((reg(c, s4) + 16u)));
            st128((reg(c, v1) + 288u) & ~15u, c.r[v0]);
            li(c, a0, reg(c, v1) + 288u);
            li(c, v0, sp0 + 896u);
            ld128((reg(c, v0)) & ~15u, c.r[v0]);
            st128((reg(c, v1) + 304u) & ~15u, c.r[v0]);
            li(c, v0, sp0 + 912u);
            ld128((reg(c, v0)) & ~15u, c.r[v0]);
            st128((reg(c, v1) + 320u) & ~15u, c.r[v0]);
            ld128((reg(c, s1)) & ~15u, c.r[v0]);
            c.budget -= 15;
            st128((reg(c, v1) + 336u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x0026CFACu);
            li(c, s5, reg(c, s5) + 1u);
            c.r[v1].d[0] = c.r[s5].sd[0] < 13ll ? 1ull : 0ull;
            c.budget -= 4;
            again = c.r[v1].d[0] != 0ull; li(c, s4, reg(c, s4) + 4u);
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026CE34u | kUnwind; return true; } }
        } while (again); }
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0026CD84u | kUnwind; return true; }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 160u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 144u) & ~15u, c.r[s8]);
    ld128((sp0 + 128u) & ~15u, c.r[s7]);
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 12;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1056u);  c.pc = to; return true; }
}

// FUN_0026D000: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1AF5B0, 1E0AA0, 323B10, 32F1C0, 32F300, 32F580, 32F6A0. Evidencia: traduccion. Confianza: baja.
bool vec_func_0026D000(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 432u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st64((sp0 + 192u), c.r[ra].d[0]);
    st128((sp0 + 176u) & ~15u, c.r[s8]);
    st128((sp0 + 160u) & ~15u, c.r[s7]);
    st128((sp0 + 144u) & ~15u, c.r[s6]);
    st128((sp0 + 128u) & ~15u, c.r[s5]);
    st128((sp0 + 112u) & ~15u, c.r[s4]);
    st128((sp0 + 96u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 80u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = 0ull + 0ull;
    st128((sp0 + 64u) & ~15u, c.r[s1]);
    st128((sp0 + 48u) & ~15u, c.r[s0]);
    st32((sp0 + 44u), c.f[31]);
    st32((sp0 + 40u), c.f[30]);
    st32((sp0 + 36u), c.f[29]);
    st32((sp0 + 32u), c.f[28]);
    st32((sp0 + 28u), c.f[27]);
    st32((sp0 + 24u), c.f[26]);
    st32((sp0 + 20u), c.f[25]);
    st32((sp0 + 16u), c.f[24]);
    st32((sp0 + 12u), c.f[23]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    c.f[5] = ld32((reg(c, a0) + 216u));
    c.f[4] = ld32((reg(c, a0) + 232u));
    c.f[3] = ld32((reg(c, a0) + 212u));
    c.f[2] = ld32((reg(c, a0) + 228u));
    c.f[1] = ld32((reg(c, a0) + 208u));
    c.f[0] = ld32((reg(c, a0) + 224u));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    st32((sp0 + 364u), reg(c, v1));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 360u), c.f[4]);
    st32((sp0 + 356u), c.f[2]);
    st32((sp0 + 352u), c.f[0]);
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a0) + 360u)));
    c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 43;
    { const bool t = c.r[at].d[0] == 0ull; c.f[31] = c.f[12];  if (t) { goto L_0026D6B0; } }
    c.r[v1].sd[0] = sx(0x00470000u);
    c.r[a1].sd[0] = sx(0x00470000u);
    c.f[25] = ld32((reg(c, v1) - 4400u));
    c.r[s5].d[0] = 0ull + 0ull;
    c.f[2] = ld32((reg(c, a1) - 4448u));
    c.r[s1].d[0] = 0ull + 0ull;
    li(c, s0, 0u + 1u);
    li(c, s6, sp0 + 340u);
    li(c, s7, sp0 + 344u);
    li(c, s8, sp0 + 324u);
    c.r[v1].sd[0] = sx(0x3D4C0000u);
    c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
    c.f[0] = reg(c, v1);
    c.f[24] = fp::ee::mul(c.fcr31, c.f[0], c.f[31]);
    c.r[v1].sd[0] = sx(0x3CA30000u);
    c.r[a0].d[0] = c.r[v1].d[0] | 55050ull;
    c.r[v1].sd[0] = sx(0x3C000000u);
    c.f[0] = reg(c, a0);
    c.f[3] = reg(c, v1);
    c.f[23] = fp::ee::mul(c.fcr31, c.f[0], c.f[31]);
    c.r[a0].sd[0] = sx(0x00470000u);
    c.r[v1].sd[0] = sx(0x00470000u);
    c.f[0] = ld32((reg(c, v1) - 4440u));
    c.f[1] = ld32((reg(c, a0) - 4444u));
    c.f[22] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[3]);
    st32((sp0 + 212u), c.f[0]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[3]);
    st32((sp0 + 220u), c.f[0]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[3], c.f[1]);
    st32((sp0 + 216u), c.f[0]);
    c.budget -= 32;
L_0026D12C:;
    li(c, a0, ld32((reg(c, s4) + 364u)));
    li(c, v1, 0u + 2u);
    li(c, s2, reg(c, a0) + reg(c, s5));
    c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 24u)));
    c.budget -= 6;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        c.budget -= 2;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { goto L_0026D690; } }
        }
        li(c, v0, ld32((reg(c, s4) + 356u)));
        c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
        li(c, a2, reg(c, gp) - 30948u);
        c.budget -= 5;
        li(c, a0, reg(c, v0) + 112u); CALL(0x0032F1C0u, 0x0026D16Cu);
        li(c, v0, ld32((reg(c, s4) + 356u)));
        c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
        li(c, a2, reg(c, gp) - 30944u);
        c.budget -= 5;
        li(c, a0, reg(c, v0) + 112u); CALL(0x0032F1C0u, 0x0026D180u);
        c.r[v1].d[0] = ld8((reg(c, s4) + 369u));
        c.budget -= 3;
        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_0026D690; } }
        c.budget -= 2;
        CALL(0x001AF5B0u, 0x0026D194u);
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
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((reg(c, s2) + 20u), c.f[1]);
        c.f[2] = ld32((reg(c, s4) + 372u));
        c.f[3] = reg(c, v0);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s4) + 360u)));
        c.f[2] = fp::ee::div(c.fcr31, c.f[3], c.f[2]);
        c.f[1] = reg(c, v0);
        c.f[2] = fp::ee::add(c.fcr31, c.f[25], c.f[2]);
        c.f[1] = fp::cvt_s_w(c.f[1]);
        c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[3]));
        c.budget -= 20;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s2) + 16u), c.f[0]);  if (t) { goto L_0026D6B8; } }
        c.budget -= 1;
        { bool again;
        do {
            c.f[0] = ld32((reg(c, s2) + 16u));
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[3]);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[3]));
            st32((reg(c, s2) + 16u), c.f[0]);
            c.budget -= 7;
            again = !(c.fcr31 & kFpuCondition);
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026D218u | kUnwind; return true; } }
        } while (again); }
        c.budget -= 2;
        li(c, v0, 0u + 2u);
        c.budget -= 2;
        st16((reg(c, s2) + 24u), static_cast<std::uint16_t>(reg(c, v0)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0026D240u | kUnwind; return true; }
    }
L_0026D240:;
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[1] = ld32((reg(c, s2) + 20u));
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[24]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s2) + 20u), c.f[1]);
        if (t) {
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 3;
            st32((reg(c, s2) + 20u), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0026D260u | kUnwind; return true; }
        }
    }
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[2] = ld32((reg(c, s2) + 16u));
    c.f[3] = ld32((reg(c, s4) + 372u));
    c.f[1] = 0u;
    c.f[0] = reg(c, v0);
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[31]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 11;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s2) + 16u), c.f[1]);  if (t) { goto L_0026D710; } }
    c.r[v0].d[0] = ld8((reg(c, s4) + 369u));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        li(c, a2, reg(c, gp) - 30932u);
        st32((reg(c, s2) + 16u), c.f[0]);
        li(c, v0, ld32((reg(c, s4) + 356u)));
        c.budget -= 7;
        li(c, a0, reg(c, v0) + 112u); CALL(0x0032F1C0u, 0x0026D514u);
        li(c, v0, ld32((reg(c, s4) + 356u)));
        c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
        li(c, a2, reg(c, gp) - 30928u);
        c.budget -= 5;
        li(c, a0, reg(c, v0) + 112u); CALL(0x0032F1C0u, 0x0026D528u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull;  if (t) { goto L_0026D690; } }
    }
    c.budget -= 2;
    CALL(0x001AF5B0u, 0x0026D2A0u);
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
    CALL(0x00323B10u, 0x0026D2F4u);
    ld128((sp0 + 272u) & ~15u, c.r[v1]);
    c.r[a0].sd[0] = sx(0x3F800000u);
    li(c, v0, sp0 + 348u);
    st32((sp0 + 336u), 0u);
    st32((reg(c, v0)), reg(c, a0));
    c.f[5] = ld32((reg(c, s4) + 232u));
    st32((reg(c, s6)), 0u);
    c.f[3] = ld32((reg(c, s4) + 228u));
    st32((reg(c, s7)), 0u);
    c.f[1] = ld32((reg(c, s4) + 224u));
    c.r[v0].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 28992u)));
    c.f[6] = reg(c, a0);
    st128((sp0 + 336u) & ~15u, c.r[v1]);
    c.f[4] = ld32((reg(c, s7)));
    c.f[0] = ld32((sp0 + 336u));
    c.f[2] = ld32((reg(c, s6)));
    c.f[28] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    c.f[29] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.budget -= 20;
    { const bool t = c.r[v0].d[0] == 0ull; c.f[30] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        if (t) {
            c.r[v0].sd[0] = sx(0x00470000u);
            st32((reg(c, v0) - 4460u), c.f[6]);
            c.r[a0].sd[0] = sx(0x40A00000u);
            c.r[v1].sd[0] = sx(0x00470000u);
            c.r[v0].sd[0] = sx(0x00470000u);
            st32((reg(c, v1) - 4464u), reg(c, a0));
            c.r[v1].sd[0] = sx(0x41200000u);
            st32((reg(c, v0) - 4456u), reg(c, v1));
            c.r[v0].sd[0] = sx(0x00470000u);
            st32((reg(c, v0) - 4452u), c.f[6]);
            li(c, v0, 0u + 1u);
            c.budget -= 13;
            st8((reg(c, gp) - 28992u), static_cast<std::uint8_t>(reg(c, v0)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0026D348u | kUnwind; return true; }
        } else {
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    CALL(0x001AF5B0u, 0x0026D350u);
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
    c.f[21] = ld32((reg(c, v0) - 4456u));
    c.f[27] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 9;
    CALL(0x001AF5B0u, 0x0026D3A4u);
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
    c.f[20] = ld32((reg(c, v0) - 4460u));
    c.f[26] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 9;
    CALL(0x001AF5B0u, 0x0026D3F8u);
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
    c.r[t0].sd[0] = sx(0x40000000u);
    c.r[a3].sd[0] = sx(0x3F800000u);
    c.r[v0].sd[0] = sx(0x3B830000u);
    c.f[5] = fp::ee::div(c.fcr31, c.f[6], c.f[5]);
    c.r[a0].d[0] = c.r[v0].d[0] | 4719ull;
    li(c, v0, sp0 + 268u);
    c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
    st32((reg(c, v0)), reg(c, a3));
    li(c, a2, reg(c, gp) - 30940u);
    li(c, v0, sp0 + 260u);
    c.f[0] = ld32((reg(c, v1) - 4464u));
    c.f[4] = reg(c, t0);
    c.f[2] = fp::ee::mul(c.fcr31, c.f[26], c.f[20]);
    c.f[5] = fp::ee::mul(c.fcr31, c.f[5], c.f[0]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[4]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[5], c.f[0]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[30], c.f[0]);
    st32((sp0 + 256u), c.f[0]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[20], c.f[4]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]);
    c.f[3] = reg(c, a3);
    c.f[2] = fp::ee::mul(c.fcr31, c.f[27], c.f[21]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[3]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[29], c.f[0]);
    st32((reg(c, v0)), c.f[0]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[21], c.f[4]);
    li(c, v0, sp0 + 264u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[28], c.f[0]);
    st32((reg(c, v0)), c.f[0]);
    ld128((sp0 + 256u) & ~15u, c.r[v0]);
    c.f[1] = reg(c, a0);
    st128((reg(c, s2)) & ~15u, c.r[v0]);
    c.f[0] = ld32((reg(c, s2) + 16u));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[3]);
    st32((reg(c, s2) + 16u), c.f[0]);
    c.f[0] = ld32((sp0 + 352u));
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    st32((reg(c, s2) + 28u), c.f[0]);
    li(c, v0, ld32((reg(c, s4) + 356u)));
    c.budget -= 45;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F1C0u, 0x0026D4DCu);
    li(c, v0, ld32((reg(c, s4) + 356u)));
    c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
    li(c, a2, reg(c, gp) - 30936u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F1C0u, 0x0026D4F0u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { goto L_0026D710; } }
L_0026D570:;
    c.r[v0].sd[0] = sx(0x40000000u);
    c.f[1] = reg(c, v0);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[2] = reg(c, v1);
    c.r[v0].sd[0] = sx(0x3F000000u);
    c.f[0] = reg(c, v0);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[4], c.f[0]);
    c.r[v0].sd[0] = sx(0x3F4C0000u);
    c.r[a0].d[0] = c.r[v0].d[0] | 52429ull;
    c.r[v0].sd[0] = sx(0x3E4C0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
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
    c.r[v0].sd[0] = sx(0x3C000000u);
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
    st8((reg(c, v0)), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
    li(c, v1, 0u + 255u);
    li(c, v0, sp0 + 429u);
    st8((reg(c, v0)), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, a2, sp0 + 428u);
    li(c, v0, sp0 + 430u);
    st8((sp0 + 428u), static_cast<std::uint8_t>(reg(c, v1)));
    st8((reg(c, v0)), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, v0, ld32((reg(c, s4) + 356u)));
    c.budget -= 14;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F580u, 0x0026D658u);
    li(c, v0, sp0 + 427u);
    li(c, v1, 0u + 255u);
    st8((reg(c, v0)), static_cast<std::uint8_t>(reg(c, s2)));
    c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
    li(c, v0, sp0 + 425u);
    st8((sp0 + 424u), static_cast<std::uint8_t>(reg(c, v1)));
    st8((reg(c, v0)), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, a2, sp0 + 424u);
    li(c, v0, sp0 + 426u);
    st8((reg(c, v0)), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, v0, ld32((reg(c, s4) + 356u)));
    c.budget -= 13;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F580u, 0x0026D68Cu);
    c.budget -= 1;
L_0026D690:;
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s4) + 360u)));
    li(c, s3, reg(c, s3) + 1u);
    li(c, s5, reg(c, s5) + 32u);
    li(c, s1, reg(c, s1) + 2u);
    c.r[v1].d[0] = c.r[s3].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 7;
    { const bool t = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 2u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026D12Cu | kUnwind; return true; } goto L_0026D12C; } }
    c.budget -= 1;
L_0026D6B0:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { goto L_0026D858; } }
L_0026D6B8:;
    li(c, v0, 0u + 2u);
    c.budget -= 1;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st16((reg(c, s2) + 24u), static_cast<std::uint16_t>(reg(c, v0)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026D240u | kUnwind; return true; } goto L_0026D240; } }
L_0026D710:;
    li(c, a0, sp0 + 408u);
    c.f[0] = ld32((reg(c, s2) + 4u));
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    c.f[0] = fp::ee::add(c.fcr31, c.f[23], c.f[0]);
    c.budget -= 6;
    st32((reg(c, s2) + 4u), c.f[0]); CALL(0x001E0AA0u, 0x0026D728u);
    li(c, v0, ld32((reg(c, s4) + 356u)));
    c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
    li(c, a2, sp0 + 408u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F6A0u, 0x0026D73Cu);
    c.r[v1].sd[0] = sx(0x3F800000u);
    li(c, v0, sp0 + 332u);
    st32((reg(c, v0)), reg(c, v1));
    li(c, a0, sp0 + 392u);
    c.r[v0].sd[0] = sx(0x41F00000u);
    st32((sp0 + 320u), 0u);
    c.f[0] = reg(c, v0);
    st32((reg(c, s8)), 0u);
    li(c, a1, sp0 + 320u);
    li(c, v0, sp0 + 328u);
    st32((reg(c, v0)), 0u);
    ld128((reg(c, s2)) & ~15u, c.r[v0]);
    st128((sp0 + 320u) & ~15u, c.r[v0]);
    li(c, v0, sp0 + 328u);
    c.f[1] = ld32((reg(c, v0)));
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 18;
    st32((reg(c, s8)), c.f[0]); CALL(0x001E0AA0u, 0x0026D784u);
    li(c, v0, ld32((reg(c, s4) + 356u)));
    c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
    li(c, a2, sp0 + 392u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F6A0u, 0x0026D798u);
    c.f[0] = ld32((sp0 + 220u));
    li(c, v0, sp0 + 248u);
    c.r[a0].sd[0] = sx(0x3F3E0000u);
    c.r[v1].sd[0] = sx(0x3C000000u);
    st32((sp0 + 240u), c.f[22]);
    c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
    li(c, a2, sp0 + 304u);
    st32((reg(c, v0)), c.f[0]);
    li(c, v0, sp0 + 244u);
    st32((reg(c, v0)), reg(c, a0));
    li(c, v0, sp0 + 252u);
    st32((reg(c, v0)), reg(c, v1));
    ld128((sp0 + 240u) & ~15u, c.r[v0]);
    st128((sp0 + 304u) & ~15u, c.r[v0]);
    li(c, v0, ld32((reg(c, s4) + 356u)));
    c.budget -= 17;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F300u, 0x0026D7DCu);
    c.f[0] = ld32((sp0 + 216u));
    li(c, v0, sp0 + 232u);
    c.r[a0].sd[0] = sx(0x3F3E0000u);
    c.r[v1].sd[0] = sx(0x3C000000u);
    c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
    li(c, a2, sp0 + 288u);
    st32((sp0 + 224u), c.f[0]);
    c.f[0] = ld32((sp0 + 212u));
    st32((reg(c, v0)), c.f[0]);
    li(c, v0, sp0 + 228u);
    st32((reg(c, v0)), reg(c, a0));
    li(c, v0, sp0 + 236u);
    st32((reg(c, v0)), reg(c, v1));
    ld128((sp0 + 224u) & ~15u, c.r[v0]);
    st128((sp0 + 288u) & ~15u, c.r[v0]);
    li(c, v0, ld32((reg(c, s4) + 356u)));
    c.budget -= 18;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F300u, 0x0026D824u);
    c.f[2] = ld32((reg(c, s2) + 16u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[4] = ld32((reg(c, s2) + 20u));
    c.f[1] = reg(c, v0);
    c.r[v0].sd[0] = sx(0x3F000000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[4]) < fp::key(c.f[0]));
    c.budget -= 10;
    { const bool t = !(c.fcr31 & kFpuCondition); c.f[5] = fp::ee::sub(c.fcr31, c.f[1], c.f[2]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026D570u | kUnwind; return true; } goto L_0026D570; } }
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0026D530u | kUnwind; return true; }
    c.r[v1].sd[0] = sx(0x40000000u);
    c.f[0] = reg(c, v1);
    c.r[v0].sd[0] = sx(0x3F4C0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    c.f[2] = fp::ee::mul(c.fcr31, c.f[0], c.f[4]);
    c.f[3] = reg(c, v0);
    c.f[0] = 0u;
    c.r[v0].sd[0] = sx(0x3E4C0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    c.f[1] = reg(c, v0);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[2]);
    c.budget -= 15;
    { const bool t = 0ull == 0ull; c.f[5] = fp::ee::mul(c.fcr31, c.f[5], c.f[0]);  if (t) { goto L_0026D5C8; } }
L_0026D858:;
    c.r[ra].d[0] = ld64((sp0 + 192u));
    ld128((sp0 + 176u) & ~15u, c.r[s8]);
    c.f[31] = ld32((sp0 + 44u));
    ld128((sp0 + 160u) & ~15u, c.r[s7]);
    c.f[30] = ld32((sp0 + 40u));
    ld128((sp0 + 144u) & ~15u, c.r[s6]);
    c.f[29] = ld32((sp0 + 36u));
    ld128((sp0 + 128u) & ~15u, c.r[s5]);
    c.f[28] = ld32((sp0 + 32u));
    ld128((sp0 + 112u) & ~15u, c.r[s4]);
    c.f[27] = ld32((sp0 + 28u));
    ld128((sp0 + 96u) & ~15u, c.r[s3]);
    c.f[26] = ld32((sp0 + 24u));
    ld128((sp0 + 80u) & ~15u, c.r[s2]);
    c.f[25] = ld32((sp0 + 20u));
    ld128((sp0 + 64u) & ~15u, c.r[s1]);
    c.f[24] = ld32((sp0 + 16u));
    ld128((sp0 + 48u) & ~15u, c.r[s0]);
    c.f[23] = ld32((sp0 + 12u));
    c.f[22] = ld32((sp0 + 8u));
    c.f[21] = ld32((sp0 + 4u));
    c.f[20] = ld32((sp0));
    c.budget -= 24;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 432u);  c.pc = to; return true; }
}

// FUN_0026DCA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 11D2A0, 1500E0, 1523F0, 152900, 152DE0, 1CF790, 1CFC70, 1D8D30, 26CAB0, 26D8C0; 28 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0026DCA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 208u); sp0 = reg(c, sp);
    li(c, v0, 0u + 1u);
    st64((sp0 + 144u), c.r[ra].d[0]);
    st128((sp0 + 128u) & ~15u, c.r[s8]);
    st128((sp0 + 112u) & ~15u, c.r[s7]);
    st128((sp0 + 96u) & ~15u, c.r[s6]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st32((reg(c, a0)), reg(c, a1));
    st32((reg(c, a0) + 180u), reg(c, a2));
    st32((reg(c, a0) + 184u), reg(c, t0));
    st16((reg(c, a0) + 188u), static_cast<std::uint16_t>(reg(c, t1)));
    li(c, v1, ld32((reg(c, a0))));
    li(c, v1, ld32((reg(c, v1) + 24u)));
    st32((reg(c, a0) + 172u), reg(c, v1));
    li(c, v1, ld32((reg(c, a0))));
    li(c, v1, ld32((reg(c, v1) + 12u)));
    st32((reg(c, a0) + 176u), reg(c, v1));
    st16((reg(c, a0) + 240u), static_cast<std::uint16_t>(reg(c, a3)));
    li(c, a0, ld32((reg(c, a0))));
    c.r[v1].d[0] = ld16((reg(c, a0) + 32u));
    c.budget -= 28;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, v0, 0u + 3u);
        c.budget -= 3;
        st32((reg(c, s1) + 192u), reg(c, v0));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0026DD24u | kUnwind; return true; }
    } else {
        c.r[v0].d[0] = ld16((reg(c, a0) + 34u));
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            st32((reg(c, s1) + 192u), 0u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0026DD24u | kUnwind; return true; }
        } else {
            li(c, v0, reg(c, v0) - 1u);
            st32((reg(c, s1) + 192u), reg(c, v0));
            c.budget -= 2;
        }
    }
    li(c, v0, ld32((reg(c, s1))));
    li(c, s0, ld32((reg(c, v0))));
    c.budget -= 4;
    li(c, a0, 0u + 64u); CALL(0x00100590u, 0x0026DD34u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00152DE0u, 0x0026DD44u);
        }
    }
    st32((reg(c, s1) + 8u), reg(c, s2));
    li(c, v1, ld32((reg(c, s0) + 20u)));
    li(c, v0, ld32((reg(c, s0) + 24u)));
    li(c, a0, ld32((reg(c, s1) + 8u)));
    li(c, v1, ld32((reg(c, v1) + 56u)));
    c.budget -= 7;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x00152900u, 0x0026DD60u);
    c.budget -= 2;
    li(c, a0, 0u + 960u); CALL(0x00100590u, 0x0026DD68u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 1u); CALL(0x001500E0u, 0x0026DD7Cu);
        }
    }
    st32((reg(c, s1) + 4u), reg(c, s2));
    c.r[a1].sd[0] = sx(0x00470000u);
    li(c, a3, ld32((reg(c, s1) + 180u)));
    li(c, a1, reg(c, a1) - 4512u);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, a2, 0u + 1u);
    li(c, v1, ld32((reg(c, s0) + 20u)));
    li(c, v0, ld32((reg(c, s0) + 24u)));
    li(c, a3, reg(c, a3) << 1);
    li(c, a1, reg(c, a1) + reg(c, a3));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a1))));
    li(c, t9, ld32((reg(c, t9) + 116u)));
    li(c, a1, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, ld32((reg(c, v1))));
    c.budget -= 18;
    li(c, a1, reg(c, v0) + reg(c, v1)); VCALL(0x0026DDC4u);
    c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1) + 188u)));
    c.r[v1].sd[0] = sx(0x00470000u);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, v1, reg(c, v1) - 4496u);
    li(c, v0, ld32((reg(c, s1) + 176u)));
    li(c, a1, reg(c, a1) << 1);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v1))));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, a1, ld32((reg(c, v0))));
    c.budget -= 15;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x0026DE00u);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, v0, ld32((reg(c, s1) + 176u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, a1, ld32((reg(c, v0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 7;
    li(c, a2, 0u + 1u); VCALL(0x0026DE1Cu);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, v0, ld32((reg(c, s1) + 176u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, a1, ld32((reg(c, v0) + 4u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 7;
    li(c, a2, 0u + 2u); VCALL(0x0026DE38u);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, v0, ld32((reg(c, s1) + 176u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, a1, ld32((reg(c, v0))));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 7;
    li(c, a2, 0u + 3u); VCALL(0x0026DE54u);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, v0, ld32((reg(c, s1) + 176u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 6;
    li(c, a1, ld32((reg(c, v0) + 52u))); VCALL(0x0026DE6Cu);
    li(c, a1, ld32((reg(c, gp) - 28984u)));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s1) + 4u))); CALL(0x001D8D30u, 0x0026DE78u);
    li(c, a1, ld32((reg(c, gp) - 28980u)));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s1) + 4u))); CALL(0x001D8D30u, 0x0026DE84u);
    li(c, s2, ld32((reg(c, s1) + 4u)));
    c.r[v0].sd[0] = sx(0x477F0000u);
    li(c, a1, ld32((reg(c, s1) + 8u)));
    c.r[v0].d[0] = c.r[v0].d[0] | 65280ull;
    c.f[12] = reg(c, v0);
    c.r[a2].d[0] = 0ull + 0ull;
    c.budget -= 8;
    li(c, a0, reg(c, s2) + 704u); CALL(0x001523F0u, 0x0026DEA4u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 176u), 0u);
    st32((sp0 + 188u), reg(c, v0));
    st32((sp0 + 180u), 0u);
    st32((sp0 + 184u), 0u);
    ld128((sp0 + 176u) & ~15u, c.r[v0]);
    st128((reg(c, s2) + 848u) & ~15u, c.r[v0]);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 12;
    li(c, a1, 0u + 128u); VCALL(0x0026DED4u);
    c.budget -= 2;
    li(c, a0, 0u + 960u); CALL(0x00100590u, 0x0026DEDCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 1u); CALL(0x001500E0u, 0x0026DEF0u);
        }
    }
    st32((reg(c, s1) + 12u), reg(c, s2));
    li(c, a2, 0u + 1u);
    li(c, a0, ld32((reg(c, s1) + 12u)));
    li(c, v1, ld32((reg(c, s0) + 20u)));
    li(c, v0, ld32((reg(c, s0) + 24u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, v1, ld32((reg(c, v1) + 60u)));
    li(c, t9, ld32((reg(c, t9) + 116u)));
    c.budget -= 10;
    li(c, a1, reg(c, v0) + reg(c, v1)); VCALL(0x0026DF18u);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v0) - 4480u)));
    li(c, v0, 0u - 1u);
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; c.r[s3].d[0] = 0ull + 0ull;
        if (!t) {
            c.r[s2].sd[0] = sx(0x00470000u);
            li(c, s2, reg(c, s2) - 4480u);
            c.budget -= 2;
            { bool again;
            do {
                li(c, a0, ld32((reg(c, s1) + 12u)));
                c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2))));
                li(c, v0, ld32((reg(c, s1) + 176u)));
                li(c, t9, ld32((reg(c, a0) + 276u)));
                li(c, v1, reg(c, v1) << 2);
                li(c, v0, reg(c, v0) + reg(c, v1));
                li(c, a1, ld32((reg(c, v0))));
                li(c, t9, ld32((reg(c, t9) + 32u)));
                c.budget -= 10;
                c.r[a2].d[0] = c.r[s3].d[0] & 65535ull; VCALL(0x0026DF5Cu);
                li(c, s2, reg(c, s2) + 2u);
                li(c, v0, 0u - 1u);
                c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2))));
                c.budget -= 5;
                again = c.r[v1].d[0] != c.r[v0].d[0]; li(c, s3, reg(c, s3) + 1u);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026DF34u | kUnwind; return true; } }
            } while (again); }
            c.budget -= 2;
            li(c, a0, ld32((reg(c, s1) + 12u)));
        } else {
            li(c, a0, ld32((reg(c, s1) + 12u)));
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    li(c, a1, ld32((reg(c, gp) - 28984u))); CALL(0x001D8D30u, 0x0026DF98u);
    li(c, a1, ld32((reg(c, gp) - 28980u)));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s1) + 12u))); CALL(0x001D8D30u, 0x0026DFA4u);
    li(c, a0, ld32((reg(c, s1) + 12u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 5;
    li(c, a1, 0u + 128u); VCALL(0x0026DFB8u);
    c.r[s6].sd[0] = sx(0x00470000u);
    c.r[s7].sd[0] = sx(0x00470000u);
    c.r[s3].sd[0] = sx(0x00470000u);
    c.r[s5].d[0] = 0ull + 0ull;
    c.r[s4].d[0] = c.r[s1].d[0] + 0ull;
    li(c, s6, reg(c, s6) - 4576u);
    li(c, s7, reg(c, s7) - 4608u);
    li(c, s3, reg(c, s3) - 4544u);
    li(c, s8, sp0 + 164u);
    c.budget -= 9;
L_0026DFDC:;
    c.budget -= 2;
    li(c, a0, 0u + 64u); CALL(0x00100590u, 0x0026DFE4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00152DE0u, 0x0026DFF4u);
            c.budget -= 1;
        }
    }
    st32((reg(c, s4) + 68u), reg(c, s2));
    c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s6))));
    li(c, v1, ld32((reg(c, s0) + 20u)));
    li(c, v0, ld32((reg(c, s0) + 24u)));
    li(c, a0, ld32((reg(c, s4) + 68u)));
    li(c, a1, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, ld32((reg(c, v1))));
    c.budget -= 10;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x00152900u, 0x0026E020u);
    c.budget -= 2;
    li(c, a0, 0u + 960u); CALL(0x00100590u, 0x0026E028u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 1u); CALL(0x001500E0u, 0x0026E03Cu);
            c.budget -= 1;
        }
    }
    st32((reg(c, s4) + 16u), reg(c, s2));
    li(c, a0, ld32((reg(c, s4) + 16u)));
    li(c, a2, 0u + 1u);
    c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s7))));
    li(c, v1, ld32((reg(c, s0) + 20u)));
    li(c, v0, ld32((reg(c, s0) + 24u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, a1, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, ld32((reg(c, v1))));
    li(c, t9, ld32((reg(c, t9) + 116u)));
    c.budget -= 13;
    li(c, a1, reg(c, v0) + reg(c, v1)); VCALL(0x0026E074u);
    li(c, a1, ld32((reg(c, gp) - 28984u)));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s4) + 16u))); CALL(0x001D8D30u, 0x0026E080u);
    li(c, a1, ld32((reg(c, gp) - 28980u)));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s4) + 16u))); CALL(0x001D8D30u, 0x0026E08Cu);
    li(c, s2, ld32((reg(c, s4) + 16u)));
    c.r[v0].sd[0] = sx(0x477F0000u);
    li(c, a1, ld32((reg(c, s4) + 68u)));
    c.r[v0].d[0] = c.r[v0].d[0] | 65280ull;
    c.f[12] = reg(c, v0);
    c.r[a2].d[0] = 0ull + 0ull;
    c.budget -= 8;
    li(c, a0, reg(c, s2) + 704u); CALL(0x001523F0u, 0x0026E0ACu);
    c.r[v1].sd[0] = sx(0x3F800000u);
    li(c, v0, sp0 + 172u);
    st32((reg(c, v0)), reg(c, v1));
    li(c, v0, sp0 + 168u);
    st32((sp0 + 160u), 0u);
    st32((reg(c, s8)), 0u);
    st32((reg(c, v0)), 0u);
    ld128((sp0 + 160u) & ~15u, c.r[v0]);
    st128((reg(c, s2) + 848u) & ~15u, c.r[v0]);
    li(c, a0, ld32((reg(c, s4) + 16u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 14;
    li(c, a1, 0u + 128u); VCALL(0x0026E0E4u);
    li(c, v0, ld32((reg(c, s4) + 16u)));
    li(c, v1, 0u + 1u);
    li(c, v0, ld32((reg(c, v0) + 256u)));
    st32((reg(c, v0) + 4u), reg(c, v1));
    li(c, a0, ld32((reg(c, s4) + 16u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 52u)));
    c.budget -= 9;
    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x0026E108u);
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s3))));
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
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s3, reg(c, s3) + 2u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026DFDCu | kUnwind; return true; } goto L_0026DFDC; } }
    li(c, a0, ld32((reg(c, s1) + 48u)));
    li(c, v0, ld32((reg(c, s1) + 176u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, a1, ld32((reg(c, v0) + 48u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x0026E150u);
    li(c, a0, ld32((reg(c, s1) + 52u)));
    li(c, v0, ld32((reg(c, s1) + 176u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, a1, ld32((reg(c, v0) + 48u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x0026E16Cu);
    li(c, a0, ld32((reg(c, s1) + 56u)));
    li(c, v0, ld32((reg(c, s1) + 176u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, a1, ld32((reg(c, v0) + 48u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x0026E188u);
    li(c, a0, ld32((reg(c, s1) + 16u)));
    li(c, v0, ld32((reg(c, s1) + 176u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, a1, ld32((reg(c, v0) + 32u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x0026E1A4u);
    li(c, a0, ld32((reg(c, s1) + 20u)));
    li(c, v0, ld32((reg(c, s1) + 176u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, a1, ld32((reg(c, v0) + 32u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x0026E1C0u);
    li(c, a0, ld32((reg(c, s1) + 24u)));
    li(c, v0, ld32((reg(c, s1) + 176u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, a1, ld32((reg(c, v0) + 32u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x0026E1DCu);
    li(c, a0, ld32((reg(c, s1) + 28u)));
    li(c, v0, ld32((reg(c, s1) + 176u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, a1, ld32((reg(c, v0) + 32u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x0026E1F8u);
    li(c, a0, ld32((reg(c, s1) + 32u)));
    li(c, v0, ld32((reg(c, s1) + 176u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, a1, ld32((reg(c, v0) + 32u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x0026E214u);
    li(c, a0, ld32((reg(c, s1) + 36u)));
    li(c, v0, ld32((reg(c, s1) + 176u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, a1, ld32((reg(c, v0) + 32u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x0026E230u);
    li(c, a0, ld32((reg(c, s1) + 40u)));
    li(c, v0, ld32((reg(c, s1) + 176u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, a1, ld32((reg(c, v0) + 36u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x0026E24Cu);
    li(c, a0, ld32((reg(c, s1) + 44u)));
    li(c, v0, ld32((reg(c, s1) + 176u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, a1, ld32((reg(c, v0) + 40u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x0026E268u);
    li(c, a0, ld32((reg(c, s1) + 60u)));
    li(c, v0, ld32((reg(c, s1) + 176u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, a1, ld32((reg(c, v0) + 44u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x0026E284u);
    li(c, a0, ld32((reg(c, s1) + 64u)));
    li(c, v0, ld32((reg(c, s1) + 176u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, a1, ld32((reg(c, v0) + 44u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x0026E2A0u);
    st8((reg(c, s1) + 260u), static_cast<std::uint8_t>(0u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((reg(c, s1) + 264u), 0u);
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 6;
    st32((reg(c, s1) + 204u), reg(c, v0)); CALL(0x0026CAB0u, 0x0026E2B8u);
    li(c, v1, ld32((reg(c, s1) + 4u)));
    li(c, v0, 0u + 128u);
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    ld128((reg(c, v1) + 336u) & ~15u, c.r[v1]);
    st128((reg(c, s1) + 208u) & ~15u, c.r[v1]);
    st128((reg(c, s1) + 224u) & ~15u, c.r[v1]);
    c.budget -= 8;
    st16((reg(c, s1) + 360u), static_cast<std::uint16_t>(reg(c, v0))); CALL(0x0026D8C0u, 0x0026E2D8u);
    c.f[12] = ld32((reg(c, gp) - 30960u));
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0026E3B0; } }
    c.r[v0].sd[0] = sx(0xC0490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 7;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x0026E3ECu);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0026E314u | kUnwind; return true; }
    }
    li(c, t9, ld32((reg(c, s1) + 256u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s1) + 252u); VCALL(0x0026E324u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    ld128((sp0 + 128u) & ~15u, c.r[s8]);
    ld128((sp0 + 112u) & ~15u, c.r[s7]);
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 11;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 208u);  c.pc = to; return true; }
L_0026E32C:;
    c.budget -= 2;
    li(c, a0, 0u + 48u); CALL(0x00100590u, 0x0026E334u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v1].sd[0] = sx(0x004C0000u);
        li(c, v1, reg(c, v1) - 1680u);
        st32((reg(c, v0) + 44u), reg(c, v1));
        st32((reg(c, v0) + 32u), 0u);
        st16((reg(c, v0) + 40u), static_cast<std::uint16_t>(0u));
        c.budget -= 7;
        st8((reg(c, v0) + 42u), static_cast<std::uint8_t>(0u));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0026E340u | kUnwind; return true; }
    } else {
        c.budget -= 1;
    }
    st32((reg(c, s4) + 120u), reg(c, v0));
    li(c, a0, ld32((reg(c, s4) + 120u)));
    li(c, t9, ld32((reg(c, a0) + 44u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 6;
    VCALL(0x0026E358u);
    c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s3))));
    li(c, v1, ld32((reg(c, s0) + 20u)));
    li(c, v0, ld32((reg(c, s0) + 24u)));
    li(c, a0, ld32((reg(c, s4) + 120u)));
    li(c, a1, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, ld32((reg(c, v1))));
    c.budget -= 9;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x001CFC70u, 0x0026E37Cu);
    li(c, a1, ld32((reg(c, s4) + 16u)));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s4) + 120u))); CALL(0x001CF790u, 0x0026E388u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026E118u | kUnwind; return true; } goto L_0026E118; } }
L_0026E3B0:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x0026E3C4u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0026E314u | kUnwind; return true; }
    li(c, t9, ld32((reg(c, s1) + 256u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s1) + 252u); VCALL(0x0026E324u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    ld128((sp0 + 128u) & ~15u, c.r[s8]);
    ld128((sp0 + 112u) & ~15u, c.r[s7]);
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 11;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 208u);  c.pc = to; return true; }
}

// FUN_0026E6D0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1063A0, 11D2A0, 135C90, 13B120, 13B180, 13B1E0, 1588C0, 1597F0, 159920, 17BD90, 198E10, 198E70, 223580, 26EE90, 3189D0, 3229D0, 322CE0; 10 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0026E6D0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
L_0026E6D0:;
    for (;;) {
        li(c, sp, reg(c, sp) - 1088u); sp0 = reg(c, sp);
        st64((sp0 + 32u), c.r[ra].d[0]);
        st128((sp0 + 16u) & ~15u, c.r[s0]);
        st32((sp0), c.f[20]);
        c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        c.budget -= 7;
        st32((sp0 + 60u), c.f[12]); CALL(0x00135C90u, 0x0026E6ECu);
L_0026E6EC:;
        for (;;) {
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u - 1u); CALL(0x0013B180u, 0x0026E6F8u);
L_0026E6F8:;
            for (;;) {
                c.budget -= 2;
                CALL(0x00135C90u, 0x0026E700u);
L_0026E700:;
                for (;;) {
                    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
                    c.budget -= 3;
                    li(c, a1, 0u - 1u); CALL(0x0013B120u, 0x0026E70Cu);
L_0026E70C:;
                    for (;;) {
                        c.budget -= 2;
                        CALL(0x00135C90u, 0x0026E714u);
L_0026E714:;
                        for (;;) {
                            c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
                            c.budget -= 3;
                            li(c, a1, 0u - 1u); CALL(0x0013B1E0u, 0x0026E720u);
L_0026E720:;
                            for (;;) {
                                li(c, v0, ld32((reg(c, s0) + 328u)));
                                c.r[at].d[0] = c.r[v0].d[0] < static_cast<std::uint64_t>(7ll) ? 1ull : 0ull;
                                c.budget -= 4;
                                { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_0026E934; } }
                                c.r[v1].sd[0] = sx(0x00470000u);
                                li(c, v0, reg(c, v0) << 2);
                                li(c, v1, reg(c, v1) - 3904u);
                                li(c, v0, reg(c, v0) + reg(c, v1));
                                li(c, v0, ld32((reg(c, v0))));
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
    li(c, v0, ld32((reg(c, s0) + 4u)));
    li(c, a1, sp0 + 60u);
    c.budget -= 4;
    li(c, a0, reg(c, v0) + 784u); CALL(0x001588C0u, 0x0026E75Cu);
L_0026E75C:;
    li(c, v0, ld32((reg(c, s0) + 4u)));
    li(c, v1, reg(c, v0) + 784u);
    li(c, v0, ld32((reg(c, v0) + 848u)));
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0026ED88; } }
    c.f[1] = ld32((reg(c, v1) + 112u));
    c.f[0] = ld32((reg(c, v0) + 4u));
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 5;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0026ED88; } }
    c.r[v0].d[0] = 0ull + 0ull;
    c.budget -= 1;
L_0026E788:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0026E934; } }
    li(c, v0, 0u + 2u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 328u), reg(c, v0));  if (t) { goto L_0026E934; } }
L_0026E79C:;
    c.r[a3].sd[0] = sx(0x3F800000u);
    c.r[v0].sd[0] = sx(0x00470000u);
    st32((sp0 + 800u), 0u);
    c.f[12] = ld32((reg(c, v0) - 4232u));
    st32((sp0 + 804u), 0u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    st32((sp0 + 808u), 0u);
    li(c, a1, sp0 + 816u);
    st32((sp0 + 812u), reg(c, a3));
    li(c, a2, sp0 + 800u);
    ld128((reg(c, s0) + 144u) & ~15u, c.r[v1]);
    st128((sp0 + 800u) & ~15u, c.r[v1]);
    st32((sp0 + 828u), reg(c, a3));
    st32((sp0 + 816u), 0u);
    st32((sp0 + 820u), 0u);
    st32((sp0 + 824u), 0u);
    ld128((reg(c, s0) + 128u) & ~15u, c.r[v0]);
    c.budget -= 19;
    st128((sp0 + 816u) & ~15u, c.r[v0]); CALL(0x0026EE90u, 0x0026E7E8u);
L_0026E7E8:;
    li(c, v0, 0u + 3u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 328u), reg(c, v0));  if (t) { goto L_0026E934; } }
L_0026E7F4:;
    c.f[12] = ld32((sp0 + 60u));
    c.budget -= 3;
    li(c, a0, reg(c, s0) + 160u); CALL(0x00223580u, 0x0026E800u);
L_0026E800:;
    c.f[12] = ld32((sp0 + 60u));
    c.budget -= 3;
    li(c, a0, reg(c, s0) + 240u); CALL(0x00223580u, 0x0026E80Cu);
L_0026E80C:;
    li(c, v1, ld32((reg(c, s0) + 4u)));
    ld128((reg(c, s0) + 176u) & ~15u, c.r[v0]);
    li(c, a0, reg(c, v1) + 784u);
    st128((reg(c, v1) + 800u) & ~15u, c.r[v0]);
    ld128((reg(c, s0) + 256u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 816u) & ~15u, c.r[v0]);
    c.budget -= 8;
    st32((reg(c, v1) + 832u), 0u); CALL(0x001597F0u, 0x0026E82Cu);
L_0026E82C:;
    c.r[v0].d[0] = ld8((reg(c, s0) + 160u));
    c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0026E934; } }
    c.r[v0].d[0] = ld8((reg(c, s0) + 240u));
    c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0026E934; } }
    li(c, v0, 0u + 4u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 328u), reg(c, v0));  if (t) { goto L_0026E934; } }
L_0026E860:;
    li(c, v1, ld32((reg(c, s0) + 4u)));
    ld128((reg(c, s0) + 128u) & ~15u, c.r[v0]);
    li(c, a0, reg(c, v1) + 784u);
    st128((reg(c, v1) + 800u) & ~15u, c.r[v0]);
    ld128((reg(c, s0) + 144u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 816u) & ~15u, c.r[v0]);
    c.budget -= 8;
    st32((reg(c, v1) + 832u), 0u); CALL(0x001597F0u, 0x0026E880u);
L_0026E880:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, v0, ld32((reg(c, s0) + 328u)));  if (t) { goto L_0026E938; } }
L_0026E888:;
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[t1].sd[0] = sx(0x3F800000u);
    li(c, t2, ld32((reg(c, s0) + 4u)));
    c.f[12] = ld32((reg(c, v0) - 4224u));
    st32((sp0 + 752u), 0u);
    c.r[t0].sd[0] = sx(0x422C0000u);
    st32((sp0 + 756u), 0u);
    c.r[a3].sd[0] = sx(0x41A00000u);
    st32((sp0 + 760u), 0u);
    c.r[v1].sd[0] = sx(0x42B40000u);
    st32((sp0 + 764u), reg(c, t1));
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    li(c, a1, sp0 + 784u);
    li(c, a2, sp0 + 768u);
    ld128((reg(c, t2) + 816u) & ~15u, c.r[v0]);
    st128((sp0 + 752u) & ~15u, c.r[v0]);
    c.f[0] = ld32((sp0 + 760u));
    st32((sp0 + 772u), reg(c, t0));
    st32((sp0 + 788u), reg(c, a3));
    st32((sp0 + 792u), reg(c, v1));
    st32((sp0 + 780u), reg(c, t1));
    st32((sp0 + 796u), reg(c, t1));
    st32((sp0 + 768u), 0u);
    st32((sp0 + 776u), c.f[0]);
    c.budget -= 26;
    st32((sp0 + 784u), 0u); CALL(0x0026EE90u, 0x0026E8F0u);
L_0026E8F0:;
    li(c, v0, 0u + 6u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 328u), reg(c, v0));  if (t) { goto L_0026E934; } }
L_0026E8FC:;
    c.f[12] = ld32((sp0 + 60u));
    c.budget -= 3;
    li(c, a0, reg(c, s0) + 160u); CALL(0x00223580u, 0x0026E908u);
L_0026E908:;
    c.f[12] = ld32((sp0 + 60u));
    c.budget -= 3;
    li(c, a0, reg(c, s0) + 240u); CALL(0x00223580u, 0x0026E914u);
L_0026E914:;
    li(c, v1, ld32((reg(c, s0) + 4u)));
    ld128((reg(c, s0) + 176u) & ~15u, c.r[v0]);
    li(c, a0, reg(c, v1) + 784u);
    st128((reg(c, v1) + 800u) & ~15u, c.r[v0]);
    ld128((reg(c, s0) + 256u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 816u) & ~15u, c.r[v0]);
    c.budget -= 8;
    st32((reg(c, v1) + 832u), 0u); CALL(0x001597F0u, 0x0026E934u);
L_0026E934:;
    li(c, v0, ld32((reg(c, s0) + 328u)));
    c.budget -= 1;
L_0026E938:;
    c.budget -= 2;
    { const bool t = c.r[v0].sd[0] <= 0;  if (t) { goto L_0026E9B0; } }
    li(c, t9, ld32((reg(c, s0) + 96u)));
    c.r[v0].sd[0] = sx(0x3A030000u);
    c.f[0] = ld32((sp0 + 60u));
    c.r[v0].d[0] = c.r[v0].d[0] | 4719ull;
    c.f[1] = reg(c, v0);
    li(c, a0, reg(c, s0) + 92u);
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 9;
    c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); VCALL(0x0026E964u);
L_0026E964:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0026ED90; } }
    c.r[v0].sd[0] = sx(0xC0490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0026EDB8; } }
L_0026E9A0:;
    li(c, t9, ld32((reg(c, s0) + 96u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 92u); VCALL(0x0026E9B0u);
L_0026E9B0:;
    c.budget -= 2;
    li(c, a0, sp0 + 1024u); CALL(0x00322CE0u, 0x0026E9B8u);
L_0026E9B8:;
    li(c, t9, ld32((reg(c, s0) + 96u)));
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 92u); VCALL(0x0026E9C8u);
L_0026E9C8:;
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 512u);
    st32((sp0 + 740u), c.f[0]);
    st32((sp0 + 748u), reg(c, v0));
    st32((sp0 + 736u), 0u);
    c.budget -= 7;
    st32((sp0 + 744u), 0u); CALL(0x0017BD90u, 0x0026E9E4u);
L_0026E9E4:;
    c.budget -= 2;
    li(c, a0, sp0 + 512u); CALL(0x00198E70u, 0x0026E9ECu);
L_0026E9EC:;
    li(c, a0, sp0 + 512u);
    c.budget -= 3;
    li(c, a1, sp0 + 736u); CALL(0x003229D0u, 0x0026E9F8u);
L_0026E9F8:;
    li(c, a0, sp0 + 448u);
    li(c, a1, sp0 + 512u);
    c.budget -= 4;
    li(c, a2, sp0 + 1024u); CALL(0x00198E10u, 0x0026EA08u);
L_0026EA08:;
    li(c, a0, sp0 + 1024u);
    c.budget -= 3;
    li(c, a1, sp0 + 448u); CALL(0x00159920u, 0x0026EA14u);
L_0026EA14:;
    li(c, v1, ld32((reg(c, s0) + 4u)));
    ld128((sp0 + 1024u) & ~15u, c.r[v0]);
    ld128((reg(c, v1) + 800u) & ~15u, c.r[v1]);
    st128((sp0 + 1072u) & ~15u, c.r[v1]);
    li(c, v1, ld32((reg(c, s0) + 28u)));
    st128((reg(c, v1) + 288u) & ~15u, c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    ld128((sp0 + 1040u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 304u) & ~15u, c.r[v0]);
    ld128((sp0 + 1056u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 320u) & ~15u, c.r[v0]);
    ld128((sp0 + 1072u) & ~15u, c.r[v0]);
    c.budget -= 14;
    st128((reg(c, v1) + 336u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x0026EA4Cu);
L_0026EA4C:;
    c.budget -= 2;
    li(c, a0, sp0 + 960u); CALL(0x00322CE0u, 0x0026EA54u);
L_0026EA54:;
    li(c, t9, ld32((reg(c, s0) + 96u)));
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 92u); VCALL(0x0026EA64u);
L_0026EA64:;
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 384u);
    st32((sp0 + 708u), c.f[0]);
    st32((sp0 + 716u), reg(c, v0));
    st32((sp0 + 704u), 0u);
    c.budget -= 7;
    st32((sp0 + 712u), 0u); CALL(0x0017BD90u, 0x0026EA80u);
L_0026EA80:;
    c.budget -= 2;
    li(c, a0, sp0 + 384u); CALL(0x00198E70u, 0x0026EA88u);
L_0026EA88:;
    li(c, a0, sp0 + 384u);
    c.budget -= 3;
    li(c, a1, sp0 + 704u); CALL(0x003229D0u, 0x0026EA94u);
L_0026EA94:;
    li(c, a0, sp0 + 320u);
    li(c, a1, sp0 + 384u);
    c.budget -= 4;
    li(c, a2, sp0 + 960u); CALL(0x00198E10u, 0x0026EAA4u);
L_0026EAA4:;
    li(c, a0, sp0 + 960u);
    c.budget -= 3;
    li(c, a1, sp0 + 320u); CALL(0x00159920u, 0x0026EAB0u);
L_0026EAB0:;
    li(c, v1, ld32((reg(c, s0) + 24u)));
    ld128((sp0 + 960u) & ~15u, c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    st128((reg(c, v1) + 288u) & ~15u, c.r[v0]);
    ld128((sp0 + 976u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 304u) & ~15u, c.r[v0]);
    ld128((sp0 + 992u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 320u) & ~15u, c.r[v0]);
    ld128((sp0 + 1008u) & ~15u, c.r[v0]);
    c.budget -= 11;
    st128((reg(c, v1) + 336u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x0026EADCu);
L_0026EADC:;
    li(c, v1, ld32((reg(c, s0) + 12u)));
    ld128((sp0 + 960u) & ~15u, c.r[v0]);
    li(c, a0, reg(c, v1) + 64u);
    st128((reg(c, v1) + 64u) & ~15u, c.r[v0]);
    ld128((sp0 + 976u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 80u) & ~15u, c.r[v0]);
    ld128((sp0 + 992u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 96u) & ~15u, c.r[v0]);
    ld128((sp0 + 1008u) & ~15u, c.r[v0]);
    c.budget -= 11;
    st128((reg(c, v1) + 112u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x0026EB08u);
L_0026EB08:;
    li(c, t9, ld32((reg(c, s0) + 104u)));
    c.r[v0].sd[0] = sx(0x3A830000u);
    c.f[0] = ld32((sp0 + 60u));
    c.r[v0].d[0] = c.r[v0].d[0] | 4719ull;
    c.f[1] = reg(c, v0);
    li(c, a0, reg(c, s0) + 100u);
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 9;
    c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); VCALL(0x0026EB2Cu);
L_0026EB2C:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[12] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0026EDE0; } }
    c.r[v0].sd[0] = sx(0xC0490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0026EE08; } }
L_0026EB68:;
    li(c, t9, ld32((reg(c, s0) + 104u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 100u); VCALL(0x0026EB78u);
L_0026EB78:;
    c.budget -= 2;
    li(c, a0, sp0 + 896u); CALL(0x00322CE0u, 0x0026EB80u);
L_0026EB80:;
    li(c, t9, ld32((reg(c, s0) + 104u)));
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 100u); VCALL(0x0026EB90u);
L_0026EB90:;
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 256u);
    st32((sp0 + 692u), c.f[0]);
    st32((sp0 + 700u), reg(c, v0));
    st32((sp0 + 688u), 0u);
    c.budget -= 7;
    st32((sp0 + 696u), 0u); CALL(0x0017BD90u, 0x0026EBACu);
L_0026EBAC:;
    c.budget -= 2;
    li(c, a0, sp0 + 256u); CALL(0x00198E70u, 0x0026EBB4u);
L_0026EBB4:;
    li(c, a0, sp0 + 256u);
    c.budget -= 3;
    li(c, a1, sp0 + 688u); CALL(0x003229D0u, 0x0026EBC0u);
L_0026EBC0:;
    li(c, a0, sp0 + 192u);
    li(c, a1, sp0 + 256u);
    c.budget -= 4;
    li(c, a2, sp0 + 896u); CALL(0x00198E10u, 0x0026EBD0u);
L_0026EBD0:;
    li(c, a0, sp0 + 896u);
    c.budget -= 3;
    li(c, a1, sp0 + 192u); CALL(0x00159920u, 0x0026EBDCu);
L_0026EBDC:;
    c.r[v0].sd[0] = sx(0xC0200000u);
    st32((sp0 + 672u), 0u);
    st32((sp0 + 680u), reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 676u), 0u);
    st32((sp0 + 684u), reg(c, v0));
    ld128((sp0 + 672u) & ~15u, c.r[v1]);
    ld128((sp0 + 896u) & ~15u, c.r[v0]);
    st128((sp0 + 944u) & ~15u, c.r[v1]);
    li(c, v1, ld32((reg(c, s0) + 32u)));
    st128((reg(c, v1) + 288u) & ~15u, c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    ld128((sp0 + 912u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 304u) & ~15u, c.r[v0]);
    ld128((sp0 + 928u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 320u) & ~15u, c.r[v0]);
    ld128((sp0 + 944u) & ~15u, c.r[v0]);
    c.budget -= 19;
    st128((reg(c, v1) + 336u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x0026EC28u);
L_0026EC28:;
    li(c, t9, ld32((reg(c, s0) + 112u)));
    c.r[v0].sd[0] = sx(0x3B830000u);
    c.f[0] = ld32((sp0 + 60u));
    c.r[v0].d[0] = c.r[v0].d[0] | 4719ull;
    c.f[1] = reg(c, v0);
    li(c, a0, reg(c, s0) + 108u);
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 9;
    c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); VCALL(0x0026EC4Cu);
L_0026EC4C:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[12] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_0026EE30; } }
    c.r[v0].sd[0] = sx(0xC0490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0026EE58; } }
L_0026EC88:;
    li(c, t9, ld32((reg(c, s0) + 112u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 108u); VCALL(0x0026EC98u);
L_0026EC98:;
    c.budget -= 2;
    li(c, a0, sp0 + 832u); CALL(0x00322CE0u, 0x0026ECA0u);
L_0026ECA0:;
    c.budget -= 2;
    li(c, a0, sp0 + 576u); CALL(0x00322CE0u, 0x0026ECA8u);
L_0026ECA8:;
    c.budget -= 2;
    li(c, a0, sp0 + 576u); CALL(0x00322CE0u, 0x0026ECB0u);
L_0026ECB0:;
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 832u);
    c.r[v1].sd[0] = sx(0x3F990000u);
    st32((sp0 + 596u), reg(c, v0));
    c.r[v0].d[0] = c.r[v1].d[0] | 39322ull;
    c.r[a1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 576u), reg(c, v0));
    li(c, a2, sp0 + 576u);
    c.budget -= 10;
    st32((sp0 + 616u), reg(c, v0)); CALL(0x001063A0u, 0x0026ECD8u);
L_0026ECD8:;
    li(c, t9, ld32((reg(c, s0) + 112u)));
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 108u); VCALL(0x0026ECE8u);
L_0026ECE8:;
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 128u);
    st32((sp0 + 660u), c.f[0]);
    st32((sp0 + 668u), reg(c, v0));
    st32((sp0 + 656u), 0u);
    c.budget -= 7;
    st32((sp0 + 664u), 0u); CALL(0x0017BD90u, 0x0026ED04u);
L_0026ED04:;
    c.budget -= 2;
    li(c, a0, sp0 + 128u); CALL(0x00198E70u, 0x0026ED0Cu);
L_0026ED0C:;
    li(c, a0, sp0 + 128u);
    c.budget -= 3;
    li(c, a1, sp0 + 656u); CALL(0x003229D0u, 0x0026ED18u);
L_0026ED18:;
    li(c, a0, sp0 + 64u);
    li(c, a1, sp0 + 128u);
    c.budget -= 4;
    li(c, a2, sp0 + 832u); CALL(0x00198E10u, 0x0026ED28u);
L_0026ED28:;
    li(c, a0, sp0 + 832u);
    c.budget -= 3;
    li(c, a1, sp0 + 64u); CALL(0x00159920u, 0x0026ED34u);
L_0026ED34:;
    c.r[v0].sd[0] = sx(0xC0400000u);
    st32((sp0 + 640u), 0u);
    st32((sp0 + 644u), reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 648u), 0u);
    st32((sp0 + 652u), reg(c, v0));
    ld128((sp0 + 640u) & ~15u, c.r[v1]);
    ld128((sp0 + 832u) & ~15u, c.r[v0]);
    st128((sp0 + 880u) & ~15u, c.r[v1]);
    li(c, v1, ld32((reg(c, s0) + 36u)));
    st128((reg(c, v1) + 288u) & ~15u, c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    ld128((sp0 + 848u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 304u) & ~15u, c.r[v0]);
    ld128((sp0 + 864u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 320u) & ~15u, c.r[v0]);
    ld128((sp0 + 880u) & ~15u, c.r[v0]);
    c.budget -= 19;
    st128((reg(c, v1) + 336u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x0026ED80u);
L_0026ED80:;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1088u);  c.pc = to; return true; }
L_0026ED88:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026E788u | kUnwind; return true; } goto L_0026E788; } }
L_0026ED90:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x0026EDA4u);
L_0026EDA4:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026E9A0u | kUnwind; return true; } goto L_0026E9A0; } }
L_0026EDB8:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x0026EDCCu);
L_0026EDCC:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026E9A0u | kUnwind; return true; } goto L_0026E9A0; } }
L_0026EDE0:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x0026EDF4u);
L_0026EDF4:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026EB68u | kUnwind; return true; } goto L_0026EB68; } }
L_0026EE08:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x0026EE1Cu);
L_0026EE1C:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026EB68u | kUnwind; return true; } goto L_0026EB68; } }
L_0026EE30:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x0026EE44u);
L_0026EE44:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026EC88u | kUnwind; return true; } goto L_0026EC88; } }
L_0026EE58:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x0026EE6Cu);
L_0026EE6C:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026EC88u | kUnwind; return true; } goto L_0026EC88; } }
}

// FUN_0026EE90: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 2581D0, 258220, 258230, 26CA70. Evidencia: traduccion. Confianza: baja.
bool vec_func_0026EE90(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st64((sp0 + 48u), c.r[ra].d[0]);
    c.f[13] = ld32((reg(c, a1) + 4u));
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.f[14] = ld32((reg(c, a1) + 8u));
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0), c.f[20]);
    st32((sp0 + 92u), reg(c, v0));
    li(c, v0, ld32((reg(c, a0) + 4u)));
    c.f[20] = c.f[12];
    st32((sp0 + 80u), 0u);
    c.f[12] = ld32((reg(c, a1)));
    st32((sp0 + 84u), 0u);
    c.r[s0].d[0] = c.r[a2].d[0] + 0ull;
    st32((sp0 + 88u), 0u);
    ld128((reg(c, v0) + 800u) & ~15u, c.r[v1]);
    st128((sp0 + 80u) & ~15u, c.r[v1]);
    ld128((reg(c, v0) + 816u) & ~15u, c.r[v0]);
    c.f[0] = ld32((sp0 + 80u));
    c.f[1] = ld32((sp0 + 84u));
    c.f[2] = ld32((sp0 + 88u));
    st32((reg(c, a0) + 176u), c.f[0]);
    st128((sp0 + 64u) & ~15u, c.r[v0]);
    st32((reg(c, a0) + 180u), c.f[1]);
    st32((reg(c, a0) + 184u), c.f[2]);
    c.budget -= 29;
    li(c, a0, reg(c, s1) + 160u); CALL(0x0026CA70u, 0x0026EF04u);
    c.f[12] = 0u;
    c.budget -= 3;
    li(c, a0, reg(c, s1) + 160u); CALL(0x00258230u, 0x0026EF10u);
    li(c, a0, reg(c, s1) + 160u);
    c.budget -= 3;
    c.f[12] = c.f[20]; CALL(0x00258220u, 0x0026EF1Cu);
    li(c, a0, reg(c, s1) + 160u);
    c.budget -= 3;
    li(c, a1, 0u + 1u); CALL(0x002581D0u, 0x0026EF28u);
    c.f[0] = ld32((sp0 + 64u));
    li(c, v0, 0u + 3u);
    c.f[1] = ld32((sp0 + 68u));
    st16((reg(c, s1) + 162u), static_cast<std::uint16_t>(reg(c, v0)));
    c.f[2] = ld32((sp0 + 72u));
    li(c, a0, reg(c, s1) + 240u);
    c.f[12] = ld32((reg(c, s0)));
    c.f[13] = ld32((reg(c, s0) + 4u));
    c.f[14] = ld32((reg(c, s0) + 8u));
    st32((reg(c, s1) + 256u), c.f[0]);
    st32((reg(c, s1) + 260u), c.f[1]);
    c.budget -= 13;
    st32((reg(c, s1) + 264u), c.f[2]); CALL(0x0026CA70u, 0x0026EF5Cu);
    c.f[12] = 0u;
    c.budget -= 3;
    li(c, a0, reg(c, s1) + 240u); CALL(0x00258230u, 0x0026EF68u);
    c.f[12] = c.f[20];
    c.budget -= 3;
    li(c, a0, reg(c, s1) + 240u); CALL(0x00258220u, 0x0026EF74u);
    li(c, a0, reg(c, s1) + 240u);
    c.budget -= 3;
    li(c, a1, 0u + 1u); CALL(0x002581D0u, 0x0026EF80u);
    li(c, v1, 0u + 3u);
    st16((reg(c, s1) + 242u), static_cast<std::uint16_t>(reg(c, v1)));
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 8;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
}

// FUN_0026EFA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 1063A0, 11D2A0, 13EF40, 14CFD0, 14D5C0, 14D7B0, 14D940, 1500E0, 151450, 153FE0, 154110, 154CD0, 154D40, 1588C0, 158B80, 158BA0, 159920, 15A900, 15F010, 17BD90, 198E10, 198E70, 3189D0, 319160, 31A180, 31A290, 31C550, 321C40, 321E50, 3229D0, 322CE0, 327F40, 329C10; 11 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0026EFA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 1040u); sp0 = reg(c, sp);
    st64((sp0 + 144u), c.r[ra].d[0]);
    st128((sp0 + 128u) & ~15u, c.r[s8]);
    st128((sp0 + 112u) & ~15u, c.r[s7]);
    st128((sp0 + 96u) & ~15u, c.r[s6]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    st32((reg(c, a0)), reg(c, a1));
    li(c, v0, ld32((reg(c, a0))));
    li(c, v0, ld32((reg(c, v0) + 20u)));
    st32((reg(c, a0) + 4u), reg(c, v0));
    li(c, v0, ld32((reg(c, a0))));
    li(c, v0, ld32((reg(c, v0) + 24u)));
    st32((reg(c, a0) + 8u), reg(c, v0));
    li(c, v0, ld32((reg(c, a0))));
    li(c, v0, ld32((reg(c, v0) + 36u)));
    st32((reg(c, a0) + 12u), reg(c, v0));
    st16((reg(c, a0) + 320u), static_cast<std::uint16_t>(reg(c, a2)));
    st32((reg(c, a0) + 324u), reg(c, a3));
    li(c, v0, ld32((reg(c, a0))));
    li(c, v0, ld32((reg(c, v0) + 8u)));
    st32((reg(c, a0) + 40u), reg(c, v0));
    c.budget -= 29;
    li(c, a0, 0u + 496u); CALL(0x00100590u, 0x0026F014u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            li(c, a1, 0u + 500u);
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
            c.budget -= 5;
            c.r[a3].d[0] = c.r[a1].d[0] + 0ull; CALL(0x0031A290u, 0x0026F6B8u);
            li(c, s0, reg(c, s1) + 240u);
            li(c, a1, 0u + 16u);
            li(c, a0, reg(c, s0) + 4u);
            c.r[a2].d[0] = 0ull + 0ull;
            c.budget -= 6;
            st32((reg(c, s1) + 240u), reg(c, a0)); CALL(0x00321E50u, 0x0026F6D0u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + 32u); CALL(0x0031C550u, 0x0026F6D8u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            st32((reg(c, s0) + 240u), reg(c, s0));
            li(c, v0, reg(c, v0) - 27056u);
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            st32((reg(c, s1) + 144u), reg(c, v0));
            c.budget -= 7;
            li(c, a1, reg(c, s1) + 272u); CALL(0x0031A180u, 0x0026F6F4u);
            c.budget -= 2;
            st32((reg(c, s4) + 16u), reg(c, s1));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0026F020u | kUnwind; return true; }
        } else {
            st32((reg(c, s4) + 16u), reg(c, s1));
            c.budget -= 1;
        }
    }
    li(c, v0, ld32((reg(c, s4) + 4u)));
    li(c, a0, ld32((reg(c, v0) + 560u)));
    li(c, a2, ld32((reg(c, a0) + 16u)));
    c.budget -= 5;
    li(c, a1, ld32((reg(c, s4) + 16u))); CALL(0x00321C40u, 0x0026F034u);
    li(c, v0, ld32((reg(c, s4))));
    li(c, s7, ld32((reg(c, v0))));
    c.budget -= 4;
    li(c, a0, sp0 + 992u); CALL(0x00154D40u, 0x0026F044u);
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, s5, sp0 + 1012u);
    li(c, s6, sp0 + 1016u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, v0, sp0 + 1008u);
    st32((sp0 + 1020u), 0u);
    st16((sp0 + 1024u), static_cast<std::uint16_t>(0u));
    li(c, a0, sp0 + 992u);
    st32((reg(c, v0)), reg(c, v1));
    st32((reg(c, s5)), 0u);
    st32((reg(c, s6)), 0u);
    st16((sp0 + 1026u), static_cast<std::uint16_t>(0u));
    li(c, v0, ld32((reg(c, s7) + 20u)));
    li(c, v1, ld32((reg(c, s7) + 24u)));
    li(c, v0, ld32((reg(c, v0))));
    c.budget -= 17;
    li(c, a1, reg(c, v1) + reg(c, v0)); CALL(0x00153FE0u, 0x0026F088u);
    c.budget -= 2;
    li(c, a0, 0u + 48u); CALL(0x00100590u, 0x0026F090u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.r[v1].sd[0] = sx(0x3F7D0000u);
            st32((sp0 + 620u), reg(c, v0));
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.r[v0].d[0] = c.r[v1].d[0] | 28836ull;
            li(c, a1, sp0 + 608u);
            st32((sp0 + 608u), reg(c, v0));
            st32((sp0 + 612u), reg(c, v0));
            c.budget -= 10;
            st32((sp0 + 616u), reg(c, v0)); CALL(0x00329C10u, 0x0026F724u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 10288u);
            c.budget -= 4;
            st32((reg(c, s0) + 32u), reg(c, v0));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0026F098u | kUnwind; return true; }
        }
    }
    li(c, a0, 0u + 16u);
    c.budget -= 3;
    st32((reg(c, s4) + 120u), reg(c, s0)); CALL(0x00100590u, 0x0026F0A4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0014D940u, 0x0026F0B4u);
        }
    }
    st32((reg(c, s4) + 44u), reg(c, s0));
    li(c, a1, 0u + 256u);
    li(c, a0, ld32((reg(c, s4) + 44u)));
    c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
    c.r[a3].d[0] = 0ull + 0ull;
    c.budget -= 7;
    li(c, t0, 0u + 1u); CALL(0x0014D7B0u, 0x0026F0D0u);
    c.r[s3].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[s0].d[0] = c.r[s4].d[0] + 0ull;
    c.budget -= 3;
    { bool again;
    do {
        li(c, v1, ld32((reg(c, s5))));
        li(c, a0, 0u + 64u);
        li(c, v0, ld32((reg(c, s6))));
        li(c, v1, reg(c, v1) + reg(c, s1));
        li(c, v1, ld32((reg(c, v1))));
        c.budget -= 7;
        li(c, s8, reg(c, v0) + reg(c, v1)); CALL(0x00100590u, 0x0026F0F8u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
            if (t) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0014D5C0u, 0x0026F73Cu);
                c.budget -= 2;
                { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026F100u | kUnwind; return true; } goto L_0026F100; } }
            }
        }
L_0026F100:;
        st32((reg(c, s0) + 48u), reg(c, s2));
        c.r[v0].d[0] = ld16((reg(c, s8) + 36u));
        c.r[at].d[0] = c.r[v0].sd[0] < 257ll ? 1ull : 0ull;
        c.budget -= 5;
        if (c.r[at].d[0] == 0ull) {
            li(c, v1, ld32((reg(c, s5))));
            c.r[t0].d[0] = 0ull + 0ull;
            li(c, v0, ld32((reg(c, s6))));
            li(c, a0, ld32((reg(c, s0) + 48u)));
            li(c, a2, ld32((reg(c, s4) + 40u)));
            li(c, v1, reg(c, v1) + reg(c, s1));
            li(c, v1, ld32((reg(c, v1))));
            li(c, a1, reg(c, v0) + reg(c, v1));
            c.budget -= 10;
            c.r[a3].d[0] = c.r[a1].d[0] + 0ull; CALL(0x0014CFD0u, 0x0026F13Cu);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { goto L_0026F170; } }
        }
        li(c, v1, ld32((reg(c, s5))));
        li(c, v0, ld32((reg(c, s6))));
        c.r[a3].d[0] = c.r[s3].d[0] + 0ull;
        li(c, a0, ld32((reg(c, s0) + 48u)));
        c.r[t0].d[0] = 0ull + 0ull;
        li(c, a2, ld32((reg(c, s4) + 44u)));
        li(c, v1, reg(c, v1) + reg(c, s1));
        li(c, v1, ld32((reg(c, v1))));
        c.budget -= 10;
        li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x0014CFD0u, 0x0026F170u);
L_0026F170:;
        li(c, s3, reg(c, s3) + 1u);
        c.r[v0].d[0] = c.r[s3].sd[0] < 11ll ? 1ull : 0ull;
        li(c, s1, reg(c, s1) + 4u);
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026F0DCu | kUnwind; return true; } }
    } while (again); }
    c.r[s5].sd[0] = sx(0x00470000u);
    c.r[s6].sd[0] = sx(0x003E0000u);
    c.r[s3].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = c.r[s4].d[0] + 0ull;
    li(c, s5, reg(c, s5) - 4656u);
    li(c, s6, reg(c, s6) + 480u);
    c.budget -= 6;
    { bool again;
    do {
        c.budget -= 2;
        li(c, a0, 0u + 960u); CALL(0x00100590u, 0x0026F1A4u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
            if (!t) {
                c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                c.budget -= 3;
                li(c, a1, 0u + 1u); CALL(0x001500E0u, 0x0026F1B8u);
            }
        }
        st32((reg(c, s1) + 24u), reg(c, s0));
        li(c, a0, ld32((reg(c, s1) + 24u)));
        li(c, a2, 0u + 1u);
        c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s5))));
        li(c, v1, ld32((reg(c, s7) + 20u)));
        li(c, v0, ld32((reg(c, s7) + 24u)));
        li(c, t9, ld32((reg(c, a0) + 276u)));
        li(c, a1, reg(c, a1) << 2);
        li(c, v1, reg(c, v1) + reg(c, a1));
        li(c, v1, ld32((reg(c, v1))));
        li(c, t9, ld32((reg(c, t9) + 116u)));
        c.budget -= 13;
        li(c, a1, reg(c, v0) + reg(c, v1)); VCALL(0x0026F1ECu);
        li(c, s0, ld32((reg(c, s6))));
        li(c, v0, 0u - 1u);
        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0))));
        c.budget -= 5;
        { const bool t = c.r[v1].d[0] != c.r[v0].d[0]; c.r[s2].d[0] = 0ull + 0ull;
            if (t) {
                { bool again;
                do {
                    li(c, a0, ld32((reg(c, s1) + 24u)));
                    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0))));
                    li(c, t9, ld32((reg(c, a0) + 276u)));
                    li(c, v0, reg(c, v0) << 2);
                    li(c, v0, reg(c, s4) + reg(c, v0));
                    li(c, a1, ld32((reg(c, v0) + 48u)));
                    li(c, t9, ld32((reg(c, t9) + 32u)));
                    c.budget -= 9;
                    c.r[a2].d[0] = c.r[s2].d[0] & 65535ull; VCALL(0x0026F76Cu);
                    li(c, s0, reg(c, s0) + 2u);
                    li(c, v0, 0u - 1u);
                    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0))));
                    c.budget -= 5;
                    again = c.r[v1].d[0] != c.r[v0].d[0]; li(c, s2, reg(c, s2) + 1u);
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026F748u | kUnwind; return true; } }
                } while (again); }
                c.budget -= 2;
                { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026F200u | kUnwind; return true; } goto L_0026F200; } }
            }
        }
L_0026F200:;
        li(c, s3, reg(c, s3) + 1u);
        c.r[v0].d[0] = c.r[s3].sd[0] < 4ll ? 1ull : 0ull;
        li(c, s1, reg(c, s1) + 4u);
        li(c, s5, reg(c, s5) + 2u);
        c.budget -= 6;
        again = c.r[v0].d[0] != 0ull; li(c, s6, reg(c, s6) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026F19Cu | kUnwind; return true; } }
    } while (again); }
    li(c, v1, ld32((reg(c, s4) + 24u)));
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    li(c, a0, 0u + 2u);
    c.f[1] = reg(c, v0);
    li(c, v0, ld32((reg(c, v1) + 256u)));
    st32((reg(c, v0) + 4u), reg(c, a0));
    li(c, v0, ld32((reg(c, s4) + 28u)));
    li(c, v0, ld32((reg(c, v0) + 256u)));
    st32((reg(c, v0) + 4u), reg(c, a0));
    li(c, v0, ld32((reg(c, s4) + 32u)));
    li(c, v0, ld32((reg(c, v0) + 256u)));
    st32((reg(c, v0) + 4u), 0u);
    li(c, v0, ld32((reg(c, s4) + 36u)));
    li(c, v0, ld32((reg(c, v0) + 256u)));
    st32((reg(c, v0) + 4u), 0u);
    c.f[12] = ld32((reg(c, gp) - 30976u));
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 20;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x0026F79Cu);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0026F284u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x0026F7C4u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0026F284u | kUnwind; return true; }
        }
    }
    li(c, t9, ld32((reg(c, s4) + 96u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s4) + 92u); VCALL(0x0026F294u);
    c.f[12] = ld32((reg(c, gp) - 30972u));
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x0026F7ECu);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0026F2D0u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x0026F814u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0026F2D0u | kUnwind; return true; }
        }
    }
    li(c, t9, ld32((reg(c, s4) + 104u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s4) + 100u); VCALL(0x0026F2E0u);
    c.f[12] = ld32((reg(c, gp) - 30968u));
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x0026F83Cu);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0026F31Cu | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x0026F864u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0026F31Cu | kUnwind; return true; }
        }
    }
    li(c, t9, ld32((reg(c, s4) + 112u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s4) + 108u); VCALL(0x0026F32Cu);
    c.budget -= 2;
    li(c, a0, sp0 + 928u); CALL(0x00322CE0u, 0x0026F334u);
    c.budget -= 2;
    li(c, a0, sp0 + 544u); CALL(0x00322CE0u, 0x0026F33Cu);
    c.budget -= 2;
    li(c, a0, sp0 + 544u); CALL(0x00322CE0u, 0x0026F344u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 928u);
    st32((sp0 + 544u), reg(c, v0));
    c.r[a1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 564u), reg(c, v0));
    li(c, a2, sp0 + 544u);
    c.budget -= 8;
    st32((sp0 + 584u), reg(c, v0)); CALL(0x001063A0u, 0x0026F364u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 720u), 0u);
    st32((sp0 + 732u), reg(c, v0));
    st32((sp0 + 724u), 0u);
    st32((sp0 + 728u), 0u);
    ld128((sp0 + 720u) & ~15u, c.r[v1]);
    ld128((sp0 + 928u) & ~15u, c.r[v0]);
    st128((sp0 + 976u) & ~15u, c.r[v1]);
    li(c, v1, ld32((reg(c, s4) + 24u)));
    st128((reg(c, v1) + 288u) & ~15u, c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    ld128((sp0 + 944u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 304u) & ~15u, c.r[v0]);
    ld128((sp0 + 960u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 320u) & ~15u, c.r[v0]);
    ld128((sp0 + 976u) & ~15u, c.r[v0]);
    c.budget -= 18;
    st128((reg(c, v1) + 336u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x0026F3ACu);
    li(c, a0, ld32((reg(c, s4) + 24u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 5;
    li(c, a1, 0u + 128u); VCALL(0x0026F3C0u);
    c.budget -= 2;
    li(c, a0, sp0 + 864u); CALL(0x00322CE0u, 0x0026F3C8u);
    li(c, t9, ld32((reg(c, s4) + 96u)));
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 4;
    li(c, a0, reg(c, s4) + 92u); VCALL(0x0026F3D8u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 480u);
    st32((sp0 + 708u), c.f[0]);
    st32((sp0 + 716u), reg(c, v0));
    st32((sp0 + 704u), 0u);
    c.budget -= 7;
    st32((sp0 + 712u), 0u); CALL(0x0017BD90u, 0x0026F3F4u);
    c.budget -= 2;
    li(c, a0, sp0 + 480u); CALL(0x00198E70u, 0x0026F3FCu);
    li(c, a0, sp0 + 480u);
    c.budget -= 3;
    li(c, a1, sp0 + 704u); CALL(0x003229D0u, 0x0026F408u);
    li(c, a0, sp0 + 416u);
    li(c, a1, sp0 + 480u);
    c.budget -= 4;
    li(c, a2, sp0 + 864u); CALL(0x00198E10u, 0x0026F418u);
    li(c, a0, sp0 + 864u);
    c.budget -= 3;
    li(c, a1, sp0 + 416u); CALL(0x00159920u, 0x0026F424u);
    li(c, v1, ld32((reg(c, s4) + 28u)));
    ld128((sp0 + 864u) & ~15u, c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    st128((reg(c, v1) + 288u) & ~15u, c.r[v0]);
    ld128((sp0 + 880u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 304u) & ~15u, c.r[v0]);
    ld128((sp0 + 896u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 320u) & ~15u, c.r[v0]);
    ld128((sp0 + 912u) & ~15u, c.r[v0]);
    c.budget -= 11;
    st128((reg(c, v1) + 336u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x0026F450u);
    li(c, a0, ld32((reg(c, s4) + 28u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 5;
    li(c, a1, 0u + 128u); VCALL(0x0026F464u);
    c.budget -= 2;
    li(c, a0, sp0 + 800u); CALL(0x00322CE0u, 0x0026F46Cu);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 352u);
    st32((sp0 + 700u), reg(c, v0));
    st32((sp0 + 688u), 0u);
    st32((sp0 + 692u), 0u);
    c.budget -= 7;
    st32((sp0 + 696u), 0u); CALL(0x0017BD90u, 0x0026F488u);
    c.budget -= 2;
    li(c, a0, sp0 + 352u); CALL(0x00198E70u, 0x0026F490u);
    li(c, a0, sp0 + 352u);
    c.budget -= 3;
    li(c, a1, sp0 + 688u); CALL(0x003229D0u, 0x0026F49Cu);
    li(c, a0, sp0 + 288u);
    li(c, a1, sp0 + 352u);
    c.budget -= 4;
    li(c, a2, sp0 + 800u); CALL(0x00198E10u, 0x0026F4ACu);
    li(c, a0, sp0 + 800u);
    c.budget -= 3;
    li(c, a1, sp0 + 288u); CALL(0x00159920u, 0x0026F4B8u);
    li(c, v1, ld32((reg(c, s4) + 32u)));
    ld128((sp0 + 800u) & ~15u, c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    st128((reg(c, v1) + 288u) & ~15u, c.r[v0]);
    ld128((sp0 + 816u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 304u) & ~15u, c.r[v0]);
    ld128((sp0 + 832u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 320u) & ~15u, c.r[v0]);
    ld128((sp0 + 848u) & ~15u, c.r[v0]);
    c.budget -= 11;
    st128((reg(c, v1) + 336u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x0026F4E4u);
    li(c, a0, ld32((reg(c, s4) + 32u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 5;
    li(c, a1, 0u + 128u); VCALL(0x0026F4F8u);
    c.budget -= 2;
    li(c, a0, sp0 + 736u); CALL(0x00322CE0u, 0x0026F500u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 224u);
    st32((sp0 + 684u), reg(c, v0));
    st32((sp0 + 672u), 0u);
    st32((sp0 + 676u), 0u);
    c.budget -= 7;
    st32((sp0 + 680u), 0u); CALL(0x0017BD90u, 0x0026F51Cu);
    c.budget -= 2;
    li(c, a0, sp0 + 224u); CALL(0x00198E70u, 0x0026F524u);
    li(c, a0, sp0 + 224u);
    c.budget -= 3;
    li(c, a1, sp0 + 672u); CALL(0x003229D0u, 0x0026F530u);
    li(c, a0, sp0 + 160u);
    li(c, a1, sp0 + 224u);
    c.budget -= 4;
    li(c, a2, sp0 + 736u); CALL(0x00198E10u, 0x0026F540u);
    li(c, a0, sp0 + 736u);
    c.budget -= 3;
    li(c, a1, sp0 + 160u); CALL(0x00159920u, 0x0026F54Cu);
    li(c, v1, ld32((reg(c, s4) + 36u)));
    ld128((sp0 + 736u) & ~15u, c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    st128((reg(c, v1) + 288u) & ~15u, c.r[v0]);
    ld128((sp0 + 752u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 304u) & ~15u, c.r[v0]);
    ld128((sp0 + 768u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 320u) & ~15u, c.r[v0]);
    ld128((sp0 + 784u) & ~15u, c.r[v0]);
    c.budget -= 11;
    st128((reg(c, v1) + 336u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x0026F578u);
    li(c, a0, ld32((reg(c, s4) + 36u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 5;
    li(c, a1, 0u + 128u); VCALL(0x0026F58Cu);
    st32((reg(c, s4) + 328u), 0u);
    li(c, v1, ld32((reg(c, s7) + 20u)));
    li(c, a0, ld32((reg(c, s4) + 4u)));
    li(c, v0, ld32((reg(c, s7) + 24u)));
    li(c, v1, ld32((reg(c, v1) + 8u)));
    li(c, a0, reg(c, a0) + 784u);
    c.budget -= 8;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x00158BA0u, 0x0026F5ACu);
    li(c, v0, ld32((reg(c, s4) + 4u)));
    c.budget -= 3;
    li(c, a0, reg(c, v0) + 784u); CALL(0x00158B80u, 0x0026F5B8u);
    li(c, v1, ld32((reg(c, s4) + 4u)));
    c.r[v0].sd[0] = sx(0x40000000u);
    c.f[1] = reg(c, v0);
    li(c, a1, sp0 + 1036u);
    li(c, v0, ld32((reg(c, v1) + 848u)));
    c.f[0] = ld32((reg(c, v0) + 4u));
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 1036u), c.f[0]);
    li(c, v0, ld32((reg(c, s4) + 4u)));
    c.budget -= 11;
    li(c, a0, reg(c, v0) + 784u); CALL(0x001588C0u, 0x0026F5E4u);
    c.r[v0].sd[0] = sx(0x42340000u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 660u), reg(c, v0));
    c.r[v0].sd[0] = sx(0x42C80000u);
    st32((sp0 + 656u), 0u);
    st32((sp0 + 664u), reg(c, v0));
    c.r[v0].sd[0] = sx(0x41200000u);
    st32((sp0 + 668u), reg(c, v1));
    st32((sp0 + 644u), reg(c, v0));
    ld128((sp0 + 656u) & ~15u, c.r[v0]);
    st32((sp0 + 624u), 0u);
    st32((sp0 + 628u), 0u);
    st32((sp0 + 632u), 0u);
    st32((sp0 + 636u), reg(c, v1));
    st32((sp0 + 652u), reg(c, v1));
    st128((reg(c, s4) + 128u) & ~15u, c.r[v0]);
    li(c, v0, ld32((reg(c, s4) + 4u)));
    st32((sp0 + 640u), 0u);
    ld128((reg(c, v0) + 816u) & ~15u, c.r[v0]);
    st128((sp0 + 624u) & ~15u, c.r[v0]);
    c.f[0] = ld32((sp0 + 632u));
    st32((sp0 + 648u), c.f[0]);
    ld128((sp0 + 640u) & ~15u, c.r[v0]);
    st128((reg(c, s4) + 144u) & ~15u, c.r[v0]);
    li(c, v0, ld32((reg(c, s4) + 4u)));
    c.budget -= 27;
    li(c, a0, reg(c, v0) + 784u); CALL(0x00158B80u, 0x0026F650u);
    c.budget -= 2;
    li(c, a0, 0u + 832u); CALL(0x00100590u, 0x0026F658u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            li(c, a0, reg(c, s1) + 84u);
            li(c, v1, reg(c, s1) + 112u);
            st32((reg(c, s1) + 368u), reg(c, a0));
            li(c, v0, reg(c, s1) + 400u);
            st32((reg(c, s1)), reg(c, v1));
            li(c, s0, 0u + 1u);
            c.budget -= 8;
            st32((reg(c, s1) + 4u), reg(c, v0)); CALL(0x0013EF40u, 0x0026F898u);
            li(c, a0, reg(c, s1) + 112u);
            c.budget -= 3;
            c.r[a1].d[0] = 0ull + 0ull; CALL(0x00151450u, 0x0026F8A4u);
            li(c, a0, reg(c, s1) + 400u);
            c.budget -= 3;
            c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00319160u, 0x0026F8B0u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            c.r[t1].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22352u);
            c.r[t0].sd[0] = sx(0x004C0000u);
            st32((reg(c, s1) + 80u), reg(c, v0));
            c.r[a3].sd[0] = sx(0x004C0000u);
            li(c, a2, ld32((reg(c, s1))));
            li(c, t1, reg(c, t1) - 22280u);
            li(c, t0, reg(c, t0) - 22316u);
            li(c, a3, reg(c, a3) - 22208u);
            li(c, a1, reg(c, s1) + 84u);
            li(c, v1, reg(c, s1) + 112u);
            li(c, v0, reg(c, s1) + 400u);
            li(c, a0, reg(c, s1) + 16u);
            st32((reg(c, a2) + 276u), reg(c, t1));
            li(c, a2, ld32((reg(c, s1))));
            li(c, a2, ld32((reg(c, a2) + 256u)));
            st32((reg(c, a2) + 16u), reg(c, t0));
            li(c, a2, ld32((reg(c, s1) + 4u)));
            st32((reg(c, a2) + 144u), reg(c, a3));
            li(c, a2, ld32((reg(c, s1))));
            li(c, a2, ld32((reg(c, a2) + 256u)));
            li(c, a1, reg(c, a1) - reg(c, a2));
            st32((reg(c, a2) + 20u), reg(c, a1));
            li(c, a1, ld32((reg(c, s1))));
            li(c, v1, reg(c, v1) - reg(c, a1));
            st32((reg(c, a1) + 280u), reg(c, v1));
            li(c, v1, ld32((reg(c, s1) + 4u)));
            li(c, v0, reg(c, v0) - reg(c, v1));
            st32((reg(c, v1) + 416u), reg(c, v0));
            c.budget -= 32;
            st32((reg(c, s1) + 8u), 0u); CALL(0x00327F40u, 0x0026F930u);
            st16((reg(c, s1) + 72u), static_cast<std::uint16_t>(0u));
            st16((reg(c, s1) + 74u), static_cast<std::uint16_t>(0u));
            st8((reg(c, s1) + 76u), static_cast<std::uint8_t>(0u));
            c.budget -= 5;
            st8((reg(c, s1) + 77u), static_cast<std::uint8_t>(0u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0026F660u | kUnwind; return true; }
        }
    }
    st32((reg(c, s4) + 116u), reg(c, s1));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s4) + 116u))); CALL(0x0015A900u, 0x0026F66Cu);
    li(c, s0, ld32((reg(c, s4) + 116u)));
    c.f[12] = ld32((reg(c, gp) - 30964u));
    li(c, v0, ld32((reg(c, s0) + 8u)));
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x0026F680u);
    li(c, a0, ld32((reg(c, s0) + 8u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x0026F694u);
    c.budget -= 2;
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, v0, sp0 + 1008u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, a0, sp0 + 992u);
    c.budget -= 5;
    st32((reg(c, v0)), reg(c, v1)); CALL(0x00154110u, 0x0026F958u);
    li(c, a0, sp0 + 992u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x00154CD0u, 0x0026F964u);
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0026F69Cu | kUnwind; return true; }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    ld128((sp0 + 128u) & ~15u, c.r[s8]);
    ld128((sp0 + 112u) & ~15u, c.r[s7]);
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 11;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1040u);  c.pc = to; return true; }
}

// FUN_00363520: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 101F90, 1063A0, 11D2A0, 136940, 13EE30, 159920, 17BD90, 198E10, 198E70, 3189D0, 321AA0, 3229D0, 322CE0; 9 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00363520(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 336u); sp0 = reg(c, sp);
    li(c, v1, 0u + 1001u);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    c.r[a0].d[0] = ld16((reg(c, a0)));
    c.budget -= 9;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 0u + 1000u);
        c.budget -= 3;
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            li(c, v0, ld32((reg(c, s0) + 72u)));
            c.budget -= 3;
            li(c, a0, ld32((reg(c, v0) + 256u))); CALL(0x0013EE30u, 0x003636C8u);
            li(c, v1, 0u + 1u);
            c.budget -= 3;
            if (c.r[v0].d[0] != c.r[v1].d[0]) {
                c.r[v1].d[0] = ld16((reg(c, s0)));
                c.budget -= 1;
                li(c, v1, reg(c, v1) + 1u);
                c.budget -= 3;
                st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));
                if (c.budget < 0 && preempt(c)) { c.pc = 0x003637D8u | kUnwind; return true; }
                c.budget -= 2;
                c.r[ra].d[0] = ld64((sp0 + 32u));
                c.f[20] = ld32((sp0));
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 4;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
            }
            li(c, a1, ld32((reg(c, s0) + 92u)));
            c.budget -= 3;
            { const bool t = c.r[a1].d[0] == 0ull;  if (t) { goto L_00363830; } }
            li(c, a0, ld32((reg(c, s0) + 72u)));
            li(c, t9, ld32((reg(c, a0) + 276u)));
            li(c, t9, ld32((reg(c, t9) + 24u)));
            c.budget -= 5;
            VCALL(0x003636F4u);
            c.budget -= 2;
            c.r[v1].d[0] = ld16((reg(c, s0)));
            li(c, v1, reg(c, v1) + 1u);
            c.budget -= 3;
            st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x003637D8u | kUnwind; return true; }
        } else {
            c.budget -= 2;
            if (c.r[a0].d[0] != 0ull) {
                c.budget -= 2;
            } else {
                c.budget -= 2;
                li(c, a0, sp0 + 272u); CALL(0x00322CE0u, 0x00363568u);
                c.r[v0].sd[0] = sx(0x00510000u);
                li(c, t9, ld32((reg(c, s0) + 84u)));
                c.f[0] = ld32((reg(c, v0) + 5904u));
                c.r[v1].sd[0] = sx(0x3A030000u);
                c.r[v1].d[0] = c.r[v1].d[0] | 4719ull;
                li(c, a0, reg(c, s0) + 80u);
                c.f[1] = reg(c, v1);
                li(c, t9, ld32((reg(c, t9) + 8u)));
                c.budget -= 10;
                c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); VCALL(0x00363590u);
                c.r[v0].sd[0] = sx(0x40490000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
                c.f[1] = reg(c, v0);
                fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
                c.budget -= 8;
                if (!(c.fcr31 & kFpuCondition)) {
                    c.r[v0].sd[0] = sx(0x40C90000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                    c.f[13] = reg(c, v0);
                    c.budget -= 5;
                    c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x003637F4u);
                    c.r[v0].sd[0] = sx(0x40490000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                    c.f[1] = reg(c, v0);
                    c.budget -= 5;
                    c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x003635CCu | kUnwind; return true; }
                } else {
                    c.r[v0].sd[0] = sx(0xC0490000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                    c.f[0] = reg(c, v0);
                    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
                    c.budget -= 7;
                    if ((c.fcr31 & kFpuCondition) != 0) {
                        c.r[v0].sd[0] = sx(0x40C90000u);
                        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                        c.f[13] = reg(c, v0);
                        c.budget -= 5;
                        c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x0036381Cu);
                        c.r[v0].sd[0] = sx(0x40490000u);
                        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                        c.f[1] = reg(c, v0);
                        c.budget -= 5;
                        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                        if (c.budget < 0 && preempt(c)) { c.pc = 0x003635CCu | kUnwind; return true; }
                    }
                }
                li(c, t9, ld32((reg(c, s0) + 84u)));
                li(c, t9, ld32((reg(c, t9) + 12u)));
                c.budget -= 4;
                li(c, a0, reg(c, s0) + 80u); VCALL(0x003635DCu);
                li(c, t9, ld32((reg(c, s0) + 84u)));
                c.r[v0].sd[0] = sx(0xC4FA0000u);
                st32((sp0 + 260u), reg(c, v0));
                li(c, a0, reg(c, s0) + 80u);
                c.r[v0].sd[0] = sx(0x3F800000u);
                st32((sp0 + 256u), 0u);
                st32((sp0 + 268u), reg(c, v0));
                li(c, t9, ld32((reg(c, t9) + 8u)));
                c.budget -= 10;
                st32((sp0 + 264u), 0u); VCALL(0x00363604u);
                c.r[v0].sd[0] = sx(0x3F800000u);
                li(c, a0, sp0 + 112u);
                st32((sp0 + 244u), c.f[0]);
                st32((sp0 + 252u), reg(c, v0));
                st32((sp0 + 240u), 0u);
                c.budget -= 7;
                st32((sp0 + 248u), 0u); CALL(0x0017BD90u, 0x00363620u);
                c.budget -= 2;
                li(c, a0, sp0 + 112u); CALL(0x00198E70u, 0x00363628u);
                li(c, a0, sp0 + 112u);
                c.budget -= 3;
                li(c, a1, sp0 + 240u); CALL(0x003229D0u, 0x00363634u);
                li(c, a0, sp0 + 48u);
                li(c, a1, sp0 + 112u);
                c.budget -= 4;
                li(c, a2, sp0 + 272u); CALL(0x00198E10u, 0x00363644u);
                li(c, a0, sp0 + 272u);
                c.budget -= 3;
                li(c, a1, sp0 + 48u); CALL(0x00159920u, 0x00363650u);
                c.budget -= 2;
                li(c, a0, sp0 + 176u); CALL(0x00322CE0u, 0x00363658u);
                c.budget -= 2;
                li(c, a0, sp0 + 176u); CALL(0x00322CE0u, 0x00363660u);
                c.r[v0].sd[0] = sx(0x41200000u);
                li(c, a0, sp0 + 272u);
                st32((sp0 + 176u), reg(c, v0));
                c.r[a1].d[0] = c.r[a0].d[0] + 0ull;
                st32((sp0 + 196u), reg(c, v0));
                li(c, a2, sp0 + 176u);
                c.budget -= 8;
                st32((sp0 + 216u), reg(c, v0)); CALL(0x001063A0u, 0x00363680u);
                ld128((sp0 + 256u) & ~15u, c.r[v1]);
                ld128((sp0 + 272u) & ~15u, c.r[v0]);
                st128((sp0 + 320u) & ~15u, c.r[v1]);
                li(c, v1, ld32((reg(c, s0) + 72u)));
                st128((reg(c, v1) + 288u) & ~15u, c.r[v0]);
                li(c, a0, reg(c, v1) + 288u);
                ld128((sp0 + 288u) & ~15u, c.r[v0]);
                st128((reg(c, v1) + 304u) & ~15u, c.r[v0]);
                ld128((sp0 + 304u) & ~15u, c.r[v0]);
                st128((reg(c, v1) + 320u) & ~15u, c.r[v0]);
                ld128((sp0 + 320u) & ~15u, c.r[v0]);
                c.budget -= 13;
                st128((reg(c, v1) + 336u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x003636B4u);
                c.budget -= 2;
            }
        }
    } else {
        li(c, a0, ld32((reg(c, s0) + 72u)));
        li(c, t9, ld32((reg(c, a0) + 276u)));
        li(c, t9, ld32((reg(c, t9) + 28u)));
        c.budget -= 5;
        VCALL(0x00363710u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.r[ra].d[0] = ld64((sp0 + 32u));
            c.budget -= 1;
            c.f[20] = ld32((sp0));
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 4;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
        }
        li(c, v0, ld32((reg(c, s0) + 92u)));
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            li(c, v0, ld32((reg(c, s0) + 88u)));
            li(c, a0, ld32((reg(c, v0) + 560u)));
            c.budget -= 4;
            li(c, a1, ld32((reg(c, s0) + 64u))); CALL(0x00321AA0u, 0x00363734u);
        }
        li(c, a0, ld32((reg(c, s0) + 60u)));
        c.r[a1].sd[0] = sx(0x00150000u);
        c.budget -= 4;
        li(c, a1, reg(c, a1) - 10080u); CALL(0x00101F90u, 0x00363744u);
        st32((reg(c, s0) + 60u), 0u);
        c.r[a1].sd[0] = sx(0x00150000u);
        li(c, a0, ld32((reg(c, s0) + 68u)));
        c.budget -= 5;
        li(c, a1, reg(c, a1) - 10912u); CALL(0x00101F90u, 0x00363758u);
        st32((reg(c, s0) + 68u), 0u);
        li(c, a0, ld32((reg(c, s0) + 72u)));
        c.budget -= 4;
        if (c.r[a0].d[0] != 0ull) {
            li(c, t9, ld32((reg(c, a0) + 276u)));
            li(c, t9, ld32((reg(c, t9) + 8u)));
            c.budget -= 4;
            li(c, a1, 0u + 1u); VCALL(0x00363778u);
        }
        st32((reg(c, s0) + 72u), 0u);
        li(c, a0, ld32((reg(c, s0) + 76u)));
        c.budget -= 4;
        if (c.r[a0].d[0] != 0ull) {
            li(c, t9, ld32((reg(c, a0) + 16u)));
            li(c, t9, ld32((reg(c, t9) + 8u)));
            c.budget -= 4;
            li(c, a1, 0u + 1u); VCALL(0x00363798u);
        }
        st32((reg(c, s0) + 76u), 0u);
        li(c, a0, ld32((reg(c, s0) + 64u)));
        c.budget -= 4;
        if (c.r[a0].d[0] != 0ull) {
            li(c, t9, ld32((reg(c, a0) + 144u)));
            li(c, t9, ld32((reg(c, t9) + 8u)));
            c.budget -= 4;
            li(c, a1, 0u + 1u); VCALL(0x003637B8u);
        }
        st32((reg(c, s0) + 64u), 0u);
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        st32((reg(c, s0) + 88u), 0u);
        c.budget -= 5;
        st32((reg(c, s0) + 92u), 0u); CALL(0x00136940u, 0x003637CCu);
        c.r[v1].d[0] = ld16((reg(c, s0)));
        li(c, v1, reg(c, v1) + 1u);
        st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));
        c.budget -= 3;
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
L_00363830:;
    li(c, a0, ld32((reg(c, s0) + 72u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 5;
    li(c, a1, ld32((reg(c, s0) + 64u))); VCALL(0x00363844u);
    c.r[v1].d[0] = ld16((reg(c, s0)));
    c.budget -= 1;
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 3;
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x003637D8u | kUnwind; return true; }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
}

// FUN_00363870: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 1063A0, 11D2A0, 13D0A0, 14CD50, 14D7B0, 1500E0, 153FE0, 154D40, 3189D0, 31A180, 31A290, 31C550, 321C40, 321E50, 322CE0; 6 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00363870(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 256u); sp0 = reg(c, sp);
    st64((sp0 + 96u), c.r[ra].d[0]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    c.r[s5].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    st32((reg(c, a0) + 88u), reg(c, a3));
    st32((reg(c, a0) + 92u), reg(c, t0));
    c.budget -= 15;
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x0013D0A0u, 0x003638ACu);
    c.budget -= 2;
    li(c, a0, 0u + 36u); CALL(0x00100590u, 0x003638B4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00154D40u, 0x00363A2Cu);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22960u);
            st32((reg(c, s2) + 16u), reg(c, v0));
            st32((reg(c, s2) + 20u), 0u);
            st32((reg(c, s2) + 24u), 0u);
            st32((reg(c, s2) + 28u), 0u);
            st16((reg(c, s2) + 32u), static_cast<std::uint16_t>(0u));
            c.budget -= 9;
            st16((reg(c, s2) + 34u), static_cast<std::uint16_t>(0u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x003638BCu | kUnwind; return true; }
        }
    }
    st32((reg(c, s4) + 76u), reg(c, s2));
    li(c, a0, ld32((reg(c, s4) + 76u)));
    c.budget -= 4;
    c.r[a1].d[0] = c.r[s5].d[0] + 0ull; CALL(0x00153FE0u, 0x003638CCu);
    c.budget -= 2;
    li(c, a0, 0u + 960u); CALL(0x00100590u, 0x003638D4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 1u); CALL(0x001500E0u, 0x003638E8u);
        }
    }
    st32((reg(c, s4) + 72u), reg(c, s2));
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    li(c, a0, ld32((reg(c, s4) + 72u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 116u)));
    c.budget -= 7;
    li(c, a2, 0u + 1u); VCALL(0x00363904u);
    li(c, v0, ld32((reg(c, s4) + 72u)));
    li(c, v1, 0u + 2u);
    c.r[s3].d[0] = 0ull + 0ull;
    li(c, v0, ld32((reg(c, v0) + 256u)));
    st32((reg(c, v0) + 4u), reg(c, v1));
    li(c, v0, ld32((reg(c, s4) + 76u)));
    c.r[s2].d[0] = ld16((reg(c, v0) + 32u));
    li(c, v0, reg(c, s2) << 6);
    c.budget -= 10;
    li(c, a0, reg(c, v0) + 16u); CALL(0x00100480u, 0x0036392Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[a2].sd[0] = sx(0x00150000u);
            li(c, s3, 0u + 1u);
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            li(c, a1, reg(c, a1) - 10816u);
            li(c, a2, reg(c, a2) - 10912u);
            li(c, a3, 0u + 64u);
            c.budget -= 9;
            c.r[t0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x001022A0u, 0x00363958u);
            c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 1;
        }
    }
    st32((reg(c, s4) + 68u), reg(c, s1));
    li(c, v0, reg(c, s2) << 4);
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 16u); CALL(0x00100480u, 0x00363970u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[a2].sd[0] = sx(0x00150000u);
            li(c, s1, 0u + 1u);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            li(c, a1, reg(c, a1) - 9920u);
            li(c, a2, reg(c, a2) - 10080u);
            li(c, a3, 0u + 16u);
            c.budget -= 9;
            c.r[t0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x001022A0u, 0x00363A74u);
            c.budget -= 2;
            c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00363978u | kUnwind; return true; }
        }
    }
    c.r[s5].d[0] = c.r[s2].d[0] & 65535ull;
    st32((reg(c, s4) + 60u), reg(c, s0));
    c.r[at].d[0] = 0ll < c.r[s5].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s3].d[0] = 0ull + 0ull;
        if (!t) {
            c.r[s2].d[0] = 0ull + 0ull;
            c.r[s1].d[0] = 0ull + 0ull;
            c.r[s0].d[0] = 0ull + 0ull;
            c.budget -= 3;
            { bool again;
            do {
                li(c, v0, ld32((reg(c, s4) + 60u)));
                li(c, a1, 0u + 256u);
                c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
                c.r[a3].d[0] = 0ull + 0ull;
                li(c, t0, 0u + 1u);
                c.budget -= 7;
                li(c, a0, reg(c, v0) + reg(c, s2)); CALL(0x0014D7B0u, 0x003639B4u);
                li(c, v1, ld32((reg(c, s4) + 68u)));
                c.r[a3].d[0] = c.r[s3].d[0] + 0ull;
                li(c, a2, ld32((reg(c, s4) + 76u)));
                c.r[t0].d[0] = 0ull + 0ull;
                li(c, v0, ld32((reg(c, s4) + 60u)));
                li(c, a0, reg(c, v1) + reg(c, s0));
                li(c, a1, ld32((reg(c, a2) + 20u)));
                li(c, v1, ld32((reg(c, a2) + 24u)));
                li(c, a2, reg(c, v0) + reg(c, s2));
                li(c, v0, reg(c, a1) + reg(c, s1));
                li(c, v0, ld32((reg(c, v0))));
                c.budget -= 13;
                li(c, a1, reg(c, v1) + reg(c, v0)); CALL(0x0014CD50u, 0x003639E8u);
                li(c, a0, ld32((reg(c, s4) + 72u)));
                c.r[a2].d[0] = c.r[s3].d[0] & 65535ull;
                li(c, v0, ld32((reg(c, s4) + 68u)));
                li(c, t9, ld32((reg(c, a0) + 276u)));
                li(c, t9, ld32((reg(c, t9) + 32u)));
                c.budget -= 7;
                li(c, a1, reg(c, v0) + reg(c, s0)); VCALL(0x00363A04u);
                li(c, s3, reg(c, s3) + 1u);
                li(c, s2, reg(c, s2) + 16u);
                c.r[v0].d[0] = c.r[s3].sd[0] < c.r[s5].sd[0] ? 1ull : 0ull;
                li(c, s1, reg(c, s1) + 4u);
                c.budget -= 6;
                again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 64u);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00363998u | kUnwind; return true; } }
            } while (again); }
            c.budget -= 2;
            li(c, a0, sp0 + 192u);
        } else {
            li(c, a0, sp0 + 192u);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    CALL(0x00322CE0u, 0x00363A88u);
    c.budget -= 2;
    li(c, a0, sp0 + 112u); CALL(0x00322CE0u, 0x00363A90u);
    c.budget -= 2;
    li(c, a0, sp0 + 112u); CALL(0x00322CE0u, 0x00363A98u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 192u);
    st32((sp0 + 112u), reg(c, v0));
    c.r[a1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 132u), reg(c, v0));
    li(c, a2, sp0 + 112u);
    c.budget -= 8;
    st32((sp0 + 152u), reg(c, v0)); CALL(0x001063A0u, 0x00363AB8u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 176u), 0u);
    st32((sp0 + 188u), reg(c, v0));
    st32((sp0 + 180u), 0u);
    st32((sp0 + 184u), 0u);
    ld128((sp0 + 176u) & ~15u, c.r[v1]);
    ld128((sp0 + 192u) & ~15u, c.r[v0]);
    st128((sp0 + 240u) & ~15u, c.r[v1]);
    li(c, v1, ld32((reg(c, s4) + 72u)));
    st128((reg(c, v1) + 288u) & ~15u, c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    ld128((sp0 + 208u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 304u) & ~15u, c.r[v0]);
    ld128((sp0 + 224u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 320u) & ~15u, c.r[v0]);
    ld128((sp0 + 240u) & ~15u, c.r[v0]);
    c.budget -= 18;
    st128((reg(c, v1) + 336u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x00363B00u);
    li(c, a0, ld32((reg(c, s4) + 72u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 5;
    li(c, a1, 0u + 128u); VCALL(0x00363B14u);
    li(c, a1, ld32((reg(c, s4) + 92u)));
    c.budget -= 3;
    { const bool t = c.r[a1].d[0] == 0ull;  if (t) { goto L_00363B88; } }
    li(c, a0, ld32((reg(c, s4) + 72u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 20u)));
    c.budget -= 5;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x00363B34u);
    c.f[12] = ld32((reg(c, gp) - 29708u));
    c.budget -= 1;
L_00363B38:;
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 7;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x00363C3Cu);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00363B70u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x00363C64u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00363B70u | kUnwind; return true; }
        }
    }
    li(c, t9, ld32((reg(c, s4) + 84u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s4) + 80u); VCALL(0x00363B80u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 96u));
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 8;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 256u);  c.pc = to; return true; }
L_00363B88:;
    c.budget -= 2;
    li(c, a0, 0u + 496u); CALL(0x00100590u, 0x00363B90u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            li(c, a1, 0u + 100u);
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
            c.budget -= 5;
            c.r[a3].d[0] = c.r[a1].d[0] + 0ull; CALL(0x0031A290u, 0x00363BE4u);
            li(c, s0, reg(c, s1) + 240u);
            li(c, a1, 0u + 16u);
            li(c, a0, reg(c, s0) + 4u);
            c.r[a2].d[0] = 0ull + 0ull;
            c.budget -= 6;
            st32((reg(c, s1) + 240u), reg(c, a0)); CALL(0x00321E50u, 0x00363BFCu);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + 32u); CALL(0x0031C550u, 0x00363C04u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            st32((reg(c, s0) + 240u), reg(c, s0));
            li(c, v0, reg(c, v0) - 27056u);
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            st32((reg(c, s1) + 144u), reg(c, v0));
            c.budget -= 7;
            li(c, a1, reg(c, s1) + 272u); CALL(0x0031A180u, 0x00363C20u);
            c.budget -= 2;
            st32((reg(c, s4) + 64u), reg(c, s1));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00363B9Cu | kUnwind; return true; }
        } else {
            st32((reg(c, s4) + 64u), reg(c, s1));
            c.budget -= 1;
        }
    }
    li(c, a0, ld32((reg(c, s4) + 72u)));
    li(c, a1, ld32((reg(c, s4) + 64u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 20u)));
    c.budget -= 6;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x00363BB4u);
    li(c, v0, ld32((reg(c, s4) + 88u)));
    li(c, a0, ld32((reg(c, v0) + 560u)));
    li(c, a2, ld32((reg(c, a0) + 16u)));
    c.budget -= 5;
    li(c, a1, ld32((reg(c, s4) + 64u))); CALL(0x00321C40u, 0x00363BC8u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.f[12] = ld32((reg(c, gp) - 29708u));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00363B38u | kUnwind; return true; } goto L_00363B38; } }
}

// FUN_00363E30: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 1063A0, 11D2A0, 135C90, 1363C0, 136940, 13B1E0, 13D0A0, 13EE30, 14C240, 14C5F0, 14CD50, 14D5C0, 14D7B0, 14D940, 14E880, 153FE0, 154D40, 1597F0, 159920, 15F010, 17BD90, 198E10, 198E70, 1AF5B0, 1D8D30, 3189D0, 31A180, 31A290, 31C550, 321A30, 321C40, 321E50, 3229D0, 322CE0, 364F40, 365590, 365BE0; 19 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00363E30(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 800u); sp0 = reg(c, sp);
    li(c, v1, 0u + 1001u);
    st64((sp0 + 160u), c.r[ra].d[0]);
    st128((sp0 + 144u) & ~15u, c.r[s8]);
    st128((sp0 + 128u) & ~15u, c.r[s7]);
    st128((sp0 + 112u) & ~15u, c.r[s6]);
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    c.r[a0].d[0] = ld16((reg(c, a0)));
    c.budget -= 17;
    { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00364AC8; } }
    li(c, v1, 0u + 1000u);
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00364A44; } }
    li(c, v1, 0u + 110u);
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_003649A0; } }
    li(c, v1, 0u + 100u);
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_003647E4; } }
    li(c, v1, 0u + 1u);
    c.budget -= 3;
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        li(c, v1, ld32((reg(c, s4) + 60u)));
        c.r[v0].sd[0] = sx(0x42C80000u);
        c.f[0] = reg(c, v0);
        c.f[1] = ld32((reg(c, v1) + 28u));
        c.f[1] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32((reg(c, s4) + 72u), c.f[1]);
        st32((reg(c, s4) + 88u), c.f[0]);
        li(c, v1, ld32((reg(c, s4) + 60u)));
        ld128((reg(c, s4) + 64u) & ~15u, c.r[v0]);
        li(c, v1, ld32((reg(c, v1) + 12u)));
        st128((reg(c, v1) + 800u) & ~15u, c.r[v0]);
        li(c, a0, reg(c, v1) + 784u);
        ld128((reg(c, s4) + 80u) & ~15u, c.r[v0]);
        st128((reg(c, v1) + 816u) & ~15u, c.r[v0]);
        c.budget -= 17;
        st32((reg(c, v1) + 832u), 0u); CALL(0x001597F0u, 0x003647D4u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s4].d[0] + 0ull; CALL(0x00364F40u, 0x003647DCu);
        c.budget -= 2;
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 160u));
        c.f[20] = ld32((sp0));
        ld128((sp0 + 144u) & ~15u, c.r[s8]);
        ld128((sp0 + 128u) & ~15u, c.r[s7]);
        ld128((sp0 + 112u) & ~15u, c.r[s6]);
        ld128((sp0 + 96u) & ~15u, c.r[s5]);
        ld128((sp0 + 80u) & ~15u, c.r[s4]);
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 12;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 800u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 160u));
        c.f[20] = ld32((sp0));
        ld128((sp0 + 144u) & ~15u, c.r[s8]);
        ld128((sp0 + 128u) & ~15u, c.r[s7]);
        ld128((sp0 + 112u) & ~15u, c.r[s6]);
        ld128((sp0 + 96u) & ~15u, c.r[s5]);
        ld128((sp0 + 80u) & ~15u, c.r[s4]);
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 12;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 800u);  c.pc = to; return true; }
    }
    c.r[s1].sd[0] = sx(0x00480000u);
    c.r[s2].d[0] = 0ull + 0ull;
    li(c, s1, reg(c, s1) - 23584u);
    li(c, s0, sp0 + 784u);
    c.budget -= 4;
    { bool again;
    do {
        li(c, v1, ld32((reg(c, s4) + 60u)));
        li(c, v0, ld32((reg(c, s1))));
        li(c, a1, ld32((reg(c, v1))));
        li(c, a0, reg(c, v0) << 2);
        li(c, v1, ld32((reg(c, a1) + 20u)));
        li(c, v0, ld32((reg(c, a1) + 24u)));
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, ld32((reg(c, v1))));
        li(c, v0, reg(c, v0) + reg(c, v1));
        st32((reg(c, s0)), reg(c, v0));
        c.budget -= 12;
        li(c, a0, ld32((reg(c, s0)))); CALL(0x0013D0A0u, 0x00363EF4u);
        li(c, s2, reg(c, s2) + 1u);
        li(c, s1, reg(c, s1) + 4u);
        c.r[v0].d[0] = c.r[s2].sd[0] < 4ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00363EC4u | kUnwind; return true; } }
    } while (again); }
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.r[v0].sd[0] = sx(0x42C80000u);
    st32((sp0 + 576u), 0u);
    c.f[0] = reg(c, v0);
    st32((sp0 + 580u), 0u);
    st32((sp0 + 584u), 0u);
    st32((sp0 + 588u), reg(c, v1));
    st32((sp0 + 572u), reg(c, v1));
    ld128((sp0 + 576u) & ~15u, c.r[v1]);
    st32((sp0 + 560u), 0u);
    st32((sp0 + 564u), 0u);
    st32((sp0 + 568u), 0u);
    ld128((sp0 + 560u) & ~15u, c.r[v0]);
    st128((reg(c, s4) + 64u) & ~15u, c.r[v1]);
    st128((reg(c, s4) + 80u) & ~15u, c.r[v0]);
    li(c, v0, ld32((reg(c, s4) + 60u)));
    c.f[1] = ld32((reg(c, v0) + 28u));
    c.f[1] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((reg(c, s4) + 72u), c.f[1]);
    st32((reg(c, s4) + 88u), c.f[0]);
    li(c, v1, ld32((reg(c, s4) + 60u)));
    ld128((reg(c, s4) + 64u) & ~15u, c.r[v0]);
    li(c, v1, ld32((reg(c, v1) + 12u)));
    st128((reg(c, v1) + 800u) & ~15u, c.r[v0]);
    li(c, a0, reg(c, v1) + 784u);
    ld128((reg(c, s4) + 80u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 816u) & ~15u, c.r[v0]);
    c.budget -= 30;
    st32((reg(c, v1) + 832u), 0u); CALL(0x001597F0u, 0x00363F80u);
    c.budget -= 2;
    CALL(0x001363C0u, 0x00363F88u);
    li(c, v1, ld32((reg(c, v0) + 8u)));
    ld128((reg(c, s4) + 64u) & ~15u, c.r[v0]);
    li(c, a0, reg(c, v1) + 784u);
    st128((reg(c, v1) + 800u) & ~15u, c.r[v0]);
    ld128((reg(c, s4) + 80u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 816u) & ~15u, c.r[v0]);
    c.budget -= 8;
    st32((reg(c, v1) + 832u), 0u); CALL(0x001597F0u, 0x00363FA8u);
    c.budget -= 2;
    li(c, a0, 0u + 16u); CALL(0x00100590u, 0x00363FB0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0014D940u, 0x00363FC0u);
        }
    }
    st32((reg(c, s4) + 96u), reg(c, s0));
    li(c, a1, 0u + 256u);
    li(c, a0, ld32((reg(c, s4) + 96u)));
    c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
    c.r[a3].d[0] = 0ull + 0ull;
    c.budget -= 7;
    li(c, t0, 0u + 1u); CALL(0x0014D7B0u, 0x00363FDCu);
    c.budget -= 2;
    li(c, a0, 0u + 64u); CALL(0x00100590u, 0x00363FE4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0014D5C0u, 0x00363FF4u);
        }
    }
    st32((reg(c, s4) + 144u), reg(c, s0));
    c.r[a3].d[0] = 0ull + 0ull;
    li(c, v0, ld32((reg(c, s4) + 60u)));
    c.budget -= 3;
    c.r[t0].d[0] = 0ull + 0ull;
    li(c, a0, ld32((reg(c, s4) + 144u)));
    li(c, a2, ld32((reg(c, s4) + 96u)));
    li(c, v0, ld32((reg(c, v0))));
    li(c, v1, ld32((reg(c, v0) + 20u)));
    li(c, v0, ld32((reg(c, v0) + 24u)));
    li(c, v1, ld32((reg(c, v1) + 16u)));
    c.budget -= 9;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x0014CD50u, 0x00364024u);
    c.budget -= 2;
    li(c, a0, 0u + 496u); CALL(0x00100590u, 0x0036402Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            li(c, a1, 0u + 100u);
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
            c.budget -= 5;
            c.r[a3].d[0] = c.r[a1].d[0] + 0ull; CALL(0x0031A290u, 0x00364BB8u);
            li(c, s0, reg(c, s1) + 240u);
            li(c, a1, 0u + 16u);
            li(c, a0, reg(c, s0) + 4u);
            c.r[a2].d[0] = 0ull + 0ull;
            c.budget -= 6;
            st32((reg(c, s1) + 240u), reg(c, a0)); CALL(0x00321E50u, 0x00364BD0u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + 32u); CALL(0x0031C550u, 0x00364BD8u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            st32((reg(c, s0) + 240u), reg(c, s0));
            li(c, v0, reg(c, v0) - 27056u);
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            st32((reg(c, s1) + 144u), reg(c, v0));
            c.budget -= 7;
            li(c, a1, reg(c, s1) + 272u); CALL(0x0031A180u, 0x00364BF4u);
            c.budget -= 2;
            st32((reg(c, s4) + 100u), reg(c, s1));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00364038u | kUnwind; return true; }
        } else {
            st32((reg(c, s4) + 100u), reg(c, s1));
            c.budget -= 1;
        }
    }
    li(c, v0, ld32((reg(c, s4) + 60u)));
    li(c, v0, ld32((reg(c, v0) + 12u)));
    li(c, a0, ld32((reg(c, v0) + 560u)));
    li(c, a2, ld32((reg(c, a0) + 16u)));
    c.budget -= 6;
    li(c, a1, ld32((reg(c, s4) + 100u))); CALL(0x00321C40u, 0x00364050u);
    c.r[s3].d[0] = 0ull + 0ull;
    c.r[s2].d[0] = c.r[s4].d[0] + 0ull;
    c.r[s1].d[0] = c.r[s4].d[0] + 0ull;
    c.r[s0].d[0] = c.r[s4].d[0] + 0ull;
    li(c, s6, sp0 + 644u);
    li(c, s7, sp0 + 648u);
    li(c, s8, sp0 + 652u);
    c.budget -= 7;
L_0036406C:;
    c.budget -= 2;
    li(c, a0, 0u + 768u); CALL(0x00100590u, 0x00364074u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s5].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 1u); CALL(0x0014E880u, 0x00364088u);
        }
    }
    li(c, v0, 0u + 10u);
    st32((reg(c, s2) + 148u), reg(c, s5));
    mmi::div(c, 0, reg(c, s3), reg(c, v0));
    c.r[v1].d[0] = c.hi.d[0];
    li(c, a0, ld32((reg(c, s2) + 148u)));
    c.r[v0].sd[0] = sx(0x00480000u);
    li(c, a2, 0u + 1u);
    li(c, v0, reg(c, v0) - 23568u);
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v0, ld32((reg(c, v0))));
    li(c, t9, ld32((reg(c, a0) + 12u)));
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, v0) + sp0);
    li(c, t9, ld32((reg(c, t9) + 12u)));
    li(c, a1, ld32((reg(c, v0) + 784u)));
    c.budget -= 18;
    c.r[a3].d[0] = c.r[a2].d[0] + 0ull; VCALL(0x003640D0u);
    c.budget -= 2;
    CALL(0x001AF5B0u, 0x003640D8u);
    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.f[0] = ld32((reg(c, gp) - 29732u));
        c.budget -= 3;
        st32((reg(c, s1) + 480u), c.f[0]);
    } else {
        c.f[0] = ld32((reg(c, gp) - 29728u));
        st32((reg(c, s1) + 480u), c.f[0]);
        c.budget -= 2;
    }
    c.budget -= 2;
    CALL(0x001AF5B0u, 0x00364100u);
    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.f[0] = ld32((reg(c, gp) - 29724u));
        c.budget -= 3;
        st32((reg(c, s1) + 484u), c.f[0]);
    } else {
        c.f[0] = ld32((reg(c, gp) - 29720u));
        st32((reg(c, s1) + 484u), c.f[0]);
        c.budget -= 2;
    }
    c.f[0] = ld32((reg(c, gp) - 29716u));
    c.budget -= 3;
    st32((reg(c, s1) + 488u), c.f[0]); CALL(0x001AF5B0u, 0x0036412Cu);
    li(c, v1, 0u + 314u);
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
    c.r[v1].d[0] = c.r[v1].d[0] | 55050ull;
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[0] = reg(c, v1);
    c.f[1] = reg(c, v0);
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[2]);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 11;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x00364C10u);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x003641B0u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00364C28; } }
    }
L_003641B0:;
    li(c, t9, ld32((reg(c, s0) + 1764u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 1760u); VCALL(0x003641C0u);
    c.budget -= 2;
    CALL(0x001AF5B0u, 0x003641C8u);
    li(c, v1, 0u + 314u);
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
    c.r[v1].d[0] = c.r[v1].d[0] | 55050ull;
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[0] = reg(c, v1);
    c.f[1] = reg(c, v0);
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[2]);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 11;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x00364C64u);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00364250u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x00364C8Cu);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00364250u | kUnwind; return true; }
        } else {
            c.budget -= 1;
        }
    }
    li(c, t9, ld32((reg(c, s0) + 1772u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 1768u); VCALL(0x00364260u);
    c.f[12] = ld32((reg(c, gp) - 29712u));
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x00364CB4u);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x003642A0u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x00364CDCu);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x003642A0u | kUnwind; return true; }
        } else {
            c.budget -= 1;
        }
    }
    li(c, t9, ld32((reg(c, s0) + 1780u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 1776u); VCALL(0x003642B0u);
    li(c, v1, ld32((reg(c, s2) + 148u)));
    c.f[2] = ld32((reg(c, s0) + 1776u));
    c.f[1] = ld32((reg(c, s0) + 1768u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[0] = ld32((reg(c, s0) + 1760u));
    st32((reg(c, s8)), reg(c, v0));
    li(c, v0, 0u - 5u);
    li(c, a0, ld32((reg(c, v1) + 4u)));
    st32((reg(c, s7)), c.f[2]);
    st32((reg(c, s6)), c.f[1]);
    st32((sp0 + 640u), c.f[0]);
    ld128((sp0 + 640u) & ~15u, c.r[v1]);
    st128((reg(c, a0) + 176u) & ~15u, c.r[v1]);
    li(c, v1, ld32((reg(c, a0) + 140u)));
    c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
    st32((reg(c, a0) + 140u), reg(c, v0));
    li(c, v0, ld32((reg(c, a0) + 140u)));
    c.r[v0].d[0] = c.r[v0].d[0] | 1ull;
    c.budget -= 20;
    st32((reg(c, a0) + 140u), reg(c, v0)); CALL(0x003189D0u, 0x00364300u);
    c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 4;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x00365BE0u, 0x00364310u);
    li(c, v1, ld32((reg(c, s2) + 148u)));
    ld128((reg(c, s1) + 3680u) & ~15u, c.r[v0]);
    li(c, a0, ld32((reg(c, v1) + 4u)));
    st128((reg(c, a0) + 192u) & ~15u, c.r[v0]);
    li(c, v0, ld32((reg(c, a0) + 140u)));
    c.r[v0].d[0] = c.r[v0].d[0] | 1ull;
    c.budget -= 8;
    st32((reg(c, a0) + 140u), reg(c, v0)); CALL(0x003189D0u, 0x00364330u);
    li(c, v0, ld32((reg(c, s2) + 148u)));
    c.r[a1].sd[0] = sx(0x00520000u);
    li(c, a0, ld32((reg(c, v0))));
    c.budget -= 5;
    li(c, a1, reg(c, a1) + 31472u); CALL(0x001D8D30u, 0x00364344u);
    li(c, v0, ld32((reg(c, s2) + 148u)));
    c.r[a1].sd[0] = sx(0x00520000u);
    li(c, a0, ld32((reg(c, v0))));
    c.budget -= 5;
    li(c, a1, reg(c, a1) + 31536u); CALL(0x001D8D30u, 0x00364358u);
    li(c, v0, ld32((reg(c, s2) + 148u)));
    li(c, a1, ld32((reg(c, s4) + 144u)));
    li(c, a0, ld32((reg(c, v0))));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 7;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x00364374u);
    li(c, v0, ld32((reg(c, s2) + 148u)));
    li(c, a0, ld32((reg(c, v0))));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 44u)));
    c.budget -= 6;
    li(c, a1, 0u + 64u); VCALL(0x0036438Cu);
    li(c, v0, ld32((reg(c, s2) + 148u)));
    li(c, a0, ld32((reg(c, v0))));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 6;
    li(c, a1, 0u + 128u); VCALL(0x003643A4u);
    c.r[v0].sd[0] = sx(0x3DA30000u);
    c.r[a1].sd[0] = sx(0x3F800000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 55050ull;
    li(c, a0, ld32((reg(c, s2) + 148u)));
    li(c, v0, sp0 + 628u);
    st32((sp0 + 624u), reg(c, a1));
    st32((reg(c, v0)), reg(c, a1));
    li(c, s3, reg(c, s3) + 1u);
    li(c, v0, sp0 + 632u);
    li(c, s1, reg(c, s1) + 16u);
    st32((reg(c, v0)), reg(c, a1));
    li(c, s0, reg(c, s0) + 24u);
    li(c, v0, sp0 + 636u);
    st32((reg(c, v0)), reg(c, a1));
    ld128((sp0 + 624u) & ~15u, c.r[a1]);
    c.r[v0].d[0] = c.r[s3].sd[0] < 80ll ? 1ull : 0ull;
    li(c, a0, ld32((reg(c, a0) + 4u)));
    st128((reg(c, a0) + 224u) & ~15u, c.r[a1]);
    st32((reg(c, s2) + 4964u), reg(c, v1));
    c.budget -= 21;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s2, reg(c, s2) + 4u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0036406Cu | kUnwind; return true; } goto L_0036406C; } }
    c.budget -= 2;
    li(c, a0, 0u + 36u); CALL(0x00100590u, 0x00364400u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x00154D40u, 0x00364CF8u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22960u);
            st32((reg(c, s3) + 16u), reg(c, v0));
            st32((reg(c, s3) + 20u), 0u);
            st32((reg(c, s3) + 24u), 0u);
            st32((reg(c, s3) + 28u), 0u);
            st16((reg(c, s3) + 32u), static_cast<std::uint16_t>(0u));
            c.budget -= 9;
            st16((reg(c, s3) + 34u), static_cast<std::uint16_t>(0u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00364408u | kUnwind; return true; }
        }
    }
    li(c, v0, ld32((reg(c, s4) + 60u)));
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
    li(c, v0, ld32((reg(c, v0))));
    li(c, v1, ld32((reg(c, v0) + 20u)));
    li(c, v0, ld32((reg(c, v0) + 24u)));
    li(c, v1, ld32((reg(c, v1) + 24u)));
    c.budget -= 8;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x00153FE0u, 0x00364428u);
    c.r[s2].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = c.r[s4].d[0] + 0ull;
    c.r[s0].d[0] = 0ull + 0ull;
    c.budget -= 3;
    { bool again;
    do {
        c.budget -= 2;
        li(c, a0, 0u + 64u); CALL(0x00100590u, 0x0036443Cu);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[s5].d[0] = c.r[v0].d[0] + 0ull;
            if (!t) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x0014D5C0u, 0x0036444Cu);
                c.budget -= 1;
            }
        }
        st32((reg(c, s1) + 104u), reg(c, s5));
        li(c, v1, ld32((reg(c, s3) + 20u)));
        li(c, a3, reg(c, s2) + 1u);
        li(c, v0, ld32((reg(c, s3) + 24u)));
        c.r[t0].d[0] = 0ull + 0ull;
        li(c, a0, ld32((reg(c, s1) + 104u)));
        li(c, a2, ld32((reg(c, s4) + 96u)));
        li(c, v1, reg(c, v1) + reg(c, s0));
        li(c, v1, ld32((reg(c, v1))));
        c.budget -= 11;
        li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x0014CD50u, 0x0036447Cu);
        li(c, s2, reg(c, s2) + 1u);
        li(c, s1, reg(c, s1) + 4u);
        c.r[v0].d[0] = c.r[s2].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00364434u | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    { const bool t = c.r[s3].d[0] == 0ull;  if (t) { goto L_00364D1C; } }
    li(c, t9, ld32((reg(c, s3) + 16u)));
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 5;
    li(c, a1, 0u + 1u); VCALL(0x003644ACu);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, a0, 0u + 768u);  if (t) { goto L_00364D20; } }
L_003644B8:;
    c.budget -= 2;
    li(c, a1, 0u + 1u); CALL(0x0014E880u, 0x003644C0u);
L_003644C0:;
    st32((reg(c, s4) + 112u), reg(c, s0));
    li(c, v0, ld32((reg(c, s4) + 60u)));
    li(c, v0, ld32((reg(c, v0))));
    li(c, v1, ld32((reg(c, v0) + 20u)));
    li(c, v0, ld32((reg(c, v0) + 24u)));
    li(c, v1, ld32((reg(c, v1) + 20u)));
    li(c, s0, reg(c, v0) + reg(c, v1));
    c.budget -= 9;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0013D0A0u, 0x003644E4u);
    li(c, a0, ld32((reg(c, s4) + 112u)));
    li(c, a2, 0u + 1u);
    c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
    li(c, t9, ld32((reg(c, a0) + 12u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 7;
    c.r[a3].d[0] = c.r[a2].d[0] + 0ull; VCALL(0x00364500u);
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[s0].d[0] = c.r[s4].d[0] + 0ull;
    c.budget -= 2;
    { bool again;
    do {
        li(c, v0, ld32((reg(c, s4) + 112u)));
        li(c, a1, ld32((reg(c, s0) + 104u)));
        li(c, a0, ld32((reg(c, v0))));
        li(c, t9, ld32((reg(c, a0) + 276u)));
        li(c, t9, ld32((reg(c, t9) + 32u)));
        c.budget -= 7;
        c.r[a2].d[0] = c.r[s1].d[0] & 65535ull; VCALL(0x00364524u);
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00364508u | kUnwind; return true; } }
    } while (again); }
    c.r[v0].sd[0] = sx(0x41200000u);
    st32((sp0 + 608u), 0u);
    st32((sp0 + 612u), reg(c, v0));
    li(c, a0, sp0 + 720u);
    c.r[v0].sd[0] = sx(0x42A00000u);
    st32((sp0 + 616u), reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 620u), reg(c, v0));
    ld128((sp0 + 608u) & ~15u, c.r[v0]);
    c.budget -= 11;
    st128((reg(c, s4) + 128u) & ~15u, c.r[v0]); CALL(0x00322CE0u, 0x00364560u);
    c.budget -= 2;
    li(c, a0, sp0 + 496u); CALL(0x00322CE0u, 0x00364568u);
    c.budget -= 2;
    li(c, a0, sp0 + 496u); CALL(0x00322CE0u, 0x00364570u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 720u);
    st32((sp0 + 496u), reg(c, v0));
    c.r[a1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 516u), reg(c, v0));
    li(c, a2, sp0 + 496u);
    c.budget -= 8;
    st32((sp0 + 536u), reg(c, v0)); CALL(0x001063A0u, 0x00364590u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 368u);
    st32((sp0 + 604u), reg(c, v0));
    st32((sp0 + 592u), 0u);
    st32((sp0 + 596u), 0u);
    c.budget -= 7;
    st32((sp0 + 600u), 0u); CALL(0x0017BD90u, 0x003645ACu);
    c.budget -= 2;
    li(c, a0, sp0 + 368u); CALL(0x00198E70u, 0x003645B4u);
    li(c, a0, sp0 + 368u);
    c.budget -= 3;
    li(c, a1, sp0 + 592u); CALL(0x003229D0u, 0x003645C0u);
    li(c, a0, sp0 + 304u);
    li(c, a1, sp0 + 368u);
    c.budget -= 4;
    li(c, a2, sp0 + 720u); CALL(0x00198E10u, 0x003645D0u);
    li(c, a0, sp0 + 720u);
    c.budget -= 3;
    li(c, a1, sp0 + 304u); CALL(0x00159920u, 0x003645DCu);
    ld128((reg(c, s4) + 128u) & ~15u, c.r[v1]);
    ld128((sp0 + 720u) & ~15u, c.r[v0]);
    st128((sp0 + 768u) & ~15u, c.r[v1]);
    li(c, v1, ld32((reg(c, s4) + 112u)));
    li(c, a0, ld32((reg(c, v1) + 4u)));
    st128((reg(c, a0)) & ~15u, c.r[v0]);
    ld128((sp0 + 736u) & ~15u, c.r[v0]);
    st128((reg(c, a0) + 16u) & ~15u, c.r[v0]);
    ld128((sp0 + 752u) & ~15u, c.r[v0]);
    st128((reg(c, a0) + 32u) & ~15u, c.r[v0]);
    ld128((sp0 + 768u) & ~15u, c.r[v0]);
    c.budget -= 13;
    st128((reg(c, a0) + 48u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x00364610u);
    li(c, v0, ld32((reg(c, s4) + 112u)));
    c.r[a1].sd[0] = sx(0x00520000u);
    li(c, a0, ld32((reg(c, v0))));
    c.budget -= 5;
    li(c, a1, reg(c, a1) + 31472u); CALL(0x001D8D30u, 0x00364624u);
    li(c, v0, ld32((reg(c, s4) + 112u)));
    c.r[a1].sd[0] = sx(0x00520000u);
    li(c, a0, ld32((reg(c, v0))));
    c.budget -= 5;
    li(c, a1, reg(c, a1) + 31536u); CALL(0x001D8D30u, 0x00364638u);
    li(c, a0, ld32((reg(c, s4) + 112u)));
    li(c, a1, ld32((reg(c, s4) + 100u)));
    li(c, t9, ld32((reg(c, a0) + 12u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 6;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x00364650u);
    c.budget -= 2;
    li(c, a0, 0u + 64u); CALL(0x00100590u, 0x00364658u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0014D5C0u, 0x00364668u);
        }
    }
    st32((reg(c, s4) + 468u), reg(c, s0));
    li(c, a3, 0u - 1u);
    li(c, v1, ld32((reg(c, s4) + 60u)));
    c.r[t0].d[0] = 0ull + 0ull;
    li(c, a0, ld32((reg(c, s4) + 468u)));
    li(c, v0, ld32((reg(c, v1) + 4u)));
    li(c, a2, ld32((reg(c, v1) + 8u)));
    li(c, v1, ld32((reg(c, v0) + 20u)));
    li(c, v0, ld32((reg(c, v0) + 24u)));
    li(c, v1, ld32((reg(c, v1) + 20u)));
    c.budget -= 12;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x0014CD50u, 0x00364698u);
    c.r[v0].sd[0] = sx(0x00480000u);
    c.r[s0].sd[0] = sx(0x00480000u);
    c.f[20] = ld32((reg(c, v0) - 23460u));
    c.r[s3].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = c.r[s4].d[0] + 0ull;
    li(c, s0, reg(c, s0) - 23520u);
    c.budget -= 6;
    { bool again;
    do {
        c.budget -= 2;
        li(c, a0, 0u + 384u); CALL(0x00100590u, 0x003646B8u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
            if (!t) {
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                c.budget -= 3;
                li(c, a1, 0u + 1u); CALL(0x0014C240u, 0x003646CCu);
                c.budget -= 1;
            }
        }
        st32((reg(c, s1) + 472u), reg(c, s2));
        li(c, s2, ld32((reg(c, s1) + 472u)));
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 20u)));
        c.budget -= 6;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x003646E8u);
        li(c, v0, ld32((reg(c, s4) + 468u)));
        c.f[1] = ld32((reg(c, s0)));
        c.f[0] = ld32((reg(c, s0) + 4u));
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
        st32((reg(c, s2) + 160u), reg(c, v0));
        st32((reg(c, s2) + 32u), c.f[1]);
        st32((reg(c, s2) + 36u), c.f[0]);
        li(c, v0, ld32((reg(c, s4) + 60u)));
        c.f[0] = ld32((reg(c, v0) + 36u));
        c.budget -= 11;
        c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[20]); CALL(0x0014C5F0u, 0x00364714u);
        c.f[1] = ld32((reg(c, s0) + 8u));
        c.f[0] = ld32((reg(c, s0) + 12u));
        st32((reg(c, s2) + 164u), c.f[1]);
        c.budget -= 5;
        { const bool t = c.r[s3].d[0] != 0ull; st32((reg(c, s2) + 168u), c.f[0]);
            if (!t) {
                st32((reg(c, s2) + 172u), 0u);
                c.budget -= 3;
                { const bool t = 0ull == 0ull; st32((reg(c, s2) + 180u), c.f[1]);  if (t) { goto L_00364740; } }
            }
        }
        st32((reg(c, s2) + 180u), 0u);
        st32((reg(c, s2) + 172u), c.f[1]);
        c.budget -= 2;
L_00364740:;
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[0] = ld32((reg(c, s0) + 12u));
        st32((reg(c, s2) + 176u), 0u);
        c.f[12] = reg(c, v0);
        li(c, a0, reg(c, s2) + 192u);
        c.budget -= 7;
        st32((reg(c, s2) + 184u), c.f[0]); CALL(0x0015F010u, 0x0036475Cu);
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 36u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x0036476Cu);
        li(c, s3, reg(c, s3) + 1u);
        li(c, s1, reg(c, s1) + 4u);
        c.r[v1].d[0] = c.r[s3].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 16u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003646B0u | kUnwind; return true; } }
    } while (again); }
    c.r[v1].d[0] = ld16((reg(c, s4)));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    st16((reg(c, s4)), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 160u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 144u) & ~15u, c.r[s8]);
    ld128((sp0 + 128u) & ~15u, c.r[s7]);
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 12;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 800u);  c.pc = to; return true; }
L_003647E4:;
    c.budget -= 2;
    CALL(0x00135C90u, 0x003647ECu);
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(0x0013B1E0u, 0x003647F8u);
    c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 28604u)));
    c.budget -= 4;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].sd[0] = sx(0x00520000u);
        c.r[v1].sd[0] = sx(0x00520000u);
        st32((reg(c, v0) + 31600u), 0u);
        c.r[v0].sd[0] = sx(0x00520000u);
        st32((reg(c, v1) + 31604u), 0u);
        st32((reg(c, v0) + 31608u), 0u);
        c.r[v1].sd[0] = sx(0x3F800000u);
        c.r[v0].sd[0] = sx(0x00520000u);
        st32((reg(c, v0) + 31612u), reg(c, v1));
        li(c, v0, 0u + 1u);
        c.budget -= 12;
        st8((reg(c, gp) - 28604u), static_cast<std::uint8_t>(reg(c, v0)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00364808u | kUnwind; return true; }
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
            c.f[0] = ld32((reg(c, a0) + 31604u));
            c.r[a1].d[0] = c.r[v1].d[0] | 55050ull;
            c.f[1] = reg(c, a1);
            c.r[v1].sd[0] = sx(0x00520000u);
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 9;
            st32((reg(c, v1) + 31604u), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00364824u | kUnwind; return true; }
        }
        c.r[v1].d[0] = c.r[v0].d[0] & 128ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.r[v1].sd[0] = sx(0x00520000u);
            c.r[a0].sd[0] = sx(0x3C230000u);
            c.f[1] = ld32((reg(c, v1) + 31604u));
            c.r[v1].d[0] = c.r[a0].d[0] | 55050ull;
            c.f[0] = reg(c, v1);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            c.r[v1].sd[0] = sx(0x00520000u);
            c.budget -= 10;
            st32((reg(c, v1) + 31604u), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00364830u | kUnwind; return true; }
        }
        c.r[v1].d[0] = c.r[v0].d[0] & 16ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.r[a0].sd[0] = sx(0x00520000u);
            c.r[v1].sd[0] = sx(0x3C230000u);
            c.f[0] = ld32((reg(c, a0) + 31600u));
            c.r[a1].d[0] = c.r[v1].d[0] | 55050ull;
            c.f[1] = reg(c, a1);
            c.r[v1].sd[0] = sx(0x00520000u);
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 9;
            st32((reg(c, v1) + 31600u), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0036483Cu | kUnwind; return true; }
        }
        c.r[v1].d[0] = c.r[v0].d[0] & 64ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.r[v1].sd[0] = sx(0x00520000u);
            c.r[a0].sd[0] = sx(0x3C230000u);
            c.f[1] = ld32((reg(c, v1) + 31600u));
            c.r[v1].d[0] = c.r[a0].d[0] | 55050ull;
            c.f[0] = reg(c, v1);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            c.r[v1].sd[0] = sx(0x00520000u);
            c.budget -= 10;
            st32((reg(c, v1) + 31600u), c.f[0]);
        }
    } else {
        c.r[v1].d[0] = c.r[v0].d[0] & 32ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.f[1] = ld32((reg(c, s4) + 128u));
            c.r[v1].sd[0] = sx(0x3F000000u);
            c.f[0] = reg(c, v1);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 7;
            st32((reg(c, s4) + 128u), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0036487Cu | kUnwind; return true; }
        }
        c.r[v1].d[0] = c.r[v0].d[0] & 128ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.f[1] = ld32((reg(c, s4) + 128u));
            c.r[v1].sd[0] = sx(0x3F000000u);
            c.f[0] = reg(c, v1);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 7;
            st32((reg(c, s4) + 128u), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00364888u | kUnwind; return true; }
        }
        c.r[v1].d[0] = c.r[v0].d[0] & 16ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.f[1] = ld32((reg(c, s4) + 132u));
            c.r[v1].sd[0] = sx(0x3F000000u);
            c.f[0] = reg(c, v1);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 7;
            st32((reg(c, s4) + 132u), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00364894u | kUnwind; return true; }
        }
        c.r[v1].d[0] = c.r[v0].d[0] & 64ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.f[1] = ld32((reg(c, s4) + 132u));
            c.r[v1].sd[0] = sx(0x3F000000u);
            c.f[0] = reg(c, v1);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            st32((reg(c, s4) + 132u), c.f[0]);
            c.budget -= 6;
        }
    }
    c.r[v1].d[0] = c.r[v0].d[0] & 1024ull;
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.f[1] = ld32((reg(c, s4) + 136u));
        c.r[v1].sd[0] = sx(0x3F000000u);
        c.f[0] = reg(c, v1);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 7;
        st32((reg(c, s4) + 136u), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x003648C4u | kUnwind; return true; }
    }
    c.r[v0].d[0] = c.r[v0].d[0] & 2048ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.f[1] = ld32((reg(c, s4) + 136u));
        c.r[v0].sd[0] = sx(0x3F000000u);
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32((reg(c, s4) + 136u), c.f[0]);
        c.budget -= 6;
    }
    c.budget -= 2;
    li(c, a0, sp0 + 656u); CALL(0x00322CE0u, 0x003648F0u);
    c.budget -= 2;
    li(c, a0, sp0 + 432u); CALL(0x00322CE0u, 0x003648F8u);
    c.budget -= 2;
    li(c, a0, sp0 + 432u); CALL(0x00322CE0u, 0x00364900u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 656u);
    st32((sp0 + 432u), reg(c, v0));
    c.r[a1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 452u), reg(c, v0));
    li(c, a2, sp0 + 432u);
    c.budget -= 8;
    st32((sp0 + 472u), reg(c, v0)); CALL(0x001063A0u, 0x00364920u);
    c.budget -= 2;
    li(c, a0, sp0 + 240u); CALL(0x0017BD90u, 0x00364928u);
    c.budget -= 2;
    li(c, a0, sp0 + 240u); CALL(0x00198E70u, 0x00364930u);
    c.r[a1].sd[0] = sx(0x00520000u);
    li(c, a0, sp0 + 240u);
    c.budget -= 4;
    li(c, a1, reg(c, a1) + 31600u); CALL(0x003229D0u, 0x00364940u);
    li(c, a0, sp0 + 176u);
    li(c, a1, sp0 + 240u);
    c.budget -= 4;
    li(c, a2, sp0 + 656u); CALL(0x00198E10u, 0x00364950u);
    li(c, a0, sp0 + 656u);
    c.budget -= 3;
    li(c, a1, sp0 + 176u); CALL(0x00159920u, 0x0036495Cu);
    ld128((reg(c, s4) + 128u) & ~15u, c.r[v1]);
    ld128((sp0 + 656u) & ~15u, c.r[v0]);
    st128((sp0 + 704u) & ~15u, c.r[v1]);
    li(c, v1, ld32((reg(c, s4) + 112u)));
    li(c, a0, ld32((reg(c, v1) + 4u)));
    st128((reg(c, a0)) & ~15u, c.r[v0]);
    ld128((sp0 + 672u) & ~15u, c.r[v0]);
    st128((reg(c, a0) + 16u) & ~15u, c.r[v0]);
    ld128((sp0 + 688u) & ~15u, c.r[v0]);
    st128((reg(c, a0) + 32u) & ~15u, c.r[v0]);
    ld128((sp0 + 704u) & ~15u, c.r[v0]);
    c.budget -= 13;
    st128((reg(c, a0) + 48u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x00364990u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s4].d[0] + 0ull; CALL(0x00364F40u, 0x00364998u);
    c.budget -= 2;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 160u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 144u) & ~15u, c.r[s8]);
    ld128((sp0 + 128u) & ~15u, c.r[s7]);
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 12;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 800u);  c.pc = to; return true; }
L_003649A0:;
    c.budget -= 2;
    CALL(0x00135C90u, 0x003649A8u);
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(0x0013B1E0u, 0x003649B4u);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[v1].d[0] & 32ull;
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        c.f[1] = ld32((reg(c, s4) + 3680u));
        c.r[v0].sd[0] = sx(0x3D4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 8;
        st32((reg(c, s4) + 3680u), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x003649C4u | kUnwind; return true; }
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 128ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.f[1] = ld32((reg(c, s4) + 3680u));
        c.r[v0].sd[0] = sx(0x3D4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.budget -= 8;
        st32((reg(c, s4) + 3680u), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x003649D0u | kUnwind; return true; }
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 16ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.f[1] = ld32((reg(c, s4) + 3684u));
        c.r[v0].sd[0] = sx(0x3D4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 8;
        st32((reg(c, s4) + 3684u), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x003649DCu | kUnwind; return true; }
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 64ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.f[1] = ld32((reg(c, s4) + 3684u));
        c.r[v0].sd[0] = sx(0x3D4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.budget -= 8;
        st32((reg(c, s4) + 3684u), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x003649E8u | kUnwind; return true; }
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 1024ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.f[1] = ld32((reg(c, s4) + 3688u));
        c.r[v0].sd[0] = sx(0x3D4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 8;
        st32((reg(c, s4) + 3688u), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x003649F4u | kUnwind; return true; }
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 2048ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.f[1] = ld32((reg(c, s4) + 3688u));
        c.r[v0].sd[0] = sx(0x3D4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32((reg(c, s4) + 3688u), c.f[0]);
        c.budget -= 7;
    }
    li(c, v1, ld32((reg(c, s4) + 148u)));
    ld128((reg(c, s4) + 3680u) & ~15u, c.r[v0]);
    li(c, a0, ld32((reg(c, v1) + 4u)));
    st128((reg(c, a0) + 192u) & ~15u, c.r[v0]);
    li(c, v0, ld32((reg(c, a0) + 140u)));
    c.r[v0].d[0] = c.r[v0].d[0] | 1ull;
    c.budget -= 8;
    st32((reg(c, a0) + 140u), reg(c, v0)); CALL(0x003189D0u, 0x00364A3Cu);
    c.budget -= 2;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 160u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 144u) & ~15u, c.r[s8]);
    ld128((sp0 + 128u) & ~15u, c.r[s7]);
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 12;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 800u);  c.pc = to; return true; }
L_00364A44:;
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[s0].d[0] = c.r[s4].d[0] + 0ull;
    c.budget -= 2;
    { bool again;
    do {
        li(c, a0, ld32((reg(c, s0) + 148u)));
        li(c, t9, ld32((reg(c, a0) + 12u)));
        li(c, t9, ld32((reg(c, t9) + 28u)));
        c.budget -= 5;
        li(c, a1, ld32((reg(c, s4) + 100u))); VCALL(0x00364A60u);
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 80ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00364A4Cu | kUnwind; return true; } }
    } while (again); }
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[s0].d[0] = c.r[s4].d[0] + 0ull;
    c.budget -= 2;
    { bool again;
    do {
        li(c, a0, ld32((reg(c, s0) + 472u)));
        li(c, t9, ld32((reg(c, a0) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 44u)));
        c.budget -= 5;
        VCALL(0x00364A8Cu);
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00364A78u | kUnwind; return true; } }
    } while (again); }
    li(c, v0, ld32((reg(c, s4) + 112u)));
    li(c, v0, ld32((reg(c, v0))));
    c.budget -= 4;
    li(c, a0, ld32((reg(c, v0) + 256u))); CALL(0x0013EE30u, 0x00364AACu);
    li(c, v1, 0u + 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, a0, ld32((reg(c, s4) + 112u)));
        li(c, t9, ld32((reg(c, a0) + 12u)));
        li(c, t9, ld32((reg(c, t9) + 28u)));
        c.budget -= 5;
        li(c, a1, ld32((reg(c, s4) + 100u))); VCALL(0x00364EFCu);
        c.budget -= 2;
        c.r[v1].d[0] = ld16((reg(c, s4)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00364ABCu | kUnwind; return true; }
    } else {
        c.r[v1].d[0] = ld16((reg(c, s4)));
        c.budget -= 1;
    }
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 3;
    st16((reg(c, s4)), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 160u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 144u) & ~15u, c.r[s8]);
    ld128((sp0 + 128u) & ~15u, c.r[s7]);
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 12;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 800u);  c.pc = to; return true; }
L_00364AC8:;
    c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[s2].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = c.r[s4].d[0] + 0ull;
    c.budget -= 3;
    for (;;) {
        li(c, v0, ld32((reg(c, s1) + 148u)));
        li(c, a0, ld32((reg(c, v0))));
        li(c, t9, ld32((reg(c, a0) + 276u)));
        li(c, t9, ld32((reg(c, t9) + 28u)));
        c.budget -= 6;
        VCALL(0x00364AECu);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            c.r[s0].d[0] = 0ull + 0ull;
        } else {
            li(c, s2, reg(c, s2) + 1u);
            c.r[v0].d[0] = c.r[s2].sd[0] < 80ll ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u); if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00364AD4u | kUnwind; return true; } continue; } }
            c.budget -= 1;
        }
        break;
    }
    c.r[s2].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = c.r[s4].d[0] + 0ull;
    c.budget -= 2;
    for (;;) {
        li(c, v0, ld32((reg(c, s1) + 472u)));
        li(c, a0, ld32((reg(c, v0) + 12u)));
        li(c, t9, ld32((reg(c, a0) + 16u)));
        li(c, t9, ld32((reg(c, t9) + 24u)));
        c.budget -= 6;
        VCALL(0x00364B30u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            c.r[s0].d[0] = 0ull + 0ull;
        } else {
            li(c, s2, reg(c, s2) + 1u);
            c.r[v0].d[0] = c.r[s2].sd[0] < 2ll ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u); if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00364B18u | kUnwind; return true; } continue; } }
        }
        break;
    }
    li(c, v0, ld32((reg(c, s4) + 112u)));
    li(c, a0, ld32((reg(c, v0))));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 6;
    VCALL(0x00364B68u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.r[s0].d[0] = 0ull + 0ull;
        c.budget -= 1;
    }
    c.budget -= 2;
    if (c.r[s0].d[0] == 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 160u));
        c.budget -= 1;
        c.f[20] = ld32((sp0));
        ld128((sp0 + 144u) & ~15u, c.r[s8]);
        ld128((sp0 + 128u) & ~15u, c.r[s7]);
        ld128((sp0 + 112u) & ~15u, c.r[s6]);
        ld128((sp0 + 96u) & ~15u, c.r[s5]);
        ld128((sp0 + 80u) & ~15u, c.r[s4]);
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 12;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 800u);  c.pc = to; return true; }
    }
    li(c, v0, ld32((reg(c, s4) + 60u)));
    li(c, v0, ld32((reg(c, v0) + 12u)));
    c.budget -= 4;
    li(c, a0, ld32((reg(c, v0) + 560u))); CALL(0x00321A30u, 0x00364B8Cu);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s4].d[0] + 0ull; CALL(0x00365590u, 0x00364B94u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s4].d[0] + 0ull; CALL(0x00136940u, 0x00364B9Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 160u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 144u) & ~15u, c.r[s8]);
    ld128((sp0 + 128u) & ~15u, c.r[s7]);
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 12;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 800u);  c.pc = to; return true; }
L_00364C28:;
    c.r[v0].sd[0] = sx(0x40C90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[13] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x00364C3Cu);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003641B0u | kUnwind; return true; } goto L_003641B0; } }
L_00364D1C:;
    li(c, a0, 0u + 768u);
    c.budget -= 1;
L_00364D20:;
    c.budget -= 2;
    CALL(0x00100590u, 0x00364D28u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003644C0u | kUnwind; return true; } goto L_003644C0; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[a0].d[0] = c.r[s0].d[0] + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003644B8u | kUnwind; return true; } goto L_003644B8; } }
}

// FUN_00364F40: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11D2A0, 13EE30, 3189D0, 365BE0; 10 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00364F40(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 208u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x42C80000u);
    st64((sp0 + 160u), c.r[ra].d[0]);
    c.f[0] = reg(c, v0);
    st128((sp0 + 144u) & ~15u, c.r[s8]);
    st128((sp0 + 128u) & ~15u, c.r[s7]);
    st128((sp0 + 112u) & ~15u, c.r[s6]);
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    li(c, v1, ld32((reg(c, a0) + 60u)));
    c.f[1] = ld32((reg(c, v1) + 28u));
    c.r[v0].d[0] = ld8((reg(c, v1) + 32u));
    c.budget -= 23;
    { const bool t = c.r[v0].d[0] != 0ull; c.f[21] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        if (t) {
            c.r[v0].sd[0] = sx(0x00510000u);
            c.r[v1].sd[0] = sx(0x3B230000u);
            c.f[1] = ld32((reg(c, s5) + 4960u));
            c.r[v1].d[0] = c.r[v1].d[0] | 55050ull;
            c.f[2] = ld32((reg(c, v0) + 5904u));
            c.f[0] = 0u;
            c.f[3] = reg(c, v1);
            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[2]);
            c.budget -= 11;
            st32((reg(c, s5) + 4960u), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00364F9Cu | kUnwind; return true; }
        }
    }
    c.f[1] = ld32((reg(c, s5) + 4960u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 7;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        st32((reg(c, s5) + 4960u), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00364FB8u | kUnwind; return true; }
    }
    c.r[v0].sd[0] = sx(0x00510000u);
    li(c, v1, ld32((reg(c, s5) + 60u)));
    c.f[3] = ld32((reg(c, v0) + 5904u));
    c.f[2] = ld32((reg(c, s5) + 4960u));
    c.f[1] = ld32((reg(c, v1) + 28u));
    c.r[v0].sd[0] = sx(0x00480000u);
    c.f[0] = ld32((reg(c, v0) - 23488u));
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
    c.budget -= 10;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; c.f[20] = fp::ee::mul(c.fcr31, c.f[2], c.f[3]);  if (t) { goto L_0036516C; } }
    c.r[v0].d[0] = ld8((reg(c, v1) + 32u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0036516C; } }
L_00364FEC:;
    c.r[v0].d[0] = ld8((reg(c, v1) + 32u));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[s1].d[0] = 0ull + 0ull;
        c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
        c.budget -= 2;
        { bool again;
        do {
            li(c, v0, ld32((reg(c, s0) + 472u)));
            c.budget -= 3;
            li(c, a0, ld32((reg(c, v0) + 12u))); CALL(0x0013EE30u, 0x0036500Cu);
            li(c, v1, 0u + 1u);
            c.budget -= 3;
            if (c.r[v0].d[0] != c.r[v1].d[0]) {
                li(c, a0, ld32((reg(c, s0) + 472u)));
                li(c, t9, ld32((reg(c, a0) + 8u)));
                li(c, t9, ld32((reg(c, t9) + 40u)));
                c.budget -= 5;
                VCALL(0x00365188u);
                c.budget -= 2;
                { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00365018u | kUnwind; return true; } goto L_00365018; } }
            }
L_00365018:;
            li(c, s1, reg(c, s1) + 1u);
            c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
            c.budget -= 4;
            again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00365000u | kUnwind; return true; } }
        } while (again); }
        c.budget -= 2;
    } else {
        c.r[s1].d[0] = 0ull + 0ull;
        c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
        c.budget -= 2;
        { bool again;
        do {
            li(c, v0, ld32((reg(c, s0) + 472u)));
            c.budget -= 3;
            li(c, a0, ld32((reg(c, v0) + 12u))); CALL(0x0013EE30u, 0x00365044u);
            li(c, v1, 0u + 1u);
            c.budget -= 3;
            if (c.r[v0].d[0] == c.r[v1].d[0]) {
                li(c, a0, ld32((reg(c, s0) + 472u)));
                li(c, t9, ld32((reg(c, a0) + 8u)));
                li(c, t9, ld32((reg(c, t9) + 44u)));
                c.budget -= 5;
                VCALL(0x003651A4u);
                c.budget -= 2;
                { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00365050u | kUnwind; return true; } goto L_00365050; } }
            }
L_00365050:;
            li(c, s1, reg(c, s1) + 1u);
            c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
            c.budget -= 4;
            again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00365038u | kUnwind; return true; } }
        } while (again); }
    }
    c.r[s3].d[0] = 0ull + 0ull;
    c.r[s2].d[0] = c.r[s5].d[0] + 0ull;
    c.r[s1].d[0] = c.r[s5].d[0] + 0ull;
    c.r[s0].d[0] = c.r[s5].d[0] + 0ull;
    li(c, s6, sp0 + 196u);
    li(c, s7, sp0 + 200u);
    li(c, s8, sp0 + 204u);
    c.budget -= 7;
L_0036507C:;
    c.budget -= 2;
    if (c.r[s4].d[0] == 0ull) {
        li(c, v0, ld32((reg(c, s2) + 148u)));
        li(c, v0, ld32((reg(c, v0))));
        c.budget -= 4;
        li(c, a0, ld32((reg(c, v0) + 256u))); CALL(0x0013EE30u, 0x00365094u);
        li(c, v1, 0u + 1u);
        c.budget -= 3;
        if (c.r[v0].d[0] == c.r[v1].d[0]) {
            li(c, a0, ld32((reg(c, s2) + 148u)));
            li(c, t9, ld32((reg(c, a0) + 12u)));
            li(c, t9, ld32((reg(c, t9) + 28u)));
            c.budget -= 5;
            li(c, a1, ld32((reg(c, s5) + 100u))); VCALL(0x003650B4u);
            c.budget -= 2;
        }
    } else {
        li(c, v0, ld32((reg(c, s2) + 148u)));
        li(c, v0, ld32((reg(c, v0))));
        c.budget -= 4;
        li(c, a0, ld32((reg(c, v0) + 256u))); CALL(0x0013EE30u, 0x003650D0u);
        li(c, v1, 0u + 1u);
        c.budget -= 3;
        if (c.r[v0].d[0] != c.r[v1].d[0]) {
            li(c, a0, ld32((reg(c, s2) + 148u)));
            li(c, a1, ld32((reg(c, s5) + 100u)));
            li(c, t9, ld32((reg(c, a0) + 12u)));
            li(c, t9, ld32((reg(c, t9) + 24u)));
            c.budget -= 6;
            c.r[a2].d[0] = 0ull + 0ull; VCALL(0x003650F4u);
            c.budget -= 1;
        }
    }
    li(c, v0, ld32((reg(c, s2) + 148u)));
    li(c, v0, ld32((reg(c, v0))));
    c.budget -= 4;
    li(c, a0, ld32((reg(c, v0) + 256u))); CALL(0x0013EE30u, 0x00365108u);
    li(c, v1, 0u + 1u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_003651B0; } }
    c.budget -= 1;
L_00365118:;
    li(c, s3, reg(c, s3) + 1u);
    c.r[v1].d[0] = c.r[s3].sd[0] < 80ll ? 1ull : 0ull;
    li(c, s2, reg(c, s2) + 4u);
    li(c, s1, reg(c, s1) + 16u);
    c.budget -= 6;
    { const bool t = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 24u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0036507Cu | kUnwind; return true; } goto L_0036507C; } }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 160u));
    ld128((sp0 + 144u) & ~15u, c.r[s8]);
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 128u) & ~15u, c.r[s7]);
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 15;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 208u);  c.pc = to; return true; }
L_0036516C:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[s4].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00364FECu | kUnwind; return true; } goto L_00364FEC; } }
L_003651B0:;
    li(c, t9, ld32((reg(c, s0) + 1764u)));
    c.f[0] = ld32((reg(c, s1) + 480u));
    li(c, a0, reg(c, s0) + 1760u);
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 6;
    c.f[22] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]); VCALL(0x003651C8u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[12] = fp::ee::add(c.fcr31, c.f[22], c.f[0]);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x00365434u);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00365208u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x0036545Cu);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00365208u | kUnwind; return true; }
        } else {
            c.budget -= 1;
        }
    }
    li(c, t9, ld32((reg(c, s0) + 1764u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 1760u); VCALL(0x00365218u);
    li(c, t9, ld32((reg(c, s0) + 1772u)));
    c.f[0] = ld32((reg(c, s1) + 484u));
    li(c, a0, reg(c, s0) + 1768u);
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 6;
    c.f[22] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]); VCALL(0x00365230u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[12] = fp::ee::add(c.fcr31, c.f[22], c.f[0]);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x00365484u);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00365270u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x003654ACu);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00365270u | kUnwind; return true; }
        } else {
            c.budget -= 1;
        }
    }
    li(c, t9, ld32((reg(c, s0) + 1772u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 1768u); VCALL(0x00365280u);
    li(c, t9, ld32((reg(c, s0) + 1780u)));
    c.f[0] = ld32((reg(c, s1) + 488u));
    li(c, a0, reg(c, s0) + 1776u);
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 6;
    c.f[22] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]); VCALL(0x00365298u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[12] = fp::ee::add(c.fcr31, c.f[22], c.f[0]);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x003654D4u);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x003652D8u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0xC0490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[13] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x003654FCu);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x003652D8u | kUnwind; return true; }
        } else {
            c.budget -= 1;
        }
    }
    li(c, t9, ld32((reg(c, s0) + 1780u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 1776u); VCALL(0x003652E8u);
    li(c, v1, ld32((reg(c, s2) + 148u)));
    c.f[2] = ld32((reg(c, s0) + 1776u));
    c.f[1] = ld32((reg(c, s0) + 1768u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[0] = ld32((reg(c, s0) + 1760u));
    st32((reg(c, s8)), reg(c, v0));
    li(c, v0, 0u - 5u);
    li(c, a0, ld32((reg(c, v1) + 4u)));
    st32((reg(c, s7)), c.f[2]);
    st32((reg(c, s6)), c.f[1]);
    st32((sp0 + 192u), c.f[0]);
    ld128((sp0 + 192u) & ~15u, c.r[v1]);
    st128((reg(c, a0) + 176u) & ~15u, c.r[v1]);
    li(c, v1, ld32((reg(c, a0) + 140u)));
    c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
    st32((reg(c, a0) + 140u), reg(c, v0));
    li(c, v0, ld32((reg(c, a0) + 140u)));
    c.r[v0].d[0] = c.r[v0].d[0] | 1ull;
    c.budget -= 20;
    st32((reg(c, a0) + 140u), reg(c, v0)); CALL(0x003189D0u, 0x00365338u);
    c.r[v0].sd[0] = sx(0x428C0000u);
    c.f[3] = reg(c, v0);
    c.f[4] = ld32((reg(c, s1) + 3684u));
    c.r[v0].sd[0] = sx(0x3EE60000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 26214ull;
    c.f[2] = 0u;
    c.r[v0].sd[0] = sx(0x41700000u);
    c.f[5] = ld32((reg(c, s2) + 4964u));
    c.f[0] = reg(c, v0);
    c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[4]);
    c.f[1] = reg(c, v1);
    c.f[4] = fp::ee::msub(c.fcr31, c.facc, c.f[5], c.f[20]);
    c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
    st32((reg(c, s1) + 3684u), c.f[4]);
    c.f[0] = ld32((reg(c, s1) + 3688u));
    c.f[2] = ld32((reg(c, s1) + 3684u));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[3]);
    c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[1], c.f[0]);
    c.f[0] = c.f[0] ^ fp::kSign;
    fpu_compare(c, fp::key(c.f[2]) < fp::key(c.f[0]));
    c.budget -= 22;
    if (!(!(c.fcr31 & kFpuCondition))) {
        c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
        c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
        c.budget -= 4;
        li(c, a2, 0u + 1u); CALL(0x00365BE0u, 0x003653A0u);
    }
    li(c, v1, ld32((reg(c, s2) + 148u)));
    ld128((reg(c, s1) + 3680u) & ~15u, c.r[v0]);
    li(c, a0, ld32((reg(c, v1) + 4u)));
    st128((reg(c, a0) + 192u) & ~15u, c.r[v0]);
    li(c, v0, ld32((reg(c, a0) + 140u)));
    c.r[v0].d[0] = c.r[v0].d[0] | 1ull;
    c.budget -= 8;
    st32((reg(c, a0) + 140u), reg(c, v0)); CALL(0x003189D0u, 0x003653C0u);
    c.r[v1].sd[0] = sx(0x41200000u);
    c.r[a0].sd[0] = sx(0x3F800000u);
    c.f[1] = reg(c, v1);
    c.f[0] = ld32((reg(c, s1) + 3688u));
    c.f[1] = fp::ee::sub(c.fcr31, c.f[21], c.f[1]);
    c.f[2] = reg(c, a0);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 9;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[1] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        c.r[v1].sd[0] = sx(0x40A00000u);
        c.f[0] = reg(c, v1);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 7;
        if (!(!(c.fcr31 & kFpuCondition))) {
            c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 7;
            c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]);
            li(c, v1, sp0 + 188u);
            st32((reg(c, v1)), c.f[2]);
            c.r[a0].sd[0] = sx(0x3F800000u);
            li(c, v1, sp0 + 180u);
            st32((sp0 + 176u), reg(c, a0));
            st32((reg(c, v1)), reg(c, a0));
            li(c, v1, sp0 + 184u);
            st32((reg(c, v1)), reg(c, a0));
            li(c, v1, ld32((reg(c, s2) + 148u)));
            ld128((sp0 + 176u) & ~15u, c.r[a0]);
            li(c, v1, ld32((reg(c, v1) + 4u)));
            c.budget -= 13;
            { const bool t = 0ull == 0ull; st128((reg(c, v1) + 224u) & ~15u, c.r[a0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00365118u | kUnwind; return true; } goto L_00365118; } }
        }
        c.f[2] = 0u;
        c.budget -= 2;
    }
    li(c, v1, sp0 + 188u);
    st32((reg(c, v1)), c.f[2]);
    c.r[a0].sd[0] = sx(0x3F800000u);
    li(c, v1, sp0 + 180u);
    st32((sp0 + 176u), reg(c, a0));
    st32((reg(c, v1)), reg(c, a0));
    li(c, v1, sp0 + 184u);
    st32((reg(c, v1)), reg(c, a0));
    li(c, v1, ld32((reg(c, s2) + 148u)));
    ld128((sp0 + 176u) & ~15u, c.r[a0]);
    li(c, v1, ld32((reg(c, v1) + 4u)));
    c.budget -= 13;
    { const bool t = 0ull == 0ull; st128((reg(c, v1) + 224u) & ~15u, c.r[a0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00365118u | kUnwind; return true; } goto L_00365118; } }
}

// FUN_00365BE0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1AF5B0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00365BE0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0] + 0ull;
    st32((sp0 + 4u), c.f[21]);
    c.r[s0].d[0] = c.r[a2].d[0] + 0ull;
    c.budget -= 11;
    st32((sp0), c.f[20]); CALL(0x001AF5B0u, 0x00365C0Cu);
    li(c, v1, 0u + 200u);
    mmi::divu(c, 0, reg(c, v0), reg(c, v1));
    c.r[v1].d[0] = c.hi.d[0];
    c.r[v0].d[0] = c.r[v1].sd[0] < 100ll ? 1ull : 0ull;
    c.budget -= 6;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x42480000u);
        c.f[21] = reg(c, v0);
        c.budget -= 4;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00365C60u | kUnwind; return true; }
    } else {
        c.r[v0].d[0] = c.r[v1].sd[0] < 150ll ? 1ull : 0ull;
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x42810000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
            c.f[21] = reg(c, v0);
            c.budget -= 5;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00365C60u | kUnwind; return true; }
        } else {
            li(c, v1, reg(c, v1) - 150u);
            c.r[v0].sd[0] = sx(0x3DCC0000u);
            c.f[0] = reg(c, v1);
            c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
            c.f[2] = reg(c, v0);
            c.f[3] = fp::cvt_s_w(c.f[0]);
            c.r[v0].sd[0] = sx(0x42AA0000u);
            c.f[1] = reg(c, v0);
            c.f[0] = 0u;
            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            c.f[21] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]);
            c.budget -= 12;
        }
    }
    c.budget -= 2;
    CALL(0x001AF5B0u, 0x00365C68u);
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
    c.r[a0].sd[0] = sx(0x428C0000u);
    c.f[1] = reg(c, v1);
    c.r[a1].sd[0] = sx(0x41A00000u);
    c.f[0] = reg(c, a0);
    c.f[6] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    c.r[v1].sd[0] = sx(0x3F1C0000u);
    c.r[a2].d[0] = c.r[v1].d[0] | 10486ull;
    c.r[a0].sd[0] = sx(0x40000000u);
    c.r[v1].sd[0] = sx(0x3F000000u);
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
            c.r[v1].sd[0] = sx(0x41700000u);
            c.r[a0].d[0] = c.r[a0].d[0] | 26214ull;
            c.f[0] = reg(c, v1);
            c.f[1] = reg(c, a0);
            c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
            c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[1], c.f[5]);
            c.budget -= 8;
            c.r[a0].sd[0] = sx(0x3F800000u);
            li(c, v1, reg(c, s1) << 4);
            st32((sp0 + 80u), c.f[20]);
            st32((sp0 + 92u), reg(c, a0));
            st32((sp0 + 84u), c.f[0]);
            li(c, v1, reg(c, s2) + reg(c, v1));
            st32((sp0 + 88u), c.f[21]);
            ld128((sp0 + 80u) & ~15u, c.r[a0]);
            c.budget -= 10;
            st128((reg(c, v1) + 3680u) & ~15u, c.r[a0]);
            c.r[ra].d[0] = ld64((sp0 + 64u));
            c.f[21] = ld32((sp0 + 4u));
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            c.f[20] = ld32((sp0));
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 8;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
        }
    }
    c.budget -= 2;
    CALL(0x001AF5B0u, 0x00365D68u);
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
    c.r[a0].sd[0] = sx(0x428C0000u);
    c.f[1] = reg(c, v1);
    c.r[a1].sd[0] = sx(0x41700000u);
    c.f[0] = reg(c, a0);
    c.f[6] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    c.r[v1].sd[0] = sx(0x3EE60000u);
    c.r[a2].d[0] = c.r[v1].d[0] | 26214ull;
    c.r[a0].sd[0] = sx(0x40000000u);
    c.r[v1].sd[0] = sx(0x3F000000u);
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
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00365D14u | kUnwind; return true; }
    c.r[a0].sd[0] = sx(0x3F800000u);
    li(c, v1, reg(c, s1) << 4);
    st32((sp0 + 80u), c.f[20]);
    st32((sp0 + 92u), reg(c, a0));
    st32((sp0 + 84u), c.f[0]);
    li(c, v1, reg(c, s2) + reg(c, v1));
    st32((sp0 + 88u), c.f[21]);
    ld128((sp0 + 80u) & ~15u, c.r[a0]);
    c.budget -= 10;
    st128((reg(c, v1) + 3680u) & ~15u, c.r[a0]);
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 8;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
}
