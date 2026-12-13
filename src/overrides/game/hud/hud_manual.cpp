// Modulo hud: funciones a mano. Lo incluye overrides_manual.cpp; rango de direcciones y evidencia en config/modules.csv.

// FUN_001C8330: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1CB5A0; 8 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool hud_update_hp_bar_001C8330(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 208u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    c.r[a0].d[0] = ld16((reg(c, a0) + 66u));
    c.r[v1].d[0] = c.r[a0].d[0] & 2ull;
    c.budget -= 11;
    { const bool t = c.r[v1].d[0] == 0ull; c.r[a1].d[0] = 0ull + 0ull;
        if (!t) {
            c.r[v1].d[0] = c.r[a0].d[0] & 4ull;
            c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
            c.r[v1].d[0] = c.r[v1].d[0] ^ 1ull;
            c.budget -= 5;
            if (c.r[v1].d[0] != 0ull) {
                c.r[a1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                c.budget -= 1;
            }
        }
    }
    c.budget -= 2;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a0, ld32((reg(c, s2) + 80u)));
        li(c, v0, 0u + 1u);
        li(c, v1, ld32((reg(c, s2) + 68u)));
        li(c, a0, ld32((reg(c, a0) + 164u)));
        c.budget -= 6;
        { const bool t = c.r[v1].d[0] != c.r[v0].d[0]; c.f[20] = ld32((reg(c, a0) + 12u));
            if (!t) {
                c.r[v0].sd[0] = sx(0x41A80000u);
                c.f[0] = reg(c, v0);
                c.budget -= 4;
                st32((sp0 + 204u), c.f[0]);
            } else {
                c.r[v0].sd[0] = sx(0x43950000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 32768ull;
                c.f[0] = reg(c, v0);
                st32((sp0 + 204u), c.f[0]);
                c.budget -= 4;
            }
        }
        c.r[v0].sd[0] = sx(0x42C80000u);
        c.f[0] = ld32((reg(c, s2) + 100u));
        st32((sp0 + 176u), 0u);
        c.f[7] = reg(c, v0);
        st32((sp0 + 180u), 0u);
        c.f[6] = 0u;
        st32((sp0 + 184u), 0u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        li(c, s1, sp0 + 188u);
        c.f[1] = reg(c, v0);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[7]);
        st32((sp0 + 200u), c.f[0]);
        c.f[0] = ld32((sp0 + 200u));
        li(c, v0, ld32((reg(c, s2) + 80u)));
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[6]));
        c.budget -= 18;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; li(c, s0, reg(c, v0) + 672u);
            if (!t) {
                c.f[5] = ld32((sp0 + 200u));
                c.r[v0].sd[0] = sx(0x00470000u);
                c.f[4] = ld32((reg(c, v0) - 32432u));
                c.r[v1].sd[0] = sx(0x00470000u);
                c.f[2] = ld32((reg(c, v1) - 32428u));
                c.r[a3].sd[0] = sx(0x00470000u);
                st32((sp0 + 172u), c.f[1]);
                li(c, a0, reg(c, s2) + 60u);
                c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
                li(c, a2, sp0 + 196u);
                li(c, a3, reg(c, a3) - 32528u);
                li(c, t0, sp0 + 204u);
                c.f[5] = fp::ee::div(c.fcr31, c.f[5], c.f[7]);
                c.r[v0].sd[0] = sx(0x00470000u);
                c.r[v1].sd[0] = sx(0x00470000u);
                c.f[3] = ld32((reg(c, v0) - 32448u));
                c.facc = fp::ee::add(c.fcr31, c.f[6], c.f[4]);
                c.f[1] = ld32((reg(c, v1) - 32424u));
                c.r[v0].sd[0] = sx(0x00470000u);
                c.f[0] = ld32((reg(c, v0) - 32444u));
                c.f[3] = fp::ee::sub(c.fcr31, c.f[3], c.f[4]);
                li(c, v1, ld32((reg(c, s0) + 164u)));
                c.f[3] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[3]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[2]);
                c.r[v0].sd[0] = sx(0x00470000u);
                c.facc = fp::ee::add(c.fcr31, c.f[6], c.f[2]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[0]);
                st32((sp0 + 164u), c.f[0]);
                c.f[0] = ld32((reg(c, v0) - 32440u));
                c.facc = fp::ee::add(c.fcr31, c.f[6], c.f[1]);
                st32((sp0 + 160u), c.f[3]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[0]);
                st32((sp0 + 168u), c.f[0]);
                ld128((sp0 + 160u) & ~15u, c.r[v0]);
                st128((sp0 + 176u) & ~15u, c.r[v0]);
                st32((reg(c, s1)), c.f[20]);
                ld128((sp0 + 176u) & ~15u, c.r[t1]);
                st128((reg(c, v1) + 16u) & ~15u, c.r[t1]);
                li(c, v0, ld32((reg(c, s0) + 164u)));
                st128((reg(c, v0) + 48u) & ~15u, c.r[t1]);
                c.budget -= 43;
                st32((sp0 + 196u), c.f[5]); CALL(0x001CB5A0u, 0x001C84A8u);
                li(c, a0, ld32((reg(c, s0) + 12u)));
                li(c, t9, ld32((reg(c, a0) + 16u)));
                li(c, t9, ld32((reg(c, t9) + 28u)));
                c.budget -= 5;
                c.r[a1].d[0] = 0ull + 0ull; VCALL(0x001C84BCu);
                c.r[v0].sd[0] = sx(0x3F800000u);
                c.budget -= 3;
                st32((sp0 + 200u), reg(c, v0));
            } else {
                li(c, a0, ld32((reg(c, s0) + 12u)));
                li(c, t9, ld32((reg(c, a0) + 16u)));
                li(c, t9, ld32((reg(c, t9) + 28u)));
                c.budget -= 5;
                li(c, a1, 0u + 1u); VCALL(0x001C84DCu);
                c.f[0] = ld32((reg(c, s2) + 100u));
                c.r[v0].sd[0] = sx(0x42C80000u);
                c.f[1] = reg(c, v0);
                c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
                st32((sp0 + 200u), c.f[0]);
                c.budget -= 6;
            }
        }
        c.r[v0].sd[0] = sx(0x00470000u);
        c.r[v1].sd[0] = sx(0x00470000u);
        c.f[7] = ld32((reg(c, v0) - 32464u));
        li(c, t1, ld32((reg(c, s2) + 80u)));
        c.f[3] = ld32((reg(c, v1) - 32460u));
        c.r[a3].sd[0] = sx(0x00470000u);
        c.f[4] = 0u;
        li(c, a0, reg(c, s2) + 60u);
        c.f[6] = ld32((sp0 + 200u));
        li(c, a2, sp0 + 200u);
        li(c, a3, reg(c, a3) - 32528u);
        li(c, t0, sp0 + 204u);
        c.r[v0].sd[0] = sx(0x00470000u);
        li(c, s0, reg(c, t1) + 224u);
        c.f[5] = ld32((reg(c, v0) - 32480u));
        c.r[v1].sd[0] = sx(0x00470000u);
        c.f[1] = ld32((reg(c, v1) - 32456u));
        c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
        c.facc = fp::ee::add(c.fcr31, c.f[4], c.f[7]);
        c.r[v0].sd[0] = sx(0x00470000u);
        c.f[2] = ld32((reg(c, v0) - 32476u));
        c.f[5] = fp::ee::sub(c.fcr31, c.f[5], c.f[7]);
        c.f[5] = fp::ee::madd(c.fcr31, c.facc, c.f[6], c.f[5]);
        c.r[v0].sd[0] = sx(0x00470000u);
        c.f[0] = ld32((reg(c, v0) - 32472u));
        c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
        c.facc = fp::ee::add(c.fcr31, c.f[4], c.f[3]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 124u), reg(c, v0));
        li(c, v0, ld32((reg(c, t1) + 388u)));
        c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[6], c.f[2]);
        c.facc = fp::ee::add(c.fcr31, c.f[4], c.f[1]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[6], c.f[0]);
        st32((sp0 + 112u), c.f[5]);
        st32((sp0 + 116u), c.f[2]);
        st32((sp0 + 120u), c.f[0]);
        ld128((sp0 + 112u) & ~15u, c.r[v1]);
        st128((sp0 + 176u) & ~15u, c.r[v1]);
        st32((reg(c, s1)), c.f[20]);
        ld128((sp0 + 176u) & ~15u, c.r[v1]);
        st128((reg(c, v0) + 16u) & ~15u, c.r[v1]);
        li(c, v0, ld32((reg(c, t1) + 388u)));
        c.budget -= 45;
        st128((reg(c, v0) + 48u) & ~15u, c.r[v1]); CALL(0x001CB5A0u, 0x001C85A8u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            li(c, a0, ld32((reg(c, s0) + 12u)));
            li(c, t9, ld32((reg(c, a0) + 16u)));
            li(c, t9, ld32((reg(c, t9) + 28u)));
            c.budget -= 5;
            c.r[a1].d[0] = 0ull + 0ull; VCALL(0x001C86BCu);
            c.budget -= 2;
            c.f[1] = ld32((reg(c, s2) + 104u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x001C85B4u | kUnwind; return true; }
        } else {
            c.f[1] = ld32((reg(c, s2) + 104u));
            c.budget -= 1;
        }
        c.r[v0].sd[0] = sx(0x42C80000u);
        c.f[2] = reg(c, v0);
        c.f[0] = 0u;
        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[2]);
        st32((sp0 + 200u), c.f[1]);
        c.f[1] = ld32((sp0 + 200u));
        li(c, v0, ld32((reg(c, s2) + 80u)));
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 11;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; li(c, s0, reg(c, v0) + 448u);
            if (t) {
                li(c, a0, ld32((reg(c, s0) + 12u)));
                li(c, t9, ld32((reg(c, a0) + 16u)));
                li(c, t9, ld32((reg(c, t9) + 28u)));
                c.budget -= 5;
                li(c, a1, 0u + 1u); VCALL(0x001C86D8u);
                c.f[0] = ld32((reg(c, s2) + 104u));
                c.r[v0].sd[0] = sx(0x42C80000u);
                c.f[1] = reg(c, v0);
                c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
                c.budget -= 9;
                st32((sp0 + 200u), c.f[0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x001C8628u | kUnwind; return true; }
            } else {
                c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[2]);
                c.r[a3].sd[0] = sx(0x00470000u);
                li(c, a0, reg(c, s2) + 60u);
                c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
                li(c, a2, sp0 + 192u);
                li(c, a3, reg(c, a3) - 32528u);
                li(c, t0, sp0 + 204u);
                c.budget -= 11;
                st32((sp0 + 192u), c.f[0]); CALL(0x001CB5A0u, 0x001C860Cu);
                li(c, a0, ld32((reg(c, s0) + 12u)));
                li(c, t9, ld32((reg(c, a0) + 16u)));
                li(c, t9, ld32((reg(c, t9) + 28u)));
                c.budget -= 5;
                c.r[a1].d[0] = 0ull + 0ull; VCALL(0x001C8620u);
                c.r[v0].sd[0] = sx(0x3F800000u);
                st32((sp0 + 200u), reg(c, v0));
                c.budget -= 2;
            }
        }
        li(c, s0, ld32((reg(c, s2) + 80u)));
        c.r[a3].sd[0] = sx(0x00470000u);
        li(c, a0, reg(c, s2) + 60u);
        li(c, a2, sp0 + 200u);
        li(c, a3, reg(c, a3) - 32528u);
        li(c, t0, sp0 + 204u);
        c.budget -= 8;
        c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x001CB5A0u, 0x001C8648u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            li(c, a0, ld32((reg(c, s0) + 12u)));
            li(c, t9, ld32((reg(c, a0) + 16u)));
            li(c, t9, ld32((reg(c, t9) + 28u)));
            c.budget -= 5;
            c.r[a1].d[0] = 0ull + 0ull; VCALL(0x001C8710u);
            c.budget -= 2;
            c.r[v1].d[0] = ld16((reg(c, s2) + 116u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x001C8654u | kUnwind; return true; }
        } else {
            c.r[v1].d[0] = ld16((reg(c, s2) + 116u));
            c.budget -= 1;
        }
        c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
        c.budget -= 3;
        { const bool t = c.r[v1].d[0] != 0ull; c.r[s1].d[0] = 0ull + 0ull;
            if (t) {
                c.r[s0].d[0] = 0ull + 0ull;
                c.budget -= 1;
                { bool again;
                do {
                    li(c, v0, ld32((reg(c, s2) + 76u)));
                    li(c, v0, reg(c, v0) + reg(c, s0));
                    li(c, a0, ld32((reg(c, v0) + 780u)));
                    li(c, t9, ld32((reg(c, a0) + 16u)));
                    li(c, t9, ld32((reg(c, t9) + 28u)));
                    c.budget -= 7;
                    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x001C8738u);
                    c.r[v1].d[0] = ld16((reg(c, s2) + 116u));
                    li(c, s1, reg(c, s1) + 1u);
                    c.r[v1].d[0] = c.r[s1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    again = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 384u);
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001C871Cu | kUnwind; return true; } }
                } while (again); }
                c.budget -= 2;
                c.r[v1].d[0] = ld16((reg(c, s2) + 118u));
                if (c.budget < 0 && preempt(c)) { c.pc = 0x001C8664u | kUnwind; return true; }
            } else {
                c.r[v1].d[0] = ld16((reg(c, s2) + 118u));
                c.budget -= 1;
            }
        }
        c.budget -= 2;
        if (c.r[v1].d[0] != 0ull) {
            c.r[s1].d[0] = 0ull + 0ull;
            c.r[s0].d[0] = 0ull + 0ull;
            c.budget -= 2;
            { bool again;
            do {
                li(c, v0, ld32((reg(c, s2) + 76u)));
                li(c, v0, reg(c, v0) + reg(c, s0));
                li(c, a0, ld32((reg(c, v0) + 2316u)));
                li(c, t9, ld32((reg(c, a0) + 16u)));
                li(c, t9, ld32((reg(c, t9) + 28u)));
                c.budget -= 7;
                c.r[a1].d[0] = 0ull + 0ull; VCALL(0x001C8690u);
                li(c, s1, reg(c, s1) + 1u);
                c.r[v1].d[0] = c.r[s1].sd[0] < 3ll ? 1ull : 0ull;
                c.budget -= 4;
                again = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 384u);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001C8674u | kUnwind; return true; } }
            } while (again); }
        }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 208u);  c.pc = to; return true; }
}

