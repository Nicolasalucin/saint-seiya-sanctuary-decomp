// Modulo formats_io: funciones a mano. Lo incluye overrides_manual.cpp; rango de direcciones y evidencia en config/modules.csv.

// ---- bloque 30 ---------------------------------------------------------------------------------------------------------

// FUN_00155110: si u8(a0+1680) != (a1 & 255) y a1 == 0: escribe en a0+1664 la Vec4 (0, 0, 0, 1.0), llama FUN_0034C0F0(u16(a0+1544)) (x),
// guarda x & 255 como u16 en sp+94 y llama FUN_0034B6C0(a0+916, sp+94) para *(a0+952) (si da 0 y *(a0+948) != 0, lo repite); si
// sigue en 0 llama FUN_0034B6C0(a0+916, gp-32588). Con y = ((x & 0xFFFF) >> 8) & 255 en sp+92: si y < 9 guarda en *(a0+956) el
// resultado de FUN_0034B5A0(a0+916, sp+92); si no, con *(a0+948) != 0 y w = *(*(a0+948)+28) guarda en *(a0+956): 0 si w == 0, si no
// *(w+12) + ((y-9) & 0xFFFF)*64. Siempre termina con u8(a0+1680) = a1 . Evidencia: traduccion.
// Confianza: baja.
bool object_select_entry_by_code(Cpu &c, std::uint32_t depth) {
    enter(c, 96, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    move(c, s2, a0);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a1);
    c.r[a0].d[0] = ld8(reg(c, a0) + 1680u);
    c.r[v1].d[0] = c.r[s1].d[0] & 255ull;
    c.budget -= 11;
    bool run = c.r[a0].d[0] != c.r[v1].d[0];
    if (run) {
        c.budget -= 2;
        run = c.r[s1].d[0] == 0ull;
    }
    if (run) {
        li(c, v0, 0x3F800000u);
        st32(t + 64u, 0u);
        st32(t + 76u, reg(c, v0));
        st32(t + 68u, 0u);
        st32(t + 72u, 0u);
        ld128((t + 64u) & ~15u, c.r[v0]);
        st128((reg(c, s2) + 1664u) & ~15u, c.r[v0]);
        c.budget -= 9;
        c.r[a0].d[0] = ld16(reg(c, s2) + 1544u);
        CALL(0x0034C0F0u, 0x00155168u);
        c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
        li(c, a0, reg(c, s2) + 916u);
        c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
        li(c, a1, t + 94u);
        c.budget -= 6;
        st16(t + 94u, static_cast<std::uint16_t>(reg(c, v0)));
        CALL(0x0034B6C0u, 0x00155180u);
        st32(reg(c, s2) + 952u, reg(c, v0));
        li(c, v1, ld32(reg(c, s2) + 952u));
        c.budget -= 4;
        if (c.r[v1].d[0] == 0ull) {
            li(c, a0, ld32(reg(c, s2) + 948u));
            c.budget -= 3;
            if (c.r[a0].d[0] != 0ull) {
                c.budget -= 2;
                li(c, a1, t + 94u);
                CALL(0x0034B6C0u, 0x001551A4u);
                st32(reg(c, s2) + 952u, reg(c, v0));
                c.budget -= 1;
            }
        }
        li(c, v1, ld32(reg(c, s2) + 952u));
        c.budget -= 3;
        if (c.r[v1].d[0] == 0ull) {
            li(c, a0, reg(c, s2) + 916u);
            c.budget -= 3;
            li(c, a1, reg(c, gp) - 32588u);
            CALL(0x0034B6C0u, 0x0015521Cu);
            c.budget -= 2;
            st32(reg(c, s2) + 952u, reg(c, v0));
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x001551B4u | kUnwind;
                return true;
            }
        }
        // 0x1551B4
        li(c, v1, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[s0].w[0]) >> 8));
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        st16(t + 92u, static_cast<std::uint16_t>(reg(c, v1)));
        c.r[a0].d[0] = ld16(t + 92u);
        c.r[v1].d[0] = c.r[a0].sd[0] < 9ll ? 1ull : 0ull;
        c.budget -= 7;
        if (c.r[v1].d[0] != 0ull) {
            li(c, a0, reg(c, s2) + 916u);
            c.budget -= 3;
            li(c, a1, t + 92u);
            CALL(0x0034B5A0u, 0x00155230u);
            c.budget -= 2;
            st32(reg(c, s2) + 956u, reg(c, v0));
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x00155208u | kUnwind;
                return true;
            }
        } else {
            li(c, v1, ld32(reg(c, s2) + 948u));
            c.budget -= 3;
            if (c.r[v1].d[0] != 0ull) {
                li(c, v1, ld32(reg(c, v1) + 28u));
                li(c, a0, reg(c, a0) - 9u);
                c.budget -= 4;
                c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
                if (c.r[v1].d[0] == 0ull) {
                    li(c, v1, 0u);
                    c.budget -= 1;
                } else {
                    li(c, v1, ld32(reg(c, v1) + 12u));
                    c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
                    li(c, a0, reg(c, a0) << 6);
                    c.budget -= 5;
                    li(c, v1, reg(c, v1) + reg(c, a0));
                }
                st32(reg(c, s2) + 956u, reg(c, v1));
                c.budget -= 1;
            }
        }
    }
    // 0x155208
    c.budget -= 2;
    st8(reg(c, s2) + 1680u, static_cast<std::uint8_t>(reg(c, s1)));
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 6;
    return leave(c, 96);
}

// FUN_00155250: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CF48, 11F118, 11F898, 11FCD0, 137CA0, 137DB0, 144E40, 1450F0, 145890, 14F060, 155710, 3189D0, 3225F0, 322CE0, 3239D0, 323E30, 323F00, 34B5A0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00155250(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 688u); sp0 = reg(c, sp);
    st64((sp0 + 128u), c.r[ra].d[0]);
    st128((sp0 + 112u) & ~15u, c.r[s6]);
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    c.r[a1].d[0] = ld16((reg(c, a0) + 1580u));
    c.budget -= 16;
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull; CALL(0x0014F060u, 0x00155290u);
    c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 224u); CALL(0x00322CE0u, 0x0015529Cu);
    ld128((reg(c, s2) + 64u) & ~15u, c.r[v0]);
    li(c, a0, sp0 + 224u);
    st128((reg(c, a0)) & ~15u, c.r[v0]);
    ld128((reg(c, s2) + 80u) & ~15u, c.r[v0]);
    st128((reg(c, a0) + 16u) & ~15u, c.r[v0]);
    ld128((reg(c, s2) + 96u) & ~15u, c.r[v0]);
    st128((reg(c, a0) + 32u) & ~15u, c.r[v0]);
    ld128((reg(c, s2) + 112u) & ~15u, c.r[v0]);
    c.budget -= 10;
    st128((reg(c, a0) + 48u) & ~15u, c.r[v0]); CALL(0x003225F0u, 0x001552C4u);
    c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 608u); CALL(0x00322CE0u, 0x001552D0u);
    ld128((reg(c, s0)) & ~15u, c.r[v0]);
    li(c, a2, sp0 + 608u);
    li(c, a0, sp0 + 512u);
    li(c, a1, reg(c, s4) + 1648u);
    st128((reg(c, a2)) & ~15u, c.r[v0]);
    ld128((reg(c, s0) + 16u) & ~15u, c.r[v0]);
    st128((reg(c, a2) + 16u) & ~15u, c.r[v0]);
    ld128((reg(c, s0) + 32u) & ~15u, c.r[v0]);
    st128((reg(c, a2) + 32u) & ~15u, c.r[v0]);
    ld128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
    c.budget -= 12;
    st128((reg(c, a2) + 48u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x00155300u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, s6, sp0 + 596u);
    st32((sp0 + 604u), reg(c, v0));
    li(c, s1, sp0 + 600u);
    st32((sp0 + 492u), reg(c, v0));
    li(c, a0, sp0 + 496u);
    ld128((sp0 + 512u) & ~15u, c.r[v0]);
    li(c, a1, sp0 + 480u);
    st32((sp0 + 592u), 0u);
    li(c, a2, sp0 + 608u);
    st32((reg(c, s6)), 0u);
    st32((reg(c, s1)), 0u);
    st32((sp0 + 480u), 0u);
    st32((sp0 + 484u), 0u);
    st32((sp0 + 488u), 0u);
    st128((sp0 + 592u) & ~15u, c.r[v0]);
    ld128((reg(c, s2) + 112u) & ~15u, c.r[v0]);
    c.budget -= 19;
    st128((sp0 + 480u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x0015534Cu);
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[s5].d[0] = c.r[s6].d[0] + 0ull;
    c.f[21] = reg(c, v0);
    c.r[s0].d[0] = c.r[s1].d[0] + 0ull;
    st32((sp0 + 588u), reg(c, v0));
    c.f[2] = ld32((reg(c, s5)));
    st32((sp0 + 572u), reg(c, v0));
    c.f[0] = ld32((reg(c, s0)));
    ld128((sp0 + 496u) & ~15u, c.r[v0]);
    c.f[4] = ld32((sp0 + 592u));
    st32((sp0 + 576u), 0u);
    li(c, a0, sp0 + 560u);
    st32((sp0 + 580u), 0u);
    st32((sp0 + 584u), 0u);
    st128((sp0 + 576u) & ~15u, c.r[v0]);
    c.f[5] = ld32((sp0 + 576u));
    c.f[3] = ld32((sp0 + 580u));
    c.f[1] = ld32((sp0 + 584u));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 560u), c.f[4]);
    st32((sp0 + 564u), c.f[2]);
    c.budget -= 25;
    st32((sp0 + 568u), c.f[0]); CALL(0x00323F00u, 0x001553B0u);
    c.budget -= 2;
    li(c, a0, sp0 + 560u); CALL(0x00323E30u, 0x001553B8u);
    c.r[v0].sd[0] = sx(0x3A830000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4719ull;
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
    c.budget -= 7;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_001554A0; } }
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 208u), 0u);
    st32((sp0 + 220u), reg(c, v0));
    st32((sp0 + 212u), 0u);
    st32((sp0 + 216u), 0u);
    ld128((sp0 + 208u) & ~15u, c.r[v0]);
    st128((sp0 + 592u) & ~15u, c.r[v0]);
    c.budget -= 7;
L_001553F0:;
    c.f[1] = ld32((reg(c, s4) + 1664u));
    c.f[0] = ld32((sp0 + 592u));
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((reg(c, s4) + 1664u), c.f[0]);
    c.f[0] = ld32((reg(c, s5)));
    c.f[1] = ld32((reg(c, s4) + 1668u));
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((reg(c, s4) + 1668u), c.f[0]);
    c.f[0] = ld32((reg(c, s0)));
    c.f[1] = ld32((reg(c, s4) + 1672u));
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((reg(c, s4) + 1672u), c.f[0]);
    c.r[v0].d[0] = ld16((reg(c, s4) + 920u));
    c.r[at].d[0] = c.r[v0].sd[0] < 3ll ? 1ull : 0ull;
    c.budget -= 16;
    { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_001555FC; } }
    c.f[1] = ld32((reg(c, s4) + 1664u));
    c.r[v0].sd[0] = sx(0x3F860000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 2706ull;
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_001555E4; } }
    c.r[v0].sd[0] = sx(0xBF860000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 2706ull;
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 7;
    if (!(!(c.fcr31 & kFpuCondition))) {
        li(c, v0, 0u + 2u);
        li(c, a0, reg(c, s4) + 916u);
        st16((sp0 + 684u), static_cast<std::uint16_t>(reg(c, v0)));
        c.budget -= 5;
        li(c, a1, sp0 + 684u); CALL(0x0034B5A0u, 0x00155480u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull; st32((reg(c, s4) + 956u), reg(c, v0));  if (t) { goto L_001555FC; } }
    }
    li(c, a0, reg(c, s4) + 916u);
    li(c, a1, sp0 + 682u);
    c.budget -= 4;
    st16((sp0 + 682u), static_cast<std::uint16_t>(0u)); CALL(0x0034B5A0u, 0x00155498u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s4) + 956u), reg(c, v0));  if (t) { goto L_001555FC; } }
L_001554A0:;
    c.f[12] = ld32((sp0 + 568u));
    c.r[v0].sd[0] = sx(0x3FC90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[1] = reg(c, v0);
    c.f[0] = ld32((reg(c, gp) - 32580u));
    c.f[20] = ld32((sp0 + 560u));
    c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[12]);
    st32((reg(c, s6)), c.f[0]);
    c.budget -= 10;
    st32((sp0 + 592u), c.f[1]); CALL(0x0011CF48u, 0x001554C8u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, reg(c, s4) + 1664u);
    c.f[2] = reg(c, v0);
    c.f[1] = ld32((reg(c, s3)));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]);
    c.r[v0].sd[0] = sx(0xBF860000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 2706ull;
    c.r[v0].sd[0] = sx(0x3EA00000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 55676ull;
    c.f[3] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
    c.f[2] = reg(c, v1);
    c.f[0] = reg(c, v0);
    c.f[2] = fp::ee::mul(c.fcr31, c.f[2], c.f[3]);
    c.f[20] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 16;
    st32((reg(c, s1)), c.f[2]); CALL(0x00323E30u, 0x00155508u);
    c.f[22] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 592u); CALL(0x00323E30u, 0x00155514u);
    c.budget -= 2;
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[22]); CALL(0x0011F118u, 0x0015551Cu);
    c.r[a0].sd[0] = sx(0x40120000u);
    c.r[v1].d[0] = 0ull | 34816ull;
    c.r[a0].d[0] = c.r[a0].d[0] | 55676ull;
    c.r[v1].d[0] = c.r[v1].d[0] << 16;
    c.r[a1].d[0] = c.r[a0].d[0] << 32;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 8;
    c.r[a1].d[0] = c.r[v1].d[0] | c.r[a1].d[0]; CALL(0x0011F898u, 0x0015553Cu);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0011FCD0u, 0x00155544u);
    c.f[21] = fp::ee::sub(c.fcr31, c.f[21], c.f[0]);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 476u), reg(c, v0));
    c.f[0] = ld32((sp0 + 592u));
    c.f[1] = ld32((reg(c, s4) + 1664u));
    c.f[5] = ld32((reg(c, s0)));
    c.f[4] = ld32((reg(c, s4) + 1672u));
    c.f[3] = ld32((reg(c, s5)));
    c.f[2] = ld32((reg(c, s4) + 1668u));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    st32((sp0 + 472u), c.f[4]);
    st32((sp0 + 468u), c.f[2]);
    st32((sp0 + 464u), c.f[0]);
    ld128((sp0 + 464u) & ~15u, c.r[v0]);
    st128((sp0 + 592u) & ~15u, c.r[v0]);
    c.f[0] = ld32((sp0 + 592u));
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[20]));
    c.budget -= 21;
    { const bool t = !(c.fcr31 & kFpuCondition); c.f[1] = ld32((sp0 + 592u));
        if (t) {
            c.budget -= 2;
            st32((sp0 + 592u), c.f[20]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x001555ACu | kUnwind; return true; }
        } else {
            c.f[0] = c.f[20] ^ fp::kSign;
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 4;
            if (!(!(c.fcr31 & kFpuCondition))) {
                st32((sp0 + 592u), c.f[0]);
                c.budget -= 1;
            }
        }
    }
    c.f[1] = ld32((reg(c, s0)));
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[20]));
    c.budget -= 4;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        { const bool t = 0ull == 0ull; st32((reg(c, s1)), c.f[20]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001553F0u | kUnwind; return true; } goto L_001553F0; } }
    }
    c.f[0] = c.f[20] ^ fp::kSign;
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 4;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001553F0u | kUnwind; return true; } goto L_001553F0; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s1)), c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001553F0u | kUnwind; return true; } goto L_001553F0; } }
L_001555E4:;
    li(c, v0, 0u + 1u);
    li(c, a0, reg(c, s4) + 916u);
    st16((sp0 + 686u), static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 5;
    li(c, a1, sp0 + 686u); CALL(0x0034B5A0u, 0x001555F8u);
    st32((reg(c, s4) + 956u), reg(c, v0));
    c.budget -= 1;
L_001555FC:;
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 144u);
    st32((sp0 + 556u), reg(c, v0));
    st32((sp0 + 540u), reg(c, v0));
    st32((sp0 + 544u), 0u);
    st32((sp0 + 548u), 0u);
    st32((sp0 + 552u), 0u);
    st32((sp0 + 528u), 0u);
    st32((sp0 + 532u), 0u);
    c.budget -= 11;
    st32((sp0 + 536u), 0u); CALL(0x00137DB0u, 0x00155628u);
    li(c, a1, reg(c, s4) + 1664u);
    c.budget -= 3;
    li(c, a0, sp0 + 144u); CALL(0x00155710u, 0x00155634u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 384u); CALL(0x00137CA0u, 0x00155640u);
    li(c, a0, sp0 + 448u);
    c.budget -= 3;
    li(c, a1, sp0 + 384u); CALL(0x00145890u, 0x0015564Cu);
    ld128((sp0 + 448u) & ~15u, c.r[v0]);
    li(c, a0, sp0 + 368u);
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 5;
    st128((sp0 + 544u) & ~15u, c.r[v0]); CALL(0x00145890u, 0x00155660u);
    ld128((sp0 + 368u) & ~15u, c.r[v0]);
    c.f[12] = c.f[21];
    li(c, a0, sp0 + 288u);
    li(c, a1, sp0 + 544u);
    li(c, a2, sp0 + 528u);
    c.budget -= 7;
    st128((sp0 + 528u) & ~15u, c.r[v0]); CALL(0x00144E40u, 0x0015567Cu);
    li(c, a0, sp0 + 304u);
    c.budget -= 3;
    li(c, a1, sp0 + 288u); CALL(0x001450F0u, 0x00155688u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x003189D0u, 0x00155690u);
    c.f[0] = ld32((sp0 + 304u));
    st32((reg(c, s2)), c.f[0]);
    c.f[0] = ld32((sp0 + 320u));
    st32((reg(c, s2) + 16u), c.f[0]);
    c.f[0] = ld32((sp0 + 336u));
    st32((reg(c, s2) + 32u), c.f[0]);
    c.f[0] = ld32((sp0 + 308u));
    st32((reg(c, s2) + 4u), c.f[0]);
    c.f[0] = ld32((sp0 + 324u));
    st32((reg(c, s2) + 20u), c.f[0]);
    c.f[0] = ld32((sp0 + 340u));
    st32((reg(c, s2) + 36u), c.f[0]);
    c.f[0] = ld32((sp0 + 312u));
    st32((reg(c, s2) + 8u), c.f[0]);
    c.f[0] = ld32((sp0 + 328u));
    st32((reg(c, s2) + 24u), c.f[0]);
    c.f[0] = ld32((sp0 + 344u));
    st32((reg(c, s2) + 40u), c.f[0]);
    c.r[ra].d[0] = ld64((sp0 + 128u));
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
    c.budget -= 31;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 688u);  c.pc = to; return true; }
}

