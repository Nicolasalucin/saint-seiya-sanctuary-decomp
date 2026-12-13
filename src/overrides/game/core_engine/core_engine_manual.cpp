// Modulo core_engine: funciones a mano. Lo incluye overrides_manual.cpp; rango de direcciones y evidencia en config/modules.csv.

// FUN_00102B80: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 102450, 1026F0, 102860, 102900, 103260, 103AA0, 103F90. Evidencia: traduccion. Confianza: baja.
bool vec_func_00102B80(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
L_00102B80:;
    li(c, sp, reg(c, sp) - 944u); sp0 = reg(c, sp);
    st64((sp0 + 144u), c.r[ra].d[0]);
    li(c, a3, sp0 + 240u);
    st128((sp0 + 128u) & ~15u, c.r[s8]);
    st128((sp0 + 112u) & ~15u, c.r[s7]);
    st128((sp0 + 96u) & ~15u, c.r[s6]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    c.r[s6].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    li(c, s5, sp0 + 184u);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    li(c, t0, reg(c, s4) + 32u);
    st128((sp0) & ~15u, c.r[s0]);
    li(c, a2, 0u + 21u);
    li(c, v0, ld32((reg(c, a1))));
    st32((sp0 + 176u), reg(c, v0));
    li(c, v0, ld32((reg(c, a1) + 4u)));
    st32((sp0 + 180u), reg(c, v0));
    li(c, v0, ld32((reg(c, a1) + 8u)));
    st32((reg(c, s5)), reg(c, v0));
    li(c, v0, ld32((reg(c, a1) + 12u)));
    st32((sp0 + 188u), reg(c, v0));
    li(c, v0, ld32((reg(c, a1) + 16u)));
    st32((sp0 + 192u), reg(c, v0));
    c.f[0] = ld32((reg(c, a1) + 20u));
    st32((sp0 + 196u), c.f[0]);
    li(c, v0, ld32((reg(c, a0))));
    st32((sp0 + 208u), reg(c, v0));
    c.budget -= 32;
L_00102C00:;
    li(c, v0, ld32((reg(c, a0) + 4u)));
    st32((sp0 + 212u), reg(c, v0));
    li(c, v0, ld32((reg(c, a0) + 8u)));
    st32((sp0 + 216u), reg(c, v0));
    li(c, v0, ld32((reg(c, a0) + 12u)));
    st32((sp0 + 220u), reg(c, v0));
    li(c, v0, ld32((reg(c, a0) + 16u)));
    st32((sp0 + 224u), reg(c, v0));
    li(c, v0, ld32((reg(c, a0) + 20u)));
    st32((sp0 + 228u), reg(c, v0));
    li(c, v0, ld32((reg(c, a0) + 24u)));
    st32((sp0 + 232u), reg(c, v0));
    li(c, v0, ld32((reg(c, a0) + 28u)));
    st32((sp0 + 236u), reg(c, v0));
    c.budget -= 14;
L_00102C38:;
    ld128((reg(c, t0)) & ~15u, c.r[v1]);
    c.budget -= 1;
L_00102C3C:;
    li(c, a2, reg(c, a2) - 1u);
    ld128((reg(c, t0) + 16u) & ~15u, c.r[v0]);
    st128((reg(c, a3)) & ~15u, c.r[v1]);
    li(c, t0, reg(c, t0) + 32u);
    st128((reg(c, a3) + 16u) & ~15u, c.r[v0]);
    c.budget -= 7;
    { const bool t = c.r[a2].sd[0] > 0; li(c, a3, reg(c, a3) + 32u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00102C38u | kUnwind; return true; } goto L_00102C38; } }
    li(c, v0, ld32((sp0 + 184u)));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = ld8((reg(c, v0)));
        c.budget -= 3;
        c.r[v0].d[0] = c.r[v0].d[0] & 31ull;
    } else {
        c.r[v0].d[0] = 0ull + 0ull;
        c.budget -= 1;
    }
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    li(c, s7, sp0 + 164u);
    li(c, s8, sp0 + 168u);
    c.budget -= 3;
L_00102C80:;
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    c.r[at].d[0] = c.r[v0].d[0] < static_cast<std::uint64_t>(16ll) ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[at].d[0] == 0ull) {
        c.budget -= 2;
        CALL(0x001026F0u, 0x00102DF0u);
        c.budget -= 2;
        li(c, v0, ld32((reg(c, s5))));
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 944u);  c.pc = to; return true; }
    }
    c.r[v1].sd[0] = sx(0x00410000u);
    li(c, v0, reg(c, v0) << 2);
    li(c, v1, reg(c, v1) - 29744u);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v0, ld32((reg(c, v0))));
    c.budget -= 7;
    { const std::uint32_t tt = reg(c, v0); c.pc = tt; switch (tt) { case 0x00102B80u: goto L_00102B80; case 0x00102C00u: goto L_00102C00; case 0x00102C38u: goto L_00102C38; case 0x00102C3Cu: goto L_00102C3C; case 0x00102C80u: goto L_00102C80; case 0x00102CACu: goto L_00102CAC; case 0x00102CFCu: goto L_00102CFC; case 0x00102D08u: goto L_00102D08; case 0x00102D18u: goto L_00102D18; case 0x00102D28u: goto L_00102D28; case 0x00102D38u: goto L_00102D38; case 0x00102D44u: goto L_00102D44; case 0x00102D50u: goto L_00102D50; case 0x00102D78u: goto L_00102D78; case 0x00102D94u: goto L_00102D94; case 0x00102DD4u: goto L_00102DD4; case 0x00102DE0u: goto L_00102DE0; case 0x00102DE8u: goto L_00102DE8; case 0x00102DF0u: goto L_00102DF0; case 0x00102DF8u: goto L_00102DF8; case 0x00102E2Cu: goto L_00102E2C; default: break; } return tail(c, tt, depth); }
L_00102CAC:;
    li(c, v0, ld32((reg(c, s5))));
    c.r[a2].d[0] = ld8((reg(c, v0) + 2u));
    li(c, a0, reg(c, v0) + 5u);
    c.r[v1].d[0] = ld8((reg(c, v0) + 3u));
    c.r[a1].d[0] = ld8((reg(c, v0) + 1u));
    li(c, a2, reg(c, a2) << 8);
    li(c, v1, reg(c, v1) << 16);
    c.r[v0].d[0] = ld8((reg(c, v0) + 4u));
    c.r[a1].d[0] = c.r[a1].d[0] | c.r[a2].d[0];
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a1].d[0];
    li(c, v0, reg(c, v0) << 24);
    c.r[v0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    c.budget -= 14;
    { const bool t = c.r[v0].d[0] == 0ull; st32((sp0 + 928u), reg(c, v0));
        if (!t) {
            c.budget -= 2;
            st32((sp0 + 928u), reg(c, v0));
        } else {
            c.r[v0].d[0] = 0ull + 0ull;
            st32((sp0 + 928u), reg(c, v0));
            c.budget -= 2;
        }
    }
    c.budget -= 2;
    li(c, a1, sp0 + 932u); CALL(0x00102860u, 0x00102CFCu);
L_00102CFC:;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, sp0 + 936u); CALL(0x00102900u, 0x00102D08u);
L_00102D08:;
    li(c, a0, ld32((reg(c, s4))));
    li(c, a1, ld32((sp0 + 928u)));
    c.budget -= 4;
    c.r[a2].d[0] = c.r[s6].d[0] + 0ull; CALL(0x00102450u, 0x00102D18u);
L_00102D18:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, v0, ld32((reg(c, s5))));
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 944u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    li(c, a0, sp0 + 176u);
    c.budget -= 2;
    CALL(0x00103AA0u, 0x00102DE0u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = c.r[v0].d[0] & 255ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00102C80u | kUnwind; return true; } goto L_00102C80; } }
L_00102D28:;
    li(c, v0, ld32((reg(c, s5))));
    li(c, a1, sp0 + 160u);
    c.budget -= 4;
    li(c, a0, reg(c, v0) + 1u); CALL(0x00102860u, 0x00102D38u);
L_00102D38:;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s7].d[0] + 0ull; CALL(0x00102860u, 0x00102D44u);
L_00102D44:;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s8].d[0] + 0ull; CALL(0x00102900u, 0x00102D50u);
L_00102D50:;
    li(c, v1, sp0 + 172u);
    st32((reg(c, v1)), reg(c, v0));
    c.r[v0].d[0] = c.r[v1].d[0] + 0ull;
    li(c, s2, ld32((reg(c, s4))));
    li(c, s1, ld32((reg(c, v0))));
    li(c, v0, ld32((sp0 + 160u)));
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 9;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = 0ull + 0ull;  if (t) { goto L_00102DF8; } }
    c.r[v0].d[0] = 0ull + 0ull;
    c.budget -= 1;
L_00102D78:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00102DD4; } }
    li(c, s0, ld32((reg(c, s5))));
    c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 5;
    c.r[a2].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00103260u, 0x00102D94u);
L_00102D94:;
    li(c, a2, ld32((reg(c, s4) + 24u)));
    c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
    li(c, v1, ld32((reg(c, s8))));
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    li(c, v0, ld32((reg(c, s4) + 4u)));
    li(c, v1, reg(c, a2) + reg(c, v1));
    st32((reg(c, v1)), reg(c, v0));
    li(c, v0, ld32((reg(c, s4))));
    st32((reg(c, v1) + 4u), reg(c, v0));
    li(c, v0, ld32((reg(c, s4) + 8u)));
    st32((reg(c, v1) + 8u), reg(c, v0));
    st32((reg(c, v1) + 20u), reg(c, s0));
    li(c, v1, ld32((reg(c, s3))));
    li(c, v0, ld32((reg(c, s7))));
    c.budget -= 16;
    li(c, a2, reg(c, v1) + reg(c, v0)); CALL(0x00103F90u, 0x00102DD4u);
L_00102DD4:;
    li(c, a0, sp0 + 176u);
    c.budget -= 1;
    c.budget -= 2;
    CALL(0x00103AA0u, 0x00102DE0u);
L_00102DE0:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = c.r[v0].d[0] & 255ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00102C80u | kUnwind; return true; } goto L_00102C80; } }
L_00102DE8:;
    c.budget -= 2;
    CALL(0x001026F0u, 0x00102DF0u);
L_00102DF0:;
    c.budget -= 2;
    li(c, v0, ld32((reg(c, s5))));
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 944u);  c.pc = to; return true; }
L_00102DF8:;
    c.r[a3].d[0] = ld8((reg(c, s1) + 1u));
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    c.r[v1].d[0] = ld8((reg(c, s1) + 2u));
    li(c, a2, sp0 + 920u);
    c.r[v0].d[0] = ld8((reg(c, s1) + 3u));
    c.r[a1].d[0] = ld8((reg(c, s1)));
    li(c, a3, reg(c, a3) << 8);
    li(c, v1, reg(c, v1) << 16);
    li(c, v0, reg(c, v0) << 24);
    c.r[a1].d[0] = c.r[a1].d[0] | c.r[a3].d[0];
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a1].d[0];
    c.budget -= 13;
    c.r[a1].d[0] = c.r[v0].d[0] | c.r[v1].d[0]; CALL(0x00102450u, 0x00102E2Cu);
L_00102E2C:;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
    c.budget -= 4;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        { const bool t = 0ull == 0ull; li(c, v0, 0u + 1u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00102D78u | kUnwind; return true; } goto L_00102D78; } }
    }
    li(c, v0, ld32((sp0 + 160u)));
    li(c, s0, reg(c, s0) + 1u);
    c.r[v0].d[0] = c.r[s0].d[0] < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00102DF8u | kUnwind; return true; } goto L_00102DF8; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00102D78u | kUnwind; return true; } goto L_00102D78; } }
}