// FUN_001C90C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 14A0B0, 14C5F0, 1C7E70, 1CB270, 1CB420, 1D8740; 5 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_001C90C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
L_001C90C0:;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    li(c, v0, 0u + 255u);
    st64((sp0 + 112u), c.r[ra].d[0]);
    st128((sp0 + 96u) & ~15u, c.r[s6]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    c.r[s6].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    c.r[s5].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    st32((reg(c, a0) + 60u), reg(c, s6));
    c.r[v1].d[0] = ld16((reg(c, a0) + 64u));
    c.budget -= 16;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; c.r[s4].d[0] = c.r[a0].d[0] + 0ull;  if (t) { goto L_001C9200; } }
    c.budget -= 2;
    li(c, a0, 0u + 36u); CALL(0x00100590u, 0x001C9108u);
L_001C9108:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].sd[0] = sx(0x004C0000u);
        c.r[v1].sd[0] = sx(0x004C0000u);
        li(c, a0, reg(c, a0) - 2312u);
        li(c, v1, reg(c, v1) - 1888u);
        st32((reg(c, v0) + 12u), reg(c, a0));
        st32((reg(c, v0)), 0u);
        st16((reg(c, v0) + 6u), static_cast<std::uint16_t>(0u));
        st32((reg(c, v0) + 8u), 0u);
        st32((reg(c, v0) + 12u), reg(c, v1));
        c.budget -= 11;
        st32((reg(c, v0) + 16u), 0u);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x001C9110u | kUnwind; return true; }
    }