// FUN_00155810: llama FUN_0032E370(a0+288) y FUN_00322CE0(sp+64). Si u16(a0+1580) == 0xFFFF y p = *(a0+1576) != 0 copia 64 bytes
// de p a sp+64; si u16(a0+1580) != 0xFFFF copia 64 bytes de FUN_0014F060(a0)+64 a sp+64; si p == 0 llama de nuevo FUN_00322CE0(sp+64).
// Despues: con q = *(a0+952) != 0 llama *(*(*(q+4)+144)+16)(*(q+4), sp+64, a2) y FUN_003189D0(*(*(a0+952)+4)); con r = *(a0+968) != 0
// llama *(*(r+276)+132)(r, a1, a2) y con u = *(a0+972) != 0 llama *(*(u+176)+16)(u+32, a1, a2). Evidencia: traduccion.
// Confianza: baja.
bool object_copy_matrix_and_call_listeners(Cpu &c, std::uint32_t depth) {
    enter(c, 128, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    move(c, s2, a0);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a1);
    move(c, s0, a2);
    c.budget -= 10;
    li(c, a0, reg(c, s2) + 288u);
    CALL(0x0032E370u, 0x00155838u);
    c.budget -= 2;
    li(c, a0, t + 64u);
    CALL(0x00322CE0u, 0x00155840u);
    c.r[a1].d[0] = ld16(reg(c, s2) + 1580u);
    c.r[v1].d[0] = 65535ull;
    c.budget -= 4;
    auto copy_to_stack = [&](std::uint32_t src) {
        for (std::uint32_t i = 0; i < 4; ++i) {
            ld128((src + 16u * i) & ~15u, c.r[v1]);
            st128((t + 64u + 16u * i) & ~15u, c.r[v1]);
        }
    };
    enum class From { Listeners, ReloadLoad, ReloadClear } from = From::Listeners;
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        c.budget -= 2;
        move(c, a0, s2);
        CALL(0x0014F060u, 0x00155900u);
        copy_to_stack(reg(c, v0) + 64u);
        c.budget -= 9;
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0015587Cu | kUnwind;
            return true;
        }
        from = From::ReloadLoad;
    } else {
        li(c, a0, ld32(reg(c, s2) + 1576u));
        c.budget -= 3;
        if (c.r[a0].d[0] == 0ull) {
            c.budget -= 2;
            li(c, a0, t + 64u);
            CALL(0x00322CE0u, 0x0015592Cu);
            c.budget -= 2;
            li(c, v1, ld32(reg(c, s2) + 952u));
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x00155880u | kUnwind;
                return true;
            }
            from = From::ReloadClear;
        } else {
            copy_to_stack(reg(c, a0));
            c.budget -= 8;
        }
    }
    if (from != From::ReloadClear) {
        li(c, v1, ld32(reg(c, s2) + 952u));
        c.budget -= 1;
    }
    c.budget -= 2;
    if (c.r[v1].d[0] != 0ull) {
        li(c, a0, ld32(reg(c, v1) + 4u));
        li(c, a1, t + 64u);
        li(c, t9, ld32(reg(c, a0) + 144u));
        li(c, t9, ld32(reg(c, t9) + 16u));
        c.budget -= 6;
        move(c, a2, s0);
        if (!jalv(c, 0x001558A0u, depth)) return true;
        li(c, v0, ld32(reg(c, s2) + 952u));
        c.budget -= 3;
        li(c, a0, ld32(reg(c, v0) + 4u));
        CALL(0x003189D0u, 0x001558ACu);
    }
    li(c, a0, ld32(reg(c, s2) + 968u));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32(reg(c, a0) + 276u));
        move(c, a1, s1);
        li(c, t9, ld32(reg(c, t9) + 132u));
        c.budget -= 5;
        move(c, a2, s0);
        if (!jalv(c, 0x001558CCu, depth)) return true;
    }
    li(c, v1, ld32(reg(c, s2) + 972u));
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        li(c, t9, ld32(reg(c, v1) + 176u));
        move(c, a1, s1);
        move(c, a2, s0);
        li(c, t9, ld32(reg(c, t9) + 16u));
        c.budget -= 6;
        li(c, a0, reg(c, v1) + 32u);
        if (!jalv(c, 0x001558F0u, depth)) return true;
        c.budget -= 2;
        restore_ra(c, 48);
    } else {
        restore_ra(c, 48);
        c.budget -= 1;
    }
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 128);
}

// FUN_00155CF0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14F060, 14F130, 155250, 263410, 3189D0, 322CE0, 3239D0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00155CF0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 240u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st64((sp0 + 48u), c.r[ra].d[0]);
    li(c, a1, sp0 + 224u);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    st32((sp0 + 76u), c.f[12]);
    st32((sp0 + 236u), reg(c, v0));
    st32((sp0 + 224u), 0u);
    st32((sp0 + 228u), 0u);
    c.budget -= 14;
    st32((sp0 + 232u), 0u); CALL(0x0014F130u, 0x00155D28u);
    c.r[s1].d[0] = c.r[v0].d[0] & 255ull;
    c.r[v0].d[0] = ld8((reg(c, s2) + 1568u));
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        li(c, s0, ld32((reg(c, s2) + 880u)));
        c.budget -= 3;
        li(c, a0, sp0 + 160u); CALL(0x00322CE0u, 0x00155DCCu);
        ld128((reg(c, s0)) & ~15u, c.r[v1]);
        li(c, a2, sp0 + 160u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 112u), 0u);
        st32((sp0 + 116u), 0u);
        li(c, a0, sp0 + 80u);
        st32((sp0 + 124u), reg(c, v0));
        li(c, a1, sp0 + 224u);
        st32((sp0 + 120u), 0u);
        ld128((sp0 + 112u) & ~15u, c.r[v0]);
        st128((reg(c, a2)) & ~15u, c.r[v1]);
        ld128((reg(c, s0) + 16u) & ~15u, c.r[v1]);
        st128((reg(c, a2) + 16u) & ~15u, c.r[v1]);
        ld128((reg(c, s0) + 32u) & ~15u, c.r[v1]);
        st128((reg(c, a2) + 32u) & ~15u, c.r[v1]);
        ld128((reg(c, s0) + 48u) & ~15u, c.r[v1]);
        st128((reg(c, a2) + 48u) & ~15u, c.r[v1]);
        c.budget -= 19;
        st128((sp0 + 208u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x00155E18u);
        ld128((sp0 + 80u) & ~15u, c.r[v0]);
        st128((sp0 + 224u) & ~15u, c.r[v0]);
        li(c, v0, ld32((reg(c, s2) + 880u)));
        c.f[0] = ld32((sp0 + 224u));
        c.f[1] = ld32((reg(c, v0) + 48u));
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        st32((reg(c, v0) + 48u), c.f[0]);
        li(c, v0, ld32((reg(c, s2) + 880u)));
        c.f[0] = ld32((sp0 + 232u));
        c.f[1] = ld32((reg(c, v0) + 56u));
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        st32((reg(c, v0) + 56u), c.f[0]);
        c.r[a1].d[0] = ld16((reg(c, s2) + 864u));
        c.budget -= 15;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0014F060u, 0x00155E54u);
        ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
        c.f[1] = ld32((reg(c, gp) - 32604u));
        c.f[0] = ld32((reg(c, gp) - 32600u));
        c.r[a1].d[0] = ld16((reg(c, s2) + 864u));
        li(c, v1, sp0 + 152u);
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
        st128((sp0 + 144u) & ~15u, c.r[v0]);
        st32((sp0 + 144u), c.f[1]);
        c.budget -= 10;
        st32((reg(c, v1)), c.f[0]); CALL(0x0014F060u, 0x00155E7Cu);
        c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 3;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x003189D0u, 0x00155E88u);
        ld128((sp0 + 144u) & ~15u, c.r[v0]);
        c.budget -= 3;
        st128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00155D8Cu | kUnwind; return true; }
    } else {
        c.r[v0].d[0] = ld8((reg(c, s2) + 1569u));
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            c.r[a1].d[0] = ld16((reg(c, s2) + 864u));
            c.budget -= 3;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0014F060u, 0x00155D50u);
            ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
            c.f[1] = ld32((reg(c, gp) - 32596u));
            c.f[0] = ld32((reg(c, gp) - 32592u));
            c.r[a1].d[0] = ld16((reg(c, s2) + 864u));
            li(c, v1, sp0 + 136u);
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            st128((sp0 + 128u) & ~15u, c.r[v0]);
            st32((sp0 + 128u), c.f[1]);
            c.budget -= 10;
            st32((reg(c, v1)), c.f[0]); CALL(0x0014F060u, 0x00155D78u);
            c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 3;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x003189D0u, 0x00155D84u);
            ld128((sp0 + 128u) & ~15u, c.r[v0]);
            st128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
            c.budget -= 2;
        }
    }
    c.r[v0].d[0] = ld8((reg(c, s2) + 888u));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, ld32((reg(c, s2) + 880u)));
        li(c, a0, reg(c, s2) + 288u);
        ld128((reg(c, v1)) & ~15u, c.r[v0]);
        st128((reg(c, s2) + 288u) & ~15u, c.r[v0]);
        ld128((reg(c, v1) + 16u) & ~15u, c.r[v0]);
        st128((reg(c, s2) + 304u) & ~15u, c.r[v0]);
        ld128((reg(c, v1) + 32u) & ~15u, c.r[v0]);
        st128((reg(c, s2) + 320u) & ~15u, c.r[v0]);
        ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
        c.budget -= 11;
        st128((reg(c, s2) + 336u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x00155EC0u);
        c.budget -= 2;
        li(c, a0, ld32((reg(c, s2) + 972u)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00155D9Cu | kUnwind; return true; }
    } else {
        li(c, a0, ld32((reg(c, s2) + 972u)));
        c.budget -= 1;
    }
    c.budget -= 2;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        c.f[12] = ld32((sp0 + 76u)); CALL(0x00263410u, 0x00155DACu);
    }
    c.r[v0].d[0] = ld8((reg(c, s2) + 1680u));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
        c.budget -= 3;
        li(c, a1, sp0 + 76u); CALL(0x00155250u, 0x00155ED4u);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00155DB8u | kUnwind; return true; }
    }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
}

// FUN_00155F30: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14F060, 1523F0, 318610, 34B5A0, 34B6C0, 34C0F0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00155F30(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 144u); sp0 = reg(c, sp);
    c.r[v0].d[0] = 0ull + 0ull;
    st64((sp0 + 80u), c.r[ra].d[0]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a2].d[0] + 0ull;
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    c.r[a3].d[0] = ld16((reg(c, a0) + 1540u));
    c.f[22] = c.f[12];
    c.r[at].d[0] = 0ll < c.r[a3].sd[0] ? 1ull : 0ull;
    c.budget -= 18;
    { const bool t = c.r[at].d[0] == 0ull; c.r[a0].d[0] = c.r[a3].d[0] + 0ull;
        if (!t) {
            li(c, a2, ld32((reg(c, s3) + 1536u)));
            c.r[a1].d[0] = c.r[s2].d[0] & 65535ull;
            c.budget -= 2;
            { bool again;
            do {
                c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
                li(c, v1, reg(c, a0) + reg(c, v1));
                li(c, v1, static_cast<std::uint32_t>(sx(reg(c, v1)) >> 1));
                c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                li(c, v1, reg(c, a0) << 1);
                li(c, v1, reg(c, a2) + reg(c, v1));
                c.r[v1].d[0] = ld16((reg(c, v1)));
                c.r[at].d[0] = c.r[v1].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
                c.budget -= 10;
                if (c.r[at].d[0] != 0ull) {
                    li(c, v0, reg(c, a0) + 1u);
                    c.budget -= 3;
                    { const bool t = 0ull == 0ull; c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;  if (t) { goto L_00155FC0; } }
                }
                c.r[a3].d[0] = c.r[a0].d[0] + 0ull;
                c.budget -= 2;
L_00155FC0:;
                c.r[a0].d[0] = c.r[a3].d[0] & 65535ull;
                c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[v1].d[0] = c.r[v1].sd[0] < c.r[a0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00155F80u | kUnwind; return true; } }
            } while (again); }
            c.budget -= 1;
        }
    }
    li(c, v1, ld32((reg(c, s3) + 1536u)));
    c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[a1].d[0] = c.r[s2].d[0] & 65535ull;
    li(c, a0, reg(c, a0) << 1);
    li(c, v1, reg(c, v1) + reg(c, a0));
    c.r[v1].d[0] = ld16((reg(c, v1)));
    c.budget -= 8;
    if (c.r[a1].d[0] == c.r[v1].d[0]) {
        c.budget -= 2;
        c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
    } else {
        c.r[v0].d[0] = 0ull + 0ull;
        c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
        c.budget -= 2;
    }
    c.r[v0].d[0] = ld8((reg(c, s3) + 1572u));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
        c.budget -= 3;
        li(c, a1, 0u + 1u); CALL(0x0014F060u, 0x0015611Cu);
        c.f[21] = ld32((reg(c, v0) + 116u));
        li(c, a1, ld32((reg(c, s3) + 880u)));
        c.r[v1].d[0] = c.r[s0].d[0] & 65535ull;
        li(c, a0, sp0 + 112u);
        li(c, v1, reg(c, v1) << 6);
        c.f[12] = 0u;
        li(c, v0, ld32((reg(c, s3) + 1532u)));
        c.f[20] = ld32((reg(c, a1) + 52u));
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, ld32((reg(c, v0) + 52u)));
        c.budget -= 12;
        li(c, a1, reg(c, v0) + 16u); CALL(0x00318610u, 0x0015614Cu);
        li(c, v0, ld32((reg(c, s3) + 880u)));
        li(c, v1, sp0 + 112u);
        c.f[1] = ld32((reg(c, v1) + 4u));
        c.f[2] = fp::ee::sub(c.fcr31, c.f[21], c.f[20]);
        c.f[0] = ld32((reg(c, v0) + 52u));
        c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 9;
        st32((reg(c, v0) + 52u), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0015601Cu | kUnwind; return true; }
    } else {
        li(c, v0, 0u + 1u);
        st8((reg(c, s3) + 1572u), static_cast<std::uint8_t>(reg(c, v0)));
        c.budget -= 2;
    }
    li(c, v0, ld32((reg(c, s3) + 1532u)));
    c.r[v1].d[0] = c.r[s0].d[0] & 65535ull;
    li(c, v1, reg(c, v1) << 6);
    c.r[a2].d[0] = c.r[s1].d[0] + 0ull;
    c.f[12] = c.f[22];
    li(c, a0, reg(c, s3) + 704u);
    c.budget -= 8;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x001523F0u, 0x0015603Cu);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 96u), 0u);
    st32((sp0 + 108u), reg(c, v0));
    st32((sp0 + 100u), 0u);
    st32((sp0 + 104u), 0u);
    ld128((sp0 + 96u) & ~15u, c.r[v0]);
    st128((reg(c, s3) + 848u) & ~15u, c.r[v0]);
    st16((reg(c, s3) + 1542u), static_cast<std::uint16_t>(reg(c, s0)));
    st16((reg(c, s3) + 1544u), static_cast<std::uint16_t>(reg(c, s2)));
    c.budget -= 11;
    c.r[a0].d[0] = ld16((reg(c, s3) + 1544u)); CALL(0x0034C0F0u, 0x00156068u);
    c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, a0, reg(c, s3) + 916u);
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    li(c, a1, sp0 + 142u);
    c.budget -= 6;
    st16((sp0 + 142u), static_cast<std::uint16_t>(reg(c, v0))); CALL(0x0034B6C0u, 0x00156080u);
    st32((reg(c, s3) + 952u), reg(c, v0));
    li(c, v1, ld32((reg(c, s3) + 952u)));
    c.budget -= 4;
    if (c.r[v1].d[0] == 0ull) {
        li(c, a0, ld32((reg(c, s3) + 948u)));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            li(c, a1, sp0 + 142u); CALL(0x0034B6C0u, 0x001560A4u);
            st32((reg(c, s3) + 952u), reg(c, v0));
            c.budget -= 1;
        }
    }
    li(c, v1, ld32((reg(c, s3) + 952u)));
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        li(c, a0, reg(c, s3) + 916u);
        c.budget -= 3;
        li(c, a1, reg(c, gp) - 32588u); CALL(0x0034B6C0u, 0x0015617Cu);
        c.budget -= 2;
        st32((reg(c, s3) + 952u), reg(c, v0));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x001560B4u | kUnwind; return true; }
    }
    li(c, v1, static_cast<std::uint32_t>(sx(reg(c, s0)) >> 8));
    c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    st16((sp0 + 140u), static_cast<std::uint16_t>(reg(c, v1)));
    c.r[a0].d[0] = ld16((sp0 + 140u));
    c.r[v1].d[0] = c.r[a0].sd[0] < 9ll ? 1ull : 0ull;
    c.budget -= 7;
    if (c.r[v1].d[0] != 0ull) {
        li(c, a0, reg(c, s3) + 916u);
        c.budget -= 3;
        li(c, a1, sp0 + 140u); CALL(0x0034B5A0u, 0x00156190u);
        c.budget -= 2;
        st32((reg(c, s3) + 956u), reg(c, v0));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00156108u | kUnwind; return true; }
    } else {
        li(c, v1, ld32((reg(c, s3) + 948u)));
        c.budget -= 3;
        if (c.r[v1].d[0] == 0ull) {
            c.r[ra].d[0] = ld64((sp0 + 80u));
            c.budget -= 1;
            c.f[22] = ld32((sp0 + 8u));
            ld128((sp0 + 64u) & ~15u, c.r[s3]);
            c.f[21] = ld32((sp0 + 4u));
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            c.f[20] = ld32((sp0));
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 9;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
        }
        li(c, v1, ld32((reg(c, v1) + 28u)));
        li(c, a0, reg(c, a0) - 9u);
        c.budget -= 4;
        { const bool t = c.r[v1].d[0] == 0ull; c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
            if (!t) {
                li(c, v1, ld32((reg(c, v1) + 12u)));
                c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
                li(c, a0, reg(c, a0) << 6);
                c.budget -= 5;
                li(c, v1, reg(c, v1) + reg(c, a0));
            } else {
                c.r[v1].d[0] = 0ull + 0ull;
                c.budget -= 1;
            }
        }
        st32((reg(c, s3) + 956u), reg(c, v1));
        c.budget -= 1;
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
}