// FUN_001030F0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1026F0, 102900, 103AA0. Evidencia: traduccion. Confianza: baja.
bool vec_func_001030F0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
L_001030F0:;
    for (;;) {
        li(c, sp, reg(c, sp) - 816u); sp0 = reg(c, sp);
        li(c, a2, 0u + 21u);
        st64((sp0 + 48u), c.r[ra].d[0]);
        li(c, a3, sp0 + 128u);
        c.budget -= 4;
L_00103100:;
        for (;;) {
            st128((sp0 + 32u) & ~15u, c.r[s2]);
            st128((sp0 + 16u) & ~15u, c.r[s1]);
            c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
            st128((sp0) & ~15u, c.r[s0]);
            li(c, s1, sp0 + 72u);
            li(c, v0, ld32((reg(c, a1))));
            li(c, s0, sp0 + 120u);
            li(c, t0, reg(c, s2) + 32u);
            st32((sp0 + 64u), reg(c, v0));
            li(c, v0, ld32((reg(c, a1) + 4u)));
            st32((sp0 + 68u), reg(c, v0));
            li(c, v0, ld32((reg(c, a1) + 8u)));
            st32((reg(c, s1)), reg(c, v0));
            li(c, v0, ld32((reg(c, a1) + 12u)));
            st32((sp0 + 76u), reg(c, v0));
            li(c, v0, ld32((reg(c, a1) + 16u)));
            st32((sp0 + 80u), reg(c, v0));
            c.f[0] = ld32((reg(c, a1) + 20u));
            st32((sp0 + 84u), c.f[0]);
            li(c, v0, ld32((reg(c, a0))));
            st32((sp0 + 96u), reg(c, v0));
            li(c, v0, ld32((reg(c, a0) + 4u)));
            st32((sp0 + 100u), reg(c, v0));
            li(c, v0, ld32((reg(c, a0) + 8u)));
            st32((sp0 + 104u), reg(c, v0));
            li(c, v0, ld32((reg(c, a0) + 12u)));
            st32((sp0 + 108u), reg(c, v0));
            li(c, v0, ld32((reg(c, a0) + 16u)));
            st32((sp0 + 112u), reg(c, v0));
            li(c, v0, ld32((reg(c, a0) + 20u)));
            st32((sp0 + 116u), reg(c, v0));
            li(c, v0, ld32((reg(c, a0) + 24u)));
            st32((reg(c, s0)), reg(c, v0));
            li(c, v0, ld32((reg(c, a0) + 28u)));
            st32((sp0 + 124u), reg(c, v0));
            c.budget -= 35;
L_0010318C:;
            for (;;) {
                ld128((reg(c, t0)) & ~15u, c.r[v1]);
                li(c, a2, reg(c, a2) - 1u);
                ld128((reg(c, t0) + 16u) & ~15u, c.r[v0]);
                st128((reg(c, a3)) & ~15u, c.r[v1]);
                li(c, t0, reg(c, t0) + 32u);
                st128((reg(c, a3) + 16u) & ~15u, c.r[v0]);
                c.budget -= 8;
                { const bool t = c.r[a2].sd[0] > 0; li(c, a3, reg(c, a3) + 32u); if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0010318Cu | kUnwind; return true; } continue; } }
                li(c, v0, ld32((sp0 + 72u)));
                c.budget -= 3;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[v0].d[0] = ld8((reg(c, v0)));
                    c.budget -= 3;
                    c.r[v0].d[0] = c.r[v0].d[0] & 31ull;
                } else {
                    c.r[v0].d[0] = 0ull + 0ull;
                    c.budget -= 1;
                }
                c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                c.budget -= 1;
L_001031CC:;
                for (;;) {
                    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                    c.r[at].d[0] = c.r[v0].d[0] < static_cast<std::uint64_t>(16ll) ? 1ull : 0ull;
                    c.budget -= 4;
                    if (c.r[at].d[0] != 0ull) {
                        c.r[v1].sd[0] = sx(0x00410000u);
                        li(c, v0, reg(c, v0) << 2);
                        li(c, v1, reg(c, v1) - 29600u);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        li(c, v0, ld32((reg(c, v0))));
                        c.budget -= 7;
                        { const std::uint32_t tt = reg(c, v0); c.pc = tt; switch (tt) { case 0x001030F0u: goto L_001030F0; case 0x00103100u: goto L_00103100; case 0x0010318Cu: goto L_0010318C; case 0x001031CCu: goto L_001031CC; case 0x001031F8u: goto L_001031F8; case 0x00103200u: goto L_00103200; case 0x00103210u: goto L_00103210; case 0x00103238u: goto L_00103238; case 0x00103240u: goto L_00103240; default: break; } return tail(c, tt, depth); }
                    }
L_001031F8:;
                    c.budget -= 2;
                    CALL(0x001026F0u, 0x00103200u);
L_00103200:;
                    li(c, v0, ld32((reg(c, s1))));
                    li(c, a1, sp0 + 812u);
                    c.budget -= 4;
                    li(c, a0, reg(c, v0) + 1u); CALL(0x00102900u, 0x00103210u);
L_00103210:;
                    li(c, v1, ld32((reg(c, s0))));
                    li(c, v0, ld32((sp0 + 812u)));
                    li(c, v0, reg(c, v1) + reg(c, v0));
                    li(c, v1, ld32((reg(c, v0) + 4u)));
                    st32((reg(c, s2)), reg(c, v1));
                    li(c, v1, ld32((reg(c, v0))));
                    st32((reg(c, s2) + 4u), reg(c, v1));
                    st32((reg(c, s2) + 8u), 0u);
                    c.budget -= 10;
                    st32((reg(c, s2) + 12u), reg(c, v0));
                    break;
L_00103238:;
                    c.budget -= 2;
                    li(c, a0, sp0 + 64u); CALL(0x00103AA0u, 0x00103240u);
L_00103240:;
                    c.budget -= 2;
                    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x001031CCu | kUnwind; return true; }
                }
                break;
            }
            break;
        }
        break;
    }
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 816u);  c.pc = to; return true; }
}

// FUN_00103260: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1026F0, 102860, 102900, 103DB0, 104100, 1041C0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00103260(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
L_00103260:;
    li(c, sp, reg(c, sp) - 304u); sp0 = reg(c, sp);
    st64((sp0 + 144u), c.r[ra].d[0]);
    st128((sp0 + 128u) & ~15u, c.r[s8]);
    st128((sp0 + 112u) & ~15u, c.r[s7]);
    st128((sp0 + 96u) & ~15u, c.r[s6]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    c.r[s6].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.budget -= 14;
L_00103298:;
    li(c, a1, ld32((reg(c, s3) + 8u)));
    c.budget -= 3;
    { const bool t = c.r[a1].d[0] != 0ull;  if (t) { goto L_001039B8; } }
    c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull; CALL(0x001041C0u, 0x001032B0u);
L_001032B0:;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull; CALL(0x00103DB0u, 0x001032BCu);
L_001032BC:;
    li(c, v0, ld32((reg(c, s3) + 4u)));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        CALL(0x001026F0u, 0x001032D0u);
    }
L_001032D0:;
    c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull; CALL(0x00104100u, 0x001032DCu);
L_001032DC:;
    li(c, a1, ld32((reg(c, s3) + 8u)));
    c.r[v1].d[0] = 0ull < c.r[a1].d[0] ? 1ull : 0ull;
    c.r[v1].d[0] = c.r[v1].d[0] ^ 1ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00103298u | kUnwind; return true; } goto L_00103298; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[s0].d[0] = ld8((reg(c, a1)));  if (t) { goto L_001039BC; } }
L_001032F8:;
    li(c, a0, reg(c, a1) + 1u);
    c.budget -= 3;
    li(c, a1, sp0 + 300u); CALL(0x00102900u, 0x00103304u);
L_00103304:;
    li(c, a0, ld32((reg(c, s3) + 8u)));
    li(c, v1, ld32((sp0 + 300u)));
    li(c, v1, reg(c, a0) + reg(c, v1));
    c.budget -= 5;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, v1));  if (t) { goto L_001039A4; } }
L_00103318:;
    li(c, a0, reg(c, a1) + 1u);
    c.budget -= 3;
    li(c, a1, sp0 + 296u); CALL(0x00102900u, 0x00103324u);
L_00103324:;
    c.r[a3].d[0] = ld8((reg(c, v0) + 1u));
    c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
    c.r[v1].d[0] = ld8((reg(c, v0) + 2u));
    li(c, a1, 0u - 1u);
    c.r[a2].d[0] = ld8((reg(c, v0)));
    li(c, t0, ld32((reg(c, s4) + 24u)));
    li(c, a0, ld32((sp0 + 296u)));
    li(c, a3, reg(c, a3) << 8);
    li(c, v1, reg(c, v1) << 16);
    c.r[v0].d[0] = ld8((reg(c, v0) + 3u));
    c.r[a2].d[0] = c.r[a2].d[0] | c.r[a3].d[0];
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a2].d[0];
    li(c, v0, reg(c, v0) << 24);
    c.r[v0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    c.budget -= 16;
    { const std::uint32_t tt = reg(c, v0); li(c, a0, reg(c, t0) + reg(c, a0)); if (!jal(c, tt, 0x00103364u, depth)) return true; }
L_00103364:;
    li(c, v1, reg(c, s1) + 4u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, v1));  if (t) { goto L_001039A4; } }
L_00103370:;
    li(c, a0, reg(c, a1) + 1u);
    c.r[s1].d[0] = c.r[s0].d[0] & 64ull;
    c.budget -= 4;
    li(c, a1, sp0 + 292u); CALL(0x00102900u, 0x00103380u);
L_00103380:;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, sp0 + 288u); CALL(0x00102900u, 0x0010338Cu);
L_0010338C:;
    c.r[a2].d[0] = ld8((reg(c, v0) + 1u));
    li(c, v1, reg(c, v0) + 4u);
    st32((sp0 + 160u), reg(c, v1));
    c.r[a0].d[0] = ld8((reg(c, v0) + 2u));
    c.r[v1].d[0] = ld8((reg(c, v0) + 3u));
    c.r[a1].d[0] = ld8((reg(c, v0)));
    li(c, a2, reg(c, a2) << 8);
    li(c, a0, reg(c, a0) << 16);
    li(c, v1, reg(c, v1) << 24);
    c.r[a1].d[0] = c.r[a1].d[0] | c.r[a2].d[0];
    c.r[a0].d[0] = c.r[a0].d[0] | c.r[a1].d[0];
    c.budget -= 13;
    { const bool t = c.r[s1].d[0] == 0ull; c.r[s8].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
        if (!t) {
            li(c, v1, ld32((sp0 + 292u)));
            li(c, v1, reg(c, v1) << 4);
            li(c, v1, reg(c, s4) + reg(c, v1));
            ld128((reg(c, v1) + 32u) & ~15u, c.r[v1]);
            c.r[v1].d[0] = c.r[v1].d[0] << 56;
            c.budget -= 7;
            c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[v1].sd[0] >> 56);
        } else {
            li(c, a0, ld32((reg(c, s4) + 24u)));
            li(c, v1, ld32((sp0 + 292u)));
            li(c, v1, reg(c, a0) + reg(c, v1));
            c.r[v1].sd[0] = static_cast<std::int8_t>(ld8((reg(c, v1))));
            c.budget -= 4;
        }
    }
    c.budget -= 2;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_001039E8; } }
    li(c, v1, ld32((sp0 + 160u)));
    c.budget -= 1;
L_001033F8:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, v1));  if (t) { goto L_001039A4; } }
L_00103400:;
    li(c, a0, reg(c, a1) + 1u);
    c.r[s2].d[0] = c.r[s0].d[0] & 32ull;
    c.budget -= 4;
    li(c, a1, sp0 + 284u); CALL(0x00102900u, 0x00103410u);