L_001C9110:;
    st32((reg(c, s4) + 92u), reg(c, v0));
    c.r[v1].d[0] = ld16((reg(c, s4) + 64u));
    li(c, v0, ld32((reg(c, s4) + 92u)));
    st16((reg(c, v0) + 4u), static_cast<std::uint16_t>(reg(c, v1)));
    li(c, v1, ld32((reg(c, s4) + 68u)));
    li(c, v0, ld32((reg(c, s4) + 92u)));
    st32((reg(c, v0) + 8u), reg(c, v1));
    li(c, a0, ld32((reg(c, s4) + 92u)));
    li(c, t9, ld32((reg(c, a0) + 12u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 12;
    c.r[a1].d[0] = c.r[s5].d[0] + 0ull; VCALL(0x001C9140u);
L_001C9140:;
    c.budget -= 2;
    li(c, a0, 0u + 48u); CALL(0x00100590u, 0x001C9148u);
L_001C9148:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].sd[0] = sx(0x004C0000u);
        c.r[v1].sd[0] = sx(0x004C0000u);
        li(c, a0, reg(c, a0) - 2312u);
        li(c, v1, reg(c, v1) - 1920u);
        st32((reg(c, v0) + 12u), reg(c, a0));
        st32((reg(c, v0)), 0u);
        st16((reg(c, v0) + 6u), static_cast<std::uint16_t>(0u));
        st32((reg(c, v0) + 8u), 0u);
        st32((reg(c, v0) + 12u), reg(c, v1));
        c.budget -= 11;
        st32((reg(c, v0) + 16u), 0u);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x001C9150u | kUnwind; return true; }
    }