// FUN_001561C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1523F0, 34B5A0, 34B6C0, 34C0F0. Evidencia: traduccion. Confianza: baja.
bool vec_func_001561C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    c.r[v0].d[0] = 0ull + 0ull;
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0] + 0ull;
    c.r[t0].d[0] = ld16((reg(c, a0) + 1540u));
    c.r[at].d[0] = 0ll < c.r[t0].sd[0] ? 1ull : 0ull;
    c.budget -= 12;
    { const bool t = c.r[at].d[0] == 0ull; c.r[a0].d[0] = c.r[t0].d[0] + 0ull;
        if (!t) {
            li(c, a3, ld32((reg(c, s2) + 1536u)));
            c.r[a1].d[0] = c.r[s1].d[0] & 65535ull;
            c.budget -= 2;
            { bool again;
            do {
                c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
                li(c, v1, reg(c, a0) + reg(c, v1));
                li(c, v1, static_cast<std::uint32_t>(sx(reg(c, v1)) >> 1));
                c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                li(c, v1, reg(c, a0) << 1);
                li(c, v1, reg(c, a3) + reg(c, v1));
                c.r[v1].d[0] = ld16((reg(c, v1)));
                c.r[at].d[0] = c.r[v1].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
                c.budget -= 10;
                if (c.r[at].d[0] != 0ull) {
                    li(c, v0, reg(c, a0) + 1u);
                    c.budget -= 3;
                    { const bool t = 0ull == 0ull; c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;  if (t) { goto L_00156238; } }
                }
                c.r[t0].d[0] = c.r[a0].d[0] + 0ull;
                c.budget -= 2;
L_00156238:;
                c.r[a0].d[0] = c.r[t0].d[0] & 65535ull;
                c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[v1].d[0] = c.r[v1].sd[0] < c.r[a0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001561F8u | kUnwind; return true; } }
            } while (again); }
            c.budget -= 1;
        }
    }
    li(c, v1, ld32((reg(c, s2) + 1536u)));
    c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[a1].d[0] = c.r[s1].d[0] & 65535ull;
    li(c, a0, reg(c, a0) << 1);
    li(c, v1, reg(c, v1) + reg(c, a0));
    c.r[v1].d[0] = ld16((reg(c, v1)));
    c.budget -= 8;
    if (c.r[a1].d[0] == c.r[v1].d[0]) {
        c.budget -= 2;
        c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
    } else {
        c.r[v0].d[0] = 0ull + 0ull;
        c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
        c.budget -= 2;
    }
    li(c, a0, reg(c, s2) + 704u);
    li(c, v0, ld32((reg(c, s2) + 1532u)));
    li(c, v1, reg(c, s0) << 6);
    c.budget -= 5;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x001523F0u, 0x00156294u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 64u), 0u);
    st32((sp0 + 76u), reg(c, v0));
    st32((sp0 + 68u), 0u);
    st32((sp0 + 72u), 0u);
    ld128((sp0 + 64u) & ~15u, c.r[v0]);
    st128((reg(c, s2) + 848u) & ~15u, c.r[v0]);
    st16((reg(c, s2) + 1542u), static_cast<std::uint16_t>(reg(c, s0)));
    st16((reg(c, s2) + 1544u), static_cast<std::uint16_t>(reg(c, s1)));
    c.budget -= 11;
    c.r[a0].d[0] = ld16((reg(c, s2) + 1544u)); CALL(0x0034C0F0u, 0x001562C0u);
    c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, a0, reg(c, s2) + 916u);
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    li(c, a1, sp0 + 94u);
    c.budget -= 6;
    st16((sp0 + 94u), static_cast<std::uint16_t>(reg(c, v0))); CALL(0x0034B6C0u, 0x001562D8u);
    st32((reg(c, s2) + 952u), reg(c, v0));
    li(c, v1, ld32((reg(c, s2) + 952u)));
    c.budget -= 4;
    if (c.r[v1].d[0] == 0ull) {
        li(c, a0, ld32((reg(c, s2) + 948u)));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            li(c, a1, sp0 + 94u); CALL(0x0034B6C0u, 0x001562FCu);
            st32((reg(c, s2) + 952u), reg(c, v0));
            c.budget -= 1;
        }
    }
    li(c, v1, ld32((reg(c, s2) + 952u)));
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        li(c, a0, reg(c, s2) + 916u);
        c.budget -= 3;
        li(c, a1, reg(c, gp) - 32588u); CALL(0x0034B6C0u, 0x00156374u);
        c.budget -= 2;
        st32((reg(c, s2) + 952u), reg(c, v0));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0015630Cu | kUnwind; return true; }
    }
    li(c, v1, static_cast<std::uint32_t>(sx(reg(c, s0)) >> 8));
    c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    st16((sp0 + 92u), static_cast<std::uint16_t>(reg(c, v1)));
    c.r[a0].d[0] = ld16((sp0 + 92u));
    c.r[v1].d[0] = c.r[a0].sd[0] < 9ll ? 1ull : 0ull;
    c.budget -= 7;
    if (c.r[v1].d[0] != 0ull) {
        li(c, a0, reg(c, s2) + 916u);
        c.budget -= 3;
        li(c, a1, sp0 + 92u); CALL(0x0034B5A0u, 0x00156388u);
        c.budget -= 2;
        st32((reg(c, s2) + 956u), reg(c, v0));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00156360u | kUnwind; return true; }
    } else {
        li(c, v1, ld32((reg(c, s2) + 948u)));
        c.budget -= 3;
        if (c.r[v1].d[0] == 0ull) {
            c.r[ra].d[0] = ld64((sp0 + 48u));
            c.budget -= 1;
            ld128((sp0 + 32u) & ~15u, c.r[s2]);
            ld128((sp0 + 16u) & ~15u, c.r[s1]);
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 5;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
        }
        li(c, v1, ld32((reg(c, v1) + 28u)));
        li(c, a0, reg(c, a0) - 9u);
        c.budget -= 4;
        { const bool t = c.r[v1].d[0] == 0ull; c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
            if (!t) {
                li(c, v1, ld32((reg(c, v1) + 12u)));
                c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
                li(c, a0, reg(c, a0) << 6);
                c.budget -= 5;
                li(c, v1, reg(c, v1) + reg(c, a0));
            } else {
                c.r[v1].d[0] = 0ull + 0ull;
                c.budget -= 1;
            }
        }
        st32((reg(c, s2) + 956u), reg(c, v1));
        c.budget -= 1;
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
}

// FUN_001564D0: guarda el float +12 de a1 en la pila y llama a FUN_001502A0(a0, &float); copia *a1 a +512 de a0 y llama a
// FUN_0034B4E0(a0 + 916, a1) y, si +948 no es 0, a FUN_0034B4E0(*(a0 + 948), a1). Confianza: baja.
bool object_update_with_vec4_and_float(Cpu &c, std::uint32_t depth) {
    enter(c, 64, 32);
    c.f[0] = ld32(reg(c, a1) + 12u);
    save(c, s1, 16);
    save(c, s0, 0);
    move(c, s1, a0);
    move(c, s0, a1);
    st32(reg(c, sp) + 60u, c.f[0]);
    c.budget -= 10;
    li(c, a1, reg(c, sp) + 60u);
    CALL(0x001502A0u, 0x001564F8u);
    ld128(reg(c, s0) & ~15u, c.r[v0]);
    li(c, a0, reg(c, s1) + 916u);
    move(c, a1, s0);
    c.budget -= 5;
    st128((reg(c, s1) + 512u) & ~15u, c.r[v0]);
    CALL(0x0034B4E0u, 0x0015650Cu);
    li(c, a0, ld32(reg(c, s1) + 948u));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        move(c, a1, s0);
        CALL(0x0034B4E0u, 0x00156520u);
    }
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 64);
}

bool object_copy_mat4_from_880_then_call(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 16u);
    st64(reg(c, sp), c.r[ra].d[0]);
    li(c, v1, ld32(reg(c, a0) + 880u));
    for (unsigned i = 0; i < 4; ++i) {
        ld128((reg(c, v1) + 16u * i) & ~15u, c.r[v0]);
        st128((reg(c, a0) + 288u + 16u * i) & ~15u, c.r[v0]);
    }
    c.budget -= 13;
    li(c, a0, reg(c, a0) + 288u);
    CALL(0x003189D0u, 0x00156574u);
    restore_ra(c, 0);
    c.budget -= 3;
    return leave(c, 16);
}

// FUN_00157730: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100270, 100480, 137320, 137920, 1D86A0, 1D8740; 12 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00157730(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
    st64((sp0 + 80u), c.r[ra].d[0]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    st16((reg(c, a0) + 886u), static_cast<std::uint16_t>(reg(c, a1)));
    c.r[a0].d[0] = ld16((reg(c, a0) + 886u));
    c.r[v0].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
    c.budget -= 14;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = 0ull + 0ull;
        if (t) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00157780u | kUnwind; return true; }
        } else {
            c.r[at].d[0] = c.r[a0].sd[0] < 38ll ? 1ull : 0ull;
            c.budget -= 3;
            if (c.r[at].d[0] != 0ull) {
                c.budget -= 2;
                c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            } else {
                c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(2ll);
                c.budget -= 1;
            }
        }
    }
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, a2, 0u + 2u);
    c.budget -= 4;
    if (c.r[v0].d[0] == c.r[a2].d[0]) {
        li(c, v1, reg(c, a0) - 100u);
        c.r[v0].sd[0] = sx(0x00460000u);
        c.r[a2].d[0] = c.r[v1].d[0] & 65535ull;
        li(c, v0, reg(c, v0) - 17104u);
        li(c, v1, reg(c, a2) << 1);
        li(c, v1, reg(c, v1) + reg(c, a2));
        li(c, v1, reg(c, v1) << 2);
        c.budget -= 9;
        li(c, s0, reg(c, v0) + reg(c, v1));
    } else {
        li(c, v1, ld32((reg(c, s4) + 892u)));
        li(c, v0, 0u + 3u);
        c.budget -= 4;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            c.budget -= 2;
            if (c.r[v1].d[0] != c.r[a2].d[0]) {
                li(c, v0, 0u + 1u);
                c.budget -= 3;
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; c.r[a2].d[0] = c.r[a0].d[0] & 65535ull;  if (t) { goto L_00157840; } }
                }
                c.r[a2].d[0] = c.r[a0].d[0] & 65535ull;
                c.r[v0].sd[0] = sx(0x00460000u);
                li(c, v1, reg(c, a2) << 1);
                li(c, v0, reg(c, v0) - 18320u);
                li(c, v1, reg(c, v1) + reg(c, a2));
                li(c, v1, reg(c, v1) << 2);
                c.budget -= 8;
                { const bool t = 0ull == 0ull; li(c, s0, reg(c, v0) + reg(c, v1));  if (t) { goto L_00157858; } }
            }
            c.r[a2].d[0] = c.r[a0].d[0] & 65535ull;
            c.r[v0].sd[0] = sx(0x00460000u);
            li(c, v1, reg(c, a2) << 1);
            li(c, v0, reg(c, v0) - 17856u);
            li(c, v1, reg(c, v1) + reg(c, a2));
            li(c, v1, reg(c, v1) << 2);
            c.budget -= 8;
            { const bool t = 0ull == 0ull; li(c, s0, reg(c, v0) + reg(c, v1));  if (t) { goto L_00157858; } }
        }
        c.r[a2].d[0] = c.r[a0].d[0] & 65535ull;
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v1, reg(c, a2) << 1);
        li(c, v0, reg(c, v0) - 17392u);
        li(c, v1, reg(c, v1) + reg(c, a2));
        li(c, v1, reg(c, v1) << 2);
        c.budget -= 8;
        { const bool t = 0ull == 0ull; li(c, s0, reg(c, v0) + reg(c, v1));  if (t) { goto L_00157858; } }
L_00157840:;
        c.r[v0].sd[0] = sx(0x00460000u);
        li(c, v1, reg(c, a2) << 1);
        li(c, v0, reg(c, v0) - 18784u);
        li(c, v1, reg(c, v1) + reg(c, a2));
        li(c, v1, reg(c, v1) << 2);
        li(c, s0, reg(c, v0) + reg(c, v1));
        c.budget -= 6;
    }
L_00157858:;
    c.r[v0].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull + 0ull;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0015787Cu | kUnwind; return true; }
    } else {
        c.r[at].d[0] = c.r[a0].sd[0] < 38ll ? 1ull : 0ull;
        c.budget -= 3;
        if (c.r[at].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        } else {
            c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(2ll);
            c.budget -= 1;
        }
    }
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, v0, 0u + 2u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00157A50; } }
    c.r[a1].d[0] = c.r[a0].d[0] & 65535ull;
    c.r[v1].sd[0] = sx(0x00460000u);
    li(c, v1, reg(c, v1) - 16880u);
    li(c, a0, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a0));
    li(c, v0, ld32((reg(c, s4) + 892u)));
    c.budget -= 8;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s2, ld32((reg(c, v1))));
        if (!t) {
            li(c, v0, 0u + 7003u);
            c.budget -= 3;
            if (c.r[s2].d[0] == c.r[v0].d[0]) {
                li(c, s2, 0u + 7079u);
                c.budget -= 1;
            }
        }
    }
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, v1, reg(c, a1) << 3);
    li(c, v0, reg(c, v0) - 19088u);
    li(c, s1, reg(c, v0) + reg(c, v1));
    c.budget -= 4;
L_001578CC:;
    li(c, v0, reg(c, s4) + 900u);
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    st32((reg(c, s4) + 1044u), reg(c, v0));
    li(c, t9, ld32((reg(c, s4) + 1064u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 7;
    li(c, a0, reg(c, s4) + 1048u); VCALL(0x001578E8u);
    c.budget -= 2;
    CALL(0x00137920u, 0x001578F0u);
    li(c, a0, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    li(c, a1, reg(c, s4) + 984u); CALL(0x00137320u, 0x001578FCu);
    li(c, t9, ld32((reg(c, s4) + 1064u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 4;
    li(c, a0, reg(c, s4) + 1048u); VCALL(0x0015790Cu);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00100270u, 0x00157914u);
    li(c, a2, ld32((reg(c, s4) + 1044u)));
    li(c, a1, 0u + 1u);
    li(c, v1, reg(c, s4) + 904u);
    st32((reg(c, a2)), reg(c, v0));
    st8((reg(c, s4) + 1068u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s4) + 976u), static_cast<std::uint8_t>(reg(c, a1)));
    li(c, a1, ld32((reg(c, s0))));
    st32((reg(c, s4) + 1132u), reg(c, v1));
    li(c, t9, ld32((reg(c, s4) + 1152u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 12;
    li(c, a0, reg(c, s4) + 1136u); VCALL(0x00157944u);
    c.budget -= 2;
    CALL(0x00137920u, 0x0015794Cu);
    li(c, a0, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    li(c, a1, reg(c, s4) + 1072u); CALL(0x00137320u, 0x00157958u);
    li(c, t9, ld32((reg(c, s4) + 1152u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 4;
    li(c, a0, reg(c, s4) + 1136u); VCALL(0x00157968u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00100480u, 0x00157970u);
    li(c, a0, ld32((reg(c, s4) + 1132u)));
    li(c, v1, 0u + 1u);
    st32((reg(c, a0)), reg(c, v0));
    st8((reg(c, s4) + 1156u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s4) + 977u), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, a1, ld32((reg(c, s0) + 4u)));
    c.budget -= 8;
    if (c.r[a1].d[0] != 0ull) {
        li(c, v0, reg(c, s4) + 928u);
        st32((reg(c, s4) + 1220u), reg(c, v0));
        li(c, t9, ld32((reg(c, s4) + 1240u)));
        li(c, t9, ld32((reg(c, t9) + 12u)));
        c.budget -= 6;
        li(c, a0, reg(c, s4) + 1224u); VCALL(0x00157AECu);
        c.budget -= 2;
        CALL(0x00137920u, 0x00157AF4u);
        li(c, a0, ld32((reg(c, v0) + 8u)));
        c.budget -= 3;
        li(c, a1, reg(c, s4) + 1160u); CALL(0x00137320u, 0x00157B00u);
        li(c, t9, ld32((reg(c, s4) + 1240u)));
        li(c, t9, ld32((reg(c, t9) + 32u)));
        c.budget -= 4;
        li(c, a0, reg(c, s4) + 1224u); VCALL(0x00157B10u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00100270u, 0x00157B18u);
        li(c, a0, ld32((reg(c, s4) + 1220u)));
        li(c, v1, 0u + 1u);
        st32((reg(c, a0)), reg(c, v0));
        st8((reg(c, s4) + 1244u), static_cast<std::uint8_t>(0u));
        c.budget -= 6;
        st8((reg(c, s4) + 978u), static_cast<std::uint8_t>(reg(c, v1)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00157990u | kUnwind; return true; }
    }
    li(c, a1, ld32((reg(c, s0) + 8u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, v0, reg(c, s4) + 932u);
        st32((reg(c, s4) + 1308u), reg(c, v0));
        li(c, t9, ld32((reg(c, s4) + 1328u)));
        li(c, t9, ld32((reg(c, t9) + 12u)));
        c.budget -= 6;
        li(c, a0, reg(c, s4) + 1312u); VCALL(0x00157B48u);
        c.budget -= 2;
        CALL(0x00137920u, 0x00157B50u);
        li(c, a0, ld32((reg(c, v0) + 8u)));
        c.budget -= 3;
        li(c, a1, reg(c, s4) + 1248u); CALL(0x00137320u, 0x00157B5Cu);
        li(c, t9, ld32((reg(c, s4) + 1328u)));
        li(c, t9, ld32((reg(c, t9) + 32u)));
        c.budget -= 4;
        li(c, a0, reg(c, s4) + 1312u); VCALL(0x00157B6Cu);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00100480u, 0x00157B74u);
        li(c, a0, ld32((reg(c, s4) + 1308u)));
        li(c, v1, 0u + 1u);
        st32((reg(c, a0)), reg(c, v0));
        st8((reg(c, s4) + 1332u), static_cast<std::uint8_t>(0u));
        c.budget -= 6;
        st8((reg(c, s4) + 979u), static_cast<std::uint8_t>(reg(c, v1)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0015799Cu | kUnwind; return true; }
    }
    c.budget -= 2;
    if (c.r[s1].d[0] != 0ull) {
        c.budget -= 2;
        if (c.r[s3].d[0] != 0ull) {
            li(c, a1, ld32((reg(c, s1))));
            li(c, v0, reg(c, s4) + 960u);
            st32((reg(c, s4) + 1396u), reg(c, v0));
            li(c, t9, ld32((reg(c, s4) + 1416u)));
            li(c, t9, ld32((reg(c, t9) + 12u)));
            c.budget -= 7;
            li(c, a0, reg(c, s4) + 1400u); VCALL(0x00157BA8u);
            c.budget -= 2;
            CALL(0x00137920u, 0x00157BB0u);
            li(c, a0, ld32((reg(c, v0) + 8u)));
            c.budget -= 3;
            li(c, a1, reg(c, s4) + 1336u); CALL(0x00137320u, 0x00157BBCu);
            li(c, t9, ld32((reg(c, s4) + 1416u)));
            li(c, t9, ld32((reg(c, t9) + 32u)));
            c.budget -= 4;
            li(c, a0, reg(c, s4) + 1400u); VCALL(0x00157BCCu);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00100480u, 0x00157BD4u);
            li(c, a0, ld32((reg(c, s4) + 1396u)));
            li(c, v1, 0u + 1u);
            st32((reg(c, a0)), reg(c, v0));
            st8((reg(c, s4) + 1420u), static_cast<std::uint8_t>(0u));
            c.budget -= 6;
            st8((reg(c, s4) + 980u), static_cast<std::uint8_t>(reg(c, v1)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x001579ACu | kUnwind; return true; }
        }
        c.r[v1].d[0] = ld8((reg(c, s4) + 898u));
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            li(c, a1, ld32((reg(c, s1) + 4u)));
            c.budget -= 3;
            if (c.r[a1].d[0] != 0ull) {
                li(c, v0, reg(c, s4) + 964u);
                st32((reg(c, s4) + 1484u), reg(c, v0));
                li(c, t9, ld32((reg(c, s4) + 1504u)));
                li(c, t9, ld32((reg(c, t9) + 12u)));
                c.budget -= 6;
                li(c, a0, reg(c, s4) + 1488u); VCALL(0x001579DCu);
                c.budget -= 2;
                CALL(0x00137920u, 0x001579E4u);
                li(c, a0, ld32((reg(c, v0) + 8u)));
                c.budget -= 3;
                li(c, a1, reg(c, s4) + 1424u); CALL(0x00137320u, 0x001579F0u);
                li(c, t9, ld32((reg(c, s4) + 1504u)));
                li(c, t9, ld32((reg(c, t9) + 32u)));
                c.budget -= 4;
                li(c, a0, reg(c, s4) + 1488u); VCALL(0x00157A00u);
                c.budget -= 2;
                c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00100480u, 0x00157A08u);
                li(c, a0, ld32((reg(c, s4) + 1484u)));
                li(c, v1, 0u + 1u);
                st32((reg(c, a0)), reg(c, v0));
                st8((reg(c, s4) + 1508u), static_cast<std::uint8_t>(0u));
                st8((reg(c, s4) + 981u), static_cast<std::uint8_t>(reg(c, v1)));
                c.budget -= 5;
            }
        }
    }
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 96u), 0u);
    st32((sp0 + 108u), reg(c, v1));
    st32((sp0 + 100u), 0u);
    st32((sp0 + 104u), 0u);
    ld128((sp0 + 96u) & ~15u, c.r[v1]);
    st128((reg(c, s4) + 1552u) & ~15u, c.r[v1]);
    c.budget -= 9;
    st8((reg(c, s4) + 884u), static_cast<std::uint8_t>(0u));
    c.r[ra].d[0] = ld64((sp0 + 80u));
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 8;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 112u);  c.pc = to; return true; }
L_00157A50:;
    c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, v1, reg(c, v1) - 100u);
    li(c, v0, reg(c, v0) - 16560u);
    c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.budget -= 9;
    li(c, s2, ld32((reg(c, v0)))); CALL(0x001D86A0u, 0x00157A74u);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[v1].sd[0] < 29ll ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull + 0ull;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00157A9Cu | kUnwind; return true; }
    } else {
        c.r[at].d[0] = c.r[v1].sd[0] < 38ll ? 1ull : 0ull;
        c.budget -= 3;
        if (c.r[at].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        } else {
            c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(2ll);
            c.budget -= 1;
        }
    }
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, v0, 0u + 2u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001578CCu | kUnwind; return true; } goto L_001578CC; } }
    c.budget -= 2;
    c.r[a0].d[0] = ld16((reg(c, s4) + 886u)); CALL(0x001D8740u, 0x00157AB4u);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, v1, reg(c, v1) << 3);
    li(c, v0, reg(c, v0) - 19088u);
    c.budget -= 6;
    { const bool t = 0ull == 0ull; li(c, s1, reg(c, v0) + reg(c, v1));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001578CCu | kUnwind; return true; } goto L_001578CC; } }
}