L_00103410:;
    c.r[a1].d[0] = ld8((reg(c, v0) + 1u));
    li(c, s1, reg(c, v0) + 4u);
    c.r[v1].d[0] = ld8((reg(c, v0) + 2u));
    c.r[a0].d[0] = ld8((reg(c, v0)));
    li(c, a1, reg(c, a1) << 8);
    li(c, v1, reg(c, v1) << 16);
    c.r[v0].d[0] = ld8((reg(c, v0) + 3u));
    c.r[a0].d[0] = c.r[a0].d[0] | c.r[a1].d[0];
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    li(c, v0, reg(c, v0) << 24);
    c.budget -= 12;
    { const bool t = c.r[s2].d[0] == 0ull; c.r[a2].d[0] = c.r[v0].d[0] | c.r[v1].d[0];  if (t) { goto L_0010345C; } }
    li(c, v0, ld32((sp0 + 284u)));
    li(c, v0, reg(c, v0) << 4);
    li(c, v0, reg(c, s4) + reg(c, v0));
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v0]);
    c.r[a0].d[0] = c.r[v0].d[0] << 32;
    c.budget -= 7;
    c.r[a0].d[0] = static_cast<std::uint64_t>(c.r[a0].sd[0] >> 32);
    c.budget -= 2;
    { const std::uint32_t tt = reg(c, a2); li(c, a1, 0u - 1u); if (!jal(c, tt, 0x00103474u, depth)) return true; }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, s1));  if (t) { goto L_001039A4; } }
L_0010343C:;
    c.r[a2].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    c.budget -= 1;
    li(c, v0, ld32((sp0 + 284u)));
    li(c, v0, reg(c, v0) << 4);
    li(c, v0, reg(c, s4) + reg(c, v0));
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v0]);
    c.r[a0].d[0] = c.r[v0].d[0] << 32;
    c.budget -= 7;
    c.r[a0].d[0] = static_cast<std::uint64_t>(c.r[a0].sd[0] >> 32);
    c.budget -= 2;
    { const std::uint32_t tt = reg(c, a2); li(c, a1, 0u - 1u); if (!jal(c, tt, 0x00103474u, depth)) return true; }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, s1));  if (t) { goto L_001039A4; } }
L_0010345C:;
    li(c, v1, ld32((reg(c, s4) + 24u)));
    li(c, v0, ld32((sp0 + 284u)));
    li(c, v0, reg(c, v1) + reg(c, v0));
    li(c, a0, ld32((reg(c, v0))));
    c.budget -= 4;
    c.budget -= 2;
    { const std::uint32_t tt = reg(c, a2); li(c, a1, 0u - 1u); if (!jal(c, tt, 0x00103474u, depth)) return true; }
L_00103474:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, s1));  if (t) { goto L_001039A4; } }
L_0010347C:;
    li(c, a0, reg(c, a1) + 1u);
    c.budget -= 3;
    li(c, a1, sp0 + 280u); CALL(0x00102900u, 0x00103488u);
L_00103488:;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, sp0 + 276u); CALL(0x00102860u, 0x00103494u);
L_00103494:;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, sp0 + 272u); CALL(0x00102860u, 0x001034A0u);
L_001034A0:;
    c.r[t0].d[0] = ld8((reg(c, v0) + 1u));
    li(c, s7, reg(c, v0) + 4u);
    c.r[v1].d[0] = ld8((reg(c, v0)));
    c.r[a3].d[0] = ld8((reg(c, v0) + 2u));
    c.r[a2].d[0] = ld8((reg(c, v0) + 3u));
    li(c, a1, ld32((reg(c, s4) + 24u)));
    li(c, a0, ld32((sp0 + 280u)));
    li(c, t0, reg(c, t0) << 8);
    li(c, s2, ld32((sp0 + 276u)));
    c.r[t0].d[0] = c.r[v1].d[0] | c.r[t0].d[0];
    li(c, v1, ld32((sp0 + 272u)));
    li(c, a3, reg(c, a3) << 16);
    c.r[a3].d[0] = c.r[a3].d[0] | c.r[t0].d[0];
    li(c, a2, reg(c, a2) << 24);
    c.r[s5].d[0] = c.r[a2].d[0] | c.r[a3].d[0];
    li(c, a0, reg(c, a1) + reg(c, a0));
    mmi::mult(c, 0, reg(c, s2), reg(c, v1));
    c.r[v1].d[0] = c.lo.d[0];
    c.budget -= 19;
    { const bool t = c.r[s2].d[0] != 0ull; li(c, s1, reg(c, a0) + reg(c, v1));  if (t) { goto L_00103A04; } }
L_001034EC:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, s7));  if (t) { goto L_001039A4; } }
L_001034F4:;
    li(c, a0, reg(c, a1) + 1u);
    c.r[s2].d[0] = c.r[s0].d[0] & 32ull;
    c.budget -= 4;
    li(c, a1, sp0 + 268u); CALL(0x00102900u, 0x00103504u);
L_00103504:;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, sp0 + 264u); CALL(0x00102900u, 0x00103510u);
L_00103510:;
    c.r[a1].d[0] = ld8((reg(c, v0) + 1u));
    li(c, s1, reg(c, v0) + 4u);
    c.r[v1].d[0] = ld8((reg(c, v0) + 2u));
    c.r[a0].d[0] = ld8((reg(c, v0)));
    li(c, a1, reg(c, a1) << 8);
    li(c, v1, reg(c, v1) << 16);
    c.r[v0].d[0] = ld8((reg(c, v0) + 3u));
    c.r[a0].d[0] = c.r[a0].d[0] | c.r[a1].d[0];
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    li(c, v0, reg(c, v0) << 24);
    c.budget -= 12;
    { const bool t = c.r[s2].d[0] == 0ull; c.r[a2].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
        if (!t) {
            li(c, v0, ld32((sp0 + 268u)));
            li(c, v0, reg(c, v0) << 4);
            li(c, v0, reg(c, s4) + reg(c, v0));
            ld128((reg(c, v0) + 32u) & ~15u, c.r[v0]);
            c.r[v1].d[0] = c.r[v0].d[0] << 32;
            c.budget -= 7;
            c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[v1].sd[0] >> 32);
        } else {
            li(c, v1, ld32((reg(c, s4) + 24u)));
            li(c, v0, ld32((sp0 + 268u)));
            li(c, v0, reg(c, v1) + reg(c, v0));
            li(c, v1, ld32((reg(c, v0))));
            c.budget -= 4;
        }
    }
    li(c, v0, ld32((sp0 + 264u)));
    c.r[a1].d[0] = 0ull + 0ull;
    c.budget -= 4;
    { const std::uint32_t tt = reg(c, a2); li(c, a0, reg(c, v1) + reg(c, v0)); if (!jal(c, tt, 0x0010357Cu, depth)) return true; }
L_0010357C:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, s1));  if (t) { goto L_001039A4; } }
L_00103584:;
    li(c, a0, reg(c, a1) + 1u);
    c.r[s2].d[0] = c.r[s0].d[0] & 32ull;
    c.budget -= 4;
    li(c, a1, sp0 + 260u); CALL(0x00102900u, 0x00103594u);
L_00103594:;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, sp0 + 256u); CALL(0x00102900u, 0x001035A0u);
L_001035A0:;
    c.r[a1].d[0] = ld8((reg(c, v0) + 1u));
    li(c, s1, reg(c, v0) + 4u);
    c.r[v1].d[0] = ld8((reg(c, v0) + 2u));
    c.r[a0].d[0] = ld8((reg(c, v0)));
    li(c, a1, reg(c, a1) << 8);
    li(c, v1, reg(c, v1) << 16);
    c.r[v0].d[0] = ld8((reg(c, v0) + 3u));
    c.r[a0].d[0] = c.r[a0].d[0] | c.r[a1].d[0];
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    li(c, v0, reg(c, v0) << 24);
    c.budget -= 12;
    { const bool t = c.r[s2].d[0] == 0ull; c.r[a2].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
        if (!t) {
            li(c, v0, ld32((sp0 + 260u)));
            li(c, v0, reg(c, v0) << 4);
            li(c, v0, reg(c, s4) + reg(c, v0));
            ld128((reg(c, v0) + 32u) & ~15u, c.r[v0]);
            c.r[v1].d[0] = c.r[v0].d[0] << 32;
            c.budget -= 7;
            c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[v1].sd[0] >> 32);
        } else {
            li(c, v1, ld32((reg(c, s4) + 24u)));
            li(c, v0, ld32((sp0 + 260u)));
            li(c, v0, reg(c, v1) + reg(c, v0));
            li(c, v1, ld32((reg(c, v0))));
            c.budget -= 4;
        }
    }
    li(c, v0, ld32((sp0 + 256u)));
    c.budget -= 1;
L_00103600:;
    li(c, a1, 0u - 1u);
    c.budget -= 3;
    { const std::uint32_t tt = reg(c, a2); li(c, a0, reg(c, v1) + reg(c, v0)); if (!jal(c, tt, 0x0010360Cu, depth)) return true; }
L_0010360C:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, s1));  if (t) { goto L_001039A4; } }
L_00103614:;
    li(c, a0, reg(c, a1) + 1u);
    c.r[s2].d[0] = c.r[s0].d[0] & 32ull;
    c.budget -= 4;
    li(c, a1, sp0 + 252u); CALL(0x00102900u, 0x00103624u);
L_00103624:;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, sp0 + 248u); CALL(0x00102900u, 0x00103630u);
L_00103630:;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, sp0 + 244u); CALL(0x00102900u, 0x0010363Cu);
L_0010363C:;
    c.r[a3].d[0] = ld8((reg(c, v0) + 1u));
    c.r[a0].d[0] = c.r[s0].d[0] & 64ull;
    c.r[a1].d[0] = ld8((reg(c, v0) + 2u));
    li(c, s1, reg(c, v0) + 4u);
    c.r[v1].d[0] = ld8((reg(c, v0) + 3u));
    c.r[a2].d[0] = ld8((reg(c, v0)));
    li(c, a3, reg(c, a3) << 8);
    li(c, a1, reg(c, a1) << 16);
    li(c, v1, reg(c, v1) << 24);
    c.r[a2].d[0] = c.r[a2].d[0] | c.r[a3].d[0];
    c.r[a1].d[0] = c.r[a1].d[0] | c.r[a2].d[0];
    c.budget -= 13;
    { const bool t = c.r[a0].d[0] == 0ull; c.r[v1].d[0] = c.r[v1].d[0] | c.r[a1].d[0];
        if (!t) {
            li(c, a0, ld32((sp0 + 252u)));
            li(c, a0, reg(c, a0) << 4);
            li(c, a0, reg(c, s4) + reg(c, a0));
            ld128((reg(c, a0) + 32u) & ~15u, c.r[a0]);
            c.r[a0].d[0] = c.r[a0].d[0] << 56;
            c.budget -= 7;
            c.r[a0].d[0] = static_cast<std::uint64_t>(c.r[a0].sd[0] >> 56);
        } else {
            li(c, a1, ld32((reg(c, s4) + 24u)));
            li(c, a0, ld32((sp0 + 252u)));
            li(c, a0, reg(c, a1) + reg(c, a0));
            c.r[a0].sd[0] = static_cast<std::int8_t>(ld8((reg(c, a0))));
            c.budget -= 4;
        }
    }
    c.budget -= 2;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        if (c.r[s2].d[0] != 0ull) {
            li(c, v0, ld32((sp0 + 248u)));
            li(c, v0, reg(c, v0) << 4);
            li(c, v0, reg(c, s4) + reg(c, v0));
            ld128((reg(c, v0) + 32u) & ~15u, c.r[v0]);
            c.r[a0].d[0] = c.r[v0].d[0] << 32;
            c.budget -= 7;
            c.r[a0].d[0] = static_cast<std::uint64_t>(c.r[a0].sd[0] >> 32);
        } else {
            li(c, a0, ld32((reg(c, s4) + 24u)));
            li(c, v0, ld32((sp0 + 248u)));
            li(c, v0, reg(c, a0) + reg(c, v0));
            li(c, a0, ld32((reg(c, v0))));
            c.budget -= 4;
        }
        li(c, v0, ld32((sp0 + 244u)));
        li(c, a1, 0u - 1u);
        c.budget -= 4;
        { const std::uint32_t tt = reg(c, v1); li(c, a0, reg(c, a0) + reg(c, v0)); if (!jal(c, tt, 0x001036E8u, depth)) return true; }
    }