L_001C9150:;
    st32((reg(c, s4) + 84u), reg(c, v0));
    li(c, v1, ld32((reg(c, s4) + 68u)));
    li(c, v0, ld32((reg(c, s4) + 84u)));
    st32((reg(c, v0) + 8u), reg(c, v1));
    c.r[v1].d[0] = ld16((reg(c, s4) + 64u));
    li(c, v0, ld32((reg(c, s4) + 84u)));
    st16((reg(c, v0) + 4u), static_cast<std::uint16_t>(reg(c, v1)));
    li(c, a0, ld32((reg(c, s4) + 84u)));
    li(c, t9, ld32((reg(c, a0) + 12u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 12;
    c.r[a1].d[0] = c.r[s5].d[0] + 0ull; VCALL(0x001C9180u);
L_001C9180:;
    c.budget -= 2;
    li(c, a0, 0u + 28u); CALL(0x00100590u, 0x001C9188u);
L_001C9188:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].sd[0] = sx(0x004C0000u);
        c.r[v1].sd[0] = sx(0x004C0000u);
        li(c, a0, reg(c, a0) - 2312u);
        li(c, v1, reg(c, v1) - 1952u);
        st32((reg(c, v0) + 12u), reg(c, a0));
        st32((reg(c, v0)), 0u);
        st16((reg(c, v0) + 6u), static_cast<std::uint16_t>(0u));
        st32((reg(c, v0) + 8u), 0u);
        st32((reg(c, v0) + 12u), reg(c, v1));
        c.budget -= 11;
        st32((reg(c, v0) + 16u), 0u);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x001C9190u | kUnwind; return true; }
    }