// FUN_00157FB0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 34C0C0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00157FB0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    li(c, v0, 0u + 255u);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    st8((reg(c, a0) + 884u), static_cast<std::uint8_t>(0u));
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    st8((reg(c, a0) + 885u), static_cast<std::uint8_t>(0u));
    st16((reg(c, a0) + 886u), static_cast<std::uint16_t>(reg(c, v0)));
    st32((reg(c, a0) + 892u), 0u);
    st16((reg(c, a0) + 896u), static_cast<std::uint16_t>(0u));
    st8((reg(c, a0) + 898u), static_cast<std::uint8_t>(0u));
    st32((reg(c, a0) + 900u), 0u);
    st32((reg(c, a0) + 904u), 0u);
    st32((reg(c, a0) + 908u), 0u);
    st32((reg(c, a0) + 912u), 0u);
    c.budget -= 17;
    li(c, a0, reg(c, s0) + 916u); CALL(0x0034C0C0u, 0x00157FF4u);
    st32((reg(c, s0) + 948u), 0u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((reg(c, s0) + 952u), 0u);
    c.budget -= 3;
    c.r[a0].d[0] = 0ull | 65535ull;
    st32((reg(c, s0) + 956u), 0u);
    st32((reg(c, s0) + 960u), 0u);
    st32((reg(c, s0) + 964u), 0u);
    st8((reg(c, s0) + 976u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 977u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 978u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 979u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 980u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 981u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 1512u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 1513u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 1516u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s0) + 1520u), 0u);
    st32((reg(c, s0) + 1524u), 0u);
    st32((reg(c, s0) + 1528u), 0u);
    st16((reg(c, s0) + 1540u), static_cast<std::uint16_t>(0u));
    st32((reg(c, s0) + 1532u), 0u);
    st32((reg(c, s0) + 1536u), 0u);
    st16((reg(c, s0) + 1542u), static_cast<std::uint16_t>(reg(c, a0)));
    st16((reg(c, s0) + 1544u), static_cast<std::uint16_t>(reg(c, a0)));
    st8((reg(c, s0) + 1568u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 1569u), static_cast<std::uint8_t>(0u));
    st16((reg(c, s0) + 1570u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s0) + 1514u), static_cast<std::uint16_t>(0u));
    st32((reg(c, s0) + 968u), 0u);
    st32((reg(c, s0) + 972u), 0u);
    st32((sp0 + 44u), reg(c, v1));
    st32((sp0 + 32u), 0u);
    st32((sp0 + 36u), 0u);
    st32((sp0 + 40u), 0u);
    ld128((sp0 + 32u) & ~15u, c.r[v1]);
    c.budget -= 32;
    st8((reg(c, s0) + 1680u), static_cast<std::uint8_t>(0u));
    st128((reg(c, s0) + 1664u) & ~15u, c.r[v1]);
    st32((reg(c, s0) + 1576u), 0u);
    st8((reg(c, s0) + 1572u), static_cast<std::uint8_t>(0u));
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 8;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 48u);  c.pc = to; return true; }
}

// FUN_00158230: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 13EF40, 14F080, 14FAC0, 1500E0, 152CC0, 34B1D0, 34B5A0, 34B6C0; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00158230(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    st64((sp0 + 80u), c.r[ra].d[0]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    c.r[v0].d[0] = ld16((reg(c, a1) + 886u));
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull;
    st16((reg(c, a0) + 886u), static_cast<std::uint16_t>(reg(c, v0)));
    li(c, v0, ld32((reg(c, a1) + 892u)));
    st32((reg(c, a0) + 892u), reg(c, v0));
    c.r[v0].d[0] = ld16((reg(c, a1) + 896u));
    st16((reg(c, a0) + 896u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[v0].d[0] = ld8((reg(c, a1) + 898u));
    st8((reg(c, a0) + 898u), static_cast<std::uint8_t>(reg(c, v0)));
    li(c, v0, ld32((reg(c, a1) + 900u)));
    st32((reg(c, a0) + 900u), reg(c, v0));
    li(c, v0, ld32((reg(c, a1) + 904u)));
    st32((reg(c, a0) + 904u), reg(c, v0));
    li(c, v0, ld32((reg(c, a1) + 908u)));
    st32((reg(c, a0) + 908u), reg(c, v0));
    li(c, v0, ld32((reg(c, a1) + 912u)));
    st32((reg(c, a0) + 912u), reg(c, v0));
    li(c, a1, reg(c, s0) + 916u);
    c.budget -= 28;
    li(c, a0, reg(c, s1) + 916u); CALL(0x0034B1D0u, 0x001582A0u);
    li(c, a0, reg(c, s1) + 916u);
    li(c, a1, sp0 + 158u);
    c.budget -= 4;
    st16((sp0 + 158u), static_cast<std::uint16_t>(0u)); CALL(0x0034B6C0u, 0x001582B0u);
    st32((reg(c, s1) + 952u), reg(c, v0));
    li(c, v0, ld32((reg(c, s1) + 952u)));
    c.budget -= 4;
    if (c.r[v0].d[0] == 0ull) {
        li(c, a0, ld32((reg(c, s1) + 948u)));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            li(c, a1, sp0 + 158u); CALL(0x0034B6C0u, 0x001582D4u);
            st32((reg(c, s1) + 952u), reg(c, v0));
            c.budget -= 1;
        }
    }
    li(c, v0, ld32((reg(c, s1) + 952u)));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        li(c, a0, reg(c, s1) + 916u);
        c.budget -= 3;
        li(c, a1, reg(c, gp) - 32588u); CALL(0x0034B6C0u, 0x0015850Cu);
        c.budget -= 2;
        st32((reg(c, s1) + 952u), reg(c, v0));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x001582E4u | kUnwind; return true; }
    }
    li(c, a0, reg(c, s1) + 916u);
    li(c, a1, sp0 + 156u);
    c.budget -= 4;
    st16((sp0 + 156u), static_cast<std::uint16_t>(0u)); CALL(0x0034B5A0u, 0x001582F4u);
    st32((reg(c, s1) + 956u), reg(c, v0));
    li(c, v1, ld32((reg(c, s0) + 960u)));
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 140u), reg(c, v0));
    st32((sp0 + 128u), 0u);
    st32((sp0 + 132u), 0u);
    st32((sp0 + 136u), 0u);
    ld128((sp0 + 128u) & ~15u, c.r[v0]);
    st32((reg(c, s1) + 960u), reg(c, v1));
    li(c, v1, ld32((reg(c, s0) + 964u)));
    st32((reg(c, s1) + 964u), reg(c, v1));
    c.r[v1].d[0] = ld8((reg(c, s0) + 976u));
    st8((reg(c, s1) + 976u), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[v1].d[0] = ld8((reg(c, s0) + 977u));
    st8((reg(c, s1) + 977u), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[v1].d[0] = ld8((reg(c, s0) + 978u));
    st8((reg(c, s1) + 978u), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[v1].d[0] = ld8((reg(c, s0) + 979u));
    st8((reg(c, s1) + 979u), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[v1].d[0] = ld8((reg(c, s0) + 980u));
    st8((reg(c, s1) + 980u), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[v1].d[0] = ld8((reg(c, s0) + 981u));
    st8((reg(c, s1) + 981u), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[v1].d[0] = ld8((reg(c, s0) + 1512u));
    st8((reg(c, s1) + 1512u), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[v1].d[0] = ld8((reg(c, s0) + 1513u));
    st8((reg(c, s1) + 1513u), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[v1].d[0] = ld8((reg(c, s0) + 1516u));
    st8((reg(c, s1) + 1516u), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, v1, ld32((reg(c, s0) + 1520u)));
    st32((reg(c, s1) + 1520u), reg(c, v1));
    li(c, v1, ld32((reg(c, s0) + 1524u)));
    st32((reg(c, s1) + 1524u), reg(c, v1));
    li(c, v1, ld32((reg(c, s0) + 1528u)));
    st32((reg(c, s1) + 1528u), reg(c, v1));
    li(c, v1, ld32((reg(c, s0) + 1536u)));
    st32((reg(c, s1) + 1536u), reg(c, v1));
    c.r[v1].d[0] = ld16((reg(c, s0) + 1542u));
    st16((reg(c, s1) + 1542u), static_cast<std::uint16_t>(reg(c, v1)));
    c.r[v1].d[0] = ld16((reg(c, s0) + 1540u));
    st16((reg(c, s1) + 1540u), static_cast<std::uint16_t>(reg(c, v1)));
    c.r[v1].d[0] = ld16((reg(c, s0) + 1544u));
    st16((reg(c, s1) + 1544u), static_cast<std::uint16_t>(reg(c, v1)));
    c.r[v1].d[0] = ld8((reg(c, s0) + 1568u));
    st8((reg(c, s1) + 1568u), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[v1].d[0] = ld8((reg(c, s0) + 1569u));
    st8((reg(c, s1) + 1569u), static_cast<std::uint8_t>(reg(c, v1)));
    st128((reg(c, s1) + 1552u) & ~15u, c.r[v0]);
    li(c, v0, ld32((reg(c, s0) + 1532u)));
    c.budget -= 51;
    if (c.r[v0].d[0] != 0ull) {
        c.r[s3].d[0] = ld16((reg(c, s1) + 1540u));
        c.r[s4].d[0] = 0ull + 0ull;
        li(c, v0, reg(c, s3) << 6);
        c.budget -= 5;
        li(c, a0, reg(c, v0) + 16u); CALL(0x00100480u, 0x001583D4u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
            if (t) {
                c.r[a1].sd[0] = sx(0x00150000u);
                c.r[a2].sd[0] = sx(0x00150000u);
                c.r[t0].d[0] = c.r[s3].d[0] + 0ull;
                li(c, s4, 0u + 1u);
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                li(c, a1, reg(c, a1) + 11744u);
                li(c, a2, reg(c, a2) + 11344u);
                c.budget -= 9;
                li(c, a3, 0u + 64u); CALL(0x001022A0u, 0x00158538u);
                c.budget -= 2;
                c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
                if (c.budget < 0 && preempt(c)) { c.pc = 0x001583DCu | kUnwind; return true; }
            }
        }
        st32((reg(c, s1) + 1532u), reg(c, s2));
        c.r[v0].d[0] = ld16((reg(c, s1) + 1540u));
        c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 5;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = 0ull + 0ull;
            if (t) {
                { bool again;
                do {
                    c.r[v0].d[0] = c.r[s2].d[0] & 65535ull;
                    li(c, v1, ld32((reg(c, s1) + 1532u)));
                    li(c, a1, reg(c, v0) << 6);
                    li(c, v0, ld32((reg(c, s0) + 1532u)));
                    li(c, a0, reg(c, v1) + reg(c, a1));
                    c.budget -= 7;
                    li(c, a1, reg(c, v0) + reg(c, a1)); CALL(0x00152CC0u, 0x0015855Cu);
                    c.r[v0].d[0] = ld16((reg(c, s1) + 1540u));
                    li(c, v1, reg(c, s2) + 1u);
                    c.r[s2].d[0] = c.r[v1].d[0] & 65535ull;
                    c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 6;
                    again = c.r[v0].d[0] != 0ull;
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00158540u | kUnwind; return true; } }
                } while (again); }
                c.budget -= 2;
                li(c, v0, 0u + 1u);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x001583F4u | kUnwind; return true; }
            } else {
                li(c, v0, 0u + 1u);
                c.budget -= 1;
            }
        }
        st8((reg(c, s1) + 1513u), static_cast<std::uint8_t>(reg(c, v0)));
        c.budget -= 1;
    }
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0014FAC0u, 0x00158404u);
    c.r[v0].sd[0] = sx(0x003E0000u);
    li(c, a1, ld32((reg(c, v0) - 92u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0014F080u, 0x00158414u);
    st16((reg(c, s1) + 864u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[v0].sd[0] = sx(0x003E0000u);
    li(c, a1, ld32((reg(c, v0) - 80u)));
    c.budget -= 5;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0014F080u, 0x00158428u);
    st16((reg(c, s1) + 1580u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[s3].d[0] = 0ull + 0ull;
    c.budget -= 2;
    { bool again;
    do {
        c.r[a2].sd[0] = sx(0x003E0000u);
        li(c, a1, sp0 + 96u);
        li(c, a2, reg(c, a2) - 912u);
        li(c, a0, 0u + 5u);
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
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00158440u | kUnwind; return true; } }
        } while (again); }
        c.r[v1].d[0] = c.r[s3].d[0] & 65535ull;
        c.r[v0].sd[0] = sx(0x003E0000u);
        li(c, s2, reg(c, v1) << 1);
        li(c, v0, reg(c, v0) - 96u);
        li(c, v1, reg(c, s2) + sp0);
        c.r[v1].d[0] = ld16((reg(c, v1) + 96u));
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a1, ld32((reg(c, v0))));
        c.budget -= 11;
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0014F080u, 0x0015848Cu);
        li(c, a0, reg(c, s1) + reg(c, s2));
        li(c, v1, reg(c, s3) + 1u);
        st16((reg(c, a0) + 1582u), static_cast<std::uint16_t>(reg(c, v0)));
        c.r[s3].d[0] = c.r[v1].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[s3].sd[0] < 10ll ? 1ull : 0ull;
        c.budget -= 7;
        again = c.r[v0].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00158430u | kUnwind; return true; } }
    } while (again); }
    c.r[s3].d[0] = 0ull + 0ull;
    c.budget -= 1;
    { bool again;
    do {
        c.r[s2].d[0] = c.r[s3].d[0] & 65535ull;
        c.r[v0].sd[0] = sx(0x003E0000u);
        li(c, v0, reg(c, v0) - 96u);
        li(c, v1, reg(c, s2) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a1, ld32((reg(c, v0))));
        c.budget -= 8;
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0014F080u, 0x001584CCu);
        li(c, v1, reg(c, s3) + 1u);
        li(c, a0, reg(c, s2) << 1);
        c.r[s3].d[0] = c.r[v1].d[0] & 65535ull;
        li(c, a0, reg(c, s1) + reg(c, a0));
        c.r[v1].d[0] = c.r[s3].sd[0] < 23ll ? 1ull : 0ull;
        c.budget -= 7;
        again = c.r[v1].d[0] != 0ull; st16((reg(c, a0) + 1602u), static_cast<std::uint16_t>(reg(c, v0)));
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001584ACu | kUnwind; return true; } }
    } while (again); }
    li(c, v1, ld32((reg(c, s0) + 968u)));
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        li(c, v1, 0u + 1u);
        c.budget -= 1;
        c.budget -= 2;
        st8((reg(c, s1) + 885u), static_cast<std::uint8_t>(reg(c, v1)));
        c.r[ra].d[0] = ld64((sp0 + 80u));
        ld128((sp0 + 64u) & ~15u, c.r[s4]);
        ld128((sp0 + 48u) & ~15u, c.r[s3]);
        ld128((sp0 + 32u) & ~15u, c.r[s2]);
        ld128((sp0 + 16u) & ~15u, c.r[s1]);
        ld128((sp0) & ~15u, c.r[s0]);
        c.budget -= 8;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 160u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    li(c, a0, 0u + 960u); CALL(0x00100590u, 0x00158584u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            li(c, a0, reg(c, s2) + 892u);
            li(c, s3, 0u + 1u);
            c.budget -= 4;
            st32((reg(c, s2) + 256u), reg(c, a0)); CALL(0x0013EF40u, 0x0015859Cu);
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.budget -= 3;
            c.r[a1].d[0] = 0ull + 0ull; CALL(0x001500E0u, 0x001585A8u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            c.r[a2].sd[0] = sx(0x004D0000u);
            li(c, v0, reg(c, v0) - 24992u);
            c.r[a0].sd[0] = sx(0x004D0000u);
            st32((reg(c, s2) + 276u), reg(c, v0));
            c.r[v1].sd[0] = sx(0x004D0000u);
            li(c, a1, ld32((reg(c, s2) + 256u)));
            li(c, a2, reg(c, a2) - 24852u);
            li(c, a0, reg(c, a0) - 24920u);
            li(c, v1, reg(c, v1) - 24888u);
            li(c, v0, reg(c, s2) + 892u);
            st32((reg(c, a1) + 16u), reg(c, a2));
            st32((reg(c, s2) + 432u), reg(c, a0));
            st32((reg(c, s2) + 760u), reg(c, v1));
            li(c, v1, ld32((reg(c, s2) + 256u)));
            li(c, v0, reg(c, v0) - reg(c, v1));
            st32((reg(c, v1) + 20u), reg(c, v0));
            st32((reg(c, s2) + 880u), 0u);
            st32((reg(c, s2) + 884u), 0u);
            st32((reg(c, s2) + 888u), 0u);
            c.budget -= 20;
        }
    }
    st32((reg(c, s1) + 968u), reg(c, s2));
    li(c, a0, ld32((reg(c, s1) + 968u)));
    li(c, a1, ld32((reg(c, s0) + 968u)));
    li(c, t9, ld32((reg(c, a0) + 276u)));
    li(c, t9, ld32((reg(c, t9) + 136u)));
    c.budget -= 7;
    c.r[a2].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x00158614u);
    c.budget -= 2;
    li(c, v1, 0u + 1u);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x001584F8u | kUnwind; return true; }
    c.budget -= 2;
    st8((reg(c, s1) + 885u), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[ra].d[0] = ld64((sp0 + 80u));
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 8;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 160u);  c.pc = to; return true; }
}