L_001036E8:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, s1));  if (t) { goto L_001039A4; } }
L_001036F0:;
    li(c, a0, reg(c, a1) + 1u);
    c.r[s1].d[0] = c.r[s0].d[0] & 32ull;
    c.budget -= 4;
    li(c, a1, sp0 + 240u); CALL(0x00102900u, 0x00103700u);
L_00103700:;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, sp0 + 236u); CALL(0x00102900u, 0x0010370Cu);
L_0010370C:;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, sp0 + 232u); CALL(0x00102860u, 0x00103718u);
L_00103718:;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, sp0 + 228u); CALL(0x00102860u, 0x00103724u);
L_00103724:;
    c.r[a2].d[0] = ld8((reg(c, v0) + 1u));
    li(c, s7, reg(c, v0) + 4u);
    c.r[a0].d[0] = ld8((reg(c, v0) + 2u));
    c.r[v1].d[0] = ld8((reg(c, v0) + 3u));
    c.r[a1].d[0] = ld8((reg(c, v0)));
    li(c, a2, reg(c, a2) << 8);
    li(c, a0, reg(c, a0) << 16);
    li(c, v1, reg(c, v1) << 24);
    c.r[a1].d[0] = c.r[a1].d[0] | c.r[a2].d[0];
    c.r[a0].d[0] = c.r[a0].d[0] | c.r[a1].d[0];
    c.budget -= 12;
    { const bool t = c.r[s1].d[0] == 0ull; c.r[s5].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
        if (!t) {
            li(c, a0, ld32((sp0 + 240u)));
            li(c, v1, ld32((sp0 + 236u)));
            li(c, a0, reg(c, a0) << 4);
            li(c, a0, reg(c, s4) + reg(c, a0));
            ld128((reg(c, a0) + 32u) & ~15u, c.r[a0]);
            c.r[a0].d[0] = c.r[a0].d[0] << 32;
            c.r[a0].d[0] = static_cast<std::uint64_t>(c.r[a0].sd[0] >> 32);
            c.budget -= 9;
            li(c, s1, reg(c, a0) + reg(c, v1));
        } else {
            li(c, a1, ld32((reg(c, s4) + 24u)));
            li(c, a0, ld32((sp0 + 240u)));
            li(c, v1, ld32((sp0 + 236u)));
            li(c, a0, reg(c, a1) + reg(c, a0));
            li(c, a0, ld32((reg(c, a0))));
            li(c, s1, reg(c, a0) + reg(c, v1));
            c.budget -= 6;
        }
    }
    li(c, s2, ld32((sp0 + 232u)));
    li(c, v1, ld32((sp0 + 228u)));
    mmi::mult(c, 0, reg(c, s2), reg(c, v1));
    c.r[v1].d[0] = c.lo.d[0];
    c.budget -= 5;
    { const bool t = c.r[s2].d[0] != 0ull; li(c, s1, reg(c, s1) + reg(c, v1));  if (t) { goto L_00103A2C; } }
L_001037A4:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, s7));  if (t) { goto L_001039A4; } }
L_001037AC:;
    li(c, a0, reg(c, a1) + 1u);
    c.r[s2].d[0] = c.r[s0].d[0] & 32ull;
    c.budget -= 4;
    li(c, a1, sp0 + 224u); CALL(0x00102900u, 0x001037BCu);
L_001037BC:;
    c.r[a1].d[0] = ld8((reg(c, v0) + 1u));
    li(c, s1, reg(c, v0) + 4u);
    c.r[v1].d[0] = ld8((reg(c, v0) + 2u));
    c.r[a0].d[0] = ld8((reg(c, v0)));
    li(c, a1, reg(c, a1) << 8);
    li(c, v1, reg(c, v1) << 16);
    c.r[v0].d[0] = ld8((reg(c, v0) + 3u));
    c.r[a0].d[0] = c.r[a0].d[0] | c.r[a1].d[0];
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    li(c, v0, reg(c, v0) << 24);
    c.budget -= 12;
    { const bool t = c.r[s2].d[0] == 0ull; c.r[a1].d[0] = c.r[v0].d[0] | c.r[v1].d[0];  if (t) { goto L_00103808; } }
    li(c, v0, ld32((sp0 + 224u)));
    li(c, v0, reg(c, v0) << 4);
    li(c, v0, reg(c, s4) + reg(c, v0));
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v0]);
    c.r[a0].d[0] = c.r[v0].d[0] << 32;
    c.budget -= 5;
L_00103800:;
    c.budget -= 2;
    c.r[a0].d[0] = static_cast<std::uint64_t>(c.r[a0].sd[0] >> 32);
    c.budget -= 2;
    { const std::uint32_t tt = reg(c, a1); if (!jal(c, tt, 0x00103820u, depth)) return true; }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, s1));  if (t) { goto L_001039A4; } }
L_00103808:;
    li(c, v1, ld32((reg(c, s4) + 24u)));
    li(c, v0, ld32((sp0 + 224u)));
    li(c, v0, reg(c, v1) + reg(c, v0));
    li(c, a0, ld32((reg(c, v0))));
    c.budget -= 4;
    c.budget -= 2;
    { const std::uint32_t tt = reg(c, a1); if (!jal(c, tt, 0x00103820u, depth)) return true; }
L_00103820:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, s1));  if (t) { goto L_001039A4; } }
L_00103828:;
    li(c, a0, reg(c, a1) + 1u);
    c.r[s2].d[0] = c.r[s0].d[0] & 32ull;
    c.budget -= 4;
    li(c, a1, sp0 + 220u); CALL(0x00102900u, 0x00103838u);
L_00103838:;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, sp0 + 216u); CALL(0x00102900u, 0x00103844u);
L_00103844:;
    c.r[a3].d[0] = ld8((reg(c, v0) + 1u));
    c.r[a0].d[0] = c.r[s0].d[0] & 64ull;
    c.r[a1].d[0] = ld8((reg(c, v0) + 2u));
    li(c, s1, reg(c, v0) + 4u);
    c.r[v1].d[0] = ld8((reg(c, v0) + 3u));
    c.r[a2].d[0] = ld8((reg(c, v0)));
    li(c, a3, reg(c, a3) << 8);
    li(c, a1, reg(c, a1) << 16);
    li(c, v1, reg(c, v1) << 24);
    c.r[a2].d[0] = c.r[a2].d[0] | c.r[a3].d[0];
    c.r[a1].d[0] = c.r[a1].d[0] | c.r[a2].d[0];
    c.budget -= 13;
    { const bool t = c.r[a0].d[0] == 0ull; c.r[v1].d[0] = c.r[v1].d[0] | c.r[a1].d[0];  if (t) { goto L_00103894; } }
    li(c, a0, ld32((sp0 + 220u)));
    li(c, a0, reg(c, a0) << 4);
    c.budget -= 2;
L_00103880:;
    li(c, a0, reg(c, s4) + reg(c, a0));
    ld128((reg(c, a0) + 32u) & ~15u, c.r[a0]);
    c.r[a0].d[0] = c.r[a0].d[0] << 56;
    c.budget -= 5;
    { const bool t = 0ull == 0ull; c.r[a0].d[0] = static_cast<std::uint64_t>(c.r[a0].sd[0] >> 56);  if (t) { goto L_001038A4; } }
L_00103894:;
    li(c, a1, ld32((reg(c, s4) + 24u)));
    li(c, a0, ld32((sp0 + 220u)));
    li(c, a0, reg(c, a1) + reg(c, a0));
    c.r[a0].sd[0] = static_cast<std::int8_t>(ld8((reg(c, a0))));
    c.budget -= 4;
L_001038A4:;
    c.budget -= 2;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        if (c.r[s2].d[0] != 0ull) {
            li(c, v0, ld32((sp0 + 216u)));
            li(c, v0, reg(c, v0) << 4);
            li(c, v0, reg(c, s4) + reg(c, v0));
            ld128((reg(c, v0) + 32u) & ~15u, c.r[v0]);
            c.r[a0].d[0] = c.r[v0].d[0] << 32;
            c.budget -= 7;
            c.r[a0].d[0] = static_cast<std::uint64_t>(c.r[a0].sd[0] >> 32);
        } else {
            li(c, a0, ld32((reg(c, s4) + 24u)));
            li(c, v0, ld32((sp0 + 216u)));
            li(c, v0, reg(c, a0) + reg(c, v0));
            li(c, a0, ld32((reg(c, v0))));
            c.budget -= 4;
        }
        c.budget -= 2;
        { const std::uint32_t tt = reg(c, v1); if (!jal(c, tt, 0x001038E8u, depth)) return true; }
    }
L_001038E8:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, s1));  if (t) { goto L_001039A4; } }
L_001038F0:;
    c.budget -= 2;
    if (c.r[s6].d[0] == c.r[a1].d[0]) {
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 304u);  c.pc = to; return true; }
    }
    li(c, a0, reg(c, a1) + 5u);
    c.budget -= 3;
    li(c, a1, sp0 + 208u); CALL(0x00102860u, 0x00103904u);
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, sp0 + 204u); CALL(0x00102900u, 0x00103910u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, v0));  if (t) { goto L_001039A4; } }
L_00103900:;
    li(c, a1, sp0 + 208u);
    c.budget -= 1;
L_00103904:;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, sp0 + 204u); CALL(0x00102900u, 0x00103910u);
L_00103910:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, v0));  if (t) { goto L_001039A4; } }
L_00103918:;
    li(c, a0, reg(c, a1) + 1u);
    c.budget -= 3;
    li(c, a1, sp0 + 200u); CALL(0x00102900u, 0x00103924u);
L_00103924:;
    li(c, a0, ld32((reg(c, s4) + 24u)));
    li(c, v1, ld32((sp0 + 200u)));
    li(c, v1, reg(c, a0) + reg(c, v1));
    li(c, a2, ld32((reg(c, v1) + 8u)));
    c.budget -= 6;
    { const bool t = c.r[a2].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;  if (t) { goto L_00103A58; } }
    li(c, a0, ld32((reg(c, v1))));
    li(c, v1, ld32((reg(c, s4) + 4u)));
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_00103A54; } }
    c.budget -= 2;
    { const std::uint32_t tt = reg(c, a2); li(c, a1, 0u - 1u); if (!jal(c, tt, 0x00103954u, depth)) return true; }
L_00103954:;
    c.budget -= 2;
    st32((reg(c, s3) + 8u), reg(c, s1));
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v1].d[0] = c.r[s0].d[0] & 128ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001039A8u | kUnwind; return true; } goto L_001039A8; } }
L_0010395C:;
    c.budget -= 2;
    if (c.r[s6].d[0] == c.r[a1].d[0]) {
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 304u);  c.pc = to; return true; }
    }
    li(c, a0, reg(c, a1) + 1u);
    c.budget -= 3;
    li(c, a1, sp0 + 196u); CALL(0x00102860u, 0x00103970u);
L_00103970:;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, sp0 + 192u); CALL(0x00102860u, 0x0010397Cu);
L_0010397C:;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, sp0 + 188u); CALL(0x00102900u, 0x00103988u);
L_00103988:;
    li(c, v1, ld32((sp0 + 196u)));
    li(c, v1, reg(c, v1) << 2);
    li(c, v1, reg(c, v0) + reg(c, v1));
    c.budget -= 5;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, v1));  if (t) { goto L_001039A4; } }
L_0010399C:;
    c.budget -= 2;
    CALL(0x001026F0u, 0x001039A4u);
L_001039A4:;
    c.r[v1].d[0] = c.r[s0].d[0] & 128ull;
    c.budget -= 1;
L_001039A8:;
    c.budget -= 2;
    { const bool t = c.r[v1].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00103298u | kUnwind; return true; } goto L_00103298; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), 0u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00103298u | kUnwind; return true; } goto L_00103298; } }
L_001039B8:;
    c.r[s0].d[0] = ld8((reg(c, a1)));
    c.budget -= 1;