L_001C9190:;
    st32((reg(c, s4) + 88u), reg(c, v0));
    li(c, v1, ld32((reg(c, s4) + 68u)));
    li(c, v0, ld32((reg(c, s4) + 88u)));
    st32((reg(c, v0) + 8u), reg(c, v1));
    c.r[v1].d[0] = ld16((reg(c, s4) + 64u));
    li(c, v0, ld32((reg(c, s4) + 88u)));
    st16((reg(c, v0) + 4u), static_cast<std::uint16_t>(reg(c, v1)));
    li(c, a0, ld32((reg(c, s4) + 88u)));
    li(c, t9, ld32((reg(c, a0) + 12u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 12;
    c.r[a1].d[0] = c.r[s5].d[0] + 0ull; VCALL(0x001C91C0u);
L_001C91C0:;
    c.budget -= 2;
    li(c, a0, 0u + 24u); CALL(0x00100590u, 0x001C91C8u);
L_001C91C8:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].sd[0] = sx(0x004C0000u);
        c.r[v1].sd[0] = sx(0x004C0000u);
        li(c, a0, reg(c, a0) - 2312u);
        li(c, v1, reg(c, v1) - 1984u);
        st32((reg(c, v0) + 12u), reg(c, a0));
        st32((reg(c, v0)), 0u);
        st16((reg(c, v0) + 6u), static_cast<std::uint16_t>(0u));
        st32((reg(c, v0) + 8u), 0u);
        st32((reg(c, v0) + 12u), reg(c, v1));
        c.budget -= 11;
        st32((reg(c, v0) + 16u), 0u);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x001C91D0u | kUnwind; return true; }
    }
L_001C91D0:;
    st32((reg(c, s4) + 96u), reg(c, v0));
    li(c, v1, ld32((reg(c, s4) + 68u)));
    li(c, v0, ld32((reg(c, s4) + 96u)));
    st32((reg(c, v0) + 8u), reg(c, v1));
    c.r[v1].d[0] = ld16((reg(c, s4) + 64u));
    li(c, v0, ld32((reg(c, s4) + 96u)));
    st16((reg(c, v0) + 4u), static_cast<std::uint16_t>(reg(c, v1)));
    li(c, a0, ld32((reg(c, s4) + 96u)));
    li(c, t9, ld32((reg(c, a0) + 12u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 12;
    c.r[a1].d[0] = c.r[s5].d[0] + 0ull; VCALL(0x001C9200u);
L_001C9200:;
    c.budget -= 2;
    li(c, a0, 0u + 912u); CALL(0x00100480u, 0x001C9208u);
L_001C9208:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;  if (t) { goto L_001C9234; } }
    c.r[a1].sd[0] = sx(0x00150000u);
    c.r[a2].sd[0] = sx(0x00150000u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    li(c, a1, reg(c, a1) - 23680u);
    li(c, a2, reg(c, a2) - 24032u);
    li(c, a3, 0u + 224u);
    c.budget -= 8;
    li(c, t0, 0u + 4u); CALL(0x001022A0u, 0x001C9230u);
L_001C9230:;
    c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 1;
L_001C9234:;
    st32((reg(c, s4) + 80u), reg(c, s0));
    c.r[s3].d[0] = 0ull + 0ull;
    li(c, v1, ld32((reg(c, gp) - 32124u)));
    c.r[s0].d[0] = 0ull + 0ull;
    li(c, v0, ld32((reg(c, s5) + 12u)));
    li(c, v1, reg(c, v1) << 6);
    li(c, s2, reg(c, v0) + reg(c, v1));
    c.budget -= 7;
L_001C9250:;
    li(c, v0, ld32((reg(c, s4) + 80u)));
    li(c, a1, 0u + 4u);
    c.budget -= 4;
    li(c, a0, reg(c, v0) + reg(c, s0)); CALL(0x0014A0B0u, 0x001C9260u);
L_001C9260:;
    li(c, v1, ld32((reg(c, s4) + 68u)));
    li(c, v0, 0u + 1u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, v0, ld32((reg(c, s4) + 80u)));
        c.r[v1].sd[0] = sx(0x41B00000u);
        c.r[s1].d[0] = 0ull + 0ull;
        li(c, v0, reg(c, v0) + reg(c, s0));
        c.budget -= 6;
        st32((reg(c, v0) + 32u), reg(c, v1));
    } else {
        c.r[s1].d[0] = c.r[v0].d[0] & 255ull;
        li(c, v0, ld32((reg(c, s4) + 80u)));
        c.r[v1].sd[0] = sx(0x43950000u);
        c.r[v1].d[0] = c.r[v1].d[0] | 32768ull;
        li(c, v0, reg(c, v0) + reg(c, s0));
        st32((reg(c, v0) + 32u), reg(c, v1));
        c.budget -= 6;
    }
    c.r[v0].sd[0] = sx(0x3C230000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 55050ull;
    li(c, a0, ld32((reg(c, s4) + 80u)));
    c.r[v0].sd[0] = sx(0x457F0000u);
    c.r[a1].sd[0] = sx(0x41E00000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 63488ull;
    c.f[1] = reg(c, v0);
    c.f[0] = 0u;
    c.f[2] = reg(c, s3);
    li(c, v0, reg(c, a0) + reg(c, s0));
    st32((reg(c, v0) + 36u), reg(c, a1));
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    li(c, v0, ld32((reg(c, s4) + 80u)));
    c.f[0] = fp::cvt_s_w(c.f[2]);
    c.f[3] = reg(c, v1);
    li(c, a0, reg(c, v0) + reg(c, s0));
    c.budget -= 18;
    c.f[12] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[0]); CALL(0x0014C5F0u, 0x001C92E8u);
L_001C92E8:;
    c.r[v0].d[0] = c.r[s3].d[0] & 1ull;
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001C9608; } }
    c.r[v0].d[0] = c.r[s3].d[0] & 2ull;
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_001C9358; } }
    c.r[v0].sd[0] = sx(0x00470000u);
    li(c, v1, ld32((reg(c, s4) + 80u)));
    ld128((reg(c, v0) - 32464u) & ~15u, c.r[a1]);
    c.r[a2].d[0] = 0ull + 0ull;
    li(c, a0, reg(c, v1) + reg(c, s0));
    c.r[v0].d[0] = ld16((reg(c, a0) + 168u));
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 9;
    { const bool t = c.r[at].d[0] == 0ull; st128((sp0 + 192u) & ~15u, c.r[a1]);  if (t) { goto L_001C93A8; } }
    c.budget -= 1;