// ---- bloque 26 ---------------------------------------------------------------------------------------------------------

// FUN_00189300: llama FUN_00124DC0(0x70001000, 0, 4113) y despues recorre a2 bytes de salida: lee de a0 un byte de control (se carga con
// |0xFF00 y se desplaza a la derecha, un bit por paso); con el bit 0 en 1 copia un byte de a0 a a1 y a la zona 0x70001000+s0; con el
// bit 0 en 0 lee dos bytes (x, y), con desplazamiento = x | ((y & 0xF0) << 4) y cuenta (y & 0xF) + 2, y copia cuenta+1 bytes
// (o hasta agotar a2) desde 0x70001000 + ((desplazamiento + i) & 4095) a a1 y a la misma zona en s0 (s0 es un indice que se
// incrementa modulo 4096, parte de 4078). Evidencia: traduccion. Confianza: baja.
bool lzss_decompress_00189300(Cpu &c, std::uint32_t depth) {
    enter(c, 96, 80);
    li(c, v0, 0x70000000u);
    save(c, s4, 64);
    save(c, s3, 48);
    move(c, s4, a0);
    save(c, s2, 32);
    move(c, s3, a1);
    save(c, s1, 16);
    move(c, s2, a2);
    save(c, s0, 0);
    li(c, a1, 0u);
    c.r[a0].d[0] = c.r[v0].d[0] | 4096ull;
    li(c, a2, 4113u);
    li(c, s0, 4078u);
    c.budget -= 17;
    li(c, s1, 0u);
    CALL(0x00124DC0u, 0x00189344u);
    c.budget -= 2;
    bool run = !(c.r[s2].sd[0] <= 0);
    while (run) {
        // 0x18934C
        li(c, s1, reg(c, s1) >> 1);
        c.r[v1].d[0] = c.r[s1].d[0] & 256ull;
        c.budget -= 4;
        if (c.r[v1].d[0] == 0ull) {
            c.r[v1].d[0] = ld8(reg(c, s4));
            c.r[s1].d[0] = c.r[v1].d[0] | 65280ull;
            li(c, s4, reg(c, s4) + 1u);
            c.budget -= 3;
        }
        c.r[v1].d[0] = c.r[s1].d[0] & 1ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            // 0x1893F8
            c.r[a1].d[0] = ld8(reg(c, s4));
            li(c, v1, 0x70000000u);
            li(c, v1, reg(c, s0) + reg(c, v1));
            li(c, a0, reg(c, s0) + 1u);
            c.r[s0].d[0] = c.r[a0].d[0] & 4095ull;
            li(c, s2, reg(c, s2) - 1u);
            st8(reg(c, s3), static_cast<std::uint8_t>(reg(c, a1)));
            li(c, s4, reg(c, s4) + 1u);
            c.r[a0].d[0] = ld8(reg(c, s3));
            st8(reg(c, v1) + 4096u, static_cast<std::uint8_t>(reg(c, a0)));
            c.budget -= 12;
            li(c, s3, reg(c, s3) + 1u);
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x001893E8u | kUnwind;
                return true;
            }
        } else {
            c.r[a1].d[0] = ld8(reg(c, s4) + 1u);
            li(c, t0, 0u);
            c.r[a2].d[0] = ld8(reg(c, s4));
            c.r[v1].d[0] = c.r[a1].d[0] & 240ull;
            li(c, a0, reg(c, v1) << 4);
            li(c, s4, reg(c, s4) + 2u);
            c.r[v1].d[0] = c.r[a1].d[0] & 15ull;
            c.r[a3].d[0] = c.r[a2].d[0] | c.r[a0].d[0];
            li(c, a2, reg(c, v1) + 2u);
            c.budget -= 9;
            for (;;) {
                // 0x189398
                c.r[at].d[0] = c.r[a2].sd[0] < c.r[t0].sd[0] ? 1ull : 0ull;
                c.budget -= 3;
                if (c.r[at].d[0] != 0ull) break;
                c.budget -= 2;
                if (c.r[s2].sd[0] <= 0) break;
                li(c, v1, reg(c, a3) + reg(c, t0));
                li(c, a0, 0x70000000u);
                c.r[v1].d[0] = c.r[v1].d[0] & 4095ull;
                li(c, s2, reg(c, s2) - 1u);
                li(c, a0, reg(c, v1) + reg(c, a0));
                li(c, t0, reg(c, t0) + 1u);
                c.r[a1].d[0] = ld8(reg(c, a0) + 4096u);
                li(c, v1, 0x70000000u);
                li(c, v1, reg(c, s0) + reg(c, v1));
                st8(reg(c, s3), static_cast<std::uint8_t>(reg(c, a1)));
                li(c, a0, reg(c, s0) + 1u);
                c.r[s0].d[0] = c.r[a0].d[0] & 4095ull;
                st8(reg(c, v1) + 4096u, static_cast<std::uint8_t>(reg(c, a1)));
                c.budget -= 15;
                li(c, s3, reg(c, s3) + 1u);
                if (c.budget < 0 && preempt(c)) {
                    c.pc = 0x00189398u | kUnwind;
                    return true;
                }
            }
        }
        // 0x1893E8
        c.budget -= 2;
        run = c.r[s2].sd[0] > 0;
        if (run && c.budget < 0 && preempt(c)) {
            c.pc = 0x0018934Cu | kUnwind;
            return true;
        }
    }
    c.budget -= 2;
    restore_ra(c, 80);
    restore(c, s4, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 8;
    return leave(c, 96);
}

// FUN_0025CE00: toma el puntero global *(gp-29108) (si es 0, lo pide con FUN_001363C0 y FUN_0014E190), copia sus 4 filas a una
// Mat4 en la pila (FUN_00322CE0), llama FUN_003225B0 y FUN_003239D0 con un Vec4 (0, 0, 0, 1), guarda un float global (gp-31020)
// y pasa el resultado a FUN_00323F00, lo guarda en *(a0+888)+48 y llama FUN_0032E370(a0+288, a1, a2). Evidencia: traduccion.
// Confianza: baja.
bool object_compose_and_push_mat4(Cpu &c, std::uint32_t depth) {
    enter(c, 192, 64);
    save(c, s3, 48);
    save(c, s2, 32);
    move(c, s3, a0);
    save(c, s1, 16);
    move(c, s2, a1);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    li(c, s0, ld32(reg(c, gp) - 29108u));
    c.budget -= 11;
    const bool none = c.r[s0].d[0] == 0ull;
    move(c, s1, a2);
    if (none) {
        c.budget -= 2;
        CALL(0x001363C0u, 0x0025CEE4u);
        c.budget -= 2;
        CALL(0x0014E190u, 0x0025CEECu);
        c.budget -= 2;
        move(c, s0, v0);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0025CE2Cu | kUnwind;
            return true;
        }
    }
    c.budget -= 2;
    li(c, a0, t + 128u);
    CALL(0x00322CE0u, 0x0025CE34u);
    ld128(reg(c, s0) & ~15u, c.r[v1]);
    li(c, a0, t + 128u);
    li(c, v0, 0x3F800000u);
    st32(t + 96u, 0u);
    st32(t + 100u, 0u);
    st32(t + 108u, reg(c, v0));
    st32(t + 104u, 0u);
    ld128((t + 96u) & ~15u, c.r[v0]);
    st128(reg(c, a0) & ~15u, c.r[v1]);
    ld128((reg(c, s0) + 16u) & ~15u, c.r[v1]);
    st128((reg(c, a0) + 16u) & ~15u, c.r[v1]);
    ld128((reg(c, s0) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a0) + 32u) & ~15u, c.r[v1]);
    ld128((reg(c, s0) + 48u) & ~15u, c.r[v1]);
    st128((reg(c, a0) + 48u) & ~15u, c.r[v1]);
    c.budget -= 17;
    st128((t + 176u) & ~15u, c.r[v0]);
    CALL(0x003225B0u, 0x0025CE78u);
    li(c, v0, 0x3F800000u);
    li(c, s0, t + 116u);
    st32(t + 120u, reg(c, v0));
    li(c, a0, t + 80u);
    st32(t + 124u, reg(c, v0));
    li(c, a1, t + 112u);
    li(c, a2, t + 128u);
    st32(t + 112u, 0u);
    c.budget -= 10;
    st32(reg(c, s0), 0u);
    CALL(0x003239D0u, 0x0025CEA0u);
    ld128((t + 80u) & ~15u, c.r[v0]);
    c.f[0] = ld32(reg(c, gp) - 31020u);
    li(c, a0, t + 112u);
    st128((t + 112u) & ~15u, c.r[v0]);
    c.budget -= 6;
    st32(reg(c, s0), c.f[0]);
    CALL(0x00323F00u, 0x0025CEB8u);
    ld128((t + 112u) & ~15u, c.r[v1]);
    move(c, a1, s2);
    li(c, v0, ld32(reg(c, s3) + 888u));
    move(c, a2, s1);
    li(c, a0, reg(c, s3) + 288u);
    c.budget -= 7;
    st128((reg(c, v0) + 48u) & ~15u, c.r[v1]);
    CALL(0x0032E370u, 0x0025CED4u);
    c.budget -= 2;
    restore_ra(c, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 6;
    return leave(c, 192);
}

// FUN_00262A50: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CB60, 11D110, 11D270, 11F118, 1363C0, 137CA0, 13B740, 13B780, 13B7A0, 13B800, 145500, 145530, 14E190, 1E0AA0, 3239D0, 323B10, 323C30, 323DD0, 323F00, 32F0B0, 32F1C0, 32F3E0, 32F580, 32F6A0; 3 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00262A50(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 1056u); sp0 = reg(c, sp);
    st64((sp0 + 160u), c.r[ra].d[0]);
    st128((sp0 + 144u) & ~15u, c.r[s8]);
    st128((sp0 + 128u) & ~15u, c.r[s7]);
    c.r[s8].d[0] = c.r[a1].d[0] + 0ull;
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
    li(c, v1, ld32((reg(c, a0) + 688u)));
    li(c, v0, ld32((reg(c, gp) - 29108u)));
    li(c, a0, ld32((reg(c, gp) - 28688u)));
    li(c, s1, ld32((reg(c, v1) + 868u)));
    ld128((reg(c, a0) + 128u) & ~15u, c.r[v1]);
    c.budget -= 24;
    { const bool t = c.r[v0].d[0] == 0ull; st128((sp0 + 976u) & ~15u, c.r[v1]);
        if (t) {
            c.budget -= 2;
            CALL(0x001363C0u, 0x00262BC0u);
            c.budget -= 2;
            CALL(0x0014E190u, 0x00262BC8u);
            c.budget -= 2;
            c.f[2] = ld32((reg(c, v0) + 916u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00262AB4u | kUnwind; return true; }
        } else {
            c.f[2] = ld32((reg(c, v0) + 916u));
            c.budget -= 1;
        }
    }
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[1] = ld32((reg(c, v0) - 15984u));
    c.f[21] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[21]) <= fp::key(c.f[0]));
    c.budget -= 10;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[21] = c.f[0];
        c.budget -= 1;
    }
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 960u), 0u);
    st32((sp0 + 972u), reg(c, v0));
    c.f[0] = ld32((reg(c, gp) - 31012u));
    li(c, v0, ld32((reg(c, gp) - 28688u)));
    c.f[22] = 0u;
    st32((sp0 + 964u), 0u);
    st32((sp0 + 968u), 0u);
    ld128((reg(c, v0) + 160u) & ~15u, c.r[v0]);
    st128((sp0 + 960u) & ~15u, c.r[v0]);
    c.f[23] = ld32((sp0 + 960u));
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[23]));
    c.budget -= 14;
    { const bool t = !(c.fcr31 & kFpuCondition); c.f[2] = ld32((sp0 + 968u));  if (t) { goto L_00262BD0; } }
    c.f[0] = ld32((reg(c, gp) - 31008u));
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[2]));
    c.budget -= 4;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_00262BD0; } }
L_00262B28:;
    c.r[v1].sd[0] = sx(0x004C0000u);
    c.r[v0].sd[0] = sx(0x3FC90000u);
    li(c, v1, reg(c, v1) - 26720u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    st32((sp0 + 1028u), reg(c, v1));
    li(c, a0, sp0 + 1024u);
    li(c, t9, ld32((reg(c, a0) + 4u)));
    c.f[0] = reg(c, v0);
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 11;
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[22]); VCALL(0x00262B54u);
    li(c, a0, sp0 + 1024u);
    li(c, t9, ld32((reg(c, a0) + 4u)));
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 5;
    VCALL(0x00262B68u);
    c.f[1] = ld32((reg(c, gp) - 31004u));
    c.r[v0].sd[0] = sx(0x004C0000u);
    li(c, v0, reg(c, v0) - 26720u);
    li(c, a0, sp0 + 1032u);
    st32((sp0 + 1036u), reg(c, v0));
    li(c, t9, ld32((reg(c, a0) + 4u)));
    c.f[12] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 12;
    VCALL(0x00262B98u);
    c.f[0] = ld32((sp0 + 1032u));
    st32((sp0 + 1052u), c.f[0]);
    c.r[v1].d[0] = ld16((reg(c, s4) + 702u));
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s3].d[0] = 0ull + 0ull;  if (t) { goto L_00262C90; } }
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1056u);  c.pc = to; return true; }
L_00262BD0:;
    c.f[1] = ld32((reg(c, gp) - 31012u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[0] = ld32((reg(c, gp) - 31008u));
    li(c, a0, sp0 + 384u);
    c.f[15] = reg(c, v0);
    c.f[14] = 0u;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[23], c.f[1]);
    c.budget -= 9;
    c.f[13] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]); CALL(0x0013B800u, 0x00262BF4u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 400u); CALL(0x0013B7A0u, 0x00262C00u);
    c.r[v0].sd[0] = sx(0xBF800000u);
    li(c, a0, sp0 + 368u);
    c.f[13] = reg(c, v0);
    c.f[12] = 0u;
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[15] = reg(c, v0);
    c.budget -= 8;
    c.f[14] = c.f[12]; CALL(0x0013B800u, 0x00262C20u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 400u); CALL(0x0013B780u, 0x00262C2Cu);
    st32((sp0 + 1044u), c.f[0]);
    li(c, a0, sp0 + 1044u);
    li(c, a1, reg(c, gp) - 30980u);
    c.budget -= 5;
    li(c, a2, reg(c, gp) - 30984u); CALL(0x0013B740u, 0x00262C40u);
    st32((sp0 + 1044u), c.f[0]);
    c.budget -= 3;
    c.f[12] = c.f[0]; CALL(0x0011D270u, 0x00262C4Cu);
    c.f[20] = c.f[0];
    c.budget -= 3;
    c.f[12] = c.f[20]; CALL(0x0011F118u, 0x00262C58u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0011CB60u, 0x00262C60u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00262B28u | kUnwind; return true; } goto L_00262B28; } }
    c.f[0] = ld32((reg(c, gp) - 31012u));
    fpu_compare(c, fp::key(c.f[23]) < fp::key(c.f[0]));
    c.budget -= 4;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.budget -= 2;
        c.f[22] = c.f[20];
    } else {
        c.f[20] = c.f[20] ^ fp::kSign;
        c.f[22] = c.f[20];
        c.budget -= 2;
    }
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00262B28u | kUnwind; return true; } goto L_00262B28; } }
L_00262C90:;
    c.r[s2].d[0] = 0ull + 0ull;
    li(c, s6, sp0 + 948u);
    li(c, s7, sp0 + 952u);
    c.budget -= 3;