L_001039BC:;
    c.r[v1].d[0] = c.r[s0].d[0] & 31ull;
    c.r[at].d[0] = c.r[v1].d[0] < static_cast<std::uint64_t>(16ll) ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[at].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0010399Cu | kUnwind; return true; } goto L_0010399C; } }
    c.r[a0].sd[0] = sx(0x00410000u);
    li(c, v1, reg(c, v1) << 2);
    li(c, a0, reg(c, a0) - 29536u);
    li(c, v1, reg(c, v1) + reg(c, a0));
    li(c, v1, ld32((reg(c, v1))));
    c.budget -= 7;
    { const std::uint32_t tt = reg(c, v1); c.pc = tt; switch (tt) { case 0x00103260u: goto L_00103260; case 0x00103298u: goto L_00103298; case 0x001032B0u: goto L_001032B0; case 0x001032BCu: goto L_001032BC; case 0x001032D0u: goto L_001032D0; case 0x001032DCu: goto L_001032DC; case 0x001032F8u: goto L_001032F8; case 0x00103304u: goto L_00103304; case 0x00103318u: goto L_00103318; case 0x00103324u: goto L_00103324; case 0x00103364u: goto L_00103364; case 0x00103370u: goto L_00103370; case 0x00103380u: goto L_00103380; case 0x0010338Cu: goto L_0010338C; case 0x001033F8u: goto L_001033F8; case 0x00103400u: goto L_00103400; case 0x00103410u: goto L_00103410; case 0x0010343Cu: goto L_0010343C; case 0x00103474u: goto L_00103474; case 0x0010347Cu: goto L_0010347C; case 0x00103488u: goto L_00103488; case 0x00103494u: goto L_00103494; case 0x001034A0u: goto L_001034A0; case 0x001034ECu: goto L_001034EC; case 0x001034F4u: goto L_001034F4; case 0x00103504u: goto L_00103504; case 0x00103510u: goto L_00103510; case 0x0010357Cu: goto L_0010357C; case 0x00103584u: goto L_00103584; case 0x00103594u: goto L_00103594; case 0x001035A0u: goto L_001035A0; case 0x00103600u: goto L_00103600; case 0x0010360Cu: goto L_0010360C; case 0x00103614u: goto L_00103614; case 0x00103624u: goto L_00103624; case 0x00103630u: goto L_00103630; case 0x0010363Cu: goto L_0010363C; case 0x001036E8u: goto L_001036E8; case 0x001036F0u: goto L_001036F0; case 0x00103700u: goto L_00103700; case 0x0010370Cu: goto L_0010370C; case 0x00103718u: goto L_00103718; case 0x00103724u: goto L_00103724; case 0x001037A4u: goto L_001037A4; case 0x001037ACu: goto L_001037AC; case 0x001037BCu: goto L_001037BC; case 0x00103800u: goto L_00103800; case 0x00103820u: goto L_00103820; case 0x00103828u: goto L_00103828; case 0x00103838u: goto L_00103838; case 0x00103844u: goto L_00103844; case 0x00103880u: goto L_00103880; case 0x001038E8u: goto L_001038E8; case 0x001038F0u: goto L_001038F0; case 0x00103900u: goto L_00103900; case 0x00103904u: goto L_00103904; case 0x00103910u: goto L_00103910; case 0x00103918u: goto L_00103918; case 0x00103924u: goto L_00103924; case 0x00103954u: goto L_00103954; case 0x0010395Cu: goto L_0010395C; case 0x00103970u: goto L_00103970; case 0x0010397Cu: goto L_0010397C; case 0x00103988u: goto L_00103988; case 0x0010399Cu: goto L_0010399C; case 0x001039A4u: goto L_001039A4; case 0x001039A8u: goto L_001039A8; case 0x001039FCu: goto L_001039FC; case 0x00103A00u: goto L_00103A00; case 0x00103A04u: goto L_00103A04; case 0x00103A18u: goto L_00103A18; case 0x00103A2Cu: goto L_00103A2C; case 0x00103A40u: goto L_00103A40; default: break; } return tail(c, tt, depth); }
L_001039E8:;
    li(c, v1, ld32((reg(c, s4) + 24u)));
    li(c, a1, 0u - 1u);
    li(c, v0, ld32((sp0 + 288u)));
    c.budget -= 5;
    { const std::uint32_t tt = reg(c, s8); li(c, a0, reg(c, v1) + reg(c, v0)); if (!jal(c, tt, 0x001039FCu, depth)) return true; }
L_001039FC:;
    c.budget -= 2;
    li(c, v1, ld32((sp0 + 160u)));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x001033F8u | kUnwind; return true; }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, v1));  if (t) { goto L_001039A4; } }
L_00103A00:;
    li(c, v1, ld32((sp0 + 160u)));
    c.budget -= 1;
L_00103A04:;
    li(c, v0, ld32((sp0 + 272u)));
    li(c, a1, 0u - 1u);
    li(c, s1, reg(c, s1) - reg(c, v0));
    c.budget -= 5;
    { const std::uint32_t tt = reg(c, s5); c.r[a0].d[0] = c.r[s1].d[0] + 0ull; if (!jal(c, tt, 0x00103A18u, depth)) return true; }
L_00103A18:;
    li(c, s2, reg(c, s2) - 1u);
    c.budget -= 3;
    { const bool t = c.r[s2].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00103A04u | kUnwind; return true; } goto L_00103A04; } }
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x001034ECu | kUnwind; return true; }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, s7));  if (t) { goto L_001039A4; } }
L_00103A2C:;
    li(c, v0, ld32((sp0 + 228u)));
    li(c, a1, 0u - 1u);
    li(c, s1, reg(c, s1) - reg(c, v0));
    c.budget -= 5;
    { const std::uint32_t tt = reg(c, s5); c.r[a0].d[0] = c.r[s1].d[0] + 0ull; if (!jal(c, tt, 0x00103A40u, depth)) return true; }
L_00103A40:;
    li(c, s2, reg(c, s2) - 1u);
    c.budget -= 3;
    { const bool t = c.r[s2].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00103A2Cu | kUnwind; return true; } goto L_00103A2C; } }
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x001037A4u | kUnwind; return true; }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 8u), reg(c, s7));  if (t) { goto L_001039A4; } }
L_00103A54:;
    st32((reg(c, s4) + 8u), reg(c, a2));
    c.budget -= 1;
L_00103A58:;
    st32((reg(c, s3) + 8u), reg(c, s1));
    c.budget -= 1;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v1].d[0] = c.r[s0].d[0] & 128ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001039A8u | kUnwind; return true; } goto L_001039A8; } }
}

// FUN_00103F90: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_00103F90(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    ld128((reg(c, a0) + 288u) & ~15u, c.r[s0]);
    c.f[20] = ld32((reg(c, a0) + 648u));
    ld128((reg(c, a0) + 304u) & ~15u, c.r[s1]);
    c.f[21] = ld32((reg(c, a0) + 652u));
    ld128((reg(c, a0) + 320u) & ~15u, c.r[s2]);
    c.f[22] = ld32((reg(c, a0) + 656u));
    ld128((reg(c, a0) + 336u) & ~15u, c.r[s3]);
    c.f[23] = ld32((reg(c, a0) + 660u));
    ld128((reg(c, a0) + 352u) & ~15u, c.r[s4]);
    c.f[24] = ld32((reg(c, a0) + 664u));
    ld128((reg(c, a0) + 368u) & ~15u, c.r[s5]);
    c.f[25] = ld32((reg(c, a0) + 668u));
    ld128((reg(c, a0) + 384u) & ~15u, c.r[s6]);
    c.f[26] = ld32((reg(c, a0) + 672u));
    ld128((reg(c, a0) + 400u) & ~15u, c.r[s7]);
    c.f[27] = ld32((reg(c, a0) + 676u));
    ld128((reg(c, a0) + 512u) & ~15u, c.r[s8]);
    c.f[28] = ld32((reg(c, a0) + 680u));
    c.f[29] = ld32((reg(c, a0) + 684u));
    li(c, sp, ld32((reg(c, a0) + 28u)));
    c.f[30] = ld32((reg(c, a0) + 688u));
    li(c, v0, ld32((reg(c, a0) + 548u)));
    c.f[31] = ld32((reg(c, a0) + 692u));
    c.budget -= 25;
    { const std::uint32_t tt = reg(c, a2); li(c, sp, reg(c, sp) - reg(c, v0)); c.pc = tt; return tail(c, tt, depth); } sp0 = reg(c, sp);
}

// FUN_00137A80: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137BF0, 137CA0, 137D00, 137DB0, 1597F0, 322740, 322CE0, 3239D0; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00137A80(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 480u); sp0 = reg(c, sp);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    li(c, t9, ld32((reg(c, s0) + 100u)));
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 8;
    li(c, a0, reg(c, s0) + 96u); VCALL(0x00137AA0u);
    c.r[v0].sd[0] = sx(0x004C0000u);
    li(c, a0, sp0 + 472u);
    li(c, v0, reg(c, v0) - 26720u);
    st32((sp0 + 476u), reg(c, v0));
    c.f[1] = ld32((reg(c, gp) - 32736u));
    li(c, t9, ld32((reg(c, a0) + 4u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 9;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]); VCALL(0x00137AC4u);
    c.budget -= 2;
    li(c, a0, sp0 + 96u); CALL(0x00137DB0u, 0x00137ACCu);
    li(c, a0, sp0 + 96u);
    c.budget -= 3;
    li(c, a1, sp0 + 472u); CALL(0x00137D00u, 0x00137AD8u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 224u); CALL(0x00137CA0u, 0x00137AE4u);
    c.budget -= 2;
    li(c, a0, sp0 + 32u); CALL(0x00137DB0u, 0x00137AECu);
    li(c, a0, sp0 + 32u);
    c.budget -= 3;
    li(c, a1, reg(c, s0) + 104u); CALL(0x00137BF0u, 0x00137AF8u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 288u); CALL(0x00137CA0u, 0x00137B04u);
    li(c, a0, sp0 + 160u);
    li(c, a1, sp0 + 288u);
    c.budget -= 4;
    li(c, a2, sp0 + 224u); CALL(0x00322740u, 0x00137B14u);
    c.budget -= 2;
    li(c, a0, sp0 + 352u); CALL(0x00322CE0u, 0x00137B1Cu);
    c.r[v0].sd[0] = sx(0x41200000u);
    li(c, t1, sp0 + 160u);
    st32((sp0 + 416u), reg(c, v0));
    li(c, a2, sp0 + 352u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    ld128((reg(c, t1)) & ~15u, c.r[t0]);
    st32((sp0 + 428u), reg(c, v0));
    li(c, a0, sp0 + 432u);
    ld128((reg(c, t1) + 16u) & ~15u, c.r[a3]);
    li(c, a1, sp0 + 416u);
    ld128((reg(c, t1) + 32u) & ~15u, c.r[v1]);
    ld128((reg(c, t1) + 48u) & ~15u, c.r[v0]);
    st32((sp0 + 420u), 0u);
    st128((reg(c, a2)) & ~15u, c.r[t0]);
    st32((sp0 + 424u), 0u);
    st128((reg(c, a2) + 16u) & ~15u, c.r[a3]);
    st128((reg(c, a2) + 32u) & ~15u, c.r[v1]);
    c.budget -= 19;
    st128((reg(c, a2) + 48u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x00137B68u);
    ld128((sp0 + 432u) & ~15u, c.r[v1]);
    li(c, a2, sp0 + 452u);
    li(c, a1, sp0 + 456u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 460u), reg(c, v0));
    c.f[5] = ld32((reg(c, s0) + 80u));
    st32((sp0 + 448u), 0u);
    c.f[3] = ld32((reg(c, s0) + 84u));
    st32((reg(c, a2)), 0u);
    c.f[1] = ld32((reg(c, s0) + 88u));
    st32((reg(c, a1)), 0u);
    st128((sp0 + 448u) & ~15u, c.r[v1]);
    c.f[4] = ld32((sp0 + 448u));
    li(c, a0, ld32((reg(c, s0) + 64u)));
    c.f[2] = ld32((reg(c, a2)));
    ld128((reg(c, s0) + 80u) & ~15u, c.r[v0]);
    c.f[0] = ld32((reg(c, a1)));
    c.f[4] = fp::ee::add(c.fcr31, c.f[4], c.f[5]);
    st128((reg(c, a0) + 16u) & ~15u, c.r[v0]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[3]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    st32((sp0 + 448u), c.f[4]);
    st32((reg(c, a2)), c.f[2]);
    st32((reg(c, a1)), c.f[0]);
    ld128((sp0 + 448u) & ~15u, c.r[v0]);
    st128((reg(c, a0) + 32u) & ~15u, c.r[v0]);
    c.budget -= 28;
    st32((reg(c, a0) + 48u), 0u); CALL(0x001597F0u, 0x00137BD8u);
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 480u);  c.pc = to; return true; }
}