L_001C9328:;
    c.r[v0].d[0] = c.r[a2].d[0] & 65535ull;
    li(c, v1, reg(c, v0) << 4);
    li(c, a2, reg(c, a2) + 1u);
    li(c, v0, ld32((reg(c, a0) + 164u)));
    li(c, v0, reg(c, v0) + reg(c, v1));
    st128((reg(c, v0)) & ~15u, c.r[a1]);
    c.r[v0].d[0] = ld16((reg(c, a0) + 168u));
    c.r[v0].d[0] = c.r[a2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 10;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001C9328u | kUnwind; return true; } goto L_001C9328; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { goto L_001C93A8; } }
L_001C9358:;
    c.r[v0].sd[0] = sx(0x00470000u);
    ld128((reg(c, v0) - 32432u) & ~15u, c.r[a1]);
    c.r[a2].d[0] = 0ull + 0ull;
    li(c, v0, ld32((reg(c, s4) + 80u)));
    li(c, a0, reg(c, v0) + reg(c, s0));
    c.r[v0].d[0] = ld16((reg(c, a0) + 168u));
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 9;
    { const bool t = c.r[at].d[0] == 0ull; st128((sp0 + 176u) & ~15u, c.r[a1]);  if (t) { goto L_001C93A8; } }
    c.budget -= 1;
L_001C9380:;
    c.r[v0].d[0] = c.r[a2].d[0] & 65535ull;
    li(c, v1, reg(c, v0) << 4);
    li(c, a2, reg(c, a2) + 1u);
    li(c, v0, ld32((reg(c, a0) + 164u)));
    li(c, v0, reg(c, v0) + reg(c, v1));
    st128((reg(c, v0)) & ~15u, c.r[a1]);
    c.r[v0].d[0] = ld16((reg(c, a0) + 168u));
    c.r[v0].d[0] = c.r[a2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 10;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001C9380u | kUnwind; return true; } goto L_001C9380; } }
L_001C93A8:;
    li(c, v0, ld32((reg(c, s4) + 80u)));
    c.r[a2].d[0] = c.r[s1].d[0] + 0ull;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    c.r[a3].d[0] = 0ull + 0ull;
    c.budget -= 6;
    li(c, a0, reg(c, v0) + reg(c, s0)); CALL(0x001CB420u, 0x001C93C0u);
L_001C93C0:;
    li(c, s3, reg(c, s3) + 1u);
    c.r[v0].d[0] = c.r[s3].sd[0] < 4ll ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 224u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001C9250u | kUnwind; return true; } goto L_001C9250; } }
    c.budget -= 2;
    li(c, a0, 0u + 3472u); CALL(0x00100480u, 0x001C93D8u);