L_00262C9C:;
    li(c, v0, ld32((reg(c, s4) + 692u)));
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    li(c, a2, reg(c, gp) - 31000u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F1C0u, 0x00262CB0u);
    li(c, a0, ld32((reg(c, s4) + 696u)));
    c.r[v1].sd[0] = sx(0x41F00000u);
    c.f[0] = reg(c, v1);
    li(c, v1, reg(c, a0) + reg(c, s2));
    c.f[1] = ld32((reg(c, v1) + 72u));
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 8;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00262CEC; } }
L_00262CD0:;
    c.r[v1].d[0] = ld16((reg(c, s4) + 702u));
    li(c, s3, reg(c, s3) + 1u);
    c.r[v1].d[0] = c.r[s3].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull; li(c, s2, reg(c, s2) + 80u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00262C9Cu | kUnwind; return true; } goto L_00262C9C; } }
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00262BB0u | kUnwind; return true; }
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1056u);  c.pc = to; return true; }
L_00262CEC:;
    c.r[a0].sd[0] = sx(0x3F800000u);
    li(c, v0, sp0 + 956u);
    st32((reg(c, v0)), reg(c, a0));
    c.f[0] = reg(c, a0);
    li(c, v0, sp0 + 940u);
    st32((sp0 + 944u), 0u);
    st32((reg(c, v0)), reg(c, a0));
    li(c, v1, 0u + 255u);
    li(c, v0, sp0 + 932u);
    st32((reg(c, s6)), 0u);
    st32((reg(c, v0)), 0u);
    li(c, v0, sp0 + 936u);
    st32((reg(c, s7)), 0u);
    st32((sp0 + 928u), 0u);
    st32((reg(c, v0)), 0u);
    li(c, v0, ld32((reg(c, s4) + 696u)));
    li(c, s0, reg(c, v0) + reg(c, s2));
    c.r[s5].d[0] = ld16((reg(c, s0) + 66u));
    c.budget -= 20;
    if (c.r[s5].d[0] == c.r[v1].d[0]) {
        c.r[v1].d[0] = ld16((reg(c, s0) + 64u));
        c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
        li(c, a0, sp0 + 544u);
        li(c, v0, reg(c, v1) << 4);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 4);
        li(c, v0, reg(c, s1) + reg(c, v0));
        c.budget -= 9;
        li(c, a2, reg(c, v0) + 64u); CALL(0x003239D0u, 0x002631A4u);
        ld128((sp0 + 544u) & ~15u, c.r[v0]);
        li(c, a0, sp0 + 176u);
        st128((sp0 + 944u) & ~15u, c.r[v0]);
        li(c, v0, ld32((reg(c, s4) + 696u)));
        li(c, v0, reg(c, v0) + reg(c, s2));
        c.r[v1].d[0] = ld16((reg(c, v0) + 64u));
        li(c, v0, reg(c, v1) << 4);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 4);
        li(c, v0, reg(c, s1) + reg(c, v0));
        c.budget -= 12;
        li(c, a1, reg(c, v0) + 64u); CALL(0x00137CA0u, 0x002631D4u);
        c.budget -= 2;
        li(c, a0, sp0 + 176u); CALL(0x00145530u, 0x002631DCu);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00145500u, 0x002631E4u);
        li(c, a0, sp0 + 448u);
        c.budget -= 3;
        li(c, a1, sp0 + 176u); CALL(0x00137CA0u, 0x002631F0u);
        li(c, v0, ld32((reg(c, s4) + 696u)));
        li(c, a0, sp0 + 512u);
        li(c, a2, sp0 + 448u);
        li(c, v0, reg(c, v0) + reg(c, s2));
        c.budget -= 6;
        li(c, a1, reg(c, v0) + 32u); CALL(0x003239D0u, 0x00263208u);
        ld128((sp0 + 512u) & ~15u, c.r[v0]);
        c.budget -= 3;
        st128((sp0 + 928u) & ~15u, c.r[v0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00262EB8u | kUnwind; return true; }
    } else {
        c.r[a1].d[0] = ld16((reg(c, s0) + 64u));
        c.f[20] = ld32((reg(c, s0) + 68u));
        li(c, v0, ld32((reg(c, s4) + 696u)));
        li(c, a0, sp0 + 832u);
        li(c, v1, reg(c, a1) << 4);
        li(c, v1, reg(c, v1) + reg(c, a1));
        li(c, a1, reg(c, v0) + reg(c, s2));
        li(c, v0, reg(c, v1) << 4);
        li(c, v0, reg(c, s1) + reg(c, v0));
        c.f[22] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
        c.budget -= 12;
        li(c, a2, reg(c, v0) + 64u); CALL(0x003239D0u, 0x00262D6Cu);
        c.f[12] = c.f[20];
        li(c, a0, sp0 + 848u);
        c.budget -= 4;
        li(c, a1, sp0 + 832u); CALL(0x00323B10u, 0x00262D7Cu);
        c.r[v1].d[0] = c.r[s5].d[0] & 65535ull;
        li(c, a1, reg(c, s0) + 16u);
        li(c, v0, reg(c, v1) << 4);
        li(c, a0, sp0 + 800u);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 4);
        li(c, v0, reg(c, s1) + reg(c, v0));
        c.budget -= 9;
        li(c, a2, reg(c, v0) + 64u); CALL(0x003239D0u, 0x00262DA0u);
        li(c, a0, sp0 + 816u);
        li(c, a1, sp0 + 800u);
        c.budget -= 4;
        c.f[12] = c.f[22]; CALL(0x00323B10u, 0x00262DB0u);
        li(c, a0, sp0 + 864u);
        li(c, a1, sp0 + 848u);
        c.budget -= 4;
        li(c, a2, sp0 + 816u); CALL(0x00323C30u, 0x00262DC0u);
        ld128((sp0 + 864u) & ~15u, c.r[v0]);
        li(c, a0, sp0 + 240u);
        st128((sp0 + 944u) & ~15u, c.r[v0]);
        li(c, v0, ld32((reg(c, s4) + 696u)));
        li(c, v0, reg(c, v0) + reg(c, s2));
        c.r[v1].d[0] = ld16((reg(c, v0) + 66u));
        li(c, v0, reg(c, v1) << 4);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 4);
        li(c, v0, reg(c, s1) + reg(c, v0));
        c.budget -= 12;
        li(c, a1, reg(c, v0) + 64u); CALL(0x00137CA0u, 0x00262DF0u);
        c.budget -= 2;
        li(c, a0, sp0 + 240u); CALL(0x00145530u, 0x00262DF8u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00145500u, 0x00262E00u);
        li(c, a0, sp0 + 576u);
        c.budget -= 3;
        li(c, a1, sp0 + 240u); CALL(0x00137CA0u, 0x00262E0Cu);
        li(c, v0, ld32((reg(c, s4) + 696u)));
        li(c, a0, sp0 + 304u);
        li(c, v0, reg(c, v0) + reg(c, s2));
        c.r[v1].d[0] = ld16((reg(c, v0) + 64u));
        li(c, v0, reg(c, v1) << 4);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 4);
        li(c, v0, reg(c, s1) + reg(c, v0));
        c.budget -= 10;
        li(c, a1, reg(c, v0) + 64u); CALL(0x00137CA0u, 0x00262E34u);
        c.budget -= 2;
        li(c, a0, sp0 + 304u); CALL(0x00145530u, 0x00262E3Cu);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00145500u, 0x00262E44u);
        li(c, a0, sp0 + 672u);
        c.budget -= 3;
        li(c, a1, sp0 + 304u); CALL(0x00137CA0u, 0x00262E50u);
        li(c, v0, ld32((reg(c, s4) + 696u)));
        li(c, a0, sp0 + 736u);
        li(c, a2, sp0 + 672u);
        li(c, v0, reg(c, v0) + reg(c, s2));
        c.budget -= 6;
        li(c, a1, reg(c, v0) + 32u); CALL(0x003239D0u, 0x00262E68u);
        c.f[12] = c.f[20];
        li(c, a0, sp0 + 752u);
        c.budget -= 4;
        li(c, a1, sp0 + 736u); CALL(0x00323B10u, 0x00262E78u);
        li(c, v0, ld32((reg(c, s4) + 696u)));
        li(c, a0, sp0 + 640u);
        li(c, a2, sp0 + 576u);
        li(c, v0, reg(c, v0) + reg(c, s2));
        c.budget -= 6;
        li(c, a1, reg(c, v0) + 48u); CALL(0x003239D0u, 0x00262E90u);
        c.f[12] = c.f[22];
        li(c, a0, sp0 + 656u);
        c.budget -= 4;
        li(c, a1, sp0 + 640u); CALL(0x00323B10u, 0x00262EA0u);
        li(c, a0, sp0 + 768u);
        li(c, a1, sp0 + 752u);
        c.budget -= 4;
        li(c, a2, sp0 + 656u); CALL(0x00323C30u, 0x00262EB0u);
        ld128((sp0 + 768u) & ~15u, c.r[v0]);
        st128((sp0 + 928u) & ~15u, c.r[v0]);
        c.budget -= 2;
    }
    li(c, v0, sp0 + 956u);
    c.f[1] = ld32((reg(c, gp) - 30996u));
    li(c, a0, sp0 + 928u);
    c.f[0] = ld32((reg(c, gp) - 30992u));
    st32((reg(c, v0)), c.f[1]);
    li(c, v0, sp0 + 940u);
    c.budget -= 8;
    st32((reg(c, v0)), c.f[0]); CALL(0x00323F00u, 0x00262ED8u);
    li(c, v0, sp0 + 980u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[3] = ld32((reg(c, v0)));
    li(c, a0, sp0 + 432u);
    c.f[2] = ld32((reg(c, s6)));
    c.f[5] = ld32((sp0 + 976u));
    c.f[4] = ld32((sp0 + 944u));
    c.f[0] = ld32((reg(c, s7)));
    li(c, v0, sp0 + 984u);
    c.f[1] = ld32((reg(c, v0)));
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    li(c, v0, sp0 + 444u);
    st32((reg(c, v0)), reg(c, v1));
    li(c, v0, sp0 + 436u);
    st32((reg(c, v0)), c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    li(c, v0, sp0 + 440u);
    st32((sp0 + 432u), c.f[4]);
    c.budget -= 21;
    st32((reg(c, v0)), c.f[0]); CALL(0x00323F00u, 0x00262F2Cu);
    li(c, v0, sp0 + 916u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((reg(c, v0)), 0u);
    c.f[1] = ld32((sp0 + 944u));
    li(c, v0, sp0 + 924u);
    st32((sp0 + 912u), 0u);
    st32((reg(c, v0)), reg(c, v1));
    c.f[6] = 0u;
    c.r[v0].sd[0] = sx(0x3F000000u);
    li(c, a0, sp0 + 960u);
    c.f[5] = reg(c, v0);
    li(c, a1, sp0 + 928u);
    c.f[2] = ld32((reg(c, s6)));
    li(c, v0, sp0 + 920u);
    st32((reg(c, v0)), 0u);
    c.f[0] = ld32((reg(c, s7)));
    ld128((sp0 + 432u) & ~15u, c.r[v0]);
    c.facc = fp::ee::add(c.fcr31, c.f[6], c.f[1]);
    st128((sp0 + 912u) & ~15u, c.r[v0]);
    li(c, v0, sp0 + 916u);
    c.f[3] = ld32((reg(c, v0)));
    c.f[4] = ld32((sp0 + 912u));
    li(c, v0, sp0 + 920u);
    c.f[1] = ld32((reg(c, v0)));
    c.f[4] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[4]);
    c.facc = fp::ee::add(c.fcr31, c.f[6], c.f[2]);
    c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[3]);
    c.facc = fp::ee::add(c.fcr31, c.f[6], c.f[0]);
    st32((sp0 + 944u), c.f[4]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[1]);
    st32((reg(c, s6)), c.f[2]);
    c.budget -= 33;
    st32((reg(c, s7)), c.f[0]); CALL(0x00323DD0u, 0x00262FB0u);
    c.f[1] = c.f[0] ^ fp::kSign;
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 6;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00262CD0u | kUnwind; return true; } goto L_00262CD0; } }
    li(c, a0, ld32((reg(c, s4) + 696u)));
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[1]);
    c.r[v1].sd[0] = sx(0x41F00000u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[2] = reg(c, v1);
    c.f[23] = fp::ee::mul(c.fcr31, c.f[0], c.f[0]);
    li(c, v1, reg(c, a0) + reg(c, s2));
    c.f[1] = ld32((reg(c, v1) + 72u));
    c.f[0] = reg(c, v0);
    c.f[20] = c.f[23];
    c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[2]);
    c.budget -= 16;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]); CALL(0x0011D110u, 0x00263008u);
    c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
    li(c, a0, sp0 + 416u);
    li(c, a1, sp0 + 944u);
    c.budget -= 5;
    c.r[a2].d[0] = c.r[s8].d[0] + 0ull; CALL(0x003239D0u, 0x0026301Cu);
    li(c, v1, sp0 + 900u);
    c.r[a0].sd[0] = sx(0x3F800000u);
    st32((reg(c, v1)), 0u);
    c.f[0] = 0u;
    li(c, v1, sp0 + 908u);
    st32((sp0 + 896u), 0u);
    st32((reg(c, v1)), reg(c, a0));
    li(c, v1, sp0 + 904u);
    st32((reg(c, v1)), 0u);
    ld128((sp0 + 416u) & ~15u, c.r[v1]);
    st128((sp0 + 896u) & ~15u, c.r[v1]);
    li(c, v1, sp0 + 908u);
    c.f[1] = ld32((reg(c, v1)));
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 16;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00262CD0u | kUnwind; return true; } goto L_00262CD0; } }
    c.r[v0].sd[0] = sx(0x41A00000u);
    c.r[v1].sd[0] = sx(0x40400000u);
    c.f[0] = reg(c, v0);
    c.f[22] = reg(c, v1);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 7;
    if (!(!(c.fcr31 & kFpuCondition))) {
        c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        c.f[22] = fp::ee::mul(c.fcr31, c.f[22], c.f[0]);
        c.budget -= 4;
    }
    li(c, a0, sp0 + 1008u);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[22], c.f[23]);
    li(c, a1, sp0 + 944u);
    c.budget -= 5;
    c.f[22] = fp::ee::mul(c.fcr31, c.f[0], c.f[21]); CALL(0x001E0AA0u, 0x0026309Cu);
    li(c, v0, ld32((reg(c, s4) + 692u)));
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    li(c, a2, sp0 + 1008u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F6A0u, 0x002630B0u);
    li(c, v0, sp0 + 1004u);
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    st32((sp0 + 1000u), c.f[22]);
    li(c, a2, sp0 + 1000u);
    st32((reg(c, v0)), c.f[22]);
    li(c, v0, ld32((reg(c, s4) + 692u)));
    c.budget -= 8;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F3E0u, 0x002630D0u);
    c.r[v0].sd[0] = sx(0x43000000u);
    li(c, a0, 0u + 255u);
    c.f[0] = reg(c, v0);
    c.r[v1].sd[0] = sx(0x4F000000u);
    st8((sp0 + 1048u), static_cast<std::uint8_t>(reg(c, a0)));
    c.f[1] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]);
    li(c, v0, sp0 + 1049u);
    st8((reg(c, v0)), static_cast<std::uint8_t>(reg(c, a0)));
    li(c, v0, sp0 + 1050u);
    c.f[0] = reg(c, v1);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 14;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st8((reg(c, v0)), static_cast<std::uint8_t>(reg(c, a0)));
        if (!t) {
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
    }
    li(c, v0, sp0 + 1051u);
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    st8((reg(c, v0)), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, a2, sp0 + 1048u);
    li(c, v0, ld32((reg(c, s4) + 692u)));
    c.budget -= 7;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F580u, 0x00263150u);
    li(c, v0, ld32((reg(c, s4) + 692u)));
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    li(c, a2, reg(c, gp) - 30988u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F1C0u, 0x00263164u);
    li(c, v0, ld32((reg(c, s4) + 692u)));
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    li(c, a2, sp0 + 1052u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(0x0032F0B0u, 0x00263178u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00262CD0u | kUnwind; return true; } goto L_00262CD0; } }
}