// FUN_0013B7A0: *out = *v normalizado (xyz) con vec3_normalize_00323F00 sobre una copia en la pila; out queda con el resultado.
// (a0 = out, a1 = v). Evidencia: traduccion. Confianza: media.
bool vec4_normalized_copy(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 48u);
    ld128(reg(c, a1) & ~15u, c.r[v0]);
    st64(reg(c, sp) + 16u, c.r[ra].d[0]);
    li(c, v1, 0x3F800000u);
    save(c, s0, 0);
    move(c, s0, a0);
    st32(reg(c, sp) + 32u, 0u);
    st32(reg(c, sp) + 36u, 0u);
    li(c, a0, reg(c, sp) + 32u);
    st32(reg(c, sp) + 44u, reg(c, v1));
    st32(reg(c, sp) + 40u, 0u);
    c.budget -= 13;
    st128((reg(c, sp) + 32u) & ~15u, c.r[v0]);
    CALL(0x00323F00u, 0x0013B7D4u);
    st32(reg(c, s0), 0u);
    li(c, v1, 0x3F800000u);
    st32(reg(c, s0) + 4u, 0u);
    st32(reg(c, s0) + 8u, 0u);
    st32(reg(c, s0) + 12u, reg(c, v1));
    ld128((reg(c, sp) + 32u) & ~15u, c.r[v1]);
    st128(reg(c, s0) & ~15u, c.r[v1]);
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 11;
    return leave(c, 48);
}

// FUN_0016AE70: v0 = 1 si el cuadrado de la distancia entre dos Vec3 (+64 de a0 y de a1) es menor que el cuadrado de la
// suma de los floats +144 de cada uno; si no 0. Evidencia: traduccion (resta, productos, comparacion de la FPU del EE con fcr31).
// "distancia" es interpretacion de la cuenta. Confianza: media en la cuenta, baja en el significado.
bool vec3_sq_distance_less_than_sq_sum_of_f144(Cpu &c, std::uint32_t) {
    li(c, sp, reg(c, sp) - 48u);
    const std::uint32_t t = reg(c, sp);
    ld128((reg(c, a0) + 64u) & ~15u, c.r[v1]);
    c.f[1] = ld32(reg(c, a0) + 144u);
    li(c, a2, 0x3F800000u);
    c.f[0] = ld32(reg(c, a1) + 144u);
    st32(t + 16u, 0u);
    st32(t + 20u, 0u);
    li(c, v0, 1u);
    st32(t + 24u, 0u);
    st32(t + 28u, reg(c, a2));
    st32(t + 32u, 0u);
    ld128((reg(c, a1) + 64u) & ~15u, c.r[a0]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32(t + 36u, 0u);
    st32(t + 40u, 0u);
    st32(t + 44u, reg(c, a2));
    st128((t + 32u) & ~15u, c.r[v1]);
    c.f[4] = ld32(t + 36u);
    st32(t + 12u, reg(c, a2));
    st128((t + 16u) & ~15u, c.r[a0]);
    c.f[6] = ld32(t + 32u);
    c.f[3] = ld32(t + 20u);
    c.f[5] = ld32(t + 16u);
    c.f[2] = ld32(t + 40u);
    c.f[1] = ld32(t + 24u);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[0]);
    c.f[3] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
    c.f[5] = fp::ee::sub(c.fcr31, c.f[6], c.f[5]);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
    c.facc = fp::ee::mul(c.fcr31, c.f[3], c.f[3]);
    st32(t + 8u, c.f[1]);
    c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[5]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[1]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    st32(t, c.f[5]);
    c.budget -= 37;
    st32(t + 4u, c.f[3]);
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].d[0] = 0ull;
        c.budget -= 1;
    }
    c.budget -= 2;
    const std::uint32_t back = reg(c, ra);
    li(c, sp, reg(c, sp) + 48u);
    c.pc = back;
    return true;
}

// FUN_0031B100: primer tramo de un bloque de entradas contiguas (la tabla de extensiones de funciones.csv lo cuenta como una sola de 26024 bytes): resta 144 a a0 y salta a 0031AB80.
// Traduccion a mano del primer bloque de la traduccion (L_0031B100); las demas entradas (31B110, ...) son funciones aparte. Evidencia: traduccion. Confianza: media.
bool vec_func_0031B100(Cpu &c, std::uint32_t depth) {
    c.budget -= 2;
    li(c, a0, reg(c, a0) - 144u);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0031AB80u | kUnwind; return true; }
    return tail(c, 0x0031AB80u, depth);
}

// FUN_0031C2F0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323900. Evidencia: traduccion. Confianza: baja.
bool vec_func_0031C2F0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    c.r[a0].d[0] = ld8((reg(c, a0) + 214u));
    c.r[v1].d[0] = c.r[a0].sd[0] < 2ll ? 1ull : 0ull;
    c.budget -= 8;
    if (c.r[v1].d[0] != 0ull) {
        ld128((reg(c, a1) + 48u) & ~15u, c.r[v1]);
        li(c, v0, reg(c, a0) << 4);
        li(c, v0, reg(c, s0) + reg(c, v0));
        st128((reg(c, v0) + 128u) & ~15u, c.r[v1]);
        c.f[12] = ld32((reg(c, a1) + 64u));
        c.budget -= 7;
        li(c, a0, sp0 + 32u); CALL(0x00323900u, 0x0031C334u);
        c.r[v1].d[0] = ld8((reg(c, s0) + 214u));
        ld128((sp0 + 32u) & ~15u, c.r[a0]);
        li(c, v1, reg(c, v1) << 4);
        li(c, v1, reg(c, s0) + reg(c, v1));
        st128((reg(c, v1) + 160u) & ~15u, c.r[a0]);
        c.r[v1].d[0] = ld8((reg(c, s0) + 214u));
        li(c, v1, reg(c, v1) + 1u);
        st8((reg(c, s0) + 214u), static_cast<std::uint8_t>(reg(c, v1)));
        c.r[v1].d[0] = ld8((reg(c, s0) + 214u));
        c.budget -= 11;
        st32((reg(c, s0) + 196u), reg(c, v1));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0031C310u | kUnwind; return true; }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 48u);  c.pc = to; return true; }
}

// FUN_0031C370: si el contador de bytes en +213 del objeto a0 es < 3: llama a FUN_00322CB0(a0, sp+48 = -(a1.xyz), 0 en w),
// guarda el Vec4 *a1 en a0 + 64 + (contador << 4) y suma 1 al contador. Con 3 o mas no hace nada.
// Evidencia: traduccion de 0x31C370. Confianza: baja (la lista y su tope de 3 salen del codigo; el significado no).
bool object_push_vector_if_room(Cpu &c, std::uint32_t depth) {
    enter(c, 64, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    move(c, s1, a1);
    c.r[a2].d[0] = ld8(reg(c, a0) + 213u);
    c.r[v1].d[0] = c.r[a2].sd[0] < 3ll ? 1ull : 0ull;
    c.budget -= 9;
    move(c, s0, a0);
    if (c.r[v1].d[0] != 0ull) {
        c.f[2] = ld32(reg(c, s1) + 56u);
        li(c, a1, reg(c, sp) + 48u);
        c.f[1] = ld32(reg(c, s1) + 52u);
        st32(reg(c, sp) + 60u, 0u);
        c.f[0] = ld32(reg(c, s1) + 48u);
        c.f[2] = c.f[2] ^ fp::kSign;
        c.f[1] = c.f[1] ^ fp::kSign;
        c.f[0] = c.f[0] ^ fp::kSign;
        st32(reg(c, sp) + 56u, c.f[2]);
        st32(reg(c, sp) + 52u, c.f[1]);
        c.budget -= 12;
        st32(reg(c, sp) + 48u, c.f[0]);
        CALL(0x00322CB0u, 0x0031C3CCu);
        c.r[v1].d[0] = ld8(reg(c, s0) + 213u);
        ld128(reg(c, s1) & ~15u, c.r[a0]);
        li(c, v1, reg(c, v1) << 4);
        li(c, v1, reg(c, v1) + reg(c, s0));
        st128((reg(c, v1) + 64u) & ~15u, c.r[a0]);
        c.r[v1].d[0] = ld8(reg(c, s0) + 213u);
        li(c, v1, reg(c, v1) + 1u);
        c.budget -= 9;
        st8(reg(c, s0) + 213u, static_cast<std::uint8_t>(reg(c, v1)));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0031C394u | kUnwind;
            return true;
        }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(reg(c, sp) + 32u);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 4;
    return leave(c, 64);
}

// FUN_0031C430: deja en cero la lista de vectores del objeto a0: contador y dos bytes en +212..+214, filas +0..+63 y
// +64..+191 en cero salvo +112 y +128..+191 segun la pila; llama antes a FUN_00322CB0(a0, sp+64 = (0,0,0,1), 3).
// Evidencia: traduccion de 0x31C430. Confianza: baja (que sea una lista de vectores sale de 0x31C370).
bool object_reset_vector_list(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 80u);
    li(c, v0, 0x3F800000u);
    st64(reg(c, sp) + 16u, c.r[ra].d[0]);
    li(c, a1, reg(c, sp) + 64u);
    save(c, s0, 0);
    li(c, a2, 3u);
    move(c, s0, a0);
    st8(reg(c, a0) + 214u, 0);
    st8(reg(c, a0) + 213u, 0);
    st8(reg(c, a0) + 212u, 0);
    st32(reg(c, sp) + 76u, reg(c, v0));
    for (std::uint32_t off : {48u, 32u, 16u, 0u}) st128((reg(c, s0) + off) & ~15u, c.r[zero]);
    st32(reg(c, sp) + 64u, 0u);
    st32(reg(c, sp) + 68u, 0u);
    c.budget -= 19;
    st32(reg(c, sp) + 72u, 0u);
    CALL(0x00322CB0u, 0x0031C47Cu);
    li(c, v1, 0x3F800000u);
    li(c, a2, reg(c, sp) + 36u);
    li(c, a1, reg(c, sp) + 40u);
    li(c, a0, reg(c, sp) + 44u);
    st32(reg(c, sp) + 60u, reg(c, v1));
    st32(reg(c, sp) + 32u, 0u);
    st32(reg(c, a2), 0u);
    st32(reg(c, a1), 0u);
    st32(reg(c, a0), 0u);
    ld128((reg(c, sp) + 32u) & ~15u, c.r[v1]);
    st32(reg(c, sp) + 48u, 0u);
    st32(reg(c, sp) + 52u, 0u);
    st32(reg(c, sp) + 56u, 0u);
    ld128((reg(c, sp) + 48u) & ~15u, c.r[a3]);
    st128((reg(c, s0) + 96u) & ~15u, c.r[zero]);
    st32(reg(c, a2), 0u);
    st32(reg(c, a1), 0u);
    st32(reg(c, a0), 0u);
    st128((reg(c, s0) + 160u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 128u) & ~15u, c.r[v1]);
    st32(reg(c, sp) + 32u, 0u);
    ld128((reg(c, sp) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 80u) & ~15u, c.r[zero]);
    st128((reg(c, s0) + 64u) & ~15u, c.r[zero]);
    st128((reg(c, s0) + 112u) & ~15u, c.r[a3]);
    st128((reg(c, s0) + 176u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 144u) & ~15u, c.r[v1]);
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 31;
    return leave(c, 80);
}