L_001C93D8:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;  if (t) { goto L_001C9404; } }
    c.r[a1].sd[0] = sx(0x00150000u);
    c.r[a2].sd[0] = sx(0x00150000u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    li(c, a1, reg(c, a1) - 15808u);
    li(c, a2, reg(c, a2) - 16208u);
    li(c, a3, 0u + 384u);
    c.budget -= 8;
    li(c, t0, 0u + 9u); CALL(0x001022A0u, 0x001C9400u);
L_001C9400:;
    c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 1;
L_001C9404:;
    st32((reg(c, s4) + 76u), reg(c, s0));
    c.r[s1].d[0] = c.r[s0].d[0] + 0ull;
    c.r[s0].d[0] = 0ull + 0ull;
    c.budget -= 3;
L_001C9410:;
    li(c, t9, ld32((reg(c, s1) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 20u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x001C9420u);
L_001C9420:;
    for (;;) {
        c.r[at].d[0] = c.r[s0].d[0] < static_cast<std::uint64_t>(9ll) ? 1ull : 0ull;
        c.budget -= 3;
        { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_001C9510; } }
        c.r[v1].sd[0] = sx(0x00470000u);
        li(c, v0, reg(c, s0) << 2);
        li(c, v1, reg(c, v1) - 31312u);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, ld32((reg(c, v0))));
        c.budget -= 7;
        { const std::uint32_t tt = reg(c, v0); c.pc = tt; switch (tt) { case 0x001C90C0u: goto L_001C90C0; case 0x001C9108u: goto L_001C9108; case 0x001C9110u: goto L_001C9110; case 0x001C9140u: goto L_001C9140; case 0x001C9148u: goto L_001C9148; case 0x001C9150u: goto L_001C9150; case 0x001C9180u: goto L_001C9180; case 0x001C9188u: goto L_001C9188; case 0x001C9190u: goto L_001C9190; case 0x001C91C0u: goto L_001C91C0; case 0x001C91C8u: goto L_001C91C8; case 0x001C91D0u: goto L_001C91D0; case 0x001C9200u: goto L_001C9200; case 0x001C9208u: goto L_001C9208; case 0x001C9230u: goto L_001C9230; case 0x001C9250u: goto L_001C9250; case 0x001C9260u: goto L_001C9260; case 0x001C92E8u: goto L_001C92E8; case 0x001C9328u: goto L_001C9328; case 0x001C9380u: goto L_001C9380; case 0x001C93A8u: goto L_001C93A8; case 0x001C93C0u: goto L_001C93C0; case 0x001C93D8u: goto L_001C93D8; case 0x001C9400u: goto L_001C9400; case 0x001C9410u: goto L_001C9410; case 0x001C9420u: goto L_001C9420; case 0x001C9448u: goto L_001C9448; case 0x001C9488u: goto L_001C9488; case 0x001C94C0u: goto L_001C94C0; case 0x001C94D4u: goto L_001C94D4; case 0x001C94E8u: goto L_001C94E8; case 0x001C9500u: goto L_001C9500; case 0x001C9510u: goto L_001C9510; case 0x001C9524u: goto L_001C9524; case 0x001C9550u: goto L_001C9550; case 0x001C9630u: goto L_001C9630; default: break; } return tail(c, tt, depth); }
        break;
    }
L_001C9448:;
    li(c, v1, ld32((reg(c, s4) + 68u)));
    li(c, v0, 0u + 1u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, v1, ld32((reg(c, gp) - 32120u)));
        li(c, v0, ld32((reg(c, s5) + 12u)));
        li(c, v1, reg(c, v1) << 6);
        c.budget -= 5;
        { const bool t = 0ull == 0ull; li(c, s2, reg(c, v0) + reg(c, v1));  if (t) { goto L_001C9510; } }
    }
    li(c, v1, ld32((reg(c, gp) - 32116u)));
    li(c, v0, ld32((reg(c, s5) + 12u)));
    li(c, v1, reg(c, v1) << 6);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; li(c, s2, reg(c, v0) + reg(c, v1));  if (t) { goto L_001C9510; } }
L_001C9488:;
    c.r[a0].d[0] = ld16((reg(c, s4) + 64u));
    li(c, v0, 0u + 255u);
    c.budget -= 4;
    { const bool t = c.r[a0].d[0] == c.r[v0].d[0];  if (t) { goto L_001C9668; } }
    c.r[v0].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull + 0ull;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x001C94C0u | kUnwind; return true; }
    } else {
        c.r[at].d[0] = c.r[a0].sd[0] < 38ll ? 1ull : 0ull;
        c.budget -= 3;
        if (c.r[at].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        } else {
            c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(2ll);
            c.budget -= 2;
        }
    }
L_001C94C0:;
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_001C9668; } }
    c.budget -= 2;
    CALL(0x001D8740u, 0x001C94D4u);
L_001C94D4:;
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, v0, ld32((reg(c, s6) + 12u)));
    li(c, v1, reg(c, v1) << 6);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; li(c, s2, reg(c, v0) + reg(c, v1));  if (t) { goto L_001C9510; } }
L_001C94E8:;
    li(c, v1, ld32((reg(c, gp) - 32108u)));
    li(c, v0, ld32((reg(c, s5) + 12u)));
    li(c, v1, reg(c, v1) << 6);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; li(c, s2, reg(c, v0) + reg(c, v1));  if (t) { goto L_001C9510; } }
L_001C9500:;
    li(c, v1, ld32((reg(c, gp) - 32104u)));
    li(c, v0, ld32((reg(c, s5) + 12u)));
    li(c, v1, reg(c, v1) << 6);
    li(c, s2, reg(c, v0) + reg(c, v1));
    c.budget -= 4;
L_001C9510:;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    c.r[a2].d[0] = 0ull + 0ull;
    c.budget -= 5;
    c.r[a3].d[0] = 0ull + 0ull; CALL(0x001CB270u, 0x001C9524u);
L_001C9524:;
    li(c, s0, reg(c, s0) + 1u);
    c.r[v0].d[0] = c.r[s0].sd[0] < 9ll ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 384u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001C9410u | kUnwind; return true; } goto L_001C9410; } }
    st32((reg(c, s4) + 112u), 0u);
    c.r[v0].sd[0] = sx(0x43480000u);
    st32((reg(c, s4) + 104u), reg(c, v0));
    c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
    st32((reg(c, s4) + 100u), reg(c, v0));
    c.budget -= 7;
    st32((reg(c, s4) + 108u), 0u); CALL(0x001C7E70u, 0x001C9550u);