// FUN_002636E0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100380, 100480, 1022A0, 13D090, 13F910, 14F080, 153D10, 1AF5B0, 322CE0, 3239D0, 323F00. Evidencia: traduccion. Confianza: baja.
bool vec_func_002636E0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 816u); sp0 = reg(c, sp);
    st64((sp0 + 160u), c.r[ra].d[0]);
    st128((sp0 + 144u) & ~15u, c.r[s8]);
    st128((sp0 + 128u) & ~15u, c.r[s7]);
    st128((sp0 + 112u) & ~15u, c.r[s6]);
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    c.r[v0].d[0] = ld16((sp0 + 814u));
    c.r[s5].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    c.r[a0].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s8].d[0] = ld16((sp0 + 812u));
    st32((sp0), c.f[20]);
    st8((sp0 + 399u), static_cast<std::uint8_t>(reg(c, a3)));
    c.budget -= 20;
    st16((sp0 + 304u), static_cast<std::uint16_t>(reg(c, v0))); CALL(0x0013D090u, 0x00263730u);
    c.r[s2].d[0] = ld16((reg(c, v0) + 2u));
    c.r[a2].d[0] = 0ull + 0ull;
    st32((sp0 + 392u), reg(c, v0));
    c.r[at].d[0] = 0ll < c.r[s2].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[at].d[0] == 0ull; c.r[a1].d[0] = 0ull + 0ull;
        if (!t) {
            li(c, a0, ld32((reg(c, v0) + 8u)));
            c.budget -= 1;
            { bool again;
            do {
                c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
                li(c, v0, reg(c, v1) << 1);
                li(c, v0, reg(c, v0) + reg(c, v1));
                li(c, v0, reg(c, v0) << 4);
                li(c, v0, reg(c, a0) + reg(c, v0));
                c.r[v0].d[0] = ld16((reg(c, v0) + 8u));
                c.r[v0].d[0] = c.r[v0].d[0] & 8ull;
                c.budget -= 9;
                if (c.r[v0].d[0] != 0ull) {
                    li(c, v0, reg(c, a2) + 1u);
                    c.r[a2].d[0] = c.r[v0].d[0] & 65535ull;
                    c.budget -= 2;
                }
                li(c, v0, reg(c, a1) + 1u);
                c.r[a1].d[0] = c.r[v0].d[0] & 65535ull;
                li(c, v0, ld32((sp0 + 392u)));
                c.r[v0].d[0] = ld16((reg(c, v0) + 2u));
                c.r[v0].d[0] = c.r[a1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 7;
                again = c.r[v0].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026374Cu | kUnwind; return true; } }
            } while (again); }
            c.budget -= 1;
        }
    }
    c.r[v0].d[0] = ld8((sp0 + 399u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[a2].d[0] & 65535ull;
        if (t) {
            c.r[v0].sd[0] = sx(0x003E0000u);
            li(c, a1, ld32((reg(c, v0) - 64u)));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x0014F080u, 0x00263A2Cu);
            c.r[s8].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v0].sd[0] = sx(0x003E0000u);
            li(c, a1, ld32((reg(c, v0) - 76u)));
            c.budget -= 5;
            c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x0014F080u, 0x00263A40u);
            c.budget -= 2;
            st16((sp0 + 304u), static_cast<std::uint16_t>(reg(c, v0)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002637A4u | kUnwind; return true; }
        }
    }
    li(c, v0, ld32((sp0 + 392u)));
    c.r[v1].d[0] = ld16((reg(c, v0) + 12u));
    li(c, v0, 0u + 3u);
    c.budget -= 5;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull + 0ull;
    } else {
        c.budget -= 2;
        if (c.r[s1].d[0] == 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull + 0ull;
        } else {
            c.r[v0].d[0] = c.r[s2].d[0] & 65535ull;
            st32((reg(c, s5) + 688u), reg(c, s3));
            c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            st32((sp0 + 256u), reg(c, v0));
            c.r[s2].d[0] = 0ull + 0ull;
            c.budget -= 7;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s1].d[0] = 0ull + 0ull;
                if (!t) {
                    { bool again;
                    do {
                        li(c, v0, ld32((sp0 + 392u)));
                        c.r[a0].d[0] = c.r[s1].d[0] & 65535ull;
                        li(c, v1, reg(c, a0) << 1);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, v1, reg(c, v1) << 4);
                        li(c, v0, ld32((reg(c, v0) + 8u)));
                        li(c, a0, reg(c, v0) + reg(c, v1));
                        c.r[v0].d[0] = ld16((reg(c, a0) + 8u));
                        c.r[v0].d[0] = c.r[v0].d[0] & 8ull;
                        c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                        c.budget -= 12;
                        if (c.r[v0].d[0] != 0ull) {
                            c.budget -= 2;
                            CALL(0x00153D10u, 0x00263A60u);
                            c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
                            c.budget -= 3;
                            { const bool t = 0ull == 0ull; li(c, s2, reg(c, s2) + reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0026380Cu | kUnwind; return true; } goto L_0026380C; } }
                        }
L_0026380C:;
                        li(c, v0, reg(c, s1) + 1u);
                        c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
                        li(c, v0, ld32((sp0 + 256u)));
                        c.r[v0].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                        c.budget -= 6;
                        again = c.r[v0].d[0] != 0ull;
                        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002637DCu | kUnwind; return true; } }
                    } while (again); }
                }
            }
            c.r[v1].d[0] = ld16((reg(c, s5) + 700u));
            c.r[at].d[0] = c.r[s2].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
            c.budget -= 4;
            if (c.r[at].d[0] != 0ull) {
                li(c, v0, 0u + 1u);
                st16((reg(c, s5) + 702u), static_cast<std::uint16_t>(reg(c, s2)));
                c.budget -= 4;
                st32((sp0 + 368u), reg(c, v0));
            } else {
                mmi::divu(c, 0, reg(c, s2), reg(c, v1));
                st16((reg(c, s5) + 702u), static_cast<std::uint16_t>(reg(c, v1)));
                c.r[v0].d[0] = c.lo.d[0];
                li(c, v0, reg(c, v0) + 1u);
                st32((sp0 + 368u), reg(c, v0));
                c.budget -= 6;
            }
            c.r[s1].d[0] = ld16((reg(c, s5) + 702u));
            c.r[s2].d[0] = 0ull + 0ull;
            li(c, v0, reg(c, s1) << 2);
            li(c, v0, reg(c, v0) + reg(c, s1));
            li(c, v0, reg(c, v0) << 4);
            c.budget -= 7;
            li(c, a0, reg(c, v0) + 16u); CALL(0x00100480u, 0x00263878u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                if (!t) {
                    c.r[a1].sd[0] = sx(0x00260000u);
                    c.r[t0].d[0] = c.r[s1].d[0] + 0ull;
                    li(c, s2, 0u + 1u);
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                    li(c, a1, reg(c, a1) + 16448u);
                    c.r[a2].d[0] = 0ull + 0ull;
                    c.budget -= 8;
                    li(c, a3, 0u + 80u); CALL(0x001022A0u, 0x002638A0u);
                    c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                    c.budget -= 1;
                }
            }
            st32((reg(c, s5) + 696u), reg(c, s0));
            c.r[s1].d[0] = 0ull + 0ull;
            li(c, v0, ld32((reg(c, s5) + 688u)));
            li(c, s3, ld32((reg(c, v0) + 868u)));
            c.r[s0].d[0] = ld16((reg(c, v0) + 866u));
            li(c, v0, reg(c, s0) << 6);
            c.budget -= 8;
            li(c, a0, reg(c, v0) + 16u); CALL(0x00100480u, 0x002638C4u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; st32((sp0 + 364u), reg(c, v0));
                if (t) {
                    c.r[a1].sd[0] = sx(0x00180000u);
                    c.r[t0].d[0] = c.r[s0].d[0] + 0ull;
                    li(c, s1, 0u + 1u);
                    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
                    li(c, a1, reg(c, a1) - 17008u);
                    c.r[a2].d[0] = 0ull + 0ull;
                    c.budget -= 8;
                    li(c, a3, 0u + 64u); CALL(0x001022A0u, 0x00263A8Cu);
                    c.budget -= 2;
                    st32((sp0 + 364u), reg(c, v0));
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x002638CCu | kUnwind; return true; }
                }
            }
            li(c, v0, ld32((reg(c, s5) + 688u)));
            c.r[v0].d[0] = ld16((reg(c, v0) + 866u));
            c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 5;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s4].d[0] = 0ull + 0ull;
                if (t) {
                    li(c, s2, ld32((sp0 + 364u)));
                    li(c, s0, sp0 + 560u);
                    li(c, s6, sp0 + 576u);
                    li(c, s7, sp0 + 592u);
                    c.r[s1].d[0] = c.r[s2].d[0] + 0ull;
                    c.budget -= 5;
                    { bool again;
                    do {
                        li(c, a0, sp0 + 544u);
                        c.budget -= 3;
                        c.r[a1].d[0] = c.r[s3].d[0] + 0ull; CALL(0x0013F910u, 0x00263AB4u);
                        ld128((sp0 + 544u) & ~15u, c.r[v0]);
                        li(c, s4, reg(c, s4) + 1u);
                        li(c, s3, reg(c, s3) + 272u);
                        st128((reg(c, s2)) & ~15u, c.r[v0]);
                        ld128((reg(c, s0)) & ~15u, c.r[v0]);
                        li(c, s2, reg(c, s2) + 64u);
                        st128((reg(c, s1) + 16u) & ~15u, c.r[v0]);
                        ld128((reg(c, s6)) & ~15u, c.r[v0]);
                        st128((reg(c, s1) + 32u) & ~15u, c.r[v0]);
                        ld128((reg(c, s7)) & ~15u, c.r[v0]);
                        st128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
                        li(c, v0, ld32((reg(c, s5) + 688u)));
                        c.r[v0].d[0] = ld16((reg(c, v0) + 866u));
                        c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                        c.budget -= 16;
                        again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 64u);
                        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00263AA8u | kUnwind; return true; } }
                    } while (again); }
                    c.budget -= 2;
                    li(c, v0, ld32((sp0 + 256u)));
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x002638E4u | kUnwind; return true; }
                } else {
                    li(c, v0, ld32((sp0 + 256u)));
                    c.budget -= 1;
                }
            }
            c.r[s6].d[0] = 0ull + 0ull;
            st32((sp0 + 336u), 0u);
            c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 5;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s7].d[0] = 0ull + 0ull;  if (t) { goto L_002639F8; } }
            c.r[v0].d[0] = c.r[s8].d[0] & 65535ull;
            c.r[s4].d[0] = 0ull + 0ull;
            st128((sp0 + 240u) & ~15u, c.r[v0]);
            c.r[v0].d[0] = ld16((sp0 + 304u));
            c.r[v0].d[0] = c.r[v0].d[0] + 0ull;
            st128((sp0 + 224u) & ~15u, c.r[v0]);
            c.budget -= 6;
L_00263910:;
            li(c, v0, ld32((sp0 + 392u)));
            c.r[a0].d[0] = c.r[s7].d[0] & 65535ull;
            li(c, v1, reg(c, a0) << 1);
            li(c, v1, reg(c, v1) + reg(c, a0));
            li(c, v1, reg(c, v1) << 4);
            li(c, v0, ld32((reg(c, v0) + 8u)));
            li(c, v0, reg(c, v0) + reg(c, v1));
            st32((sp0 + 320u), reg(c, v0));
            c.r[v0].d[0] = ld16((reg(c, v0) + 8u));
            c.r[v0].d[0] = c.r[v0].d[0] & 8ull;
            c.budget -= 12;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_002639E0; } }
            li(c, v0, ld32((sp0 + 320u)));
            li(c, s2, ld32((reg(c, v0) + 12u)));
            li(c, s0, reg(c, v0) + 36u);
            li(c, s1, ld32((reg(c, v0) + 16u)));
            li(c, s3, ld32((reg(c, v0) + 28u)));
            li(c, v0, ld32((reg(c, v0) + 32u)));
            st128((sp0 + 208u) & ~15u, c.r[v0]);
            li(c, v0, ld32((sp0 + 320u)));
            c.r[v0].d[0] = ld16((reg(c, v0) + 2u));
            c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 12;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s8].d[0] = 0ull + 0ull;  if (t) { goto L_002639E0; } }
            ld128((sp0 + 208u) & ~15u, c.r[v0]);
            st32((sp0 + 288u), 0u);
            st32((sp0 + 272u), reg(c, v0));
            c.budget -= 4;
L_00263980:;
            li(c, v0, ld32((sp0 + 320u)));
            li(c, v1, ld32((reg(c, v0) + 12u)));
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.f[0] = reg(c, v0);
            li(c, v0, ld32((sp0 + 288u)));
            li(c, v0, reg(c, v1) + reg(c, v0));
            c.f[1] = ld32((reg(c, v0) + 12u));
            fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
            c.budget -= 10;
            { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00263AFC; } }
L_002639A8:;
            li(c, v0, ld32((sp0 + 288u)));
            li(c, s8, reg(c, s8) + 1u);
            li(c, s3, reg(c, s3) + 4u);
            li(c, s2, reg(c, s2) + 16u);
            li(c, v0, reg(c, v0) + 16u);
            st32((sp0 + 288u), reg(c, v0));
            li(c, v0, ld32((sp0 + 272u)));
            li(c, v0, reg(c, v0) + 8u);
            st32((sp0 + 272u), reg(c, v0));
            li(c, v0, ld32((sp0 + 320u)));
            c.r[v0].d[0] = ld16((reg(c, v0) + 2u));
            c.r[v0].d[0] = c.r[s8].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 14;
            { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 8u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00263980u | kUnwind; return true; } goto L_00263980; } }
L_002639E0:;
            li(c, v0, reg(c, s7) + 1u);
            c.r[s7].d[0] = c.r[v0].d[0] & 65535ull;
            li(c, v0, ld32((sp0 + 256u)));
            c.r[v0].d[0] = c.r[s7].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 6;
            { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00263910u | kUnwind; return true; } goto L_00263910; } }
L_002639F8:;
            li(c, v0, ld32((sp0 + 336u)));
            st16((reg(c, s5) + 702u), static_cast<std::uint16_t>(reg(c, v0)));
            li(c, v0, ld32((sp0 + 364u)));
            c.budget -= 5;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                li(c, a0, reg(c, v0) - 16u); CALL(0x00100380u, 0x00263A14u);
            }
            c.budget -= 2;
            li(c, v0, 0u + 1u);
            c.r[ra].d[0] = ld64((sp0 + 160u));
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
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 816u);  c.pc = to; return true; }
L_00263AFC:;
            c.budget -= 2;
            { const bool t = c.r[s6].d[0] != 0ull;  if (t) { goto L_00263EE0; } }
            c.r[v0].d[0] = ld8((sp0 + 399u));
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                c.r[v0].d[0] = ld8((reg(c, s3)));
                li(c, v0, reg(c, s0) + reg(c, v0));
                c.r[v1].d[0] = ld8((reg(c, v0)));
                ld128((sp0 + 240u) & ~15u, c.r[v0]);
                c.budget -= 6;
                { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_00263EE0; } }
                ld128((sp0 + 224u) & ~15u, c.r[v0]);
                c.budget -= 3;
                { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_00263EE0; } }
                c.r[v0].d[0] = ld8((reg(c, s3) + 1u));
                li(c, v0, reg(c, s0) + reg(c, v0));
                c.r[v1].d[0] = ld8((reg(c, v0)));
                ld128((sp0 + 240u) & ~15u, c.r[v0]);
                c.budget -= 6;
                { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_00263EE0; } }
                ld128((sp0 + 224u) & ~15u, c.r[v0]);
                c.budget -= 3;
                { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_00263EE0; } }
            }
            ld128((sp0 + 208u) & ~15u, c.r[v0]);
            c.budget -= 3;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00263EF8; } }
            c.r[v1].d[0] = ld8((reg(c, s3) + 1u));
            li(c, v0, 0u + 255u);
            c.budget -= 4;
            { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00263EF8; } }
            li(c, v0, reg(c, s0) + reg(c, v1));
            c.r[a1].d[0] = ld8((reg(c, s3)));
            c.r[v0].d[0] = ld8((reg(c, v0)));
            c.r[v1].sd[0] = sx(0x3F800000u);
            st128((sp0 + 176u) & ~15u, c.r[v0]);
            c.r[v0].sd[0] = sx(0x45800000u);
            c.f[4] = reg(c, v0);
            li(c, v0, reg(c, s0) + reg(c, a1));
            c.r[v0].d[0] = ld8((reg(c, v0)));
            st128((sp0 + 192u) & ~15u, c.r[v0]);
            li(c, v0, sp0 + 788u);
            st32((sp0 + 784u), 0u);
            st32((reg(c, v0)), 0u);
            li(c, v0, sp0 + 792u);
            st32((reg(c, v0)), 0u);
            li(c, v0, sp0 + 796u);
            st32((reg(c, v0)), reg(c, v1));
            ld128((reg(c, s2)) & ~15u, c.r[v0]);
            st128((sp0 + 784u) & ~15u, c.r[v0]);
            li(c, v0, sp0 + 780u);
            st32((sp0 + 768u), 0u);
            st32((reg(c, v0)), reg(c, v1));
            li(c, v0, sp0 + 772u);
            st32((reg(c, v0)), 0u);
            li(c, v0, sp0 + 776u);
            st32((reg(c, v0)), 0u);
            ld128((reg(c, s2)) & ~15u, c.r[v0]);
            st128((sp0 + 768u) & ~15u, c.r[v0]);
            c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1) + 6u)));
            c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1) + 4u)));
            c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1) + 2u)));
            c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1))));
            c.f[3] = reg(c, a2);
            c.f[2] = reg(c, a1);
            c.f[3] = fp::cvt_s_w(c.f[3]);
            c.f[0] = reg(c, v0);
            c.f[1] = reg(c, v1);
            c.f[2] = fp::cvt_s_w(c.f[2]);
            li(c, v0, sp0 + 764u);
            c.f[1] = fp::cvt_s_w(c.f[1]);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            c.f[3] = fp::ee::div(c.fcr31, c.f[3], c.f[4]);
            c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[4]);
            st32((reg(c, v0)), c.f[3]);
            c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[4]);
            li(c, v0, sp0 + 760u);
            st32((reg(c, v0)), c.f[2]);
            c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[4]);
            li(c, v0, sp0 + 756u);
            st32((reg(c, v0)), c.f[1]);
            st32((sp0 + 752u), c.f[0]);
            c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1) + 6u)));
            c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1) + 4u)));
            c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1) + 2u)));
            c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1))));
            c.f[3] = reg(c, a2);
            c.f[2] = reg(c, a1);
            c.f[3] = fp::cvt_s_w(c.f[3]);
            c.f[0] = reg(c, v0);
            c.f[1] = reg(c, v1);
            c.f[2] = fp::cvt_s_w(c.f[2]);
            li(c, v0, sp0 + 748u);
            c.f[1] = fp::cvt_s_w(c.f[1]);
            c.f[3] = fp::ee::div(c.fcr31, c.f[3], c.f[4]);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[4]);
            st32((reg(c, v0)), c.f[3]);
            c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[4]);
            li(c, v0, sp0 + 744u);
            st32((reg(c, v0)), c.f[2]);
            c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[4]);
            li(c, v0, sp0 + 740u);
            st32((reg(c, v0)), c.f[1]);
            li(c, v0, ld32((sp0 + 272u)));
            st32((sp0 + 736u), c.f[0]);
            c.f[20] = ld32((reg(c, v0)));
            c.budget -= 80;
            li(c, a0, sp0 + 672u); CALL(0x00322CE0u, 0x00263CB4u);
            ld128((sp0 + 192u) & ~15u, c.r[v0]);
            li(c, v1, sp0 + 672u);
            li(c, a0, sp0 + 608u);
            c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
            li(c, a1, reg(c, v0) << 6);
            li(c, v0, ld32((sp0 + 364u)));
            li(c, a1, reg(c, v0) + reg(c, a1));
            ld128((reg(c, a1)) & ~15u, c.r[v0]);
            st128((reg(c, v1)) & ~15u, c.r[v0]);
            ld128((reg(c, a1) + 16u) & ~15u, c.r[v0]);
            st128((reg(c, v1) + 16u) & ~15u, c.r[v0]);
            ld128((reg(c, a1) + 32u) & ~15u, c.r[v0]);
            st128((reg(c, v1) + 32u) & ~15u, c.r[v0]);
            ld128((reg(c, a1) + 48u) & ~15u, c.r[v0]);
            c.budget -= 16;
            st128((reg(c, v1) + 48u) & ~15u, c.r[v0]); CALL(0x00322CE0u, 0x00263CF4u);
            ld128((sp0 + 176u) & ~15u, c.r[v0]);
            li(c, v1, sp0 + 608u);
            li(c, a0, sp0 + 480u);
            li(c, a2, sp0 + 672u);
            c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
            li(c, a1, reg(c, v0) << 6);
            li(c, v0, ld32((sp0 + 364u)));
            li(c, a3, reg(c, v0) + reg(c, a1));
            ld128((reg(c, a3)) & ~15u, c.r[v0]);
            li(c, a1, sp0 + 784u);
            st128((reg(c, v1)) & ~15u, c.r[v0]);
            ld128((reg(c, a3) + 16u) & ~15u, c.r[v0]);
            st128((reg(c, v1) + 16u) & ~15u, c.r[v0]);
            ld128((reg(c, a3) + 32u) & ~15u, c.r[v0]);
            st128((reg(c, v1) + 32u) & ~15u, c.r[v0]);
            ld128((reg(c, a3) + 48u) & ~15u, c.r[v0]);
            c.budget -= 18;
            st128((reg(c, v1) + 48u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x00263D3Cu);
            ld128((sp0 + 480u) & ~15u, c.r[v0]);
            li(c, a0, sp0 + 464u);
            li(c, a1, sp0 + 768u);
            li(c, a2, sp0 + 608u);
            c.budget -= 6;
            st128((sp0 + 784u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x00263D54u);
            li(c, v0, sp0 + 452u);
            c.r[v1].sd[0] = sx(0x3F800000u);
            st32((reg(c, v0)), 0u);
            li(c, a0, sp0 + 416u);
            li(c, v0, sp0 + 456u);
            st32((sp0 + 448u), 0u);
            st32((reg(c, v0)), 0u);
            li(c, a1, sp0 + 752u);
            li(c, v0, sp0 + 460u);
            st32((sp0 + 432u), 0u);
            st32((reg(c, v0)), reg(c, v1));
            li(c, a2, sp0 + 672u);
            li(c, v0, sp0 + 444u);
            ld128((sp0 + 448u) & ~15u, c.r[a3]);
            st32((reg(c, v0)), reg(c, v1));
            li(c, v0, sp0 + 436u);
            st32((reg(c, v0)), 0u);
            li(c, v0, sp0 + 440u);
            st32((reg(c, v0)), 0u);
            ld128((sp0 + 464u) & ~15u, c.r[v0]);
            ld128((sp0 + 432u) & ~15u, c.r[v1]);
            st128((sp0 + 768u) & ~15u, c.r[v0]);
            li(c, v0, sp0 + 720u);
            st128((reg(c, v0)) & ~15u, c.r[a3]);
            li(c, v0, sp0 + 656u);
            c.budget -= 27;
            st128((reg(c, v0)) & ~15u, c.r[v1]); CALL(0x003239D0u, 0x00263DC0u);
            ld128((sp0 + 416u) & ~15u, c.r[v0]);
            li(c, a0, sp0 + 400u);
            li(c, a1, sp0 + 736u);
            li(c, a2, sp0 + 608u);
            c.budget -= 6;
            st128((sp0 + 752u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x00263DD8u);
            ld128((sp0 + 400u) & ~15u, c.r[v0]);
            li(c, a0, sp0 + 752u);
            c.budget -= 4;
            st128((sp0 + 736u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x00263DE8u);
            c.budget -= 2;
            li(c, a0, sp0 + 736u); CALL(0x00323F00u, 0x00263DF0u);
            ld128((sp0 + 192u) & ~15u, c.r[v0]);
            ld128((sp0 + 784u) & ~15u, c.r[a1]);
            c.r[a0].d[0] = c.r[v0].d[0] & 255ull;
            ld128((sp0 + 176u) & ~15u, c.r[v0]);
            c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
            li(c, v0, ld32((reg(c, s5) + 696u)));
            li(c, v0, reg(c, v0) + reg(c, s4));
            st128((reg(c, v0)) & ~15u, c.r[a1]);
            li(c, v0, ld32((reg(c, s5) + 696u)));
            ld128((sp0 + 752u) & ~15u, c.r[a1]);
            li(c, v0, reg(c, v0) + reg(c, s4));
            st128((reg(c, v0) + 32u) & ~15u, c.r[a1]);
            li(c, v0, ld32((reg(c, s5) + 696u)));
            li(c, v0, reg(c, v0) + reg(c, s4));
            st16((reg(c, v0) + 64u), static_cast<std::uint16_t>(reg(c, a0)));
            li(c, v0, ld32((reg(c, s5) + 696u)));
            ld128((sp0 + 768u) & ~15u, c.r[a0]);
            li(c, v0, reg(c, v0) + reg(c, s4));
            st128((reg(c, v0) + 16u) & ~15u, c.r[a0]);
            li(c, v0, ld32((reg(c, s5) + 696u)));
            ld128((sp0 + 736u) & ~15u, c.r[a0]);
            li(c, v0, reg(c, v0) + reg(c, s4));
            st128((reg(c, v0) + 48u) & ~15u, c.r[a0]);
            li(c, v0, ld32((reg(c, s5) + 696u)));
            li(c, v0, reg(c, v0) + reg(c, s4));
            st16((reg(c, v0) + 66u), static_cast<std::uint16_t>(reg(c, v1)));
            li(c, v0, ld32((reg(c, s5) + 696u)));
            li(c, v0, reg(c, v0) + reg(c, s4));
            st32((reg(c, v0) + 68u), c.f[20]);
            c.budget -= 30;
L_00263E68:;
            c.budget -= 2;
            CALL(0x001AF5B0u, 0x00263E70u);
            c.budget -= 2;
            if (c.r[v0].sd[0] >= 0) {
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
            c.f[0] = 0u;
            c.r[v0].sd[0] = sx(0x4F800000u);
            c.f[2] = reg(c, v0);
            li(c, v1, ld32((reg(c, s5) + 696u)));
            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
            c.f[0] = fp::ee::div(c.fcr31, c.f[3], c.f[2]);
            c.r[v0].sd[0] = sx(0x43340000u);
            c.f[1] = reg(c, v0);
            li(c, v0, ld32((sp0 + 336u)));
            c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[0]);
            li(c, v0, reg(c, v0) + 1u);
            st32((sp0 + 336u), reg(c, v0));
            li(c, v0, reg(c, v1) + reg(c, s4));
            li(c, s4, reg(c, s4) + 80u);
            st32((reg(c, v0) + 72u), c.f[0]);
            c.budget -= 16;
L_00263EE0:;
            li(c, v0, ld32((sp0 + 368u)));
            li(c, s6, reg(c, s6) + 1u);
            c.budget -= 4;
            { const bool t = c.r[s6].d[0] != c.r[v0].d[0];  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002639A8u | kUnwind; return true; } goto L_002639A8; } }
            c.budget -= 2;
            { const bool t = 0ull == 0ull; c.r[s6].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002639A8u | kUnwind; return true; } goto L_002639A8; } }
