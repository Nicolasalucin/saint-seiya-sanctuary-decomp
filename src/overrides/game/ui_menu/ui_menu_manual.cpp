// Modulo ui_menu: funciones a mano. Lo incluye overrides_manual.cpp; rango de direcciones y evidencia en config/modules.csv.

// FUN_001DB290: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1AF5B0, 1DB870. Evidencia: traduccion. Confianza: baja.
bool vec_func_001DB290(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    c.f[0] = 0u;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    c.f[1] = ld32((reg(c, a0) + 40u));
    c.f[2] = ld32((reg(c, a0) + 12u));
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[1] = fp::ee::msub(c.fcr31, c.facc, c.f[2], c.f[12]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 13;
    { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, a0) + 40u), c.f[1]);
        if (!t) {
            c.budget -= 2;
            CALL(0x001AF5B0u, 0x001DB2CCu);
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
            c.r[v0].sd[0] = sx(0x44FF0000u);
            c.f[0] = reg(c, v1);
            c.r[v0].d[0] = c.r[v0].d[0] | 24576ull;
            c.f[2] = reg(c, v0);
            c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
            c.r[v0].sd[0] = sx(0x40A00000u);
            c.f[1] = reg(c, v0);
            c.f[0] = 0u;
            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 13;
            c.f[20] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]); CALL(0x001AF5B0u, 0x001DB330u);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                st32((reg(c, s0) + 32u), c.f[20]);
            } else {
                c.f[20] = c.f[20] ^ fp::kSign;
                st32((reg(c, s0) + 32u), c.f[20]);
                c.budget -= 2;
            }
            c.budget -= 2;
            CALL(0x001AF5B0u, 0x001DB354u);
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
            c.r[v0].sd[0] = sx(0x44DF0000u);
            c.f[0] = reg(c, v1);
            c.r[v0].d[0] = c.r[v0].d[0] | 24576ull;
            c.f[2] = reg(c, v0);
            c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
            c.r[v0].sd[0] = sx(0x40A00000u);
            c.f[1] = reg(c, v0);
            c.f[0] = 0u;
            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 13;
            c.f[20] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]); CALL(0x001AF5B0u, 0x001DB3B8u);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                c.r[v0].sd[0] = sx(0x3DA30000u);
            } else {
                c.f[20] = c.f[20] ^ fp::kSign;
                c.r[v0].sd[0] = sx(0x3DA30000u);
                c.budget -= 2;
            }
            c.r[v1].d[0] = c.r[v0].d[0] | 55050ull;
            st32((reg(c, s0) + 36u), c.f[20]);
            c.r[v0].sd[0] = sx(0x41400000u);
            st32((reg(c, s0) + 12u), reg(c, v1));
            st32((reg(c, s0) + 40u), reg(c, v0));
            c.budget -= 5;
        }
    }
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 48u), 0u);
    c.f[12] = reg(c, v0);
    st32((sp0 + 52u), 0u);
    st32((sp0 + 60u), reg(c, v0));
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    st32((sp0 + 56u), 0u);
    ld128((reg(c, s0) + 32u) & ~15u, c.r[v0]);
    st128((sp0 + 48u) & ~15u, c.r[v0]);
    li(c, a1, ld32((reg(c, s0) + 4u)));
    c.budget -= 12;
    li(c, a2, sp0 + 48u); CALL(0x001DB870u, 0x001DB418u);
    c.f[1] = ld32((reg(c, s0) + 48u));
    c.r[v1].sd[0] = sx(0x44000000u);
    c.f[0] = reg(c, v1);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 7;
    if (!(!(c.fcr31 & kFpuCondition))) {
        c.f[2] = 0u;
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[2]));
        c.budget -= 5;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.f[1] = ld32((reg(c, s0) + 52u));
            c.r[v1].sd[0] = sx(0x43E00000u);
            c.f[0] = reg(c, v1);
            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
            c.budget -= 7;
            if (!(!(c.fcr31 & kFpuCondition))) {
                fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[2]));
                c.budget -= 3;
                if ((c.fcr31 & kFpuCondition) == 0) {
                    c.budget -= 2;
                    c.r[ra].d[0] = ld64((sp0 + 32u));
                    c.f[20] = ld32((sp0));
                    ld128((sp0 + 16u) & ~15u, c.r[s0]);
                    c.budget -= 4;
                    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
                }
            }
        }
    }
    c.budget -= 2;
    CALL(0x001AF5B0u, 0x001DB480u);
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
    c.r[v0].sd[0] = sx(0x44FF0000u);
    c.f[0] = reg(c, v1);
    c.r[v0].d[0] = c.r[v0].d[0] | 24576ull;
    c.f[2] = reg(c, v0);
    c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.r[v0].sd[0] = sx(0x40A00000u);
    c.f[1] = reg(c, v0);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 13;
    c.f[20] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]); CALL(0x001AF5B0u, 0x001DB4E4u);
    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        st32((reg(c, s0) + 32u), c.f[20]);
    } else {
        c.f[20] = c.f[20] ^ fp::kSign;
        st32((reg(c, s0) + 32u), c.f[20]);
        c.budget -= 2;
    }
    c.budget -= 2;
    CALL(0x001AF5B0u, 0x001DB508u);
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
    c.r[v0].sd[0] = sx(0x44DF0000u);
    c.f[0] = reg(c, v1);
    c.r[v0].d[0] = c.r[v0].d[0] | 24576ull;
    c.f[2] = reg(c, v0);
    c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.r[v0].sd[0] = sx(0x40A00000u);
    c.f[1] = reg(c, v0);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 13;
    c.f[20] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]); CALL(0x001AF5B0u, 0x001DB56Cu);
    c.r[v1].d[0] = c.r[v0].d[0] & 1ull;
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v1].sd[0] = sx(0x3DA30000u);
    } else {
        c.f[20] = c.f[20] ^ fp::kSign;
        c.r[v1].sd[0] = sx(0x3DA30000u);
        c.budget -= 2;
    }
    c.r[a0].d[0] = c.r[v1].d[0] | 55050ull;
    st32((reg(c, s0) + 36u), c.f[20]);
    c.r[v1].sd[0] = sx(0x40800000u);
    st32((reg(c, s0) + 12u), reg(c, a0));
    c.budget -= 6;
    st32((reg(c, s0) + 40u), reg(c, v1));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x001DB470u | kUnwind; return true; }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
}

// FUN_001DB5B0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 11F118, 11F610, 11FCD0, 14C240, 15F020, 15F030, 15F040, 1AF5B0, 1DB870; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_001DB5B0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 4u), c.f[21]);
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull;
    st32((sp0), c.f[20]);
    st32((reg(c, a0) + 16u), reg(c, s0));
    st32((reg(c, a0)), c.f[12]);
    c.budget -= 13;
    li(c, a0, 0u + 384u); CALL(0x00100590u, 0x001DB5E4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 1u); CALL(0x0014C240u, 0x001DB5F8u);
        }
    }
    st32((reg(c, s1) + 4u), reg(c, s2));
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 20u)));
    c.budget -= 6;
    VCALL(0x001DB610u);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    c.r[v0].sd[0] = sx(0x3F4C0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    c.r[v1].sd[0] = sx(0x41700000u);
    c.f[12] = reg(c, v0);
    st32((reg(c, a0) + 160u), reg(c, s0));
    li(c, v0, ld32((reg(c, s1) + 4u)));
    st32((reg(c, v0) + 172u), 0u);
    li(c, v0, ld32((reg(c, s1) + 4u)));
    st32((reg(c, v0) + 176u), 0u);
    li(c, v0, ld32((reg(c, s1) + 4u)));
    st32((reg(c, v0) + 180u), reg(c, v1));
    li(c, v0, ld32((reg(c, s1) + 4u)));
    st32((reg(c, v0) + 184u), reg(c, v1));
    li(c, v0, ld32((reg(c, s1) + 4u)));
    c.budget -= 17;
    li(c, a0, reg(c, v0) + 192u); CALL(0x0015F040u, 0x001DB654u);
    li(c, v1, ld32((reg(c, s1) + 4u)));
    c.r[v0].sd[0] = sx(0x3F4C0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    c.f[12] = reg(c, v0);
    c.budget -= 6;
    li(c, a0, reg(c, v1) + 192u); CALL(0x0015F030u, 0x001DB66Cu);
    li(c, v1, ld32((reg(c, s1) + 4u)));
    c.r[v0].sd[0] = sx(0x3F4C0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    c.f[12] = reg(c, v0);
    c.budget -= 6;
    li(c, a0, reg(c, v1) + 192u); CALL(0x0015F020u, 0x001DB684u);
    c.budget -= 2;
    CALL(0x001AF5B0u, 0x001DB68Cu);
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
    c.r[v0].sd[0] = sx(0x40240000u);
    c.f[0] = reg(c, v1);
    c.r[s0].d[0] = c.r[v0].d[0] << 32;
    c.f[12] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 9;
    CALL(0x0011F118u, 0x001DB6E0u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0011F610u, 0x001DB6ECu);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0011FCD0u, 0x001DB6F4u);
    c.budget -= 2;
    c.f[20] = c.f[0]; CALL(0x001AF5B0u, 0x001DB6FCu);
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
    c.r[v0].sd[0] = sx(0x44FF0000u);
    c.f[0] = reg(c, v1);
    c.r[v0].d[0] = c.r[v0].d[0] | 24576ull;
    c.f[2] = reg(c, v0);
    c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.r[v0].sd[0] = sx(0x40A00000u);
    c.f[1] = reg(c, v0);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 13;
    c.f[21] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]); CALL(0x001AF5B0u, 0x001DB760u);
    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        st32((reg(c, s1) + 32u), c.f[21]);
    } else {
        c.f[21] = c.f[21] ^ fp::kSign;
        st32((reg(c, s1) + 32u), c.f[21]);
        c.budget -= 2;
    }
    c.budget -= 2;
    CALL(0x001AF5B0u, 0x001DB784u);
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
    c.r[v0].sd[0] = sx(0x44DF0000u);
    c.f[0] = reg(c, v1);
    c.r[v0].d[0] = c.r[v0].d[0] | 24576ull;
    c.f[2] = reg(c, v0);
    c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.r[v0].sd[0] = sx(0x40A00000u);
    c.f[1] = reg(c, v0);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 13;
    c.f[21] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]); CALL(0x001AF5B0u, 0x001DB7E8u);
    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v0].sd[0] = sx(0x3DA30000u);
    } else {
        c.f[21] = c.f[21] ^ fp::kSign;
        c.r[v0].sd[0] = sx(0x3DA30000u);
        c.budget -= 2;
    }
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    c.r[v1].d[0] = c.r[v0].d[0] | 55050ull;
    st32((reg(c, s1) + 36u), c.f[21]);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((reg(c, s1) + 12u), reg(c, v1));
    c.f[12] = reg(c, v0);
    st32((reg(c, s1) + 40u), c.f[20]);
    st32((sp0 + 92u), reg(c, v0));
    st32((sp0 + 80u), 0u);
    st32((sp0 + 84u), 0u);
    st32((sp0 + 88u), 0u);
    ld128((reg(c, s1) + 32u) & ~15u, c.r[v0]);
    st128((sp0 + 80u) & ~15u, c.r[v0]);
    li(c, a1, ld32((reg(c, s1) + 4u)));
    c.budget -= 16;
    li(c, a2, sp0 + 80u); CALL(0x001DB870u, 0x001DB844u);
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 8;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
}

// FUN_001DB870: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14C5F0, 15F010; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_001DB870(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[2] = ld32((reg(c, a2) + 8u));
    c.r[v0].sd[0] = sx(0x40800000u);
    c.f[6] = reg(c, v0);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.f[5] = reg(c, v1);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[v0].sd[0] = sx(0x41800000u);
    c.f[0] = reg(c, v0);
    c.r[s0].d[0] = c.r[a2].d[0] + 0ull;
    c.r[s1].d[0] = c.r[a1].d[0] + 0ull;
    st32((sp0 + 92u), reg(c, v1));
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[6]);
    st32((sp0 + 76u), reg(c, v1));
    ld128((reg(c, s0)) & ~15u, c.r[a2]);
    c.r[v1].sd[0] = sx(0x43800000u);
    st32((sp0 + 80u), 0u);
    li(c, a3, sp0 + 88u);
    st32((sp0 + 84u), 0u);
    li(c, a1, sp0 + 72u);
    st32((sp0 + 64u), 0u);
    c.r[v0].sd[0] = sx(0x43600000u);
    st32((sp0 + 68u), 0u);
    st32((sp0 + 72u), 0u);
    st128((sp0 + 80u) & ~15u, c.r[a2]);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[5], c.f[1]);
    c.f[7] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[5], c.f[2]);
    st32((reg(c, a3)), c.f[0]);
    c.f[2] = reg(c, v1);
    st32((sp0), c.f[20]);
    ld128((sp0 + 80u) & ~15u, c.r[v1]);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[7]) < fp::key(c.f[6]));
    c.f[20] = c.f[12];
    st128((sp0 + 64u) & ~15u, c.r[v1]);
    c.f[3] = ld32((sp0 + 64u));
    c.f[1] = ld32((sp0 + 68u));
    c.f[4] = ld32((reg(c, a1)));
    c.f[3] = fp::ee::mul(c.fcr31, c.f[5], c.f[3]);
    c.f[1] = fp::ee::mul(c.fcr31, c.f[5], c.f[1]);
    c.f[3] = fp::ee::div(c.fcr31, c.f[3], c.f[4]);
    c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[4]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[3]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    st32((reg(c, a0) + 48u), c.f[2]);
    c.budget -= 50;
    { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, a0) + 52u), c.f[0]);
        if (!t) {
            c.f[7] = c.f[6];
            c.budget -= 1;
        }
    }
    c.r[v0].sd[0] = sx(0x41800000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[7]) <= fp::key(c.f[0]));
    c.budget -= 6;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[7] = c.f[0];
        c.budget -= 1;
    }
    c.r[v1].sd[0] = sx(0x40000000u);
    c.r[v0].sd[0] = sx(0x3F4C0000u);
    c.f[1] = reg(c, v1);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    c.f[0] = reg(c, v0);
    c.f[5] = fp::ee::div(c.fcr31, c.f[7], c.f[1]);
    c.r[v1].sd[0] = sx(0x40800000u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[2] = ld32((reg(c, s0) + 8u));
    c.f[1] = reg(c, v1);
    c.f[3] = fp::ee::mul(c.fcr31, c.f[0], c.f[7]);
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    c.f[4] = ld32((reg(c, a0) + 48u));
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[4], c.f[5]);
    st32((reg(c, s1) + 32u), c.f[4]);
    c.f[0] = ld32((reg(c, a0) + 52u));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[5]);
    st32((reg(c, s1) + 36u), c.f[0]);
    st32((reg(c, s1) + 164u), c.f[7]);
    st32((reg(c, s1) + 168u), c.f[3]);
    c.f[0] = ld32((reg(c, a0)));
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 29;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0014C5F0u, 0x001DB9CCu);
    c.f[2] = ld32((reg(c, s0) + 8u));
    c.r[v0].sd[0] = sx(0x3F000000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[2]) < fp::key(c.f[0]));
    c.budget -= 7;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x3ECC0000u);
        li(c, a0, reg(c, s1) + 192u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
        c.f[0] = reg(c, v0);
        c.budget -= 6;
        c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]); CALL(0x0015F010u, 0x001DBA40u);
        c.budget -= 2;
        li(c, t9, ld32((reg(c, s1) + 8u)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x001DBA14u | kUnwind; return true; }
    } else {
        c.r[v1].sd[0] = sx(0x40000000u);
        c.r[v0].sd[0] = sx(0x3ECC0000u);
        c.f[1] = reg(c, v1);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
        c.f[0] = reg(c, v0);
        li(c, a0, reg(c, s1) + 192u);
        c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[2]);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 10;
        c.f[12] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]); CALL(0x0015F010u, 0x001DBA10u);
        li(c, t9, ld32((reg(c, s1) + 8u)));
        c.budget -= 1;
    }
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 3;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x001DBA20u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
}

// FUN_00255CC0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 135C90, 1363C0, 138900, 13B120, 13B180, 14C5F0, 15F010, 1CC8C0, 256830, 2568F0, 2569B0, 2569C0, 2580B0, 2582C0, 2594E0, 259FA0; 23 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool menu_list_update_00255CC0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 144u); sp0 = reg(c, sp);
    st64((sp0 + 96u), c.r[ra].d[0]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    c.budget -= 12;
    st32((sp0), c.f[20]); CALL(0x002594E0u, 0x00255CF0u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00259FA0u, 0x00255CF8u);
    c.r[v0].d[0] = ld8((reg(c, s2) + lista_menu::elegida));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v1].d[0] = ld8((reg(c, s2) + lista_menu::recibe_mando));
        li(c, v0, 0u + 1u);
        c.budget -= 4;
        if (c.r[v1].d[0] == c.r[v0].d[0]) {
            c.budget -= 2;
            CALL(0x00135C90u, 0x00255D1Cu);
            c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::mando)));
            c.budget -= 3;
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0013B180u, 0x00255D28u);
            c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = c.r[v1].d[0] & 16384ull;
            c.budget -= 4;
            if (c.r[v0].d[0] == 0ull) {
                c.r[v0].d[0] = c.r[v1].d[0] & 8192ull;
                c.budget -= 3;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[v0].d[0] = ld8((reg(c, s2) + lista_menu::no_cancela));
                    c.budget -= 3;
                    if (c.r[v0].d[0] == 0ull) {
                        c.budget -= 2;
                        CALL(0x001363C0u, 0x00255D58u);
                        c.budget -= 2;
                        CALL(0x001363C0u, 0x00255D60u);
                        li(c, a0, ld32((reg(c, v0) + juego::banco_sonidos)));
                        li(c, a1, 0u + 3u);
                        li(c, a2, 0u + 127u);
                        c.budget -= 5;
                        li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x00255D74u);
                        li(c, v1, 0u - 1u);
                        li(c, v0, 0u + 1u);
                        st16((reg(c, s2) + lista_menu::resultado), static_cast<std::uint16_t>(reg(c, v1)));
                        c.budget -= 5;
                        st8((reg(c, s2) + lista_menu::elegida), static_cast<std::uint8_t>(reg(c, v0)));
                    }
                }
            } else {
                c.r[v0].d[0] = ld8((reg(c, s2) + lista_menu::no_confirma));
                c.budget -= 3;
                if (c.r[v0].d[0] == 0ull) {
                    c.r[v1].d[0] = ld16((reg(c, s2) + lista_menu::opcion));
                    li(c, v0, ld32((reg(c, s2) + lista_menu::habilitadas)));
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    c.r[v0].d[0] = ld8((reg(c, v0)));
                    c.budget -= 6;
                    if (c.r[v0].d[0] != 0ull) {
                        c.budget -= 2;
                        CALL(0x001363C0u, 0x00255DB4u);
                        c.budget -= 2;
                        CALL(0x001363C0u, 0x00255DBCu);
                        li(c, a0, ld32((reg(c, v0) + juego::banco_sonidos)));
                        li(c, a1, 0u + 2u);
                        li(c, a2, 0u + 127u);
                        c.budget -= 5;
                        li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x00255DD0u);
                        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::opcion)));
                        li(c, v0, 0u + 1u);
                        st16((reg(c, s2) + lista_menu::resultado), static_cast<std::uint16_t>(reg(c, v1)));
                        st8((reg(c, s2) + lista_menu::elegida), static_cast<std::uint8_t>(reg(c, v0)));
                        c.budget -= 4;
                    }
                }
                c.r[v1].d[0] = ld16((reg(c, s2) + lista_menu::opcion));
                li(c, v0, ld32((reg(c, s2) + lista_menu::habilitadas)));
                li(c, v0, reg(c, v0) + reg(c, v1));
                c.r[v0].d[0] = ld8((reg(c, v0)));
                c.budget -= 6;
                if (c.r[v0].d[0] == 0ull) {
                    c.budget -= 2;
                    CALL(0x001363C0u, 0x00255E00u);
                    c.budget -= 2;
                    CALL(0x001363C0u, 0x00255E08u);
                    li(c, a0, ld32((reg(c, v0) + juego::banco_sonidos)));
                    li(c, a1, 0u + 4u);
                    li(c, a2, 0u + 127u);
                    c.budget -= 5;
                    li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x00255E1Cu);
                }
            }
        }
    }
    c.r[v0].d[0] = ld8((reg(c, s2) + lista_menu::elegida));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_002560F8; } }
    c.r[v1].d[0] = ld8((reg(c, s2) + lista_menu::recibe_mando));
    li(c, v0, 0u + 1u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_002560F8; } }
    c.budget -= 2;
    CALL(0x00135C90u, 0x00255E40u);
    c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::mando)));
    c.budget -= 3;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0013B120u, 0x00255E4Cu);
    c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[s0].d[0] & 16ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = 0ull + 0ull;
        if (!t) {
            c.r[v0].d[0] = ld8((reg(c, s2) + 162u));
            c.budget -= 3;
            { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00256358; } }
            c.r[v0].d[0] = ld16((reg(c, s2) + 174u));
            c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s4].d[0] = 0ull + 0ull;
                if (!t) {
                    { bool again;
                    do {
                        c.budget -= 2;
                        li(c, a0, reg(c, s2) + 164u); CALL(0x002569C0u, 0x00255E80u);
                        c.r[s3].d[0] = c.r[v0].d[0] & 65535ull;
                        li(c, a0, reg(c, s2) + 164u);
                        li(c, v0, reg(c, s3) - 1u);
                        c.budget -= 5;
                        c.r[a1].d[0] = c.r[v0].d[0] & 65535ull; CALL(0x00138900u, 0x00255E94u);
                        c.budget -= 2;
                        li(c, a0, reg(c, s2) + 164u); CALL(0x002569C0u, 0x00255E9Cu);
                        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
                        c.budget -= 3;
                        if (c.r[s3].d[0] != c.r[v0].d[0]) {
                            c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                            c.budget -= 2;
                        }
                        li(c, v0, reg(c, s4) + 1u);
                        c.r[s4].d[0] = c.r[v0].d[0] & 65535ull;
                        c.r[v0].d[0] = ld16((reg(c, s2) + 174u));
                        c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                        c.budget -= 6;
                        again = c.r[v0].d[0] != 0ull;
                        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00255E78u | kUnwind; return true; } }
                    } while (again); }
                }
            }
        }
    }
L_00255EC8:;
    c.r[v0].d[0] = c.r[s0].d[0] & 64ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = ld8((reg(c, s2) + 162u));
        c.budget -= 3;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00256404; } }
        c.r[v0].d[0] = ld16((reg(c, s2) + 174u));
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 4;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s4].d[0] = 0ull + 0ull;
            if (!t) {
                { bool again;
                do {
                    c.budget -= 2;
                    li(c, a0, reg(c, s2) + 164u); CALL(0x002569C0u, 0x00255EF8u);
                    c.r[s3].d[0] = c.r[v0].d[0] & 65535ull;
                    c.budget -= 3;
                    li(c, a0, reg(c, s2) + 164u); CALL(0x002569B0u, 0x00255F04u);
                    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
                    li(c, a0, reg(c, s2) + 164u);
                    li(c, v0, reg(c, s3) + reg(c, v0));
                    li(c, v0, reg(c, v0) + 0u);
                    c.budget -= 6;
                    c.r[a1].d[0] = c.r[v0].d[0] & 65535ull; CALL(0x00138900u, 0x00255F1Cu);
                    c.budget -= 2;
                    li(c, a0, reg(c, s2) + 164u); CALL(0x002569C0u, 0x00255F24u);
                    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
                    c.budget -= 3;
                    if (c.r[s3].d[0] != c.r[v0].d[0]) {
                        c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                        c.budget -= 2;
                    }
                    li(c, v0, reg(c, s4) + 1u);
                    c.r[s4].d[0] = c.r[v0].d[0] & 65535ull;
                    c.r[v0].d[0] = ld16((reg(c, s2) + 174u));
                    c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 6;
                    again = c.r[v0].d[0] != 0ull;
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00255EF0u | kUnwind; return true; } }
                } while (again); }
            }
        }
    }
L_00255F50:;
    c.r[v0].d[0] = ld8((reg(c, s2) + 179u));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = c.r[s0].d[0] & 32ull;
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 164u)));
            c.r[s3].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::opcion)));
            li(c, v0, reg(c, v0) - 1u);
            c.budget -= 5;
            if (c.r[s3].d[0] == c.r[v0].d[0]) {
                li(c, a0, reg(c, s2) + 164u);
                c.budget -= 3;
                li(c, a1, 0u + 1u); CALL(0x002568F0u, 0x002564C0u);
                c.budget -= 2;
                c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::opcion)));
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00255FD0u | kUnwind; return true; }
            } else {
                c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::opcion)));
                c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 166u)));
                li(c, v0, reg(c, v1) + reg(c, v0));
                st16((reg(c, s2) + lista_menu::opcion), static_cast<std::uint16_t>(reg(c, v0)));
                c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 170u)));
                c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 166u)));
                li(c, v0, reg(c, v1) + reg(c, v0));
                st16((reg(c, s2) + 170u), static_cast<std::uint16_t>(reg(c, v0)));
                c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 164u)));
                c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::opcion)));
                c.r[at].d[0] = c.r[v0].sd[0] < c.r[a0].sd[0] ? 1ull : 0ull;
                c.budget -= 13;
                if (c.r[at].d[0] == 0ull) {
                    li(c, v0, reg(c, a0) - 1u);
                    st16((reg(c, s2) + lista_menu::opcion), static_cast<std::uint16_t>(reg(c, v0)));
                    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 164u)));
                    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 166u)));
                    li(c, v0, reg(c, v1) - reg(c, v0));
                    c.budget -= 7;
                    st16((reg(c, s2) + 170u), static_cast<std::uint16_t>(reg(c, v0)));
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x00255FCCu | kUnwind; return true; }
                } else {
                    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 166u)));
                    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 170u)));
                    li(c, v1, reg(c, a0) - reg(c, v1));
                    c.r[at].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 6;
                    if (c.r[at].d[0] != 0ull) {
                        st16((reg(c, s2) + 170u), static_cast<std::uint16_t>(reg(c, v1)));
                        c.budget -= 1;
                    }
                }
                c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::opcion)));
                c.budget -= 1;
            }
            c.r[v1].d[0] = c.r[s3].d[0] << 48;
            c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[v1].sd[0] >> 48);
            c.budget -= 4;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                c.budget -= 1;
            }
        }
        c.r[v0].d[0] = c.r[s0].d[0] & 128ull;
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            c.r[s0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::opcion)));
            c.budget -= 3;
            if (c.r[s0].d[0] == 0ull) {
                li(c, a0, reg(c, s2) + 164u);
                c.budget -= 3;
                li(c, a1, 0u + 1u); CALL(0x00256830u, 0x002564F0u);
                c.budget -= 2;
                c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::opcion)));
                if (c.budget < 0 && preempt(c)) { c.pc = 0x0025603Cu | kUnwind; return true; }
            } else {
                c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 166u)));
                c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::opcion)));
                li(c, v0, reg(c, v0) - reg(c, v1));
                st16((reg(c, s2) + lista_menu::opcion), static_cast<std::uint16_t>(reg(c, v0)));
                c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 166u)));
                c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 170u)));
                li(c, v0, reg(c, v0) - reg(c, v1));
                st16((reg(c, s2) + 170u), static_cast<std::uint16_t>(reg(c, v0)));
                c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::opcion)));
                c.budget -= 11;
                if (c.r[v0].sd[0] < 0) {
                    st16((reg(c, s2) + lista_menu::opcion), static_cast<std::uint16_t>(0u));
                    c.budget -= 3;
                    st16((reg(c, s2) + 170u), static_cast<std::uint16_t>(0u));
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x00256038u | kUnwind; return true; }
                } else {
                    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 170u)));
                    c.budget -= 3;
                    if (c.r[v0].sd[0] < 0) {
                        st16((reg(c, s2) + 170u), static_cast<std::uint16_t>(0u));
                        c.budget -= 1;
                    }
                }
                c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::opcion)));
                c.budget -= 1;
            }
            c.r[v1].d[0] = c.r[s0].d[0] << 48;
            c.r[v1].d[0] = static_cast<std::uint64_t>(c.r[v1].sd[0] >> 48);
            c.budget -= 4;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                c.budget -= 1;
            }
        }
    }
    c.budget -= 2;
    if (c.r[s1].d[0] != 0ull) {
        c.budget -= 2;
        CALL(0x001363C0u, 0x00256060u);
        c.budget -= 2;
        CALL(0x001363C0u, 0x00256068u);
        li(c, a0, ld32((reg(c, v0) + juego::banco_sonidos)));
        li(c, a1, 0u + 1u);
        li(c, a2, 0u + 127u);
        c.budget -= 5;
        li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x0025607Cu);
        c.r[v0].d[0] = ld8((reg(c, s2) + 162u));
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            li(c, a1, ld32((reg(c, s2) + 152u)));
            c.r[v1].sd[0] = sx(0x00010000u);
            c.r[v0].d[0] = c.r[v1].d[0] + 0ull;
            c.r[a2].d[0] = 0ull + 0ull;
            st32((reg(c, a1) + 20u), 0u);
            li(c, v1, reg(c, a1) + reg(c, v1));
            st32((reg(c, v1) - 11692u), 0u);
            li(c, v0, reg(c, a1) + reg(c, v0));
            st32((reg(c, v0) - 11688u), 0u);
            c.budget -= 9;
            { bool again;
            do {
                c.r[v1].d[0] = c.r[a2].d[0] & 65535ull;
                li(c, v0, reg(c, a2) + 8u);
                c.r[a2].d[0] = c.r[v0].d[0] & 65535ull;
                li(c, v0, reg(c, v1) << 3);
                li(c, a0, reg(c, v0) - reg(c, v1));
                li(c, v1, reg(c, a0) << 2);
                c.r[v0].d[0] = c.r[a2].sd[0] < 160ll ? 1ull : 0ull;
                li(c, v1, reg(c, v1) - reg(c, a0));
                li(c, v1, reg(c, v1) << 4);
                li(c, v1, reg(c, a1) + reg(c, v1));
                st16((reg(c, v1) + 64u), static_cast<std::uint16_t>(0u));
                st16((reg(c, v1) + 400u), static_cast<std::uint16_t>(0u));
                st16((reg(c, v1) + 736u), static_cast<std::uint16_t>(0u));
                st16((reg(c, v1) + 1072u), static_cast<std::uint16_t>(0u));
                st16((reg(c, v1) + 1408u), static_cast<std::uint16_t>(0u));
                st16((reg(c, v1) + 1744u), static_cast<std::uint16_t>(0u));
                st16((reg(c, v1) + 2080u), static_cast<std::uint16_t>(0u));
                c.budget -= 19;
                again = c.r[v0].d[0] != 0ull; st16((reg(c, v1) + 2416u), static_cast<std::uint16_t>(0u));
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002560ACu | kUnwind; return true; } }
            } while (again); }
        }
    }
L_002560F8:;
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 170u)));
    st16((reg(c, s2) + 146u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[v0].d[0] = ld8((reg(c, s2) + 162u));
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00256504; } }
    li(c, t9, ld32((reg(c, s2) + 56u)));
    c.budget -= 1;
L_00256110:;
    li(c, t9, ld32((reg(c, t9) + 140u)));
    c.budget -= 3;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x0025611Cu);
    li(c, t9, ld32((reg(c, s2) + 56u)));
    c.f[20] = ld32((reg(c, v0)));
    li(c, t9, ld32((reg(c, t9) + 132u)));
    c.budget -= 5;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x00256130u);
    c.f[1] = ld32((reg(c, v0)));
    li(c, t9, ld32((reg(c, s2) + 56u)));
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    c.r[v0].sd[0] = sx(0x40000000u);
    c.f[0] = reg(c, v0);
    c.f[0] = fp::ee::div(c.fcr31, c.f[20], c.f[0]);
    li(c, t9, ld32((reg(c, t9) + 132u)));
    c.budget -= 11;
    c.f[20] = fp::ee::add(c.fcr31, c.f[1], c.f[0]); VCALL(0x0025615Cu);
    c.f[1] = ld32((reg(c, v0) + 8u));
    c.r[v1].d[0] = ld16((reg(c, s2) + 106u));
    c.r[a0].d[0] = 0ull + 0ull;
    c.r[v0].sd[0] = sx(0x40800000u);
    c.f[0] = reg(c, v0);
    li(c, v0, 0u + 2u);
    c.budget -= 8;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; c.f[22] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        if (!t) {
            li(c, v0, 0u + 1u);
            c.budget -= 3;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                c.budget -= 2;
                { const bool t = 0ull == 0ull; c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 170u)));  if (t) { goto L_002561A0; } }
            }
            c.budget -= 2;
            li(c, a0, ld32((reg(c, s2) + 108u)));
        } else {
            li(c, a0, ld32((reg(c, s2) + 112u)));
            c.budget -= 1;
        }
    }
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 170u)));
    c.budget -= 1;
L_002561A0:;
    c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, a0) + 80u);
        if (!t) {
            c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 164u)));
            c.r[v0].d[0] = c.r[v0].sd[0] < 2ll ? 1ull : 0ull;
            c.budget -= 2;
        }
    }
    c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00256760; } }
    li(c, a0, ld32((reg(c, s0) + 12u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 5;
    li(c, a1, 0u + 1u); VCALL(0x002561D8u);
    li(c, t9, ld32((reg(c, s2) + 56u)));
    c.budget -= 1;
L_002561DC:;
    li(c, t9, ld32((reg(c, t9) + 156u)));
    c.budget -= 3;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x002561E8u);
    c.f[12] = c.f[0];
    c.budget -= 3;
    li(c, a0, reg(c, s0) + 192u); CALL(0x0015F010u, 0x002561F4u);
    li(c, t9, ld32((reg(c, s0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x00256204u);
    c.r[v1].d[0] = ld16((reg(c, s2) + 106u));
    li(c, v0, 0u + 2u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; c.r[a0].d[0] = 0ull + 0ull;
        if (!t) {
            li(c, v0, 0u + 1u);
            c.budget -= 3;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                c.budget -= 2;
                { const bool t = 0ull == 0ull; li(c, s0, reg(c, a0) + 464u);  if (t) { goto L_00256238; } }
            }
            c.budget -= 2;
            li(c, a0, ld32((reg(c, s2) + 108u)));
        } else {
            li(c, a0, ld32((reg(c, s2) + 112u)));
            c.budget -= 1;
        }
    }
    li(c, s0, reg(c, a0) + 464u);
    c.budget -= 1;
L_00256238:;
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 166u)));
    c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 164u)));
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 170u)));
    li(c, v0, reg(c, a0) - reg(c, v0));
    c.r[v0].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 7;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[a1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        if (!t) {
            c.r[at].d[0] = c.r[a0].sd[0] < 2ll ? 1ull : 0ull;
            c.budget -= 3;
            if (c.r[at].d[0] == 0ull) {
                c.r[a1].d[0] = 0ull + 0ull;
                c.budget -= 1;
            }
        }
    }
    c.r[v0].d[0] = 0ull < c.r[a1].d[0] ? 1ull : 0ull;
    c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    c.budget -= 5;
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, ld32((reg(c, s0) + 12u)));
        li(c, t9, ld32((reg(c, a0) + 16u)));
        li(c, t9, ld32((reg(c, t9) + 28u)));
        c.budget -= 5;
        li(c, a1, 0u + 1u); VCALL(0x002567F0u);
        c.budget -= 2;
        li(c, t9, ld32((reg(c, s2) + 56u)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00256320u | kUnwind; return true; }
    } else {
        c.f[1] = ld32((reg(c, s0) + 164u));
        c.r[v0].sd[0] = sx(0x40000000u);
        c.f[0] = reg(c, v0);
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.f[12] = c.f[22];
        c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[20], c.f[0]);
        c.budget -= 10;
        st32((reg(c, s0) + 32u), c.f[0]); CALL(0x0014C5F0u, 0x002562A0u);
        li(c, v1, ld32((reg(c, s2) + 156u)));
        c.r[v0].d[0] = ld8((reg(c, v1) + 81u));
        c.budget -= 4;
        if (c.r[v0].d[0] != 0ull) {
            c.budget -= 2;
            c.f[22] = ld32((reg(c, v1) + 16u));
        } else {
            c.f[22] = 0u;
            c.budget -= 1;
        }
        li(c, t9, ld32((reg(c, s2) + 56u)));
        li(c, t9, ld32((reg(c, t9) + 140u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x002562CCu);
        li(c, t9, ld32((reg(c, s2) + 56u)));
        c.f[21] = ld32((reg(c, v0) + 4u));
        li(c, t9, ld32((reg(c, t9) + 132u)));
        c.budget -= 5;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x002562E0u);
        li(c, t9, ld32((reg(c, s2) + 56u)));
        c.f[20] = ld32((reg(c, v0) + 4u));
        li(c, t9, ld32((reg(c, t9) + 148u)));
        c.budget -= 5;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x002562F4u);
        c.f[0] = ld32((reg(c, v0) + 4u));
        c.f[1] = fp::ee::add(c.fcr31, c.f[20], c.f[21]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[22], c.f[0]);
        st32((reg(c, s0) + 36u), c.f[0]);
        li(c, a0, ld32((reg(c, s0) + 12u)));
        li(c, t9, ld32((reg(c, a0) + 16u)));
        li(c, t9, ld32((reg(c, t9) + 28u)));
        c.budget -= 10;
        c.r[a1].d[0] = 0ull + 0ull; VCALL(0x0025631Cu);
        li(c, t9, ld32((reg(c, s2) + 56u)));
        c.budget -= 1;
    }
    li(c, t9, ld32((reg(c, t9) + 156u)));
    c.budget -= 3;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x0025632Cu);
    c.f[12] = c.f[0];
    c.budget -= 3;
    li(c, a0, reg(c, s0) + 192u); CALL(0x0015F010u, 0x00256338u);
    li(c, t9, ld32((reg(c, s0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x00256348u);
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s2) + 156u))); CALL(0x002580B0u, 0x00256350u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 96u));
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 10;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
L_00256358:;
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::opcion)));
    li(c, v0, reg(c, v0) - 1u);
    st16((reg(c, s2) + lista_menu::opcion), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::opcion)));
    c.budget -= 6;
    { const bool t = c.r[v1].sd[0] >= 0; c.r[a0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        if (!t) {
            c.r[v0].d[0] = ld8((reg(c, s2) + 172u));
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 164u)));
                c.budget -= 3;
                li(c, v0, reg(c, v1) + reg(c, v0));
            } else {
                c.r[v0].d[0] = 0ull + 0ull;
                c.budget -= 1;
            }
            st16((reg(c, s2) + lista_menu::opcion), static_cast<std::uint16_t>(reg(c, v0)));
            c.r[v0].d[0] = ld8((reg(c, s2) + 172u));
            c.budget -= 4;
            if (c.r[v0].d[0] != 0ull) {
                c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 164u)));
                c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 166u)));
                c.budget -= 4;
                li(c, v0, reg(c, v1) - reg(c, v0));
            } else {
                c.r[v0].d[0] = 0ull + 0ull;
                c.budget -= 1;
            }
            st16((reg(c, s2) + 170u), static_cast<std::uint16_t>(reg(c, v0)));
            c.r[a0].d[0] = ld8((reg(c, s2) + 172u));
            c.budget -= 2;
        }
    }
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::opcion)));
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 170u)));
    c.r[at].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    if (c.r[at].d[0] != 0ull) {
        c.budget -= 2;
        st16((reg(c, s2) + 170u), static_cast<std::uint16_t>(reg(c, v1)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002563ECu | kUnwind; return true; }
    } else {
        li(c, v1, reg(c, v1) - reg(c, v0));
        c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 166u)));
        c.r[v0].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 5;
        if (c.r[v0].d[0] == 0ull) {
            c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 170u)));
            li(c, v0, reg(c, v0) + 1u);
            st16((reg(c, s2) + 170u), static_cast<std::uint16_t>(reg(c, v0)));
            c.budget -= 3;
        }
    }
    c.budget -= 2;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00255EC8u | kUnwind; return true; } goto L_00255EC8; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00255EC8u | kUnwind; return true; } goto L_00255EC8; } }
L_00256404:;
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::opcion)));
    li(c, v0, reg(c, v0) + 1u);
    st16((reg(c, s2) + lista_menu::opcion), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 164u)));
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::opcion)));
    c.r[v0].d[0] = c.r[v1].sd[0] < c.r[a0].sd[0] ? 1ull : 0ull;
    c.budget -= 8;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[a1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        if (!t) {
            c.r[v0].d[0] = ld8((reg(c, s2) + 172u));
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                li(c, v0, reg(c, v1) - reg(c, a0));
            } else {
                li(c, v0, reg(c, a0) - 1u);
                c.budget -= 1;
            }
            st16((reg(c, s2) + lista_menu::opcion), static_cast<std::uint16_t>(reg(c, v0)));
            c.r[v0].d[0] = ld8((reg(c, s2) + 172u));
            c.budget -= 4;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                c.r[v0].d[0] = 0ull + 0ull;
            } else {
                c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 164u)));
                c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 166u)));
                li(c, v0, reg(c, v1) - reg(c, v0));
                c.budget -= 3;
            }
            st16((reg(c, s2) + 170u), static_cast<std::uint16_t>(reg(c, v0)));
            c.r[a1].d[0] = ld8((reg(c, s2) + 172u));
            c.budget -= 2;
        }
    }
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::opcion)));
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 170u)));
    c.r[at].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    if (c.r[at].d[0] != 0ull) {
        c.budget -= 2;
        st16((reg(c, s2) + 170u), static_cast<std::uint16_t>(reg(c, v1)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0025649Cu | kUnwind; return true; }
    } else {
        li(c, v1, reg(c, v1) - reg(c, v0));
        c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 166u)));
        c.r[v0].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 5;
        if (c.r[v0].d[0] == 0ull) {
            c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 170u)));
            li(c, v0, reg(c, v0) + 1u);
            st16((reg(c, s2) + 170u), static_cast<std::uint16_t>(reg(c, v0)));
            c.budget -= 3;
        }
    }
    c.budget -= 2;
    { const bool t = c.r[a1].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00255F50u | kUnwind; return true; } goto L_00255F50; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00255F50u | kUnwind; return true; } goto L_00255F50; } }
L_00256504:;
    li(c, t9, ld32((reg(c, s2) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 132u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x00256514u);
    li(c, t9, ld32((reg(c, s2) + 56u)));
    li(c, a0, sp0 + 136u);
    ld128((reg(c, v0)) & ~15u, c.r[v0]);
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    li(c, s0, sp0 + 116u);
    li(c, t9, ld32((reg(c, t9) + 172u)));
    c.budget -= 8;
    st128((sp0 + 112u) & ~15u, c.r[v0]); VCALL(0x00256534u);
    li(c, t9, ld32((reg(c, s2) + 56u)));
    li(c, v0, sp0 + 136u);
    c.f[20] = ld32((reg(c, v0)));
    li(c, t9, ld32((reg(c, t9) + 148u)));
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x0025654Cu);
    c.f[1] = ld32((reg(c, v0)));
    li(c, t9, ld32((reg(c, s2) + 56u)));
    c.f[0] = ld32((sp0 + 112u));
    li(c, a0, sp0 + 128u);
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
    li(c, t9, ld32((reg(c, t9) + 172u)));
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 10;
    st32((sp0 + 112u), c.f[0]); VCALL(0x00256574u);
    li(c, t9, ld32((reg(c, s2) + 56u)));
    li(c, v0, sp0 + 128u);
    c.f[20] = ld32((reg(c, v0) + 4u));
    li(c, t9, ld32((reg(c, t9) + 148u)));
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x0025658Cu);
    c.f[1] = ld32((reg(c, v0) + 4u));
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + lista_menu::opcion)));
    c.f[0] = ld32((reg(c, s0)));
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 170u)));
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    li(c, v0, reg(c, v1) - reg(c, v0));
    c.r[v0].d[0] = c.r[v0].d[0] << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    c.budget -= 12;
    { const bool t = c.r[v0].sd[0] < 0; st32((reg(c, s0)), c.f[0]);
        if (!t) {
            c.f[0] = reg(c, v0);
            c.budget -= 3;
            c.f[3] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, reg(c, v0) >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[3] = fp::cvt_s_w(c.f[0]);
            c.f[3] = fp::ee::add(c.fcr31, c.f[3], c.f[3]);
            c.budget -= 7;
        }
    }
    c.r[v0].sd[0] = sx(0x00410000u);
    c.r[a0].d[0] = ld16((reg(c, s2) + lista_menu::opcion));
    c.f[2] = ld32((reg(c, v0) - 11352u));
    c.f[1] = ld32((reg(c, s0)));
    c.f[0] = 0u;
    li(c, v1, reg(c, a0) << 5);
    li(c, v0, ld32((reg(c, s2) + 140u)));
    li(c, v1, reg(c, v1) + reg(c, a0));
    li(c, v1, reg(c, v1) << 4);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]);
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.r[v0].d[0] = ld16((reg(c, v0) + 488u));
    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
    c.budget -= 16;
    { const bool t = c.r[v0].d[0] != 0ull; st32((reg(c, s0)), c.f[0]);
        if (t) {
            li(c, t9, ld32((reg(c, s2) + 56u)));
            li(c, t9, ld32((reg(c, t9) + 140u)));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x002566E8u);
            li(c, t9, ld32((reg(c, s2) + 56u)));
            c.f[20] = ld32((reg(c, v0)));
            li(c, t9, ld32((reg(c, t9) + 132u)));
            c.budget -= 5;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x002566FCu);
            c.f[1] = ld32((reg(c, v0)));
            li(c, v1, ld32((reg(c, s2) + 152u)));
            c.r[v0].sd[0] = sx(0x40000000u);
            c.f[2] = reg(c, v0);
            c.f[0] = fp::ee::div(c.fcr31, c.f[20], c.f[2]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            c.f[1] = ld32((reg(c, v1) + 48u));
            c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[2]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 13;
            st32((sp0 + 112u), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00256624u | kUnwind; return true; }
        }
    }
    ld128((sp0 + 112u) & ~15u, c.r[v1]);
    li(c, v0, ld32((reg(c, s2) + 152u)));
    st128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
    c.r[a1].d[0] = ld16((reg(c, s2) + 146u));
    c.r[a0].d[0] = ld16((reg(c, s2) + 166u));
    li(c, v0, ld32((reg(c, gp) - 31024u)));
    li(c, v1, ld32((reg(c, gp) - 31024u)));
    li(c, a0, reg(c, a1) + reg(c, a0));
    c.r[v0].d[0] = c.r[a0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 11;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[a2].d[0] = ld16((reg(c, s2) + 144u));
        if (t) {
            c.budget -= 2;
            c.r[a2].d[0] = c.r[v1].d[0] + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00256658u | kUnwind; return true; }
        } else {
            c.r[at].d[0] = c.r[a2].sd[0] < c.r[a0].sd[0] ? 1ull : 0ull;
            if (c.r[at].d[0] == 0) c.r[a2].d[0] = c.r[a0].d[0];
            c.budget -= 2;
        }
    }
    c.r[a1].d[0] = c.r[a1].d[0] & 65535ull;
    c.r[at].d[0] = c.r[a1].sd[0] < c.r[a2].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[at].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x40000000u);
        c.f[2] = reg(c, v0);
        c.budget -= 2;
        { bool again;
        do {
            li(c, v0, ld32((reg(c, s2) + 140u)));
            c.r[a0].d[0] = c.r[a1].d[0] & 65535ull;
            li(c, v1, reg(c, a0) << 5);
            li(c, v1, reg(c, v1) + reg(c, a0));
            li(c, v1, reg(c, v1) << 4);
            li(c, v1, reg(c, v0) + reg(c, v1));
            c.r[v0].d[0] = ld16((reg(c, v1) + 488u));
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.budget -= 10;
            if (c.r[v0].d[0] == 0ull) {
                li(c, v0, ld32((reg(c, s2) + 152u)));
                c.f[0] = ld32((reg(c, v1) + 456u));
                c.f[1] = ld32((reg(c, v0) + 48u));
                c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[2]);
                c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[2]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                c.f[0] = fp::cvt_w_s(c.f[0]);
                li(c, v0, c.f[0]);
                c.budget -= 10;
                { const bool t = 0ull == 0ull; st32((reg(c, v1) + 492u), reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00256698u | kUnwind; return true; } goto L_00256698; } }
            }
L_00256698:;
            li(c, a1, reg(c, a1) + 1u);
            c.r[v0].d[0] = c.r[a1].sd[0] < c.r[a2].sd[0] ? 1ull : 0ull;
            c.budget -= 4;
            again = c.r[v0].d[0] != 0ull;
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00256670u | kUnwind; return true; } }
        } while (again); }
    }
    li(c, t9, ld32((reg(c, s2) + 56u)));
    li(c, s0, ld32((reg(c, s2) + 152u)));
    c.f[20] = ld32((reg(c, s2) + 84u));
    li(c, t9, ld32((reg(c, t9) + 156u)));
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x002566C0u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.f[12] = c.f[20];
    c.budget -= 4;
    c.f[13] = c.f[0]; CALL(0x002582C0u, 0x002566D0u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, t9, ld32((reg(c, s2) + 56u)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00256110u | kUnwind; return true; } goto L_00256110; } }
L_00256760:;
    c.r[v0].sd[0] = sx(0x40000000u);
    c.f[1] = ld32((reg(c, s0) + 164u));
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.f[0] = reg(c, v0);
    c.f[12] = c.f[22];
    c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[20], c.f[0]);
    c.budget -= 10;
    st32((reg(c, s0) + 32u), c.f[0]); CALL(0x0014C5F0u, 0x00256788u);
    li(c, v1, ld32((reg(c, s2) + 156u)));
    c.r[v0].d[0] = ld8((reg(c, v1) + 81u));
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.f[21] = ld32((reg(c, v1) + 16u));
    } else {
        c.f[21] = 0u;
        c.budget -= 1;
    }
    li(c, t9, ld32((reg(c, s2) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 132u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x002567B4u);
    c.f[0] = ld32((reg(c, v0) + 4u));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[21]);
    st32((reg(c, s0) + 36u), c.f[0]);
    li(c, a0, ld32((reg(c, s0) + 12u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 8;
    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x002567D4u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, t9, ld32((reg(c, s2) + 56u)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002561DCu | kUnwind; return true; } goto L_002561DC; } }
}

// FUN_002569D0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_002569D0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    li(c, a3, ld32((reg(c, a0) + 152u)));
    c.r[a2].sd[0] = sx(0x00010000u);
    c.r[v1].d[0] = c.r[a2].d[0] + 0ull;
    c.r[a0].d[0] = c.r[a2].d[0] + 0ull;
    li(c, v1, reg(c, a3) + reg(c, v1));
    li(c, a2, reg(c, a3) + reg(c, a2));
    li(c, a0, reg(c, a3) + reg(c, a0));
    st8((reg(c, a2) - 11664u), static_cast<std::uint8_t>(reg(c, a1)));
    ld128((reg(c, a0) - 11712u) & ~15u, c.r[a0]);
    c.budget -= 11;
    { const std::uint32_t to = reg(c, ra); st128((reg(c, v1) - 11680u) & ~15u, c.r[a0]);  c.pc = to; return true; }
}

// FUN_002582C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14C5F0, 15F010; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_002582C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st64((sp0 + 112u), c.r[ra].d[0]);
    c.f[0] = reg(c, v0);
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 12u), c.f[23]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    c.f[1] = ld32((reg(c, a0) + 32u));
    li(c, v1, ld32((reg(c, a0) + 56u)));
    c.f[22] = c.f[12];
    c.f[21] = c.f[13];
    st32((reg(c, v1) + 32u), c.f[1]);
    c.f[1] = ld32((reg(c, a0) + 36u));
    li(c, v0, ld32((reg(c, a0) + 56u)));
    st32((reg(c, v0) + 36u), c.f[1]);
    c.f[1] = ld32((reg(c, a0) + 40u));
    li(c, a0, ld32((reg(c, a0) + 56u)));
    c.budget -= 27;
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]); CALL(0x0014C5F0u, 0x0025832Cu);
    c.r[v0].sd[0] = sx(0x3EB30000u);
    c.r[v1].sd[0] = sx(0x3F000000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 13107ull;
    c.f[4] = reg(c, v0);
    c.f[2] = reg(c, v1);
    c.r[v0].sd[0] = sx(0x40C00000u);
    c.f[1] = reg(c, v0);
    li(c, v1, ld32((reg(c, s5) + 56u)));
    c.f[5] = ld32((reg(c, s5) + 52u));
    c.r[v0].sd[0] = sx(0x42C80000u);
    c.f[0] = reg(c, v0);
    c.f[3] = 0u;
    c.f[6] = ld32((reg(c, s5) + 48u));
    li(c, v0, ld32((reg(c, v1) + 160u)));
    c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[1]);
    c.f[4] = fp::ee::mul(c.fcr31, c.f[4], c.f[5]);
    st32((reg(c, v0)), 0u);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    li(c, v0, ld32((reg(c, s5) + 56u)));
    c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[1]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[4], c.f[2]);
    li(c, v0, ld32((reg(c, v0) + 160u)));
    st32((reg(c, v0) + 4u), c.f[2]);
    li(c, v0, ld32((reg(c, s5) + 56u)));
    li(c, v0, ld32((reg(c, v0) + 160u)));
    st32((reg(c, v0) + 8u), c.f[6]);
    li(c, v0, ld32((reg(c, s5) + 56u)));
    li(c, v0, ld32((reg(c, v0) + 160u)));
    st32((reg(c, v0) + 12u), c.f[2]);
    li(c, v0, ld32((reg(c, s5) + 56u)));
    li(c, v0, ld32((reg(c, v0) + 160u)));
    st32((reg(c, v0) + 16u), 0u);
    li(c, v0, ld32((reg(c, s5) + 56u)));
    li(c, v0, ld32((reg(c, v0) + 160u)));
    st32((reg(c, v0) + 20u), c.f[1]);
    li(c, v0, ld32((reg(c, s5) + 56u)));
    li(c, v0, ld32((reg(c, v0) + 160u)));
    st32((reg(c, v0) + 24u), c.f[6]);
    li(c, v0, ld32((reg(c, s5) + 56u)));
    li(c, v0, ld32((reg(c, v0) + 160u)));
    st32((reg(c, v0) + 28u), c.f[1]);
    c.f[2] = ld32((reg(c, s5) + 20u));
    fpu_compare(c, fp::key(c.f[2]) < fp::key(c.f[0]));
    c.budget -= 45;
    if (!(!(c.fcr31 & kFpuCondition))) {
        c.r[v1].sd[0] = sx(0x43480000u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[20] = reg(c, v1);
        c.f[0] = reg(c, v0);
        c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[20]);
        c.r[v1].sd[0] = sx(0x3F400000u);
        c.r[v0].sd[0] = sx(0x3C230000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
        c.f[2] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        c.f[0] = reg(c, v0);
        c.f[1] = reg(c, v1);
        c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[0]);
        c.budget -= 15;
        c.f[23] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[2]);
    } else {
        c.r[v0].sd[0] = sx(0x43480000u);
        c.r[v1].sd[0] = sx(0x3F400000u);
        c.f[20] = reg(c, v0);
        c.f[1] = reg(c, v1);
        c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[20]);
        c.r[v0].sd[0] = sx(0x3C230000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
        c.f[0] = reg(c, v0);
        c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[0]);
        c.f[23] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[2]);
        c.budget -= 11;
    }
    c.f[23] = fp::ee::mul(c.fcr31, c.f[23], c.f[21]);
    c.r[s4].d[0] = 0ull + 0ull;
    li(c, s3, sp0 + 148u);
    li(c, s2, sp0 + 152u);
    li(c, s1, sp0 + 156u);
    c.budget -= 5;
    { bool again;
    do {
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 144u), 0u);
        st32((reg(c, s1)), reg(c, v0));
        li(c, a0, sp0 + 144u);
        c.r[v0].d[0] = c.r[s4].d[0] & 65535ull;
        st32((reg(c, s3)), 0u);
        li(c, s0, reg(c, v0) << 4);
        st32((reg(c, s2)), 0u);
        c.r[v0].sd[0] = sx(0x00470000u);
        li(c, v0, reg(c, v0) - 5120u);
        li(c, v0, reg(c, v0) + reg(c, s0));
        ld128((reg(c, v0)) & ~15u, c.r[v0]);
        c.f[12] = c.f[23];
        c.budget -= 15;
        st128((sp0 + 144u) & ~15u, c.r[v0]); CALL(0x0015F010u, 0x00258498u);
        li(c, v1, ld32((reg(c, s5) + 56u)));
        li(c, v0, reg(c, s4) + 1u);
        c.r[s4].d[0] = c.r[v0].d[0] & 65535ull;
        ld128((sp0 + 144u) & ~15u, c.r[a0]);
        c.r[v0].d[0] = c.r[s4].sd[0] < 4ll ? 1ull : 0ull;
        li(c, v1, ld32((reg(c, v1) + 164u)));
        li(c, v1, reg(c, v1) + reg(c, s0));
        c.budget -= 9;
        again = c.r[v0].d[0] != 0ull; st128((reg(c, v1)) & ~15u, c.r[a0]);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0025845Cu | kUnwind; return true; } }
    } while (again); }
    li(c, a0, ld32((reg(c, s5) + 56u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x002584D0u);
    c.f[1] = ld32((reg(c, s5) + 20u));
    c.f[0] = 0u;
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[22]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s5) + 20u), c.f[1]);
        if (t) {
            c.budget -= 2;
            st32((reg(c, s5) + 20u), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002584ECu | kUnwind; return true; }
        }
    }
    c.f[0] = ld32((reg(c, s5) + 20u));
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[20]));
    c.budget -= 4;
    if ((c.fcr31 & kFpuCondition) == 0) {
        { bool again;
        do {
            c.f[0] = ld32((reg(c, s5) + 20u));
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[20]));
            st32((reg(c, s5) + 20u), c.f[0]);
            c.budget -= 7;
            again = !(c.fcr31 & kFpuCondition);
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002584FCu | kUnwind; return true; } }
        } while (again); }
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 112u));
    } else {
        c.r[ra].d[0] = ld64((sp0 + 112u));
        c.budget -= 1;
    }
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 12;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 160u);  c.pc = to; return true; }
}

// FUN_00258A80: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14C5C0; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00258A80(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    st64((sp0 + 112u), c.r[ra].d[0]);
    st128((sp0 + 96u) & ~15u, c.r[s6]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    li(c, s6, sp0 + 140u);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = 0ull + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    li(c, s2, sp0 + 132u);
    st128((sp0) & ~15u, c.r[s0]);
    li(c, s1, sp0 + 136u);
    c.budget -= 14;
    { bool again;
    do {
        c.r[v1].d[0] = c.r[s4].d[0] & 65535ull;
        li(c, v0, reg(c, v1) << 3);
        li(c, v1, reg(c, v0) - reg(c, v1));
        li(c, v0, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) - reg(c, v1));
        li(c, v0, reg(c, v0) << 4);
        li(c, s0, reg(c, s5) + reg(c, v0));
        li(c, t9, ld32((reg(c, s0) + 24u)));
        li(c, s3, reg(c, s0) + 16u);
        li(c, t9, ld32((reg(c, t9) + 20u)));
        c.budget -= 12;
        c.r[a0].d[0] = c.r[s3].d[0] + 0ull; VCALL(0x00258AE8u);
        c.r[v1].sd[0] = sx(0x3F800000u);
        c.r[v0].sd[0] = sx(0x00470000u);
        st32((reg(c, s0) + 256u), reg(c, v1));
        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
        st32((reg(c, s0) + 260u), reg(c, v1));
        li(c, a1, sp0 + 128u);
        st32((reg(c, s0) + 320u), reg(c, v1));
        ld128((reg(c, v0) - 5136u) & ~15u, c.r[v0]);
        st128((reg(c, s0) + 272u) & ~15u, c.r[v0]);
        st32((reg(c, s6)), reg(c, v1));
        st32((sp0 + 128u), 0u);
        st32((reg(c, s2)), 0u);
        c.budget -= 14;
        st32((reg(c, s1)), 0u); CALL(0x0014C5C0u, 0x00258B20u);
        li(c, v1, reg(c, s4) + 1u);
        c.r[s4].d[0] = c.r[v1].d[0] & 65535ull;
        c.r[v1].d[0] = c.r[s4].sd[0] < 160ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v1].d[0] != 0ull; st16((reg(c, s0)), static_cast<std::uint16_t>(0u));
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00258AB8u | kUnwind; return true; } }
    } while (again); }
    c.r[t3].sd[0] = sx(0x3F800000u);
    c.r[t1].sd[0] = sx(0x00010000u);
    st32((sp0 + 144u), 0u);
    c.r[t0].sd[0] = sx(0x00010000u);
    st32((sp0 + 148u), 0u);
    c.r[a3].sd[0] = sx(0x00010000u);
    st32((sp0 + 152u), 0u);
    c.r[a2].d[0] = c.r[a3].d[0] + 0ull;
    st32((sp0 + 156u), reg(c, t3));
    c.r[a1].sd[0] = sx(0x00010000u);
    ld128((sp0 + 144u) & ~15u, c.r[t2]);
    c.r[a0].d[0] = c.r[a1].d[0] + 0ull;
    li(c, t1, reg(c, s5) + reg(c, t1));
    c.r[v1].sd[0] = sx(0x00010000u);
    li(c, t0, reg(c, s5) + reg(c, t0));
    li(c, a3, reg(c, s5) + reg(c, a3));
    li(c, a2, reg(c, s5) + reg(c, a2));
    li(c, a1, reg(c, s5) + reg(c, a1));
    li(c, a0, reg(c, s5) + reg(c, a0));
    li(c, v1, reg(c, s5) + reg(c, v1));
    st128((reg(c, t1) - 11776u) & ~15u, c.r[t2]);
    st32((reg(c, t0) - 11760u), reg(c, t3));
    st32((reg(c, a3) - 11756u), 0u);
    st32((reg(c, a2) - 11752u), 0u);
    ld128((reg(c, a1) - 11776u) & ~15u, c.r[a1]);
    st128((reg(c, a0) - 11744u) & ~15u, c.r[a1]);
    st8((reg(c, v1) - 11728u), static_cast<std::uint8_t>(0u));
    c.r[ra].d[0] = ld64((sp0 + 112u));
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 37;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 160u);  c.pc = to; return true; }
}

// FUN_0025BFC0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 3526A0; 3 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0025BFC0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    st8((reg(c, a0) + 849u), static_cast<std::uint8_t>(reg(c, a1)));
    c.r[v1].d[0] = ld8((reg(c, a0) + 849u));
    c.budget -= 10;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 32u));
            c.f[22] = ld32((sp0 + 8u));
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.f[21] = ld32((sp0 + 4u));
            c.f[20] = ld32((sp0));
            c.budget -= 6;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
        }
    }
    li(c, t9, ld32((reg(c, a0) + 36u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 4;
    VCALL(0x0025C000u);
    li(c, t9, ld32((reg(c, s0) + 36u)));
    c.r[v1].sd[0] = sx(0x3F800000u);
    ld128((reg(c, v0)) & ~15u, c.r[v0]);
    st32((sp0 + 64u), 0u);
    st32((sp0 + 76u), reg(c, v1));
    st32((sp0 + 68u), 0u);
    st32((sp0 + 72u), 0u);
    li(c, t9, ld32((reg(c, t9) + 24u)));
    st128((sp0 + 64u) & ~15u, c.r[v0]);
    c.f[22] = ld32((sp0 + 72u));
    c.f[21] = ld32((sp0 + 68u));
    c.budget -= 13;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0025C034u);
    c.budget -= 2;
    c.f[20] = ld32((reg(c, v0))); CALL(0x003526A0u, 0x0025C03Cu);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
    c.r[v1].sd[0] = sx(0x3F000000u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    st32((sp0 + 60u), reg(c, v0));
    c.f[0] = reg(c, v1);
    st32((sp0 + 52u), c.f[21]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
    st32((sp0 + 56u), c.f[22]);
    st32((sp0 + 48u), c.f[0]);
    li(c, t9, ld32((reg(c, s0) + 36u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 14;
    li(c, a1, sp0 + 48u); VCALL(0x0025C074u);
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0025BFE8u | kUnwind; return true; }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.f[21] = ld32((sp0 + 4u));
    c.f[20] = ld32((sp0));
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
}

// FUN_0025C270: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 352690; 3 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0025C270(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    li(c, t9, ld32((reg(c, a0) + 36u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 9;
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull; VCALL(0x0025C294u);
    li(c, t9, ld32((reg(c, s0) + 36u)));
    c.r[v1].sd[0] = sx(0x3F800000u);
    ld128((reg(c, v0)) & ~15u, c.r[v0]);
    st32((sp0 + 64u), 0u);
    st32((sp0 + 76u), reg(c, v1));
    st32((sp0 + 68u), 0u);
    st32((sp0 + 72u), 0u);
    li(c, t9, ld32((reg(c, t9) + 24u)));
    st128((sp0 + 64u) & ~15u, c.r[v0]);
    c.f[21] = ld32((sp0 + 72u));
    c.budget -= 12;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0025C2C4u);
    c.budget -= 2;
    c.f[20] = ld32((reg(c, v0) + 4u)); CALL(0x00352690u, 0x0025C2CCu);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
    c.r[v1].sd[0] = sx(0x3F000000u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    st32((sp0 + 60u), reg(c, v0));
    c.f[1] = reg(c, v1);
    c.f[0] = ld32((sp0 + 64u));
    c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[2]);
    st32((sp0 + 56u), c.f[21]);
    st32((sp0 + 48u), c.f[0]);
    st32((sp0 + 52u), c.f[1]);
    li(c, t9, ld32((reg(c, s0) + 36u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 15;
    li(c, a1, sp0 + 48u); VCALL(0x0025C308u);
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.f[20] = ld32((sp0));
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
}

// FUN_0025C320: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 3526A0; 3 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0025C320(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    li(c, t9, ld32((reg(c, a0) + 36u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 10;
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull; VCALL(0x0025C348u);
    li(c, t9, ld32((reg(c, s0) + 36u)));
    c.r[v1].sd[0] = sx(0x3F800000u);
    ld128((reg(c, v0)) & ~15u, c.r[v0]);
    st32((sp0 + 64u), 0u);
    st32((sp0 + 76u), reg(c, v1));
    st32((sp0 + 68u), 0u);
    st32((sp0 + 72u), 0u);
    li(c, t9, ld32((reg(c, t9) + 24u)));
    st128((sp0 + 64u) & ~15u, c.r[v0]);
    c.f[22] = ld32((sp0 + 72u));
    c.f[21] = ld32((sp0 + 68u));
    c.budget -= 13;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0025C37Cu);
    c.budget -= 2;
    c.f[20] = ld32((reg(c, v0))); CALL(0x003526A0u, 0x0025C384u);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
    c.r[v1].sd[0] = sx(0x3F000000u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    st32((sp0 + 60u), reg(c, v0));
    c.f[0] = reg(c, v1);
    st32((sp0 + 52u), c.f[21]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
    st32((sp0 + 56u), c.f[22]);
    st32((sp0 + 48u), c.f[0]);
    li(c, t9, ld32((reg(c, s0) + 36u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 14;
    li(c, a1, sp0 + 48u); VCALL(0x0025C3BCu);
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.f[21] = ld32((sp0 + 4u));
    c.f[20] = ld32((sp0));
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
}

// FUN_0025C780: guarda a1 en el byte +849 de a0 y, si no es 0, pide por metodos virtuales del objeto +36 un Vec4 y un float,
// arma un Vec4 (x = 0.5 * (float - f del resultado de FUN_003526A0), y z w del Vec4 pedido, w = 1) y lo pasa a otro metodo
// virtual; en cualquier caso termina llamando a FUN_0025B890(a0). Evidencia: traduccion. Confianza: baja.
bool object_set_flag_and_update_params(Cpu &c, std::uint32_t depth) {
    enter(c, 80, 32);
    save(c, s0, 16);
    const std::uint32_t t = reg(c, sp);
    st32(t + 8u, c.f[22]);
    st32(t + 4u, c.f[21]);
    st32(t, c.f[20]);
    st8(reg(c, a0) + 849u, static_cast<std::uint8_t>(reg(c, a1)));
    c.r[v0].d[0] = ld8(reg(c, a0) + 849u);
    c.budget -= 10;
    const bool flagged = c.r[v0].d[0] != 0ull;
    move(c, s0, a0);
    if (flagged) {
        li(c, t9, ld32(reg(c, a0) + 36u));
        li(c, t9, ld32(reg(c, t9) + 16u));
        c.budget -= 4;
        if (!jalv(c, 0x0025C7C8u, depth)) return true;
        li(c, t9, ld32(reg(c, s0) + 36u));
        li(c, v1, 0x3F800000u);
        ld128(reg(c, v0) & ~15u, c.r[v0]);
        st32(t + 64u, 0u);
        st32(t + 76u, reg(c, v1));
        st32(t + 68u, 0u);
        st32(t + 72u, 0u);
        li(c, t9, ld32(reg(c, t9) + 24u));
        st128((t + 64u) & ~15u, c.r[v0]);
        c.f[22] = ld32(t + 72u);
        c.f[21] = ld32(t + 68u);
        c.budget -= 13;
        move(c, a0, s0);
        if (!jalv(c, 0x0025C7FCu, depth)) return true;
        c.budget -= 2;
        c.f[20] = ld32(reg(c, v0));
        CALL(0x003526A0u, 0x0025C804u);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
        li(c, v1, 0x3F000000u);
        li(c, v0, 0x3F800000u);
        move(c, a0, s0);
        st32(t + 60u, reg(c, v0));
        c.f[0] = reg(c, v1);
        st32(t + 52u, c.f[21]);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
        st32(t + 56u, c.f[22]);
        st32(t + 48u, c.f[0]);
        li(c, t9, ld32(reg(c, s0) + 36u));
        li(c, t9, ld32(reg(c, t9) + 12u));
        c.budget -= 14;
        li(c, a1, t + 48u);
        if (!jalv(c, 0x0025C83Cu, depth)) return true;
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0025C7A8u | kUnwind;
            return true;
        }
    }
    c.budget -= 2;
    move(c, a0, s0);
    CALL(0x0025B890u, 0x0025C7B0u);
    c.budget -= 2;
    restore_ra(c, 32);
    c.f[22] = ld32(t + 8u);
    restore(c, s0, 16);
    c.f[21] = ld32(t + 4u);
    c.f[20] = ld32(t);
    c.budget -= 6;
    return leave(c, 80);
}

// FUN_00337400: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 13EE30, 14B8E0, 14B940, 14BBD0, 15F010, 3B1360, 3B1400, 3B14B0, 3B1740, 3B1790, 3B17B0, 3B1890; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00337400(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
L_00337400:;
    for (;;) {
        li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
        st64((sp0 + 48u), c.r[ra].d[0]);
        st128((sp0 + 32u) & ~15u, c.r[s1]);
        st128((sp0 + 16u) & ~15u, c.r[s0]);
        st32((sp0), c.f[20]);
        c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a0) + 428u)));
        c.r[at].d[0] = c.r[v1].d[0] < static_cast<std::uint64_t>(6ll) ? 1ull : 0ull;
        c.budget -= 10;
        { const bool t = c.r[at].d[0] == 0ull; c.f[20] = c.f[12];
            if (t) {
                c.r[ra].d[0] = ld64((sp0 + 48u));
                c.budget -= 1;
                c.f[20] = ld32((sp0));
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 5;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
            }
        }
        c.r[a1].sd[0] = sx(0x00480000u);
        li(c, v1, reg(c, v1) << 2);
        li(c, a1, reg(c, a1) - 27408u);
        li(c, v1, reg(c, v1) + reg(c, a1));
        li(c, v1, ld32((reg(c, v1))));
        c.budget -= 7;
        { const std::uint32_t tt = reg(c, v1); c.pc = tt; switch (tt) { case 0x00337400u: goto L_00337400; case 0x00337444u: goto L_00337444; case 0x00337454u: goto L_00337454; case 0x0033745Cu: goto L_0033745C; case 0x00337484u: goto L_00337484; case 0x0033748Cu: goto L_0033748C; case 0x00337494u: goto L_00337494; case 0x003374A4u: goto L_003374A4; case 0x003374B0u: goto L_003374B0; case 0x003374B8u: goto L_003374B8; case 0x003374D8u: goto L_003374D8; case 0x003374F4u: goto L_003374F4; case 0x00337500u: goto L_00337500; case 0x0033754Cu: goto L_0033754C; case 0x00337554u: goto L_00337554; case 0x00337564u: goto L_00337564; case 0x0033756Cu: goto L_0033756C; case 0x00337574u: goto L_00337574; case 0x0033757Cu: goto L_0033757C; case 0x00337588u: goto L_00337588; case 0x00337594u: goto L_00337594; case 0x003375C4u: goto L_003375C4; default: break; } return tail(c, tt, depth); }
        break;
    }
L_00337444:;
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 4;
    VCALL(0x00337454u);
L_00337454:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0014B940u, 0x0033745Cu);
L_0033745C:;
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 64u), 0u);
    st32((sp0 + 76u), reg(c, v0));
    st32((sp0 + 68u), 0u);
    st32((sp0 + 72u), 0u);
    ld128((reg(c, s0) + 32u) & ~15u, c.r[v0]);
    st128((sp0 + 64u) & ~15u, c.r[v0]);
    li(c, a0, ld32((reg(c, s0) + 424u)));
    c.budget -= 10;
    li(c, a1, sp0 + 64u); CALL(0x003B1890u, 0x00337484u);
L_00337484:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 424u))); CALL(0x003B17B0u, 0x0033748Cu);
L_0033748C:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 424u))); CALL(0x003B14B0u, 0x00337494u);
L_00337494:;
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 428u)));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    st16((reg(c, s0) + 428u), static_cast<std::uint16_t>(reg(c, v1)));
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.budget -= 1;
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
L_003374A4:;
    c.f[13] = ld32((reg(c, s0) + 432u));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s0) + 424u))); CALL(0x003B1740u, 0x003374B0u);
L_003374B0:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 424u))); CALL(0x003B1790u, 0x003374B8u);
L_003374B8:;
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 48u));
        c.budget -= 1;
        c.f[20] = ld32((sp0));
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 5;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
    }
    li(c, v1, 0u + 1u);
    st8((reg(c, s0) + 430u), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 428u)));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 6;
    st16((reg(c, s0) + 428u), static_cast<std::uint16_t>(reg(c, v1)));
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.budget -= 1;
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
L_003374D8:;
    c.r[v1].d[0] = ld8((reg(c, s0) + 431u));
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 48u));
        c.budget -= 1;
        c.f[20] = ld32((sp0));
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 5;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
    }
    st8((reg(c, s0) + 430u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 431u), static_cast<std::uint8_t>(0u));
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s0) + 424u))); CALL(0x003B17B0u, 0x003374F4u);
L_003374F4:;
    li(c, v1, 0u + 3u);
    c.budget -= 3;
    st16((reg(c, s0) + 428u), static_cast<std::uint16_t>(reg(c, v1)));
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.budget -= 1;
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
L_00337500:;
    c.f[1] = ld32((reg(c, s0) + 432u));
    c.r[v0].sd[0] = sx(0x3C230000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
    c.f[0] = 0u;
    c.f[2] = reg(c, v0);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[1] = fp::ee::msub(c.fcr31, c.facc, c.f[2], c.f[20]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 10;
    { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s0) + 432u), c.f[1]);
        if (!t) {
            st32((reg(c, s0) + 432u), c.f[0]);
            li(c, v0, 0u + 1u);
            st8((reg(c, s0) + 430u), static_cast<std::uint8_t>(reg(c, v0)));
            c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 428u)));
            li(c, v0, reg(c, v0) + 1u);
            st16((reg(c, s0) + 428u), static_cast<std::uint16_t>(reg(c, v0)));
            c.budget -= 6;
        }
    }
    c.f[12] = ld32((reg(c, s0) + 432u));
    c.budget -= 3;
    li(c, a0, reg(c, s0) + 192u); CALL(0x0015F010u, 0x0033754Cu);
L_0033754C:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0014BBD0u, 0x00337554u);
L_00337554:;
    li(c, a0, ld32((reg(c, s0) + 424u)));
    c.f[13] = ld32((reg(c, s0) + 432u));
    c.budget -= 4;
    c.f[12] = c.f[20]; CALL(0x003B1740u, 0x00337564u);
L_00337564:;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
L_0033756C:;
    c.budget -= 2;
    CALL(0x0014B8E0u, 0x00337574u);
L_00337574:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 424u))); CALL(0x003B1400u, 0x0033757Cu);
L_0033757C:;
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0) + 428u)));
    li(c, v0, reg(c, v0) + 1u);
    st16((reg(c, s0) + 428u), static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 3;
L_00337588:;
    li(c, a0, ld32((reg(c, s0) + 12u)));
    c.budget -= 3;
    c.r[s1].d[0] = 0ull + 0ull; CALL(0x0013EE30u, 0x00337594u);
L_00337594:;
    li(c, v1, 0u + 3u);
    c.budget -= 3;
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { goto L_003375B4; } }
        }
    }
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 1;
L_003375B4:;
    c.budget -= 2;
    if (c.r[s1].d[0] == 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 48u));
        c.budget -= 1;
        c.f[20] = ld32((sp0));
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 5;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 424u))); CALL(0x003B1360u, 0x003375C4u);
L_003375C4:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, 0u + 1000u);
        st16((reg(c, s0) + 428u), static_cast<std::uint16_t>(reg(c, v1)));
        c.budget -= 2;
    }
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.budget -= 1;
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
}

// FUN_00337B40: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 3189D0, 322CE0, 322D30. Evidencia: traduccion. Confianza: baja.
bool vec_func_00337B40(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    st64((sp0 + 80u), c.r[ra].d[0]);
    st128((sp0 + 64u) & ~15u, c.r[s0]);
    st32((reg(c, a0) + 40u), 0u);
    st32((reg(c, a0) + 44u), 0u);
    c.r[v1].d[0] = ld8((reg(c, a0) + 1u));
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    st8((reg(c, v0) + 680u), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[v0].d[0] = ld8((reg(c, a0)));
    c.budget -= 11;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        li(c, v1, 0u + 1u);
        c.budget -= 4;
        st8((reg(c, v0) + 832u), static_cast<std::uint8_t>(reg(c, v1)));
    } else {
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        st8((reg(c, v0) + 832u), static_cast<std::uint8_t>(0u));
        c.budget -= 2;
    }
    c.r[v0].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 29164u)));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull; li(c, s0, ld32((reg(c, gp) - 28968u)));
        if (t) {
            st32((sp0), 0u);
            c.f[13] = 0u;
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 8u), 0u);
            st32((sp0 + 16u), reg(c, v0));
            c.f[12] = reg(c, v0);
            st32((sp0 + 24u), 0u);
            c.r[a0].sd[0] = sx(0x00410000u);
            st32((sp0 + 32u), 0u);
            li(c, a0, reg(c, a0) - 30736u);
            st32((sp0 + 40u), 0u);
            c.f[14] = c.f[13];
            st32((sp0 + 48u), 0u);
            c.f[15] = c.f[13];
            c.f[16] = c.f[13];
            st32((sp0 + 56u), reg(c, v0));
            c.f[17] = c.f[12];
            c.f[18] = c.f[13];
            c.budget -= 20;
            c.f[19] = c.f[13]; CALL(0x00322D30u, 0x00337C48u);
            li(c, v0, 0u + 1u);
            c.budget -= 3;
            st8((reg(c, gp) - 29164u), static_cast<std::uint8_t>(reg(c, v0)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00337B90u | kUnwind; return true; }
        }
    }
    c.budget -= 2;
    li(c, a0, sp0 + 96u); CALL(0x00322CE0u, 0x00337B98u);
    c.r[v0].sd[0] = sx(0x00410000u);
    li(c, a2, sp0 + 96u);
    li(c, v0, reg(c, v0) - 30736u);
    ld128((reg(c, v0)) & ~15u, c.r[a1]);
    ld128((reg(c, v0) + 16u) & ~15u, c.r[a0]);
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a2)) & ~15u, c.r[a1]);
    st128((reg(c, a2) + 16u) & ~15u, c.r[a0]);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, a2) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a2) + 48u) & ~15u, c.r[v0]);
    li(c, v1, ld32((reg(c, s0) + combate::escenario)));
    ld128((sp0 + 96u) & ~15u, c.r[v0]);
    li(c, a0, reg(c, v1) + 64u);
    st128((reg(c, v1) + 64u) & ~15u, c.r[v0]);
    ld128((sp0 + 112u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 80u) & ~15u, c.r[v0]);
    ld128((sp0 + 128u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 96u) & ~15u, c.r[v0]);
    ld128((sp0 + 144u) & ~15u, c.r[v0]);
    c.budget -= 22;
    st128((reg(c, v1) + 112u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x00337BF0u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    ld128((sp0 + 64u) & ~15u, c.r[s0]);
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 160u);  c.pc = to; return true; }
}

// FUN_00337C60: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 288D20, 2A69A0, 2A6AA0, 3189D0, 322CE0; 5 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00337C60(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 320u); sp0 = reg(c, sp);
    li(c, v0, 0u + 2u);
    st64((sp0 + 80u), c.r[ra].d[0]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    c.r[v1].d[0] = ld8((reg(c, v1) + 832u));
    st8((reg(c, a0)), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    c.r[v1].d[0] = ld8((reg(c, v1) + 680u));
    st8((reg(c, a0) + 1u), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, s1, ld32((reg(c, gp) - 28968u)));
    c.budget -= 19;
    { const bool t = c.r[s2].d[0] == c.r[v0].d[0]; c.r[s3].d[0] = c.r[a1].d[0] + 0ull;
        if (!t) {
            li(c, a2, 0u + 1u);
            c.budget -= 3;
            if (c.r[s2].d[0] != c.r[a2].d[0]) {
                c.budget -= 2;
            } else {
                li(c, a0, ld32((reg(c, s3))));
                c.f[12] = 0u;
                c.budget -= 4;
                li(c, a1, 0u + 2120u); CALL(0x002A6AA0u, 0x00337CD0u);
                c.r[v0].sd[0] = sx(0x3E0F0000u);
                c.r[v1].sd[0] = sx(0x41900000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 23593ull;
                st32((sp0 + 212u), 0u);
                st32((sp0 + 208u), reg(c, v0));
                c.r[v0].sd[0] = sx(0x3F800000u);
                st32((sp0 + 216u), reg(c, v1));
                st32((sp0 + 220u), reg(c, v0));
                ld128((sp0 + 208u) & ~15u, c.r[v0]);
                st128((reg(c, s4) + 16u) & ~15u, c.r[v0]);
                c.budget -= 12;
                st32((reg(c, s4) + 36u), 0u);
            }
        } else {
            li(c, a0, ld32((reg(c, s3))));
            c.f[12] = 0u;
            li(c, a1, 0u + 2110u);
            c.budget -= 5;
            li(c, a2, 0u + 1u); CALL(0x002A6AA0u, 0x00337D14u);
            c.r[v0].sd[0] = sx(0xC1D00000u);
            c.r[v1].sd[0] = sx(0x3F800000u);
            st32((sp0 + 196u), reg(c, v0));
            c.r[v0].sd[0] = sx(0x41A50000u);
            st32((sp0 + 192u), 0u);
            c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;
            st32((sp0 + 204u), reg(c, v1));
            st32((sp0 + 200u), reg(c, v0));
            ld128((sp0 + 192u) & ~15u, c.r[v1]);
            c.r[v0].sd[0] = sx(0x3D8F0000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 23593ull;
            st128((reg(c, s4) + 16u) & ~15u, c.r[v1]);
            st32((reg(c, s4) + 36u), reg(c, v0));
            c.budget -= 13;
        }
    }
    c.r[v0].sd[0] = sx(0x004C0000u);
    li(c, a0, sp0 + 312u);
    li(c, v0, reg(c, v0) - 26720u);
    st32((sp0 + 316u), reg(c, v0));
    c.f[12] = 0u;
    li(c, t9, ld32((reg(c, a0) + 4u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 9;
    VCALL(0x00337D6Cu);
    li(c, t1, ld32((reg(c, s1) + combate::escenario)));
    c.r[t0].sd[0] = sx(0x00490000u);
    c.r[a0].sd[0] = sx(0x00490000u);
    c.r[v1].sd[0] = sx(0x00490000u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, t0, reg(c, t0) - 19616u);
    li(c, a0, reg(c, a0) - 19614u);
    li(c, v1, reg(c, v1) - 19612u);
    li(c, a1, sp0 + 176u);
    li(c, a2, sp0 + 312u);
    c.r[t1].d[0] = ld16((reg(c, t1) + 448u));
    st32((sp0 + 188u), reg(c, v0));
    li(c, v0, reg(c, t1) << 3);
    li(c, v0, reg(c, v0) - reg(c, t1));
    li(c, v0, reg(c, v0) << 2);
    li(c, t0, reg(c, t0) + reg(c, v0));
    li(c, a0, reg(c, a0) + reg(c, v0));
    li(c, v0, reg(c, v1) + reg(c, v0));
    c.r[t0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, t0))));
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a0))));
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v0))));
    c.f[1] = reg(c, t0);
    c.f[0] = reg(c, v1);
    c.f[1] = fp::cvt_s_w(c.f[1]);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    st32((sp0 + 180u), c.f[0]);
    c.f[0] = reg(c, v0);
    st32((sp0 + 176u), c.f[1]);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    st32((sp0 + 184u), c.f[0]);
    li(c, a0, ld32((reg(c, s3))));
    li(c, t9, ld32((reg(c, a0) + 12u)));
    li(c, t9, ld32((reg(c, t9) + 392u)));
    c.budget -= 37;
    li(c, a3, 0u + 1u); VCALL(0x00337E00u);
    li(c, a0, ld32((reg(c, s3))));
    li(c, t9, ld32((reg(c, a0) + 12u)));
    li(c, t9, ld32((reg(c, t9) + 84u)));
    c.budget -= 5;
    VCALL(0x00337E14u);
    li(c, a0, ld32((reg(c, s3))));
    li(c, t9, ld32((reg(c, a0) + 12u)));
    li(c, t9, ld32((reg(c, t9) + 88u)));
    c.budget -= 5;
    VCALL(0x00337E28u);
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s3)))); CALL(0x002A69A0u, 0x00337E30u);
    li(c, s0, ld32((reg(c, s1) + combate::escenario)));
    li(c, v0, 0u + 12u);
    c.r[v1].d[0] = ld16((reg(c, s0) + 448u));
    c.budget -= 5;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.budget -= 2;
        li(c, a0, sp0 + 240u); CALL(0x00322CE0u, 0x00337ECCu);
        c.r[v0].sd[0] = sx(0x3F800000u);
        li(c, a1, sp0 + 240u);
        st32((sp0 + 164u), reg(c, v0));
        st32((sp0 + 172u), reg(c, v0));
        ld128((reg(c, s0) + 64u) & ~15u, c.r[v0]);
        st32((sp0 + 160u), 0u);
        st32((sp0 + 168u), 0u);
        ld128((sp0 + 160u) & ~15u, c.r[v1]);
        st128((reg(c, a1)) & ~15u, c.r[v0]);
        ld128((reg(c, s0) + 80u) & ~15u, c.r[a0]);
        ld128((sp0 + 240u) & ~15u, c.r[v0]);
        st128((reg(c, a1) + 16u) & ~15u, c.r[a0]);
        ld128((reg(c, s0) + 96u) & ~15u, c.r[a0]);
        st128((reg(c, a1) + 32u) & ~15u, c.r[a0]);
        ld128((reg(c, s0) + 112u) & ~15u, c.r[a0]);
        st128((reg(c, a1) + 48u) & ~15u, c.r[a0]);
        st128((sp0 + 288u) & ~15u, c.r[v1]);
        li(c, v1, ld32((reg(c, s1) + combate::escenario)));
        st128((reg(c, v1) + 64u) & ~15u, c.r[v0]);
        li(c, a0, reg(c, v1) + 64u);
        ld128((sp0 + 256u) & ~15u, c.r[v0]);
        st128((reg(c, v1) + 80u) & ~15u, c.r[v0]);
        ld128((sp0 + 272u) & ~15u, c.r[v0]);
        st128((reg(c, v1) + 96u) & ~15u, c.r[v0]);
        ld128((sp0 + 288u) & ~15u, c.r[v0]);
        c.budget -= 27;
        st128((reg(c, v1) + 112u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x00337F38u);
        c.budget -= 2;
        li(c, a1, ld32((reg(c, s3))));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00337E48u | kUnwind; return true; }
    } else {
        li(c, a1, ld32((reg(c, s3))));
        c.budget -= 1;
    }
    li(c, t9, ld32((reg(c, a1) + 12u)));
    li(c, t9, ld32((reg(c, t9) + 60u)));
    c.budget -= 4;
    li(c, a0, sp0 + 96u); VCALL(0x00337E58u);
    li(c, v0, sp0 + 96u);
    st32((sp0 + 224u), 0u);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v1]);
    c.f[3] = ld32((reg(c, s4) + 16u));
    st32((sp0 + 228u), 0u);
    st32((sp0 + 232u), 0u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 236u), reg(c, v0));
    st128((sp0 + 224u) & ~15u, c.r[v1]);
    c.f[2] = ld32((sp0 + 224u));
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    c.f[1] = ld32((sp0 + 228u));
    c.f[0] = ld32((sp0 + 232u));
    c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[3]);
    st32((reg(c, v0) + combate::camara_pelea + camara_pelea::objetivo), c.f[2]);
    st32((reg(c, v0) + combate::camara_pelea + camara_pelea::objetivo + 4u), c.f[1]);
    st32((reg(c, v0) + combate::camara_pelea + camara_pelea::objetivo + 8u), c.f[0]);
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    c.budget -= 20;
    li(c, a0, reg(c, v0) + combate::camara_pelea); CALL(0x00288D20u, 0x00337EA8u);
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    st8((reg(c, v1) + 680u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s4) + 40u), reg(c, s2));
    li(c, v1, ld32((reg(c, s3))));
    st32((reg(c, s4) + 44u), reg(c, v1));
    c.budget -= 7;
    st32((reg(c, s4) + 32u), 0u);
    c.r[ra].d[0] = ld64((sp0 + 80u));
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 8;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 320u);  c.pc = to; return true; }
}

// FUN_00358950: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 1363C0, 136ED0, 137320, 14AD90, 14CFD0, 14D7B0, 14D940, 153FE0, 154110, 154CD0, 154D40, 15E020, 189070, 25A180, 25C320, 25CB70, 331E70, 3322B0, 3ADB20; 3 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00358950(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 272u); sp0 = reg(c, sp);
    st64((sp0 + 128u), c.r[ra].d[0]);
    st128((sp0 + 112u) & ~15u, c.r[s6]);
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    li(c, a0, 0u + 1424u);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 4u), c.f[21]);
    c.budget -= 14;
    st32((sp0), c.f[20]); CALL(0x00100590u, 0x00358988u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            li(c, a2, 0u + 100u);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            li(c, a1, 0u + 8192u);
            c.r[a3].d[0] = c.r[a2].d[0] + 0ull;
            c.budget -= 6;
            c.r[t0].d[0] = c.r[a2].d[0] + 0ull; CALL(0x0015E020u, 0x003589A8u);
        }
    }
    st32((reg(c, s4) + 112u), reg(c, s0));
    li(c, v1, 0u + 1u);
    li(c, v0, ld32((reg(c, s4) + 112u)));
    li(c, a0, 0u + 16u);
    c.budget -= 6;
    st8((reg(c, v0) + 228u), static_cast<std::uint8_t>(reg(c, v1))); CALL(0x00100590u, 0x003589C0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0014D940u, 0x003589D0u);
        }
    }
    st32((reg(c, s4) + 76u), reg(c, s0));
    li(c, a1, 0u + 320u);
    li(c, a0, ld32((reg(c, s4) + 76u)));
    c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
    c.r[a3].d[0] = 0ull + 0ull;
    c.budget -= 7;
    li(c, t0, 0u + 1u); CALL(0x0014D7B0u, 0x003589ECu);
    c.budget -= 2;
    li(c, a0, 0u + 1424u); CALL(0x00100480u, 0x003589F4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[a2].sd[0] = sx(0x00150000u);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            li(c, a1, reg(c, a1) - 10816u);
            li(c, a2, reg(c, a2) - 10912u);
            li(c, a3, 0u + 64u);
            c.budget -= 8;
            li(c, t0, 0u + 22u); CALL(0x001022A0u, 0x00358A1Cu);
            c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 1;
        }
    }
    li(c, a0, sp0 + 224u);
    c.budget -= 3;
    st32((reg(c, s4) + 80u), reg(c, s0)); CALL(0x00154D40u, 0x00358A2Cu);
    c.r[v0].sd[0] = sx(0x004C0000u);
    li(c, s0, sp0 + 244u);
    li(c, s5, sp0 + 248u);
    li(c, s6, sp0 + 240u);
    li(c, v0, reg(c, v0) - 22960u);
    st32((sp0 + 252u), 0u);
    st16((sp0 + 256u), static_cast<std::uint16_t>(0u));
    st32((reg(c, s6)), reg(c, v0));
    st32((reg(c, s0)), 0u);
    st32((reg(c, s5)), 0u);
    st16((sp0 + 258u), static_cast<std::uint16_t>(0u));
    li(c, a0, ld32((reg(c, s4) + 108u)));
    c.budget -= 14;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x003ADB20u, 0x00358A64u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 224u); CALL(0x00153FE0u, 0x00358A70u);
    c.r[s3].d[0] = 0ull + 0ull;
    c.r[s2].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 3;
    { bool again;
    do {
        li(c, v1, ld32((reg(c, s0))));
        c.r[a3].d[0] = c.r[s3].d[0] + 0ull;
        li(c, a0, ld32((reg(c, s4) + 80u)));
        c.r[t0].d[0] = 0ull + 0ull;
        li(c, v0, ld32((reg(c, s5))));
        li(c, a2, ld32((reg(c, s4) + 76u)));
        li(c, v1, reg(c, v1) + reg(c, s2));
        li(c, v1, ld32((reg(c, v1))));
        li(c, a0, reg(c, a0) + reg(c, s1));
        c.budget -= 11;
        li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x0014CFD0u, 0x00358AA8u);
        li(c, s3, reg(c, s3) + 1u);
        li(c, s2, reg(c, s2) + 4u);
        c.r[v0].d[0] = c.r[s3].sd[0] < 22ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 64u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00358A7Cu | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    c.r[v0].sd[0] = sx(0x004C0000u);
    li(c, a0, sp0 + 224u);
    li(c, v0, reg(c, v0) - 22960u);
    c.budget -= 4;
    st32((reg(c, s6)), reg(c, v0)); CALL(0x00154110u, 0x00358CD0u);
    li(c, a0, sp0 + 224u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x00154CD0u, 0x00358CDCu);
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00358AC4u | kUnwind; return true; }
    c.budget -= 2;
    li(c, a0, 0u + 4u); CALL(0x00100590u, 0x00358ACCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            li(c, a0, ld32((reg(c, s4) + 108u)));
            c.budget -= 3;
            li(c, a1, 0u + 1u); CALL(0x003ADB20u, 0x00358CF0u);
            c.budget -= 2;
            st32((reg(c, s0)), reg(c, v0));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00358AD4u | kUnwind; return true; }
        }
    }
    st32((reg(c, s4) + 88u), reg(c, s0));
    c.r[v0].sd[0] = sx(0x00480000u);
    ld128((reg(c, v0) - 28336u) & ~15u, c.r[v1]);
    li(c, a0, sp0 + 144u);
    c.r[s2].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s1, ld32((reg(c, s4) + 88u)));
    c.r[v0].sd[0] = sx(0x00480000u);
    c.f[21] = ld32((reg(c, v0) - 28368u));
    c.r[v0].sd[0] = sx(0x00480000u);
    c.f[20] = ld32((reg(c, v0) - 28364u));
    c.budget -= 12;
    st128((sp0 + 208u) & ~15u, c.r[v1]); CALL(0x00154D40u, 0x00358B04u);
    c.r[v0].sd[0] = sx(0x004C0000u);
    li(c, s0, sp0 + 160u);
    li(c, v0, reg(c, v0) - 22960u);
    st32((sp0 + 164u), 0u);
    st32((sp0 + 168u), 0u);
    st32((reg(c, s0)), reg(c, v0));
    st32((sp0 + 172u), 0u);
    st16((sp0 + 176u), static_cast<std::uint16_t>(0u));
    st16((sp0 + 178u), static_cast<std::uint16_t>(0u));
    li(c, a1, ld32((reg(c, s1))));
    c.budget -= 12;
    li(c, a0, sp0 + 144u); CALL(0x00153FE0u, 0x00358B34u);
    li(c, v1, ld32((sp0 + 164u)));
    c.r[v0].d[0] = c.r[s2].d[0] & 65535ull;
    li(c, a0, reg(c, v0) << 2);
    li(c, v0, ld32((sp0 + 168u)));
    li(c, v1, reg(c, v1) + reg(c, a0));
    li(c, v1, ld32((reg(c, v1))));
    c.budget -= 8;
    li(c, s1, reg(c, v0) + reg(c, v1));
    c.r[v0].sd[0] = sx(0x004C0000u);
    li(c, a0, sp0 + 144u);
    li(c, v0, reg(c, v0) - 22960u);
    c.budget -= 5;
    st32((reg(c, s0)), reg(c, v0)); CALL(0x00154110u, 0x00358D0Cu);
    li(c, a0, sp0 + 144u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x00154CD0u, 0x00358D18u);
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00358B54u | kUnwind; return true; }
    c.budget -= 2;
    li(c, a0, 0u + 976u); CALL(0x00100590u, 0x00358B5Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 1u); CALL(0x003322B0u, 0x00358B70u);
        }
    }
    c.budget -= 2;
    st32((reg(c, s4) + 92u), reg(c, s0)); CALL(0x001363C0u, 0x00358B78u);
    li(c, a0, ld32((reg(c, v0))));
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.r[a1].d[0] = 0ull + 0ull;
    ld128((sp0 + 208u) & ~15u, c.r[v0]);
    st32((sp0 + 264u), c.f[21]);
    st32((sp0 + 204u), reg(c, v1));
    st32((sp0 + 268u), c.f[20]);
    st32((sp0 + 192u), 0u);
    st32((sp0 + 196u), 0u);
    st32((sp0 + 200u), 0u);
    c.budget -= 12;
    st128((sp0 + 192u) & ~15u, c.r[v0]); CALL(0x0025CB70u, 0x00358BA8u);
    li(c, a0, ld32((reg(c, s4) + 92u)));
    c.r[t0].d[0] = c.r[v0].d[0] + 0ull;
    c.r[t1].d[0] = c.r[s1].d[0] + 0ull;
    li(c, a1, sp0 + 192u);
    li(c, a2, sp0 + 264u);
    li(c, a3, 0u + 1u);
    c.budget -= 8;
    c.r[t2].d[0] = 0ull + 0ull; CALL(0x00331E70u, 0x00358BC8u);
    li(c, a0, ld32((reg(c, s4) + 92u)));
    li(c, t9, ld32((reg(c, a0) + 768u)));
    li(c, t9, ld32((reg(c, t9) + 180u)));
    c.budget -= 5;
    li(c, a1, 0u + 38u); VCALL(0x00358BDCu);
    li(c, v0, ld32((reg(c, s4) + 92u)));
    c.budget -= 3;
    li(c, a0, reg(c, v0) + 812u); CALL(0x0025A180u, 0x00358BE8u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0025C320u, 0x00358BF8u);
    }
    c.budget -= 2;
    CALL(0x001363C0u, 0x00358C00u);
    li(c, a1, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    li(c, a0, ld32((reg(c, s4) + 92u)));
    li(c, t9, ld32((reg(c, a0) + 768u)));
    li(c, t9, ld32((reg(c, t9) + 372u)));
    c.budget -= 5;
    VCALL(0x00358C24u);
    c.f[0] = ld32((sp0 + 212u));
    li(c, v0, 0u + 38u);
    li(c, a0, 0u + 20u);
    st32((reg(c, gp) - 28608u), c.f[0]);
    c.budget -= 6;
    st16((reg(c, s4) + 84u), static_cast<std::uint16_t>(reg(c, v0))); CALL(0x00100590u, 0x00358C3Cu);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].sd[0] = sx(0x004D0000u);
        c.r[v1].sd[0] = sx(0x004D0000u);
        li(c, a0, reg(c, a0) - 6064u);
        li(c, v1, reg(c, v1) - 6112u);
        st32((reg(c, v0) + 16u), reg(c, a0));
        st32((reg(c, v0) + 4u), 0u);
        st32((reg(c, v0) + 8u), 0u);
        st32((reg(c, v0) + 12u), 0u);
        st32((reg(c, v0) + 16u), reg(c, v1));
        c.budget -= 11;
        st32((reg(c, v0)), 0u);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00358C44u | kUnwind; return true; }
    }
    st32((reg(c, s4) + 96u), reg(c, v0));
    li(c, a1, reg(c, s4) + 88u);
    li(c, v0, ld32((reg(c, s4) + 96u)));
    st32((reg(c, v0) + 12u), reg(c, s4));
    li(c, a0, ld32((reg(c, s4) + 96u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 9;
    li(c, a2, reg(c, s4) + 80u); VCALL(0x00358C68u);
    li(c, v0, ld32((reg(c, s4) + 96u)));
    li(c, a0, 0u + 88u);
    li(c, v0, ld32((reg(c, v0) + 4u)));
    c.budget -= 5;
    st8((reg(c, v0) + 163u), static_cast<std::uint8_t>(0u)); CALL(0x00100590u, 0x00358C7Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 1536u); CALL(0x00136ED0u, 0x00358D58u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 6384u);
            li(c, v0, reg(c, v0) - 6376u);
            st32((reg(c, s0) + 56u), reg(c, v1));
            c.r[v1].sd[0] = sx(0x004D0000u);
            st32((reg(c, s0) + 20u), reg(c, v0));
            li(c, v1, reg(c, v1) - 6364u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            st32((reg(c, s0) + 36u), reg(c, v1));
            li(c, v0, reg(c, v0) - 26720u);
            st32((reg(c, s0) + 60u), 0u);
            st32((reg(c, s0) + 64u), 0u);
            st32((reg(c, s0) + 68u), 0u);
            st32((reg(c, s0) + 76u), reg(c, v0));
            st32((reg(c, s0) + 72u), 0u);
            st32((reg(c, s0) + 80u), 0u);
            c.budget -= 19;
            st32((reg(c, s0) + 84u), 0u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00358C84u | kUnwind; return true; }
        }
    }
    st32((reg(c, s4) + 100u), reg(c, s0));
    li(c, v0, ld32((reg(c, s4) + 100u)));
    st32((reg(c, v0) + 80u), reg(c, s4));
    li(c, a1, ld32((reg(c, s4) + 100u)));
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s4].d[0] + 0ull; CALL(0x00137320u, 0x00358C9Cu);
    c.budget -= 2;
    li(c, a0, 0u + 400u); CALL(0x00100590u, 0x00358CA4u);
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
            st32((reg(c, s0) + 60u), reg(c, v0)); CALL(0x0014AD90u, 0x00358DF0u);
            st32((reg(c, s0) + 368u), 0u);
            st32((reg(c, s0) + 372u), 0u);
            st32((reg(c, s0) + 376u), 0u);
            st32((reg(c, s0) + 380u), 0u);
            c.budget -= 6;
            st8((reg(c, s0) + 384u), static_cast<std::uint8_t>(0u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00358CACu | kUnwind; return true; }
        }
    }
    st32((reg(c, s4) + 104u), reg(c, s0));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s4) + 104u))); CALL(0x00189070u, 0x00358CB8u);
    c.budget -= 2;
    st8((reg(c, s4) + 118u), static_cast<std::uint8_t>(0u));
    c.r[ra].d[0] = ld64((sp0 + 128u));
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 12;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 272u);  c.pc = to; return true; }
}

// FUN_00359490: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 101F90, 1063A0, 11D2A0, 136940, 13EE30, 159920, 17BD90, 198E10, 198E70, 3189D0, 3229D0, 322CE0, 3597A0; 7 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00359490(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 336u); sp0 = reg(c, sp);
    li(c, v1, 0u + 21u);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    c.r[a1].d[0] = ld16((reg(c, a0)));
    c.budget -= 8;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0]; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            li(c, v1, 0u + 20u);
            c.budget -= 3;
            if (c.r[a1].d[0] != c.r[v1].d[0]) {
                li(c, v1, 0u + 10u);
                c.budget -= 3;
                if (c.r[a1].d[0] != c.r[v1].d[0]) {
                    c.budget -= 2;
                    if (c.r[a1].d[0] != 0ull) {
                        c.budget -= 2;
                    } else {
                        c.budget -= 2;
                        CALL(0x003597A0u, 0x003594E0u);
                        li(c, v1, 0u + 10u);
                        c.budget -= 3;
                        st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));
                    }
                } else {
                    c.r[v0].sd[0] = sx(0x00510000u);
                    li(c, t9, ld32((reg(c, s0) + 76u)));
                    c.f[0] = ld32((reg(c, v0) + 5904u));
                    c.r[v1].sd[0] = sx(0x3A030000u);
                    c.r[v1].d[0] = c.r[v1].d[0] | 4719ull;
                    li(c, a0, reg(c, s0) + 72u);
                    c.f[1] = reg(c, v1);
                    li(c, t9, ld32((reg(c, t9) + 8u)));
                    c.budget -= 10;
                    c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); VCALL(0x00359514u);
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
                        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x0035974Cu);
                        c.r[v0].sd[0] = sx(0x40490000u);
                        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                        c.f[1] = reg(c, v0);
                        c.budget -= 5;
                        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                        if (c.budget < 0 && preempt(c)) { c.pc = 0x00359550u | kUnwind; return true; }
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
                            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x00359774u);
                            c.r[v0].sd[0] = sx(0x40490000u);
                            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                            c.f[1] = reg(c, v0);
                            c.budget -= 5;
                            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                            if (c.budget < 0 && preempt(c)) { c.pc = 0x00359550u | kUnwind; return true; }
                        }
                    }
                    li(c, t9, ld32((reg(c, s0) + 76u)));
                    li(c, t9, ld32((reg(c, t9) + 12u)));
                    c.budget -= 4;
                    li(c, a0, reg(c, s0) + 72u); VCALL(0x00359560u);
                    c.budget -= 2;
                    li(c, a0, sp0 + 272u); CALL(0x00322CE0u, 0x00359568u);
                    li(c, t9, ld32((reg(c, s0) + 76u)));
                    c.r[v0].sd[0] = sx(0xC4FA0000u);
                    st32((sp0 + 260u), reg(c, v0));
                    li(c, a0, reg(c, s0) + 72u);
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    st32((sp0 + 256u), 0u);
                    st32((sp0 + 268u), reg(c, v0));
                    li(c, t9, ld32((reg(c, t9) + 8u)));
                    c.budget -= 10;
                    st32((sp0 + 264u), 0u); VCALL(0x00359590u);
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    li(c, a0, sp0 + 112u);
                    st32((sp0 + 244u), c.f[0]);
                    st32((sp0 + 252u), reg(c, v0));
                    st32((sp0 + 240u), 0u);
                    c.budget -= 7;
                    st32((sp0 + 248u), 0u); CALL(0x0017BD90u, 0x003595ACu);
                    c.budget -= 2;
                    li(c, a0, sp0 + 112u); CALL(0x00198E70u, 0x003595B4u);
                    li(c, a0, sp0 + 112u);
                    c.budget -= 3;
                    li(c, a1, sp0 + 240u); CALL(0x003229D0u, 0x003595C0u);
                    li(c, a0, sp0 + 48u);
                    li(c, a1, sp0 + 112u);
                    c.budget -= 4;
                    li(c, a2, sp0 + 272u); CALL(0x00198E10u, 0x003595D0u);
                    li(c, a0, sp0 + 272u);
                    c.budget -= 3;
                    li(c, a1, sp0 + 48u); CALL(0x00159920u, 0x003595DCu);
                    c.budget -= 2;
                    li(c, a0, sp0 + 176u); CALL(0x00322CE0u, 0x003595E4u);
                    c.budget -= 2;
                    li(c, a0, sp0 + 176u); CALL(0x00322CE0u, 0x003595ECu);
                    c.r[v0].sd[0] = sx(0x41200000u);
                    li(c, a0, sp0 + 272u);
                    st32((sp0 + 176u), reg(c, v0));
                    c.r[a1].d[0] = c.r[a0].d[0] + 0ull;
                    st32((sp0 + 196u), reg(c, v0));
                    li(c, a2, sp0 + 176u);
                    c.budget -= 8;
                    st32((sp0 + 216u), reg(c, v0)); CALL(0x001063A0u, 0x0035960Cu);
                    ld128((sp0 + 256u) & ~15u, c.r[v1]);
                    ld128((sp0 + 272u) & ~15u, c.r[v0]);
                    st128((sp0 + 320u) & ~15u, c.r[v1]);
                    li(c, v1, ld32((reg(c, s0) + 60u)));
                    li(c, a0, ld32((reg(c, v1) + 4u)));
                    st128((reg(c, a0)) & ~15u, c.r[v0]);
                    ld128((sp0 + 288u) & ~15u, c.r[v0]);
                    st128((reg(c, a0) + 16u) & ~15u, c.r[v0]);
                    ld128((sp0 + 304u) & ~15u, c.r[v0]);
                    st128((reg(c, a0) + 32u) & ~15u, c.r[v0]);
                    ld128((sp0 + 320u) & ~15u, c.r[v0]);
                    c.budget -= 13;
                    st128((reg(c, a0) + 48u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x00359640u);
                    c.budget -= 2;
                }
            } else {
                li(c, v0, ld32((reg(c, s0) + 60u)));
                li(c, v0, ld32((reg(c, v0))));
                c.budget -= 4;
                li(c, a0, ld32((reg(c, v0) + 256u))); CALL(0x0013EE30u, 0x00359658u);
                li(c, v1, 0u + 1u);
                c.budget -= 3;
                if (c.r[v0].d[0] == c.r[v1].d[0]) {
                    li(c, a1, ld32((reg(c, s0) + 84u)));
                    c.budget -= 3;
                    if (c.r[a1].d[0] != 0ull) {
                        li(c, a1, reg(c, a1) + 928u);
                        c.budget -= 1;
                    }
                    li(c, a0, ld32((reg(c, s0) + 60u)));
                    li(c, t9, ld32((reg(c, a0) + 12u)));
                    li(c, t9, ld32((reg(c, t9) + 28u)));
                    c.budget -= 5;
                    VCALL(0x00359688u);
                }
                li(c, a0, ld32((reg(c, s0) + 84u)));
                li(c, v1, 0u + 21u);
                st8((reg(c, a0) + 228u), static_cast<std::uint8_t>(0u));
                c.budget -= 5;
                st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));
            }
        } else {
            li(c, v0, ld32((reg(c, s0) + 60u)));
            li(c, a0, ld32((reg(c, v0))));
            li(c, t9, ld32((reg(c, a0) + 276u)));
            li(c, t9, ld32((reg(c, t9) + 28u)));
            c.budget -= 6;
            VCALL(0x003596B4u);
            c.budget -= 2;
            if (c.r[v0].d[0] == 0ull) {
                c.r[ra].d[0] = ld64((sp0 + 32u));
                c.budget -= 1;
                c.f[20] = ld32((sp0));
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 4;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
            }
            li(c, a0, ld32((reg(c, s0) + 64u)));
            c.r[a1].sd[0] = sx(0x00150000u);
            c.budget -= 4;
            li(c, a1, reg(c, a1) - 10080u); CALL(0x00101F90u, 0x003596CCu);
            st32((reg(c, s0) + 64u), 0u);
            c.r[a1].sd[0] = sx(0x00150000u);
            li(c, a0, ld32((reg(c, s0) + 68u)));
            c.budget -= 5;
            li(c, a1, reg(c, a1) - 10912u); CALL(0x00101F90u, 0x003596E0u);
            st32((reg(c, s0) + 68u), 0u);
            li(c, a0, ld32((reg(c, s0) + 60u)));
            c.budget -= 4;
            if (c.r[a0].d[0] != 0ull) {
                li(c, t9, ld32((reg(c, a0) + 12u)));
                li(c, t9, ld32((reg(c, t9) + 8u)));
                c.budget -= 4;
                li(c, a1, 0u + 1u); VCALL(0x00359700u);
            }
            st32((reg(c, s0) + 60u), 0u);
            li(c, a0, ld32((reg(c, s0) + 84u)));
            c.budget -= 4;
            if (c.r[a0].d[0] != 0ull) {
                li(c, t9, ld32((reg(c, a0) + 176u)));
                li(c, t9, ld32((reg(c, t9) + 8u)));
                c.budget -= 4;
                li(c, a1, 0u + 1u); VCALL(0x00359720u);
            }
            st32((reg(c, s0) + 84u), 0u);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 4;
            st32((reg(c, s0) + 80u), 0u); CALL(0x00136940u, 0x00359730u);
        }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
}

// FUN_003597A0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 1063A0, 11D2A0, 13D0A0, 14CD50, 14D7B0, 14E880, 153FE0, 154110, 154CD0, 154D40, 15E020, 3189D0, 322CE0, 3ADB20; 7 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_003597A0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 400u); sp0 = reg(c, sp);
    st64((sp0 + 144u), c.r[ra].d[0]);
    st128((sp0 + 128u) & ~15u, c.r[s8]);
    st128((sp0 + 112u) & ~15u, c.r[s7]);
    st128((sp0 + 96u) & ~15u, c.r[s6]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    li(c, a0, sp0 + 352u);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.budget -= 14;
    st128((sp0) & ~15u, c.r[s0]); CALL(0x00154D40u, 0x003597D8u);
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, v0, sp0 + 368u);
    li(c, v1, reg(c, v1) - 22960u);
    st32((sp0 + 372u), 0u);
    st32((sp0 + 376u), 0u);
    st32((reg(c, v0)), reg(c, v1));
    st32((sp0 + 380u), 0u);
    st16((sp0 + 384u), static_cast<std::uint16_t>(0u));
    st16((sp0 + 386u), static_cast<std::uint16_t>(0u));
    li(c, v0, ld32((reg(c, s4) + 80u)));
    li(c, a0, ld32((reg(c, v0) + 108u)));
    c.budget -= 13;
    li(c, a1, 0u + 2u); CALL(0x003ADB20u, 0x0035980Cu);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 352u); CALL(0x00153FE0u, 0x00359818u);
    c.budget -= 2;
    li(c, a0, 0u + 1424u); CALL(0x00100590u, 0x00359820u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            li(c, a2, 0u + 100u);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            li(c, a1, 0u + 4096u);
            c.r[a3].d[0] = c.r[a2].d[0] + 0ull;
            c.budget -= 6;
            c.r[t0].d[0] = c.r[a2].d[0] + 0ull; CALL(0x0015E020u, 0x00359840u);
        }
    }
    st32((reg(c, s4) + 84u), reg(c, s0));
    li(c, v1, 0u + 1u);
    li(c, v0, ld32((reg(c, s4) + 84u)));
    li(c, s5, sp0 + 372u);
    li(c, s6, sp0 + 376u);
    st8((reg(c, v0) + 228u), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, v0, ld32((reg(c, s5))));
    li(c, v1, ld32((reg(c, s6))));
    li(c, v0, ld32((reg(c, v0))));
    li(c, s3, reg(c, v1) + reg(c, v0));
    c.budget -= 12;
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x0013D0A0u, 0x00359870u);
    c.budget -= 2;
    li(c, a0, 0u + 768u); CALL(0x00100590u, 0x00359878u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 1u); CALL(0x0014E880u, 0x0035988Cu);
        }
    }
    st32((reg(c, s4) + 60u), reg(c, s0));
    li(c, a2, 0u + 1u);
    li(c, a0, ld32((reg(c, s4) + 60u)));
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    li(c, t9, ld32((reg(c, a0) + 12u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 8;
    c.r[a3].d[0] = c.r[a2].d[0] + 0ull; VCALL(0x003598ACu);
    li(c, v0, ld32((reg(c, s4) + 60u)));
    li(c, v1, 0u + 2u);
    li(c, a0, sp0 + 304u);
    li(c, v0, ld32((reg(c, v0))));
    li(c, v0, ld32((reg(c, v0) + 256u)));
    c.budget -= 7;
    st32((reg(c, v0) + 4u), reg(c, v1)); CALL(0x00154D40u, 0x003598C8u);
    li(c, v0, ld32((reg(c, s6))));
    c.r[a0].sd[0] = sx(0x004C0000u);
    li(c, s7, sp0 + 328u);
    li(c, v1, ld32((reg(c, s5))));
    li(c, s8, sp0 + 320u);
    li(c, a0, reg(c, a0) - 22960u);
    st32((reg(c, s8)), reg(c, a0));
    st32((reg(c, s7)), 0u);
    li(c, a0, sp0 + 304u);
    st32((sp0 + 332u), 0u);
    li(c, s6, sp0 + 324u);
    st16((sp0 + 336u), static_cast<std::uint16_t>(0u));
    st32((reg(c, s6)), 0u);
    st16((sp0 + 338u), static_cast<std::uint16_t>(0u));
    li(c, v1, ld32((reg(c, v1) + 4u)));
    c.budget -= 17;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x00153FE0u, 0x0035990Cu);
    c.r[s0].d[0] = ld16((sp0 + 336u));
    c.r[s3].d[0] = 0ull + 0ull;
    li(c, v0, reg(c, s0) << 4);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 16u); CALL(0x00100480u, 0x00359920u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[a2].sd[0] = sx(0x00150000u);
            li(c, s3, 0u + 1u);
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            li(c, a1, reg(c, a1) - 9920u);
            li(c, a2, reg(c, a2) - 10080u);
            li(c, a3, 0u + 16u);
            c.budget -= 9;
            c.r[t0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x001022A0u, 0x0035994Cu);
            c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 1;
        }
    }
    st32((reg(c, s4) + 64u), reg(c, s2));
    li(c, v0, reg(c, s0) << 6);
    c.r[s2].d[0] = 0ull + 0ull;
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 16u); CALL(0x00100480u, 0x00359964u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[a2].sd[0] = sx(0x00150000u);
            li(c, s2, 0u + 1u);
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            li(c, a1, reg(c, a1) - 10816u);
            li(c, a2, reg(c, a2) - 10912u);
            li(c, a3, 0u + 64u);
            c.budget -= 9;
            c.r[t0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x001022A0u, 0x00359A3Cu);
            c.budget -= 2;
            c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0035996Cu | kUnwind; return true; }
        }
    }
    c.r[s5].d[0] = c.r[s0].d[0] & 65535ull;
    st32((reg(c, s4) + 68u), reg(c, s1));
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
                li(c, v0, ld32((reg(c, s4) + 64u)));
                li(c, a1, 0u + 256u);
                c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
                c.r[a3].d[0] = 0ull + 0ull;
                li(c, t0, 0u + 1u);
                c.budget -= 7;
                li(c, a0, reg(c, v0) + reg(c, s2)); CALL(0x0014D7B0u, 0x003599A8u);
                li(c, a1, ld32((reg(c, s6))));
                c.r[a3].d[0] = c.r[s3].d[0] + 0ull;
                li(c, a0, ld32((reg(c, s4) + 68u)));
                c.r[t0].d[0] = 0ull + 0ull;
                li(c, v0, ld32((reg(c, s4) + 64u)));
                li(c, v1, ld32((reg(c, s7))));
                li(c, a1, reg(c, a1) + reg(c, s1));
                li(c, a1, ld32((reg(c, a1))));
                li(c, a0, reg(c, a0) + reg(c, s0));
                li(c, a2, reg(c, v0) + reg(c, s2));
                c.budget -= 12;
                li(c, a1, reg(c, v1) + reg(c, a1)); CALL(0x0014CD50u, 0x003599D8u);
                li(c, v1, ld32((reg(c, s4) + 60u)));
                c.r[a2].d[0] = c.r[s3].d[0] & 65535ull;
                li(c, v0, ld32((reg(c, s4) + 68u)));
                li(c, a0, ld32((reg(c, v1))));
                li(c, t9, ld32((reg(c, a0) + 276u)));
                li(c, t9, ld32((reg(c, t9) + 32u)));
                c.budget -= 8;
                li(c, a1, reg(c, v0) + reg(c, s0)); VCALL(0x003599F8u);
                li(c, s3, reg(c, s3) + 1u);
                li(c, s2, reg(c, s2) + 16u);
                c.r[v0].d[0] = c.r[s3].sd[0] < c.r[s5].sd[0] ? 1ull : 0ull;
                li(c, s1, reg(c, s1) + 4u);
                c.budget -= 6;
                again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 64u);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0035998Cu | kUnwind; return true; } }
            } while (again); }
            c.budget -= 2;
            li(c, a0, sp0 + 304u);
        } else {
            li(c, a0, sp0 + 304u);
            c.budget -= 1;
        }
    }
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 4;
    VCALL(0x00359A58u);
    c.budget -= 2;
    c.r[v0].sd[0] = sx(0x004C0000u);
    li(c, a0, sp0 + 304u);
    li(c, v0, reg(c, v0) - 22960u);
    c.budget -= 4;
    st32((reg(c, s8)), reg(c, v0)); CALL(0x00154110u, 0x00359B9Cu);
    li(c, a0, sp0 + 304u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x00154CD0u, 0x00359BA8u);
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00359A60u | kUnwind; return true; }
    c.budget -= 2;
    li(c, a0, sp0 + 240u); CALL(0x00322CE0u, 0x00359A68u);
    c.budget -= 2;
    li(c, a0, sp0 + 160u); CALL(0x00322CE0u, 0x00359A70u);
    c.budget -= 2;
    li(c, a0, sp0 + 160u); CALL(0x00322CE0u, 0x00359A78u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 240u);
    st32((sp0 + 160u), reg(c, v0));
    c.r[a1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 180u), reg(c, v0));
    li(c, a2, sp0 + 160u);
    c.budget -= 8;
    st32((sp0 + 200u), reg(c, v0)); CALL(0x001063A0u, 0x00359A98u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 224u), 0u);
    st32((sp0 + 236u), reg(c, v0));
    st32((sp0 + 228u), 0u);
    st32((sp0 + 232u), 0u);
    ld128((sp0 + 224u) & ~15u, c.r[v1]);
    ld128((sp0 + 240u) & ~15u, c.r[v0]);
    st128((sp0 + 288u) & ~15u, c.r[v1]);
    li(c, v1, ld32((reg(c, s4) + 60u)));
    li(c, a0, ld32((reg(c, v1) + 4u)));
    st128((reg(c, a0)) & ~15u, c.r[v0]);
    ld128((sp0 + 256u) & ~15u, c.r[v0]);
    st128((reg(c, a0) + 16u) & ~15u, c.r[v0]);
    ld128((sp0 + 272u) & ~15u, c.r[v0]);
    st128((reg(c, a0) + 32u) & ~15u, c.r[v0]);
    ld128((sp0 + 288u) & ~15u, c.r[v0]);
    c.budget -= 18;
    st128((reg(c, a0) + 48u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x00359AE0u);
    li(c, v0, ld32((reg(c, s4) + 60u)));
    li(c, a0, ld32((reg(c, v0))));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 6;
    li(c, a1, 0u + 128u); VCALL(0x00359AF8u);
    li(c, a1, ld32((reg(c, s4) + 84u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 928u);
        c.budget -= 1;
    }
    li(c, a0, ld32((reg(c, s4) + 60u)));
    li(c, t9, ld32((reg(c, a0) + 12u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 5;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x00359B1Cu);
    c.f[12] = ld32((reg(c, gp) - 29736u));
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
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x00359BC4u);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00359B58u | kUnwind; return true; }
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
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x00359BECu);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00359B58u | kUnwind; return true; }
        }
    }
    li(c, t9, ld32((reg(c, s4) + 76u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s4) + 72u); VCALL(0x00359B68u);
    li(c, a0, sp0 + 352u);
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 5;
    VCALL(0x00359B7Cu);
    c.budget -= 2;
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, v0, sp0 + 368u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, a0, sp0 + 352u);
    c.budget -= 5;
    st32((reg(c, v0)), reg(c, v1)); CALL(0x00154110u, 0x00359C14u);
    li(c, a0, sp0 + 352u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x00154CD0u, 0x00359C20u);
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00359B84u | kUnwind; return true; }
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 400u);  c.pc = to; return true; }
}

// FUN_0035A250: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 1363C0, 138900, 221900, 221920, 221930, 2219F0, 255B20, 258030, 25A0F0, 25A180, 25C270, 25C320; 5 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0035A250(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 144u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    li(c, a0, ld32((reg(c, a0) + 4u)));
    c.budget -= 11;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, a0) + 56u)));
        li(c, t9, ld32((reg(c, t9) + 44u)));
        c.budget -= 4;
        li(c, a1, 0u + 1u); VCALL(0x0035A28Cu);
    }
    li(c, a0, 0u + 188u);
    c.budget -= 3;
    st32((reg(c, s1) + 4u), 0u); CALL(0x00100590u, 0x0035A298u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00258030u, 0x0035A4F4u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 26576u);
            li(c, v0, reg(c, v0) - 26568u);
            st32((reg(c, s0) + 56u), reg(c, v1));
            c.r[v1].sd[0] = sx(0x004D0000u);
            st32((reg(c, s0) + 20u), reg(c, v0));
            li(c, v1, reg(c, v1) - 26556u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v0, reg(c, v0) - 26496u);
            st32((reg(c, s0) + 36u), reg(c, v1));
            c.budget -= 13;
            st32((reg(c, s0) + 72u), reg(c, v0));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0035A2A0u | kUnwind; return true; }
        }
    }
    li(c, v1, sp0 + 112u);
    st32((reg(c, s1) + 4u), reg(c, s0));
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == 0ull; li(c, v0, 0u + 16u);
        if (!t) {
            { bool again;
            do {
                st8((reg(c, v1)), static_cast<std::uint8_t>(0u));
                li(c, v0, reg(c, v0) - 1u);
                li(c, v1, reg(c, v1) + 1u);
                c.budget -= 7;
                again = c.r[v0].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0035A2B0u | kUnwind; return true; } }
            } while (again); }
        }
    }
    c.r[s2].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s0, ld32((reg(c, s1) + 44u)));
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 5;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002219F0u, 0x0035A2E0u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002219F0u, 0x0035A2ECu);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00221930u, 0x0035A2F8u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 140u); CALL(0x00221920u, 0x0035A304u);
    li(c, a0, sp0 + 140u);
    c.budget -= 3;
    li(c, a1, 0u + 18u); CALL(0x00221900u, 0x0035A310u);
    st32((sp0 + 112u), reg(c, v0));
    c.r[s2].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s0, ld32((reg(c, s1) + 44u)));
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002219F0u, 0x0035A328u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002219F0u, 0x0035A334u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00221930u, 0x0035A340u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 136u); CALL(0x00221920u, 0x0035A34Cu);
    li(c, a0, sp0 + 136u);
    c.budget -= 3;
    li(c, a1, 0u + 19u); CALL(0x00221900u, 0x0035A358u);
    st32((sp0 + 116u), reg(c, v0));
    c.r[s2].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s0, ld32((reg(c, s1) + 44u)));
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002219F0u, 0x0035A370u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002219F0u, 0x0035A37Cu);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00221930u, 0x0035A388u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 132u); CALL(0x00221920u, 0x0035A394u);
    li(c, a0, sp0 + 132u);
    c.budget -= 3;
    li(c, a1, 0u + 4u); CALL(0x00221900u, 0x0035A3A0u);
    st32((sp0 + 120u), reg(c, v0));
    li(c, a1, sp0 + 112u);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, a2, 0u + 2u);
    li(c, a3, 0u - 1u);
    li(c, t0, 0u + 1u);
    li(c, t1, 0u + 3u);
    c.budget -= 9;
    c.r[t2].d[0] = 0ull + 0ull; CALL(0x00255B20u, 0x0035A3C4u);
    c.r[v0].sd[0] = sx(0x447A0000u);
    st32((sp0 + 96u), 0u);
    st32((sp0 + 104u), reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 100u), 0u);
    st32((sp0 + 108u), reg(c, v0));
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 128u)));
    c.budget -= 11;
    li(c, a1, sp0 + 96u); VCALL(0x0035A3F0u);
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s1) + 4u))); CALL(0x0025A180u, 0x0035A3F8u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0025C320u, 0x0035A408u);
    }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s1) + 4u))); CALL(0x0025A180u, 0x0035A410u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0025C270u, 0x0035A420u);
    }
    li(c, v0, ld32((reg(c, s1) + 4u)));
    li(c, v1, 0u + 1u);
    st8((reg(c, v0) + 172u), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, v0, ld32((reg(c, s1) + 4u)));
    c.r[a1].d[0] = ld16((reg(c, s1) + 48u));
    c.budget -= 7;
    li(c, a0, reg(c, v0) + 164u); CALL(0x00138900u, 0x0035A43Cu);
    c.budget -= 2;
    CALL(0x001363C0u, 0x0035A444u);
    li(c, a1, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s1) + 4u))); CALL(0x0025A0F0u, 0x0035A45Cu);
    c.f[0] = ld32((reg(c, gp) - 28608u));
    c.r[v0].sd[0] = sx(0x40000000u);
    c.f[1] = reg(c, v0);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    c.f[21] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 140u)));
    c.budget -= 11;
    VCALL(0x0035A488u);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 132u)));
    c.budget -= 5;
    c.f[20] = ld32((reg(c, v0) + 4u)); VCALL(0x0035A49Cu);
    c.r[v1].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 84u);
    st32((sp0 + 92u), reg(c, v1));
    c.r[v1].sd[0] = sx(0x40000000u);
    st32((sp0 + 80u), 0u);
    c.f[0] = reg(c, v1);
    st32((reg(c, a0)), 0u);
    st32((sp0 + 88u), 0u);
    c.f[0] = fp::ee::div(c.fcr31, c.f[20], c.f[0]);
    ld128((reg(c, v0)) & ~15u, c.r[v0]);
    st128((sp0 + 80u) & ~15u, c.r[v0]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[21], c.f[0]);
    st32((reg(c, a0)), c.f[0]);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 128u)));
    c.budget -= 18;
    li(c, a1, sp0 + 80u); VCALL(0x0035A4E4u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
}

// FUN_0035A6B0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 1363C0, 143900, 153FE0, 154110, 154CD0, 154D40, 25CB70, 331E70, 3322B0; 5 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0035A6B0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 192u); sp0 = reg(c, sp);
    li(c, v1, 0u + 2u);
    st64((sp0 + 80u), c.r[ra].d[0]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    c.r[a0].d[0] = ld16((reg(c, a0) + 68u));
    c.budget -= 13;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 0u + 1u);
        c.budget -= 3;
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            li(c, a0, ld32((reg(c, s1) + 72u)));
            c.r[v1].d[0] = ld8((reg(c, a0) + 504u));
            c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
            c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
            c.budget -= 6;
            if (c.r[v1].d[0] == 0ull) {
                c.r[ra].d[0] = ld64((sp0 + 80u));
                c.budget -= 1;
                c.f[21] = ld32((sp0 + 4u));
                ld128((sp0 + 64u) & ~15u, c.r[s3]);
                c.f[20] = ld32((sp0));
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 8;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 192u);  c.pc = to; return true; }
            }
            li(c, t9, ld32((reg(c, a0) + 768u)));
            li(c, t9, ld32((reg(c, t9) + 376u)));
            c.budget -= 4;
            VCALL(0x0035A878u);
            c.r[v1].d[0] = ld16((reg(c, s1) + 68u));
            li(c, v1, reg(c, v1) + 1u);
            c.budget -= 4;
            st16((reg(c, s1) + 68u), static_cast<std::uint16_t>(reg(c, v1)));
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 80u));
        } else {
            c.budget -= 2;
            if (c.r[a0].d[0] != 0ull) {
                c.budget -= 2;
                c.budget -= 2;
                c.r[ra].d[0] = ld64((sp0 + 80u));
            } else {
                c.r[v0].sd[0] = sx(0x00480000u);
                c.r[v1].sd[0] = sx(0x00480000u);
                c.f[21] = ld32((reg(c, v0) - 28376u));
                ld128((reg(c, v1) - 28336u) & ~15u, c.r[v1]);
                c.r[s3].d[0] = ld16((reg(c, gp) - 28960u));
                li(c, a0, sp0 + 96u);
                li(c, s2, ld32((reg(c, s1) + 44u)));
                c.r[v0].sd[0] = sx(0x00480000u);
                c.f[20] = ld32((reg(c, v0) - 28372u));
                c.budget -= 11;
                st128((sp0 + 160u) & ~15u, c.r[v1]); CALL(0x00154D40u, 0x0035A72Cu);
                c.r[v0].sd[0] = sx(0x004C0000u);
                li(c, s0, sp0 + 112u);
                li(c, v0, reg(c, v0) - 22960u);
                st32((sp0 + 116u), 0u);
                st32((sp0 + 120u), 0u);
                st32((reg(c, s0)), reg(c, v0));
                st32((sp0 + 124u), 0u);
                st16((sp0 + 128u), static_cast<std::uint16_t>(0u));
                st16((sp0 + 130u), static_cast<std::uint16_t>(0u));
                li(c, a1, ld32((reg(c, s2))));
                c.budget -= 12;
                li(c, a0, sp0 + 96u); CALL(0x00153FE0u, 0x0035A75Cu);
                li(c, v1, ld32((sp0 + 116u)));
                c.r[v0].d[0] = c.r[s3].d[0] & 65535ull;
                li(c, a0, reg(c, v0) << 2);
                li(c, v0, ld32((sp0 + 120u)));
                li(c, v1, reg(c, v1) + reg(c, a0));
                li(c, v1, ld32((reg(c, v1))));
                c.budget -= 8;
                li(c, s2, reg(c, v0) + reg(c, v1));
                c.r[v0].sd[0] = sx(0x004C0000u);
                li(c, a0, sp0 + 96u);
                li(c, v0, reg(c, v0) - 22960u);
                c.budget -= 5;
                st32((reg(c, s0)), reg(c, v0)); CALL(0x00154110u, 0x0035A8E8u);
                li(c, a0, sp0 + 96u);
                c.budget -= 3;
                c.r[a1].d[0] = 0ull + 0ull; CALL(0x00154CD0u, 0x0035A8F4u);
                c.budget -= 2;
                if (c.budget < 0 && preempt(c)) { c.pc = 0x0035A77Cu | kUnwind; return true; }
                c.budget -= 2;
                li(c, a0, 0u + 976u); CALL(0x00100590u, 0x0035A784u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                    if (!t) {
                        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                        c.budget -= 3;
                        li(c, a1, 0u + 1u); CALL(0x003322B0u, 0x0035A798u);
                    }
                }
                c.budget -= 2;
                st32((reg(c, s1) + 72u), reg(c, s0)); CALL(0x001363C0u, 0x0035A7A0u);
                li(c, a0, ld32((reg(c, v0))));
                c.r[v1].sd[0] = sx(0x3F800000u);
                c.r[a1].d[0] = 0ull + 0ull;
                ld128((sp0 + 160u) & ~15u, c.r[v0]);
                st32((sp0 + 184u), c.f[21]);
                st32((sp0 + 156u), reg(c, v1));
                st32((sp0 + 188u), c.f[20]);
                st32((sp0 + 144u), 0u);
                st32((sp0 + 148u), 0u);
                st32((sp0 + 152u), 0u);
                c.budget -= 12;
                st128((sp0 + 144u) & ~15u, c.r[v0]); CALL(0x0025CB70u, 0x0035A7D0u);
                li(c, a0, ld32((reg(c, s1) + 72u)));
                c.r[t0].d[0] = c.r[v0].d[0] + 0ull;
                c.r[t1].d[0] = c.r[s2].d[0] + 0ull;
                li(c, a1, sp0 + 144u);
                li(c, a2, sp0 + 184u);
                li(c, a3, 0u + 1u);
                c.budget -= 8;
                c.r[t2].d[0] = 0ull + 0ull; CALL(0x00331E70u, 0x0035A7F0u);
                li(c, v0, ld32((reg(c, s1) + 72u)));
                li(c, a1, 0u + 6u);
                c.budget -= 4;
                li(c, a0, reg(c, v0) + 16u); CALL(0x00143900u, 0x0035A800u);
                li(c, a0, ld32((reg(c, s1) + 72u)));
                li(c, t9, ld32((reg(c, a0) + 768u)));
                li(c, t9, ld32((reg(c, t9) + 180u)));
                c.budget -= 5;
                li(c, a1, 0u + 61u); VCALL(0x0035A814u);
                c.budget -= 2;
                CALL(0x001363C0u, 0x0035A81Cu);
                li(c, a1, ld32((reg(c, v0) + 8u)));
                c.budget -= 3;
                if (c.r[a1].d[0] != 0ull) {
                    li(c, a1, reg(c, a1) + 672u);
                    c.budget -= 1;
                }
                li(c, a0, ld32((reg(c, s1) + 72u)));
                li(c, t9, ld32((reg(c, a0) + 768u)));
                li(c, t9, ld32((reg(c, t9) + 372u)));
                c.budget -= 5;
                VCALL(0x0035A840u);
                c.r[v1].d[0] = ld16((reg(c, s1) + 68u));
                li(c, v1, reg(c, v1) + 1u);
                c.budget -= 4;
                st16((reg(c, s1) + 68u), static_cast<std::uint16_t>(reg(c, v1)));
                c.budget -= 2;
                c.r[ra].d[0] = ld64((sp0 + 80u));
            }
        }
    } else {
        li(c, a0, ld32((reg(c, s1) + 72u)));
        li(c, t9, ld32((reg(c, a0) + 768u)));
        li(c, t9, ld32((reg(c, t9) + 364u)));
        c.budget -= 5;
        VCALL(0x0035A89Cu);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.r[ra].d[0] = ld64((sp0 + 80u));
            c.budget -= 1;
            c.f[21] = ld32((sp0 + 4u));
            ld128((sp0 + 64u) & ~15u, c.r[s3]);
            c.f[20] = ld32((sp0));
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 8;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 192u);  c.pc = to; return true; }
        }
        li(c, a0, ld32((reg(c, s1) + 72u)));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            li(c, t9, ld32((reg(c, a0) + 768u)));
            li(c, t9, ld32((reg(c, t9) + 156u)));
            c.budget -= 4;
            li(c, a1, 0u + 1u); VCALL(0x0035A8C0u);
        }
        st32((reg(c, s1) + 72u), 0u);
        li(c, v1, 0u + 3u);
        st32((reg(c, s1) + 52u), reg(c, v1));
        c.budget -= 3;
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 80u));
        c.f[21] = ld32((sp0 + 4u));
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        c.f[20] = ld32((sp0));
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 8;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 192u);  c.pc = to; return true; }
    }
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 8;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 192u);  c.pc = to; return true; }
}

// FUN_0035BFB0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 142370, 14C5C0; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0035BFB0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    c.budget -= 6;
    li(c, a0, ld32((reg(c, a0) + 4u))); CALL(0x00142370u, 0x0035BFC8u);
    c.r[v0].sd[0] = sx(0x40000000u);
    li(c, a2, ld32((reg(c, s0) + 4u)));
    c.f[10] = reg(c, v0);
    li(c, a3, ld32((reg(c, s0))));
    c.r[a0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 32u), 0u);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[10], c.f[0]);
    st32((sp0 + 36u), 0u);
    st32((sp0 + 40u), 0u);
    c.r[v0].sd[0] = sx(0x41200000u);
    st32((sp0 + 44u), reg(c, a0));
    li(c, a1, sp0 + 48u);
    ld128((reg(c, a3) + 32u) & ~15u, c.r[v1]);
    c.f[4] = fp::ee::div(c.fcr31, c.f[0], c.f[10]);
    c.budget -= 14;
    st128((sp0 + 32u) & ~15u, c.r[v1]);
    c.f[5] = ld32((reg(c, a3) + 164u));
    c.f[1] = ld32((sp0 + 40u));
    c.f[0] = reg(c, v0);
    c.f[7] = ld32((reg(c, a2) + 452u));
    c.f[6] = ld32((reg(c, a2) + 436u));
    c.f[8] = ld32((reg(c, a2) + 464u));
    c.f[5] = fp::ee::div(c.fcr31, c.f[5], c.f[10]);
    c.f[9] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    c.f[1] = ld32((reg(c, a3) + 168u));
    c.f[4] = ld32((reg(c, a2) + 456u));
    c.f[6] = fp::ee::add(c.fcr31, c.f[7], c.f[6]);
    c.f[5] = fp::ee::div(c.fcr31, c.f[1], c.f[10]);
    c.f[1] = ld32((reg(c, a2) + 460u));
    c.f[3] = ld32((sp0 + 32u));
    c.f[2] = ld32((sp0 + 36u));
    c.f[8] = fp::ee::sub(c.fcr31, c.f[9], c.f[8]);
    st32((sp0 + 60u), reg(c, a0));
    st32((sp0 + 56u), c.f[0]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[6], c.f[10]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[5], c.f[0]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[4]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[3], c.f[8]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
    st32((sp0 + 48u), c.f[1]);
    st32((sp0 + 52u), c.f[0]);
    li(c, v0, ld32((reg(c, s0) + 4u)));
    c.budget -= 31;
    li(c, a0, reg(c, v0) + 16u); CALL(0x0014C5C0u, 0x0035C07Cu);
    li(c, a0, ld32((reg(c, s0) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 768u)));
    li(c, t9, ld32((reg(c, t9) + 184u)));
    c.budget -= 5;
    VCALL(0x0035C090u);
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
}

// FUN_0035C9B0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 142370, 14C5C0, 223580, 3AEBF0; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0035C9B0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    li(c, a0, ld32((reg(c, a0) + 28u)));
    li(c, t9, ld32((reg(c, a0) + 768u)));
    li(c, t9, ld32((reg(c, t9) + 184u)));
    c.budget -= 9;
    VCALL(0x0035C9D4u);
    c.r[v0].d[0] = ld8((reg(c, s0) + 36u));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        li(c, v0, ld32((reg(c, s0) + 16u)));
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            li(c, a0, ld32((reg(c, s0) + 28u))); CALL(0x00142370u, 0x0035CA24u);
            c.r[v0].sd[0] = sx(0x40000000u);
            li(c, a2, ld32((reg(c, s0) + 28u)));
            c.f[10] = reg(c, v0);
            li(c, a3, ld32((reg(c, s0) + 12u)));
            c.r[a0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 32u), 0u);
            c.f[0] = fp::ee::mul(c.fcr31, c.f[10], c.f[0]);
            st32((sp0 + 36u), 0u);
            st32((sp0 + 40u), 0u);
            c.r[v0].sd[0] = sx(0x41200000u);
            st32((sp0 + 44u), reg(c, a0));
            li(c, a1, sp0 + 48u);
            ld128((reg(c, a3) + 32u) & ~15u, c.r[v1]);
            c.f[4] = fp::ee::div(c.fcr31, c.f[0], c.f[10]);
            st128((sp0 + 32u) & ~15u, c.r[v1]);
            c.f[5] = ld32((reg(c, a3) + 164u));
            c.f[1] = ld32((sp0 + 40u));
            c.f[0] = reg(c, v0);
            c.f[7] = ld32((reg(c, a2) + 452u));
            c.f[6] = ld32((reg(c, a2) + 436u));
            c.f[8] = ld32((reg(c, a2) + 464u));
            c.f[5] = fp::ee::div(c.fcr31, c.f[5], c.f[10]);
            c.f[9] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            c.f[1] = ld32((reg(c, a3) + 168u));
            c.f[4] = ld32((reg(c, a2) + 456u));
            c.f[6] = fp::ee::add(c.fcr31, c.f[7], c.f[6]);
            c.f[5] = fp::ee::div(c.fcr31, c.f[1], c.f[10]);
            c.f[1] = ld32((reg(c, a2) + 460u));
            c.f[3] = ld32((sp0 + 32u));
            c.f[2] = ld32((sp0 + 36u));
            c.f[8] = fp::ee::sub(c.fcr31, c.f[9], c.f[8]);
            st32((sp0 + 60u), reg(c, a0));
            st32((sp0 + 56u), c.f[0]);
            c.f[0] = fp::ee::div(c.fcr31, c.f[6], c.f[10]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[5], c.f[0]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[4]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
            c.f[1] = fp::ee::add(c.fcr31, c.f[3], c.f[8]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
            st32((sp0 + 48u), c.f[1]);
            st32((sp0 + 52u), c.f[0]);
            li(c, v0, ld32((reg(c, s0) + 28u)));
            c.budget -= 45;
            li(c, a0, reg(c, v0) + 16u); CALL(0x0014C5C0u, 0x0035CAD8u);
            c.budget -= 2;
            li(c, v0, ld32((reg(c, s0) + 28u)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0035C9F0u | kUnwind; return true; }
        } else {
            li(c, v0, ld32((reg(c, s0) + 28u)));
            c.budget -= 1;
        }
        li(c, t9, ld32((reg(c, v0) + 24u)));
        li(c, t9, ld32((reg(c, t9) + 36u)));
        c.budget -= 4;
        li(c, a0, reg(c, v0) + 16u); VCALL(0x0035CA00u);
    }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 20u))); CALL(0x003AEBF0u, 0x0035CA08u);
    c.r[v1].d[0] = ld8((reg(c, s0) + 128u));
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 16u));
        ld128((sp0) & ~15u, c.r[s0]);
        c.budget -= 3;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
    }
    li(c, v1, ld32((reg(c, s0) + 12u)));
    c.f[2] = ld32((reg(c, s0) + 64u));
    li(c, v0, ld32((reg(c, s0) + 24u)));
    c.f[4] = ld32((reg(c, v1) + 32u));
    c.f[1] = c.f[2] ^ fp::kSign;
    c.f[0] = ld32((reg(c, v0) + 164u));
    c.f[3] = ld32((reg(c, v1) + 164u));
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[4]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[4]);
    st32((reg(c, v0) + 32u), c.f[0]);
    li(c, v0, ld32((reg(c, s0) + 24u)));
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    st32((reg(c, v0) + 416u), c.f[2]);
    li(c, a0, ld32((reg(c, s0) + 24u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 19;
    VCALL(0x0035CB2Cu);
    li(c, v0, ld32((reg(c, s0) + 24u)));
    li(c, t9, ld32((reg(c, v0) + 392u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 384u); VCALL(0x0035CB40u);
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[12] = ld32((reg(c, v0) + 5904u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 48u); CALL(0x00223580u, 0x0035CB50u);
    c.f[1] = ld32((reg(c, s0) + 96u));
    c.f[0] = ld32((reg(c, s0) + 100u));
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 5;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.budget -= 2;
        st32((reg(c, s0) + 96u), 0u);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0035CA14u | kUnwind; return true; }
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 16u));
    } else {
        c.r[ra].d[0] = ld64((sp0 + 16u));
        c.budget -= 1;
    }
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
}

// FUN_0035CB80: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14C5C0, 35D440, 3AEA80, 3AEB50; 3 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0035CB80(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    li(c, a0, ld32((reg(c, a0) + 12u)));
    c.budget -= 10;
    c.r[s1].d[0] = c.r[a1].d[0] + 0ull; CALL(0x0014C5C0u, 0x0035CBA8u);
    li(c, a0, ld32((reg(c, s2) + 12u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x0035CBBCu);
    li(c, a1, ld32((reg(c, s2) + 12u)));
    c.budget -= 3;
    li(c, a0, sp0 + 144u); CALL(0x0035D440u, 0x0035CBC8u);
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s2) + 20u))); CALL(0x003AEA80u, 0x0035CBD0u);
    li(c, a0, ld32((reg(c, s2) + 20u)));
    c.budget -= 3;
    c.f[20] = ld32((reg(c, v0))); CALL(0x003AEA80u, 0x0035CBDCu);
    c.f[4] = ld32((reg(c, v0) + 4u));
    c.r[v1].sd[0] = sx(0x40A00000u);
    c.f[0] = ld32((sp0 + 144u));
    li(c, s0, sp0 + 148u);
    c.f[1] = ld32((sp0 + 152u));
    c.r[v0].sd[0] = sx(0x40000000u);
    c.f[3] = reg(c, v0);
    c.f[2] = fp::ee::div(c.fcr31, c.f[20], c.f[3]);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 140u), reg(c, v0));
    c.f[3] = fp::ee::div(c.fcr31, c.f[4], c.f[3]);
    c.f[2] = c.f[2] ^ fp::kSign;
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
    st32((sp0 + 128u), c.f[0]);
    c.f[0] = reg(c, v1);
    c.f[2] = ld32((reg(c, s0)));
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    c.f[3] = c.f[3] ^ fp::kSign;
    st32((sp0 + 136u), c.f[0]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[3]);
    st32((sp0 + 132u), c.f[0]);
    li(c, a0, ld32((reg(c, s2) + 20u)));
    c.budget -= 25;
    li(c, a1, sp0 + 128u); CALL(0x003AEB50u, 0x0035CC40u);
    li(c, v1, ld32((reg(c, s2) + 16u)));
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x41200000u);
        c.f[4] = reg(c, v0);
        c.f[5] = ld32((reg(c, s1) + 8u));
        c.r[v0].sd[0] = sx(0x41000000u);
        c.f[2] = reg(c, v0);
        c.f[3] = ld32((reg(c, s1) + 4u));
        c.r[v0].sd[0] = sx(0x40400000u);
        c.f[0] = reg(c, v0);
        c.f[1] = ld32((reg(c, s1)));
        c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 124u), reg(c, v0));
        c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        st32((sp0 + 120u), c.f[4]);
        st32((sp0 + 116u), c.f[2]);
        st32((sp0 + 112u), c.f[0]);
        li(c, a0, ld32((reg(c, s2) + 16u)));
        c.budget -= 20;
        li(c, a1, sp0 + 112u); CALL(0x0014C5C0u, 0x0035CC9Cu);
        li(c, a0, ld32((reg(c, s2) + 16u)));
        li(c, t9, ld32((reg(c, a0) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 36u)));
        c.budget -= 5;
        VCALL(0x0035CCB0u);
    }
    li(c, v1, ld32((reg(c, s2) + 16u)));
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.f[0] = ld32((reg(c, v1) + 168u));
        li(c, a2, ld32((reg(c, s2) + 28u)));
        c.f[2] = ld32((reg(c, v1) + 164u));
        c.r[v0].sd[0] = sx(0xC1000000u);
        c.f[1] = reg(c, v0);
        c.r[a0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 80u), 0u);
        li(c, a1, sp0 + 96u);
        st32((sp0 + 84u), 0u);
        c.r[v0].sd[0] = sx(0x41700000u);
        st32((sp0 + 88u), 0u);
        c.f[5] = c.f[0] ^ fp::kSign;
        st32((sp0 + 92u), reg(c, a0));
        ld128((reg(c, v1) + 32u) & ~15u, c.r[v1]);
        c.f[4] = ld32((reg(c, a2) + 456u));
        c.f[6] = ld32((reg(c, a2) + 464u));
        c.f[7] = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
        st128((sp0 + 80u) & ~15u, c.r[v1]);
        c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
        st32((sp0 + 108u), reg(c, a0));
        c.f[2] = ld32((sp0 + 84u));
        c.f[3] = ld32((sp0 + 80u));
        c.f[6] = fp::ee::sub(c.fcr31, c.f[7], c.f[6]);
        c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[4]);
        c.f[3] = fp::ee::add(c.fcr31, c.f[3], c.f[6]);
        c.f[1] = ld32((sp0 + 88u));
        c.f[0] = reg(c, v0);
        st32((sp0 + 96u), c.f[3]);
        st32((sp0 + 100u), c.f[2]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        st32((sp0 + 104u), c.f[0]);
        li(c, v0, ld32((reg(c, s2) + 28u)));
        c.budget -= 34;
        li(c, a0, reg(c, v0) + 16u); CALL(0x0014C5C0u, 0x0035CD44u);
        li(c, v0, ld32((reg(c, s2) + 28u)));
        li(c, t9, ld32((reg(c, v0) + 24u)));
        li(c, t9, ld32((reg(c, t9) + 36u)));
        c.budget -= 5;
        li(c, a0, reg(c, v0) + 16u); VCALL(0x0035CD58u);
    }
    li(c, a0, ld32((reg(c, s2) + 24u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.f[2] = ld32((reg(c, a0) + 168u));
        c.r[v1].sd[0] = sx(0x40000000u);
        c.f[1] = reg(c, v1);
        c.f[0] = ld32((reg(c, s0)));
        c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        st32((reg(c, a0) + 36u), c.f[0]);
        c.f[0] = ld32((reg(c, s0)));
        li(c, v1, ld32((reg(c, s2) + 24u)));
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        st32((reg(c, v1) + 420u), c.f[0]);
        c.budget -= 11;
    }
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 160u);  c.pc = to; return true; }
}

// FUN_0035D440: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_0035D440(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 32u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x40000000u);
    c.f[0] = ld32((reg(c, a1) + 164u));
    st32((reg(c, a0)), 0u);
    c.f[6] = reg(c, v1);
    st32((reg(c, a0) + 4u), 0u);
    c.f[4] = ld32((reg(c, a1) + 168u));
    st32((sp0), 0u);
    ld128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
    c.f[3] = 0u;
    st32((sp0 + 4u), 0u);
    st32((sp0 + 8u), 0u);
    c.f[5] = fp::ee::div(c.fcr31, c.f[0], c.f[6]);
    st32((reg(c, a0) + 8u), 0u);
    c.r[a1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 12u), reg(c, a1));
    st128((sp0) & ~15u, c.r[v1]);
    st32((sp0 + 28u), reg(c, a1));
    st32((reg(c, a0) + 12u), reg(c, a1));
    c.f[2] = ld32((sp0));
    c.f[0] = ld32((sp0 + 8u));
    c.f[4] = fp::ee::div(c.fcr31, c.f[4], c.f[6]);
    c.f[1] = ld32((sp0 + 4u));
    c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[5]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[3]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[4]);
    st32((sp0 + 16u), c.f[2]);
    st32((sp0 + 20u), c.f[1]);
    st32((sp0 + 24u), c.f[0]);
    ld128((sp0 + 16u) & ~15u, c.r[v1]);
    st128((reg(c, a0)) & ~15u, c.r[v1]);
    c.budget -= 33;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 32u);  c.pc = to; return true; }
}

// FUN_0035D870: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1020B0, 1022A0, 1363C0, 221900, 221920, 221930, 2219F0, 255B20, 258030, 25A0F0, 25A180, 25C320; 20 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0035D870(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 288u); sp0 = reg(c, sp);
    li(c, v0, 0u + 28u);
    st64((sp0 + 112u), c.r[ra].d[0]);
    li(c, v1, sp0 + 192u);
    st128((sp0 + 96u) & ~15u, c.r[s4]);
    st128((sp0 + 80u) & ~15u, c.r[s3]);
    st128((sp0 + 64u) & ~15u, c.r[s2]);
    st128((sp0 + 48u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0] + 0ull;
    st32((sp0 + 20u), c.f[21]);
    c.r[s0].d[0] = c.r[a2].d[0] + 0ull;
    c.budget -= 15;
    { const bool t = c.r[v1].d[0] == 0ull; st32((sp0 + 16u), c.f[20]);
        if (!t) {
            { bool again;
            do {
                st8((reg(c, v1)), static_cast<std::uint8_t>(0u));
                li(c, v0, reg(c, v0) - 1u);
                li(c, v1, reg(c, v1) + 1u);
                c.budget -= 7;
                again = c.r[v0].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0035D8ACu | kUnwind; return true; } }
            } while (again); }
        }
    }
    c.r[s4].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s3, ld32((reg(c, s1))));
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
    c.budget -= 5;
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x002219F0u, 0x0035D8DCu);
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x002219F0u, 0x0035D8E8u);
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x00221930u, 0x0035D8F4u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 284u); CALL(0x00221920u, 0x0035D900u);
    li(c, a0, sp0 + 284u);
    c.budget -= 3;
    li(c, a1, 0u + 32u); CALL(0x00221900u, 0x0035D90Cu);
    st32((sp0 + 192u), reg(c, v0));
    c.r[s4].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s3, ld32((reg(c, s1))));
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x002219F0u, 0x0035D924u);
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x002219F0u, 0x0035D930u);
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x00221930u, 0x0035D93Cu);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 280u); CALL(0x00221920u, 0x0035D948u);
    li(c, a0, sp0 + 280u);
    c.budget -= 3;
    li(c, a1, 0u + 33u); CALL(0x00221900u, 0x0035D954u);
    st32((sp0 + 196u), reg(c, v0));
    c.r[s4].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s3, ld32((reg(c, s1))));
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x002219F0u, 0x0035D96Cu);
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x002219F0u, 0x0035D978u);
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x00221930u, 0x0035D984u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 276u); CALL(0x00221920u, 0x0035D990u);
    li(c, a0, sp0 + 276u);
    c.budget -= 3;
    li(c, a1, 0u + 34u); CALL(0x00221900u, 0x0035D99Cu);
    st32((sp0 + 200u), reg(c, v0));
    c.r[s4].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s3, ld32((reg(c, s1))));
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x002219F0u, 0x0035D9B4u);
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x002219F0u, 0x0035D9C0u);
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x00221930u, 0x0035D9CCu);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 272u); CALL(0x00221920u, 0x0035D9D8u);
    li(c, a0, sp0 + 272u);
    c.budget -= 3;
    li(c, a1, 0u + 35u); CALL(0x00221900u, 0x0035D9E4u);
    st32((sp0 + 204u), reg(c, v0));
    c.r[s4].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s3, ld32((reg(c, s1))));
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x002219F0u, 0x0035D9FCu);
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x002219F0u, 0x0035DA08u);
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x00221930u, 0x0035DA14u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 268u); CALL(0x00221920u, 0x0035DA20u);
    li(c, a0, sp0 + 268u);
    c.budget -= 3;
    li(c, a1, 0u + 62u); CALL(0x00221900u, 0x0035DA2Cu);
    st32((sp0 + 208u), reg(c, v0));
    c.r[s4].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s3, ld32((reg(c, s1))));
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x002219F0u, 0x0035DA44u);
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x002219F0u, 0x0035DA50u);
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x00221930u, 0x0035DA5Cu);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 264u); CALL(0x00221920u, 0x0035DA68u);
    li(c, a0, sp0 + 264u);
    c.budget -= 3;
    li(c, a1, 0u + 4u); CALL(0x00221900u, 0x0035DA74u);
    st32((sp0 + 212u), reg(c, v0));
    c.budget -= 3;
    li(c, a0, 0u + 188u); CALL(0x00100590u, 0x0035DA80u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x00258030u, 0x0035DFC8u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 26576u);
            li(c, v0, reg(c, v0) - 26568u);
            st32((reg(c, s3) + 56u), reg(c, v1));
            c.r[v1].sd[0] = sx(0x004D0000u);
            st32((reg(c, s3) + 20u), reg(c, v0));
            li(c, v1, reg(c, v1) - 26556u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v0, reg(c, v0) - 26496u);
            st32((reg(c, s3) + 36u), reg(c, v1));
            c.budget -= 13;
            st32((reg(c, s3) + 72u), reg(c, v0));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0035DA88u | kUnwind; return true; }
        }
    }
    st32((reg(c, s2) + 4u), reg(c, s3));
    li(c, a1, sp0 + 192u);
    li(c, a0, ld32((reg(c, s2) + 4u)));
    li(c, a2, 0u + 2u);
    li(c, a3, 0u - 1u);
    li(c, t0, 0u + 1u);
    li(c, t1, 0u + 6u);
    c.budget -= 9;
    c.r[t2].d[0] = 0ull + 0ull; CALL(0x00255B20u, 0x0035DAACu);
    c.r[v1].sd[0] = sx(0x42F80000u);
    c.r[v0].sd[0] = sx(0x42840000u);
    st32((sp0 + 144u), reg(c, v1));
    st32((sp0 + 148u), reg(c, v0));
    c.r[v1].sd[0] = sx(0x447A0000u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 152u), reg(c, v1));
    st32((sp0 + 156u), reg(c, v0));
    li(c, a0, ld32((reg(c, s2) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 128u)));
    c.budget -= 13;
    li(c, a1, sp0 + 144u); VCALL(0x0035DAE0u);
    li(c, v0, ld32((reg(c, s2) + 4u)));
    li(c, v1, 0u + 1u);
    st8((reg(c, v0) + 172u), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, a0, ld32((reg(c, s2) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 148u)));
    c.budget -= 8;
    VCALL(0x0035DB00u);
    c.f[3] = ld32((reg(c, v0) + 4u));
    c.r[v1].sd[0] = sx(0x40C00000u);
    c.r[a0].sd[0] = sx(0x43E60000u);
    c.f[1] = reg(c, v1);
    c.r[v0].sd[0] = sx(0x40000000u);
    st32((sp0 + 224u), reg(c, a0));
    c.f[2] = reg(c, v0);
    c.r[v0].sd[0] = sx(0x00410000u);
    c.f[0] = ld32((reg(c, v0) - 11352u));
    c.facc = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]);
    st32((sp0 + 228u), c.f[0]);
    li(c, a0, ld32((reg(c, s2) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 136u)));
    c.budget -= 17;
    li(c, a1, sp0 + 224u); VCALL(0x0035DB44u);
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s2) + 4u))); CALL(0x0025A180u, 0x0035DB4Cu);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0025C320u, 0x0035DB5Cu);
    }
    li(c, v0, ld32((reg(c, s2) + 4u)));
    li(c, v1, ld32((reg(c, v0) + 140u)));
    c.r[v0].d[0] = ld16((reg(c, v1) + 488u));
    c.r[v0].d[0] = c.r[v0].d[0] & 65534ull;
    st16((reg(c, v1) + 488u), static_cast<std::uint16_t>(reg(c, v0)));
    li(c, v0, ld32((reg(c, s2) + 4u)));
    li(c, v1, ld32((reg(c, v0) + 140u)));
    c.r[v0].d[0] = ld16((reg(c, v1) + 1016u));
    c.r[v0].d[0] = c.r[v0].d[0] & 65534ull;
    st16((reg(c, v1) + 1016u), static_cast<std::uint16_t>(reg(c, v0)));
    li(c, v0, ld32((reg(c, s2) + 4u)));
    li(c, v1, ld32((reg(c, v0) + 140u)));
    c.r[v0].d[0] = ld16((reg(c, v1) + 1544u));
    c.r[v0].d[0] = c.r[v0].d[0] & 65534ull;
    st16((reg(c, v1) + 1544u), static_cast<std::uint16_t>(reg(c, v0)));
    li(c, v0, ld32((reg(c, s2) + 4u)));
    li(c, v1, ld32((reg(c, v0) + 140u)));
    c.r[v0].d[0] = ld16((reg(c, v1) + 2072u));
    c.r[v0].d[0] = c.r[v0].d[0] & 65534ull;
    st16((reg(c, v1) + 2072u), static_cast<std::uint16_t>(reg(c, v0)));
    li(c, v0, ld32((reg(c, s2) + 4u)));
    li(c, v1, ld32((reg(c, v0) + 140u)));
    c.r[v0].d[0] = ld16((reg(c, v1) + 2600u));
    c.r[v0].d[0] = c.r[v0].d[0] & 65534ull;
    st16((reg(c, v1) + 2600u), static_cast<std::uint16_t>(reg(c, v0)));
    li(c, v0, ld32((reg(c, s2) + 4u)));
    li(c, v1, ld32((reg(c, v0) + 140u)));
    c.r[v0].d[0] = ld16((reg(c, v1) + 3128u));
    c.r[v0].d[0] = c.r[v0].d[0] | 1ull;
    c.budget -= 31;
    st16((reg(c, v1) + 3128u), static_cast<std::uint16_t>(reg(c, v0))); CALL(0x001363C0u, 0x0035DBD8u);
    li(c, a1, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s2) + 4u))); CALL(0x0025A0F0u, 0x0035DBF0u);
    c.f[0] = ld32((reg(c, gp) - 28608u));
    c.r[v0].sd[0] = sx(0x40000000u);
    c.f[1] = reg(c, v0);
    li(c, a0, ld32((reg(c, s2) + 4u)));
    c.f[21] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 140u)));
    c.budget -= 11;
    VCALL(0x0035DC1Cu);
    li(c, a0, ld32((reg(c, s2) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 132u)));
    c.budget -= 5;
    c.f[20] = ld32((reg(c, v0) + 4u)); VCALL(0x0035DC30u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 132u);
    st32((sp0 + 140u), reg(c, v1));
    c.r[v1].sd[0] = sx(0x40000000u);
    st32((sp0 + 128u), 0u);
    c.f[0] = reg(c, v1);
    st32((reg(c, a0)), 0u);
    st32((sp0 + 136u), 0u);
    c.f[0] = fp::ee::div(c.fcr31, c.f[20], c.f[0]);
    ld128((reg(c, v0)) & ~15u, c.r[v0]);
    st128((sp0 + 128u) & ~15u, c.r[v0]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[21], c.f[0]);
    st32((reg(c, a0)), c.f[0]);
    li(c, a0, ld32((reg(c, s2) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 128u)));
    c.budget -= 18;
    li(c, a1, sp0 + 128u); VCALL(0x0035DC78u);
    c.budget -= 2;
    li(c, a0, 0u + 240u); CALL(0x00100590u, 0x0035DC80u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[a1].sd[0] = sx(0x00220000u);
            li(c, v1, reg(c, v1) - 5888u);
            c.r[a2].sd[0] = sx(0x00220000u);
            st32((reg(c, s3) + 208u), reg(c, v1));
            c.r[v0].sd[0] = sx(0x3F800000u);
            st8((reg(c, s3)), static_cast<std::uint8_t>(0u));
            li(c, a0, reg(c, s3) + 48u);
            st32((reg(c, s3) + 4u), reg(c, v0));
            li(c, a1, reg(c, a1) + 13648u);
            st32((reg(c, s3) + 16u), reg(c, v0));
            li(c, a2, reg(c, a2) + 13568u);
            st32((reg(c, s3) + 20u), 0u);
            li(c, a3, 0u + 80u);
            st32((reg(c, s3) + 28u), 0u);
            li(c, t0, 0u + 2u);
            c.budget -= 18;
            st32((reg(c, s3) + 32u), 0u); CALL(0x001020B0u, 0x0035E044u);
            c.f[0] = 0u;
            c.r[v1].sd[0] = sx(0x004D0000u);
            st32((reg(c, s3) + 24u), 0u);
            li(c, v1, reg(c, v1) - 5952u);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            li(c, v0, 0u + 1u);
            st32((reg(c, s3) + 12u), c.f[0]);
            st32((reg(c, s3) + 8u), c.f[0]);
            st32((reg(c, s3) + 208u), reg(c, v1));
            st32((reg(c, s3) + 224u), 0u);
            st32((reg(c, s3) + 228u), 0u);
            st32((reg(c, s3) + 232u), 0u);
            c.budget -= 14;
            st8((reg(c, s3) + 236u), static_cast<std::uint8_t>(reg(c, v0)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0035DC88u | kUnwind; return true; }
        }
    }
    st32((reg(c, s2) + 20u), reg(c, s3));
    c.r[v0].sd[0] = sx(0x00400000u);
    c.f[2] = ld32((reg(c, v0) + 29240u));
    c.r[v1].sd[0] = sx(0x00400000u);
    c.f[1] = ld32((reg(c, v1) + 29244u));
    li(c, t3, 0u + 1u);
    li(c, a2, sp0 + 248u);
    c.r[a1].d[0] = 0ull + 0ull;
    li(c, a3, reg(c, s2) + 4u);
    c.r[t0].d[0] = c.r[s1].d[0] + 0ull;
    c.r[t1].d[0] = c.r[s0].d[0] + 0ull;
    c.r[v0].sd[0] = sx(0x00400000u);
    c.f[0] = ld32((reg(c, v0) + 29248u));
    st32((sp0 + 248u), c.f[2]);
    st32((sp0 + 252u), c.f[1]);
    st32((sp0 + 256u), c.f[0]);
    st64((sp0), c.r[t3].d[0]);
    li(c, a0, ld32((reg(c, s2) + 20u)));
    li(c, t9, ld32((reg(c, a0) + 208u)));
    li(c, t9, ld32((reg(c, t9) + 56u)));
    c.budget -= 22;
    c.r[t2].d[0] = 0ull + 0ull; VCALL(0x0035DCE0u);
    li(c, v0, ld32((reg(c, s2) + 20u)));
    c.r[v1].sd[0] = sx(0x3F800000u);
    li(c, a0, 0u + 736u);
    c.budget -= 5;
    st32((reg(c, v0) + 16u), reg(c, v1)); CALL(0x00100480u, 0x0035DCF4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a1].sd[0] = sx(0x00360000u);
            c.r[a2].sd[0] = sx(0x00360000u);
            c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
            li(c, a1, reg(c, a1) + 784u);
            li(c, a2, reg(c, a2) - 7904u);
            li(c, a3, 0u + 240u);
            c.budget -= 8;
            li(c, t0, 0u + 3u); CALL(0x001022A0u, 0x0035DD1Cu);
            c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 1;
        }
    }
    st32((reg(c, s2) + 24u), reg(c, s3));
    c.r[s4].d[0] = 0ull + 0ull;
    c.r[s3].d[0] = 0ull + 0ull;
    c.budget -= 3;
    { bool again;
    do {
        li(c, v0, ld32((reg(c, s2) + 24u)));
        li(c, a1, reg(c, s4) + 1u);
        li(c, a2, reg(c, s2) + 4u);
        li(c, a0, reg(c, v0) + reg(c, s3));
        li(c, t9, ld32((reg(c, a0) + 208u)));
        li(c, t9, ld32((reg(c, t9) + 56u)));
        c.budget -= 8;
        c.r[a3].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0035DD4Cu);
        li(c, v1, ld32((reg(c, s2) + 24u)));
        c.r[v0].sd[0] = sx(0x461C0000u);
        c.r[a0].d[0] = c.r[v0].d[0] | 15360ull;
        li(c, s4, reg(c, s4) + 1u);
        c.r[v0].d[0] = c.r[s4].sd[0] < 3ll ? 1ull : 0ull;
        li(c, v1, reg(c, v1) + reg(c, s3));
        st32((reg(c, v1) + 16u), reg(c, a0));
        c.budget -= 9;
        again = c.r[v0].d[0] != 0ull; li(c, s3, reg(c, s3) + 240u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0035DD2Cu | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    li(c, a0, 0u + 240u); CALL(0x00100590u, 0x0035DD78u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[a1].sd[0] = sx(0x00220000u);
            li(c, v1, reg(c, v1) - 5888u);
            c.r[a2].sd[0] = sx(0x00220000u);
            st32((reg(c, s3) + 208u), reg(c, v1));
            c.r[v0].sd[0] = sx(0x3F800000u);
            st8((reg(c, s3)), static_cast<std::uint8_t>(0u));
            li(c, a0, reg(c, s3) + 48u);
            st32((reg(c, s3) + 4u), reg(c, v0));
            li(c, a1, reg(c, a1) + 13648u);
            st32((reg(c, s3) + 16u), reg(c, v0));
            li(c, a2, reg(c, a2) + 13568u);
            st32((reg(c, s3) + 20u), 0u);
            li(c, a3, 0u + 80u);
            st32((reg(c, s3) + 28u), 0u);
            li(c, t0, 0u + 2u);
            c.budget -= 18;
            st32((reg(c, s3) + 32u), 0u); CALL(0x001020B0u, 0x0035E0C4u);
            c.f[0] = 0u;
            c.r[v1].sd[0] = sx(0x004D0000u);
            st32((reg(c, s3) + 24u), 0u);
            li(c, v1, reg(c, v1) - 5952u);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            li(c, v0, 0u + 1u);
            st32((reg(c, s3) + 12u), c.f[0]);
            st32((reg(c, s3) + 8u), c.f[0]);
            st32((reg(c, s3) + 208u), reg(c, v1));
            st32((reg(c, s3) + 224u), 0u);
            st32((reg(c, s3) + 228u), 0u);
            st32((reg(c, s3) + 232u), 0u);
            c.budget -= 14;
            st8((reg(c, s3) + 236u), static_cast<std::uint8_t>(reg(c, v0)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0035DD80u | kUnwind; return true; }
        }
    }
    st32((reg(c, s2) + 28u), reg(c, s3));
    c.r[v0].sd[0] = sx(0x00400000u);
    c.f[2] = ld32((reg(c, v0) + 29256u));
    c.r[v1].sd[0] = sx(0x00400000u);
    c.f[1] = ld32((reg(c, v1) + 29260u));
    li(c, t3, 0u + 1u);
    c.r[t0].d[0] = c.r[s1].d[0] + 0ull;
    c.r[t1].d[0] = c.r[s0].d[0] + 0ull;
    li(c, a2, sp0 + 232u);
    li(c, a1, 0u + 4u);
    li(c, a3, reg(c, s2) + 4u);
    c.r[v0].sd[0] = sx(0x00400000u);
    c.f[0] = ld32((reg(c, v0) + 29264u));
    st32((sp0 + 232u), c.f[2]);
    st32((sp0 + 236u), c.f[1]);
    st32((sp0 + 240u), c.f[0]);
    st64((sp0), c.r[t3].d[0]);
    li(c, a0, ld32((reg(c, s2) + 28u)));
    li(c, t9, ld32((reg(c, a0) + 208u)));
    li(c, t9, ld32((reg(c, t9) + 56u)));
    c.budget -= 22;
    c.r[t2].d[0] = 0ull + 0ull; VCALL(0x0035DDD8u);
    li(c, v0, ld32((reg(c, s2) + 28u)));
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((reg(c, v0) + 16u), reg(c, v1));
    li(c, a0, ld32((reg(c, s2) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 132u)));
    c.budget -= 8;
    VCALL(0x0035DDF8u);
    c.f[1] = ld32((reg(c, v0)));
    li(c, v1, sp0 + 160u);
    c.r[v0].sd[0] = sx(0x43200000u);
    c.f[0] = reg(c, v0);
    c.f[21] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 8;
    { const bool t = c.r[v1].d[0] == 0ull; li(c, v0, 0u + 20u);
        if (!t) {
            { bool again;
            do {
                st8((reg(c, v1)), static_cast<std::uint8_t>(0u));
                li(c, v0, reg(c, v0) - 1u);
                li(c, v1, reg(c, v1) + 1u);
                c.budget -= 7;
                again = c.r[v0].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0035DE18u | kUnwind; return true; } }
            } while (again); }
        }
    }
    li(c, v1, ld32((reg(c, s2) + 24u)));
    c.f[20] = 0u;
    li(c, a0, ld32((reg(c, s2) + 20u)));
    c.r[a2].d[0] = 0ull + 0ull;
    li(c, v0, ld32((reg(c, s2) + 28u)));
    li(c, a1, sp0 + 160u);
    c.f[3] = ld32((reg(c, v1) + 12u));
    c.f[4] = ld32((reg(c, a0) + 12u));
    c.f[0] = ld32((reg(c, v0) + 12u));
    c.f[2] = ld32((reg(c, v1) + 252u));
    c.f[1] = ld32((reg(c, v1) + 492u));
    st32((sp0 + 164u), c.f[3]);
    st32((sp0 + 160u), c.f[4]);
    st32((sp0 + 176u), c.f[0]);
    st32((sp0 + 168u), c.f[2]);
    st32((sp0 + 172u), c.f[1]);
    c.budget -= 16;
    { bool again;
    do {
        c.f[0] = ld32((reg(c, a1)));
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[20]));
        c.budget -= 4;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.f[20] = c.f[0];
            c.budget -= 1;
        }
        li(c, a2, reg(c, a2) + 1u);
        c.r[v0].d[0] = c.r[a2].sd[0] < 5ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, a1, reg(c, a1) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0035DE74u | kUnwind; return true; } }
    } while (again); }
    li(c, v0, ld32((reg(c, s2) + 24u)));
    c.r[v1].sd[0] = sx(0x40000000u);
    c.f[12] = c.f[21];
    st32((reg(c, v0) + 4u), reg(c, v1));
    li(c, v0, ld32((reg(c, s2) + 24u)));
    st32((reg(c, v0) + 244u), reg(c, v1));
    li(c, v0, ld32((reg(c, s2) + 24u)));
    st32((reg(c, v0) + 484u), reg(c, v1));
    li(c, a0, ld32((reg(c, s2) + 20u)));
    li(c, t9, ld32((reg(c, a0) + 208u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 13;
    c.f[13] = c.f[20]; VCALL(0x0035DECCu);
    li(c, a0, ld32((reg(c, s2) + 24u)));
    c.f[12] = c.f[21];
    li(c, t9, ld32((reg(c, a0) + 208u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 6;
    c.f[13] = c.f[20]; VCALL(0x0035DEE4u);
    li(c, v0, ld32((reg(c, s2) + 24u)));
    c.f[12] = c.f[21];
    c.f[13] = c.f[20];
    li(c, t9, ld32((reg(c, v0) + 448u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 7;
    li(c, a0, reg(c, v0) + 240u); VCALL(0x0035DF00u);
    li(c, v0, ld32((reg(c, s2) + 24u)));
    c.f[12] = c.f[21];
    c.f[13] = c.f[20];
    li(c, t9, ld32((reg(c, v0) + 688u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 7;
    li(c, a0, reg(c, v0) + 480u); VCALL(0x0035DF1Cu);
    li(c, a0, ld32((reg(c, s2) + 28u)));
    c.f[12] = c.f[21];
    li(c, t9, ld32((reg(c, a0) + 208u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 6;
    c.f[13] = c.f[20]; VCALL(0x0035DF34u);
    li(c, a0, ld32((reg(c, s2) + 20u)));
    c.r[v0].sd[0] = sx(0x00520000u);
    li(c, t9, ld32((reg(c, a0) + 208u)));
    li(c, t9, ld32((reg(c, t9) + 40u)));
    c.budget -= 6;
    li(c, a1, ld32((reg(c, v0) + 31640u))); VCALL(0x0035DF4Cu);
    li(c, a0, ld32((reg(c, s2) + 24u)));
    c.r[v0].sd[0] = sx(0x00520000u);
    li(c, t9, ld32((reg(c, a0) + 208u)));
    li(c, t9, ld32((reg(c, t9) + 40u)));
    c.budget -= 6;
    li(c, a1, ld32((reg(c, v0) + 31644u))); VCALL(0x0035DF64u);
    li(c, v1, ld32((reg(c, s2) + 24u)));
    c.r[v0].sd[0] = sx(0x00520000u);
    li(c, a1, ld32((reg(c, v0) + 31648u)));
    li(c, t9, ld32((reg(c, v1) + 448u)));
    li(c, t9, ld32((reg(c, t9) + 40u)));
    c.budget -= 7;
    li(c, a0, reg(c, v1) + 240u); VCALL(0x0035DF80u);
    li(c, v1, ld32((reg(c, s2) + 24u)));
    c.r[v0].sd[0] = sx(0x00520000u);
    li(c, a1, ld32((reg(c, v0) + 31652u)));
    li(c, t9, ld32((reg(c, v1) + 688u)));
    li(c, t9, ld32((reg(c, t9) + 40u)));
    c.budget -= 7;
    li(c, a0, reg(c, v1) + 480u); VCALL(0x0035DF9Cu);
    li(c, a0, ld32((reg(c, s2) + 28u)));
    c.r[v0].sd[0] = sx(0x00520000u);
    li(c, v0, ld32((reg(c, v0) + 31656u)));
    li(c, t9, ld32((reg(c, a0) + 208u)));
    li(c, t9, ld32((reg(c, t9) + 40u)));
    c.budget -= 7;
    c.r[a1].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull; VCALL(0x0035DFB8u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 112u));
    c.f[21] = ld32((sp0 + 20u));
    ld128((sp0 + 96u) & ~15u, c.r[s4]);
    c.f[20] = ld32((sp0 + 16u));
    ld128((sp0 + 80u) & ~15u, c.r[s3]);
    ld128((sp0 + 64u) & ~15u, c.r[s2]);
    ld128((sp0 + 48u) & ~15u, c.r[s1]);
    ld128((sp0 + 32u) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 288u);  c.pc = to; return true; }
}

// FUN_0035E9B0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 1363C0, 138900, 221900, 221920, 221930, 2219F0, 255B20, 258030, 25A0F0, 25A180, 25C320; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0035E9B0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 144u); sp0 = reg(c, sp);
    li(c, v0, 0u + 16u);
    st64((sp0 + 64u), c.r[ra].d[0]);
    li(c, v1, sp0 + 112u);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 4u), c.f[21]);
    c.budget -= 11;
    { const bool t = c.r[v1].d[0] == 0ull; st32((sp0), c.f[20]);
        if (!t) {
            { bool again;
            do {
                st8((reg(c, v1)), static_cast<std::uint8_t>(0u));
                li(c, v0, reg(c, v0) - 1u);
                li(c, v1, reg(c, v1) + 1u);
                c.budget -= 7;
                again = c.r[v0].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0035E9DCu | kUnwind; return true; } }
            } while (again); }
        }
    }
    c.r[s2].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s0, ld32((reg(c, s1) + 28u)));
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 5;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002219F0u, 0x0035EA0Cu);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002219F0u, 0x0035EA18u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00221930u, 0x0035EA24u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 140u); CALL(0x00221920u, 0x0035EA30u);
    li(c, a0, sp0 + 140u);
    c.budget -= 3;
    li(c, a1, 0u + 5u); CALL(0x00221900u, 0x0035EA3Cu);
    st32((sp0 + 112u), reg(c, v0));
    c.r[s2].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s0, ld32((reg(c, s1) + 28u)));
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002219F0u, 0x0035EA54u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002219F0u, 0x0035EA60u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00221930u, 0x0035EA6Cu);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 136u); CALL(0x00221920u, 0x0035EA78u);
    li(c, a0, sp0 + 136u);
    c.budget -= 3;
    li(c, a1, 0u + 6u); CALL(0x00221900u, 0x0035EA84u);
    st32((sp0 + 116u), reg(c, v0));
    c.r[s2].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s0, ld32((reg(c, s1) + 28u)));
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002219F0u, 0x0035EA9Cu);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002219F0u, 0x0035EAA8u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00221930u, 0x0035EAB4u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 132u); CALL(0x00221920u, 0x0035EAC0u);
    li(c, a0, sp0 + 132u);
    c.budget -= 3;
    li(c, a1, 0u + 4u); CALL(0x00221900u, 0x0035EACCu);
    st32((sp0 + 120u), reg(c, v0));
    c.budget -= 3;
    li(c, a0, 0u + 188u); CALL(0x00100590u, 0x0035EAD8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00258030u, 0x0035EC20u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 26576u);
            li(c, v0, reg(c, v0) - 26568u);
            st32((reg(c, s0) + 56u), reg(c, v1));
            c.r[v1].sd[0] = sx(0x004D0000u);
            st32((reg(c, s0) + 20u), reg(c, v0));
            li(c, v1, reg(c, v1) - 26556u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v0, reg(c, v0) - 26496u);
            st32((reg(c, s0) + 36u), reg(c, v1));
            c.budget -= 13;
            st32((reg(c, s0) + 72u), reg(c, v0));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0035EAE0u | kUnwind; return true; }
        }
    }
    st32((reg(c, s1) + 4u), reg(c, s0));
    li(c, a1, sp0 + 112u);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, a2, 0u + 2u);
    li(c, a3, 0u - 1u);
    li(c, t0, 0u + 1u);
    li(c, t1, 0u + 3u);
    c.budget -= 9;
    c.r[t2].d[0] = 0ull + 0ull; CALL(0x00255B20u, 0x0035EB04u);
    c.r[v0].sd[0] = sx(0x447A0000u);
    st32((sp0 + 96u), 0u);
    st32((sp0 + 104u), reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 100u), 0u);
    st32((sp0 + 108u), reg(c, v0));
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 128u)));
    c.budget -= 11;
    li(c, a1, sp0 + 96u); VCALL(0x0035EB30u);
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s1) + 4u))); CALL(0x0025A180u, 0x0035EB38u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0025C320u, 0x0035EB48u);
    }
    li(c, v0, ld32((reg(c, s1) + 4u)));
    li(c, v1, 0u + 1u);
    st8((reg(c, v0) + 172u), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, v0, ld32((reg(c, s1) + 12u)));
    li(c, v1, ld32((reg(c, s1) + 4u)));
    c.r[a1].d[0] = ld16((reg(c, v0) + 64u));
    c.budget -= 8;
    li(c, a0, reg(c, v1) + 164u); CALL(0x00138900u, 0x0035EB68u);
    c.budget -= 2;
    CALL(0x001363C0u, 0x0035EB70u);
    li(c, a1, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s1) + 4u))); CALL(0x0025A0F0u, 0x0035EB88u);
    c.f[0] = ld32((reg(c, gp) - 28608u));
    c.r[v0].sd[0] = sx(0x40000000u);
    c.f[1] = reg(c, v0);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    c.f[21] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 140u)));
    c.budget -= 11;
    VCALL(0x0035EBB4u);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 132u)));
    c.budget -= 5;
    c.f[20] = ld32((reg(c, v0) + 4u)); VCALL(0x0035EBC8u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 84u);
    st32((sp0 + 92u), reg(c, v1));
    c.r[v1].sd[0] = sx(0x40000000u);
    st32((sp0 + 80u), 0u);
    c.f[0] = reg(c, v1);
    st32((reg(c, a0)), 0u);
    st32((sp0 + 88u), 0u);
    c.f[0] = fp::ee::div(c.fcr31, c.f[20], c.f[0]);
    ld128((reg(c, v0)) & ~15u, c.r[v0]);
    st128((sp0 + 80u) & ~15u, c.r[v0]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[21], c.f[0]);
    st32((reg(c, a0)), c.f[0]);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 128u)));
    c.budget -= 18;
    li(c, a1, sp0 + 80u); VCALL(0x0035EC10u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
}

// FUN_0035EF20: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 1363C0, 221900, 221920, 221930, 2219F0, 255B20, 258030, 25A0F0, 25A180, 25C320; 13 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0035EF20(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 272u); sp0 = reg(c, sp);
    li(c, v0, 0u + 16u);
    st64((sp0 + 112u), c.r[ra].d[0]);
    li(c, v1, sp0 + 224u);
    st128((sp0 + 96u) & ~15u, c.r[s4]);
    st128((sp0 + 80u) & ~15u, c.r[s3]);
    st128((sp0 + 64u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a2].d[0] + 0ull;
    st32((sp0 + 20u), c.f[21]);
    c.budget -= 15;
    { const bool t = c.r[v1].d[0] == 0ull; st32((sp0 + 16u), c.f[20]);
        if (!t) {
            { bool again;
            do {
                st8((reg(c, v1)), static_cast<std::uint8_t>(0u));
                li(c, v0, reg(c, v0) - 1u);
                li(c, v1, reg(c, v1) + 1u);
                c.budget -= 7;
                again = c.r[v0].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0035EF5Cu | kUnwind; return true; } }
            } while (again); }
        }
    }
    c.r[s4].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s0, ld32((reg(c, s2))));
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
    c.budget -= 5;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002219F0u, 0x0035EF8Cu);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x002219F0u, 0x0035EF98u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x00221930u, 0x0035EFA4u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 268u); CALL(0x00221920u, 0x0035EFB0u);
    li(c, a0, sp0 + 268u);
    c.budget -= 3;
    li(c, a1, 0u + 7u); CALL(0x00221900u, 0x0035EFBCu);
    st32((sp0 + 224u), reg(c, v0));
    c.r[s4].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s0, ld32((reg(c, s2))));
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002219F0u, 0x0035EFD4u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x002219F0u, 0x0035EFE0u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x00221930u, 0x0035EFECu);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 264u); CALL(0x00221920u, 0x0035EFF8u);
    li(c, a0, sp0 + 264u);
    c.budget -= 3;
    li(c, a1, 0u + 8u); CALL(0x00221900u, 0x0035F004u);
    st32((sp0 + 228u), reg(c, v0));
    c.r[s4].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s0, ld32((reg(c, s2))));
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002219F0u, 0x0035F01Cu);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x002219F0u, 0x0035F028u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x00221930u, 0x0035F034u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 260u); CALL(0x00221920u, 0x0035F040u);
    li(c, a0, sp0 + 260u);
    c.budget -= 3;
    li(c, a1, 0u + 4u); CALL(0x00221900u, 0x0035F04Cu);
    st32((sp0 + 232u), reg(c, v0));
    c.budget -= 3;
    li(c, a0, 0u + 188u); CALL(0x00100590u, 0x0035F058u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00258030u, 0x0035F400u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 26576u);
            li(c, v0, reg(c, v0) - 26568u);
            st32((reg(c, s0) + 56u), reg(c, v1));
            c.r[v1].sd[0] = sx(0x004D0000u);
            st32((reg(c, s0) + 20u), reg(c, v0));
            li(c, v1, reg(c, v1) - 26556u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v0, reg(c, v0) - 26496u);
            st32((reg(c, s0) + 36u), reg(c, v1));
            c.budget -= 13;
            st32((reg(c, s0) + 72u), reg(c, v0));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0035F060u | kUnwind; return true; }
        }
    }
    st32((reg(c, s3) + 4u), reg(c, s0));
    li(c, a1, sp0 + 224u);
    li(c, a0, ld32((reg(c, s3) + 4u)));
    li(c, a2, 0u + 2u);
    li(c, a3, 0u - 1u);
    li(c, t0, 0u + 1u);
    li(c, t1, 0u + 3u);
    c.budget -= 9;
    c.r[t2].d[0] = 0ull + 0ull; CALL(0x00255B20u, 0x0035F084u);
    c.r[v1].sd[0] = sx(0x42F80000u);
    c.r[v0].sd[0] = sx(0x42C00000u);
    st32((sp0 + 144u), reg(c, v1));
    st32((sp0 + 148u), reg(c, v0));
    c.r[v1].sd[0] = sx(0x447A0000u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 152u), reg(c, v1));
    st32((sp0 + 156u), reg(c, v0));
    li(c, a0, ld32((reg(c, s3) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 128u)));
    c.budget -= 13;
    li(c, a1, sp0 + 144u); VCALL(0x0035F0B8u);
    li(c, v0, ld32((reg(c, s3) + 4u)));
    li(c, v1, 0u + 1u);
    st8((reg(c, v0) + 172u), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, a0, ld32((reg(c, s3) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 148u)));
    c.budget -= 8;
    VCALL(0x0035F0D8u);
    c.f[3] = ld32((reg(c, v0) + 4u));
    c.r[v1].sd[0] = sx(0x40400000u);
    c.r[a0].sd[0] = sx(0x43A00000u);
    c.f[1] = reg(c, v1);
    c.r[v0].sd[0] = sx(0x40000000u);
    st32((sp0 + 248u), reg(c, a0));
    c.f[2] = reg(c, v0);
    c.r[v0].sd[0] = sx(0x00410000u);
    c.f[0] = ld32((reg(c, v0) - 11352u));
    c.facc = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]);
    st32((sp0 + 252u), c.f[0]);
    li(c, a0, ld32((reg(c, s3) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 136u)));
    c.budget -= 17;
    li(c, a1, sp0 + 248u); VCALL(0x0035F11Cu);
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s3) + 4u))); CALL(0x0025A180u, 0x0035F124u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0025C320u, 0x0035F134u);
    }
    li(c, v0, ld32((reg(c, s3) + 4u)));
    li(c, v1, ld32((reg(c, v0) + 140u)));
    c.r[v0].d[0] = ld16((reg(c, v1) + 488u));
    c.r[v0].d[0] = c.r[v0].d[0] & 65534ull;
    st16((reg(c, v1) + 488u), static_cast<std::uint16_t>(reg(c, v0)));
    li(c, v0, ld32((reg(c, s3) + 4u)));
    li(c, v1, ld32((reg(c, v0) + 140u)));
    c.r[v0].d[0] = ld16((reg(c, v1) + 1016u));
    c.r[v0].d[0] = c.r[v0].d[0] & 65534ull;
    st16((reg(c, v1) + 1016u), static_cast<std::uint16_t>(reg(c, v0)));
    li(c, v0, ld32((reg(c, s3) + 4u)));
    li(c, v1, ld32((reg(c, v0) + 140u)));
    c.r[v0].d[0] = ld16((reg(c, v1) + 1544u));
    c.r[v0].d[0] = c.r[v0].d[0] | 1ull;
    c.budget -= 16;
    st16((reg(c, v1) + 1544u), static_cast<std::uint16_t>(reg(c, v0))); CALL(0x001363C0u, 0x0035F174u);
    li(c, a1, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s3) + 4u))); CALL(0x0025A0F0u, 0x0035F18Cu);
    c.f[0] = ld32((reg(c, gp) - 28608u));
    c.r[v0].sd[0] = sx(0x40000000u);
    c.f[1] = reg(c, v0);
    li(c, a0, ld32((reg(c, s3) + 4u)));
    c.f[21] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 140u)));
    c.budget -= 11;
    VCALL(0x0035F1B8u);
    li(c, a0, ld32((reg(c, s3) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 132u)));
    c.budget -= 5;
    c.f[20] = ld32((reg(c, v0) + 4u)); VCALL(0x0035F1CCu);
    c.r[v1].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 132u);
    st32((sp0 + 140u), reg(c, v1));
    c.r[v1].sd[0] = sx(0x40000000u);
    st32((sp0 + 128u), 0u);
    c.f[0] = reg(c, v1);
    st32((reg(c, a0)), 0u);
    st32((sp0 + 136u), 0u);
    c.f[0] = fp::ee::div(c.fcr31, c.f[20], c.f[0]);
    ld128((reg(c, v0)) & ~15u, c.r[v0]);
    st128((sp0 + 128u) & ~15u, c.r[v0]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[21], c.f[0]);
    st32((reg(c, a0)), c.f[0]);
    li(c, a0, ld32((reg(c, s3) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 128u)));
    c.budget -= 18;
    li(c, a1, sp0 + 128u); VCALL(0x0035F214u);
    c.budget -= 2;
    li(c, a0, 0u + 496u); CALL(0x00100480u, 0x0035F21Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a1].sd[0] = sx(0x00360000u);
            c.r[a2].sd[0] = sx(0x00360000u);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            li(c, a1, reg(c, a1) + 4368u);
            li(c, a2, reg(c, a2) - 2976u);
            li(c, a3, 0u + 240u);
            c.budget -= 8;
            li(c, t0, 0u + 2u); CALL(0x001022A0u, 0x0035F244u);
            c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 1;
        }
    }
    st32((reg(c, s3) + 20u), reg(c, s0));
    c.r[v0].sd[0] = sx(0x00400000u);
    c.f[0] = ld32((reg(c, v0) + 29188u));
    c.r[v1].sd[0] = sx(0x00400000u);
    c.f[3] = ld32((reg(c, v1) + 29184u));
    li(c, t3, 0u + 1u);
    li(c, a2, sp0 + 192u);
    c.r[a1].d[0] = 0ull + 0ull;
    li(c, a3, reg(c, s3) + 4u);
    c.r[t0].d[0] = c.r[s2].d[0] + 0ull;
    c.r[t1].d[0] = c.r[s1].d[0] + 0ull;
    c.r[v0].sd[0] = sx(0x00400000u);
    c.f[2] = ld32((reg(c, v0) + 29196u));
    c.r[v1].sd[0] = sx(0x00400000u);
    c.f[5] = ld32((reg(c, v1) + 29192u));
    st32((sp0 + 196u), c.f[0]);
    st32((sp0 + 192u), c.f[3]);
    c.r[v0].sd[0] = sx(0x00400000u);
    c.f[1] = ld32((reg(c, v0) + 29216u));
    c.r[v1].sd[0] = sx(0x00400000u);
    c.f[4] = ld32((reg(c, v1) + 29200u));
    st32((sp0 + 204u), c.f[2]);
    st32((sp0 + 200u), c.f[5]);
    c.r[v0].sd[0] = sx(0x00400000u);
    c.f[0] = ld32((reg(c, v0) + 29224u));
    c.r[v1].sd[0] = sx(0x00400000u);
    c.f[3] = ld32((reg(c, v1) + 29220u));
    st32((sp0 + 160u), c.f[1]);
    st32((sp0 + 208u), c.f[4]);
    c.r[v0].sd[0] = sx(0x00400000u);
    c.f[2] = ld32((reg(c, v0) + 29228u));
    st32((sp0 + 168u), c.f[0]);
    st32((sp0 + 164u), c.f[3]);
    c.r[v0].sd[0] = sx(0x00400000u);
    c.f[1] = ld32((reg(c, v0) + 29232u));
    st32((sp0 + 172u), c.f[2]);
    c.r[v0].sd[0] = sx(0x00400000u);
    c.f[0] = ld32((reg(c, v0) + 29236u));
    st32((sp0 + 176u), c.f[1]);
    st32((sp0 + 180u), c.f[0]);
    st64((sp0), c.r[t3].d[0]);
    li(c, a0, ld32((reg(c, s3) + 20u)));
    li(c, t9, ld32((reg(c, a0) + 208u)));
    li(c, t9, ld32((reg(c, t9) + 56u)));
    c.budget -= 46;
    c.r[t2].d[0] = 0ull + 0ull; VCALL(0x0035F300u);
    li(c, a1, 0u + 1u);
    c.r[t0].d[0] = c.r[s2].d[0] + 0ull;
    st64((sp0), c.r[a1].d[0]);
    c.r[t1].d[0] = c.r[s1].d[0] + 0ull;
    li(c, v0, ld32((reg(c, s3) + 20u)));
    li(c, a2, sp0 + 160u);
    li(c, a3, reg(c, s3) + 4u);
    c.r[t2].d[0] = 0ull + 0ull;
    c.r[t3].d[0] = c.r[a1].d[0] + 0ull;
    li(c, t9, ld32((reg(c, v0) + 448u)));
    li(c, t9, ld32((reg(c, t9) + 56u)));
    c.budget -= 13;
    li(c, a0, reg(c, v0) + 240u); VCALL(0x0035F334u);
    li(c, a0, ld32((reg(c, s3) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 132u)));
    c.budget -= 5;
    VCALL(0x0035F348u);
    c.f[1] = ld32((reg(c, v0)));
    li(c, a0, ld32((reg(c, s3) + 20u)));
    li(c, v0, ld32((reg(c, s3) + 4u)));
    c.f[0] = ld32((reg(c, a0) + 252u));
    c.f[20] = ld32((reg(c, a0) + 12u));
    li(c, v0, ld32((reg(c, v0) + 140u)));
    fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[0]));
    c.f[2] = ld32((reg(c, v0) + 456u));
    c.budget -= 10;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; c.f[21] = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
        if (!t) {
            c.budget -= 2;
            li(c, t9, ld32((reg(c, a0) + 208u)));
        } else {
            c.f[20] = c.f[0];
            li(c, t9, ld32((reg(c, a0) + 208u)));
            c.budget -= 2;
        }
    }
    c.f[12] = c.f[21];
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 4;
    c.f[13] = c.f[20]; VCALL(0x0035F390u);
    li(c, v0, ld32((reg(c, s3) + 20u)));
    c.f[12] = c.f[21];
    c.f[13] = c.f[20];
    li(c, t9, ld32((reg(c, v0) + 448u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 7;
    li(c, a0, reg(c, v0) + 240u); VCALL(0x0035F3ACu);
    li(c, a0, ld32((reg(c, s3) + 20u)));
    c.r[v0].sd[0] = sx(0x00520000u);
    li(c, t9, ld32((reg(c, a0) + 208u)));
    li(c, t9, ld32((reg(c, t9) + 40u)));
    c.budget -= 6;
    li(c, a1, ld32((reg(c, v0) + 31632u))); VCALL(0x0035F3C4u);
    li(c, v1, ld32((reg(c, s3) + 20u)));
    c.r[v0].sd[0] = sx(0x00520000u);
    li(c, a1, ld32((reg(c, v0) + 31636u)));
    li(c, t9, ld32((reg(c, v1) + 448u)));
    li(c, t9, ld32((reg(c, t9) + 40u)));
    c.budget -= 7;
    li(c, a0, reg(c, v1) + 240u); VCALL(0x0035F3E0u);
    li(c, v1, ld32((reg(c, s3) + 20u)));
    c.r[a0].sd[0] = sx(0x3F800000u);
    st32((reg(c, v1) + 16u), reg(c, a0));
    li(c, v1, ld32((reg(c, s3) + 20u)));
    c.budget -= 6;
    st32((reg(c, v1) + 256u), reg(c, a0));
    c.r[ra].d[0] = ld64((sp0 + 112u));
    c.f[21] = ld32((sp0 + 20u));
    ld128((sp0 + 96u) & ~15u, c.r[s4]);
    c.f[20] = ld32((sp0 + 16u));
    ld128((sp0 + 80u) & ~15u, c.r[s3]);
    ld128((sp0 + 64u) & ~15u, c.r[s2]);
    ld128((sp0 + 48u) & ~15u, c.r[s1]);
    ld128((sp0 + 32u) & ~15u, c.r[s0]);
    c.budget -= 10;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 272u);  c.pc = to; return true; }
}

// FUN_0035F6F0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 1363C0, 221900, 221920, 221930, 2219F0, 255B20, 258030, 25A0F0, 25A180, 25C320; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0035F6F0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 176u); sp0 = reg(c, sp);
    li(c, v0, 0u + 24u);
    st64((sp0 + 80u), c.r[ra].d[0]);
    li(c, v1, sp0 + 128u);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 4u), c.f[21]);
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull;
    c.budget -= 13;
    { const bool t = c.r[v1].d[0] == 0ull; st32((sp0), c.f[20]);
        if (!t) {
            { bool again;
            do {
                st8((reg(c, v1)), static_cast<std::uint8_t>(0u));
                li(c, v0, reg(c, v0) - 1u);
                li(c, v1, reg(c, v1) + 1u);
                c.budget -= 7;
                again = c.r[v0].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0035F724u | kUnwind; return true; } }
            } while (again); }
        }
    }
    c.r[s3].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s2, ld32((reg(c, s0))));
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 5;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002219F0u, 0x0035F754u);
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull; CALL(0x002219F0u, 0x0035F760u);
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull; CALL(0x00221930u, 0x0035F76Cu);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 172u); CALL(0x00221920u, 0x0035F778u);
    li(c, a0, sp0 + 172u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x00221900u, 0x0035F784u);
    st32((sp0 + 128u), reg(c, v0));
    c.r[s3].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s2, ld32((reg(c, s0))));
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002219F0u, 0x0035F79Cu);
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull; CALL(0x002219F0u, 0x0035F7A8u);
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull; CALL(0x00221930u, 0x0035F7B4u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 168u); CALL(0x00221920u, 0x0035F7C0u);
    li(c, a0, sp0 + 168u);
    c.budget -= 3;
    li(c, a1, 0u + 1u); CALL(0x00221900u, 0x0035F7CCu);
    st32((sp0 + 132u), reg(c, v0));
    c.r[s3].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s2, ld32((reg(c, s0))));
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002219F0u, 0x0035F7E4u);
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull; CALL(0x002219F0u, 0x0035F7F0u);
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull; CALL(0x00221930u, 0x0035F7FCu);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 164u); CALL(0x00221920u, 0x0035F808u);
    li(c, a0, sp0 + 164u);
    c.budget -= 3;
    li(c, a1, 0u + 2u); CALL(0x00221900u, 0x0035F814u);
    st32((sp0 + 136u), reg(c, v0));
    c.r[s3].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s2, ld32((reg(c, s0))));
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002219F0u, 0x0035F82Cu);
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull; CALL(0x002219F0u, 0x0035F838u);
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull; CALL(0x00221930u, 0x0035F844u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 160u); CALL(0x00221920u, 0x0035F850u);
    li(c, a0, sp0 + 160u);
    c.budget -= 3;
    li(c, a1, 0u + 3u); CALL(0x00221900u, 0x0035F85Cu);
    st32((sp0 + 140u), reg(c, v0));
    li(c, s0, ld32((reg(c, s0))));
    c.r[s2].d[0] = ld16((reg(c, gp) - 28960u));
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 6;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002219F0u, 0x0035F874u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002219F0u, 0x0035F880u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00221930u, 0x0035F88Cu);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 156u); CALL(0x00221920u, 0x0035F898u);
    li(c, a0, sp0 + 156u);
    c.budget -= 3;
    li(c, a1, 0u + 4u); CALL(0x00221900u, 0x0035F8A4u);
    st32((sp0 + 144u), reg(c, v0));
    c.budget -= 3;
    li(c, a0, 0u + 188u); CALL(0x00100590u, 0x0035F8B0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00258030u, 0x0035F9E8u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 26576u);
            li(c, v0, reg(c, v0) - 26568u);
            st32((reg(c, s0) + 56u), reg(c, v1));
            c.r[v1].sd[0] = sx(0x004D0000u);
            st32((reg(c, s0) + 20u), reg(c, v0));
            li(c, v1, reg(c, v1) - 26556u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v0, reg(c, v0) - 26496u);
            st32((reg(c, s0) + 36u), reg(c, v1));
            c.budget -= 13;
            st32((reg(c, s0) + 72u), reg(c, v0));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0035F8B8u | kUnwind; return true; }
        }
    }
    st32((reg(c, s1) + 4u), reg(c, s0));
    li(c, a1, sp0 + 128u);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, a2, 0u + 2u);
    li(c, a3, 0u - 1u);
    li(c, t0, 0u + 1u);
    li(c, t1, 0u + 5u);
    c.budget -= 9;
    c.r[t2].d[0] = 0ull + 0ull; CALL(0x00255B20u, 0x0035F8DCu);
    c.r[v1].sd[0] = sx(0x42F80000u);
    c.r[v0].sd[0] = sx(0x42840000u);
    st32((sp0 + 112u), reg(c, v1));
    st32((sp0 + 116u), reg(c, v0));
    c.r[v1].sd[0] = sx(0x447A0000u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 120u), reg(c, v1));
    st32((sp0 + 124u), reg(c, v0));
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 128u)));
    c.budget -= 13;
    li(c, a1, sp0 + 112u); VCALL(0x0035F910u);
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s1) + 4u))); CALL(0x0025A180u, 0x0035F918u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0025C320u, 0x0035F928u);
    }
    li(c, v0, ld32((reg(c, s1) + 4u)));
    li(c, v1, 0u + 1u);
    c.budget -= 4;
    st8((reg(c, v0) + 172u), static_cast<std::uint8_t>(reg(c, v1))); CALL(0x001363C0u, 0x0035F938u);
    li(c, a1, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s1) + 4u))); CALL(0x0025A0F0u, 0x0035F950u);
    c.f[0] = ld32((reg(c, gp) - 28608u));
    c.r[v0].sd[0] = sx(0x40000000u);
    c.f[1] = reg(c, v0);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    c.f[21] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 140u)));
    c.budget -= 11;
    VCALL(0x0035F97Cu);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 132u)));
    c.budget -= 5;
    c.f[20] = ld32((reg(c, v0) + 4u)); VCALL(0x0035F990u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 100u);
    st32((sp0 + 108u), reg(c, v1));
    c.r[v1].sd[0] = sx(0x40000000u);
    st32((sp0 + 96u), 0u);
    c.f[0] = reg(c, v1);
    st32((reg(c, a0)), 0u);
    st32((sp0 + 104u), 0u);
    c.f[0] = fp::ee::div(c.fcr31, c.f[20], c.f[0]);
    ld128((reg(c, v0)) & ~15u, c.r[v0]);
    st128((sp0 + 96u) & ~15u, c.r[v0]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[21], c.f[0]);
    st32((reg(c, a0)), c.f[0]);
    li(c, a0, ld32((reg(c, s1) + 4u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 128u)));
    c.budget -= 18;
    li(c, a1, sp0 + 96u); VCALL(0x0035F9D8u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 8;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 176u);  c.pc = to; return true; }
}

// FUN_00361910: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 194720, 194870, 194880, 194890. Evidencia: traduccion. Confianza: baja.
bool vec_func_00361910(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 240u); sp0 = reg(c, sp);
    li(c, v0, 0u + 8u);
    st64((sp0 + 160u), c.r[ra].d[0]);
    li(c, v1, sp0 + 232u);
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
    st32((sp0 + 4u), c.f[21]);
    c.budget -= 17;
    { const bool t = c.r[v1].d[0] == 0ull; st32((sp0), c.f[20]);
        if (!t) {
            { bool again;
            do {
                st8((reg(c, v1)), static_cast<std::uint8_t>(0u));
                li(c, v0, reg(c, v0) - 1u);
                li(c, v1, reg(c, v1) + 1u);
                c.budget -= 7;
                again = c.r[v0].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00361954u | kUnwind; return true; } }
            } while (again); }
        }
    }
    c.f[0] = ld32((reg(c, gp) - 29784u));
    c.r[s3].d[0] = 0ull + 0ull;
    c.r[s2].d[0] = 0ull + 0ull;
    li(c, s1, sp0 + 232u);
    c.r[s0].d[0] = c.r[s4].d[0] + 0ull;
    li(c, s7, sp0 + 212u);
    li(c, s8, sp0 + 216u);
    li(c, s5, sp0 + 196u);
    li(c, s6, sp0 + 200u);
    st32((sp0 + 236u), c.f[0]);
    c.f[0] = c.f[0] ^ fp::kSign;
    st32((sp0 + 232u), c.f[0]);
    c.budget -= 12;
    { bool again;
    do {
        c.r[a1].sd[0] = sx(0x3F800000u);
        li(c, v0, sp0 + 220u);
        st32((reg(c, v0)), reg(c, a1));
        c.f[4] = ld32((reg(c, s1)));
        li(c, v0, sp0 + 204u);
        st32((sp0 + 208u), 0u);
        st32((reg(c, v0)), reg(c, a1));
        li(c, a0, sp0 + 176u);
        li(c, v0, ld32((reg(c, s4) + 28u)));
        st32((reg(c, s7)), 0u);
        st32((reg(c, s8)), 0u);
        st32((sp0 + 192u), 0u);
        st32((reg(c, s5)), 0u);
        st32((reg(c, s6)), 0u);
        li(c, v0, reg(c, v0) + reg(c, s2));
        ld128((reg(c, v0) + 32u) & ~15u, c.r[v0]);
        st128((sp0 + 208u) & ~15u, c.r[v0]);
        c.f[3] = ld32((sp0 + 208u));
        st128((sp0 + 192u) & ~15u, c.r[v0]);
        c.f[0] = ld32((sp0 + 192u));
        li(c, v0, sp0 + 188u);
        c.f[1] = ld32((reg(c, s5)));
        c.f[2] = ld32((reg(c, s6)));
        c.f[3] = fp::ee::add(c.fcr31, c.f[4], c.f[3]);
        st32((reg(c, s0) + 64u), c.f[0]);
        st32((sp0 + 208u), c.f[3]);
        st32((reg(c, s0) + 68u), c.f[1]);
        ld128((sp0 + 208u) & ~15u, c.r[v1]);
        st32((reg(c, s0) + 72u), c.f[2]);
        st32((reg(c, v0)), reg(c, a1));
        li(c, v0, sp0 + 180u);
        st32((sp0 + 176u), 0u);
        st32((reg(c, v0)), 0u);
        li(c, v0, sp0 + 184u);
        st32((reg(c, v0)), 0u);
        c.budget -= 37;
        st128((sp0 + 176u) & ~15u, c.r[v1]); CALL(0x00194890u, 0x00361A34u);
        c.f[21] = c.f[0];
        c.budget -= 3;
        li(c, a0, sp0 + 176u); CALL(0x00194880u, 0x00361A40u);
        c.f[20] = c.f[0];
        c.budget -= 3;
        li(c, a0, sp0 + 176u); CALL(0x00194870u, 0x00361A4Cu);
        c.f[15] = ld32((reg(c, gp) - 29788u));
        li(c, a0, reg(c, s0) + 48u);
        c.f[12] = c.f[21];
        c.f[13] = c.f[20];
        c.budget -= 6;
        c.f[14] = c.f[0]; CALL(0x00194720u, 0x00361A64u);
        li(c, s3, reg(c, s3) + 1u);
        st32((reg(c, s0) + 96u), 0u);
        c.r[v1].d[0] = c.r[s3].sd[0] < 2ll ? 1ull : 0ull;
        li(c, s2, reg(c, s2) + 384u);
        li(c, s1, reg(c, s1) + 4u);
        c.budget -= 7;
        again = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 80u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003619A0u | kUnwind; return true; } }
    } while (again); }
    c.r[ra].d[0] = ld64((sp0 + 160u));
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 144u) & ~15u, c.r[s8]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 128u) & ~15u, c.r[s7]);
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 14;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
}

// FUN_00366730: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 1363C0, 137320, 14AD90, 14C5C0, 14C6E0, 14CFD0, 14D7B0, 14D940, 153FE0, 154110, 154CD0, 154D40, 15F010, 188AC0, 188F20, 189070, 194720, 194870, 194880, 194890, 2581D0, 258220, 258230, 258240, 25A0F0, 25AB30, 25CB70, 362360, 362D40, 3ADB20; 8 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00366730(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 624u); sp0 = reg(c, sp);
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
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 4u), c.f[21]);
    li(c, v0, reg(c, s1) + 152u);
    st32((sp0), c.f[20]);
    st128((sp0 + 192u) & ~15u, c.r[v0]);
    st32((sp0 + 252u), reg(c, a0));
    st32((reg(c, a0) + 152u), reg(c, a1));
    c.budget -= 20;
    li(c, a0, 0u + 16u); CALL(0x00100590u, 0x00366780u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0014D940u, 0x00366790u);
        }
    }
    st32((reg(c, s1) + 76u), reg(c, s0));
    li(c, a1, 0u + 512u);
    li(c, a0, ld32((reg(c, s1) + 76u)));
    c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
    c.r[a3].d[0] = 0ull + 0ull;
    li(c, t0, 0u + 1u);
    c.budget -= 8;
    li(c, s0, reg(c, s1) + 76u); CALL(0x0014D7B0u, 0x003667B0u);
    c.budget -= 2;
    li(c, a0, 0u + 976u); CALL(0x00100480u, 0x003667B8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[a2].sd[0] = sx(0x00150000u);
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            li(c, a1, reg(c, a1) - 10816u);
            li(c, a2, reg(c, a2) - 10912u);
            li(c, a3, 0u + 64u);
            c.budget -= 8;
            li(c, t0, 0u + 15u); CALL(0x001022A0u, 0x003667E0u);
            c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 1;
        }
    }
    li(c, a0, 0u + 104u);
    c.budget -= 3;
    st32((reg(c, s1) + 80u), reg(c, s2)); CALL(0x00100590u, 0x003667F0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x00362D40u, 0x00366800u);
        }
    }
    li(c, s2, ld32((sp0 + 252u)));
    st32((reg(c, s2) + 92u), reg(c, s3));
    li(c, v0, reg(c, s2) + 92u);
    li(c, a1, ld32((reg(c, s2) + 92u)));
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 7;
    st32((sp0 + 224u), reg(c, v0)); CALL(0x00137320u, 0x0036681Cu);
    li(c, a0, ld32((reg(c, s2) + 100u)));
    li(c, v0, reg(c, s2) + 100u);
    st128((sp0 + 176u) & ~15u, c.r[v0]);
    c.budget -= 5;
    li(c, a1, 0u + 5u); CALL(0x003ADB20u, 0x00366830u);
    c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
    ld128((sp0 + 176u) & ~15u, c.r[v0]);
    li(c, a0, ld32((reg(c, v0))));
    c.budget -= 5;
    li(c, a1, 0u + 6u); CALL(0x003ADB20u, 0x00366844u);
    c.r[a2].d[0] = c.r[v0].d[0] + 0ull;
    li(c, t1, ld32((reg(c, s0))));
    li(c, v0, ld32((sp0 + 224u)));
    c.f[12] = 0u;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    c.r[a3].d[0] = 0ull + 0ull;
    li(c, a0, ld32((reg(c, v0))));
    c.budget -= 9;
    c.r[t0].d[0] = 0ull + 0ull; CALL(0x00362360u, 0x00366868u);
    li(c, v0, ld32((sp0 + 224u)));
    li(c, v1, 0u + 1u);
    li(c, a0, sp0 + 576u);
    c.r[s5].d[0] = 0ull + 0ull;
    li(c, v0, ld32((reg(c, v0))));
    li(c, v0, ld32((reg(c, v0) + 100u)));
    c.budget -= 8;
    st8((reg(c, v0) + 32u), static_cast<std::uint8_t>(reg(c, v1))); CALL(0x00154D40u, 0x00366888u);
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, s7, sp0 + 596u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, v0, sp0 + 592u);
    st32((reg(c, v0)), reg(c, v1));
    li(c, s8, sp0 + 600u);
    li(c, v0, sp0 + 608u);
    st32((sp0 + 604u), 0u);
    st16((reg(c, v0)), static_cast<std::uint16_t>(0u));
    ld128((sp0 + 176u) & ~15u, c.r[v0]);
    st16((sp0 + 610u), static_cast<std::uint16_t>(0u));
    st32((reg(c, s7)), 0u);
    st32((reg(c, s8)), 0u);
    li(c, a0, ld32((reg(c, v0))));
    c.budget -= 16;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x003ADB20u, 0x003668C8u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 576u); CALL(0x00153FE0u, 0x003668D4u);
    c.r[v0].d[0] = ld16((sp0 + 608u));
    c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s4].d[0] = 0ull + 0ull;
        if (t) {
            c.r[s3].d[0] = 0ull + 0ull;
            c.r[s2].d[0] = 0ull + 0ull;
            li(c, s0, reg(c, s1) + 76u);
            li(c, s6, reg(c, s1) + 80u);
            c.budget -= 4;
            { bool again;
            do {
                li(c, v1, ld32((reg(c, s7))));
                c.r[a3].d[0] = c.r[s5].d[0] + 0ull;
                li(c, a0, ld32((reg(c, s6))));
                c.r[t0].d[0] = 0ull + 0ull;
                li(c, v0, ld32((reg(c, s8))));
                li(c, a2, ld32((reg(c, s0))));
                li(c, v1, reg(c, v1) + reg(c, s3));
                li(c, v1, ld32((reg(c, v1))));
                li(c, a0, reg(c, a0) + reg(c, s2));
                c.budget -= 11;
                li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x0014CFD0u, 0x003669C0u);
                li(c, v0, sp0 + 608u);
                li(c, s4, reg(c, s4) + 1u);
                c.r[v0].d[0] = ld16((reg(c, v0)));
                li(c, s3, reg(c, s3) + 4u);
                li(c, s2, reg(c, s2) + 64u);
                c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 8;
                again = c.r[v0].d[0] != 0ull; li(c, s5, reg(c, s5) + 1u);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00366994u | kUnwind; return true; } }
            } while (again); }
            c.budget -= 2;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x003668E4u | kUnwind; return true; }
        }
    }
    c.budget -= 2;
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, v0, sp0 + 592u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, a0, sp0 + 576u);
    c.budget -= 5;
    st32((reg(c, v0)), reg(c, v1)); CALL(0x00154110u, 0x003669FCu);
    li(c, a0, sp0 + 576u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x00154CD0u, 0x00366A08u);
    c.budget -= 2;
    li(c, v0, ld32((sp0 + 224u)));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x003668ECu | kUnwind; return true; }
    li(c, v0, ld32((reg(c, v0))));
    li(c, v0, ld32((reg(c, v0) + 100u)));
    li(c, v0, ld32((reg(c, v0) + 4u)));
    c.r[v0].d[0] = ld16((reg(c, v0) + 32u));
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 7;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s4].d[0] = 0ull + 0ull;
        if (!t) {
            c.r[s3].d[0] = 0ull + 0ull;
            li(c, s2, reg(c, s5) << 6);
            li(c, s0, reg(c, s1) + 92u);
            li(c, s6, reg(c, s1) + 76u);
            li(c, s7, reg(c, s1) + 80u);
            c.budget -= 5;
            { bool again;
            do {
                li(c, v1, ld32((reg(c, s0))));
                c.r[a3].d[0] = c.r[s5].d[0] + 0ull;
                li(c, v0, ld32((reg(c, s7))));
                c.r[t0].d[0] = 0ull + 0ull;
                li(c, a2, ld32((reg(c, s6))));
                li(c, v1, ld32((reg(c, v1) + 100u)));
                li(c, a0, reg(c, v0) + reg(c, s2));
                li(c, v0, ld32((reg(c, v1) + 4u)));
                li(c, v1, ld32((reg(c, v0) + 20u)));
                li(c, v1, reg(c, v1) + reg(c, s3));
                li(c, v0, ld32((reg(c, v0) + 24u)));
                li(c, v1, ld32((reg(c, v1))));
                c.budget -= 14;
                li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x0014CFD0u, 0x00366954u);
                li(c, v0, ld32((reg(c, s0))));
                li(c, s4, reg(c, s4) + 1u);
                li(c, s3, reg(c, s3) + 4u);
                li(c, s2, reg(c, s2) + 64u);
                li(c, v0, ld32((reg(c, v0) + 100u)));
                li(c, v0, ld32((reg(c, v0) + 4u)));
                c.r[v0].d[0] = ld16((reg(c, v0) + 32u));
                c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 10;
                again = c.r[v0].d[0] != 0ull; li(c, s5, reg(c, s5) + 1u);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0036691Cu | kUnwind; return true; } }
            } while (again); }
            c.budget -= 2;
            li(c, a0, sp0 + 528u);
        } else {
            li(c, a0, sp0 + 528u);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    CALL(0x00154D40u, 0x00366A1Cu);
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, s7, sp0 + 548u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, v0, sp0 + 544u);
    st32((reg(c, v0)), reg(c, v1));
    li(c, s8, sp0 + 552u);
    li(c, v0, sp0 + 560u);
    st32((sp0 + 556u), 0u);
    st16((reg(c, v0)), static_cast<std::uint16_t>(0u));
    ld128((sp0 + 176u) & ~15u, c.r[v0]);
    st16((sp0 + 562u), static_cast<std::uint16_t>(0u));
    st32((reg(c, s7)), 0u);
    st32((reg(c, s8)), 0u);
    li(c, a0, ld32((reg(c, v0))));
    c.budget -= 16;
    li(c, a1, 0u + 1u); CALL(0x003ADB20u, 0x00366A5Cu);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 528u); CALL(0x00153FE0u, 0x00366A68u);
    c.r[v0].d[0] = ld16((sp0 + 560u));
    c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s4].d[0] = 0ull + 0ull;
        if (t) {
            c.r[s3].d[0] = 0ull + 0ull;
            li(c, s2, reg(c, s5) << 6);
            li(c, s0, reg(c, s1) + 76u);
            li(c, s6, reg(c, s1) + 80u);
            c.budget -= 4;
            { bool again;
            do {
                li(c, v1, ld32((reg(c, s7))));
                c.r[a3].d[0] = c.r[s5].d[0] + 0ull;
                li(c, a0, ld32((reg(c, s6))));
                c.r[t0].d[0] = 0ull + 0ull;
                li(c, v0, ld32((reg(c, s8))));
                li(c, a2, ld32((reg(c, s0))));
                li(c, v1, reg(c, v1) + reg(c, s3));
                li(c, v1, ld32((reg(c, v1))));
                li(c, a0, reg(c, a0) + reg(c, s2));
                c.budget -= 11;
                li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x0014CFD0u, 0x00367348u);
                li(c, v0, sp0 + 560u);
                li(c, s4, reg(c, s4) + 1u);
                c.r[v0].d[0] = ld16((reg(c, v0)));
                li(c, s3, reg(c, s3) + 4u);
                li(c, s2, reg(c, s2) + 64u);
                c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 8;
                again = c.r[v0].d[0] != 0ull; li(c, s5, reg(c, s5) + 1u);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0036731Cu | kUnwind; return true; } }
            } while (again); }
            c.budget -= 2;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00366A78u | kUnwind; return true; }
        }
    }
    c.budget -= 2;
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, v0, sp0 + 544u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, a0, sp0 + 528u);
    c.budget -= 5;
    st32((reg(c, v0)), reg(c, v1)); CALL(0x00154110u, 0x00367384u);
    li(c, a0, sp0 + 528u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x00154CD0u, 0x00367390u);
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00366A80u | kUnwind; return true; }
    c.budget -= 2;
    li(c, a0, 0u + 3088u); CALL(0x00100480u, 0x00366A88u);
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
            li(c, t0, 0u + 8u); CALL(0x001022A0u, 0x00366AB0u);
            c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 1;
        }
    }
    li(c, a0, ld32((sp0 + 252u)));
    c.r[t2].sd[0] = sx(0x00400000u);
    c.r[t1].sd[0] = sx(0x00400000u);
    c.r[a3].sd[0] = sx(0x00400000u);
    c.r[a1].sd[0] = sx(0x00400000u);
    c.r[v0].sd[0] = sx(0x00400000u);
    c.r[a2].sd[0] = sx(0x00400000u);
    c.r[v1].sd[0] = sx(0x00400000u);
    c.r[t0].sd[0] = sx(0x00400000u);
    c.r[t5].sd[0] = sx(0x42BA0000u);
    c.r[t4].sd[0] = sx(0x42340000u);
    c.r[t3].sd[0] = sx(0x44160000u);
    st32((reg(c, a0) + 72u), reg(c, s0));
    li(c, s8, reg(c, a0) + 72u);
    c.f[1] = ld32((reg(c, t2) + 29824u));
    st32((sp0 + 368u), reg(c, t5));
    c.f[0] = ld32((reg(c, t1) + 29828u));
    st32((sp0 + 372u), reg(c, t4));
    c.f[3] = ld32((reg(c, a3) + 29840u));
    st32((sp0 + 376u), reg(c, t3));
    c.f[2] = ld32((reg(c, a2) + 29844u));
    c.f[4] = ld32((reg(c, v1) + 29836u));
    c.f[5] = ld32((reg(c, t0) + 29832u));
    st32((sp0 + 496u), c.f[1]);
    c.f[1] = ld32((reg(c, a1) + 29848u));
    c.r[t1].sd[0] = sx(0x41300000u);
    st32((sp0 + 500u), c.f[0]);
    c.r[a3].sd[0] = sx(0x41000000u);
    c.f[0] = ld32((reg(c, v0) + 29852u));
    c.r[a2].sd[0] = sx(0x43FA0000u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 392u), reg(c, a2));
    c.r[a2].sd[0] = sx(0x40400000u);
    c.r[t0].sd[0] = sx(0x43C10000u);
    st32((sp0 + 432u), reg(c, a2));
    st32((sp0 + 504u), c.f[5]);
    c.r[a1].sd[0] = sx(0x41200000u);
    c.r[a2].sd[0] = sx(0x429E0000u);
    st32((sp0 + 388u), reg(c, a1));
    st32((sp0 + 508u), c.f[4]);
    c.r[a1].sd[0] = sx(0x43AF0000u);
    c.r[v0].sd[0] = sx(0x44890000u);
    st32((sp0 + 384u), reg(c, a3));
    st32((sp0 + 512u), c.f[3]);
    c.r[a3].d[0] = c.r[v0].d[0] | 32768ull;
    st32((sp0 + 420u), reg(c, a1));
    c.r[v0].sd[0] = sx(0x43A40000u);
    c.r[a1].sd[0] = sx(0x44960000u);
    st32((sp0 + 436u), reg(c, v0));
    st32((sp0 + 516u), c.f[2]);
    c.r[v0].sd[0] = sx(0x43B60000u);
    st32((sp0 + 440u), reg(c, a1));
    c.r[a1].d[0] = c.r[v0].d[0] | 32768ull;
    st32((sp0 + 448u), reg(c, a2));
    c.r[v0].sd[0] = sx(0x44A20000u);
    st32((sp0 + 452u), reg(c, a1));
    c.r[a2].d[0] = c.r[v0].d[0] | 32768ull;
    st32((sp0 + 380u), reg(c, v1));
    c.r[v0].sd[0] = sx(0x42300000u);
    st32((sp0 + 396u), reg(c, v1));
    st32((sp0 + 464u), reg(c, v0));
    st32((sp0 + 520u), c.f[1]);
    c.r[v0].sd[0] = sx(0x43C00000u);
    st32((sp0 + 412u), reg(c, v1));
    c.r[a1].d[0] = c.r[v0].d[0] | 32768ull;
    st32((sp0 + 428u), reg(c, v1));
    st32((sp0 + 468u), reg(c, a1));
    c.r[v0].sd[0] = sx(0x42800000u);
    c.r[a1].sd[0] = sx(0x447A0000u);
    st32((sp0 + 484u), reg(c, v0));
    st32((sp0 + 444u), reg(c, v1));
    st32((sp0 + 524u), c.f[0]);
    st32((sp0 + 460u), reg(c, v1));
    st32((sp0 + 476u), reg(c, v1));
    st32((sp0 + 492u), reg(c, v1));
    li(c, v1, ld32((sp0 + 504u)));
    st32((sp0 + 404u), reg(c, t0));
    st32((sp0 + 400u), reg(c, t1));
    st32((sp0 + 408u), reg(c, a3));
    st32((sp0 + 424u), reg(c, a3));
    st32((sp0 + 488u), reg(c, a1));
    st32((sp0 + 416u), reg(c, t1));
    li(c, v1, reg(c, v1) << 6);
    st32((sp0 + 480u), reg(c, t1));
    st32((sp0 + 456u), reg(c, a2));
    st32((sp0 + 472u), reg(c, a2));
    li(c, a1, ld32((reg(c, a0) + 80u)));
    li(c, v1, reg(c, a1) + reg(c, v1));
    c.r[v1].d[0] = ld16((reg(c, v1) + 52u));
    c.budget -= 91;
    { const bool t = c.r[v1].sd[0] < 0; li(c, v0, reg(c, a0) + 80u);
        if (!t) {
            c.f[0] = reg(c, v1);
            c.budget -= 3;
            c.f[2] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, a0, reg(c, v1) >> 1);
            c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
            c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
            c.f[0] = reg(c, a0);
            c.f[2] = fp::cvt_s_w(c.f[0]);
            c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[2]);
            c.budget -= 7;
        }
    }
    c.r[v1].sd[0] = sx(0x40000000u);
    c.f[1] = reg(c, v1);
    c.f[0] = ld32((sp0 + 400u));
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    li(c, v1, ld32((sp0 + 516u)));
    li(c, v1, reg(c, v1) << 6);
    li(c, v1, reg(c, a1) + reg(c, v1));
    c.r[v1].d[0] = ld16((reg(c, v1) + 52u));
    c.budget -= 10;
    { const bool t = c.r[v1].sd[0] < 0; c.f[2] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        if (!t) {
            c.f[0] = reg(c, v1);
            c.budget -= 3;
            c.f[1] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, a0, reg(c, v1) >> 1);
            c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
            c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
            c.f[0] = reg(c, a0);
            c.f[1] = fp::cvt_s_w(c.f[0]);
            c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
            c.budget -= 7;
        }
    }
    c.r[a0].sd[0] = sx(0x40000000u);
    li(c, v1, ld32((sp0 + 520u)));
    c.f[0] = reg(c, a0);
    c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    li(c, a0, reg(c, v1) << 6);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]);
    st32((sp0 + 448u), c.f[0]);
    li(c, v1, ld32((reg(c, v0))));
    li(c, v1, reg(c, v1) + reg(c, a0));
    c.r[v1].d[0] = ld16((reg(c, v1) + 52u));
    c.budget -= 13;
    if (c.r[v1].sd[0] >= 0) {
        c.f[0] = reg(c, v1);
        c.budget -= 3;
        c.f[1] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, a0, reg(c, v1) >> 1);
        c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
        c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
        c.f[0] = reg(c, a0);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
        c.budget -= 7;
    }
    c.r[a0].sd[0] = sx(0x40000000u);
    li(c, v1, ld32((sp0 + 524u)));
    c.f[0] = reg(c, a0);
    c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    li(c, v1, reg(c, v1) << 6);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]);
    st32((sp0 + 464u), c.f[0]);
    li(c, v0, ld32((reg(c, v0))));
    li(c, v0, reg(c, v0) + reg(c, v1));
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
    c.r[v0].sd[0] = sx(0x40000000u);
    c.r[s5].d[0] = 0ull + 0ull;
    c.f[0] = reg(c, v0);
    li(c, s4, sp0 + 496u);
    c.r[s3].d[0] = 0ull + 0ull;
    li(c, s6, sp0 + 368u);
    c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    li(c, s7, reg(c, s1) + 80u);
    li(c, s2, reg(c, s1) + 72u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]);
    st32((sp0 + 480u), c.f[0]);
    c.budget -= 11;
    { bool again;
    do {
        li(c, a0, ld32((reg(c, s4))));
        li(c, v1, ld32((reg(c, s7))));
        li(c, v0, ld32((reg(c, s2))));
        li(c, a0, reg(c, a0) << 6);
        li(c, s0, reg(c, v1) + reg(c, a0));
        li(c, a0, reg(c, v0) + reg(c, s3));
        li(c, t9, ld32((reg(c, a0) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 20u)));
        c.budget -= 10;
        VCALL(0x00366DA4u);
        li(c, v0, ld32((reg(c, s2))));
        li(c, v0, reg(c, v0) + reg(c, s3));
        st32((reg(c, v0) + 160u), reg(c, s0));
        c.r[v0].d[0] = ld16((reg(c, s0) + 52u));
        c.budget -= 6;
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
        c.r[v0].d[0] = ld16((reg(c, s0) + 54u));
        c.budget -= 3;
        if (c.r[v0].sd[0] >= 0) {
            c.f[0] = reg(c, v0);
            c.budget -= 3;
            c.f[20] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, reg(c, v0) >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[20] = fp::cvt_s_w(c.f[0]);
            c.f[20] = fp::ee::add(c.fcr31, c.f[20], c.f[20]);
            c.budget -= 7;
        }
        li(c, v0, ld32((reg(c, s2))));
        c.r[a1].d[0] = c.r[s6].d[0] + 0ull;
        c.budget -= 4;
        li(c, a0, reg(c, v0) + reg(c, s3)); CALL(0x0014C5C0u, 0x00366E28u);
        li(c, v1, ld32((reg(c, s2))));
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[12] = reg(c, v0);
        li(c, v0, reg(c, v1) + reg(c, s3));
        st32((reg(c, v0) + 164u), c.f[21]);
        li(c, v0, ld32((reg(c, s2))));
        li(c, v0, reg(c, v0) + reg(c, s3));
        st32((reg(c, v0) + 168u), c.f[20]);
        li(c, v0, ld32((reg(c, s2))));
        li(c, v0, reg(c, v0) + reg(c, s3));
        st32((reg(c, v0) + 172u), 0u);
        li(c, v0, ld32((reg(c, s2))));
        li(c, v0, reg(c, v0) + reg(c, s3));
        st32((reg(c, v0) + 176u), 0u);
        li(c, v0, ld32((reg(c, s2))));
        li(c, v0, reg(c, v0) + reg(c, s3));
        st32((reg(c, v0) + 180u), c.f[21]);
        li(c, v0, ld32((reg(c, s2))));
        li(c, v0, reg(c, v0) + reg(c, s3));
        st32((reg(c, v0) + 184u), c.f[20]);
        li(c, v0, ld32((reg(c, s2))));
        li(c, v0, reg(c, v0) + reg(c, s3));
        c.budget -= 24;
        li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x00366E88u);
        li(c, v0, ld32((reg(c, s2))));
        c.budget -= 3;
        li(c, a0, reg(c, v0) + reg(c, s3)); CALL(0x0014C6E0u, 0x00366E94u);
        li(c, v0, ld32((reg(c, s2))));
        li(c, a0, reg(c, v0) + reg(c, s3));
        li(c, t9, ld32((reg(c, a0) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 40u)));
        c.budget -= 6;
        VCALL(0x00366EACu);
        li(c, s5, reg(c, s5) + 1u);
        li(c, s4, reg(c, s4) + 4u);
        c.r[v0].d[0] = c.r[s5].d[0] < static_cast<std::uint64_t>(8ll) ? 1ull : 0ull;
        li(c, s3, reg(c, s3) + 384u);
        c.budget -= 6;
        again = c.r[v0].d[0] != 0ull; li(c, s6, reg(c, s6) + 16u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00366D7Cu | kUnwind; return true; } }
    } while (again); }
    li(c, v1, ld32((reg(c, s8))));
    c.r[v0].sd[0] = sx(0x44250000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 16384ull;
    c.f[0] = reg(c, v0);
    c.f[12] = 0u;
    c.f[1] = ld32((reg(c, v1) + 2720u));
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    st32((reg(c, v1) + 2720u), c.f[0]);
    li(c, v0, ld32((reg(c, s8))));
    c.budget -= 11;
    li(c, a0, reg(c, v0) + 960u); CALL(0x0015F010u, 0x00366EF0u);
    li(c, v0, ld32((reg(c, s8))));
    c.f[12] = 0u;
    c.budget -= 4;
    li(c, a0, reg(c, v0) + 1344u); CALL(0x0015F010u, 0x00366F00u);
    li(c, v0, ld32((reg(c, s8))));
    c.f[12] = 0u;
    c.budget -= 4;
    li(c, a0, reg(c, v0) + 1728u); CALL(0x0015F010u, 0x00366F10u);
    li(c, v0, ld32((reg(c, s8))));
    c.f[12] = 0u;
    c.budget -= 4;
    li(c, a0, reg(c, v0) + 2112u); CALL(0x0015F010u, 0x00366F20u);
    li(c, v0, ld32((reg(c, s8))));
    c.f[12] = 0u;
    c.budget -= 4;
    li(c, a0, reg(c, v0) + 2496u); CALL(0x0015F010u, 0x00366F30u);
    c.r[s3].d[0] = 0ull + 0ull;
    c.r[s2].d[0] = 0ull + 0ull;
    li(c, s0, reg(c, s1) + 72u);
    c.budget -= 3;
    { bool again;
    do {
        li(c, v0, ld32((reg(c, s0))));
        li(c, a0, reg(c, v0) + reg(c, s2));
        li(c, t9, ld32((reg(c, a0) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 36u)));
        c.budget -= 6;
        VCALL(0x00366F54u);
        li(c, s3, reg(c, s3) + 1u);
        c.r[v0].d[0] = c.r[s3].d[0] < static_cast<std::uint64_t>(8ll) ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s2, reg(c, s2) + 384u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00366F3Cu | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    li(c, a0, 0u + 116u); CALL(0x00100590u, 0x00366F6Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0025AB30u, 0x00366F7Cu);
        }
    }
    st32((reg(c, s1) + 96u), reg(c, s0));
    c.r[v0].sd[0] = sx(0xC3D40000u);
    st32((sp0 + 352u), reg(c, v0));
    c.r[v1].sd[0] = sx(0x42AA0000u);
    c.r[v0].sd[0] = sx(0x44BB0000u);
    st32((sp0 + 356u), reg(c, v1));
    c.r[v0].d[0] = c.r[v0].d[0] | 32768ull;
    li(c, s0, reg(c, s1) + 96u);
    st32((sp0 + 360u), reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 364u), reg(c, v0));
    c.r[v0].sd[0] = sx(0x43840000u);
    st32((sp0 + 616u), reg(c, v0));
    c.r[v0].sd[0] = sx(0x43B00000u);
    c.budget -= 16;
    st32((sp0 + 620u), reg(c, v0)); CALL(0x001363C0u, 0x00366FBCu);
    li(c, a0, ld32((reg(c, v0))));
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x0025CB70u, 0x00366FC8u);
    li(c, a0, ld32((reg(c, s0))));
    c.r[a2].d[0] = c.r[v0].d[0] + 0ull;
    li(c, a1, 0u + 1u);
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 108u)));
    c.budget -= 7;
    c.r[a3].d[0] = 0ull + 0ull; VCALL(0x00366FE4u);
    li(c, a0, ld32((reg(c, s0))));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 128u)));
    c.budget -= 5;
    li(c, a1, sp0 + 352u); VCALL(0x00366FF8u);
    li(c, a0, ld32((reg(c, s0))));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 136u)));
    c.budget -= 5;
    li(c, a1, sp0 + 616u); VCALL(0x0036700Cu);
    c.budget -= 2;
    CALL(0x001363C0u, 0x00367014u);
    li(c, a1, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    { const bool t = c.r[a1].d[0] == 0ull;  if (t) { goto L_00367398; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, a1, reg(c, a1) + 672u);  if (t) { goto L_00367398; } }
L_00367028:;
    c.r[a2].sd[0] = sx(0x00220000u);
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    li(c, a1, reg(c, a1) + 13648u);
    li(c, a2, reg(c, a2) + 13568u);
    li(c, a3, 0u + 80u);
    c.budget -= 7;
    li(c, t0, 0u + 3u); CALL(0x001022A0u, 0x00367044u);
    c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 1;
L_00367048:;
    st32((reg(c, s1) + 84u), reg(c, s2));
    li(c, v0, reg(c, s1) + 84u);
    li(c, a0, ld32((reg(c, s0))));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 132u)));
    c.budget -= 7;
    st32((sp0 + 208u), reg(c, v0)); VCALL(0x00367064u);
    ld128((reg(c, v0)) & ~15u, c.r[a1]);
    c.r[a2].sd[0] = sx(0x3F800000u);
    li(c, a0, ld32((reg(c, s8))));
    li(c, v1, sp0 + 336u);
    st32((sp0 + 320u), 0u);
    c.r[s5].d[0] = 0ull + 0ull;
    st32((sp0 + 324u), 0u);
    li(c, s4, sp0 + 320u);
    st32((sp0 + 328u), 0u);
    c.r[s3].d[0] = 0ull + 0ull;
    st32((sp0 + 332u), reg(c, a2));
    li(c, s2, sp0 + 288u);
    c.r[v0].sd[0] = sx(0x44250000u);
    st128((sp0 + 320u) & ~15u, c.r[a1]);
    c.r[v0].d[0] = c.r[v0].d[0] | 16384ull;
    st32((reg(c, v1)), 0u);
    c.f[6] = reg(c, v0);
    st32((sp0 + 340u), 0u);
    c.f[5] = ld32((sp0 + 320u));
    st32((sp0 + 344u), 0u);
    ld128((reg(c, a0) + 2720u) & ~15u, c.r[v0]);
    c.f[4] = ld32((sp0 + 324u));
    st32((sp0 + 348u), reg(c, a2));
    c.f[3] = ld32((sp0 + 328u));
    li(c, s7, sp0 + 276u);
    li(c, s8, sp0 + 280u);
    st32((sp0 + 300u), reg(c, a2));
    li(c, s0, reg(c, s1) + 84u);
    st32((sp0 + 316u), reg(c, a2));
    c.f[5] = fp::ee::add(c.fcr31, c.f[6], c.f[5]);
    st128((reg(c, v1)) & ~15u, c.r[v0]);
    c.f[2] = ld32((sp0 + 336u));
    c.f[1] = ld32((sp0 + 340u));
    c.f[0] = ld32((sp0 + 344u));
    st32((sp0 + 292u), c.f[4]);
    st32((sp0 + 296u), c.f[3]);
    st32((sp0 + 288u), c.f[5]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[6]);
    st32((sp0 + 308u), c.f[1]);
    st32((sp0 + 312u), c.f[0]);
    st32((sp0 + 304u), c.f[2]);
    c.budget -= 41;
    { bool again;
    do {
        ld128((reg(c, s4)) & ~15u, c.r[a1]);
        c.r[a2].sd[0] = sx(0x3F800000u);
        li(c, v0, sp0 + 284u);
        st32((sp0 + 272u), 0u);
        st32((reg(c, v0)), reg(c, a2));
        li(c, a0, sp0 + 256u);
        li(c, v0, ld32((reg(c, s0))));
        st32((reg(c, s7)), 0u);
        st32((reg(c, s8)), 0u);
        st128((sp0 + 272u) & ~15u, c.r[a1]);
        c.f[0] = ld32((sp0 + 272u));
        ld128((reg(c, s2)) & ~15u, c.r[v1]);
        c.f[1] = ld32((reg(c, s7)));
        c.f[2] = ld32((reg(c, s8)));
        li(c, v0, reg(c, v0) + reg(c, s3));
        st32((reg(c, v0) + 16u), c.f[0]);
        st32((reg(c, v0) + 20u), c.f[1]);
        st32((reg(c, v0) + 24u), c.f[2]);
        li(c, v0, sp0 + 268u);
        st32((sp0 + 256u), 0u);
        st32((reg(c, v0)), reg(c, a2));
        li(c, v0, sp0 + 260u);
        st32((reg(c, v0)), 0u);
        li(c, v0, sp0 + 264u);
        st32((reg(c, v0)), 0u);
        st128((sp0 + 256u) & ~15u, c.r[v1]);
        li(c, v0, ld32((reg(c, s0))));
        c.budget -= 29;
        li(c, s6, reg(c, v0) + reg(c, s3)); CALL(0x00194890u, 0x0036717Cu);
        c.f[21] = c.f[0];
        c.budget -= 3;
        li(c, a0, sp0 + 256u); CALL(0x00194880u, 0x00367188u);
        c.f[20] = c.f[0];
        c.budget -= 3;
        li(c, a0, sp0 + 256u); CALL(0x00194870u, 0x00367194u);
        c.r[v0].sd[0] = sx(0x41C80000u);
        c.r[a0].d[0] = c.r[s6].d[0] + 0ull;
        c.f[15] = reg(c, v0);
        c.f[12] = c.f[21];
        c.f[13] = c.f[20];
        c.budget -= 7;
        c.f[14] = c.f[0]; CALL(0x00194720u, 0x003671B0u);
        li(c, v1, ld32((reg(c, s0))));
        li(c, s5, reg(c, s5) + 1u);
        li(c, a0, 0u + 2u);
        c.r[v0].d[0] = c.r[s5].sd[0] < 2ll ? 1ull : 0ull;
        li(c, s4, reg(c, s4) + 16u);
        li(c, s2, reg(c, s2) + 16u);
        li(c, v1, reg(c, v1) + reg(c, s3));
        st16((reg(c, v1) + 2u), static_cast<std::uint16_t>(reg(c, a0)));
        c.budget -= 10;
        again = c.r[v0].d[0] != 0ull; li(c, s3, reg(c, s3) + 80u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00367108u | kUnwind; return true; } }
    } while (again); }
    li(c, v0, ld32((sp0 + 208u)));
    c.f[13] = 0u;
    li(c, s0, ld32((sp0 + 252u)));
    li(c, v1, ld32((reg(c, v0))));
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((reg(c, v1) + 176u), 0u);
    c.f[12] = reg(c, v0);
    st32((reg(c, v1) + 180u), 0u);
    li(c, v0, ld32((sp0 + 208u)));
    li(c, v0, ld32((reg(c, v0))));
    li(c, s2, reg(c, v0) + 160u);
    c.budget -= 13;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00258240u, 0x0036720Cu);
    c.f[12] = 0u;
    c.budget -= 3;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00258230u, 0x00367218u);
    c.r[v0].sd[0] = sx(0x41A00000u);
    c.f[12] = reg(c, v0);
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00258220u, 0x00367228u);
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, 0u + 1u); CALL(0x002581D0u, 0x00367234u);
    li(c, v0, ld32((sp0 + 208u)));
    li(c, a0, 0u + 1u);
    li(c, v0, ld32((reg(c, v0))));
    st16((reg(c, v0) + 162u), static_cast<std::uint16_t>(reg(c, a0)));
    c.r[v1].d[0] = ld16((reg(c, s0) + 116u));
    c.budget -= 7;
    { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_003673B8; } }
    c.budget -= 2;
    { const bool t = c.r[v1].d[0] == c.r[a0].d[0];  if (t) { goto L_00367420; } }
    li(c, v0, 0u + 2u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00367488; } }
    li(c, v0, 0u + 3u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.budget -= 2;
        li(c, a0, 0u + 396u); CALL(0x00100590u, 0x00367278u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[a0].sd[0] = sx(0x004D0000u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            li(c, a0, reg(c, a0) - 5168u);
            li(c, v1, reg(c, v1) - 5424u);
            st32((reg(c, v0) + 368u), reg(c, a0));
            st32((reg(c, v0) + 328u), 0u);
            st32((reg(c, v0) + 332u), 0u);
            st8((reg(c, v0) + 336u), static_cast<std::uint8_t>(0u));
            st32((reg(c, v0) + 340u), 0u);
            st32((reg(c, v0) + 344u), 0u);
            st32((reg(c, v0) + 348u), 0u);
            st32((reg(c, v0) + 352u), 0u);
            st32((reg(c, v0) + 356u), 0u);
            st32((reg(c, v0) + 360u), 0u);
            st32((reg(c, v0) + 364u), 0u);
            st32((reg(c, v0) + 372u), 0u);
            st32((reg(c, v0) + 376u), 0u);
            st32((reg(c, v0) + 380u), 0u);
            st32((reg(c, v0) + 368u), reg(c, v1));
            c.budget -= 21;
            st32((reg(c, v0) + 392u), 0u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00367280u | kUnwind; return true; }
        }
        st32((reg(c, s1) + 108u), reg(c, v0));
        c.budget -= 1;
    }
L_00367284:;
    li(c, a0, ld32((reg(c, s1) + 108u)));
    li(c, a1, sp0 + 252u);
    li(c, t9, ld32((reg(c, a0) + 368u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 6;
    li(c, s0, reg(c, s1) + 108u); VCALL(0x0036729Cu);
    ld128((sp0 + 192u) & ~15u, c.r[v0]);
    li(c, a0, 0u + 400u);
    li(c, v1, ld32((reg(c, v0))));
    li(c, v0, ld32((reg(c, s0))));
    c.budget -= 6;
    st32((reg(c, v0) + 388u), reg(c, v1)); CALL(0x00100590u, 0x003672B4u);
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
            st32((reg(c, s0) + 60u), reg(c, v0)); CALL(0x0014AD90u, 0x003675ACu);
            st32((reg(c, s0) + 368u), 0u);
            st32((reg(c, s0) + 372u), 0u);
            st32((reg(c, s0) + 376u), 0u);
            st32((reg(c, s0) + 380u), 0u);
            c.budget -= 6;
            st8((reg(c, s0) + 384u), static_cast<std::uint8_t>(0u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x003672BCu | kUnwind; return true; }
        }
    }
    st32((reg(c, s1) + 88u), reg(c, s0));
    li(c, a0, ld32((reg(c, s1) + 88u)));
    c.budget -= 4;
    li(c, s0, reg(c, s1) + 88u); CALL(0x00189070u, 0x003672CCu);
    c.budget -= 2;
    CALL(0x001363C0u, 0x003672D4u);
    li(c, a1, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    c.r[v0].sd[0] = sx(0x42C80000u);
    c.f[12] = reg(c, v0);
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s0)))); CALL(0x00188F20u, 0x003672F4u);
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[12] = ld32((reg(c, v0) + 5904u));
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s0)))); CALL(0x00188AC0u, 0x00367304u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 160u));
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 144u) & ~15u, c.r[s8]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 128u) & ~15u, c.r[s7]);
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 624u);  c.pc = to; return true; }
L_00367398:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0)))); CALL(0x0025A0F0u, 0x003673A0u);
    c.budget -= 2;
    li(c, a0, 0u + 256u); CALL(0x00100480u, 0x003673A8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00367048u | kUnwind; return true; } goto L_00367048; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[a1].sd[0] = sx(0x00220000u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00367028u | kUnwind; return true; } goto L_00367028; } }
L_003673B8:;
    c.budget -= 2;
    li(c, a0, 0u + 392u); CALL(0x00100590u, 0x003673C0u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].sd[0] = sx(0x004D0000u);
        c.r[v1].sd[0] = sx(0x004D0000u);
        li(c, a0, reg(c, a0) - 5168u);
        li(c, v1, reg(c, v1) - 5296u);
        st32((reg(c, v0) + 368u), reg(c, a0));
        st32((reg(c, v0) + 328u), 0u);
        st32((reg(c, v0) + 332u), 0u);
        st8((reg(c, v0) + 336u), static_cast<std::uint8_t>(0u));
        st32((reg(c, v0) + 340u), 0u);
        st32((reg(c, v0) + 344u), 0u);
        st32((reg(c, v0) + 348u), 0u);
        st32((reg(c, v0) + 352u), 0u);
        st32((reg(c, v0) + 356u), 0u);
        st32((reg(c, v0) + 360u), 0u);
        st32((reg(c, v0) + 364u), 0u);
        st32((reg(c, v0) + 372u), 0u);
        st32((reg(c, v0) + 376u), 0u);
        st32((reg(c, v0) + 380u), 0u);
        c.budget -= 20;
        st32((reg(c, v0) + 368u), reg(c, v1));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x003673C8u | kUnwind; return true; }
    }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s1) + 108u), reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00367284u | kUnwind; return true; } goto L_00367284; } }
L_00367420:;
    c.budget -= 2;
    li(c, a0, 0u + 392u); CALL(0x00100590u, 0x00367428u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].sd[0] = sx(0x004D0000u);
        c.r[v1].sd[0] = sx(0x004D0000u);
        li(c, a0, reg(c, a0) - 5168u);
        li(c, v1, reg(c, v1) - 5232u);
        st32((reg(c, v0) + 368u), reg(c, a0));
        st32((reg(c, v0) + 328u), 0u);
        st32((reg(c, v0) + 332u), 0u);
        st8((reg(c, v0) + 336u), static_cast<std::uint8_t>(0u));
        st32((reg(c, v0) + 340u), 0u);
        st32((reg(c, v0) + 344u), 0u);
        st32((reg(c, v0) + 348u), 0u);
        st32((reg(c, v0) + 352u), 0u);
        st32((reg(c, v0) + 356u), 0u);
        st32((reg(c, v0) + 360u), 0u);
        st32((reg(c, v0) + 364u), 0u);
        st32((reg(c, v0) + 372u), 0u);
        st32((reg(c, v0) + 376u), 0u);
        st32((reg(c, v0) + 380u), 0u);
        c.budget -= 20;
        st32((reg(c, v0) + 368u), reg(c, v1));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00367430u | kUnwind; return true; }
    }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s1) + 108u), reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00367284u | kUnwind; return true; } goto L_00367284; } }
L_00367488:;
    c.budget -= 2;
    li(c, a0, 0u + 424u); CALL(0x00100590u, 0x00367490u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v1].sd[0] = sx(0x004D0000u);
        c.r[a0].sd[0] = sx(0x004D0000u);
        li(c, v1, reg(c, v1) - 5168u);
        li(c, a0, reg(c, a0) - 5360u);
        st32((reg(c, v0) + 368u), reg(c, v1));
        st32((reg(c, v0) + 328u), 0u);
        li(c, v1, 0u + 11u);
        st32((reg(c, v0) + 332u), 0u);
        st8((reg(c, v0) + 336u), static_cast<std::uint8_t>(0u));
        st32((reg(c, v0) + 340u), 0u);
        st32((reg(c, v0) + 344u), 0u);
        st32((reg(c, v0) + 348u), 0u);
        st32((reg(c, v0) + 352u), 0u);
        st32((reg(c, v0) + 356u), 0u);
        st32((reg(c, v0) + 360u), 0u);
        st32((reg(c, v0) + 364u), 0u);
        st32((reg(c, v0) + 372u), 0u);
        st32((reg(c, v0) + 376u), 0u);
        st32((reg(c, v0) + 380u), 0u);
        st32((reg(c, v0) + 368u), reg(c, a0));
        st8((reg(c, v0) + 396u), static_cast<std::uint8_t>(0u));
        st8((reg(c, v0) + 397u), static_cast<std::uint8_t>(0u));
        st32((reg(c, v0) + 412u), 0u);
        st32((reg(c, v0) + 416u), 0u);
        st32((reg(c, v0) + 420u), 0u);
        c.budget -= 27;
        st32((reg(c, v0) + 392u), reg(c, v1));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00367498u | kUnwind; return true; }
    }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s1) + 108u), reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00367284u | kUnwind; return true; } goto L_00367284; } }
}

// FUN_0036B020: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1363C0, 142CC0, 142DF0; 7 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0036B020(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 12u), c.f[23]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    li(c, a0, ld32((reg(c, a0) + 352u)));
    li(c, t9, ld32((reg(c, a0) + 768u)));
    li(c, t9, ld32((reg(c, t9) + 360u)));
    c.budget -= 13;
    VCALL(0x0036B054u);
    c.f[23] = ld32((reg(c, v0) + 8u));
    li(c, v0, ld32((reg(c, s0) + 352u)));
    li(c, t9, ld32((reg(c, v0) + 868u)));
    li(c, t9, ld32((reg(c, t9) + 140u)));
    c.budget -= 6;
    li(c, a0, reg(c, v0) + 812u); VCALL(0x0036B06Cu);
    li(c, a0, ld32((reg(c, s0) + 352u)));
    li(c, t9, ld32((reg(c, a0) + 768u)));
    li(c, t9, ld32((reg(c, t9) + 360u)));
    c.budget -= 5;
    c.f[22] = ld32((reg(c, v0) + 4u)); VCALL(0x0036B080u);
    c.f[21] = ld32((reg(c, v0) + 4u));
    li(c, v0, ld32((reg(c, s0) + 352u)));
    li(c, t9, ld32((reg(c, v0) + 868u)));
    li(c, t9, ld32((reg(c, t9) + 140u)));
    c.budget -= 6;
    li(c, a0, reg(c, v0) + 812u); VCALL(0x0036B098u);
    li(c, a0, ld32((reg(c, s0) + 352u)));
    li(c, t9, ld32((reg(c, a0) + 768u)));
    li(c, t9, ld32((reg(c, t9) + 360u)));
    c.budget -= 5;
    c.f[20] = ld32((reg(c, v0))); VCALL(0x0036B0ACu);
    c.r[a1].sd[0] = sx(0x42C80000u);
    li(c, a0, ld32((reg(c, s0) + 356u)));
    c.f[0] = reg(c, a1);
    c.r[a2].sd[0] = sx(0x42400000u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[23]);
    st32((sp0 + 76u), reg(c, v1));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    st32((sp0 + 72u), c.f[0]);
    c.f[0] = ld32((reg(c, v0)));
    c.f[1] = fp::ee::add(c.fcr31, c.f[21], c.f[22]);
    li(c, t9, ld32((reg(c, t9) + 128u)));
    c.f[2] = reg(c, a2);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[2]);
    st32((sp0 + 68u), c.f[1]);
    c.budget -= 19;
    st32((sp0 + 64u), c.f[0]); VCALL(0x0036B0F8u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 32u));
        c.f[23] = ld32((sp0 + 12u));
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.f[22] = ld32((sp0 + 8u));
        c.f[21] = ld32((sp0 + 4u));
        c.f[20] = ld32((sp0));
        c.budget -= 7;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
    }
    ld128((sp0 + 64u) & ~15u, c.r[v1]);
    li(c, v0, ld32((reg(c, s0) + 356u)));
    c.budget -= 4;
    st128((reg(c, v0) + 432u) & ~15u, c.r[v1]); CALL(0x001363C0u, 0x0036B118u);
    li(c, a1, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    li(c, a0, ld32((reg(c, s0) + 356u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 112u)));
    c.budget -= 5;
    VCALL(0x0036B13Cu);
    li(c, a0, ld32((reg(c, s0) + 356u)));
    c.budget -= 3;
    li(c, a1, 0u + 1u); CALL(0x00142DF0u, 0x0036B148u);
    c.f[12] = 0u;
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s0) + 356u))); CALL(0x00142CC0u, 0x0036B154u);
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0036B100u | kUnwind; return true; }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.f[22] = ld32((sp0 + 8u));
    c.f[21] = ld32((sp0 + 4u));
    c.f[20] = ld32((sp0));
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
}

// FUN_00382AB0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_00382AB0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    c.r[a1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 28u), reg(c, a1));
    c.r[v1].sd[0] = sx(0x40000000u);
    st32((sp0 + 44u), reg(c, a1));
    c.f[2] = reg(c, v1);
    st32((sp0 + 60u), reg(c, a1));
    st32((sp0 + 76u), reg(c, a1));
    c.r[v1].sd[0] = sx(0x41200000u);
    li(c, a1, ld32((reg(c, a0))));
    c.f[0] = reg(c, v1);
    st32((sp0 + 16u), 0u);
    li(c, v1, ld32((reg(c, a0) + 4u)));
    st32((sp0 + 20u), 0u);
    st32((sp0 + 24u), 0u);
    st32((sp0 + 32u), 0u);
    c.f[1] = ld32((reg(c, a1) + 632u));
    st32((sp0 + 36u), 0u);
    c.f[4] = ld32((reg(c, a1) + 628u));
    st32((sp0 + 40u), 0u);
    ld128((reg(c, a1) + 496u) & ~15u, c.r[a0]);
    st32((sp0 + 48u), 0u);
    st32((sp0 + 52u), 0u);
    st32((sp0 + 56u), 0u);
    c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[2]);
    st128((sp0 + 16u) & ~15u, c.r[a0]);
    st128((sp0 + 32u) & ~15u, c.r[a0]);
    st128((sp0 + 48u) & ~15u, c.r[a0]);
    c.f[2] = fp::ee::div(c.fcr31, c.f[4], c.f[2]);
    c.f[6] = ld32((sp0 + 24u));
    c.f[5] = ld32((sp0 + 36u));
    c.f[3] = ld32((sp0 + 48u));
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[6]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[5], c.f[1]);
    st32((sp0 + 64u), c.f[2]);
    st32((sp0 + 68u), c.f[1]);
    st32((sp0 + 72u), c.f[0]);
    ld128((sp0 + 64u) & ~15u, c.r[a0]);
    st128((reg(c, v1) + 96u) & ~15u, c.r[a0]);
    c.budget -= 42;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
}

// FUN_00382BC0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 13EE30, 14C5C0, 15F010, 15F020, 15F030, 15F040, 382AB0, 3B1CC0; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00382BC0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    li(c, a0, ld32((reg(c, a0))));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 200u)));
    c.budget -= 9;
    VCALL(0x00382BE4u);
    li(c, v0, ld32((reg(c, s0))));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, v0) + 12u))); CALL(0x0013EE30u, 0x00382BF0u);
    li(c, v1, 0u + 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        c.r[v0].sd[0] = sx(0xC2200000u);
        c.r[v1].sd[0] = sx(0x3F800000u);
        c.f[4] = reg(c, v0);
        li(c, a0, ld32((reg(c, s0))));
        st32((sp0 + 32u), 0u);
        li(c, a1, sp0 + 48u);
        c.r[v0].sd[0] = sx(0xC1600000u);
        st32((sp0 + 36u), 0u);
        c.f[2] = reg(c, v0);
        st32((sp0 + 40u), 0u);
        st32((sp0 + 44u), reg(c, v1));
        c.r[v0].sd[0] = sx(0xC1200000u);
        c.f[0] = reg(c, v0);
        ld128((reg(c, a0) + 32u) & ~15u, c.r[v0]);
        st128((sp0 + 32u) & ~15u, c.r[v0]);
        c.f[5] = ld32((sp0 + 32u));
        st32((sp0 + 60u), reg(c, v1));
        c.f[3] = ld32((sp0 + 36u));
        c.f[1] = ld32((sp0 + 40u));
        c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
        c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        st32((sp0 + 48u), c.f[4]);
        st32((sp0 + 52u), c.f[2]);
        st32((sp0 + 56u), c.f[0]);
        li(c, v0, ld32((reg(c, s0))));
        c.budget -= 28;
        li(c, a0, reg(c, v0) + 464u); CALL(0x0014C5C0u, 0x00382C8Cu);
        li(c, v1, ld32((reg(c, s0))));
        c.r[v0].sd[0] = sx(0x42A00000u);
        c.f[1] = reg(c, v0);
        c.r[v0].sd[0] = sx(0x41E00000u);
        c.f[0] = reg(c, v0);
        c.f[2] = ld32((reg(c, v1) + 164u));
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
        st32((reg(c, v1) + 628u), c.f[1]);
        li(c, v0, ld32((reg(c, s0))));
        c.f[1] = ld32((reg(c, v0) + 168u));
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        st32((reg(c, v0) + 632u), c.f[0]);
        li(c, v0, ld32((reg(c, s0))));
        c.f[12] = ld32((reg(c, v0) + 192u));
        c.budget -= 16;
        li(c, a0, reg(c, v0) + 656u); CALL(0x0015F040u, 0x00382CCCu);
        li(c, v0, ld32((reg(c, s0))));
        c.f[12] = ld32((reg(c, v0) + 196u));
        c.budget -= 4;
        li(c, a0, reg(c, v0) + 656u); CALL(0x0015F030u, 0x00382CDCu);
        li(c, v0, ld32((reg(c, s0))));
        c.f[12] = ld32((reg(c, v0) + 200u));
        c.budget -= 4;
        li(c, a0, reg(c, v0) + 656u); CALL(0x0015F020u, 0x00382CECu);
        li(c, v0, ld32((reg(c, s0))));
        c.f[12] = ld32((reg(c, v0) + 204u));
        c.budget -= 4;
        li(c, a0, reg(c, v0) + 656u); CALL(0x0015F010u, 0x00382CFCu);
        li(c, v0, ld32((reg(c, s0))));
        li(c, t9, ld32((reg(c, v0) + 472u)));
        li(c, t9, ld32((reg(c, t9) + 36u)));
        c.budget -= 5;
        li(c, a0, reg(c, v0) + 464u); VCALL(0x00382D10u);
        c.budget -= 2;
        c.r[v0].sd[0] = sx(0x3F800000u);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00382C00u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.budget -= 1;
    }
    c.f[12] = reg(c, v0);
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s0) + 4u))); CALL(0x003B1CC0u, 0x00382C0Cu);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00382AB0u, 0x00382C14u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
}

// FUN_00393420: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 1363C0, 140910, 140920, 153FE0, 154110, 154CD0, 154D40, 25CB70, 331E70, 3322B0; 5 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00393420(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    st64((sp0 + 80u), c.r[ra].d[0]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    li(c, t9, ld32((reg(c, s2) + 1224u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 12;
    li(c, a0, reg(c, s2) + 1208u); VCALL(0x00393450u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 80u));
        ld128((sp0 + 64u) & ~15u, c.r[s4]);
        ld128((sp0 + 48u) & ~15u, c.r[s3]);
        ld128((sp0 + 32u) & ~15u, c.r[s2]);
        ld128((sp0 + 16u) & ~15u, c.r[s1]);
        ld128((sp0) & ~15u, c.r[s0]);
        c.budget -= 7;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
    }
    li(c, t9, ld32((reg(c, s2) + 1224u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 4;
    li(c, a0, reg(c, s2) + 1208u); VCALL(0x00393470u);
    c.budget -= 2;
    li(c, a0, 0u + 4u); CALL(0x00100590u, 0x00393478u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, ld32((reg(c, s2) + 1228u)));
        li(c, a0, ld32((reg(c, s2) + 1232u)));
        li(c, v1, ld32((reg(c, v1))));
        li(c, v1, reg(c, a0) + reg(c, v1));
        c.budget -= 6;
        st32((reg(c, v0)), reg(c, v1));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00393480u | kUnwind; return true; }
    }
    st32((reg(c, s2) + 1256u), reg(c, v0));
    c.r[v0].d[0] = ld8((reg(c, s2) + 1290u));
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, ld32((reg(c, s2) + 1252u))); CALL(0x00140910u, 0x00393618u);
        st32((reg(c, s2) + 1264u), reg(c, v0));
        c.r[s3].d[0] = ld16((reg(c, gp) - 28960u));
        li(c, s1, ld32((reg(c, s2) + 1256u)));
        c.budget -= 5;
        li(c, a0, sp0 + 96u); CALL(0x00154D40u, 0x0039362Cu);
        c.r[v0].sd[0] = sx(0x004C0000u);
        li(c, s0, sp0 + 112u);
        li(c, v0, reg(c, v0) - 22960u);
        st32((sp0 + 116u), 0u);
        st32((sp0 + 120u), 0u);
        st32((reg(c, s0)), reg(c, v0));
        st32((sp0 + 124u), 0u);
        st16((sp0 + 128u), static_cast<std::uint16_t>(0u));
        st16((sp0 + 130u), static_cast<std::uint16_t>(0u));
        li(c, a1, ld32((reg(c, s1))));
        c.budget -= 12;
        li(c, a0, sp0 + 96u); CALL(0x00153FE0u, 0x0039365Cu);
        li(c, v1, ld32((sp0 + 116u)));
        c.r[v0].d[0] = c.r[s3].d[0] & 65535ull;
        li(c, a0, reg(c, v0) << 2);
        li(c, v0, ld32((sp0 + 120u)));
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, ld32((reg(c, v1))));
        c.budget -= 8;
        li(c, s1, reg(c, v0) + reg(c, v1));
        c.r[v0].sd[0] = sx(0x004C0000u);
        li(c, a0, sp0 + 96u);
        li(c, v0, reg(c, v0) - 22960u);
        c.budget -= 5;
        st32((reg(c, s0)), reg(c, v0)); CALL(0x00154110u, 0x003936B4u);
        li(c, a0, sp0 + 96u);
        c.budget -= 3;
        c.r[a1].d[0] = 0ull + 0ull; CALL(0x00154CD0u, 0x003936C0u);
        c.budget -= 2;
        li(c, a0, ld32((reg(c, s2) + 1252u)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0039367Cu | kUnwind; return true; }
    } else {
        c.budget -= 2;
        li(c, a0, 0u + 976u); CALL(0x00100590u, 0x00393498u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
            if (!t) {
                c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                c.budget -= 3;
                li(c, a1, 0u + 1u); CALL(0x003322B0u, 0x003934ACu);
            }
        }
        st32((reg(c, s2) + 1252u), reg(c, s0));
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 204u), reg(c, v0));
        c.r[v0].sd[0] = sx(0x00480000u);
        st32((sp0 + 192u), 0u);
        ld128((reg(c, v0) - 28320u) & ~15u, c.r[v1]);
        st32((sp0 + 196u), 0u);
        st32((sp0 + 200u), 0u);
        c.r[v0].sd[0] = sx(0x00480000u);
        st128((sp0 + 192u) & ~15u, c.r[v1]);
        c.f[1] = ld32((reg(c, v0) - 28368u));
        c.r[v0].sd[0] = sx(0x00480000u);
        c.f[0] = ld32((reg(c, v0) - 28364u));
        st32((sp0 + 216u), c.f[1]);
        c.budget -= 16;
        st32((sp0 + 220u), c.f[0]); CALL(0x001363C0u, 0x003934ECu);
        li(c, s1, ld32((reg(c, v0))));
        c.r[s4].d[0] = ld16((reg(c, gp) - 28960u));
        li(c, s3, ld32((reg(c, s2) + 1256u)));
        c.budget -= 5;
        li(c, a0, sp0 + 144u); CALL(0x00154D40u, 0x00393500u);
        c.r[v0].sd[0] = sx(0x004C0000u);
        li(c, s0, sp0 + 160u);
        li(c, v0, reg(c, v0) - 22960u);
        st32((sp0 + 164u), 0u);
        st32((sp0 + 168u), 0u);
        st32((reg(c, s0)), reg(c, v0));
        st32((sp0 + 172u), 0u);
        st16((sp0 + 176u), static_cast<std::uint16_t>(0u));
        st16((sp0 + 178u), static_cast<std::uint16_t>(0u));
        li(c, a1, ld32((reg(c, s3))));
        c.budget -= 12;
        li(c, a0, sp0 + 144u); CALL(0x00153FE0u, 0x00393530u);
        li(c, v1, ld32((sp0 + 164u)));
        c.r[v0].d[0] = c.r[s4].d[0] & 65535ull;
        li(c, a0, reg(c, v0) << 2);
        li(c, v0, ld32((sp0 + 168u)));
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, ld32((reg(c, v1))));
        c.budget -= 8;
        li(c, s3, reg(c, v0) + reg(c, v1));
        c.r[v0].sd[0] = sx(0x004C0000u);
        li(c, a0, sp0 + 144u);
        li(c, v0, reg(c, v0) - 22960u);
        c.budget -= 5;
        st32((reg(c, s0)), reg(c, v0)); CALL(0x00154110u, 0x003935FCu);
        li(c, a0, sp0 + 144u);
        c.budget -= 3;
        c.r[a1].d[0] = 0ull + 0ull; CALL(0x00154CD0u, 0x00393608u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00393550u | kUnwind; return true; }
        c.budget -= 2;
        c.r[a1].d[0] = 0ull + 0ull; CALL(0x0025CB70u, 0x00393558u);
        li(c, a0, ld32((reg(c, s2) + 1252u)));
        c.r[t0].d[0] = c.r[v0].d[0] + 0ull;
        c.r[t1].d[0] = c.r[s3].d[0] + 0ull;
        li(c, a1, sp0 + 192u);
        li(c, a2, sp0 + 216u);
        li(c, a3, 0u + 1u);
        c.budget -= 8;
        c.r[t2].d[0] = 0ull + 0ull; CALL(0x00331E70u, 0x00393578u);
        li(c, a0, ld32((reg(c, s2) + 1252u)));
        li(c, t9, ld32((reg(c, a0) + 768u)));
        li(c, t9, ld32((reg(c, t9) + 188u)));
        c.budget -= 5;
        li(c, a1, reg(c, s2) + 1288u); VCALL(0x0039358Cu);
        c.budget -= 2;
        CALL(0x001363C0u, 0x00393594u);
        li(c, a1, ld32((reg(c, v0) + 8u)));
        c.budget -= 3;
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, reg(c, a1) + 672u);
            c.budget -= 1;
        }
        li(c, a0, ld32((reg(c, s2) + 1252u)));
        li(c, t9, ld32((reg(c, a0) + 768u)));
        li(c, t9, ld32((reg(c, t9) + 172u)));
        c.budget -= 5;
        VCALL(0x003935B8u);
        li(c, a0, ld32((reg(c, s2) + 1252u)));
        c.budget -= 1;
        li(c, a1, 0u + 78u);
        li(c, v1, 0u + 1u);
        st32((reg(c, a0) + 776u), reg(c, a1));
        c.budget -= 5;
        st16((reg(c, s2)), static_cast<std::uint16_t>(reg(c, v1)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00393458u | kUnwind; return true; }
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 80u));
        ld128((sp0 + 64u) & ~15u, c.r[s4]);
        ld128((sp0 + 48u) & ~15u, c.r[s3]);
        ld128((sp0 + 32u) & ~15u, c.r[s2]);
        ld128((sp0 + 16u) & ~15u, c.r[s1]);
        ld128((sp0) & ~15u, c.r[s0]);
        c.budget -= 7;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    c.r[a1].d[0] = c.r[s1].d[0] + 0ull; CALL(0x00140920u, 0x00393684u);
    li(c, a0, ld32((reg(c, s2) + 1252u)));
    li(c, t9, ld32((reg(c, a0) + 768u)));
    li(c, t9, ld32((reg(c, t9) + 188u)));
    c.budget -= 5;
    li(c, a1, reg(c, s2) + 1288u); VCALL(0x00393698u);
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s2) + 1252u)));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x003935BCu | kUnwind; return true; }
    li(c, a1, 0u + 78u);
    li(c, v1, 0u + 1u);
    st32((reg(c, a0) + 776u), reg(c, a1));
    c.budget -= 5;
    st16((reg(c, s2)), static_cast<std::uint16_t>(reg(c, v1)));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00393458u | kUnwind; return true; }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
}

// FUN_003957A0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 2B5760. Evidencia: traduccion. Confianza: baja.
bool save_data_collection_percent_003957A0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0] + 0ull;
    c.budget -= 9;
    c.r[s0].d[0] = 0ull + 0ull; CALL(0x002B5760u, 0x003957C4u);
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].sd[0] = sx(0x00480000u);
        c.budget -= 3;
        li(c, v0, reg(c, v0) - 16448u);
    } else {
        c.r[v0].sd[0] = sx(0x00480000u);
        li(c, v0, reg(c, v0) - 16432u);
        c.budget -= 2;
    }
    c.r[v1].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 28580u)));
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.r[v1].sd[0] = sx(0x00400000u);
        li(c, a0, reg(c, s2) + 56u);
        st32((reg(c, v1) + 32320u), reg(c, s2));
        li(c, a1, reg(c, s2) + 115u);
        c.r[v1].sd[0] = sx(0x00400000u);
        st32((reg(c, v1) + 32328u), reg(c, a0));
        c.r[v1].sd[0] = sx(0x00400000u);
        li(c, a0, reg(c, s2) + 241u);
        st32((reg(c, v1) + 32336u), reg(c, a1));
        c.r[v1].sd[0] = sx(0x00400000u);
        li(c, a1, reg(c, s2) + 281u);
        st32((reg(c, v1) + 32344u), reg(c, a0));
        c.r[v1].sd[0] = sx(0x00400000u);
        li(c, a0, reg(c, s2) + 324u);
        st32((reg(c, v1) + 32352u), reg(c, a1));
        c.r[v1].sd[0] = sx(0x00400000u);
        st32((reg(c, v1) + 32360u), reg(c, a0));
        li(c, v1, 0u + 1u);
        c.budget -= 20;
        st8((reg(c, gp) - 28580u), static_cast<std::uint8_t>(reg(c, v1)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x003957F0u | kUnwind; return true; }
    }
    c.r[v1].sd[0] = sx(0x00400000u);
    li(c, a3, sp0 + 64u);
    ld128((reg(c, v1) + 32320u) & ~15u, c.r[a1]);
    c.r[t2].d[0] = 0ull + 0ull;
    c.r[t1].d[0] = 0ull + 0ull;
    c.r[v1].sd[0] = sx(0x00400000u);
    st128((sp0 + 64u) & ~15u, c.r[a1]);
    ld128((reg(c, v1) + 32336u) & ~15u, c.r[a0]);
    c.r[v1].sd[0] = sx(0x00400000u);
    st128((sp0 + 80u) & ~15u, c.r[a0]);
    ld128((reg(c, v1) + 32352u) & ~15u, c.r[v1]);
    st128((sp0 + 96u) & ~15u, c.r[v1]);
    c.budget -= 12;
    { bool again;
    do {
        c.r[a0].d[0] = ld16((reg(c, v0)));
        li(c, a2, ld32((reg(c, a3))));
        li(c, a1, ld32((reg(c, a3) + 4u)));
        li(c, v1, reg(c, s0) + reg(c, a0));
        c.budget -= 6;
        { const bool t = c.r[a0].sd[0] <= 0; c.r[s0].d[0] = c.r[v1].d[0] & 65535ull;
            if (!t) {
                c.r[at].d[0] = 0ull < c.r[a1].d[0] ? 1ull : 0ull;
                c.budget -= 3;
                { const bool t = c.r[at].d[0] == 0ull; c.r[t0].d[0] = 0ull + 0ull;
                    if (!t) {
                        { bool again;
                        do {
                            li(c, v1, reg(c, a2) + reg(c, t0));
                            c.r[a0].d[0] = ld8((reg(c, v1)));
                            c.r[v1].d[0] = c.r[a0].d[0] & 1ull;
                            c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
                            c.budget -= 6;
                            if (c.r[v1].d[0] == 0ull) {
                                c.budget -= 2;
                                li(c, t2, reg(c, t2) + 1u);
                            } else {
                                c.budget -= 2;
                                { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_00395880; } }
                                c.r[v1].d[0] = c.r[a0].d[0] & 2ull;
                                c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
                                c.budget -= 4;
                                { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_00395880; } }
                                li(c, t2, reg(c, t2) + 1u);
                                c.budget -= 1;
                            }
L_00395880:;
                            li(c, t0, reg(c, t0) + 1u);
                            c.r[v1].d[0] = c.r[t0].d[0] < c.r[a1].d[0] ? 1ull : 0ull;
                            c.budget -= 4;
                            again = c.r[v1].d[0] != 0ull;
                            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00395844u | kUnwind; return true; } }
                        } while (again); }
                    }
                }
            }
        }
        li(c, t1, reg(c, t1) + 1u);
        li(c, a3, reg(c, a3) + 8u);
        c.r[v1].d[0] = c.r[t1].sd[0] < 6ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v1].d[0] != 0ull; li(c, v0, reg(c, v0) + 2u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00395820u | kUnwind; return true; } }
    } while (again); }
    li(c, v0, reg(c, t2) << 2);
    li(c, v1, reg(c, v0) + reg(c, t2));
    li(c, v0, reg(c, v1) << 2);
    li(c, v0, reg(c, v1) + reg(c, v0));
    li(c, v0, reg(c, v0) << 2);
    c.budget -= 7;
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
    c.budget -= 2;
    if (c.r[s0].sd[0] >= 0) {
        c.f[0] = reg(c, s0);
        c.budget -= 3;
        c.f[0] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, s0) >> 1);
        c.r[v0].d[0] = c.r[s0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        c.budget -= 7;
    }
    c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 9;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 6;
        if (!(!(c.fcr31 & kFpuCondition))) {
            c.f[1] = c.f[0];
            c.budget -= 1;
        }
    }
    c.r[v0].sd[0] = sx(0x4F000000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 6;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[1]);
        li(c, v0, c.f[0]);
        c.budget -= 4;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.r[v1].sd[0] = sx(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v0, c.f[0]);
        c.r[v0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
        c.budget -= 6;
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 112u);  c.pc = to; return true; }
}

// FUN_00395A80: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 3953D0, 395A10. Evidencia: traduccion. Confianza: baja.
bool vec_func_00395A80(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[v0].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 28580u)));
    c.budget -= 6;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (t) {
            c.r[v0].sd[0] = sx(0x00400000u);
            st32((reg(c, v0) + 32320u), reg(c, s0));
            li(c, a0, reg(c, s0) + 56u);
            c.r[v0].sd[0] = sx(0x00400000u);
            li(c, v1, reg(c, s0) + 115u);
            st32((reg(c, v0) + 32328u), reg(c, a0));
            c.r[v0].sd[0] = sx(0x00400000u);
            li(c, a0, reg(c, s0) + 241u);
            st32((reg(c, v0) + 32336u), reg(c, v1));
            c.r[v0].sd[0] = sx(0x00400000u);
            li(c, v1, reg(c, s0) + 281u);
            st32((reg(c, v0) + 32344u), reg(c, a0));
            c.r[v0].sd[0] = sx(0x00400000u);
            li(c, a0, reg(c, s0) + 324u);
            st32((reg(c, v0) + 32352u), reg(c, v1));
            c.r[v0].sd[0] = sx(0x00400000u);
            li(c, v1, 0u + 1u);
            st32((reg(c, v0) + 32360u), reg(c, a0));
            c.budget -= 20;
            st8((reg(c, gp) - 28580u), static_cast<std::uint8_t>(reg(c, v1)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00395A98u | kUnwind; return true; }
        }
    }
    c.r[v0].sd[0] = sx(0x00400000u);
    li(c, a3, sp0 + 32u);
    ld128((reg(c, v0) + 32320u) & ~15u, c.r[a0]);
    c.r[t1].d[0] = 0ull + 0ull;
    c.r[v0].sd[0] = sx(0x00400000u);
    st128((sp0 + 32u) & ~15u, c.r[a0]);
    ld128((reg(c, v0) + 32336u) & ~15u, c.r[v1]);
    c.r[v0].sd[0] = sx(0x00400000u);
    st128((sp0 + 48u) & ~15u, c.r[v1]);
    ld128((reg(c, v0) + 32352u) & ~15u, c.r[v0]);
    st128((sp0 + 64u) & ~15u, c.r[v0]);
    c.budget -= 11;
    { bool again;
    do {
        li(c, a1, ld32((reg(c, a3) + 4u)));
        li(c, a2, ld32((reg(c, a3))));
        c.r[at].d[0] = 0ull < c.r[a1].d[0] ? 1ull : 0ull;
        c.budget -= 5;
        { const bool t = c.r[at].d[0] == 0ull; c.r[t0].d[0] = 0ull + 0ull;
            if (!t) {
                { bool again;
                do {
                    li(c, a0, reg(c, a2) + reg(c, t0));
                    st8((reg(c, a0)), static_cast<std::uint8_t>(0u));
                    li(c, t0, reg(c, t0) + 1u);
                    c.r[v1].d[0] = ld8((reg(c, a0)));
                    c.r[v0].d[0] = c.r[t0].d[0] < c.r[a1].d[0] ? 1ull : 0ull;
                    c.r[v1].d[0] = c.r[v1].d[0] | 1ull;
                    c.budget -= 8;
                    again = c.r[v0].d[0] != 0ull; st8((reg(c, a0)), static_cast<std::uint8_t>(reg(c, v1)));
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00395AD8u | kUnwind; return true; } }
                } while (again); }
                c.budget -= 2;
                li(c, t1, reg(c, t1) + 1u);
            } else {
                li(c, t1, reg(c, t1) + 1u);
                c.budget -= 1;
            }
        }
        c.r[v0].d[0] = c.r[t1].sd[0] < 6ll ? 1ull : 0ull;
        c.budget -= 3;
        again = c.r[v0].d[0] != 0ull; li(c, a3, reg(c, a3) + 8u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00395AC4u | kUnwind; return true; } }
    } while (again); }
    c.r[v0].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 28580u)));
    c.r[a1].sd[0] = sx(0x00520000u);
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] == 0ull; li(c, a1, reg(c, a1) + 31740u);
        if (t) {
            c.r[v0].sd[0] = sx(0x00400000u);
            li(c, v1, reg(c, a1) + 56u);
            st32((reg(c, v0) + 32320u), reg(c, a1));
            li(c, a0, reg(c, a1) + 115u);
            c.r[v0].sd[0] = sx(0x00400000u);
            st32((reg(c, v0) + 32328u), reg(c, v1));
            c.r[v0].sd[0] = sx(0x00400000u);
            li(c, v1, reg(c, a1) + 241u);
            st32((reg(c, v0) + 32336u), reg(c, a0));
            c.r[v0].sd[0] = sx(0x00400000u);
            li(c, a0, reg(c, a1) + 281u);
            st32((reg(c, v0) + 32344u), reg(c, v1));
            c.r[v0].sd[0] = sx(0x00400000u);
            li(c, v1, reg(c, a1) + 324u);
            st32((reg(c, v0) + 32352u), reg(c, a0));
            c.r[v0].sd[0] = sx(0x00400000u);
            st32((reg(c, v0) + 32360u), reg(c, v1));
            li(c, v0, 0u + 1u);
            c.budget -= 20;
            st8((reg(c, gp) - 28580u), static_cast<std::uint8_t>(reg(c, v0)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00395B70u | kUnwind; return true; }
        }
    }
    c.r[v1].sd[0] = sx(0x00400000u);
    c.r[v0].sd[0] = sx(0x00400000u);
    c.f[1] = ld32((reg(c, v1) + 32344u));
    c.r[a0].sd[0] = sx(0x00520000u);
    c.f[0] = ld32((reg(c, v0) + 32348u));
    li(c, a0, reg(c, a0) + 31740u);
    li(c, a1, 0u + 3u);
    li(c, a2, 0u + 1u);
    st32((sp0 + 88u), c.f[1]);
    li(c, v1, ld32((sp0 + 88u)));
    st32((sp0 + 92u), c.f[0]);
    c.r[v0].d[0] = ld8((reg(c, v1)));
    c.r[v0].d[0] = c.r[v0].d[0] | 2ull;
    c.budget -= 15;
    st8((reg(c, v1)), static_cast<std::uint8_t>(reg(c, v0))); CALL(0x003953D0u, 0x00395BACu);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00395A10u, 0x00395BB4u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
}

// FUN_003AEB50: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14C5C0; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_003AEB50(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    li(c, v1, ld32((reg(c, a0) + 8u)));
    c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
    c.budget -= 12;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s1].d[0] = 0ull + 0ull;
        if (t) {
            c.r[s0].d[0] = 0ull + 0ull;
            c.budget -= 1;
            { bool again;
            do {
                li(c, v0, ld32((reg(c, s3) + 16u)));
                c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
                c.budget -= 4;
                li(c, a0, reg(c, v0) + reg(c, s0)); CALL(0x0014C5C0u, 0x003AEBA0u);
                li(c, v0, ld32((reg(c, s3) + 16u)));
                li(c, a0, reg(c, v0) + reg(c, s0));
                li(c, t9, ld32((reg(c, a0) + 8u)));
                li(c, t9, ld32((reg(c, t9) + 36u)));
                c.budget -= 6;
                VCALL(0x003AEBB8u);
                li(c, v1, ld32((reg(c, s3) + 8u)));
                li(c, s1, reg(c, s1) + 1u);
                c.r[v1].d[0] = c.r[s1].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 464u);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003AEB90u | kUnwind; return true; } }
            } while (again); }
            c.budget -= 2;
            ld128((reg(c, s2)) & ~15u, c.r[v1]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x003AEB84u | kUnwind; return true; }
        } else {
            ld128((reg(c, s2)) & ~15u, c.r[v1]);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    st128((reg(c, s3) + 32u) & ~15u, c.r[v1]);
    c.r[ra].d[0] = ld64((sp0 + 64u));
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
}

// FUN_003AF1D0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 1022A0, 14BFF0, 14C6E0. Evidencia: traduccion. Confianza: baja.
bool vec_func_003AF1D0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = 0ull + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    st32((reg(c, a0) + 8u), reg(c, a1));
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    st32((reg(c, a0)), reg(c, a2));
    li(c, s1, ld32((reg(c, a0) + 8u)));
    li(c, v0, reg(c, s1) << 3);
    li(c, v0, reg(c, v0) - reg(c, s1));
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, v0) + reg(c, s1));
    li(c, v0, reg(c, v0) << 4);
    c.budget -= 18;
    li(c, a0, reg(c, v0) + 16u); CALL(0x00100480u, 0x003AF218u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[a1].sd[0] = sx(0x003B0000u);
            c.r[a2].sd[0] = sx(0x003B0000u);
            c.r[t0].d[0] = c.r[s1].d[0] + 0ull;
            li(c, s2, 0u + 1u);
            c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
            li(c, a1, reg(c, a1) - 96u);
            li(c, a2, reg(c, a2) - 368u);
            c.budget -= 9;
            li(c, a3, 0u + 464u); CALL(0x001022A0u, 0x003AF280u);
            c.budget -= 2;
            c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x003AF220u | kUnwind; return true; }
        }
    }
    st32((reg(c, s0) + 16u), reg(c, s3));
    li(c, v1, ld32((reg(c, s0) + 8u)));
    c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s3].d[0] = 0ull + 0ull;
        if (t) {
            c.r[s1].d[0] = 0ull + 0ull;
            c.budget -= 1;
            { bool again;
            do {
                li(c, v1, ld32((reg(c, s0) + 16u)));
                li(c, v0, 0u + 8u);
                li(c, a0, 0u + 32u);
                li(c, s2, reg(c, v1) + reg(c, s1));
                c.budget -= 6;
                st32((reg(c, s2) + 416u), reg(c, v0)); CALL(0x00100480u, 0x003AF2A4u);
                st32((reg(c, s2) + 420u), reg(c, v0));
                li(c, v0, ld32((reg(c, s2) + 416u)));
                c.r[at].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                c.budget -= 5;
                { const bool t = c.r[at].d[0] == 0ull; c.r[a0].d[0] = 0ull + 0ull;
                    if (!t) {
                        c.r[v1].d[0] = 0ull + 0ull;
                        c.budget -= 2;
                        { bool again;
                        do {
                            li(c, v0, ld32((reg(c, s2) + 420u)));
                            li(c, a0, reg(c, a0) + 1u);
                            li(c, v0, reg(c, v0) + reg(c, v1));
                            st32((reg(c, v0)), 0u);
                            li(c, v0, ld32((reg(c, s2) + 416u)));
                            c.r[v0].d[0] = c.r[a0].d[0] < c.r[v0].d[0] ? 1ull : 0ull;
                            c.budget -= 8;
                            again = c.r[v0].d[0] != 0ull; li(c, v1, reg(c, v1) + 4u);
                            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003AF2C0u | kUnwind; return true; } }
                        } while (again); }
                    }
                }
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0014BFF0u, 0x003AF2E8u);
                st32((reg(c, s2) + 432u), 0u);
                li(c, v0, 0u + 1u);
                st8((reg(c, s2) + 429u), static_cast<std::uint8_t>(0u));
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                c.budget -= 6;
                st8((reg(c, s2) + 428u), static_cast<std::uint8_t>(reg(c, v0))); CALL(0x0014C6E0u, 0x003AF300u);
                li(c, v1, ld32((reg(c, s0) + 8u)));
                li(c, s3, reg(c, s3) + 1u);
                c.r[v1].d[0] = c.r[s3].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull; li(c, s1, reg(c, s1) + 464u);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003AF28Cu | kUnwind; return true; } }
            } while (again); }
            c.budget -= 2;
            c.r[v1].sd[0] = sx(0x3F800000u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x003AF238u | kUnwind; return true; }
        } else {
            c.r[v1].sd[0] = sx(0x3F800000u);
            c.budget -= 1;
        }
    }
    st32((sp0 + 80u), 0u);
    st32((sp0 + 92u), reg(c, v1));
    st32((sp0 + 84u), 0u);
    st32((sp0 + 88u), 0u);
    ld128((sp0 + 80u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 32u) & ~15u, c.r[v1]);
    st32((reg(c, s0) + 48u), 0u);
    c.budget -= 9;
    st32((reg(c, s0) + 52u), 0u);
    c.r[ra].d[0] = ld64((sp0 + 64u));
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
}

// FUN_003AF530: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 194720, 194870, 194880, 194890, 223500, 223550, 2238E0, 3AF750, 3B0870. Evidencia: traduccion. Confianza: baja.
bool vec_func_003AF530(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    st64((sp0 + 96u), c.r[ra].d[0]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a3].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[t0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 8u), c.f[22]);
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull;
    st32((sp0 + 4u), c.f[21]);
    li(c, a0, sp0 + 144u);
    c.f[22] = c.f[12];
    c.budget -= 18;
    st32((sp0), c.f[20]); CALL(0x00223550u, 0x003AF578u);
    c.budget -= 2;
    li(c, a0, sp0 + 144u); CALL(0x002238E0u, 0x003AF580u);
    ld128((reg(c, s4)) & ~15u, c.r[v0]);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 128u), 0u);
    li(c, a0, sp0 + 112u);
    st32((sp0 + 132u), 0u);
    st32((sp0 + 136u), 0u);
    st32((sp0 + 140u), reg(c, v1));
    st128((sp0 + 128u) & ~15u, c.r[v0]);
    c.f[2] = ld32((sp0 + 128u));
    st32((sp0 + 124u), reg(c, v1));
    c.f[1] = ld32((sp0 + 132u));
    st32((sp0 + 112u), 0u);
    c.f[0] = ld32((sp0 + 136u));
    st32((sp0 + 116u), 0u);
    st32((sp0 + 120u), 0u);
    st32((sp0 + 160u), c.f[2]);
    st32((sp0 + 164u), c.f[1]);
    st32((sp0 + 168u), c.f[0]);
    ld128((reg(c, s3)) & ~15u, c.r[v0]);
    c.budget -= 21;
    st128((sp0 + 112u) & ~15u, c.r[v0]); CALL(0x00194890u, 0x003AF5D4u);
    c.f[21] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 112u); CALL(0x00194880u, 0x003AF5E0u);
    c.f[20] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 112u); CALL(0x00194870u, 0x003AF5ECu);
    c.f[12] = c.f[21];
    li(c, a0, sp0 + 144u);
    c.f[13] = c.f[20];
    c.f[14] = c.f[0];
    c.budget -= 6;
    c.f[15] = c.f[22]; CALL(0x00194720u, 0x003AF604u);
    li(c, a0, 0u + 112u);
    c.budget -= 3;
    st16((sp0 + 146u), static_cast<std::uint16_t>(reg(c, s2))); CALL(0x00100590u, 0x003AF610u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a2].d[0] = c.r[s0].d[0] + 0ull;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.budget -= 4;
            li(c, a1, sp0 + 144u); CALL(0x003B0870u, 0x003AF628u);
        }
    }
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x003AF750u, 0x003AF634u);
    li(c, a0, sp0 + 144u);
    c.budget -= 3;
    li(c, a1, 0u - 1u); CALL(0x00223500u, 0x003AF640u);
    c.r[ra].d[0] = ld64((sp0 + 96u));
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 11;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
}

// FUN_003B0280: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14C5F0, 15F010; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_003B0280(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x3E4C0000u);
    st64((sp0 + 128u), c.r[ra].d[0]);
    c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
    st128((sp0 + 112u) & ~15u, c.r[s5]);
    c.f[1] = reg(c, v1);
    st128((sp0 + 96u) & ~15u, c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 80u) & ~15u, c.r[s3]);
    st128((sp0 + 64u) & ~15u, c.r[s2]);
    st128((sp0 + 48u) & ~15u, c.r[s1]);
    st128((sp0 + 32u) & ~15u, c.r[s0]);
    li(c, s1, sp0 + 148u);
    st32((sp0 + 20u), c.f[25]);
    li(c, s0, sp0 + 152u);
    st32((sp0 + 16u), c.f[24]);
    st32((sp0 + 12u), c.f[23]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    li(c, a2, ld32((reg(c, a0))));
    li(c, a1, ld32((reg(c, a0) + 24u)));
    ld128((reg(c, a2) + 32u) & ~15u, c.r[v1]);
    c.f[25] = ld32((reg(c, a2) + 164u));
    c.f[24] = ld32((reg(c, a2) + 168u));
    c.budget -= 27;
    { const bool t = c.r[a1].sd[0] < 0; st128((sp0 + 144u) & ~15u, c.r[v1]);
        if (!t) {
            c.f[0] = reg(c, a1);
            c.budget -= 3;
            c.f[0] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, a0, reg(c, a1) >> 1);
            c.r[v1].d[0] = c.r[a1].d[0] & 1ull;
            c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
            c.f[0] = reg(c, a0);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
            c.budget -= 7;
        }
    }
    c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.r[v1].sd[0] = sx(0x3F4C0000u);
    c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
    c.r[at].d[0] = 0ull < c.r[a1].d[0] ? 1ull : 0ull;
    c.r[s4].d[0] = 0ull + 0ull;
    c.f[0] = reg(c, v1);
    c.budget -= 10;
    { const bool t = c.r[at].d[0] == 0ull; c.f[1] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        if (!t) {
            c.r[v0].sd[0] = sx(0x3E4C0000u);
            c.r[s2].d[0] = 0ull + 0ull;
            c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
            c.f[0] = reg(c, v0);
            c.f[20] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 6;
            { bool again;
            do {
                c.f[0] = reg(c, s4);
                li(c, v0, ld32((reg(c, s5) + 16u)));
                c.f[1] = ld32((reg(c, s5) + 32u));
                c.f[2] = fp::cvt_s_w(c.f[0]);
                c.f[0] = 0u;
                c.f[3] = ld32((reg(c, s5) + 48u));
                c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                c.f[4] = ld32((reg(c, s5) + 36u));
                c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[2]);
                c.f[23] = fp::ee::sub(c.fcr31, c.f[4], c.f[1]);
                fpu_compare(c, fp::key(c.f[23]) < fp::key(c.f[0]));
                c.budget -= 13;
                { const bool t = !(c.fcr31 & kFpuCondition); li(c, s3, reg(c, v0) + reg(c, s2));
                    if (!t) {
                        c.f[23] = c.f[0];
                        c.budget -= 1;
                    }
                }
                c.f[7] = fp::ee::div(c.fcr31, c.f[23], c.f[4]);
                c.r[a1].sd[0] = sx(0x3F800000u);
                c.r[v1].sd[0] = sx(0x40000000u);
                c.r[v0].sd[0] = sx(0x3DCC0000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
                c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                c.f[0] = reg(c, a1);
                c.f[6] = 0u;
                c.f[8] = ld32((reg(c, s5) + 40u));
                c.facc = fp::ee::add(c.fcr31, c.f[6], c.f[0]);
                c.f[0] = ld32((reg(c, s0)));
                c.f[5] = reg(c, v1);
                c.f[1] = reg(c, s4);
                c.f[4] = ld32((sp0 + 144u));
                c.f[7] = fp::ee::madd(c.fcr31, c.facc, c.f[8], c.f[7]);
                c.f[22] = fp::ee::mul(c.fcr31, c.f[25], c.f[7]);
                c.f[0] = fp::ee::add(c.fcr31, c.f[5], c.f[0]);
                c.facc = fp::ee::add(c.fcr31, c.f[6], c.f[0]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[22], c.f[25]);
                c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[5]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[4], c.f[0]);
                c.f[21] = fp::ee::mul(c.fcr31, c.f[24], c.f[7]);
                st32((reg(c, s3) + 32u), c.f[0]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[21], c.f[24]);
                c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[5]);
                c.f[3] = ld32((reg(c, s1)));
                c.f[1] = fp::cvt_s_w(c.f[1]);
                c.f[2] = reg(c, v0);
                c.f[12] = fp::ee::msub(c.fcr31, c.facc, c.f[2], c.f[1]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[3], c.f[0]);
                c.budget -= 36;
                st32((reg(c, s3) + 36u), c.f[0]); CALL(0x0014C5F0u, 0x003B041Cu);
                c.f[12] = 0u;
                st32((reg(c, s3) + 164u), c.f[22]);
                fpu_compare(c, fp::key(c.f[12]) == fp::key(c.f[23]));
                c.budget -= 5;
                { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s3) + 168u), c.f[21]);
                    if (!t) {
                        c.f[12] = c.f[20];
                        c.budget -= 1;
                    }
                }
                c.budget -= 2;
                li(c, a0, reg(c, s3) + 192u); CALL(0x0015F010u, 0x003B043Cu);
                li(c, t9, ld32((reg(c, s3) + 8u)));
                li(c, t9, ld32((reg(c, t9) + 36u)));
                c.budget -= 4;
                c.r[a0].d[0] = c.r[s3].d[0] + 0ull; VCALL(0x003B044Cu);
                li(c, v1, ld32((reg(c, s5) + 24u)));
                li(c, s4, reg(c, s4) + 1u);
                c.r[v1].d[0] = c.r[s4].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull; li(c, s2, reg(c, s2) + 384u);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003B0354u | kUnwind; return true; } }
            } while (again); }
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 128u));
    c.f[25] = ld32((sp0 + 20u));
    ld128((sp0 + 112u) & ~15u, c.r[s5]);
    c.f[24] = ld32((sp0 + 16u));
    ld128((sp0 + 96u) & ~15u, c.r[s4]);
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 80u) & ~15u, c.r[s3]);
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 64u) & ~15u, c.r[s2]);
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 48u) & ~15u, c.r[s1]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s0]);
    c.budget -= 15;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 160u);  c.pc = to; return true; }
}

// FUN_003B0870: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_003B0870(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x004D0000u);
    c.r[v1].sd[0] = sx(0x004D0000u);
    li(c, v0, reg(c, v0) + 2592u);
    li(c, v1, reg(c, v1) + 2656u);
    st32((reg(c, a0) + 12u), reg(c, v0));
    c.r[a3].sd[0] = sx(0x3F800000u);
    st32((reg(c, a0)), 0u);
    c.r[v0].d[0] = c.r[a0].d[0] + 0ull;
    st8((reg(c, a0) + 4u), static_cast<std::uint8_t>(0u));
    st32((reg(c, a0) + 8u), 0u);
    st32((reg(c, a0) + 12u), reg(c, v1));
    c.r[v1].d[0] = ld8((reg(c, a1)));
    st8((reg(c, a0) + 16u), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a1) + 2u)));
    st16((reg(c, a0) + 18u), static_cast<std::uint16_t>(reg(c, v1)));
    st32((reg(c, a0) + 32u), 0u);
    st32((reg(c, a0) + 36u), 0u);
    st32((reg(c, a0) + 40u), 0u);
    st32((reg(c, a0) + 44u), reg(c, a3));
    ld128((reg(c, a1) + 16u) & ~15u, c.r[v1]);
    st128((reg(c, a0) + 32u) & ~15u, c.r[v1]);
    st32((reg(c, a0) + 48u), 0u);
    st32((reg(c, a0) + 52u), 0u);
    st32((reg(c, a0) + 56u), 0u);
    st32((reg(c, a0) + 60u), reg(c, a3));
    ld128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a0) + 48u) & ~15u, c.r[v1]);
    c.f[0] = ld32((reg(c, a1) + 48u));
    st32((reg(c, a0) + 64u), c.f[0]);
    c.f[0] = ld32((reg(c, a1) + 52u));
    st32((reg(c, a0) + 68u), c.f[0]);
    c.f[2] = ld32((reg(c, a1) + 56u));
    c.f[1] = ld32((reg(c, a1) + 60u));
    c.f[0] = ld32((reg(c, a1) + 64u));
    st32((reg(c, a0) + 72u), c.f[2]);
    st32((reg(c, a0) + 76u), c.f[1]);
    st32((reg(c, a0) + 80u), c.f[0]);
    st32((reg(c, a0) + 96u), reg(c, a2));
    c.budget -= 40;
    { const std::uint32_t to = reg(c, ra); st8((reg(c, a0) + 100u), static_cast<std::uint8_t>(0u));  c.pc = to; return true; }
}

// FUN_003B1260: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14C5C0, 14C6E0, 15F010; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_003B1260(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    li(c, t9, ld32((reg(c, a1) + 8u)));
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull;
    li(c, t9, ld32((reg(c, t9) + 20u)));
    c.budget -= 10;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x003B1288u);
    li(c, v1, ld32((reg(c, s1))));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    li(c, a1, sp0 + 48u);
    li(c, v1, ld32((reg(c, v1) + 160u)));
    st32((reg(c, s0) + 160u), reg(c, v1));
    li(c, v1, ld32((reg(c, s1))));
    st32((sp0 + 60u), reg(c, v0));
    st32((sp0 + 48u), 0u);
    st32((sp0 + 52u), 0u);
    st32((sp0 + 56u), 0u);
    ld128((reg(c, v1) + 32u) & ~15u, c.r[v0]);
    c.budget -= 14;
    st128((sp0 + 48u) & ~15u, c.r[v0]); CALL(0x0014C5C0u, 0x003B12C0u);
    li(c, v0, ld32((reg(c, s1))));
    c.f[12] = ld32((reg(c, v0) + 204u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 192u); CALL(0x0015F010u, 0x003B12D0u);
    li(c, v0, ld32((reg(c, s1))));
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.f[0] = ld32((reg(c, v0) + 164u));
    st32((reg(c, s0) + 164u), c.f[0]);
    li(c, v0, ld32((reg(c, s1))));
    c.f[0] = ld32((reg(c, v0) + 168u));
    st32((reg(c, s0) + 168u), c.f[0]);
    li(c, v0, ld32((reg(c, s1))));
    c.f[0] = ld32((reg(c, v0) + 172u));
    st32((reg(c, s0) + 172u), c.f[0]);
    li(c, v0, ld32((reg(c, s1))));
    c.f[0] = ld32((reg(c, v0) + 176u));
    st32((reg(c, s0) + 176u), c.f[0]);
    li(c, v0, ld32((reg(c, s1))));
    c.f[0] = ld32((reg(c, v0) + 180u));
    st32((reg(c, s0) + 180u), c.f[0]);
    li(c, v0, ld32((reg(c, s1))));
    c.f[0] = ld32((reg(c, v0) + 184u));
    c.budget -= 20;
    st32((reg(c, s0) + 184u), c.f[0]); CALL(0x0014C6E0u, 0x003B1320u);
    li(c, v0, ld32((reg(c, s1))));
    li(c, a1, ld32((reg(c, v0) + 424u)));
    c.budget -= 4;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    li(c, t9, ld32((reg(c, s0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 112u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x003B1344u);
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
}

// FUN_003B1890: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_003B1890(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    ld128((reg(c, a1)) & ~15u, c.r[v1]);
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); st128((reg(c, a0) + 16u) & ~15u, c.r[v1]);  c.pc = to; return true; }
}

// FUN_003B2110: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_003B2110(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 16u); sp0 = reg(c, sp);
    c.r[v1].d[0] = ld8((reg(c, a0) + 64u));
    c.budget -= 4;
    if (c.r[v1].d[0] == 0ull) {
        c.budget -= 2;
        if (c.r[a1].d[0] != 0ull) {
            li(c, v1, 0u + 4u);
            st32((sp0 + 8u), 0u);
            st32((reg(c, a0) + 32u), reg(c, v1));
            c.f[1] = ld32((reg(c, a0) + 84u));
            c.r[v1].sd[0] = sx(0x40000000u);
            c.f[0] = ld32((reg(c, a0) + 80u));
            c.f[2] = reg(c, v1);
            c.r[v1].sd[0] = sx(0x3F800000u);
            st32((sp0 + 12u), reg(c, v1));
            c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[2]);
            c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[2]);
            c.f[1] = c.f[1] ^ fp::kSign;
            c.f[0] = c.f[0] ^ fp::kSign;
            st32((sp0 + 4u), c.f[1]);
            st32((sp0), c.f[0]);
            ld128((sp0) & ~15u, c.r[v1]);
            st128((reg(c, a0) + 48u) & ~15u, c.r[v1]);
            st32((reg(c, a0) + 68u), 0u);
            c.budget -= 18;
        }
    }
    st8((reg(c, a0) + 64u), static_cast<std::uint8_t>(reg(c, a1)));
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 16u);  c.pc = to; return true; }
}

// FUN_003B2180: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 14C710, 14CD50, 14D5C0; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_003B2180(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 128u); sp0 = reg(c, sp);
    st64((sp0 + 96u), c.r[ra].d[0]);
    c.f[1] = ld32((reg(c, a3)));
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    c.f[0] = ld32((reg(c, a3) + 4u));
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a2].d[0] + 0ull;
    st32((reg(c, a0) + 80u), c.f[1]);
    st32((reg(c, a0) + 84u), c.f[0]);
    c.budget -= 17;
    li(c, a0, 0u + 64u); CALL(0x00100590u, 0x003B21C4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0014D5C0u, 0x003B21D4u);
        }
    }
    st32((reg(c, s4) + 20u), reg(c, s0));
    c.r[a2].d[0] = c.r[s1].d[0] + 0ull;
    li(c, a0, ld32((reg(c, s4) + 20u)));
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    c.r[a3].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 7;
    c.r[t0].d[0] = 0ull + 0ull; CALL(0x0014CD50u, 0x003B21F0u);
    c.budget -= 2;
    li(c, a0, 0u + 11536u); CALL(0x00100480u, 0x003B21F8u);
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
            li(c, t0, 0u + 30u); CALL(0x001022A0u, 0x003B2220u);
            c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 1;
        }
    }
    li(c, a0, 0u + 1456u);
    c.budget -= 3;
    st32((reg(c, s4) + 24u), reg(c, s0)); CALL(0x00100480u, 0x003B2230u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a1].sd[0] = sx(0x003B0000u);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            li(c, a1, reg(c, a1) + 9072u);
            c.r[a2].d[0] = 0ull + 0ull;
            li(c, a3, 0u + 48u);
            c.budget -= 7;
            li(c, t0, 0u + 30u); CALL(0x001022A0u, 0x003B2254u);
            c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 1;
        }
    }
    st32((reg(c, s4) + 28u), reg(c, s0));
    c.r[s3].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[s5].d[0] = 0ull + 0ull;
    c.budget -= 4;
    { bool again;
    do {
        li(c, v1, ld32((reg(c, s4) + 24u)));
        li(c, v0, ld32((reg(c, s4) + 28u)));
        li(c, s2, reg(c, v1) + reg(c, s1));
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, s0, reg(c, v0) + reg(c, s5));
        li(c, t9, ld32((reg(c, t9) + 20u)));
        c.budget -= 8;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x003B2288u);
        li(c, v1, ld32((reg(c, s4) + 20u)));
        c.r[v0].sd[0] = sx(0x41800000u);
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
        st32((reg(c, s2) + 160u), reg(c, v1));
        st32((reg(c, s2) + 172u), 0u);
        st32((reg(c, s2) + 176u), 0u);
        st32((reg(c, s2) + 180u), reg(c, v0));
        c.budget -= 9;
        st32((reg(c, s2) + 184u), reg(c, v0)); CALL(0x0014C710u, 0x003B22ACu);
        c.f[0] = reg(c, s3);
        c.r[v1].sd[0] = sx(0x41200000u);
        c.f[2] = reg(c, v1);
        li(c, a0, 0u + 1u);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        li(c, s3, reg(c, s3) + 1u);
        c.r[v1].d[0] = c.r[s3].sd[0] < 30ll ? 1ull : 0ull;
        li(c, s1, reg(c, s1) + 384u);
        li(c, s5, reg(c, s5) + 48u);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[2], c.f[1]);
        st32((reg(c, s0) + 16u), c.f[0]);
        c.f[0] = ld32((reg(c, gp) - 29316u));
        st32((reg(c, s0) + 20u), c.f[0]);
        st32((reg(c, s0)), c.f[1]);
        c.budget -= 16;
        again = c.r[v1].d[0] != 0ull; st32((reg(c, s0) + 32u), reg(c, a0));
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003B2268u | kUnwind; return true; } }
    } while (again); }
    c.f[1] = ld32((reg(c, s4) + 84u));
    c.r[v1].sd[0] = sx(0x40000000u);
    c.f[0] = ld32((reg(c, s4) + 80u));
    c.r[a0].sd[0] = sx(0x3F800000u);
    c.f[2] = reg(c, v1);
    st32((sp0 + 120u), 0u);
    st32((sp0 + 124u), reg(c, a0));
    c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[2]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[2]);
    c.f[1] = c.f[1] ^ fp::kSign;
    c.f[0] = c.f[0] ^ fp::kSign;
    st32((sp0 + 116u), c.f[1]);
    st32((sp0 + 112u), c.f[0]);
    ld128((sp0 + 112u) & ~15u, c.r[v1]);
    st128((reg(c, s4) + 48u) & ~15u, c.r[v1]);
    st32((reg(c, s4) + 32u), 0u);
    st32((reg(c, s4) + 68u), 0u);
    st32((reg(c, s4) + 72u), reg(c, a0));
    st8((reg(c, s4) + 64u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s4) + 76u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s4) + 112u), reg(c, a0));
    c.r[ra].d[0] = ld64((sp0 + 96u));
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 30;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
}

// FUN_003BF460: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 1373A0, 137920, 153FE0, 154110, 154CD0, 154D40, 331E70, 3322B0; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_003BF460(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 240u); sp0 = reg(c, sp);
    st64((sp0 + 112u), c.r[ra].d[0]);
    st128((sp0 + 96u) & ~15u, c.r[s6]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    c.r[s6].d[0] = c.r[t2].d[0] + 0ull;
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    c.r[s5].d[0] = c.r[a3].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[t0].d[0] + 0ull;
    c.r[s0].d[0] = c.r[t1].d[0] + 0ull;
    c.budget -= 18;
    li(c, a0, 0u + 12u); CALL(0x00100590u, 0x003BF4A8u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        st32((reg(c, v0)), 0u);
        st32((reg(c, v0) + 4u), 0u);
        c.budget -= 4;
        st32((reg(c, v0) + 8u), 0u);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x003BF4B0u | kUnwind; return true; }
    }
    st32((reg(c, s4) + 68u), reg(c, v0));
    li(c, v0, ld32((reg(c, s4) + 68u)));
    st32((reg(c, v0) + 8u), reg(c, s3));
    li(c, v0, ld32((reg(c, s4) + 68u)));
    st32((reg(c, v0) + 4u), reg(c, s2));
    li(c, v0, ld32((reg(c, s4) + 68u)));
    c.budget -= 8;
    { const bool t = c.r[s1].d[0] == 0ull; st32((reg(c, v0)), reg(c, s5));
        if (t) {
            c.r[v0].sd[0] = sx(0x00480000u);
            ld128((reg(c, v0) - 28336u) & ~15u, c.r[v0]);
            c.budget -= 4;
            st128((sp0 + 192u) & ~15u, c.r[v0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x003BF4D8u | kUnwind; return true; }
        } else {
            ld128((reg(c, s1)) & ~15u, c.r[v0]);
            st128((sp0 + 192u) & ~15u, c.r[v0]);
            c.budget -= 2;
        }
    }
    li(c, a0, sp0 + 228u);
    st32((sp0 + 224u), 0u);
    c.budget -= 4;
    { const bool t = c.r[s0].d[0] == 0ull; st32((reg(c, a0)), 0u);
        if (t) {
            c.r[v1].sd[0] = sx(0x00480000u);
            c.r[v0].sd[0] = sx(0x00480000u);
            c.f[1] = ld32((reg(c, v1) - 28376u));
            c.f[0] = ld32((reg(c, v0) - 28372u));
            st32((sp0 + 224u), c.f[1]);
            c.budget -= 7;
            st32((reg(c, a0)), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x003BF4F8u | kUnwind; return true; }
        } else {
            c.f[1] = ld32((reg(c, s0)));
            c.f[0] = ld32((reg(c, s0) + 4u));
            st32((sp0 + 224u), c.f[1]);
            st32((reg(c, a0)), c.f[0]);
            c.budget -= 4;
        }
    }
    li(c, v0, ld32((reg(c, s4) + 68u)));
    c.r[s1].d[0] = ld16((reg(c, gp) - 28960u));
    li(c, s0, ld32((reg(c, v0) + 4u)));
    c.budget -= 5;
    li(c, a0, sp0 + 128u); CALL(0x00154D40u, 0x003BF50Cu);
    c.r[a1].d[0] = c.r[s0].d[0] << 32;
    c.r[v0].sd[0] = sx(0x004C0000u);
    li(c, s0, sp0 + 144u);
    li(c, v0, reg(c, v0) - 22960u);
    c.r[a1].d[0] = static_cast<std::uint64_t>(c.r[a1].sd[0] >> 32);
    st32((reg(c, s0)), reg(c, v0));
    li(c, a0, sp0 + 128u);
    st32((sp0 + 148u), 0u);
    st32((sp0 + 152u), 0u);
    st32((sp0 + 156u), 0u);
    st16((sp0 + 160u), static_cast<std::uint16_t>(0u));
    c.budget -= 13;
    st16((sp0 + 162u), static_cast<std::uint16_t>(0u)); CALL(0x00153FE0u, 0x003BF540u);
    li(c, v1, ld32((sp0 + 148u)));
    c.r[v0].d[0] = c.r[s1].d[0] & 65535ull;
    li(c, a0, reg(c, v0) << 2);
    li(c, v0, ld32((sp0 + 152u)));
    li(c, v1, reg(c, v1) + reg(c, a0));
    li(c, v1, ld32((reg(c, v1))));
    c.budget -= 8;
    li(c, s1, reg(c, v0) + reg(c, v1));
    c.r[v0].sd[0] = sx(0x004C0000u);
    li(c, a0, sp0 + 128u);
    li(c, v0, reg(c, v0) - 22960u);
    c.budget -= 5;
    st32((reg(c, s0)), reg(c, v0)); CALL(0x00154110u, 0x003BF698u);
    li(c, a0, sp0 + 128u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x00154CD0u, 0x003BF6A4u);
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x003BF560u | kUnwind; return true; }
    c.budget -= 2;
    li(c, a0, 0u + 976u); CALL(0x00100590u, 0x003BF568u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 1u); CALL(0x003322B0u, 0x003BF57Cu);
        }
    }
    st32((reg(c, s4) + 60u), reg(c, s0));
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 188u), reg(c, v0));
    c.f[1] = ld32((sp0 + 224u));
    c.f[0] = ld32((sp0 + 228u));
    ld128((sp0 + 192u) & ~15u, c.r[v0]);
    st32((sp0 + 176u), 0u);
    c.r[t0].d[0] = c.r[s3].d[0] + 0ull;
    st32((sp0 + 180u), 0u);
    c.r[t1].d[0] = c.r[s1].d[0] + 0ull;
    st32((sp0 + 184u), 0u);
    li(c, a1, sp0 + 176u);
    li(c, a2, sp0 + 216u);
    li(c, a3, 0u + 1u);
    st32((sp0 + 216u), c.f[1]);
    st32((sp0 + 220u), c.f[0]);
    st128((sp0 + 176u) & ~15u, c.r[v0]);
    li(c, a0, ld32((reg(c, s4) + 60u)));
    c.budget -= 20;
    c.r[t2].d[0] = 0ull + 0ull; CALL(0x00331E70u, 0x003BF5CCu);
    li(c, a0, ld32((reg(c, s4) + 60u)));
    li(c, t9, ld32((reg(c, a0) + 768u)));
    li(c, t9, ld32((reg(c, t9) + 180u)));
    c.budget -= 5;
    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x003BF5E0u);
    c.budget -= 2;
    if (c.r[s6].d[0] == 0ull) {
        li(c, v0, ld32((reg(c, s4) + 60u)));
        li(c, a0, ld32((reg(c, v0) + 920u)));
        li(c, t9, ld32((reg(c, a0) + 36u)));
        li(c, t9, ld32((reg(c, t9) + 104u)));
        c.budget -= 6;
        c.r[a1].d[0] = 0ull + 0ull; VCALL(0x003BF600u);
        li(c, v0, ld32((reg(c, s4) + 60u)));
        li(c, a1, sp0 + 224u);
        li(c, t9, ld32((reg(c, v0) + 868u)));
        li(c, t9, ld32((reg(c, t9) + 136u)));
        c.budget -= 6;
        li(c, a0, reg(c, v0) + 812u); VCALL(0x003BF618u);
        li(c, a0, ld32((reg(c, s4) + 60u)));
        li(c, t9, ld32((reg(c, a0) + 768u)));
        li(c, t9, ld32((reg(c, t9) + 356u)));
        c.budget -= 5;
        li(c, a1, sp0 + 192u); VCALL(0x003BF62Cu);
    }
    c.budget -= 2;
    CALL(0x00137920u, 0x003BF634u);
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
    c.budget -= 3;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x001373A0u, 0x003BF640u);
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