L_001C9550:;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 112u));
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 10;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
L_001C9608:;
    c.r[v0].sd[0] = sx(0x00470000u);
    li(c, v1, ld32((reg(c, s4) + 80u)));
    ld128((reg(c, v0) - 32496u) & ~15u, c.r[a1]);
    c.r[a2].d[0] = 0ull + 0ull;
    li(c, a0, reg(c, v1) + reg(c, s0));
    c.r[v0].d[0] = ld16((reg(c, a0) + 168u));
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 9;
    { const bool t = c.r[at].d[0] == 0ull; st128((sp0 + 208u) & ~15u, c.r[a1]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001C93A8u | kUnwind; return true; } goto L_001C93A8; } }
    c.budget -= 1;
L_001C9630:;
    { bool again;
    do {
        c.r[v0].d[0] = c.r[a2].d[0] & 65535ull;
        li(c, v1, reg(c, v0) << 4);
        li(c, a2, reg(c, a2) + 1u);
        li(c, v0, ld32((reg(c, a0) + 164u)));
        li(c, v0, reg(c, v0) + reg(c, v1));
        st128((reg(c, v0)) & ~15u, c.r[a1]);
        c.r[v0].d[0] = ld16((reg(c, a0) + 168u));
        c.r[v0].d[0] = c.r[a2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 10;
        again = c.r[v0].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001C9630u | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001C93A8u | kUnwind; return true; } goto L_001C93A8; } }
L_001C9668:;
    li(c, v1, ld32((reg(c, gp) - 32112u)));
    li(c, v0, ld32((reg(c, s6) + 12u)));
    li(c, v1, reg(c, v1) << 6);
    c.budget -= 5;
    { const bool t = 0ull == 0ull; li(c, s2, reg(c, v0) + reg(c, v1));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001C9510u | kUnwind; return true; } goto L_001C9510; } }
}

// FUN_001C9CF0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 14B7E0, 14C5C0, 14C710; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_001C9CF0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st32((reg(c, a0)), reg(c, a1));
    li(c, v0, ld32((reg(c, a0))));
    li(c, v1, ld32((reg(c, gp) - 32160u)));
    li(c, v0, ld32((reg(c, v0) + 12u)));
    li(c, a0, 0u + 448u);
    li(c, v1, reg(c, v1) << 6);
    c.budget -= 14;
    li(c, s0, reg(c, v0) + reg(c, v1)); CALL(0x00100590u, 0x001C9D28u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 1u); CALL(0x0014B7E0u, 0x001C9D3Cu);
        }
    }
    st32((reg(c, s1) + 16u), reg(c, s2));
    li(c, a0, ld32((reg(c, s1) + 16u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 20u)));
    c.budget -= 6;
    VCALL(0x001C9D54u);
    li(c, v1, ld32((reg(c, s1) + 8u)));
    c.r[v0].sd[0] = sx(0x00470000u);
    li(c, a0, ld32((reg(c, s1) + 16u)));
    li(c, v0, reg(c, v0) - 32560u);
    c.r[v1].d[0] = c.r[v1].d[0] ^ 1ull;
    c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
    li(c, v1, reg(c, v1) << 4);
    c.budget -= 9;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x0014C5C0u, 0x001C9D78u);
    c.r[v0].d[0] = ld16((reg(c, s0) + 52u));
    c.budget -= 3;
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
    li(c, v0, ld32((reg(c, s1) + 16u)));
    st32((reg(c, v0) + 164u), c.f[0]);
    c.r[v0].d[0] = ld16((reg(c, s0) + 54u));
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
    li(c, a0, ld32((reg(c, s1) + 16u)));
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 64u), reg(c, v0));
    st32((sp0 + 68u), reg(c, v0));
    st32((sp0 + 72u), reg(c, v0));
    st32((sp0 + 76u), reg(c, v0));
    ld128((sp0 + 64u) & ~15u, c.r[v1]);
    st32((reg(c, a0) + 168u), c.f[0]);
    li(c, v0, ld32((reg(c, s1) + 16u)));
    st128((reg(c, v0) + 192u) & ~15u, c.r[v1]);
    c.r[v0].d[0] = ld16((reg(c, s0) + 52u));
    c.budget -= 13;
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
    li(c, v0, ld32((reg(c, s1) + 16u)));
    st32((reg(c, v0) + 180u), c.f[0]);
    c.r[v0].d[0] = ld16((reg(c, s0) + 54u));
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
    li(c, v0, ld32((reg(c, s1) + 16u)));
    st32((reg(c, v0) + 184u), c.f[0]);
    li(c, v0, ld32((reg(c, s1) + 16u)));
    st32((reg(c, v0) + 416u), 0u);
    li(c, v0, ld32((reg(c, s1) + 16u)));
    st32((reg(c, v0) + 160u), reg(c, s0));
    c.budget -= 8;
    li(c, a0, ld32((reg(c, s1) + 16u))); CALL(0x0014C710u, 0x001C9EA0u);
    li(c, a0, ld32((reg(c, s1) + 16u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x001C9EB4u);
    st32((reg(c, s1) + 24u), 0u);
    st32((reg(c, s1) + 20u), 0u);
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 8;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
}