L_00263EF8:;
            li(c, v0, sp0 + 516u);
            st32((reg(c, v0)), 0u);
            li(c, v1, 0u + 255u);
            c.r[v0].sd[0] = sx(0x45800000u);
            ld128((reg(c, s2)) & ~15u, c.r[a2]);
            c.f[4] = reg(c, v0);
            st32((sp0 + 512u), 0u);
            st32((sp0 + 496u), 0u);
            li(c, v0, sp0 + 520u);
            st32((reg(c, v0)), 0u);
            li(c, v0, sp0 + 524u);
            st32((reg(c, v0)), 0u);
            li(c, v0, sp0 + 500u);
            ld128((sp0 + 512u) & ~15u, c.r[a1]);
            st32((reg(c, v0)), 0u);
            li(c, v0, sp0 + 504u);
            st32((reg(c, v0)), 0u);
            li(c, v0, sp0 + 508u);
            st32((reg(c, v0)), 0u);
            li(c, v0, ld32((reg(c, s5) + 696u)));
            ld128((sp0 + 496u) & ~15u, c.r[a0]);
            li(c, v0, reg(c, v0) + reg(c, s4));
            st128((reg(c, v0)) & ~15u, c.r[a2]);
            c.r[t1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1) + 6u)));
            c.r[t0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1) + 4u)));
            c.r[a3].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1) + 2u)));
            c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1))));
            li(c, v0, ld32((reg(c, s5) + 696u)));
            c.f[3] = reg(c, t1);
            c.f[2] = reg(c, t0);
            c.f[3] = fp::cvt_s_w(c.f[3]);
            c.f[0] = reg(c, a2);
            c.f[1] = reg(c, a3);
            c.f[2] = fp::cvt_s_w(c.f[2]);
            li(c, a2, reg(c, v0) + reg(c, s4));
            li(c, v0, sp0 + 540u);
            c.f[1] = fp::cvt_s_w(c.f[1]);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            c.f[3] = fp::ee::div(c.fcr31, c.f[3], c.f[4]);
            c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[4]);
            st32((reg(c, v0)), c.f[3]);
            c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[4]);
            li(c, v0, sp0 + 536u);
            st32((reg(c, v0)), c.f[2]);
            c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[4]);
            li(c, v0, sp0 + 532u);
            st32((reg(c, v0)), c.f[1]);
            st32((sp0 + 528u), c.f[0]);
            ld128((sp0 + 528u) & ~15u, c.r[v0]);
            st128((reg(c, a2) + 32u) & ~15u, c.r[v0]);
            c.r[a2].d[0] = ld8((reg(c, s3)));
            li(c, v0, ld32((reg(c, s5) + 696u)));
            li(c, a2, reg(c, s0) + reg(c, a2));
            c.r[a2].d[0] = ld8((reg(c, a2)));
            li(c, v0, reg(c, v0) + reg(c, s4));
            st16((reg(c, v0) + 64u), static_cast<std::uint16_t>(reg(c, a2)));
            li(c, v0, ld32((reg(c, s5) + 696u)));
            li(c, v0, reg(c, v0) + reg(c, s4));
            st128((reg(c, v0) + 16u) & ~15u, c.r[a1]);
            li(c, v0, ld32((reg(c, s5) + 696u)));
            li(c, v0, reg(c, v0) + reg(c, s4));
            st128((reg(c, v0) + 48u) & ~15u, c.r[a0]);
            li(c, v0, ld32((reg(c, s5) + 696u)));
            li(c, v0, reg(c, v0) + reg(c, s4));
            c.budget -= 67;
            { const bool t = 0ull == 0ull; st16((reg(c, v0) + 66u), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00263E68u | kUnwind; return true; } goto L_00263E68; } }
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 160u));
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 816u);  c.pc = to; return true; }
}

// FUN_0034BC20: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100270, 100380, 100480, 1022A0, 13D030, 13D0A0, 153FE0, 154110, 154CD0, 154D40, 159920, 159950, 1599B0, 1892C0, 3189D0, 322740, 322B90, 322C50, 322CE0; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0034BC20(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 656u); sp0 = reg(c, sp);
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
    li(c, s0, ld32((reg(c, a0) + 12u)));
    c.budget -= 17;
    li(c, a0, sp0 + 608u); CALL(0x00154D40u, 0x0034BC64u);
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, s7, sp0 + 628u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, v0, sp0 + 624u);
    st32((reg(c, v0)), reg(c, v1));
    li(c, s8, sp0 + 632u);
    li(c, v0, sp0 + 636u);
    st16((sp0 + 640u), static_cast<std::uint16_t>(0u));
    st32((reg(c, v0)), 0u);
    st16((sp0 + 642u), static_cast<std::uint16_t>(0u));
    li(c, v0, 0u + 67u);
    st32((reg(c, s7)), 0u);
    st32((reg(c, s8)), 0u);
    c.r[v1].sd[0] = static_cast<std::int8_t>(ld8((reg(c, s0))));
    c.budget -= 16;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0]; c.r[s2].d[0] = 0ull + 0ull;  if (t) { goto L_0034BF40; } }
    c.r[v1].sd[0] = static_cast<std::int8_t>(ld8((reg(c, s0) + 1u)));
    li(c, v0, 0u + 77u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0034BF40; } }
    c.r[v1].sd[0] = static_cast<std::int8_t>(ld8((reg(c, s0) + 2u)));
    li(c, v0, 0u + 80u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0034BF40; } }
    c.r[v1].sd[0] = static_cast<std::int8_t>(ld8((reg(c, s0) + 3u)));
    li(c, v0, 0u + 83u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0034BF40; } }
    c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 1;
L_0034BCD8:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, ld32((reg(c, s0) + 8u))); CALL(0x00100270u, 0x0034BCE8u);
        c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 4;
        c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x001892C0u, 0x0034BCF8u);
        li(c, a0, sp0 + 608u);
        c.budget -= 3;
        c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00153FE0u, 0x0034BD04u);
        c.budget -= 2;
        c.r[v0].d[0] = ld16((sp0 + 640u));
    } else {
        li(c, a1, ld32((reg(c, s4) + 12u)));
        c.budget -= 3;
        li(c, a0, sp0 + 608u); CALL(0x00153FE0u, 0x0034BD18u);
        c.r[v0].d[0] = ld16((sp0 + 640u));
        c.budget -= 1;
    }
    st16((reg(c, s4) + 2u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[v0].d[0] = ld16((reg(c, s4) + 2u));
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[s5].d[0] = 0ull + 0ull;
        li(c, v0, reg(c, s0) << 1);
        li(c, v0, reg(c, v0) + reg(c, s0));
        li(c, v0, reg(c, v0) << 8);
        c.budget -= 7;
        li(c, a0, reg(c, v0) + 16u); CALL(0x00100480u, 0x0034BD48u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
            if (!t) {
                c.r[a1].sd[0] = sx(0x00150000u);
                c.r[a2].sd[0] = sx(0x00150000u);
                c.r[t0].d[0] = c.r[s0].d[0] + 0ull;
                li(c, s5, 0u + 1u);
                c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                li(c, a1, reg(c, a1) - 6016u);
                li(c, a2, reg(c, a2) - 5744u);
                c.budget -= 9;
                li(c, a3, 0u + 768u); CALL(0x001022A0u, 0x0034BD74u);
                c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
                c.budget -= 1;
            }
        }
        st32((reg(c, s4) + 24u), reg(c, s1));
        c.r[v0].d[0] = ld16((reg(c, s4) + 2u));
        c.budget -= 4;
        li(c, a0, reg(c, v0) << 1); CALL(0x00100480u, 0x0034BD88u);
        st32((reg(c, s4) + 8u), reg(c, v0));
        c.budget -= 3;
        li(c, a0, sp0 + 544u); CALL(0x00322CE0u, 0x0034BD94u);
        c.budget -= 2;
        li(c, a0, sp0 + 544u); CALL(0x00322CE0u, 0x0034BD9Cu);
        c.budget -= 2;
        li(c, a0, sp0 + 352u); CALL(0x001599B0u, 0x0034BDA4u);
        c.f[12] = ld32((reg(c, gp) - 29956u));
        c.budget -= 3;
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00322C50u, 0x0034BDB0u);
        c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
        li(c, a0, sp0 + 416u);
        c.budget -= 4;
        li(c, a2, sp0 + 544u); CALL(0x00322740u, 0x0034BDC0u);
        li(c, a0, sp0 + 480u);
        c.budget -= 3;
        li(c, a1, sp0 + 416u); CALL(0x00159950u, 0x0034BDCCu);
        c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 3;
        li(c, a0, sp0 + 544u); CALL(0x00159920u, 0x0034BDD8u);
        c.budget -= 2;
        li(c, a0, sp0 + 160u); CALL(0x001599B0u, 0x0034BDE0u);
        c.f[12] = ld32((reg(c, gp) - 29952u));
        c.budget -= 3;
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00322B90u, 0x0034BDECu);
        c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
        li(c, a0, sp0 + 224u);
        c.budget -= 4;
        li(c, a2, sp0 + 544u); CALL(0x00322740u, 0x0034BDFCu);
        li(c, a0, sp0 + 288u);
        c.budget -= 3;
        li(c, a1, sp0 + 224u); CALL(0x00159950u, 0x0034BE08u);
        c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 3;
        li(c, a0, sp0 + 544u); CALL(0x00159920u, 0x0034BE14u);
        c.r[v0].d[0] = ld16((reg(c, s4) + 2u));
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 4;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s5].d[0] = 0ull + 0ull;
            if (!t) {
                { bool again;
                do {
                    li(c, v0, sp0 + 636u);
                    c.r[s0].d[0] = c.r[s5].d[0] & 65535ull;
                    li(c, v1, ld32((reg(c, v0))));
                    li(c, a0, reg(c, s0) << 1);
                    li(c, a2, ld32((reg(c, s7))));
                    li(c, a3, reg(c, s0) << 2);
                    li(c, a1, ld32((reg(c, s8))));
                    li(c, v0, ld32((reg(c, s4) + 8u)));
                    li(c, v1, reg(c, v1) + reg(c, a0));
                    li(c, a2, reg(c, a2) + reg(c, a3));
                    c.r[v1].d[0] = ld16((reg(c, v1)));
                    li(c, a2, ld32((reg(c, a2))));
                    li(c, v0, reg(c, v0) + reg(c, a0));
                    li(c, s1, reg(c, a1) + reg(c, a2));
                    st16((reg(c, v0)), static_cast<std::uint16_t>(reg(c, v1)));
                    li(c, v0, ld32((reg(c, s1) + 12u)));
                    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                    c.budget -= 19;
                    if (c.r[v0].d[0] == 0ull) {
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0013D0A0u, 0x0034BF50u);
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[a1].d[0] = ld16((reg(c, s3)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0034BE74u | kUnwind; return true; } goto L_0034BE74; } }
                    }
                    c.r[a1].d[0] = ld16((reg(c, s3)));
                    c.budget -= 1;
L_0034BE74:;
                    c.budget -= 2;
                    if (c.r[a1].d[0] != 0ull) {
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0013D030u, 0x0034BE84u);
                    }
                    li(c, v0, reg(c, s0) << 1);
                    li(c, a2, 0u + 1u);
                    li(c, v1, reg(c, v0) + reg(c, s0));
                    c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
                    li(c, v0, ld32((reg(c, s4) + 24u)));
                    li(c, s0, reg(c, v1) << 8);
                    li(c, a0, reg(c, v0) + reg(c, s0));
                    li(c, t9, ld32((reg(c, a0) + 12u)));
                    li(c, t9, ld32((reg(c, t9) + 12u)));
                    c.budget -= 11;
                    c.r[a3].d[0] = c.r[a2].d[0] + 0ull; VCALL(0x0034BEB0u);
                    li(c, v0, ld32((reg(c, s4) + 24u)));
                    c.r[a1].d[0] = c.r[s6].d[0] + 0ull;
                    li(c, v0, reg(c, v0) + reg(c, s0));
                    li(c, a0, ld32((reg(c, v0))));
                    li(c, t9, ld32((reg(c, a0) + 276u)));
                    li(c, t9, ld32((reg(c, t9) + 32u)));
                    c.budget -= 8;
                    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x0034BED0u);
                    li(c, v1, ld32((reg(c, s4) + 24u)));
                    ld128((sp0 + 544u) & ~15u, c.r[v0]);
                    li(c, v1, reg(c, v1) + reg(c, s0));
                    li(c, a0, ld32((reg(c, v1) + 4u)));
                    st128((reg(c, a0)) & ~15u, c.r[v0]);
                    li(c, v0, sp0 + 560u);
                    ld128((reg(c, v0)) & ~15u, c.r[v0]);
                    st128((reg(c, a0) + 16u) & ~15u, c.r[v0]);
                    li(c, v0, sp0 + 576u);
                    ld128((reg(c, v0)) & ~15u, c.r[v0]);
                    st128((reg(c, a0) + 32u) & ~15u, c.r[v0]);
                    li(c, v0, sp0 + 592u);
                    ld128((reg(c, v0)) & ~15u, c.r[v0]);
                    c.budget -= 15;
                    st128((reg(c, a0) + 48u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x0034BF0Cu);
                    c.r[v0].d[0] = ld16((reg(c, s4) + 2u));
                    li(c, v1, reg(c, s5) + 1u);
                    c.r[s5].d[0] = c.r[v1].d[0] & 65535ull;
                    c.r[v0].d[0] = c.r[s5].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 6;
                    again = c.r[v0].d[0] != 0ull;
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0034BE24u | kUnwind; return true; } }
                } while (again); }
            }
        }
        st8((reg(c, s4) + 20u), static_cast<std::uint8_t>(0u));
        c.budget -= 1;
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00100380u, 0x0034BF30u);
    c.budget -= 2;
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, v0, sp0 + 624u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, a0, sp0 + 608u);
    c.budget -= 5;
    st32((reg(c, v0)), reg(c, v1)); CALL(0x00154110u, 0x0034BF6Cu);
    li(c, a0, sp0 + 608u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x00154CD0u, 0x0034BF78u);
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0034BF38u | kUnwind; return true; }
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 656u);  c.pc = to; return true; }
L_0034BF40:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0034BCD8u | kUnwind; return true; } goto L_0034BCD8; } }
}