// FUN_003D3F50: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 75158. Evidencia: traduccion. Confianza: baja.
bool vec_func_003D3F50(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    st64((sp0 + 16u), c.r[s0].d[0]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    c.r[v0].d[0] = c.r[s0].d[0] & 4095ull;
    c.budget -= 6;
    { const bool t = c.r[v0].d[0] != 0ull; st64((sp0 + 32u), c.r[ra].d[0]);
        if (!t) {
            c.r[v0].sd[0] = sx(0x000F0000u);
            li(c, v1, reg(c, s0) - 1u);
            c.r[v0].d[0] = c.r[v0].d[0] | 65534ull;
            c.r[v0].d[0] = c.r[v0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
            c.budget -= 6;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[a0].sd[0] = sx(0x70000000u);
                if (t) {
                    c.r[a1].d[0] = c.r[sp].d[0] + 0ull;
                    c.r[a0].d[0] = c.r[a0].d[0] | 16384ull;
                    c.r[a2].d[0] = c.r[sp].d[0] | 4ull;
                    c.budget -= 5;
                    c.r[a3].d[0] = c.r[sp].d[0] | 8ull; CALL(0x00075158u, 0x003D3F9Cu);
                    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
                    c.budget -= 3;
                    { const bool t = c.r[a1].sd[0] >= 0;  if (t) { goto L_003D3FC8; } }
                    c.budget -= 2;
                    { const bool t = c.r[s0].d[0] == 0ull; c.r[v0].d[0] = 0ull + 0ull;
                        if (t) {
                            c.r[ra].d[0] = ld64((sp0 + 32u));
                            c.r[s0].d[0] = ld64((sp0 + 16u));
                            c.budget -= 4;
                            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 48u);  c.pc = to; return true; }
                        }
                    }
                    li(c, a1, mfc0(c, 6u, 0u));
                    li(c, v0, reg(c, a1) + 1u);
                    mtc0(c, 6u, reg(c, v0));
                    c.budget -= 6;
                    { const bool t = 0ull == 0ull;  if (t) { goto L_003D4010; } }
                }
            }
        }
    }
    c.budget -= 2;
    li(c, v0, 0u - 1u);
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.r[s0].d[0] = ld64((sp0 + 16u));
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 48u);  c.pc = to; return true; }
L_003D3FC8:;
    c.budget -= 2;
    { const bool t = c.r[s0].d[0] != 0ull; li(c, v0, reg(c, a1) - 1u);
        if (!t) {
            c.r[v1].sd[0] = sx(0xE0010000u);
            li(c, v0, reg(c, v0) << 13);
            li(c, a2, reg(c, v0) + reg(c, v1));
            li(c, v0, mfc0(c, 6u, 0u));
            li(c, v0, reg(c, v0) - 1u);
            mtc0(c, 6u, reg(c, v0));
            mtc0(c, 0u, reg(c, a1));
            mtc0(c, 5u, 0u);
            mtc0(c, 10u, reg(c, a2));
            mtc0(c, 2u, 0u);
            mtc0(c, 3u, 0u);
            c.budget -= 12;
            stop(c, 0x003D4000u, "Tlbwi");
            c.budget -= 4;
            c.r[v0].d[0] = 0ull + 0ull;
            c.r[ra].d[0] = ld64((sp0 + 32u));
            c.r[s0].d[0] = ld64((sp0 + 16u));
            c.budget -= 4;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 48u);  c.pc = to; return true; }
        }
    }
L_003D4010:;
    c.r[v0].sd[0] = sx(0xFFFF0000u);
    li(c, a0, reg(c, s0) + 4096u);
    c.r[v0].d[0] = c.r[v0].d[0] | 61440ull;
    c.r[a2].sd[0] = sx(0x70000000u);
    c.r[a0].d[0] = c.r[a0].d[0] & c.r[v0].d[0];
    st32((sp0), 0u);
    c.r[v0].d[0] = c.r[s0].d[0] & c.r[v0].d[0];
    li(c, a0, reg(c, a0) >> 6);
    li(c, v0, reg(c, v0) >> 6);
    c.r[a0].d[0] = c.r[a0].d[0] | 31ull;
    c.r[v0].d[0] = c.r[v0].d[0] | 31ull;
    c.r[a2].d[0] = c.r[a2].d[0] | 16384ull;
    st32((sp0 + 4u), reg(c, v0));
    st32((sp0 + 8u), reg(c, a0));
    mtc0(c, 0u, reg(c, a1));
    c.r[v1].d[0] = 0ull + 0ull;
    mtc0(c, 5u, reg(c, v1));
    mtc0(c, 10u, reg(c, a2));
    mtc0(c, 2u, reg(c, v0));
    mtc0(c, 3u, reg(c, a0));
    stop(c, 0x003D4064u, "Tlbwi");
    c.r[v0].d[0] = c.r[a1].d[0] + 0ull;
    c.budget -= 24;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.r[s0].d[0] = ld64((sp0 + 16u));
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 48u);  c.pc = to; return true; }
}

// FUN_003D47E0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_003D47E0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 16u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x10000000u);
    st64((sp0), c.r[ra].d[0]);
    li(c, v1, 0u + 4u);
    c.r[v0].d[0] = c.r[v0].d[0] | 61440ull;
    c.r[a0].sd[0] = sx(0x10000000u);
    st32((reg(c, v0)), reg(c, v1));
    c.r[a0].d[0] = c.r[a0].d[0] | 61440ull;
    c.budget -= 8;
    { bool again;
    do {
        li(c, v0, ld32((reg(c, a0))));
        c.r[v0].d[0] = c.r[v0].d[0] & 4ull;
        c.budget -= 7;
        again = c.r[v0].d[0] == 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003D4800u | kUnwind; return true; } }
    } while (again); }
    c.r[v0].sd[0] = sx(0x10000000u);
    li(c, a0, 0u + 4u);
    c.r[v0].d[0] = c.r[v0].d[0] | 61440ull;
    c.r[v1].sd[0] = sx(0x80070000u);
    st32((reg(c, v0)), reg(c, a0));
    li(c, v0, ld32((reg(c, v1) + 18272u)));
    c.budget -= 8;
    { const std::uint32_t tt = reg(c, v0); if (!jal(c, tt, 0x003D483Cu, depth)) return true; }
    c.r[v0].sd[0] = sx(0x80070000u);
    li(c, a1, 0u + 2u);
    li(c, v1, ld32((reg(c, v0) + 18276u)));
    li(c, a2, 0u + 1u);
    c.budget -= 6;
    { const std::uint32_t tt = reg(c, v1); li(c, a0, 0u + 1u); if (!jal(c, tt, 0x003D4854u, depth)) return true; }
    c.r[v0].sd[0] = sx(0x80070000u);
    li(c, v1, ld32((reg(c, v0) + 18252u)));
    c.budget -= 4;
    { const std::uint32_t tt = reg(c, v1); c.r[a0].d[0] = 0ull | 57341ull; if (!jal(c, tt, 0x003D4864u, depth)) return true; }
    c.r[v0].sd[0] = sx(0x80070000u);
    li(c, v1, ld32((reg(c, v0) + 18256u)));
    c.budget -= 4;
    { const std::uint32_t tt = reg(c, v1); if (!jal(c, tt, 0x003D4874u, depth)) return true; }
    c.r[v0].sd[0] = sx(0x80070000u);
    li(c, v1, ld32((reg(c, v0) + 18268u)));
    c.budget -= 4;
    { const std::uint32_t tt = reg(c, v1); li(c, a0, 0u + 127u); if (!jal(c, tt, 0x003D4884u, depth)) return true; }
    c.r[v0].sd[0] = sx(0x80070000u);
    li(c, v1, ld32((reg(c, v0) + 18260u)));
    c.budget -= 4;
    { const std::uint32_t tt = reg(c, v1); if (!jal(c, tt, 0x003D4894u, depth)) return true; }
    c.r[v0].sd[0] = sx(0x80070000u);
    li(c, v1, ld32((reg(c, v0) + 18264u)));
    c.budget -= 4;
    { const std::uint32_t tt = reg(c, v1); if (!jal(c, tt, 0x003D48A4u, depth)) return true; }
    c.r[ra].d[0] = ld64((sp0));
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 16u);  c.pc = to; return true; }
}

// FUN_003D4E80: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 76038, 76460. Evidencia: traduccion. Confianza: baja.
bool vec_func_003D4E80(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    c.r[t4].sd[0] = sx(0x80070000u);
    st64((sp0 + 16u), c.r[s1].d[0]);
    c.r[t5].d[0] = c.r[a0].d[0] + 0ull;
    li(c, v0, ld32((reg(c, t4) + 26368u)));
    c.r[s1].d[0] = c.r[t4].d[0] + 0ull;
    st64((sp0 + 32u), c.r[ra].d[0]);
    li(c, a2, 0u - 1u);
    c.budget -= 10;
    { const bool t = c.r[v0].sd[0] <= 0; st64((sp0), c.r[s0].d[0]);
        if (!t) {
            c.budget -= 2;
            { const bool t = c.r[v0].sd[0] <= 0; c.r[t0].d[0] = 0ull + 0ull;
                if (!t) {
                    c.r[t3].sd[0] = sx(0x80070000u);
                    li(c, v1, 0u + 20u);
                    c.budget -= 2;
                    for (;;) {
                        li(c, a1, reg(c, t3) + 26432u);
                        mmi::mult(c, 0, reg(c, t0), reg(c, v1));
                        c.r[a0].d[0] = c.lo.d[0];
                        li(c, v0, reg(c, a1) + reg(c, a0));
                        li(c, v1, ld32((reg(c, v0) + 4u)));
                        c.budget -= 6;
                        { const bool t = c.r[t5].d[0] != c.r[v1].d[0]; li(c, v0, ld32((reg(c, t4) + 26368u)));
                            if (!t) {
                                c.r[v1].sd[0] = sx(0xB0000000u);
                                li(c, a0, reg(c, a0) + reg(c, a1));
                                c.r[v1].d[0] = c.r[v1].d[0] | 6176ull;
                                c.r[a1].d[0] = ld16((reg(c, a0)));
                                li(c, v0, ld32((reg(c, v1))));
                                c.budget -= 7;
                                { const bool t = c.r[a1].d[0] != c.r[v0].d[0]; li(c, v1, 0u + 20u);
                                    if (!t) {
                                        c.r[v0].sd[0] = sx(0x10000000u);
                                        c.r[v0].d[0] = c.r[v0].d[0] | 61440ull;
                                        li(c, v1, ld32((reg(c, v0))));
                                        c.r[v1].d[0] = c.r[v1].d[0] & 4096ull;
                                        c.budget -= 6;
                                        { const bool t = c.r[v1].d[0] != 0ull; li(c, v0, 0u - 1u);
                                            if (t) {
                                                c.r[ra].d[0] = ld64((sp0 + 32u));
                                                c.r[s1].d[0] = ld64((sp0 + 16u));
                                                c.r[s0].d[0] = ld64((sp0));
                                                c.budget -= 5;
                                                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 48u);  c.pc = to; return true; }
                                            }
                                        }
                                        li(c, v1, 0u + 20u);
                                        c.budget -= 1;
                                    }
                                }
                                li(c, t1, ld32((reg(c, t4) + 26368u)));
                                mmi::mult(c, 0, reg(c, t0), reg(c, v1));
                                c.r[v1].d[0] = c.lo.d[0];
                                li(c, a0, reg(c, t3) + 26432u);
                                li(c, v0, reg(c, t1) - 1u);
                                c.r[a3].d[0] = c.r[t0].d[0] + 0ull;
                                c.r[v0].d[0] = c.r[t0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                                li(c, v1, reg(c, v1) + reg(c, a0));
                                c.budget -= 9;
                                { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = ld16((reg(c, v1) + 2u));
                                    if (!t) {
                                        c.r[t2].sd[0] = sx(0x80070000u);
                                        c.budget -= 1;
                                        { bool again;
                                        do {
                                            li(c, v1, reg(c, a3) + 1u);
                                            li(c, a1, 0u + 20u);
                                            mmi::mult(c, 0, reg(c, v1), reg(c, a1));
                                            c.r[v0].d[0] = c.lo.d[0];
                                            mmi::mult(c, 0, reg(c, a3), reg(c, a1));
                                            c.r[a0].d[0] = c.lo.d[0];
                                            li(c, a2, reg(c, t3) + 26432u);
                                            c.r[a3].d[0] = c.r[v1].d[0] + 0ull;
                                            li(c, a1, reg(c, v0) + reg(c, a2));
                                            li(c, a0, reg(c, a0) + reg(c, a2));
                                            li(c, v0, reg(c, t1) - 1u);
                                            ldl(c.r[v1], (reg(c, a1) + 7u));
                                            ldr(c.r[v1], (reg(c, a1)));
                                            ldl(c.r[a2], (reg(c, a1) + 15u));
                                            ldr(c.r[a2], (reg(c, a1) + 8u));
                                            li(c, t6, ld32((reg(c, a1) + 16u)));
                                            sdl(c.r[v1], (reg(c, a0) + 7u));
                                            sdr(c.r[v1], (reg(c, a0)));
                                            sdl(c.r[a2], (reg(c, a0) + 15u));
                                            sdr(c.r[a2], (reg(c, a0) + 8u));
                                            c.r[v0].d[0] = c.r[a3].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                                            c.budget -= 21;
                                            again = c.r[v0].d[0] != 0ull; st32((reg(c, a0) + 16u), reg(c, t6));
                                            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003D4F30u | kUnwind; return true; } }
                                        } while (again); }
                                        c.budget -= 2;
                                        li(c, v0, 0u + 1u);
                                    } else {
                                        c.r[t2].sd[0] = sx(0x80070000u);
                                        li(c, v0, 0u + 1u);
                                        c.budget -= 2;
                                    }
                                }
                                li(c, a0, ld32((reg(c, t4) + 26368u)));
                                c.r[v1].d[0] = ld64((reg(c, t2) + 26376u));
                                c.r[v0].d[0] = c.r[v0].d[0] << (reg(c, t5) & 63u);
                                c.r[v0].d[0] = ~(0ull | c.r[v0].d[0]);
                                li(c, a0, reg(c, a0) - 1u);
                                c.r[v1].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
                                st32((reg(c, t4) + 26368u), reg(c, a0));
                                c.budget -= 9;
                                { const bool t = c.r[t0].d[0] != 0ull; st64((reg(c, t2) + 26376u), c.r[v1].d[0]);
                                    if (!t) {
                                        c.budget -= 2;
                                        c.r[a0].d[0] = ld16((reg(c, t3) + 26432u)); CALL(0x00076460u, 0x003D4FC0u);
                                    }
                                }
                                li(c, v0, ld32((reg(c, s1) + 26368u)));
                                c.budget -= 3;
                                { const bool t = c.r[v0].d[0] != 0ull; li(c, v1, 0u + 131u);
                                    if (!t) {
                                        c.r[v0].sd[0] = sx(0xB0000000u);
                                        c.r[v0].d[0] = c.r[v0].d[0] | 6160ull;
                                        st32((reg(c, v0)), reg(c, v1));
                                        c.budget -= 3;
                                    }
                                }
                                c.r[v0].sd[0] = sx(0xB0000000u);
                                c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                                c.r[v0].d[0] = c.r[v0].d[0] | 6144ull;
                                c.budget -= 5;
                                li(c, a1, ld32((reg(c, v0)))); CALL(0x00076038u, 0x003D4FECu);
                                c.budget -= 2;
                                li(c, a2, reg(c, v0) - reg(c, s0));
                            } else {
                                li(c, t0, reg(c, t0) + 1u);
                                c.r[v0].d[0] = c.r[t0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                                c.budget -= 4;
                                { const bool t = c.r[v0].d[0] != 0ull; li(c, v1, 0u + 20u); if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003D4EB8u | kUnwind; return true; } continue; } }
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
    c.r[v0].d[0] = c.r[a2].d[0] + 0ull;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.r[s1].d[0] = ld64((sp0 + 16u));
    c.r[s0].d[0] = ld64((sp0));
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 48u);  c.pc = to; return true; }
}

// FUN_003D5068: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 76460, 76680. Evidencia: traduccion. Confianza: baja.
bool vec_func_003D5068(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 176u); sp0 = reg(c, sp);
    c.r[t0].d[0] = 0ull + 0ull;
    st64((sp0 + 160u), c.r[ra].d[0]);
    st64((sp0 + 144u), c.r[s7].d[0]);
    st64((sp0 + 128u), c.r[s6].d[0]);
    st64((sp0 + 112u), c.r[s5].d[0]);
    st64((sp0 + 96u), c.r[s4].d[0]);
    st64((sp0 + 80u), c.r[s3].d[0]);
    st64((sp0 + 64u), c.r[s2].d[0]);
    st64((sp0 + 48u), c.r[s1].d[0]);
    st64((sp0 + 32u), c.r[s0].d[0]);
    c.r[s1].sd[0] = sx(0x80070000u);
    c.r[s2].sd[0] = sx(0x80070000u);
    c.budget -= 14;
    for (;;) {
        li(c, v0, ld32((reg(c, s1) + 26368u)));
        c.r[v0].d[0] = c.r[t0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 4;
        { const bool t = c.r[v0].d[0] == 0ull; li(c, v1, 0u + 20u);
            if (!t) {
                li(c, a0, reg(c, s2) + 26432u);
                mmi::mult(c, 0, reg(c, t0), reg(c, v1));
                c.r[v1].d[0] = c.lo.d[0];
                c.r[a1].d[0] = ld16((reg(c, s2) + 26432u));
                li(c, v1, reg(c, v1) + reg(c, a0));
                c.r[v0].d[0] = ld16((reg(c, v1)));
                c.budget -= 7;
                { const bool t = c.r[a1].d[0] == c.r[v0].d[0]; li(c, t0, reg(c, t0) + 1u); if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003D50A0u | kUnwind; return true; } continue; } }
                c.budget -= 2;
                c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00076460u, 0x003D50D4u);
            }
        }
        break;
    }
    c.r[v0].sd[0] = sx(0x80070000u);
    c.r[s6].d[0] = c.r[s1].d[0] + 0ull;
    li(c, s4, reg(c, v0) + 26432u);
    li(c, s3, 0u + 20u);
    c.r[s5].sd[0] = sx(0x80070000u);
    c.budget -= 7;
    { const bool t = 0ull == 0ull; li(c, s7, 0u + 1u);  if (t) { goto L_003D50FC; } }
L_003D50F0:;
    c.r[v0].d[0] = ld16((reg(c, s2) + 26432u));
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0]; li(c, v0, ld32((reg(c, s1) + 26368u)));  if (t) { goto L_003D51F0; } }
L_003D50FC:;
    li(c, v0, ld32((reg(c, s6) + 26368u)));
    c.r[t0].d[0] = 0ull + 0ull;
    li(c, a2, reg(c, s2) + 26432u);
    ldl(c.r[v1], (reg(c, a2) + 7u));
    ldr(c.r[v1], (reg(c, a2)));
    ldl(c.r[a0], (reg(c, a2) + 15u));
    ldr(c.r[a0], (reg(c, a2) + 8u));
    li(c, a1, ld32((reg(c, a2) + 16u)));
    sdl(c.r[v1], (sp0 + 7u));
    sdr(c.r[v1], (sp0));
    sdl(c.r[a0], (sp0 + 15u));
    sdr(c.r[a0], (sp0 + 8u));
    st32((sp0 + 16u), reg(c, a1));
    li(c, v0, reg(c, v0) - 1u);
    c.budget -= 16;
    { const bool t = c.r[v0].sd[0] <= 0; st32((reg(c, s6) + 26368u), reg(c, v0));
        if (!t) {
            li(c, t1, ld32((reg(c, s1) + 26368u)));
            li(c, t2, ld32((sp0 + 16u)));
            li(c, a2, ld32((sp0 + 4u)));
            c.r[a3].d[0] = ld16((sp0));
            c.budget -= 5;
            { bool again;
            do {
                mmi::mult(c, 0, reg(c, t0), reg(c, s3));
                c.r[v1].d[0] = c.lo.d[0];
                li(c, v0, reg(c, t0) + 1u);
                c.r[t0].d[0] = c.r[v0].d[0] + 0ull;
                li(c, a1, reg(c, v1) + reg(c, s4));
                mmi::mult(c, 0, reg(c, v0), reg(c, s3));
                c.r[v1].d[0] = c.lo.d[0];
                li(c, a0, reg(c, v1) + reg(c, s4));
                ldl(c.r[t3], (reg(c, a0) + 7u));
                ldr(c.r[t3], (reg(c, a0)));
                ldl(c.r[t4], (reg(c, a0) + 15u));
                ldr(c.r[t4], (reg(c, a0) + 8u));
                li(c, t5, ld32((reg(c, a0) + 16u)));
                sdl(c.r[t3], (reg(c, a1) + 7u));
                sdr(c.r[t3], (reg(c, a1)));
                sdl(c.r[t4], (reg(c, a1) + 15u));
                sdr(c.r[t4], (reg(c, a1) + 8u));
                c.r[v1].d[0] = c.r[t0].sd[0] < c.r[t1].sd[0] ? 1ull : 0ull;
                c.budget -= 18;
                again = c.r[v1].d[0] != 0ull; st32((reg(c, a1) + 16u), reg(c, t5));
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003D5150u | kUnwind; return true; } }
            } while (again); }
            c.budget -= 2;
        } else {
            li(c, t2, ld32((sp0 + 16u)));
            li(c, a2, ld32((sp0 + 4u)));
            c.r[a3].d[0] = ld16((sp0));
            c.budget -= 3;
        }
    }
    c.r[s0].d[0] = c.r[gp].d[0] + 0ull;
    c.r[gp].d[0] = c.r[t2].d[0] + 0ull;
    c.r[v1].d[0] = ld64((reg(c, s5) + 26376u));
    c.r[v0].d[0] = c.r[s7].d[0] << (reg(c, a2) & 63u);
    c.r[v0].d[0] = ~(0ull | c.r[v0].d[0]);
    c.r[a0].sd[0] = sx(0x00080000u);
    c.r[v1].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
    li(c, a1, ld32((sp0 + 8u)));
    li(c, t0, ld32((sp0 + 12u)));
    c.r[a0].d[0] = c.r[a0].d[0] | 8192ull;
    c.budget -= 12;
    st64((reg(c, s5) + 26376u), c.r[v1].d[0]); CALL(0x00076680u, 0x003D51DCu);
    c.r[gp].d[0] = c.r[s0].d[0] + 0ull;
    li(c, v0, ld32((reg(c, s1) + 26368u)));
    c.budget -= 4;
    { const bool t = c.r[v0].sd[0] > 0; c.r[v1].d[0] = ld16((sp0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003D50F0u | kUnwind; return true; } goto L_003D50F0; } }
    li(c, v0, ld32((reg(c, s1) + 26368u)));
    c.budget -= 1;
L_003D51F0:;
    c.budget -= 2;
    { const bool t = c.r[v0].sd[0] <= 0; li(c, v1, 0u + 1155u);
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = ld16((reg(c, s2) + 26432u)); CALL(0x00076460u, 0x003D5200u);
            c.budget -= 2;
        } else {
            c.r[v0].sd[0] = sx(0xB0000000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 6160ull;
            st32((reg(c, v0)), reg(c, v1));
            c.budget -= 3;
        }
    }
    set_interrupts(c, true);
    c.r[ra].d[0] = ld64((sp0 + 160u));
    c.r[s7].d[0] = ld64((sp0 + 144u));
    c.r[s6].d[0] = ld64((sp0 + 128u));
    c.r[s5].d[0] = ld64((sp0 + 112u));
    c.r[s4].d[0] = ld64((sp0 + 96u));
    c.r[s3].d[0] = ld64((sp0 + 80u));
    c.r[s2].d[0] = ld64((sp0 + 64u));
    c.r[s1].d[0] = ld64((sp0 + 48u));
    c.r[s0].d[0] = ld64((sp0 + 32u));
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 176u);  c.pc = to; return true; }
}
