// Modulo combat: funciones a mano. Lo incluye overrides_manual.cpp; rango de direcciones y evidencia en config/modules.csv.

// FUN_001D0700: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1063A0, 11D110, 135C90, 1363C0, 137CA0, 137D00, 137DB0, 13B180, 13B240, 13B880, 140900, 142380, 154200, 1597F0, 15F010, 188A10, 188AC0, 188CB0, 188E40, 188F20, 1AF5B0, 1B77F0, 1CC730, 1CC8C0, 1CE8B0, 1CE930, 1CEAA0, 1CF190, 1CF210, 1CF3B0, 1CF5B0, 1CFD00, 1CFF90, 1D01C0, 1D04D0, 1D8700, 1FAB80, 2A7080, 3189D0; 10 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_001D0700(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 336u); sp0 = reg(c, sp);
    st64((sp0 + 144u), c.r[ra].d[0]);
    st128((sp0 + 128u) & ~15u, c.r[s7]);
    st128((sp0 + 112u) & ~15u, c.r[s6]);
    c.r[s7].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    c.r[v0].d[0] = ld8((reg(c, a0) + 337u));
    c.budget -= 15;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
        if (t) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull + 0ull;
        } else {
            li(c, v1, ld32((reg(c, s4) + 292u)));
            li(c, v0, 0u + 20u);
            li(c, s3, ld32((reg(c, s4) + 348u)));
            li(c, a1, 0u + 1u);
            c.budget -= 6;
            { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; c.r[s5].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { goto L_001D1300; } }
            li(c, v0, 0u + 14u);
            c.budget -= 3;
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                li(c, v1, ld32((reg(c, s4) + 232u)));
                c.r[v0].sd[0] = sx(0x00510000u);
                li(c, a0, ld32((reg(c, v1))));
                c.budget -= 5;
                c.f[12] = ld32((reg(c, v0) + 5904u)); CALL(0x00188AC0u, 0x001D121Cu);
                c.f[0] = ld32((reg(c, s4) + 308u));
                c.r[v0].sd[0] = sx(0x40490000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                c.f[1] = reg(c, v0);
                c.budget -= 6;
                c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(0x0011D110u, 0x001D1234u);
                c.r[a0].sd[0] = sx(0x3F800000u);
                st32((sp0 + 304u), 0u);
                c.f[3] = 0u;
                st32((sp0 + 308u), 0u);
                c.f[2] = reg(c, a0);
                st32((sp0 + 312u), 0u);
                c.f[0] = c.f[0] ^ fp::kSign;
                st32((sp0 + 316u), reg(c, a0));
                c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
                li(c, v1, ld32((reg(c, s4) + 64u)));
                c.f[1] = fp::ee::sub(c.fcr31, c.f[0], c.f[3]);
                st32((sp0 + 300u), reg(c, a0));
                ld128((sp0 + 304u) & ~15u, c.r[v0]);
                c.f[4] = ld32((reg(c, s4) + 308u));
                c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                li(c, a0, reg(c, v1) + 784u);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[3], c.f[3]);
                st128((reg(c, v1) + 800u) & ~15u, c.r[v0]);
                c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[2]);
                c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[3]);
                c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[1]);
                c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[3]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[0]);
                st32((sp0 + 288u), c.f[2]);
                st32((sp0 + 292u), c.f[1]);
                st32((sp0 + 296u), c.f[0]);
                ld128((sp0 + 288u) & ~15u, c.r[v0]);
                st128((reg(c, v1) + 816u) & ~15u, c.r[v0]);
                c.budget -= 30;
                st32((reg(c, v1) + 832u), 0u); CALL(0x001597F0u, 0x001D12ACu);
                c.r[v0].sd[0] = sx(0x00510000u);
                c.r[v1].sd[0] = sx(0x3C230000u);
                c.f[2] = ld32((reg(c, s4) + 308u));
                c.r[a0].d[0] = c.r[v1].d[0] | 55050ull;
                c.f[3] = ld32((reg(c, v0) + 5904u));
                c.r[v1].sd[0] = sx(0x3F800000u);
                c.f[1] = 0u;
                c.f[4] = reg(c, a0);
                c.f[0] = reg(c, v1);
                c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
                c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[3]);
                fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                c.budget -= 15;
                { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s4) + 308u), c.f[1]);  if (t) { goto L_001D1314; } }
                li(c, a1, ld32((reg(c, s4) + 276u)));
                c.budget -= 3;
                li(c, a0, ld32((reg(c, s4) + 200u))); CALL(0x001B77F0u, 0x001D12F4u);
                li(c, v0, 0u + 20u);
                c.budget -= 3;
                { const bool t = 0ull == 0ull; st32((reg(c, s4) + 292u), reg(c, v0));  if (t) { goto L_001D1314; } }
            }
            li(c, v0, 0u + 13u);
            c.budget -= 3;
            { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_001D1178; } }
            li(c, v0, 0u + 12u);
            c.budget -= 3;
            { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_001D1084; } }
            li(c, v0, 0u + 11u);
            c.budget -= 3;
            { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_001D0FE0; } }
            li(c, v0, 0u + 10u);
            c.budget -= 3;
            { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_001D0BF0; } }
            li(c, v0, 0u + 3u);
            c.budget -= 3;
            { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_001D0B08; } }
            li(c, v0, 0u + 2u);
            c.budget -= 3;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                c.budget -= 2;
                if (c.r[v1].d[0] != c.r[a1].d[0]) {
                    c.budget -= 2;
                    if (c.r[v1].d[0] != 0ull) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.f[1] = ld32((reg(c, gp) - 31752u));  if (t) { goto L_001D1318; } }
                    }
                    c.budget -= 2;
                    CALL(0x001363C0u, 0x001D07C8u);
                    c.budget -= 2;
                    CALL(0x001363C0u, 0x001D07D0u);
                    li(c, a0, ld32((reg(c, v0) + juego::reproductor_flujos)));
                    c.budget -= 3;
                    li(c, a1, 0u + 323u); CALL(0x001CEAA0u, 0x001D07DCu);
                    st32((reg(c, s4) + 284u), reg(c, v0));
                    li(c, v0, ld32((reg(c, s4) + 244u)));
                    c.budget -= 4;
                    c.r[a0].d[0] = ld16((reg(c, v0) + 1078u)); CALL(0x001D8700u, 0x001D07ECu);
                    li(c, v1, ld32((reg(c, s4) + 244u)));
                    c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
                    li(c, v0, 0u + 1u);
                    c.r[v1].d[0] = ld16((reg(c, v1) + 1088u));
                    c.budget -= 6;
                    if (c.r[v1].d[0] != c.r[v0].d[0]) {
                        c.budget -= 2;
                        if (c.r[v1].d[0] != 0ull) {
                            c.budget -= 2;
                            { const bool t = 0ull == 0ull;  if (t) { goto L_001D085C; } }
                        }
                        c.r[v1].d[0] = c.r[a0].d[0] & 65535ull;
                        c.r[v0].sd[0] = sx(0x00470000u);
                        li(c, a0, reg(c, v1) + 1u);
                        li(c, v0, reg(c, v0) - 26368u);
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        li(c, s0, ld32((reg(c, v0))));
                        c.budget -= 9;
                        { const bool t = 0ull == 0ull; c.r[v1].d[0] = c.r[a0].d[0] & 65535ull;  if (t) { goto L_001D0884; } }
                    }
                    c.r[v1].d[0] = c.r[a0].d[0] & 65535ull;
                    c.r[v0].sd[0] = sx(0x00470000u);
                    li(c, a0, reg(c, v1) + 29u);
                    li(c, v0, reg(c, v0) - 26272u);
                    li(c, v1, reg(c, v1) << 2);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, s0, ld32((reg(c, v0))));
                    c.budget -= 9;
                    { const bool t = 0ull == 0ull; c.r[v1].d[0] = c.r[a0].d[0] & 65535ull;  if (t) { goto L_001D0884; } }
L_001D085C:;
                    c.budget -= 2;
                    CALL(0x001AF5B0u, 0x001D0864u);
                    c.r[v1].d[0] = c.r[v0].d[0] & 1ull;
                    c.r[v0].sd[0] = sx(0x00470000u);
                    li(c, a0, reg(c, v1) + 59u);
                    li(c, v0, reg(c, v0) - 26176u);
                    li(c, v1, reg(c, v1) << 2);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, s0, ld32((reg(c, v0))));
                    c.r[v1].d[0] = c.r[a0].d[0] & 65535ull;
                    c.budget -= 8;
L_001D0884:;
                    li(c, v0, ld32((reg(c, s4) + 224u)));
                    c.r[a2].d[0] = c.r[v1].d[0] & 65535ull;
                    c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                    li(c, v0, ld32((reg(c, v0))));
                    li(c, v1, ld32((reg(c, v0) + 20u)));
                    li(c, v0, ld32((reg(c, v0) + 24u)));
                    li(c, v1, ld32((reg(c, v1) + 8u)));
                    c.budget -= 9;
                    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x001D04D0u, 0x001D08A8u);
                    c.budget -= 2;
                    c.r[s1].d[0] = ld16((reg(c, gp) - 28964u)); CALL(0x001363C0u, 0x001D08B0u);
                    c.budget -= 2;
                    CALL(0x001363C0u, 0x001D08B8u);
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                    c.r[a1].sd[0] = sx(0x00470000u);
                    li(c, s0, ld32((reg(c, v0) + juego::reproductor_flujos)));
                    c.r[a2].d[0] = c.r[s1].d[0] + 0ull;
                    c.budget -= 6;
                    li(c, a1, reg(c, a1) - 25088u); CALL(0x00154200u, 0x001D08D0u);
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                    c.budget -= 3;
                    c.r[a1].d[0] = c.r[v0].d[0] + 0ull; CALL(0x001CEAA0u, 0x001D08DCu);
                    st32((reg(c, s4) + 288u), reg(c, v0));
                    c.budget -= 3;
                    li(c, s0, ld32((reg(c, s4) + 288u))); CALL(0x001363C0u, 0x001D08E8u);
                    c.budget -= 2;
                    CALL(0x001363C0u, 0x001D08F0u);
                    c.budget -= 2;
                    { const bool t = c.r[s0].sd[0] < 0; li(c, s1, ld32((reg(c, v0) + juego::reproductor_flujos)));
                        if (!t) {
                            c.r[v0].sd[0] = sx(0x3F800000u);
                            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                            c.f[12] = reg(c, v0);
                            c.budget -= 5;
                            c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x001CE8B0u, 0x001D090Cu);
                            li(c, v0, ld32((reg(c, s1) + 4u)));
                            li(c, v1, reg(c, s0) << 2);
                            li(c, v1, reg(c, v1) + reg(c, s0));
                            c.r[a1].d[0] = 0ull + 0ull;
                            li(c, v1, reg(c, v1) << 3);
                            c.f[12] = 0u;
                            c.budget -= 8;
                            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF5B0u, 0x001D092Cu);
                        }
                    }
                    st32((reg(c, s4) + 320u), 0u);
                    c.f[12] = 0u;
                    st8((reg(c, s4) + 334u), static_cast<std::uint8_t>(0u));
                    st32((reg(c, s4) + 308u), 0u);
                    li(c, v0, ld32((reg(c, s4) + 244u)));
                    c.budget -= 7;
                    li(c, a0, reg(c, v0) + 192u); CALL(0x001FAB80u, 0x001D0948u);
                    li(c, v0, ld32((reg(c, s4) + 224u)));
                    li(c, a0, ld32((reg(c, v0) + 8u)));
                    c.budget -= 4;
                    { const bool t = c.r[a0].d[0] == 0ull; li(c, a1, ld32((reg(c, s4) + 56u)));
                        if (!t) {
                            li(c, t9, ld32((reg(c, a0) + 16u)));
                            li(c, t9, ld32((reg(c, t9) + 20u)));
                            c.budget -= 4;
                            c.r[a2].d[0] = 0ull + 0ull; VCALL(0x001D0968u);
                        }
                    }
                    li(c, s0, ld32((reg(c, s4) + 224u)));
                    c.f[12] = 0u;
                    li(c, v0, ld32((reg(c, s0) + 8u)));
                    li(c, v0, ld32((reg(c, v0))));
                    c.budget -= 6;
                    li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x001D0980u);
                    li(c, v0, ld32((reg(c, s0) + 8u)));
                    li(c, a0, ld32((reg(c, v0))));
                    li(c, t9, ld32((reg(c, a0) + 8u)));
                    li(c, t9, ld32((reg(c, t9) + 36u)));
                    c.budget -= 6;
                    VCALL(0x001D0998u);
                    li(c, v0, ld32((reg(c, s4) + 292u)));
                    li(c, v0, reg(c, v0) + 1u);
                    c.budget -= 4;
                    { const bool t = 0ull == 0ull; st32((reg(c, s4) + 292u), reg(c, v0));  if (t) { goto L_001D1314; } }
                }
                c.r[v0].sd[0] = sx(0x00510000u);
                c.f[1] = ld32((reg(c, s4) + 320u));
                c.f[0] = ld32((reg(c, v0) + 5904u));
                c.f[12] = 0u;
                c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                st32((reg(c, s4) + 320u), c.f[0]);
                li(c, v0, ld32((reg(c, s4) + 244u)));
                c.budget -= 9;
                li(c, a0, reg(c, v0) + 192u); CALL(0x001FAB80u, 0x001D09CCu);
                c.budget -= 2;
                CALL(0x001363C0u, 0x001D09D4u);
                c.budget -= 2;
                CALL(0x001363C0u, 0x001D09DCu);
                li(c, a0, ld32((reg(c, s4) + 288u)));
                c.budget -= 3;
                { const bool t = c.r[a0].sd[0] < 0; li(c, v0, ld32((reg(c, v0) + juego::reproductor_flujos)));
                    if (!t) {
                        li(c, v0, ld32((reg(c, v0) + 4u)));
                        li(c, v1, reg(c, a0) << 2);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, v1, reg(c, v1) << 3);
                        c.budget -= 6;
                        li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF190u, 0x001D0A00u);
                        c.budget -= 2;
                        c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                    } else {
                        c.r[v0].d[0] = 0ull + 0ull;
                        c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                        c.budget -= 2;
                    }
                }
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_001D1314; } }
                c.f[1] = ld32((reg(c, s4) + 320u));
                c.r[v0].sd[0] = sx(0x42700000u);
                c.f[0] = reg(c, v0);
                fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
                c.budget -= 7;
                { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_001D1314; } }
                c.budget -= 2;
                CALL(0x001363C0u, 0x001D0A3Cu);
                li(c, a1, ld32((reg(c, v0) + 8u)));
                c.budget -= 3;
                if (c.r[a1].d[0] != 0ull) {
                    li(c, a1, reg(c, a1) + 672u);
                    c.budget -= 1;
                }
                li(c, v1, ld32((reg(c, s4) + 232u)));
                c.r[v0].sd[0] = sx(0x3D4C0000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
                c.f[12] = reg(c, v0);
                c.budget -= 6;
                li(c, a0, ld32((reg(c, v1)))); CALL(0x00188CB0u, 0x001D0A64u);
                st32((reg(c, s4) + 320u), 0u);
                li(c, v0, ld32((reg(c, s4) + 292u)));
                li(c, v0, reg(c, v0) + 1u);
                c.budget -= 5;
                { const bool t = 0ull == 0ull; st32((reg(c, s4) + 292u), reg(c, v0));  if (t) { goto L_001D1314; } }
            }
            li(c, v0, ld32((reg(c, s4) + 244u)));
            c.f[12] = 0u;
            c.budget -= 4;
            li(c, a0, reg(c, v0) + 192u); CALL(0x001FAB80u, 0x001D0A88u);
            li(c, v1, ld32((reg(c, s4) + 232u)));
            c.r[v0].sd[0] = sx(0x00510000u);
            li(c, a0, ld32((reg(c, v1))));
            c.budget -= 5;
            c.f[12] = ld32((reg(c, v0) + 5904u)); CALL(0x00188AC0u, 0x001D0A9Cu);
            li(c, v0, ld32((reg(c, s4) + 232u)));
            c.budget -= 3;
            li(c, a0, ld32((reg(c, v0)))); CALL(0x00188A10u, 0x001D0AA8u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_001D13C0; } }
L_001D0AB0:;
            c.f[4] = ld32((reg(c, s4) + 308u));
            c.r[v0].sd[0] = sx(0x3F4C0000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
            c.f[3] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[4]) < fp::key(c.f[3]));
            c.budget -= 8;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.r[v0].sd[0] = sx(0x00510000u);
                c.r[v1].sd[0] = sx(0x3D4C0000u);
                c.f[1] = ld32((reg(c, v0) + 5904u));
                c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
                c.f[0] = 0u;
                c.f[2] = reg(c, v1);
                c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[4]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[1]);
                fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[3]));
                c.budget -= 11;
                { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s4) + 308u), c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D0AD0u | kUnwind; return true; } goto L_001D0AD0; } }
                c.budget -= 2;
                st32((reg(c, s4) + 308u), c.f[3]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x001D0AD0u | kUnwind; return true; }
            }
L_001D0AD0:;
            li(c, s0, ld32((reg(c, s4) + 224u)));
            c.f[12] = ld32((reg(c, s4) + 308u));
            li(c, v0, ld32((reg(c, s0) + 8u)));
            li(c, v0, ld32((reg(c, v0))));
            c.budget -= 6;
            li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x001D0AE8u);
            li(c, v0, ld32((reg(c, s0) + 8u)));
            li(c, a0, ld32((reg(c, v0))));
            li(c, t9, ld32((reg(c, a0) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 36u)));
            c.budget -= 6;
            VCALL(0x001D0B00u);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { goto L_001D1314; } }
L_001D0B08:;
            c.f[4] = ld32((reg(c, s4) + 308u));
            c.r[v0].sd[0] = sx(0x3F4C0000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
            c.f[3] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[4]) < fp::key(c.f[3]));
            c.budget -= 8;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.r[v0].sd[0] = sx(0x00510000u);
                c.r[v1].sd[0] = sx(0x3D4C0000u);
                c.f[1] = ld32((reg(c, v0) + 5904u));
                c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
                c.f[0] = 0u;
                c.f[2] = reg(c, v1);
                c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[4]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[1]);
                fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[3]));
                c.budget -= 11;
                { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s4) + 308u), c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D0B28u | kUnwind; return true; } goto L_001D0B28; } }
                c.budget -= 2;
                st32((reg(c, s4) + 308u), c.f[3]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x001D0B28u | kUnwind; return true; }
            }
L_001D0B28:;
            li(c, s0, ld32((reg(c, s4) + 224u)));
            c.f[12] = ld32((reg(c, s4) + 308u));
            li(c, v0, ld32((reg(c, s0) + 8u)));
            li(c, v0, ld32((reg(c, v0))));
            c.budget -= 6;
            li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x001D0B40u);
            li(c, v0, ld32((reg(c, s0) + 8u)));
            li(c, a0, ld32((reg(c, v0))));
            li(c, t9, ld32((reg(c, a0) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 36u)));
            c.budget -= 6;
            VCALL(0x001D0B58u);
            li(c, v1, ld32((reg(c, s4) + 232u)));
            c.r[v0].sd[0] = sx(0x00510000u);
            li(c, a0, ld32((reg(c, v1))));
            c.budget -= 5;
            c.f[12] = ld32((reg(c, v0) + 5904u)); CALL(0x00188AC0u, 0x001D0B6Cu);
            li(c, v0, ld32((reg(c, s4) + 232u)));
            c.budget -= 3;
            li(c, a0, ld32((reg(c, v0)))); CALL(0x00188A10u, 0x001D0B78u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001D1314; } }
            st32((reg(c, s4) + 312u), 0u);
            li(c, v0, ld32((reg(c, s4) + 244u)));
            c.r[v0].d[0] = ld16((reg(c, v0) + 16524u));
            c.r[at].d[0] = c.r[v0].sd[0] < 3ll ? 1ull : 0ull;
            c.budget -= 6;
            if (c.r[at].d[0] != 0ull) {
                c.r[v0].sd[0] = sx(0x44610000u);
                c.budget -= 3;
                st32((reg(c, s4) + 196u), reg(c, v0));
            } else {
                c.r[v0].sd[0] = sx(0x43E10000u);
                st32((reg(c, s4) + 196u), reg(c, v0));
                c.budget -= 2;
            }
            st32((reg(c, s4) + 308u), 0u);
            li(c, a0, ld32((reg(c, s4) + 208u)));
            c.budget -= 4;
            if (c.r[a0].d[0] != 0ull) {
                c.r[a1].d[0] = ld16((reg(c, gp) - 31760u));
                li(c, a2, 0u + 127u);
                c.budget -= 4;
                li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x001D0BCCu);
                c.budget -= 2;
                c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
            } else {
                c.r[v0].d[0] = 0ull | 65535ull;
                c.budget -= 1;
            }
            st16((reg(c, s4) + 330u), static_cast<std::uint16_t>(reg(c, v0)));
            li(c, a0, ld32((reg(c, s4) + 244u)));
            c.budget -= 4;
            li(c, a1, 0u + 31u); CALL(0x002A7080u, 0x001D0BE8u);
            li(c, v0, 0u + 10u);
            st32((reg(c, s4) + 292u), reg(c, v0));
            c.budget -= 2;
L_001D0BF0:;
            c.f[1] = ld32((reg(c, s4) + 312u));
            li(c, s0, ld32((reg(c, s4) + 288u)));
            c.f[0] = ld32((reg(c, s4) + 196u));
            li(c, v0, 0u - 1u);
            c.f[20] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 9;
            { const bool t = c.r[s0].d[0] == c.r[v0].d[0];  if (t) { goto L_001D0E1C; } }
            c.budget -= 2;
            CALL(0x001363C0u, 0x001D0C1Cu);
            c.budget -= 2;
            CALL(0x001363C0u, 0x001D0C24u);
            li(c, a0, ld32((reg(c, v0) + juego::reproductor_flujos)));
            li(c, v0, reg(c, s0) << 2);
            li(c, v0, reg(c, v0) + reg(c, s0));
            li(c, v1, reg(c, v0) << 3);
            li(c, v0, ld32((reg(c, a0) + 4u)));
            li(c, v0, reg(c, v0) + reg(c, v1));
            c.budget -= 8;
            li(c, s6, ld32((reg(c, v0) + 32u))); CALL(0x001AF5B0u, 0x001D0C44u);
            c.budget -= 2;
            c.r[s2].d[0] = c.r[v0].d[0] & 3ull; CALL(0x001363C0u, 0x001D0C4Cu);
            c.budget -= 2;
            CALL(0x001363C0u, 0x001D0C54u);
            li(c, a0, ld32((reg(c, s4) + 288u)));
            c.budget -= 3;
            { const bool t = c.r[a0].sd[0] < 0; li(c, v0, ld32((reg(c, v0) + juego::reproductor_flujos)));
                if (!t) {
                    li(c, v0, ld32((reg(c, v0) + 4u)));
                    li(c, v1, reg(c, a0) << 2);
                    li(c, v1, reg(c, v1) + reg(c, a0));
                    li(c, v1, reg(c, v1) << 3);
                    c.budget -= 6;
                    li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF210u, 0x001D0C78u);
                    c.budget -= 2;
                    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                } else {
                    li(c, v0, 0u + 1u);
                    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                    c.budget -= 2;
                }
            }
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001D0DE0; } }
            li(c, v1, ld32((reg(c, s4) + 244u)));
            li(c, v0, 0u + 1u);
            c.r[v1].d[0] = ld16((reg(c, v1) + 1088u));
            c.budget -= 5;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                c.budget -= 2;
                if (c.r[v1].d[0] != 0ull) {
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; c.r[s0].sd[0] = sx(0x00470000u);  if (t) { goto L_001D0CD4; } }
                }
                c.r[s0].sd[0] = sx(0x00470000u);
                c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(25ll);
                c.budget -= 4;
                { const bool t = 0ull == 0ull; li(c, s0, reg(c, s0) - 26160u);  if (t) { goto L_001D0CDC; } }
            }
            c.r[s0].sd[0] = sx(0x00470000u);
            c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(53ll);
            c.budget -= 4;
            { const bool t = 0ull == 0ull; li(c, s0, reg(c, s0) - 26144u);  if (t) { goto L_001D0CDC; } }
L_001D0CD4:;
            c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(57ll);
            li(c, s0, reg(c, s0) - 26128u);
            c.budget -= 2;
L_001D0CDC:;
            c.r[v0].d[0] = c.r[s2].d[0] & 65535ull;
            c.r[a1].sd[0] = sx(0x00470000u);
            li(c, v0, reg(c, v0) << 2);
            c.r[a2].d[0] = ld16((reg(c, gp) - 28964u));
            li(c, v0, reg(c, s0) + reg(c, v0));
            li(c, a0, ld32((reg(c, v0))));
            c.budget -= 8;
            li(c, a1, reg(c, a1) - 25088u); CALL(0x00154200u, 0x001D0CFCu);
            c.budget -= 2;
            { const bool t = c.r[s6].d[0] != c.r[v0].d[0];  if (t) { goto L_001D1510; } }
            c.r[v0].d[0] = c.r[s2].d[0] & 65535ull;
            li(c, v0, reg(c, v0) + 1u);
            c.budget -= 4;
            { const bool t = 0ull == 0ull; c.r[s2].d[0] = c.r[v0].d[0] & 3ull;  if (t) { goto L_001D1510; } }
L_001D0D14:;
            li(c, v0, 0u + 57u);
            c.budget -= 3;
            if (c.r[a0].d[0] == c.r[v0].d[0]) {
                c.r[v0].d[0] = c.r[v1].d[0] & 1ull;
                li(c, v0, reg(c, v0) + 61u);
                c.budget -= 4;
                { const bool t = 0ull == 0ull; c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;  if (t) { goto L_001D0D38; } }
            }
L_001D0D30:;
            li(c, v0, reg(c, s1) + reg(c, s2));
            c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
            c.budget -= 2;
L_001D0D38:;
            c.budget -= 2;
            c.r[s6].d[0] = ld16((reg(c, gp) - 28964u)); CALL(0x001363C0u, 0x001D0D40u);
            c.budget -= 2;
            CALL(0x001363C0u, 0x001D0D48u);
            c.r[v1].d[0] = c.r[s2].d[0] & 65535ull;
            c.r[a1].sd[0] = sx(0x00470000u);
            li(c, s2, ld32((reg(c, v0) + juego::reproductor_flujos)));
            li(c, v1, reg(c, v1) << 2);
            c.r[a2].d[0] = c.r[s6].d[0] + 0ull;
            li(c, v0, reg(c, s0) + reg(c, v1));
            li(c, a0, ld32((reg(c, v0))));
            c.budget -= 9;
            li(c, a1, reg(c, a1) - 25088u); CALL(0x00154200u, 0x001D0D6Cu);
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.budget -= 3;
            c.r[a1].d[0] = c.r[v0].d[0] + 0ull; CALL(0x001CEAA0u, 0x001D0D78u);
            st32((reg(c, s4) + 288u), reg(c, v0));
            c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
            li(c, a0, ld32((reg(c, s4) + 216u)));
            c.budget -= 5;
            li(c, a2, 0u + 1u); CALL(0x00142380u, 0x001D0D8Cu);
            c.budget -= 2;
            li(c, a0, ld32((reg(c, s4) + 216u))); CALL(0x00140900u, 0x001D0D94u);
            c.budget -= 2;
            li(c, s1, ld32((reg(c, s4) + 288u))); CALL(0x001363C0u, 0x001D0D9Cu);
            c.budget -= 2;
            CALL(0x001363C0u, 0x001D0DA4u);
            c.budget -= 2;
            { const bool t = c.r[s1].sd[0] < 0; li(c, s0, ld32((reg(c, v0) + juego::reproductor_flujos)));
                if (!t) {
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                    c.f[12] = reg(c, v0);
                    c.budget -= 5;
                    c.r[a1].d[0] = c.r[s1].d[0] + 0ull; CALL(0x001CE8B0u, 0x001D0DC0u);
                    li(c, v0, ld32((reg(c, s0) + 4u)));
                    li(c, v1, reg(c, s1) << 2);
                    li(c, v1, reg(c, v1) + reg(c, s1));
                    c.r[a1].d[0] = 0ull + 0ull;
                    li(c, v1, reg(c, v1) << 3);
                    c.f[12] = 0u;
                    c.budget -= 8;
                    li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF5B0u, 0x001D0DE0u);
                }
            }
L_001D0DE0:;
            c.budget -= 2;
            CALL(0x001363C0u, 0x001D0DE8u);
            c.budget -= 2;
            CALL(0x001363C0u, 0x001D0DF0u);
            li(c, a0, ld32((reg(c, v0) + juego::reproductor_flujos)));
            c.f[0] = 0u;
            li(c, a1, ld32((reg(c, s4) + 288u)));
            c.r[v0].sd[0] = sx(0x3E190000u);
            c.r[v1].d[0] = c.r[v0].d[0] | 39322ull;
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.f[1] = reg(c, v0);
            c.f[2] = reg(c, v1);
            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 11;
            c.f[12] = fp::ee::msub(c.fcr31, c.facc, c.f[2], c.f[20]); CALL(0x001CE8B0u, 0x001D0E1Cu);
L_001D0E1C:;
            li(c, s0, ld32((reg(c, s4) + 224u)));
            c.r[v0].sd[0] = sx(0x3F4C0000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
            c.f[1] = reg(c, v0);
            c.f[0] = 0u;
            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            li(c, v0, ld32((reg(c, s0) + 8u)));
            c.f[12] = fp::ee::msub(c.fcr31, c.facc, c.f[1], c.f[20]);
            li(c, v0, ld32((reg(c, v0))));
            c.budget -= 12;
            li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x001D0E4Cu);
            li(c, v0, ld32((reg(c, s0) + 8u)));
            li(c, a0, ld32((reg(c, v0))));
            li(c, t9, ld32((reg(c, a0) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 36u)));
            c.budget -= 6;
            VCALL(0x001D0E64u);
            c.budget -= 2;
            { const bool t = c.r[s3].d[0] == 0ull;  if (t) { goto L_001D1528; } }
            li(c, t9, ld32((reg(c, s3) + 56u)));
            li(c, t9, ld32((reg(c, t9) + 212u)));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s3].d[0] + 0ull; VCALL(0x001D0E7Cu);
            c.f[2] = ld32((reg(c, s4) + 308u));
            c.r[s0].d[0] = c.r[v0].d[0] & 255ull;
            c.r[v0].sd[0] = sx(0x3F000000u);
            c.f[20] = reg(c, v0);
            c.r[v0].sd[0] = sx(0x43200000u);
            c.f[1] = reg(c, v0);
            c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[20]);
            c.r[v0].sd[0] = sx(0x4F000000u);
            c.f[0] = reg(c, v0);
            c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[2]);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
            c.budget -= 14;
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[0] = fp::cvt_w_s(c.f[1]);
                li(c, a1, c.f[0]);
                c.budget -= 4;
                c.r[a1].d[0] = c.r[a1].d[0] & 255ull;
            } else {
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                c.r[v0].sd[0] = sx(0x80000000u);
                c.f[0] = fp::cvt_w_s(c.f[0]);
                li(c, a1, c.f[0]);
                c.r[a1].d[0] = c.r[a1].d[0] | c.r[v0].d[0];
                c.r[a1].d[0] = c.r[a1].d[0] & 255ull;
                c.budget -= 7;
            }
            li(c, t9, ld32((reg(c, s3) + 56u)));
            c.r[v0].sd[0] = sx(0x42700000u);
            c.f[12] = reg(c, v0);
            li(c, t9, ld32((reg(c, t9) + 220u)));
            c.budget -= 6;
            c.r[a0].d[0] = c.r[s3].d[0] + 0ull; VCALL(0x001D0EF8u);
L_001D0EF8:;
            c.r[v0].sd[0] = sx(0x00510000u);
            c.f[2] = ld32((reg(c, s4) + 320u));
            c.f[1] = ld32((reg(c, v0) + 5904u));
            c.f[0] = 0u;
            c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 9;
            { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s4) + 320u), c.f[1]);
                if (t) {
                    c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                    c.budget -= 3;
                    c.r[a1].d[0] = 0ull + 0ull; CALL(0x001CFF90u, 0x001D15E8u);
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    c.budget -= 3;
                    st32((reg(c, s4) + 320u), reg(c, v0));
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x001D0F1Cu | kUnwind; return true; }
                }
            }
            li(c, v0, ld32((reg(c, s4) + 244u)));
            c.r[s1].d[0] = ld16((reg(c, v0) + 16524u));
            c.r[v0].d[0] = c.r[s1].sd[0] < 3ll ? 1ull : 0ull;
            c.budget -= 5;
            if (c.r[v0].d[0] == 0ull) {
                c.f[1] = ld32((reg(c, s4) + 304u));
                c.r[v0].sd[0] = sx(0x42200000u);
                c.f[0] = reg(c, v0);
                fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
                c.budget -= 7;
                if ((c.fcr31 & kFpuCondition) == 0) {
                    c.r[v0].sd[0] = sx(0xBD800000u);
                    c.r[s0].d[0] = 0ull + 0ull;
                    st32((reg(c, s4) + 308u), reg(c, v0));
                    st32((reg(c, s4) + 304u), c.f[0]);
                    c.budget -= 4;
                }
            }
            c.budget -= 2;
            if (c.r[s0].d[0] != 0ull) {
                c.r[v0].sd[0] = sx(0x3D4C0000u);
                c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;
                c.r[v0].sd[0] = sx(0x3DCC0000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
                c.f[1] = ld32((reg(c, s7)));
                c.f[2] = reg(c, v0);
                c.f[4] = ld32((reg(c, s4) + 308u));
                c.f[3] = reg(c, v1);
                c.f[0] = 0u;
                c.f[2] = fp::ee::mul(c.fcr31, c.f[2], c.f[1]);
                c.f[1] = fp::ee::add(c.fcr31, c.f[4], c.f[3]);
                st32((reg(c, s4) + 308u), c.f[1]);
                c.f[1] = ld32((reg(c, s4) + 308u));
                c.f[3] = ld32((reg(c, s4) + 252u));
                c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[2]);
                c.budget -= 19;
                st32((reg(c, s4) + 308u), c.f[0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x001D0F64u | kUnwind; return true; }
            }
            c.f[0] = ld32((reg(c, s4) + 308u));
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[20]));
            c.budget -= 4;
            if (!(c.fcr31 & kFpuCondition)) {
                c.budget -= 2;
                st32((reg(c, s4) + 308u), c.f[20]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x001D0F74u | kUnwind; return true; }
            }
            c.r[v0].sd[0] = sx(0x00510000u);
            c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
            c.f[1] = ld32((reg(c, s4) + 312u));
            c.f[0] = ld32((reg(c, v0) + 5904u));
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 7;
            st32((reg(c, s4) + 312u), c.f[0]); CALL(0x001CFD00u, 0x001D0F90u);
            c.f[1] = ld32((reg(c, s4) + 304u));
            c.r[v0].sd[0] = sx(0x42480000u);
            c.f[0] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
            c.budget -= 7;
            { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_001D1648; } }
L_001D0FAC:;
            c.f[1] = ld32((reg(c, s4) + 312u));
            c.f[0] = ld32((reg(c, s4) + 196u));
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 5;
            { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_001D1314; } }
            c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
            c.r[a1].d[0] = 0ull + 0ull;
            c.budget -= 4;
            st16((reg(c, s4) + 328u), static_cast<std::uint16_t>(0u)); CALL(0x001CFF90u, 0x001D0FD0u);
            st32((reg(c, s4) + 308u), 0u);
            li(c, v0, 0u + 12u);
            c.budget -= 4;
            { const bool t = 0ull == 0ull; st32((reg(c, s4) + 292u), reg(c, v0));  if (t) { goto L_001D1314; } }
L_001D0FE0:;
            c.budget -= 2;
            CALL(0x001CFD00u, 0x001D0FE8u);
            li(c, a0, ld32((reg(c, s4) + 244u)));
            c.r[v0].sd[0] = sx(0x00510000u);
            li(c, t9, ld32((reg(c, a0) + 12u)));
            li(c, t9, ld32((reg(c, t9) + 388u)));
            c.budget -= 6;
            c.f[12] = ld32((reg(c, v0) + 5904u)); VCALL(0x001D1000u);
            c.f[1] = ld32((reg(c, s4) + 304u));
            c.r[v0].sd[0] = sx(0x42640000u);
            c.f[0] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
            c.budget -= 7;
            { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_001D1314; } }
            c.budget -= 2;
            CALL(0x001363C0u, 0x001D1024u);
            li(c, a1, ld32((reg(c, v0) + 8u)));
            c.budget -= 3;
            if (c.r[a1].d[0] != 0ull) {
                li(c, a1, reg(c, a1) + 672u);
                c.budget -= 1;
            }
            li(c, v1, ld32((reg(c, s4) + 232u)));
            c.r[v0].sd[0] = sx(0x3CA30000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
            c.f[12] = reg(c, v0);
            c.budget -= 6;
            li(c, a0, ld32((reg(c, v1)))); CALL(0x00188CB0u, 0x001D104Cu);
            c.r[v0].sd[0] = sx(0x40800000u);
            st32((sp0 + 328u), reg(c, v0));
            c.budget -= 4;
            li(c, s0, ld32((reg(c, s4) + 284u))); CALL(0x001363C0u, 0x001D105Cu);
            c.budget -= 2;
            CALL(0x001363C0u, 0x001D1064u);
            c.budget -= 2;
            { const bool t = c.r[s0].sd[0] >= 0; li(c, v0, ld32((reg(c, v0) + juego::reproductor_flujos)));
                if (t) {
                    li(c, v0, ld32((reg(c, v0) + 4u)));
                    li(c, v1, reg(c, s0) << 2);
                    li(c, v1, reg(c, v1) + reg(c, s0));
                    li(c, a1, sp0 + 328u);
                    li(c, v1, reg(c, v1) << 3);
                    c.budget -= 7;
                    li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF3B0u, 0x001D16B0u);
                    c.budget -= 2;
                    li(c, v0, 0u - 1u);
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x001D1070u | kUnwind; return true; }
                } else {
                    li(c, v0, 0u - 1u);
                    c.budget -= 1;
                }
            }
            st32((reg(c, s4) + 284u), reg(c, v0));
            li(c, v0, ld32((reg(c, s4) + 292u)));
            li(c, v0, reg(c, v0) + 1u);
            c.budget -= 5;
            { const bool t = 0ull == 0ull; st32((reg(c, s4) + 292u), reg(c, v0));  if (t) { goto L_001D1314; } }
L_001D1084:;
            li(c, v1, ld32((reg(c, s4) + 232u)));
            c.r[v0].sd[0] = sx(0x00510000u);
            li(c, a0, ld32((reg(c, v1))));
            c.budget -= 5;
            c.f[12] = ld32((reg(c, v0) + 5904u)); CALL(0x00188AC0u, 0x001D1098u);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s4].d[0] + 0ull; CALL(0x001CFD00u, 0x001D10A0u);
            li(c, v0, ld32((reg(c, s4) + 244u)));
            c.r[v0].d[0] = ld8((reg(c, v0) + 1024u));
            c.budget -= 4;
            if (c.r[v0].d[0] != 0ull) {
                li(c, v0, ld32((reg(c, s4) + 232u)));
                c.budget -= 3;
                li(c, a0, ld32((reg(c, v0)))); CALL(0x00188A10u, 0x001D16C4u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D10B0u | kUnwind; return true; } goto L_001D10B0; } }
                li(c, v1, 0u + 1u);
                li(c, v0, 0u + 20u);
                st8((reg(c, s4) + 334u), static_cast<std::uint8_t>(reg(c, v1)));
                c.budget -= 5;
                { const bool t = 0ull == 0ull; st32((reg(c, s4) + 292u), reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D1104u | kUnwind; return true; } goto L_001D1104; } }
            }
L_001D10B0:;
            c.f[1] = ld32((reg(c, s4) + 304u));
            c.f[0] = 0u;
            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
            c.budget -= 6;
            if (!(!(c.fcr31 & kFpuCondition))) {
                c.budget -= 2;
                CALL(0x001363C0u, 0x001D10D0u);
                li(c, a1, ld32((reg(c, v0) + 8u)));
                c.budget -= 3;
                if (c.r[a1].d[0] != 0ull) {
                    li(c, a1, reg(c, a1) + 672u);
                    c.budget -= 1;
                }
                li(c, v1, ld32((reg(c, s4) + 232u)));
                c.r[v0].sd[0] = sx(0x3C230000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
                c.f[12] = reg(c, v0);
                c.budget -= 6;
                li(c, a0, ld32((reg(c, v1)))); CALL(0x00188F20u, 0x001D10F8u);
                li(c, v0, ld32((reg(c, s4) + 292u)));
                li(c, v0, reg(c, v0) + 1u);
                st32((reg(c, s4) + 292u), reg(c, v0));
                c.budget -= 3;
            }
L_001D1104:;
            li(c, v1, ld32((reg(c, s4) + 292u)));
            li(c, v0, 0u + 12u);
            c.budget -= 4;
            { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_001D1314; } }
            c.r[v0].sd[0] = sx(0x3FD50000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 21845ull;
            st32((sp0 + 324u), reg(c, v0));
            c.budget -= 5;
            li(c, s0, ld32((reg(c, s4) + 288u))); CALL(0x001363C0u, 0x001D1128u);
            c.budget -= 2;
            CALL(0x001363C0u, 0x001D1130u);
            c.budget -= 2;
            { const bool t = c.r[s0].sd[0] < 0; li(c, v0, ld32((reg(c, v0) + juego::reproductor_flujos)));
                if (!t) {
                    li(c, v0, ld32((reg(c, v0) + 4u)));
                    li(c, v1, reg(c, s0) << 2);
                    li(c, v1, reg(c, v1) + reg(c, s0));
                    li(c, a1, sp0 + 324u);
                    li(c, v1, reg(c, v1) << 3);
                    c.budget -= 7;
                    li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF3B0u, 0x001D1154u);
                }
            }
            li(c, v0, 0u - 1u);
            st32((reg(c, s4) + 288u), reg(c, v0));
            li(c, a0, ld32((reg(c, s4) + 216u)));
            li(c, t9, ld32((reg(c, a0) + 768u)));
            li(c, t9, ld32((reg(c, t9) + 376u)));
            c.budget -= 7;
            VCALL(0x001D1170u);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { goto L_001D1314; } }
L_001D1178:;
            li(c, v1, ld32((reg(c, s4) + 232u)));
            c.r[v0].sd[0] = sx(0x00510000u);
            li(c, a0, ld32((reg(c, v1))));
            c.budget -= 5;
            c.f[12] = ld32((reg(c, v0) + 5904u)); CALL(0x00188AC0u, 0x001D118Cu);
            c.r[v0].sd[0] = sx(0x00510000u);
            c.r[v1].sd[0] = sx(0x3DCC0000u);
            c.f[2] = ld32((reg(c, s4) + 308u));
            c.r[a0].d[0] = c.r[v1].d[0] | 52429ull;
            c.f[3] = ld32((reg(c, v0) + 5904u));
            c.r[v1].sd[0] = sx(0x3F800000u);
            c.f[1] = 0u;
            c.f[4] = reg(c, a0);
            c.f[0] = reg(c, v1);
            c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
            c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[3]);
            fpu_compare(c, fp::key(c.f[2]) < fp::key(c.f[0]));
            c.budget -= 15;
            { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s4) + 308u), c.f[2]);  if (t) { goto L_001D1314; } }
            c.r[v0].sd[0] = sx(0x3FD50000u);
            st32((reg(c, s4) + 308u), c.f[1]);
            c.r[v0].d[0] = c.r[v0].d[0] | 21845ull;
            st32((sp0 + 320u), reg(c, v0));
            c.budget -= 6;
            li(c, s0, ld32((reg(c, s4) + 284u))); CALL(0x001363C0u, 0x001D11E0u);
            c.budget -= 2;
            CALL(0x001363C0u, 0x001D11E8u);
            c.budget -= 2;
            { const bool t = c.r[s0].sd[0] >= 0; li(c, v0, ld32((reg(c, v0) + juego::reproductor_flujos)));
                if (t) {
                    li(c, v0, ld32((reg(c, v0) + 4u)));
                    li(c, v1, reg(c, s0) << 2);
                    li(c, v1, reg(c, v1) + reg(c, s0));
                    li(c, a1, sp0 + 320u);
                    li(c, v1, reg(c, v1) << 3);
                    c.budget -= 7;
                    li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF3B0u, 0x001D16FCu);
                    c.budget -= 2;
                    li(c, v0, 0u - 1u);
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x001D11F4u | kUnwind; return true; }
                } else {
                    li(c, v0, 0u - 1u);
                    c.budget -= 1;
                }
            }
            st32((reg(c, s4) + 284u), reg(c, v0));
            li(c, v0, ld32((reg(c, s4) + 292u)));
            li(c, v0, reg(c, v0) + 1u);
            c.budget -= 5;
            { const bool t = 0ull == 0ull; st32((reg(c, s4) + 292u), reg(c, v0));  if (t) { goto L_001D1314; } }
L_001D1300:;
            c.r[a1].d[0] = ld16((reg(c, s4) + 330u));
            c.r[v0].d[0] = 0ull | 65535ull;
            c.budget -= 4;
            if (c.r[a1].d[0] != c.r[v0].d[0]) {
                li(c, a0, ld32((reg(c, s4) + 208u)));
                c.budget -= 3;
                li(c, a2, 0u + 250u); CALL(0x001CC730u, 0x001D1710u);
                c.r[v0].d[0] = 0ull | 65535ull;
                c.budget -= 3;
                st16((reg(c, s4) + 330u), static_cast<std::uint16_t>(reg(c, v0)));
                if (c.budget < 0 && preempt(c)) { c.pc = 0x001D1310u | kUnwind; return true; }
            }
            c.r[s5].d[0] = 0ull + 0ull;
            c.budget -= 1;
L_001D1314:;
            c.f[1] = ld32((reg(c, gp) - 31752u));
            c.budget -= 1;
L_001D1318:;
            c.r[v0].sd[0] = sx(0x40490000u);
            c.f[2] = ld32((reg(c, gp) - 31748u));
            c.r[v1].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[4] = reg(c, v1);
            c.r[v0].sd[0] = sx(0x43340000u);
            c.f[3] = reg(c, v0);
            li(c, a0, sp0 + 160u);
            c.f[5] = ld32((reg(c, s4) + 316u));
            c.f[0] = 0u;
            c.f[1] = fp::ee::mul(c.fcr31, c.f[4], c.f[1]);
            c.f[2] = fp::ee::mul(c.fcr31, c.f[4], c.f[2]);
            c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[3]);
            c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[3]);
            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[2]);
            c.budget -= 18;
            st32((sp0 + 332u), c.f[0]); CALL(0x00137DB0u, 0x001D1360u);
            li(c, a0, sp0 + 160u);
            c.budget -= 3;
            li(c, a1, sp0 + 332u); CALL(0x00137D00u, 0x001D136Cu);
            c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a0, sp0 + 224u); CALL(0x00137CA0u, 0x001D1378u);
            li(c, v0, ld32((reg(c, s4) + 160u)));
            li(c, s0, ld32((reg(c, v0) + 32u)));
            c.budget -= 4;
            li(c, a0, ld32((reg(c, s0) + 4u))); CALL(0x003189D0u, 0x001D1388u);
            li(c, a0, ld32((reg(c, s0) + 4u)));
            li(c, a2, sp0 + 224u);
            c.budget -= 4;
            c.r[a1].d[0] = c.r[a0].d[0] + 0ull; CALL(0x001063A0u, 0x001D1398u);
            c.f[1] = ld32((reg(c, s4) + 316u));
            c.f[0] = 0u;
            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
            c.budget -= 6;
            if (!(c.fcr31 & kFpuCondition)) {
                c.r[v0].sd[0] = sx(0x41200000u);
                c.f[0] = reg(c, v0);
                c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                c.budget -= 8;
                st32((reg(c, s4) + 316u), c.f[0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x001D13B0u | kUnwind; return true; }
            }
            c.budget -= 2;
            c.r[v0].d[0] = c.r[s5].d[0] + 0ull;
            c.r[ra].d[0] = ld64((sp0 + 144u));
            c.f[20] = ld32((sp0));
            ld128((sp0 + 128u) & ~15u, c.r[s7]);
            ld128((sp0 + 112u) & ~15u, c.r[s6]);
            ld128((sp0 + 96u) & ~15u, c.r[s5]);
            ld128((sp0 + 80u) & ~15u, c.r[s4]);
            ld128((sp0 + 64u) & ~15u, c.r[s3]);
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 12;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
L_001D13C0:;
            c.budget -= 2;
            li(c, s0, ld32((reg(c, s4) + 284u))); CALL(0x001363C0u, 0x001D13C8u);
            c.budget -= 2;
            CALL(0x001363C0u, 0x001D13D0u);
            c.budget -= 2;
            { const bool t = c.r[s0].sd[0] < 0; li(c, s1, ld32((reg(c, v0) + juego::reproductor_flujos)));
                if (!t) {
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                    c.f[12] = reg(c, v0);
                    c.budget -= 5;
                    c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x001CE930u, 0x001D13ECu);
                    li(c, v0, ld32((reg(c, s1) + 4u)));
                    li(c, v1, reg(c, s0) << 2);
                    li(c, v1, reg(c, v1) + reg(c, s0));
                    c.r[a1].d[0] = 0ull + 0ull;
                    li(c, v1, reg(c, v1) << 3);
                    c.f[12] = 0u;
                    c.budget -= 8;
                    li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF5B0u, 0x001D140Cu);
                }
            }
            c.budget -= 2;
            CALL(0x001363C0u, 0x001D1414u);
            li(c, a1, ld32((reg(c, v0) + 8u)));
            c.budget -= 3;
            if (c.r[a1].d[0] != 0ull) {
                li(c, a1, reg(c, a1) + 672u);
                c.budget -= 1;
            }
            li(c, v1, ld32((reg(c, s4) + 232u)));
            c.r[v0].sd[0] = sx(0x3DCC0000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
            c.f[12] = reg(c, v0);
            c.budget -= 6;
            li(c, a0, ld32((reg(c, v1)))); CALL(0x00188E40u, 0x001D143Cu);
            c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, reg(c, gp) - 31764u); CALL(0x001D01C0u, 0x001D1448u);
            li(c, v0, ld32((reg(c, s4) + 212u)));
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                li(c, v0, ld32((reg(c, s4) + 352u)));
                c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 4;
                { const bool t = c.r[at].d[0] == 0ull; c.r[s1].d[0] = 0ull + 0ull;
                    if (!t) {
                        c.r[s0].d[0] = 0ull + 0ull;
                        c.budget -= 1;
                        { bool again;
                        do {
                            li(c, v0, ld32((reg(c, s4) + 212u)));
                            li(c, a0, reg(c, v0) + reg(c, s0));
                            li(c, t9, ld32((reg(c, a0) + 8u)));
                            li(c, t9, ld32((reg(c, t9) + 40u)));
                            c.budget -= 6;
                            VCALL(0x001D1480u);
                            li(c, v0, ld32((reg(c, s4) + 352u)));
                            li(c, s1, reg(c, s1) + 1u);
                            c.r[v0].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                            c.budget -= 5;
                            again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 384u);
                            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D1468u | kUnwind; return true; } }
                        } while (again); }
                        c.budget -= 1;
                    }
                }
            }
            li(c, v0, ld32((reg(c, s4) + 292u)));
            li(c, v0, reg(c, v0) + 1u);
            c.budget -= 4;
            { const bool t = 0ull == 0ull; st32((reg(c, s4) + 292u), reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D0AB0u | kUnwind; return true; } goto L_001D0AB0; } }
L_001D1510:;
            c.r[v1].d[0] = c.r[s2].d[0] & 65535ull;
            c.r[v0].d[0] = c.r[v1].sd[0] < 2ll ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D0D30u | kUnwind; return true; } goto L_001D0D30; } }
            c.budget -= 2;
            { const bool t = 0ull == 0ull; c.r[a0].d[0] = c.r[s1].d[0] & 65535ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D0D14u | kUnwind; return true; } goto L_001D0D14; } }
L_001D1528:;
            c.budget -= 2;
            CALL(0x00135C90u, 0x001D1530u);
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 3;
            c.r[a1].d[0] = 0ull + 0ull; CALL(0x0013B180u, 0x001D153Cu);
            c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v0].sd[0] = sx(0x3F000000u);
            c.r[v1].d[0] = c.r[v1].d[0] & 61680ull;
            c.f[20] = reg(c, v0);
            c.budget -= 6;
            c.r[s0].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull; CALL(0x00135C90u, 0x001D1554u);
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 3;
            c.r[a1].d[0] = 0ull + 0ull; CALL(0x0013B240u, 0x001D1560u);
            c.f[2] = ld32((reg(c, s4) + 308u));
            c.r[v1].sd[0] = sx(0x3F000000u);
            c.f[3] = reg(c, v1);
            c.r[a0].sd[0] = sx(0x43200000u);
            c.f[1] = reg(c, a0);
            c.r[v1].sd[0] = sx(0x4F000000u);
            c.f[0] = reg(c, v1);
            c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[3]);
            c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[2]);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
            c.budget -= 13;
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[0] = fp::cvt_w_s(c.f[1]);
                li(c, a1, c.f[0]);
                c.budget -= 4;
                c.r[a1].d[0] = c.r[a1].d[0] & 255ull;
            } else {
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                c.r[v1].sd[0] = sx(0x80000000u);
                c.f[0] = fp::cvt_w_s(c.f[0]);
                li(c, a1, c.f[0]);
                c.r[a1].d[0] = c.r[a1].d[0] | c.r[v1].d[0];
                c.r[a1].d[0] = c.r[a1].d[0] & 255ull;
                c.budget -= 7;
            }
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
            c.r[v0].sd[0] = sx(0x42700000u);
            c.f[12] = reg(c, v0);
            c.budget -= 5;
            CALL(0x0013B880u, 0x001D15D4u);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D0EF8u | kUnwind; return true; } goto L_001D0EF8; } }
L_001D1648:;
            c.r[at].d[0] = c.r[s1].sd[0] < 3ll ? 1ull : 0ull;
            c.budget -= 3;
            { const bool t = c.r[at].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D0FACu | kUnwind; return true; } goto L_001D0FAC; } }
            c.r[v0].sd[0] = sx(0x3DCC0000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
            st32((reg(c, s4) + 308u), reg(c, v0));
            li(c, a0, ld32((reg(c, s4) + 244u)));
            c.budget -= 6;
            li(c, a1, 0u + 32u); CALL(0x002A7080u, 0x001D166Cu);
            li(c, a0, ld32((reg(c, s4) + 208u)));
            c.budget -= 3;
            if (c.r[a0].d[0] != 0ull) {
                c.r[a1].d[0] = ld16((reg(c, gp) - 31756u));
                li(c, a2, 0u + 127u);
                c.budget -= 4;
                li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x001D1688u);
            }
            li(c, v0, 0u + 11u);
            c.budget -= 3;
            { const bool t = 0ull == 0ull; st32((reg(c, s4) + 292u), reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D1314u | kUnwind; return true; } goto L_001D1314; } }
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 144u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 128u) & ~15u, c.r[s7]);
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 12;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
}

// ---- bloque 68 ---------------------------------------------------------------------------------------------------------

// FUN_001D1880(a0, a1, a2): para i = 0 .. n-1 con n = u16(a0+130) (leido sin signo; el bucle solo corre si n > 0): FUN_001B6E20(*(a0+200), *(*(a0+104) + 28*i + 16)). Luego
// FUN_001B7A40(*(a0+200), *(a0+276)), FUN_001B7E60(*(a0+200), gp-31768, 0); escribe en a2+800 el vector (0, 0, 0, 1.0) y en a2+816 (1.0, 0, 0, 1.0) (16 bytes cada uno), *(a2+832) = 0,
// FUN_001597F0(a2+784); *(a0+80) = *(a0+280) + 784; FUN_001AFFD0(a0, a1, a2); *(a0+316) = 0; p = FUN_00100590(1168). Si p != 0: inicializa los punteros p+0 = p+16, p+4 = p+448, p+8 = p+736,
// p+704 = p+420 y llama FUN_001B6380(p+16), FUN_0013EF40(p+420), FUN_00151450(p+448, 0), FUN_00319160(p+736, 1); escribe en p+12 = 0x4C0000-11712 (u32) y, con q0 = *p, q1 = *(p+4),
// q2 = *(p+8): *(q0+388) = 0x4C0000-11664, *(q1+276) = 0x4C0000-11612, *(*(q1+256)+16) = 0x4C0000-11648, *(q2+144) = 0x4C0000-11540, *(q0+400) = (p+16) - q0,
// *(*(q1+256)+20) = (p+420) - *(q1+256), *(q1+280) = (p+448) - q1, *(q2+416) = (p+736) - q2. Despues, tambien si p == 0: *(a0+232) = p y FUN_001889D0(*(a0+232)).
// Sin valor de retorno propio. Evidencia: traduccion. Confianza: baja.
bool object_init_children_and_allocate_block(Cpu &c, std::uint32_t depth) {
    enter(c, 128, 80);
    save(c, s4, 64);
    save(c, s3, 48);
    move(c, s4, a1);
    save(c, s2, 32);
    move(c, s3, a2);
    save(c, s1, 16);
    li(c, s2, 0u);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    c.r[v0].d[0] = ld16(reg(c, a0) + 130u);
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 14;
    move(c, s0, a0);
    if (c.r[at].d[0] != 0ull) {
        li(c, s1, 0u);
        c.budget -= 1;
        for (;;) {
            li(c, v0, ld32(reg(c, s0) + 104u));
            li(c, v0, reg(c, v0) + reg(c, s1));
            li(c, a1, ld32(reg(c, v0) + 16u));
            c.budget -= 5;
            li(c, a0, ld32(reg(c, s0) + 200u));
            CALL(0x001B6E20u, 0x001D18D0u);
            c.r[v0].d[0] = ld16(reg(c, s0) + 130u);
            li(c, s2, reg(c, s2) + 1u);
            c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 5;
            li(c, s1, reg(c, s1) + 28u);
            if (c.r[v0].d[0] != 0ull) {
                if (c.budget < 0 && preempt(c)) {
                    c.pc = 0x001D18BCu | kUnwind;
                    return true;
                }
                continue;
            }
            break;
        }
        c.budget -= 1;
    }
    // 0x1D18E8
    li(c, a1, ld32(reg(c, s0) + 276u));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s0) + 200u));
    CALL(0x001B7A40u, 0x001D18F4u);
    li(c, a0, ld32(reg(c, s0) + 200u));
    li(c, a1, reg(c, gp) - 31768u);
    c.budget -= 4;
    li(c, a2, 0u);
    CALL(0x001B7E60u, 0x001D1904u);
    li(c, v0, 0x3F800000u);
    st32(t + 112u, 0u);
    st32(t + 116u, 0u);
    li(c, a0, reg(c, s3) + 784u);
    st32(t + 120u, 0u);
    st32(t + 124u, reg(c, v0));
    ld128((t + 112u) & ~15u, c.r[v1]);
    st32(t + 96u, reg(c, v0));
    st32(t + 108u, reg(c, v0));
    st32(t + 100u, 0u);
    st32(t + 104u, 0u);
    ld128((t + 96u) & ~15u, c.r[v0]);
    st128((reg(c, s3) + 800u) & ~15u, c.r[v1]);
    st128((reg(c, s3) + 816u) & ~15u, c.r[v0]);
    c.budget -= 16;
    st32(reg(c, s3) + 832u, 0u);
    CALL(0x001597F0u, 0x001D1944u);
    li(c, v0, ld32(reg(c, s0) + 280u));
    move(c, a1, s4);
    move(c, a2, s3);
    move(c, a0, s0);
    li(c, v0, reg(c, v0) + 784u);
    c.budget -= 7;
    st32(reg(c, s0) + 80u, reg(c, v0));
    CALL(0x001AFFD0u, 0x001D1960u);
    li(c, a0, 1168u);
    c.budget -= 3;
    st32(reg(c, s0) + 316u, 0u);
    CALL(0x00100590u, 0x001D196Cu);
    c.budget -= 2;
    move(c, s2, v0);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, reg(c, s2) + 16u);
        li(c, v0, reg(c, s2) + 420u);
        st32(reg(c, s2), reg(c, a0));
        li(c, v1, reg(c, s2) + 448u);
        st32(reg(c, s2) + 704u, reg(c, v0));
        li(c, s1, 1u);
        li(c, v0, reg(c, s2) + 736u);
        st32(reg(c, s2) + 4u, reg(c, v1));
        c.budget -= 10;
        st32(reg(c, s2) + 8u, reg(c, v0));
        CALL(0x001B6380u, 0x001D19B0u);
        c.budget -= 2;
        li(c, a0, reg(c, s2) + 420u);
        CALL(0x0013EF40u, 0x001D19B8u);
        li(c, a0, reg(c, s2) + 448u);
        c.budget -= 3;
        li(c, a1, 0u);
        CALL(0x00151450u, 0x001D19C4u);
        li(c, a0, reg(c, s2) + 736u);
        c.budget -= 3;
        move(c, a1, s1);
        CALL(0x00319160u, 0x001D19D0u);
        li(c, v0, 0x004C0000u);
        li(c, t2, 0x004C0000u);
        li(c, v0, reg(c, v0) - 11712u);
        li(c, t1, 0x004C0000u);
        st32(reg(c, s2) + 12u, reg(c, v0));
        li(c, t0, 0x004C0000u);
        li(c, a2, ld32(reg(c, s2)));
        li(c, t2, reg(c, t2) - 11664u);
        li(c, a3, 0x004C0000u);
        li(c, t1, reg(c, t1) - 11612u);
        li(c, t0, reg(c, t0) - 11648u);
        li(c, a3, reg(c, a3) - 11540u);
        li(c, a1, reg(c, s2) + 16u);
        li(c, a0, reg(c, s2) + 420u);
        li(c, v1, reg(c, s2) + 448u);
        li(c, v0, reg(c, s2) + 736u);
        st32(reg(c, a2) + 388u, reg(c, t2));
        li(c, a2, ld32(reg(c, s2) + 4u));
        st32(reg(c, a2) + 276u, reg(c, t1));
        li(c, a2, ld32(reg(c, s2) + 4u));
        li(c, a2, ld32(reg(c, a2) + 256u));
        st32(reg(c, a2) + 16u, reg(c, t0));
        li(c, a2, ld32(reg(c, s2) + 8u));
        st32(reg(c, a2) + 144u, reg(c, a3));
        li(c, a2, ld32(reg(c, s2)));
        li(c, a1, reg(c, a1) - reg(c, a2));
        st32(reg(c, a2) + 400u, reg(c, a1));
        li(c, a1, ld32(reg(c, s2) + 4u));
        li(c, a1, ld32(reg(c, a1) + 256u));
        li(c, a0, reg(c, a0) - reg(c, a1));
        st32(reg(c, a1) + 20u, reg(c, a0));
        li(c, a0, ld32(reg(c, s2) + 4u));
        li(c, v1, reg(c, v1) - reg(c, a0));
        st32(reg(c, a0) + 280u, reg(c, v1));
        li(c, v1, ld32(reg(c, s2) + 8u));
        li(c, v0, reg(c, v0) - reg(c, v1));
        c.budget -= 38;
        st32(reg(c, v1) + 416u, reg(c, v0));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x001D1974u | kUnwind;
            return true;
        }
    }
    // 0x1D1974
    st32(reg(c, s0) + 232u, reg(c, s2));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s0) + 232u));
    CALL(0x001889D0u, 0x001D1980u);
    c.budget -= 2;
    restore_ra(c, 80);
    restore(c, s4, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 7;
    return leave(c, 128);
}

// FUN_001D2980: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 1363C0, 13EF40, 151450, 158BA0, 1597F0, 15A210, 15A280, 15A900, 15F010, 1889D0, 188A10, 188AC0, 188CB0, 188E40, 1B6380, 1CC8C0, 1CF0F0, 1CFF90, 1D01C0, 1D5D50, 1D5EB0, 1D62F0, 1D64B0, 1D6720, 1D6FB0, 319160, 327F40; 14 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_001D2980(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 128u); sp0 = reg(c, sp);
    li(c, v0, 0u + 25u);
    st64((sp0 + 80u), c.r[ra].d[0]);
    li(c, a1, 0u + 1u);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0), c.f[20]);
    li(c, v1, ld32((reg(c, a0) + 296u)));
    c.budget -= 13;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        if (t) {
            c.r[s0].d[0] = 0ull + 0ull;
            c.budget -= 1;
            c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 1;
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 80u));
            c.f[20] = ld32((sp0));
            ld128((sp0 + 64u) & ~15u, c.r[s3]);
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 7;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
        }
    }
    li(c, v0, 0u + 24u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_001D315C; } }
    li(c, v0, 0u + 23u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_001D3020; } }
    li(c, v0, 0u + 22u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_001D2F38; } }
    li(c, v0, 0u + 21u);
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, a0, ld32((reg(c, s1) + 240u)));
        c.f[0] = 0u;
        c.f[1] = ld32((reg(c, a0) + 84u));
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 6;
        { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_001D33FC; } }
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 6;
        { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_001D33FC; } }
        c.f[1] = ld32((reg(c, a0) + 84u));
        c.r[v0].sd[0] = sx(0x3DCC0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
        c.f[0] = reg(c, v0);
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        c.budget -= 8;
        st32((reg(c, a0) + 84u), c.f[0]); CALL(0x001D64B0u, 0x001D2F30u);
        c.budget -= 2;
        c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 1;
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 80u));
        c.f[20] = ld32((sp0));
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 7;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
    }
    li(c, v0, 0u + 20u);
    c.budget -= 3;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 0u + 3u);
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            li(c, v0, 0u + 2u);
            c.budget -= 3;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                c.budget -= 2;
                if (c.r[v1].d[0] != c.r[a1].d[0]) {
                    c.budget -= 2;
                    if (c.r[v1].d[0] != 0ull) {
                        c.budget -= 2;
                        c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
                        c.budget -= 2;
                        c.r[ra].d[0] = ld64((sp0 + 80u));
                        c.f[20] = ld32((sp0));
                        ld128((sp0 + 64u) & ~15u, c.r[s3]);
                        ld128((sp0 + 48u) & ~15u, c.r[s2]);
                        ld128((sp0 + 32u) & ~15u, c.r[s1]);
                        ld128((sp0 + 16u) & ~15u, c.r[s0]);
                        c.budget -= 7;
                        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
                    }
                    st8((reg(c, s1) + 334u), static_cast<std::uint8_t>(reg(c, a1)));
                    li(c, v0, 0u - 1u);
                    li(c, s2, ld32((reg(c, s1) + 284u)));
                    c.budget -= 5;
                    if (c.r[s2].d[0] != c.r[v0].d[0]) {
                        c.budget -= 2;
                        CALL(0x001363C0u, 0x001D31E0u);
                        c.budget -= 2;
                        CALL(0x001363C0u, 0x001D31E8u);
                        c.budget -= 2;
                        { const bool t = c.r[s2].sd[0] < 0; li(c, v0, ld32((reg(c, v0) + juego::reproductor_flujos)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D2A34u | kUnwind; return true; } goto L_001D2A34; } }
                        li(c, v0, ld32((reg(c, v0) + 4u)));
                        li(c, v1, reg(c, s2) << 2);
                        li(c, v1, reg(c, v1) + reg(c, s2));
                        li(c, a1, 0u + 1u);
                        li(c, v1, reg(c, v1) << 3);
                        c.budget -= 7;
                        li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF0F0u, 0x001D320Cu);
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld16((reg(c, s1) + 138u));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D2A38u | kUnwind; return true; } goto L_001D2A38; } }
                    }
L_001D2A34:;
                    c.r[v0].d[0] = ld16((reg(c, s1) + 138u));
                    c.budget -= 1;
L_001D2A38:;
                    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 3;
                    { const bool t = c.r[at].d[0] == 0ull; c.r[s3].d[0] = 0ull + 0ull;
                        if (!t) {
                            c.r[s2].d[0] = 0ull + 0ull;
                            c.budget -= 1;
                            { bool again;
                            do {
                                li(c, v0, ld32((reg(c, s1) + 164u)));
                                li(c, v0, reg(c, v0) + reg(c, s2));
                                li(c, v0, ld32((reg(c, v0) + 32u)));
                                c.budget -= 5;
                                if (c.r[v0].d[0] != 0ull) {
                                    li(c, v0, ld32((reg(c, v0))));
                                    li(c, a0, ld32((reg(c, v0) + 256u)));
                                    li(c, t9, ld32((reg(c, a0) + 16u)));
                                    li(c, t9, ld32((reg(c, t9) + 28u)));
                                    c.budget -= 6;
                                    li(c, a1, 0u + 1u); VCALL(0x001D2A74u);
                                    c.budget -= 1;
                                }
                                c.r[v0].d[0] = ld16((reg(c, s1) + 138u));
                                li(c, s3, reg(c, s3) + 1u);
                                c.r[v0].d[0] = c.r[s3].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                                c.budget -= 5;
                                again = c.r[v0].d[0] != 0ull; li(c, s2, reg(c, s2) + 40u);
                                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D2A48u | kUnwind; return true; } }
                            } while (again); }
                            c.budget -= 1;
                        }
                    }
                    c.budget -= 2;
                    li(c, a0, 0u + 832u); CALL(0x00100590u, 0x001D2A98u);
                    c.budget -= 2;
                    { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
                        if (t) {
                            li(c, a0, reg(c, s3) + 84u);
                            li(c, v1, reg(c, s3) + 112u);
                            st32((reg(c, s3) + 368u), reg(c, a0));
                            li(c, v0, reg(c, s3) + 400u);
                            st32((reg(c, s3)), reg(c, v1));
                            li(c, s2, 0u + 1u);
                            c.budget -= 8;
                            st32((reg(c, s3) + 4u), reg(c, v0)); CALL(0x0013EF40u, 0x001D3234u);
                            li(c, a0, reg(c, s3) + 112u);
                            c.budget -= 3;
                            c.r[a1].d[0] = 0ull + 0ull; CALL(0x00151450u, 0x001D3240u);
                            li(c, a0, reg(c, s3) + 400u);
                            c.budget -= 3;
                            c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00319160u, 0x001D324Cu);
                            c.r[v0].sd[0] = sx(0x004C0000u);
                            c.r[t1].sd[0] = sx(0x004C0000u);
                            li(c, v0, reg(c, v0) - 22352u);
                            c.r[t0].sd[0] = sx(0x004C0000u);
                            st32((reg(c, s3) + 80u), reg(c, v0));
                            c.r[a3].sd[0] = sx(0x004C0000u);
                            li(c, a2, ld32((reg(c, s3))));
                            li(c, t1, reg(c, t1) - 22280u);
                            li(c, t0, reg(c, t0) - 22316u);
                            li(c, a3, reg(c, a3) - 22208u);
                            li(c, a1, reg(c, s3) + 84u);
                            li(c, v1, reg(c, s3) + 112u);
                            li(c, v0, reg(c, s3) + 400u);
                            li(c, a0, reg(c, s3) + 16u);
                            st32((reg(c, a2) + 276u), reg(c, t1));
                            li(c, a2, ld32((reg(c, s3))));
                            li(c, a2, ld32((reg(c, a2) + 256u)));
                            st32((reg(c, a2) + 16u), reg(c, t0));
                            li(c, a2, ld32((reg(c, s3) + 4u)));
                            st32((reg(c, a2) + 144u), reg(c, a3));
                            li(c, a2, ld32((reg(c, s3))));
                            li(c, a2, ld32((reg(c, a2) + 256u)));
                            li(c, a1, reg(c, a1) - reg(c, a2));
                            st32((reg(c, a2) + 20u), reg(c, a1));
                            li(c, a1, ld32((reg(c, s3))));
                            li(c, v1, reg(c, v1) - reg(c, a1));
                            st32((reg(c, a1) + 280u), reg(c, v1));
                            li(c, v1, ld32((reg(c, s3) + 4u)));
                            li(c, v0, reg(c, v0) - reg(c, v1));
                            st32((reg(c, v1) + 416u), reg(c, v0));
                            c.budget -= 32;
                            st32((reg(c, s3) + 8u), 0u); CALL(0x00327F40u, 0x001D32CCu);
                            st16((reg(c, s3) + 72u), static_cast<std::uint16_t>(0u));
                            st16((reg(c, s3) + 74u), static_cast<std::uint16_t>(0u));
                            st8((reg(c, s3) + 76u), static_cast<std::uint8_t>(0u));
                            c.budget -= 5;
                            st8((reg(c, s3) + 77u), static_cast<std::uint8_t>(0u));
                            if (c.budget < 0 && preempt(c)) { c.pc = 0x001D2AA0u | kUnwind; return true; }
                        }
                    }
                    st32((reg(c, s1) + 228u), reg(c, s3));
                    c.budget -= 3;
                    li(c, a0, ld32((reg(c, s1) + 228u))); CALL(0x0015A900u, 0x001D2AACu);
                    li(c, a0, ld32((reg(c, s1) + 228u)));
                    c.budget -= 3;
                    li(c, a1, reg(c, gp) - 31972u); CALL(0x0015A280u, 0x001D2AB8u);
                    c.budget -= 2;
                    CALL(0x001363C0u, 0x001D2AC0u);
                    li(c, a0, ld32((reg(c, s1) + 228u)));
                    li(c, t9, ld32((reg(c, a0) + 80u)));
                    li(c, t9, ld32((reg(c, t9) + 16u)));
                    c.budget -= 5;
                    li(c, a1, ld32((reg(c, v0) + 12u))); VCALL(0x001D2AD4u);
                    li(c, a0, ld32((reg(c, s1) + 228u)));
                    li(c, a1, reg(c, gp) - 31836u);
                    li(c, a2, reg(c, gp) - 31832u);
                    c.budget -= 5;
                    li(c, a3, 0u + 1u); CALL(0x0015A210u, 0x001D2AE8u);
                    c.budget -= 2;
                    li(c, a0, 0u + 1168u); CALL(0x00100590u, 0x001D2AF0u);
                    c.budget -= 2;
                    { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
                        if (t) {
                            li(c, a0, reg(c, s3) + 16u);
                            li(c, v0, reg(c, s3) + 420u);
                            st32((reg(c, s3)), reg(c, a0));
                            li(c, v1, reg(c, s3) + 448u);
                            st32((reg(c, s3) + 704u), reg(c, v0));
                            li(c, s2, 0u + 1u);
                            li(c, v0, reg(c, s3) + 736u);
                            st32((reg(c, s3) + 4u), reg(c, v1));
                            c.budget -= 10;
                            st32((reg(c, s3) + 8u), reg(c, v0)); CALL(0x001B6380u, 0x001D3308u);
                            c.budget -= 2;
                            li(c, a0, reg(c, s3) + 420u); CALL(0x0013EF40u, 0x001D3310u);
                            li(c, a0, reg(c, s3) + 448u);
                            c.budget -= 3;
                            c.r[a1].d[0] = 0ull + 0ull; CALL(0x00151450u, 0x001D331Cu);
                            li(c, a0, reg(c, s3) + 736u);
                            c.budget -= 3;
                            c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00319160u, 0x001D3328u);
                            c.r[v0].sd[0] = sx(0x004C0000u);
                            c.r[t2].sd[0] = sx(0x004C0000u);
                            li(c, v0, reg(c, v0) - 11712u);
                            c.r[t1].sd[0] = sx(0x004C0000u);
                            st32((reg(c, s3) + 12u), reg(c, v0));
                            c.r[t0].sd[0] = sx(0x004C0000u);
                            li(c, a2, ld32((reg(c, s3))));
                            li(c, t2, reg(c, t2) - 11664u);
                            c.r[a3].sd[0] = sx(0x004C0000u);
                            li(c, t1, reg(c, t1) - 11612u);
                            li(c, t0, reg(c, t0) - 11648u);
                            li(c, a3, reg(c, a3) - 11540u);
                            li(c, a1, reg(c, s3) + 16u);
                            li(c, a0, reg(c, s3) + 420u);
                            li(c, v1, reg(c, s3) + 448u);
                            li(c, v0, reg(c, s3) + 736u);
                            st32((reg(c, a2) + 388u), reg(c, t2));
                            li(c, a2, ld32((reg(c, s3) + 4u)));
                            st32((reg(c, a2) + 276u), reg(c, t1));
                            li(c, a2, ld32((reg(c, s3) + 4u)));
                            li(c, a2, ld32((reg(c, a2) + 256u)));
                            st32((reg(c, a2) + 16u), reg(c, t0));
                            li(c, a2, ld32((reg(c, s3) + 8u)));
                            st32((reg(c, a2) + 144u), reg(c, a3));
                            li(c, a2, ld32((reg(c, s3))));
                            li(c, a1, reg(c, a1) - reg(c, a2));
                            st32((reg(c, a2) + 400u), reg(c, a1));
                            li(c, a1, ld32((reg(c, s3) + 4u)));
                            li(c, a1, ld32((reg(c, a1) + 256u)));
                            li(c, a0, reg(c, a0) - reg(c, a1));
                            st32((reg(c, a1) + 20u), reg(c, a0));
                            li(c, a0, ld32((reg(c, s3) + 4u)));
                            li(c, v1, reg(c, v1) - reg(c, a0));
                            st32((reg(c, a0) + 280u), reg(c, v1));
                            li(c, v1, ld32((reg(c, s3) + 8u)));
                            li(c, v0, reg(c, v0) - reg(c, v1));
                            c.budget -= 38;
                            st32((reg(c, v1) + 416u), reg(c, v0));
                            if (c.budget < 0 && preempt(c)) { c.pc = 0x001D2AF8u | kUnwind; return true; }
                        }
                    }
                    st32((reg(c, s1) + 232u), reg(c, s3));
                    c.budget -= 3;
                    li(c, a0, ld32((reg(c, s1) + 232u))); CALL(0x001889D0u, 0x001D2B04u);
                    li(c, v1, ld32((reg(c, s1) + 224u)));
                    li(c, v0, ld32((reg(c, s1) + 240u)));
                    li(c, v1, ld32((reg(c, v1))));
                    li(c, v0, ld32((reg(c, v0) + 52u)));
                    li(c, a0, ld32((reg(c, v1) + 20u)));
                    li(c, v1, ld32((reg(c, v1) + 24u)));
                    li(c, a0, ld32((reg(c, a0) + 12u)));
                    c.budget -= 9;
                    { const bool t = c.r[v0].d[0] == 0ull; li(c, a1, reg(c, v1) + reg(c, a0));
                        if (!t) {
                            c.budget -= 2;
                            li(c, a0, reg(c, v0) + 784u); CALL(0x00158BA0u, 0x001D2B30u);
                        }
                    }
                    li(c, a2, ld32((reg(c, s1) + 248u)));
                    c.budget -= 3;
                    if (c.r[a2].d[0] != 0ull) {
                        li(c, a2, reg(c, a2) + 192u);
                        c.budget -= 1;
                    }
                    li(c, a1, ld32((reg(c, s1) + 244u)));
                    c.budget -= 3;
                    if (c.r[a1].d[0] != 0ull) {
                        li(c, a1, reg(c, a1) + 192u);
                        c.budget -= 1;
                    }
                    c.budget -= 2;
                    li(c, a0, ld32((reg(c, s1) + 240u))); CALL(0x001D5D50u, 0x001D2B58u);
                    li(c, a0, ld32((reg(c, s1) + 240u)));
                    c.r[a3].sd[0] = sx(0x43960000u);
                    c.r[a2].sd[0] = sx(0x3F800000u);
                    c.r[a1].sd[0] = sx(0x43800000u);
                    c.r[v1].sd[0] = sx(0x3F000000u);
                    li(c, v0, 0u + 1u);
                    st32((reg(c, a0) + 80u), reg(c, a3));
                    st32((reg(c, a0) + 92u), reg(c, a2));
                    st32((reg(c, a0) + 96u), 0u);
                    st32((reg(c, a0) + 100u), reg(c, a1));
                    st32((reg(c, a0) + 84u), reg(c, v1));
                    st32((reg(c, a0) + 88u), reg(c, v1));
                    st16((reg(c, a0) + 108u), static_cast<std::uint16_t>(reg(c, v0)));
                    st16((reg(c, a0) + 110u), static_cast<std::uint16_t>(0u));
                    st16((reg(c, a0) + 112u), static_cast<std::uint16_t>(reg(c, v0)));
                    li(c, t9, ld32((reg(c, a0) + 116u)));
                    li(c, t9, ld32((reg(c, t9) + 12u)));
                    c.budget -= 19;
                    VCALL(0x001D2BA4u);
                    li(c, a0, ld32((reg(c, s1) + 208u)));
                    c.budget -= 3;
                    if (c.r[a0].d[0] != 0ull) {
                        c.r[a1].d[0] = ld16((reg(c, gp) - 31828u));
                        li(c, a2, 0u + 127u);
                        c.budget -= 4;
                        li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x001D2BC0u);
                        c.budget -= 2;
                        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
                    } else {
                        c.r[v0].d[0] = 0ull | 65535ull;
                        c.budget -= 1;
                    }
                    st16((reg(c, s1) + 332u), static_cast<std::uint16_t>(reg(c, v0)));
                    li(c, v0, ld32((reg(c, s1) + 296u)));
                    li(c, v0, reg(c, v0) + 1u);
                    c.budget -= 5;
                    st32((reg(c, s1) + 296u), reg(c, v0));
                    c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
                    c.budget -= 1;
                    c.budget -= 2;
                    c.r[ra].d[0] = ld64((sp0 + 80u));
                    c.f[20] = ld32((sp0));
                    ld128((sp0 + 64u) & ~15u, c.r[s3]);
                    ld128((sp0 + 48u) & ~15u, c.r[s2]);
                    ld128((sp0 + 32u) & ~15u, c.r[s1]);
                    ld128((sp0 + 16u) & ~15u, c.r[s0]);
                    c.budget -= 7;
                    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
                }
                c.budget -= 2;
                CALL(0x001363C0u, 0x001D2BE8u);
                li(c, a1, ld32((reg(c, v0) + 8u)));
                c.budget -= 3;
                if (c.r[a1].d[0] != 0ull) {
                    li(c, a1, reg(c, a1) + 672u);
                    c.budget -= 1;
                }
                li(c, v1, ld32((reg(c, s1) + 232u)));
                c.r[v0].sd[0] = sx(0x3D4C0000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
                c.f[12] = reg(c, v0);
                c.budget -= 6;
                li(c, a0, ld32((reg(c, v1)))); CALL(0x00188CB0u, 0x001D2C10u);
                li(c, v0, ld32((reg(c, s1) + 296u)));
                li(c, v0, reg(c, v0) + 1u);
                c.budget -= 4;
                st32((reg(c, s1) + 296u), reg(c, v0));
                c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
                c.budget -= 1;
                c.budget -= 2;
                c.r[ra].d[0] = ld64((sp0 + 80u));
                c.f[20] = ld32((sp0));
                ld128((sp0 + 64u) & ~15u, c.r[s3]);
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 7;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
            }
            li(c, v1, ld32((reg(c, s1) + 232u)));
            c.r[v0].sd[0] = sx(0x00510000u);
            li(c, a0, ld32((reg(c, v1))));
            c.budget -= 5;
            c.f[12] = ld32((reg(c, v0) + 5904u)); CALL(0x00188AC0u, 0x001D2C34u);
            li(c, v0, ld32((reg(c, s1) + 232u)));
            c.budget -= 3;
            li(c, a0, ld32((reg(c, v0)))); CALL(0x00188A10u, 0x001D2C40u);
            c.budget -= 2;
            if (c.r[v0].d[0] == 0ull) {
                c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
                c.budget -= 1;
                c.budget -= 2;
                c.r[ra].d[0] = ld64((sp0 + 80u));
                c.f[20] = ld32((sp0));
                ld128((sp0 + 64u) & ~15u, c.r[s3]);
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 7;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
            }
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, reg(c, gp) - 31824u); CALL(0x001D01C0u, 0x001D2C54u);
            li(c, v0, ld32((reg(c, s1) + 212u)));
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                li(c, v0, ld32((reg(c, s1) + 352u)));
                c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 4;
                { const bool t = c.r[at].d[0] == 0ull; c.r[s3].d[0] = 0ull + 0ull;
                    if (!t) {
                        c.r[s2].d[0] = 0ull + 0ull;
                        c.budget -= 1;
                        { bool again;
                        do {
                            li(c, v0, ld32((reg(c, s1) + 212u)));
                            li(c, a0, reg(c, v0) + reg(c, s2));
                            li(c, t9, ld32((reg(c, a0) + 8u)));
                            li(c, t9, ld32((reg(c, t9) + 40u)));
                            c.budget -= 6;
                            VCALL(0x001D2C8Cu);
                            li(c, v0, ld32((reg(c, s1) + 352u)));
                            li(c, s3, reg(c, s3) + 1u);
                            c.r[v0].d[0] = c.r[s3].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                            c.budget -= 5;
                            again = c.r[v0].d[0] != 0ull; li(c, s2, reg(c, s2) + 384u);
                            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D2C74u | kUnwind; return true; } }
                        } while (again); }
                    }
                }
            }
            c.budget -= 2;
            li(c, a0, ld32((reg(c, s1) + 240u))); CALL(0x001D5EB0u, 0x001D2CA8u);
            c.budget -= 2;
            CALL(0x001363C0u, 0x001D2CB0u);
            li(c, a1, ld32((reg(c, v0) + 8u)));
            c.budget -= 3;
            if (c.r[a1].d[0] != 0ull) {
                li(c, a1, reg(c, a1) + 672u);
                c.budget -= 1;
            }
            li(c, v1, ld32((reg(c, s1) + 232u)));
            c.r[v0].sd[0] = sx(0x3DCC0000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
            c.f[12] = reg(c, v0);
            c.budget -= 6;
            li(c, a0, ld32((reg(c, v1)))); CALL(0x00188E40u, 0x001D2CD8u);
            li(c, v0, ld32((reg(c, s1) + 296u)));
            li(c, v0, reg(c, v0) + 1u);
            c.budget -= 4;
            st32((reg(c, s1) + 296u), reg(c, v0));
            c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 1;
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 80u));
            c.f[20] = ld32((sp0));
            ld128((sp0 + 64u) & ~15u, c.r[s3]);
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 7;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
        }
        li(c, v1, ld32((reg(c, s1) + 232u)));
        c.r[v0].sd[0] = sx(0x00510000u);
        li(c, a0, ld32((reg(c, v1))));
        c.budget -= 5;
        c.f[12] = ld32((reg(c, v0) + 5904u)); CALL(0x00188AC0u, 0x001D2CFCu);
        li(c, v0, ld32((reg(c, s1) + 232u)));
        c.budget -= 3;
        li(c, a0, ld32((reg(c, v0)))); CALL(0x00188A10u, 0x001D2D08u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 1;
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 80u));
            c.f[20] = ld32((sp0));
            ld128((sp0 + 64u) & ~15u, c.r[s3]);
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 7;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
        }
        li(c, a0, ld32((reg(c, s1) + 208u)));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            c.r[a1].d[0] = ld16((reg(c, gp) - 31820u));
            li(c, a2, 0u + 127u);
            c.budget -= 4;
            li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x001D2D2Cu);
            c.budget -= 2;
            c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
        } else {
            c.r[v0].d[0] = 0ull | 65535ull;
            c.budget -= 1;
        }
        st16((reg(c, s1) + 330u), static_cast<std::uint16_t>(reg(c, v0)));
        li(c, v0, 0u + 20u);
        st32((reg(c, s1) + 296u), reg(c, v0));
        st32((reg(c, s1) + 320u), 0u);
        c.budget -= 6;
        st32((reg(c, s1) + 340u), 0u);
        c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 1;
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 80u));
        c.f[20] = ld32((sp0));
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 7;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
    }
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[2] = ld32((reg(c, s1) + 320u));
    c.f[1] = ld32((reg(c, v0) + 5904u));
    c.f[0] = 0u;
    c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 9;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s1) + 320u), c.f[1]);
        if (t) {
            c.budget -= 2;
            CALL(0x001CFF90u, 0x001D33C8u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.budget -= 3;
            st32((reg(c, s1) + 320u), reg(c, v0));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x001D2D74u | kUnwind; return true; }
        }
    }
    c.r[v0].sd[0] = sx(0x00510000u);
    c.r[v1].sd[0] = sx(0x3C880000u);
    c.f[2] = ld32((reg(c, s1) + 340u));
    c.r[a0].d[0] = c.r[v1].d[0] | 34953ull;
    c.f[3] = ld32((reg(c, v0) + 5904u));
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[1] = 0u;
    c.f[4] = reg(c, a0);
    c.f[0] = reg(c, v1);
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[3]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 15;
    { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s1) + 340u), c.f[1]);
        if (t) {
            c.budget -= 2;
            st32((reg(c, s1) + 340u), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x001D2DB0u | kUnwind; return true; }
        }
    }
    c.f[1] = ld32((reg(c, s1) + 252u));
    li(c, s2, ld32((reg(c, s1) + 240u)));
    c.f[0] = ld32((reg(c, s1) + 340u));
    li(c, a0, ld32((reg(c, s1) + 344u)));
    c.r[v0].d[0] = 0ull + 0ull;
    li(c, s3, reg(c, s2) + 104u);
    c.budget -= 8;
    { const bool t = c.r[a0].d[0] == 0ull; c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);  if (t) { goto L_001D33DC; } }
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 208u)));
    c.budget -= 4;
    VCALL(0x001D2DE0u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = c.r[v0].d[0] & 255ull;  if (t) { goto L_001D33DC; } }
L_001D2DE8:;
    li(c, v0, ld32((reg(c, s2) + 104u)));
    c.budget -= 3;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.f[1] = ld32((reg(c, s2) + 84u));
        c.r[v0].sd[0] = sx(0x3D4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
        c.f[0] = 0u;
        c.f[2] = reg(c, v0);
        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[20]);
        c.budget -= 9;
        st32((reg(c, s2) + 84u), c.f[0]);
    } else {
        c.f[1] = ld32((reg(c, s2) + 84u));
        c.r[v0].sd[0] = sx(0x3D4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
        c.f[0] = 0u;
        c.f[2] = reg(c, v0);
        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[2], c.f[20]);
        st32((reg(c, s2) + 84u), c.f[0]);
        c.budget -= 8;
    }
L_001D2E38:;
    li(c, s2, ld32((reg(c, s1) + 240u)));
    c.f[1] = ld32((reg(c, s1) + 256u));
    c.f[0] = ld32((reg(c, s1) + 340u));
    li(c, a0, ld32((reg(c, s1) + 348u)));
    c.r[v1].d[0] = 0ull + 0ull;
    li(c, v0, ld32((reg(c, s2) + 104u)));
    c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 9;
    { const bool t = c.r[a0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0] ^ 1ull;  if (t) { goto L_001D33EC; } }
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 208u)));
    c.budget -= 4;
    VCALL(0x001D2E6Cu);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v1].d[0] = c.r[v0].d[0] & 255ull;  if (t) { goto L_001D33EC; } }
L_001D2E74:;
    c.budget -= 2;
    if (c.r[s3].d[0] == c.r[v0].d[0]) {
        c.f[1] = ld32((reg(c, s2) + 84u));
        c.r[v0].sd[0] = sx(0x3D4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
        c.f[0] = 0u;
        c.f[2] = reg(c, v0);
        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[20]);
        c.budget -= 9;
        st32((reg(c, s2) + 84u), c.f[0]);
    } else {
        c.f[1] = ld32((reg(c, s2) + 84u));
        c.r[v0].sd[0] = sx(0x3D4C0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
        c.f[0] = 0u;
        c.f[2] = reg(c, v0);
        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[2], c.f[20]);
        st32((reg(c, s2) + 84u), c.f[0]);
        c.budget -= 8;
    }
L_001D2EC0:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s1) + 240u))); CALL(0x001D6720u, 0x001D2EC8u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 1;
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 80u));
        c.f[20] = ld32((sp0));
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 7;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
    }
    li(c, v0, ld32((reg(c, s1) + 296u)));
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 4;
    st32((reg(c, s1) + 296u), reg(c, v0));
    c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
L_001D2F38:;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[0] = ld32((reg(c, v0) + 5904u));
    c.f[1] = ld32((reg(c, s1) + 320u));
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((reg(c, s1) + 320u), c.f[0]);
    c.f[0] = ld32((reg(c, v0) + 5904u));
    st32((sp0 + 124u), c.f[0]);
    li(c, a0, ld32((reg(c, s1) + 240u)));
    c.budget -= 11;
    li(c, a1, sp0 + 124u); CALL(0x001D62F0u, 0x001D2F64u);
    c.f[1] = ld32((reg(c, s1) + 320u));
    c.r[v0].sd[0] = sx(0x41100000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_001D3430; } }
    li(c, v0, ld32((reg(c, s1) + 280u)));
    c.f[2] = ld32((reg(c, s1) + 324u));
    c.f[3] = 0u;
    li(c, a0, sp0 + 100u);
    ld128((reg(c, v0) + 816u) & ~15u, c.r[v0]);
    fpu_compare(c, fp::key(c.f[2]) <= fp::key(c.f[3]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition); st128((sp0 + 96u) & ~15u, c.r[v0]);
        if (!t) {
            c.f[2] = ld32((reg(c, s1) + 324u));
            c.r[v0].sd[0] = sx(0x3F4C0000u);
            c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;
            c.f[1] = reg(c, v1);
            c.r[v0].sd[0] = sx(0x00510000u);
            c.f[0] = ld32((reg(c, a0)));
            c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
            c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[0]);
            st32((reg(c, s1) + 324u), c.f[1]);
            c.f[0] = ld32((reg(c, v0) + 5904u));
            c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[0]);
            c.budget -= 13;
            st32((reg(c, a0)), c.f[0]);
        } else {
            c.r[v1].sd[0] = sx(0x3E990000u);
            c.r[v0].sd[0] = sx(0x00510000u);
            c.r[v1].d[0] = c.r[v1].d[0] | 39322ull;
            c.f[1] = reg(c, v1);
            c.f[0] = ld32((reg(c, a0)));
            c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
            st32((reg(c, s1) + 324u), c.f[1]);
            c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[0]);
            c.f[0] = ld32((reg(c, v0) + 5904u));
            c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[1], c.f[0]);
            st32((reg(c, a0)), c.f[0]);
            c.budget -= 11;
        }
    }
    ld128((sp0 + 96u) & ~15u, c.r[v1]);
    li(c, v0, ld32((reg(c, s1) + 280u)));
    st128((reg(c, v0) + 816u) & ~15u, c.r[v1]);
    li(c, v0, ld32((reg(c, s1) + 280u)));
    c.budget -= 6;
    li(c, a0, reg(c, v0) + 784u); CALL(0x001597F0u, 0x001D3018u);
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
L_001D3020:;
    li(c, v1, ld32((reg(c, s1) + 232u)));
    c.r[v0].sd[0] = sx(0x00510000u);
    li(c, a0, ld32((reg(c, v1))));
    c.budget -= 5;
    c.f[12] = ld32((reg(c, v0) + 5904u)); CALL(0x00188AC0u, 0x001D3034u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, ld32((reg(c, s1) + 232u)));
    c.f[2] = reg(c, v0);
    c.r[v0].sd[0] = sx(0x3ECC0000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[0] = ld32((reg(c, v0) + 5904u));
    c.f[1] = reg(c, v1);
    li(c, v0, ld32((reg(c, a0))));
    c.f[3] = ld32((reg(c, v0)));
    c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
    c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[2]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 120u), c.f[0]);
    li(c, a0, ld32((reg(c, s1) + 240u)));
    c.budget -= 17;
    li(c, a1, sp0 + 120u); CALL(0x001D62F0u, 0x001D3078u);
    li(c, v0, ld32((reg(c, s1) + 232u)));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, v0)))); CALL(0x00188A10u, 0x001D3084u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 1;
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 80u));
        c.f[20] = ld32((sp0));
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 7;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
    }
    li(c, a0, ld32((reg(c, s1) + 228u)));
    c.budget -= 3;
    li(c, a1, reg(c, gp) - 31812u); CALL(0x0015A280u, 0x001D3098u);
    li(c, s2, ld32((reg(c, s1) + 228u)));
    c.f[12] = ld32((reg(c, gp) - 31808u));
    li(c, v0, ld32((reg(c, s2) + 8u)));
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x001D30ACu);
    li(c, a0, ld32((reg(c, s2) + 8u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x001D30C0u);
    li(c, v0, ld32((reg(c, s1) + 228u)));
    li(c, v0, ld32((reg(c, v0))));
    li(c, a0, ld32((reg(c, v0) + 256u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 7;
    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x001D30DCu);
    li(c, a0, ld32((reg(c, s1) + 232u)));
    li(c, t9, ld32((reg(c, a0) + 12u)));
    li(c, t9, ld32((reg(c, t9) + 24u)));
    c.budget -= 5;
    VCALL(0x001D30F0u);
    li(c, a0, ld32((reg(c, s1) + 240u)));
    li(c, t9, ld32((reg(c, a0) + 116u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 5;
    VCALL(0x001D3104u);
    li(c, v0, ld32((reg(c, s1) + 212u)));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, ld32((reg(c, s1) + 352u)));
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 4;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s3].d[0] = 0ull + 0ull;
            if (!t) {
                c.r[s2].d[0] = 0ull + 0ull;
                c.budget -= 1;
                { bool again;
                do {
                    li(c, v0, ld32((reg(c, s1) + 212u)));
                    li(c, a0, reg(c, v0) + reg(c, s2));
                    li(c, t9, ld32((reg(c, a0) + 8u)));
                    li(c, t9, ld32((reg(c, t9) + 44u)));
                    c.budget -= 6;
                    VCALL(0x001D313Cu);
                    li(c, v0, ld32((reg(c, s1) + 352u)));
                    li(c, s3, reg(c, s3) + 1u);
                    c.r[v0].d[0] = c.r[s3].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    again = c.r[v0].d[0] != 0ull; li(c, s2, reg(c, s2) + 384u);
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D3124u | kUnwind; return true; } }
                } while (again); }
            }
        }
    }
    li(c, v0, ld32((reg(c, s1) + 296u)));
    li(c, v0, reg(c, v0) + 1u);
    st32((reg(c, s1) + 296u), reg(c, v0));
    c.budget -= 3;
L_001D315C:;
    li(c, a0, ld32((reg(c, s1) + 240u)));
    li(c, t9, ld32((reg(c, a0) + 116u)));
    li(c, t9, ld32((reg(c, t9) + 20u)));
    c.budget -= 5;
    VCALL(0x001D3170u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 1;
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 80u));
        c.f[20] = ld32((sp0));
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 7;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
    }
    li(c, a0, ld32((reg(c, s1) + 232u)));
    li(c, t9, ld32((reg(c, a0) + 12u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 5;
    VCALL(0x001D318Cu);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 1;
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 80u));
        c.f[20] = ld32((sp0));
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 7;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s1) + 240u))); CALL(0x001D6FB0u, 0x001D319Cu);
    li(c, a0, ld32((reg(c, s1) + 232u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, a0) + 12u)));
        li(c, t9, ld32((reg(c, t9) + 8u)));
        c.budget -= 4;
        li(c, a1, 0u + 1u); VCALL(0x001D31B8u);
    }
    st32((reg(c, s1) + 232u), 0u);
    li(c, v0, ld32((reg(c, s1) + 296u)));
    li(c, v0, reg(c, v0) + 1u);
    st32((reg(c, s1) + 296u), reg(c, v0));
    c.budget -= 4;
    c.r[s0].d[0] = 0ull + 0ull;
    c.budget -= 1;
    c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
L_001D33DC:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D2E38u | kUnwind; return true; } goto L_001D2E38; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, v1, ld32((reg(c, s3))));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D2DE8u | kUnwind; return true; } goto L_001D2DE8; } }
L_001D33EC:;
    c.budget -= 2;
    { const bool t = c.r[v1].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D2EC0u | kUnwind; return true; } goto L_001D2EC0; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, v0, ld32((reg(c, s2) + 104u)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D2E74u | kUnwind; return true; } goto L_001D2E74; } }
L_001D33FC:;
    li(c, a0, ld32((reg(c, s1) + 208u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.r[a1].d[0] = ld16((reg(c, gp) - 31816u));
        li(c, a2, 0u + 127u);
        c.budget -= 4;
        li(c, a3, 0u + 64u); CALL(0x001CC8C0u, 0x001D3418u);
    }
    st32((reg(c, s1) + 320u), 0u);
    st32((reg(c, s1) + 324u), 0u);
    li(c, v0, ld32((reg(c, s1) + 296u)));
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 6;
    st32((reg(c, s1) + 296u), reg(c, v0));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x001D31CCu | kUnwind; return true; }
    c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
L_001D3430:;
    c.budget -= 2;
    CALL(0x001363C0u, 0x001D3438u);
    li(c, a1, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    li(c, v1, ld32((reg(c, s1) + 232u)));
    c.r[v0].sd[0] = sx(0x3CA30000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
    c.f[12] = reg(c, v0);
    c.budget -= 6;
    li(c, a0, ld32((reg(c, v1)))); CALL(0x00188CB0u, 0x001D3460u);
    li(c, v0, ld32((reg(c, s1) + 296u)));
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 4;
    st32((reg(c, s1) + 296u), reg(c, v0));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x001D31CCu | kUnwind; return true; }
    c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 1;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
}

// FUN_001D5EB0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1D6BD0; 6 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_001D5EB0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[s0].d[0] = 0ull + 0ull;
    c.budget -= 8;
    { bool again;
    do {
        li(c, v0, ld32((reg(c, s2) + 12u)));
        li(c, v1, reg(c, s0) + 2272u);
        li(c, a1, ld32((reg(c, s2) + 48u)));
        li(c, a0, reg(c, v0) + reg(c, v1));
        li(c, t9, ld32((reg(c, a0) + 16u)));
        li(c, t9, ld32((reg(c, t9) + 20u)));
        c.budget -= 8;
        c.r[a2].d[0] = 0ull + 0ull; VCALL(0x001D5EF0u);
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 6ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 1136u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D5ED0u | kUnwind; return true; } }
    } while (again); }
    li(c, a1, ld32((reg(c, s2) + 52u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    li(c, a0, ld32((reg(c, s2) + 16u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 112u)));
    c.budget -= 5;
    VCALL(0x001D5F24u);
    li(c, a1, ld32((reg(c, s2) + 52u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    li(c, a0, ld32((reg(c, s2) + 20u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 5;
    VCALL(0x001D5F48u);
    c.r[s0].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 2;
    { bool again;
    do {
        li(c, a0, ld32((reg(c, s1) + 24u)));
        li(c, t9, ld32((reg(c, a0) + 276u)));
        li(c, t9, ld32((reg(c, t9) + 184u)));
        c.budget -= 5;
        c.r[a1].d[0] = 0ull + 0ull; VCALL(0x001D5F64u);
        li(c, s0, reg(c, s0) + 1u);
        c.r[v0].d[0] = c.r[s0].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D5F50u | kUnwind; return true; } }
    } while (again); }
    li(c, v0, ld32((reg(c, s2) + 40u)));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, ld32((reg(c, s2) + 52u)));
        li(c, a1, 0u + 39u);
        c.r[a2].d[0] = 0ull + 0ull;
        st32((reg(c, gp) - 29108u), reg(c, v0));
        li(c, a0, ld32((reg(c, s2) + 40u)));
        li(c, a3, ld32((reg(c, s2) + 48u)));
        li(c, t9, ld32((reg(c, a0) + 56u)));
        li(c, t9, ld32((reg(c, t9) + 128u)));
        c.budget -= 10;
        c.r[t0].d[0] = 0ull + 0ull; VCALL(0x001D5FB8u);
        st32((reg(c, s2) + 44u), reg(c, v0));
        c.r[v0].sd[0] = sx(0x00470000u);
        ld128((reg(c, v0) - 31024u) & ~15u, c.r[v0]);
        st128((reg(c, s2) + 64u) & ~15u, c.r[v0]);
        li(c, a0, ld32((reg(c, s2) + 44u)));
        li(c, t9, ld32((reg(c, a0) + 144u)));
        li(c, t9, ld32((reg(c, t9) + 96u)));
        c.budget -= 9;
        li(c, a1, reg(c, s2) + 64u); VCALL(0x001D5FDCu);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x001D5F80u | kUnwind; return true; }
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x001D6BD0u, 0x001D5F88u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
}

// FUN_001D7190: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 13EF40, 149420, 1496E0, 14AD90, 14C5C0, 14C5F0, 14C710, 151450, 15A280, 15A900, 15F010, 1CB270, 319160, 327F40, 329C10, 329D40, 352670, 352680; 5 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_001D7190(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
L_001D7190:;
    li(c, sp, reg(c, sp) - 288u); sp0 = reg(c, sp);
    st64((sp0 + 128u), c.r[ra].d[0]);
    st128((sp0 + 112u) & ~15u, c.r[s7]);
    st128((sp0 + 96u) & ~15u, c.r[s6]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    li(c, a0, 0u + 48u);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.budget -= 13;
    st128((sp0) & ~15u, c.r[s0]); CALL(0x00100590u, 0x001D71C4u);
L_001D71C4:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;  if (t) { goto L_001D7670; } }
L_001D71CC:;
    li(c, a0, 0u + 80u);
    c.budget -= 3;
    st32((reg(c, s4) + 32u), reg(c, s0)); CALL(0x00100590u, 0x001D71D8u);
L_001D71D8:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;  if (t) { goto L_001D76A8; } }
L_001D71E0:;
    li(c, a0, 0u + 304u);
    c.budget -= 3;
    st32((reg(c, s4) + 36u), reg(c, s0)); CALL(0x00100590u, 0x001D71ECu);
L_001D71EC:;
    for (;;) {
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
            if (!t) {
                c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                c.budget -= 3;
                li(c, a1, 0u + 1u); CALL(0x0014AD90u, 0x001D7200u);
            }
        }
L_001D7200:;
        for (;;) {
            st32((reg(c, s4) + 16u), reg(c, s0));
            li(c, a0, ld32((reg(c, s4) + 16u)));
            li(c, t9, ld32((reg(c, a0) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 20u)));
            c.budget -= 6;
            VCALL(0x001D7218u);
L_001D7218:;
            for (;;) {
                li(c, v0, ld32((reg(c, s4) + 16u)));
                st32((reg(c, v0) + 32u), 0u);
                li(c, v0, ld32((reg(c, s4) + 16u)));
                c.budget -= 5;
                st32((reg(c, v0) + 36u), 0u); CALL(0x00352680u, 0x001D722Cu);
L_001D722C:;
                for (;;) {
                    li(c, v0, ld32((reg(c, s4) + 16u)));
                    c.budget -= 3;
                    st32((reg(c, v0) + 240u), c.f[0]); CALL(0x00352670u, 0x001D7238u);
L_001D7238:;
                    for (;;) {
                        c.r[v0].sd[0] = sx(0x3DCC0000u);
                        li(c, a0, ld32((reg(c, s4) + 16u)));
                        c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;
                        c.r[v0].sd[0] = sx(0x3F190000u);
                        st32((sp0 + 240u), reg(c, v1));
                        c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;
                        st32((sp0 + 244u), reg(c, v1));
                        st32((sp0 + 252u), reg(c, v0));
                        c.r[v0].sd[0] = sx(0x4B7F0000u);
                        st32((sp0 + 248u), reg(c, v1));
                        c.r[v0].d[0] = c.r[v0].d[0] | 65275ull;
                        ld128((sp0 + 240u) & ~15u, c.r[v1]);
                        c.f[12] = reg(c, v0);
                        st32((reg(c, a0) + 244u), c.f[0]);
                        li(c, v0, ld32((reg(c, s4) + 16u)));
                        st128((reg(c, v0) + 256u) & ~15u, c.r[v1]);
                        c.budget -= 18;
                        li(c, a0, ld32((reg(c, s4) + 16u))); CALL(0x0014C5F0u, 0x001D7280u);
L_001D7280:;
                        for (;;) {
                            li(c, a0, ld32((reg(c, s4) + 16u)));
                            li(c, t9, ld32((reg(c, a0) + 8u)));
                            li(c, t9, ld32((reg(c, t9) + 36u)));
                            c.budget -= 5;
                            VCALL(0x001D7294u);
L_001D7294:;
                            for (;;) {
                                c.budget -= 2;
                                li(c, a0, 0u + 208u); CALL(0x00100590u, 0x001D729Cu);
L_001D729C:;
                                for (;;) {
                                    c.budget -= 2;
                                    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                                        if (!t) {
                                            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                                            c.budget -= 3;
                                            li(c, a1, 0u + 1u); CALL(0x001496E0u, 0x001D72B0u);
                                        }
                                    }
L_001D72B0:;
                                    for (;;) {
                                        st32((reg(c, s4) + 20u), reg(c, s0));
                                        li(c, a0, ld32((reg(c, s4) + 20u)));
                                        c.budget -= 4;
                                        li(c, a1, 0u + 4u); CALL(0x00149420u, 0x001D72C0u);
L_001D72C0:;
                                        for (;;) {
                                            li(c, a0, ld32((reg(c, s4) + 20u)));
                                            c.r[v0].sd[0] = sx(0x4B7F0000u);
                                            c.r[v0].d[0] = c.r[v0].d[0] | 65280ull;
                                            c.r[a1].sd[0] = sx(0x43800000u);
                                            c.f[12] = reg(c, v0);
                                            c.r[v1].sd[0] = sx(0x42600000u);
                                            st32((reg(c, a0) + 32u), reg(c, a1));
                                            li(c, v0, ld32((reg(c, s4) + 20u)));
                                            st32((reg(c, v0) + 36u), reg(c, v1));
                                            c.budget -= 11;
                                            li(c, a0, ld32((reg(c, s4) + 20u))); CALL(0x0014C5F0u, 0x001D72ECu);
L_001D72EC:;
                                            for (;;) {
                                                c.r[v0].sd[0] = sx(0x3F000000u);
                                                c.r[v1].sd[0] = sx(0x3F800000u);
                                                st32((sp0 + 228u), reg(c, v0));
                                                st32((sp0 + 212u), reg(c, v0));
                                                li(c, v0, ld32((reg(c, s4) + 20u)));
                                                st32((sp0 + 232u), 0u);
                                                st32((sp0 + 224u), reg(c, v1));
                                                st32((sp0 + 236u), reg(c, v1));
                                                ld128((sp0 + 224u) & ~15u, c.r[a2]);
                                                st32((sp0 + 208u), reg(c, v1));
                                                li(c, v0, ld32((reg(c, v0) + 164u)));
                                                st32((sp0 + 216u), 0u);
                                                st32((sp0 + 220u), reg(c, v1));
                                                ld128((sp0 + 208u) & ~15u, c.r[a1]);
                                                st32((sp0 + 192u), reg(c, v1));
                                                st32((sp0 + 196u), reg(c, v1));
                                                st128((reg(c, v0)) & ~15u, c.r[a2]);
                                                li(c, v0, ld32((reg(c, s4) + 20u)));
                                                st32((sp0 + 200u), 0u);
                                                st32((sp0 + 204u), reg(c, v1));
                                                ld128((sp0 + 192u) & ~15u, c.r[a0]);
                                                st32((sp0 + 176u), reg(c, v1));
                                                st32((sp0 + 180u), reg(c, v1));
                                                li(c, v0, ld32((reg(c, v0) + 164u)));
                                                st32((sp0 + 188u), reg(c, v1));
                                                st32((sp0 + 184u), 0u);
                                                ld128((sp0 + 176u) & ~15u, c.r[v1]);
                                                st128((reg(c, v0) + 16u) & ~15u, c.r[a1]);
                                                li(c, v0, ld32((reg(c, s4) + 20u)));
                                                li(c, v0, ld32((reg(c, v0) + 164u)));
                                                st128((reg(c, v0) + 32u) & ~15u, c.r[a0]);
                                                li(c, v0, ld32((reg(c, s4) + 20u)));
                                                li(c, v0, ld32((reg(c, v0) + 164u)));
                                                st128((reg(c, v0) + 48u) & ~15u, c.r[v1]);
                                                li(c, a0, ld32((reg(c, s4) + 20u)));
                                                li(c, t9, ld32((reg(c, a0) + 8u)));
                                                li(c, t9, ld32((reg(c, t9) + 36u)));
                                                c.budget -= 39;
                                                VCALL(0x001D7388u);
L_001D7388:;
                                                for (;;) {
                                                    c.r[v0].sd[0] = sx(0x3F800000u);
                                                    li(c, s6, sp0 + 276u);
                                                    li(c, s7, sp0 + 280u);
                                                    st32((sp0 + 284u), reg(c, v0));
                                                    li(c, a0, 0u + 9104u);
                                                    st32((sp0 + 272u), 0u);
                                                    st32((reg(c, s6)), 0u);
                                                    c.budget -= 9;
                                                    st32((reg(c, s7)), 0u); CALL(0x00100480u, 0x001D73ACu);
L_001D73AC:;
                                                    for (;;) {
                                                        c.budget -= 2;
                                                        { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;  if (t) { goto L_001D73D8; } }
                                                        c.r[a1].sd[0] = sx(0x001D0000u);
                                                        c.r[a2].sd[0] = sx(0x001D0000u);
                                                        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                                                        li(c, a1, reg(c, a1) + 30720u);
                                                        li(c, a2, reg(c, a2) + 13856u);
                                                        li(c, a3, 0u + 1136u);
                                                        c.budget -= 8;
                                                        li(c, t0, 0u + 8u); CALL(0x001022A0u, 0x001D73D4u);
L_001D73D4:;
                                                        c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                                                        c.budget -= 1;
L_001D73D8:;
                                                        st32((reg(c, s4) + 12u), reg(c, s0));
                                                        c.r[s1].d[0] = c.r[s0].d[0] + 0ull;
                                                        c.r[s3].d[0] = 0ull + 0ull;
                                                        c.budget -= 3;
L_001D73E4:;
                                                        for (;;) {
                                                            li(c, t9, ld32((reg(c, s1) + 16u)));
                                                            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                                                            c.r[s0].d[0] = 0ull + 0ull;
                                                            li(c, t9, ld32((reg(c, t9) + 12u)));
                                                            c.budget -= 6;
                                                            c.r[s5].d[0] = 0ull + 0ull; VCALL(0x001D73FCu);
L_001D73FC:;
                                                            for (;;) {
                                                                c.r[at].d[0] = c.r[s3].d[0] < static_cast<std::uint64_t>(8ll) ? 1ull : 0ull;
                                                                c.budget -= 3;
                                                                { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_001D75E0; } }
                                                                c.r[v1].sd[0] = sx(0x00470000u);
                                                                li(c, v0, reg(c, s3) << 2);
                                                                li(c, v1, reg(c, v1) - 24576u);
                                                                li(c, v0, reg(c, v0) + reg(c, v1));
                                                                li(c, v0, ld32((reg(c, v0))));
                                                                c.budget -= 7;
                                                                { const std::uint32_t tt = reg(c, v0); c.pc = tt; switch (tt) { case 0x001D7190u: goto L_001D7190; case 0x001D71C4u: goto L_001D71C4; case 0x001D71CCu: goto L_001D71CC; case 0x001D71D8u: goto L_001D71D8; case 0x001D71E0u: goto L_001D71E0; case 0x001D71ECu: goto L_001D71EC; case 0x001D7200u: goto L_001D7200; case 0x001D7218u: goto L_001D7218; case 0x001D722Cu: goto L_001D722C; case 0x001D7238u: goto L_001D7238; case 0x001D7280u: goto L_001D7280; case 0x001D7294u: goto L_001D7294; case 0x001D729Cu: goto L_001D729C; case 0x001D72B0u: goto L_001D72B0; case 0x001D72C0u: goto L_001D72C0; case 0x001D72ECu: goto L_001D72EC; case 0x001D7388u: goto L_001D7388; case 0x001D73ACu: goto L_001D73AC; case 0x001D73D4u: goto L_001D73D4; case 0x001D73E4u: goto L_001D73E4; case 0x001D73FCu: goto L_001D73FC; case 0x001D7428u: goto L_001D7428; case 0x001D7458u: goto L_001D7458; case 0x001D7488u: goto L_001D7488; case 0x001D7490u: goto L_001D7490; case 0x001D74C8u: goto L_001D74C8; case 0x001D74D8u: goto L_001D74D8; case 0x001D74E0u: goto L_001D74E0; case 0x001D7538u: goto L_001D7538; case 0x001D7598u: goto L_001D7598; case 0x001D75A0u: goto L_001D75A0; case 0x001D75ECu: goto L_001D75EC; case 0x001D7610u: goto L_001D7610; case 0x001D7624u: goto L_001D7624; case 0x001D763Cu: goto L_001D763C; case 0x001D7644u: goto L_001D7644; case 0x001D7650u: goto L_001D7650; case 0x001D7668u: goto L_001D7668; case 0x001D7698u: goto L_001D7698; case 0x001D76F0u: goto L_001D76F0; case 0x001D7720u: goto L_001D7720; case 0x001D772Cu: goto L_001D772C; case 0x001D7738u: goto L_001D7738; case 0x001D77B8u: goto L_001D77B8; default: break; } return tail(c, tt, depth); }
                                                                break;
                                                            }
L_001D7428:;
                                                            li(c, v0, ld32((reg(c, s4) + 8u)));
                                                            li(c, v1, ld32((reg(c, gp) - 31960u)));
                                                            c.f[2] = ld32((reg(c, gp) - 31956u));
                                                            c.f[1] = ld32((reg(c, gp) - 31952u));
                                                            c.f[0] = ld32((reg(c, gp) - 31948u));
                                                            li(c, v0, ld32((reg(c, v0) + 12u)));
                                                            li(c, v1, reg(c, v1) << 6);
                                                            li(c, s2, reg(c, v0) + reg(c, v1));
                                                            st32((sp0 + 272u), c.f[2]);
                                                            st32((reg(c, s6)), c.f[1]);
                                                            c.budget -= 12;
                                                            { const bool t = 0ull == 0ull; st32((reg(c, s7)), c.f[0]);  if (t) { goto L_001D75E0; } }
L_001D7458:;
                                                            li(c, v0, ld32((reg(c, s4) + 8u)));
                                                            li(c, v1, ld32((reg(c, gp) - 31944u)));
                                                            c.f[2] = ld32((reg(c, gp) - 31940u));
                                                            c.f[1] = ld32((reg(c, gp) - 31936u));
                                                            c.f[0] = ld32((reg(c, gp) - 31932u));
                                                            li(c, v0, ld32((reg(c, v0) + 12u)));
                                                            li(c, v1, reg(c, v1) << 6);
                                                            li(c, s2, reg(c, v0) + reg(c, v1));
                                                            st32((sp0 + 272u), c.f[2]);
                                                            st32((reg(c, s6)), c.f[1]);
                                                            c.budget -= 12;
                                                            { const bool t = 0ull == 0ull; st32((reg(c, s7)), c.f[0]);  if (t) { goto L_001D75E0; } }
L_001D7488:;
                                                            c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                                                            c.budget -= 2;
L_001D7490:;
                                                            c.r[v0].d[0] = c.r[s3].d[0] ^ 4ull;
                                                            c.r[v0].d[0] = c.r[v0].d[0] < static_cast<std::uint64_t>(1ll) ? 1ull : 0ull;
                                                            c.budget -= 4;
                                                            if (c.r[v0].d[0] == 0ull) {
                                                                c.r[v0].d[0] = c.r[s3].d[0] ^ 5ull;
                                                                c.r[v0].d[0] = c.r[v0].d[0] < static_cast<std::uint64_t>(1ll) ? 1ull : 0ull;
                                                                c.budget -= 2;
                                                            }
                                                            c.r[s5].d[0] = c.r[v0].d[0] & 255ull;
                                                            li(c, v1, ld32((reg(c, gp) - 31928u)));
                                                            li(c, v0, ld32((reg(c, s4) + 8u)));
                                                            li(c, a0, ld32((reg(c, s1))));
                                                            li(c, v1, reg(c, v1) << 6);
                                                            li(c, v0, ld32((reg(c, v0) + 12u)));
                                                            c.budget -= 8;
                                                            li(c, s2, reg(c, v0) + reg(c, v1)); CALL(0x0014C710u, 0x001D74C8u);
L_001D74C8:;
                                                            li(c, v0, ld32((reg(c, s1))));
                                                            c.f[12] = 0u;
                                                            c.budget -= 4;
                                                            li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x001D74D8u);
L_001D74D8:;
                                                            c.budget -= 2;
                                                            CALL(0x00352680u, 0x001D74E0u);
L_001D74E0:;
                                                            c.r[v1].sd[0] = sx(0x40000000u);
                                                            c.r[v0].d[0] = ld16((reg(c, s2) + 52u));
                                                            c.f[1] = reg(c, v1);
                                                            c.f[1] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
                                                            c.budget -= 9;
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
                                                            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                                                            c.budget -= 3;
                                                            st32((sp0 + 272u), c.f[0]); CALL(0x00352670u, 0x001D7538u);
L_001D7538:;
                                                            c.r[v1].sd[0] = sx(0x40000000u);
                                                            c.r[v0].d[0] = ld16((reg(c, s2) + 54u));
                                                            c.f[1] = reg(c, v1);
                                                            c.f[1] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
                                                            c.budget -= 9;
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
                                                            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                                                            st32((reg(c, s6)), c.f[0]);
                                                            c.f[0] = ld32((reg(c, gp) - 31924u));
                                                            c.budget -= 5;
                                                            { const bool t = 0ull == 0ull; st32((reg(c, s7)), c.f[0]);  if (t) { goto L_001D75E0; } }
L_001D7598:;
                                                            c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                                                            c.budget -= 2;
L_001D75A0:;
                                                            li(c, v0, ld32((reg(c, s4) + 8u)));
                                                            li(c, v1, ld32((reg(c, gp) - 31920u)));
                                                            li(c, v0, ld32((reg(c, v0) + 12u)));
                                                            li(c, v1, reg(c, v1) << 6);
                                                            c.budget -= 6;
                                                            { const bool t = c.r[s0].d[0] == 0ull; li(c, s2, reg(c, v0) + reg(c, v1));
                                                                if (!t) {
                                                                    c.f[0] = ld32((reg(c, gp) - 31916u));
                                                                    c.budget -= 3;
                                                                    { const bool t = 0ull == 0ull; st32((sp0 + 272u), c.f[0]);  if (t) { goto L_001D75D0; } }
                                                                }
                                                            }
                                                            c.f[0] = ld32((reg(c, gp) - 31912u));
                                                            st32((sp0 + 272u), c.f[0]);
                                                            c.budget -= 2;
L_001D75D0:;
                                                            c.f[1] = ld32((reg(c, gp) - 31908u));
                                                            c.f[0] = ld32((reg(c, gp) - 31904u));
                                                            st32((reg(c, s6)), c.f[1]);
                                                            st32((reg(c, s7)), c.f[0]);
                                                            c.budget -= 4;
L_001D75E0:;
                                                            li(c, a0, ld32((reg(c, s1))));
                                                            c.budget -= 3;
                                                            li(c, a1, sp0 + 272u); CALL(0x0014C5C0u, 0x001D75ECu);
L_001D75EC:;
                                                            li(c, v0, ld32((reg(c, s1))));
                                                            li(c, v1, 0u + 2u);
                                                            c.r[a2].d[0] = c.r[s0].d[0] + 0ull;
                                                            c.r[a3].d[0] = c.r[s5].d[0] + 0ull;
                                                            li(c, v0, ld32((reg(c, v0) + 12u)));
                                                            st32((reg(c, v0) + 4u), reg(c, v1));
                                                            li(c, a0, ld32((reg(c, s1))));
                                                            c.budget -= 9;
                                                            c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x001CB270u, 0x001D7610u);
L_001D7610:;
                                                            li(c, a0, ld32((reg(c, s1))));
                                                            li(c, t9, ld32((reg(c, a0) + 8u)));
                                                            li(c, t9, ld32((reg(c, t9) + 36u)));
                                                            c.budget -= 5;
                                                            VCALL(0x001D7624u);
L_001D7624:;
                                                            li(c, s3, reg(c, s3) + 1u);
                                                            c.r[v0].d[0] = c.r[s3].sd[0] < 8ll ? 1ull : 0ull;
                                                            c.budget -= 4;
                                                            { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 1136u); if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D73E4u | kUnwind; return true; } continue; } }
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
    c.budget -= 2;
    li(c, a0, 0u + 832u); CALL(0x00100590u, 0x001D763Cu);
L_001D763C:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;  if (t) { goto L_001D7700; } }
L_001D7644:;
    st32((reg(c, s4) + 56u), reg(c, s1));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s4) + 56u))); CALL(0x0015A900u, 0x001D7650u);
L_001D7650:;
    c.f[0] = ld32((reg(c, gp) - 31900u));
    li(c, v0, ld32((reg(c, s4) + 56u)));
    st32((reg(c, v0) + 68u), c.f[0]);
    li(c, a0, ld32((reg(c, s4) + 56u)));
    c.budget -= 6;
    li(c, a1, reg(c, gp) - 31972u); CALL(0x0015A280u, 0x001D7668u);
L_001D7668:;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 128u));
    ld128((sp0 + 112u) & ~15u, c.r[s7]);
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 10;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 288u);  c.pc = to; return true; }
L_001D7670:;
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[v1].sd[0] = sx(0x3EB30000u);
    st32((sp0 + 172u), reg(c, v0));
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.r[v0].d[0] = c.r[v1].d[0] | 13107ull;
    li(c, a1, sp0 + 160u);
    st32((sp0 + 160u), reg(c, v0));
    st32((sp0 + 164u), reg(c, v0));
    c.budget -= 10;
    st32((sp0 + 168u), reg(c, v0)); CALL(0x00329C10u, 0x001D7698u);
L_001D7698:;
    c.r[v0].sd[0] = sx(0x004C0000u);
    li(c, v0, reg(c, v0) - 10288u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 32u), reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D71CCu | kUnwind; return true; } goto L_001D71CC; } }
L_001D76A8:;
    c.r[v0].sd[0] = sx(0xC1200000u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    st32((sp0 + 260u), reg(c, v0));
    li(c, a1, sp0 + 144u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a2, sp0 + 256u);
    st32((sp0 + 268u), reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F260000u);
    st32((sp0 + 256u), 0u);
    c.r[v1].d[0] = c.r[v0].d[0] | 26214ull;
    st32((sp0 + 264u), 0u);
    c.r[v0].sd[0] = sx(0x42000000u);
    st32((sp0 + 144u), reg(c, v1));
    c.f[12] = reg(c, v0);
    st32((sp0 + 148u), reg(c, v1));
    st32((sp0 + 152u), reg(c, v1));
    c.budget -= 18;
    st32((sp0 + 156u), 0u); CALL(0x00329D40u, 0x001D76F0u);
L_001D76F0:;
    c.r[v0].sd[0] = sx(0x004C0000u);
    li(c, v0, reg(c, v0) - 1568u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 32u), reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001D71E0u | kUnwind; return true; } goto L_001D71E0; } }
L_001D7700:;
    li(c, a0, reg(c, s1) + 84u);
    li(c, v1, reg(c, s1) + 112u);
    st32((reg(c, s1) + 368u), reg(c, a0));
    li(c, v0, reg(c, s1) + 400u);
    st32((reg(c, s1)), reg(c, v1));
    li(c, s0, 0u + 1u);
    c.budget -= 8;
    st32((reg(c, s1) + 4u), reg(c, v0)); CALL(0x0013EF40u, 0x001D7720u);
L_001D7720:;
    li(c, a0, reg(c, s1) + 112u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x00151450u, 0x001D772Cu);
L_001D772C:;
    li(c, a0, reg(c, s1) + 400u);
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00319160u, 0x001D7738u);
L_001D7738:;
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
    st32((reg(c, s1) + 8u), 0u); CALL(0x00327F40u, 0x001D77B8u);
L_001D77B8:;
    st16((reg(c, s1) + 72u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s1) + 74u), static_cast<std::uint16_t>(0u));
    st8((reg(c, s1) + 76u), static_cast<std::uint8_t>(0u));
    c.budget -= 5;
    st8((reg(c, s1) + 77u), static_cast<std::uint8_t>(0u));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x001D7644u | kUnwind; return true; }
    st32((reg(c, s4) + 56u), reg(c, s1));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s4) + 56u))); CALL(0x0015A900u, 0x001D7650u);
    c.f[0] = ld32((reg(c, gp) - 31900u));
    li(c, v0, ld32((reg(c, s4) + 56u)));
    st32((reg(c, v0) + 68u), c.f[0]);
    li(c, a0, ld32((reg(c, s4) + 56u)));
    c.budget -= 6;
    li(c, a1, reg(c, gp) - 31972u); CALL(0x0015A280u, 0x001D7668u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 128u));
    ld128((sp0 + 112u) & ~15u, c.r[s7]);
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 10;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 288u);  c.pc = to; return true; }
}

// ---- bloque 80 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// FUN_00278730: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100400, 100590, 137320, 15E490, 278B00, 280420, 2897B0, 2A7CD0, 2AF2E0, 353090, 3530E0, 353470, 3534C0, 3BD460, 3BD470; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool match_state_03_presentation_00278730(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    li(c, v1, 0u + 4u);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[a1].d[0] = ld16((reg(c, a0) + partida::paso));
    c.budget -= 8;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0]; c.r[s1].d[0] = c.r[a0].d[0] + 0ull;  if (t) { goto L_002789B0; } }
    li(c, v1, 0u + 3u);
    c.budget -= 3;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0];  if (t) { goto L_00278948; } }
    li(c, v1, 0u + 2u);
    c.budget -= 3;
    if (c.r[a1].d[0] == c.r[v1].d[0]) {
        c.budget -= 2;
        CALL(0x003BD460u, 0x00278910u);
        c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.r[ra].d[0] = ld64((sp0 + 32u));
            c.budget -= 1;
            ld128((sp0 + 16u) & ~15u, c.r[s1]);
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 4;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
        }
        li(c, a0, ld32((reg(c, s1) + partida::combate)));
        li(c, v1, 0u + 32u);
        li(c, a0, ld32((reg(c, a0) + combate::hud)));
        c.r[a0].d[0] = ld16((reg(c, a0)));
        c.budget -= 6;
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            c.r[ra].d[0] = ld64((sp0 + 32u));
            c.budget -= 1;
            ld128((sp0 + 16u) & ~15u, c.r[s1]);
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 4;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
        }
        st32((reg(c, s1) + partida::espera), 0u);
        c.r[v1].d[0] = ld16((reg(c, s1) + partida::paso));
        li(c, v1, reg(c, v1) + 1u);
        c.budget -= 5;
        st16((reg(c, s1) + partida::paso), static_cast<std::uint16_t>(reg(c, v1)));
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 32u));
        ld128((sp0 + 16u) & ~15u, c.r[s1]);
        ld128((sp0) & ~15u, c.r[s0]);
        c.budget -= 4;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
    }
    li(c, v1, 0u + 1u);
    c.budget -= 3;
    if (c.r[a1].d[0] == c.r[v1].d[0]) {
        li(c, v1, ld32((reg(c, s1) + partida::combate)));
        li(c, s0, ld32((reg(c, v1) + combate::escenario)));
        c.budget -= 4;
        if (c.r[s0].d[0] == 0ull) {
            c.r[ra].d[0] = ld64((sp0 + 32u));
            c.budget -= 1;
            ld128((sp0 + 16u) & ~15u, c.r[s1]);
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 4;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
        }
        li(c, t9, ld32((reg(c, s0) + 56u)));
        li(c, t9, ld32((reg(c, t9) + 120u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x002788DCu);
        c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.r[ra].d[0] = ld64((sp0 + 32u));
            c.budget -= 1;
            ld128((sp0 + 16u) & ~15u, c.r[s1]);
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 4;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
        }
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002AF2E0u, 0x002788F0u);
        c.budget -= 2;
        CALL(0x003BD470u, 0x002788F8u);
        c.r[v1].d[0] = ld16((reg(c, s1) + partida::paso));
        li(c, v1, reg(c, v1) + 1u);
        c.budget -= 4;
        st16((reg(c, s1) + partida::paso), static_cast<std::uint16_t>(reg(c, v1)));
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 32u));
        ld128((sp0 + 16u) & ~15u, c.r[s1]);
        ld128((sp0) & ~15u, c.r[s0]);
        c.budget -= 4;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    if (c.r[a1].d[0] != 0ull) {
        c.budget -= 2;
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 32u));
        ld128((sp0 + 16u) & ~15u, c.r[s1]);
        ld128((sp0) & ~15u, c.r[s0]);
        c.budget -= 4;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    CALL(0x00278B00u, 0x0027878Cu);
    c.r[s0].d[0] = 0ull + 0ull;
    c.budget -= 1;
    { bool again;
    do {
        c.r[a0].d[0] = c.r[s0].d[0] & 65535ull;
        li(c, v0, 0u + 255u);
        li(c, v1, reg(c, a0) << 3);
        li(c, v1, reg(c, v1) - reg(c, a0));
        li(c, v1, reg(c, v1) << 6);
        li(c, v1, reg(c, s1) + reg(c, v1));
        c.r[v1].d[0] = ld16((reg(c, v1) + 448u));
        c.budget -= 9;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            li(c, v0, reg(c, a0) << 2);
            li(c, v0, reg(c, s1) + reg(c, v0));
            c.budget -= 4;
            li(c, a0, ld32((reg(c, v0) + 160u))); CALL(0x002A7CD0u, 0x00278A3Cu);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002787B8u | kUnwind; return true; } goto L_002787B8; } }
        }
        c.budget -= 1;
L_002787B8:;
        li(c, v0, reg(c, s0) + 1u);
        c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[s0].sd[0] < 32ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00278790u | kUnwind; return true; } }
    } while (again); }
    c.r[v0].sd[0] = sx(0x461C0000u);
    c.r[a0].sd[0] = sx(0x3F800000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 16384ull;
    c.r[a1].sd[0] = sx(0x00510000u);
    c.r[v0].sd[0] = sx(0x469C0000u);
    li(c, a1, reg(c, a1) + 5880u);
    c.r[v0].d[0] = c.r[v0].d[0] | 16384ull;
    st32((reg(c, a1) + 40u), 0u);
    st32((reg(c, a1) + 36u), 0u);
    st8((reg(c, a1) + 32u), static_cast<std::uint8_t>(0u));
    st32((reg(c, a1) + 20u), 0u);
    st32((sp0 + 52u), reg(c, v0));
    li(c, v0, ld32((reg(c, s1) + partida::combate)));
    st32((sp0 + 64u), 0u);
    st32((sp0 + 68u), reg(c, v1));
    st32((sp0 + 72u), 0u);
    st32((sp0 + 76u), reg(c, a0));
    st32((sp0 + 60u), reg(c, a0));
    st32((reg(c, v0) + 104u), 0u);
    st32((reg(c, v0) + 100u), 0u);
    st8((reg(c, v0) + 96u), static_cast<std::uint8_t>(0u));
    st32((reg(c, v0) + 84u), 0u);
    ld128((sp0 + 64u) & ~15u, c.r[a0]);
    li(c, v0, ld32((reg(c, s1) + partida::combate)));
    st32((sp0 + 48u), 0u);
    st32((sp0 + 56u), 0u);
    ld128((sp0 + 48u) & ~15u, c.r[v1]);
    st128((reg(c, v0) + combate::camara_pelea + camara_pelea::ojo) & ~15u, c.r[a0]);
    li(c, v0, ld32((reg(c, s1) + partida::combate)));
    st128((reg(c, v0) + combate::camara_pelea + camara_pelea::objetivo) & ~15u, c.r[v1]);
    li(c, v0, ld32((reg(c, s1) + partida::combate)));
    c.budget -= 33;
    li(c, a0, reg(c, v0) + combate::camara_pelea); CALL(0x002897B0u, 0x00278850u);
    li(c, s0, ld32((reg(c, s1) + partida::combate)));
    li(c, a0, ld32((reg(c, s0) + 112u)));
    c.budget -= 4;
    if (c.r[a0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x00470000u);
        c.budget -= 3;
        c.f[12] = ld32((reg(c, v0) + 8u)); CALL(0x0015E490u, 0x0027886Cu);
    }
    li(c, a0, ld32((reg(c, s0) + 124u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x00470000u);
        c.budget -= 3;
        c.f[12] = ld32((reg(c, v0) + 8u)); CALL(0x0015E490u, 0x00278884u);
    }
    li(c, a0, ld32((reg(c, s1) + partida::tipo_partida)));
    li(c, v1, 0u + 3u);
    c.budget -= 4;
    { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00278A48; } }
    li(c, a0, ld32((reg(c, s1) + partida::tipo_partida)));
    c.budget -= 1;
L_00278898:;
    li(c, v1, 0u + 3u);
    c.budget -= 3;
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        c.r[v1].d[0] = ld16((reg(c, s1) + partida::paso));
        li(c, v1, reg(c, v1) + 1u);
        c.budget -= 4;
        st16((reg(c, s1) + partida::paso), static_cast<std::uint16_t>(reg(c, v1)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00278A24u | kUnwind; return true; }
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 32u));
        ld128((sp0 + 16u) & ~15u, c.r[s1]);
        ld128((sp0) & ~15u, c.r[s0]);
        c.budget -= 4;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
    }
    li(c, v1, 0u + 5u);
    c.budget -= 3;
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        c.r[v1].d[0] = ld16((reg(c, s1) + partida::paso));
        li(c, v1, reg(c, v1) + 1u);
        c.budget -= 4;
        st16((reg(c, s1) + partida::paso), static_cast<std::uint16_t>(reg(c, v1)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00278A24u | kUnwind; return true; }
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 32u));
        ld128((sp0 + 16u) & ~15u, c.r[s1]);
        ld128((sp0) & ~15u, c.r[s0]);
        c.budget -= 4;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
    }
    li(c, v1, 0u + 2u);
    c.budget -= 3;
    st16((reg(c, s1) + partida::paso), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
L_00278948:;
    c.f[2] = ld32((reg(c, s1) + partida::espera));
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[1] = reg(c, v1);
    c.r[v1].sd[0] = sx(0x40000000u);
    c.f[0] = reg(c, v1);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 10;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s1) + partida::espera), c.f[1]);
        if (t) {
            c.r[ra].d[0] = ld64((sp0 + 32u));
            c.budget -= 1;
            ld128((sp0 + 16u) & ~15u, c.r[s1]);
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 4;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
        }
    }
    li(c, v0, ld32((reg(c, s1) + partida::combate)));
    li(c, s0, ld32((reg(c, v0) + combate::escenario)));
    c.budget -= 4;
    if (c.r[s0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, ld32((reg(c, s0) + 288u))); CALL(0x00100400u, 0x00278988u);
        st32((reg(c, s0) + 288u), 0u);
        c.budget -= 1;
    }
    li(c, v0, 0u + 2u);
    st32((reg(c, s1) + 60u), reg(c, v0));
    li(c, a1, ld32((reg(c, s1) + partida::combate)));
    c.budget -= 5;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x00137320u, 0x002789A0u);
    c.r[v1].d[0] = ld16((reg(c, s1) + partida::paso));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    st16((reg(c, s1) + partida::paso), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
L_002789B0:;
    li(c, a1, ld32((reg(c, s1) + partida::combate)));
    li(c, v1, 0u + 1u);
    c.r[a1].d[0] = ld16((reg(c, a1)));
    c.budget -= 5;
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        c.r[ra].d[0] = ld64((sp0 + 32u));
        c.budget -= 1;
        ld128((sp0 + 16u) & ~15u, c.r[s1]);
        ld128((sp0) & ~15u, c.r[s0]);
        c.budget -= 4;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
    }
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 80u)));
    c.budget -= 4;
    VCALL(0x002789D4u);
    li(c, a0, ld32((reg(c, s1) + 14824u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, a0) + 56u)));
        li(c, t9, ld32((reg(c, t9) + 100u)));
        c.budget -= 4;
        VCALL(0x002789F0u);
    }
    li(c, a0, ld32((reg(c, s1) + 14828u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, a0) + 56u)));
        li(c, t9, ld32((reg(c, t9) + 100u)));
        c.budget -= 4;
        VCALL(0x00278A0Cu);
    }
    li(c, v0, 0u + 4u);
    st16((reg(c, s1)), static_cast<std::uint16_t>(reg(c, v0)));
    st16((reg(c, s1) + partida::paso), static_cast<std::uint16_t>(0u));
    st8((reg(c, s1) + 435u), static_cast<std::uint8_t>(0u));
    c.budget -= 6;
    li(c, a0, ld32((reg(c, s1) + partida::combate))); CALL(0x00280420u, 0x00278A24u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
L_00278A48:;
    c.budget -= 2;
    li(c, a0, 0u + 84u); CALL(0x00100590u, 0x00278A50u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x003534C0u, 0x00278A60u);
        }
    }
    li(c, a0, 0u + 80u);
    c.budget -= 3;
    st32((reg(c, s1) + 14824u), reg(c, s0)); CALL(0x00100590u, 0x00278A6Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x003530E0u, 0x00278A7Cu);
        }
    }
    st32((reg(c, s1) + 14828u), reg(c, s0));
    li(c, v0, ld32((reg(c, s1) + partida::combate)));
    li(c, a0, ld32((reg(c, s1) + 14828u)));
    li(c, s0, ld32((reg(c, v0) + 1152u)));
    c.budget -= 6;
    c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00353090u, 0x00278A94u);
    li(c, a0, ld32((reg(c, s1) + 14824u)));
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00353470u, 0x00278AA0u);
    li(c, v0, ld32((reg(c, s1) + 14828u)));
    c.r[v1].sd[0] = sx(0x4B7F0000u);
    c.r[v1].d[0] = c.r[v1].d[0] | 65535ull;
    st32((reg(c, v0) + 60u), reg(c, v1));
    li(c, v0, ld32((reg(c, s1) + 14824u)));
    st32((reg(c, v0) + 60u), reg(c, v1));
    li(c, a1, ld32((reg(c, s1) + 14824u)));
    c.budget -= 9;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x00137320u, 0x00278AC4u);
    li(c, a1, ld32((reg(c, s1) + 14828u)));
    c.budget -= 3;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x00137320u, 0x00278AD0u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, a0, ld32((reg(c, s1) + partida::tipo_partida)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00278898u | kUnwind; return true; } goto L_00278898; } }
}

// FUN_0027A860: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_0027A860(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 16u); sp0 = reg(c, sp);
    li(c, v1, 0u + 1u);
    st16((reg(c, a0)), static_cast<std::uint16_t>(reg(c, v1)));
    st32((sp0), 0u);
    st32((sp0 + 4u), 0u);
    st32((sp0 + 8u), 0u);
    st32((sp0 + 12u), 0u);
    ld128((sp0) & ~15u, c.r[v1]);
    st16((reg(c, a0) + 2u), static_cast<std::uint16_t>(0u));
    st128((reg(c, a0) + 16u) & ~15u, c.r[v1]);
    st32((reg(c, a0) + 32u), 0u);
    st32((reg(c, a0) + 36u), 0u);
    st32((reg(c, a0) + 40u), 0u);
    st32((reg(c, a0) + 44u), 0u);
    c.budget -= 16;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 16u);  c.pc = to; return true; }
}

// FUN_0027B290: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_0027B290(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    c.f[5] = ld32((reg(c, a1)));
    c.r[t6].d[0] = ld16((reg(c, a1) + 20u));
    c.f[4] = ld32((reg(c, a1) + 4u));
    c.r[t5].d[0] = ld16((reg(c, a1) + 22u));
    c.f[3] = ld32((reg(c, a1) + 8u));
    c.r[t4].d[0] = ld16((reg(c, a1) + 24u));
    c.f[1] = ld32((reg(c, a1) + 12u));
    ld128((reg(c, a1) + 32u) & ~15u, c.r[t3]);
    c.f[0] = ld32((reg(c, a1) + 16u));
    c.r[t2].d[0] = ld16((reg(c, a1) + 56u));
    c.f[2] = ld32((reg(c, a1) + 48u));
    c.r[t1].d[0] = ld16((reg(c, a1) + 58u));
    st32((reg(c, a0)), c.f[5]);
    c.r[t0].d[0] = ld16((reg(c, a1) + 60u));
    st32((reg(c, a0) + 4u), c.f[4]);
    c.r[a3].d[0] = ld16((reg(c, a1) + 68u));
    st32((reg(c, a0) + 8u), c.f[3]);
    c.r[a2].d[0] = ld8((reg(c, a1) + 70u));
    st32((reg(c, a0) + 12u), c.f[1]);
    c.r[v1].d[0] = ld8((reg(c, a1) + 71u));
    st32((reg(c, a0) + 16u), c.f[0]);
    c.r[v0].d[0] = c.r[a0].d[0] + 0ull;
    st16((reg(c, a0) + 20u), static_cast<std::uint16_t>(reg(c, t6)));
    c.f[1] = ld32((reg(c, a1) + 52u));
    st16((reg(c, a0) + 22u), static_cast<std::uint16_t>(reg(c, t5)));
    c.f[0] = ld32((reg(c, a1) + 64u));
    st16((reg(c, a0) + 24u), static_cast<std::uint16_t>(reg(c, t4)));
    st128((reg(c, a0) + 32u) & ~15u, c.r[t3]);
    st32((reg(c, a0) + 48u), c.f[2]);
    st32((reg(c, a0) + 52u), c.f[1]);
    st16((reg(c, a0) + 56u), static_cast<std::uint16_t>(reg(c, t2)));
    st16((reg(c, a0) + 58u), static_cast<std::uint16_t>(reg(c, t1)));
    st16((reg(c, a0) + 60u), static_cast<std::uint16_t>(reg(c, t0)));
    st32((reg(c, a0) + 64u), c.f[0]);
    st16((reg(c, a0) + 68u), static_cast<std::uint16_t>(reg(c, a3)));
    st8((reg(c, a0) + 70u), static_cast<std::uint8_t>(reg(c, a2)));
    c.budget -= 38;
    { const std::uint32_t to = reg(c, ra); st8((reg(c, a0) + 71u), static_cast<std::uint8_t>(reg(c, v1)));  c.pc = to; return true; }
}

// FUN_0027B7C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1524E0, 2A3B70, 2A6550, 2A6AA0. Evidencia: traduccion. Confianza: baja.
bool vec_func_0027B7C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0] + 0ull;
    c.r[s0].d[0] = c.r[a2].d[0] + 0ull;
    ld128((reg(c, s2) + 16u) & ~15u, c.r[a0]);
    li(c, a2, ld32((reg(c, a1) + 80u)));
    ld128((reg(c, s2) + 32u) & ~15u, c.r[v1]);
    ld128((reg(c, s2) + 48u) & ~15u, c.r[v0]);
    ld128((reg(c, s2)) & ~15u, c.r[a1]);
    st128((reg(c, a2)) & ~15u, c.r[a1]);
    st128((reg(c, a2) + 16u) & ~15u, c.r[a0]);
    st128((reg(c, a2) + 32u) & ~15u, c.r[v1]);
    c.budget -= 18;
    { const bool t = c.r[s0].d[0] != 0ull; st128((reg(c, a2) + 48u) & ~15u, c.r[v0]);
        if (t) {
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 3;
            st32((reg(c, s1) + 16832u), 0u); CALL(0x002A6550u, 0x0027B874u);
            c.budget -= 2;
            st8((reg(c, s1) + 1764u), static_cast<std::uint8_t>(0u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0027B80Cu | kUnwind; return true; }
        } else {
            st8((reg(c, s1) + 1764u), static_cast<std::uint8_t>(0u));
            c.budget -= 1;
        }
    }
    c.r[v0].d[0] = 0ull | 65535ull;
    st16((reg(c, s1) + 1736u), static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 4;
    li(c, a0, reg(c, s1) + 896u); CALL(0x001524E0u, 0x0027B81Cu);
    c.r[a1].d[0] = ld16((reg(c, s2) + 64u));
    c.f[12] = 0u;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 5;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A6AA0u, 0x0027B830u);
    li(c, v1, ld32((reg(c, s1) + 924u)));
    c.r[v1].d[0] = ld16((reg(c, v1) + 16u));
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == 0ull; c.f[0] = ld32((reg(c, s2) + 68u));
        if (!t) {
            li(c, v1, ld32((reg(c, s1) + 960u)));
            c.budget -= 3;
            if (c.r[v1].d[0] != 0ull) {
                st32((reg(c, v1) + 28u), c.f[0]);
                c.budget -= 1;
            }
        }
    }
    c.r[a0].d[0] = ld8((reg(c, s2) + 72u));
    li(c, v1, ld32((reg(c, s1) + 960u)));
    c.budget -= 4;
    { const bool t = c.r[s0].d[0] != 0ull; st8((reg(c, v1) + 42u), static_cast<std::uint8_t>(reg(c, a0)));
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x002A3B70u, 0x0027B884u);
            c.budget -= 2;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0027B860u | kUnwind; return true; }
        }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
}

// FUN_0027B8A0: copia la Mat4 del objeto en +80 de a1 a a0 (+0..+48), +64 = u16 de +1736, +68 = float del objeto +960 (+28)
// si hay y el objeto +924 tiene u16 +16 != 0 (si no 0), +72 = byte +42 del objeto +960. Confianza: baja.
bool object_snapshot_mat4_and_flags(Cpu &c, std::uint32_t) {
    li(c, t0, ld32(reg(c, a1) + 80u));
    c.f[0] = 0u;
    c.r[a2].d[0] = ld16(reg(c, a1) + 1736u);
    li(c, v1, ld32(reg(c, a1) + 924u));
    for (unsigned i = 0; i < 4; ++i) {
        ld128((reg(c, t0) + 16u * i) & ~15u, c.r[a3]);
        st128((reg(c, a0) + 16u * i) & ~15u, c.r[a3]);
    }
    st16(reg(c, a0) + 64u, static_cast<std::uint16_t>(reg(c, a2)));
    c.r[v1].d[0] = ld16(reg(c, v1) + 16u);
    c.budget -= 16;
    if (c.r[v1].d[0] != 0ull) {
        li(c, v1, ld32(reg(c, a1) + 960u));
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.f[0] = ld32(reg(c, v1) + 28u);
            c.budget -= 1;
        }
    }
    li(c, v1, ld32(reg(c, a1) + 960u));
    st32(reg(c, a0) + 68u, c.f[0]);
    c.r[v1].d[0] = ld8(reg(c, v1) + 42u);
    c.budget -= 5;
    const std::uint32_t back = reg(c, ra);
    st8(reg(c, a0) + 72u, static_cast<std::uint8_t>(reg(c, v1)));
    c.pc = back;
    return true;
}

// FUN_0027B9C0: sobre el objeto *(*(a0 + 128)): pone (1, 1, 1, 1) en +48, copia +48 a +32, +0 = 0, +16 = (1, 1, 1, 0),
// +4 = f12; llama a FUN_001363C0 y a un metodo virtual del objeto +128 con a1 = resultado + 672 (si hay). Confianza: baja.
bool object_reset_child_and_notify(Cpu &c, std::uint32_t depth) {
    enter(c, 64, 16);
    li(c, v0, 0x3F800000u);
    save(c, s0, 0);
    li(c, v1, ld32(reg(c, a0) + 128u));
    move(c, s0, a0);
    const std::uint32_t t = reg(c, sp);
    st32(t + 48u, reg(c, v0));
    st32(t + 52u, reg(c, v0));
    st32(t + 56u, reg(c, v0));
    st32(t + 60u, reg(c, v0));
    ld128((t + 48u) & ~15u, c.r[a1]);
    li(c, v1, ld32(reg(c, v1)));
    st32(t + 44u, 0u);
    st32(t + 32u, reg(c, v0));
    st32(t + 36u, reg(c, v0));
    st32(t + 40u, reg(c, v0));
    ld128((t + 32u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 48u) & ~15u, c.r[a1]);
    li(c, v1, ld32(reg(c, a0) + 128u));
    li(c, a1, ld32(reg(c, v1)));
    ld128((reg(c, a1) + 48u) & ~15u, c.r[v1]);
    st128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
    st32(reg(c, a1), 0u);
    st128((reg(c, a1) + 16u) & ~15u, c.r[v0]);
    li(c, v0, ld32(reg(c, a0) + 128u));
    li(c, v0, ld32(reg(c, v0)));
    c.budget -= 28;
    st32(reg(c, v0) + 4u, c.f[12]);
    CALL(0x001363C0u, 0x0027BA30u);
    li(c, a1, ld32(reg(c, v0) + 8u));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    li(c, a0, ld32(reg(c, s0) + 128u));
    li(c, t9, ld32(reg(c, a0) + 12u));
    li(c, t9, ld32(reg(c, t9) + 16u));
    c.budget -= 5;
    if (!jalv(c, 0x0027BA54u, depth)) return true;
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 4;
    return leave(c, 64);
}

// FUN_0027BA70: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 13EF70, 28A510, 28F6B0, 2991C0, 299280, 323E30; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0027BA70(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
    st64((sp0 + 176u), c.r[ra].d[0]);
    li(c, v0, reg(c, v1) << 5);
    st128((sp0 + 160u) & ~15u, c.r[s8]);
    li(c, v0, reg(c, v0) + reg(c, v1));
    st128((sp0 + 144u) & ~15u, c.r[s7]);
    li(c, v0, reg(c, v0) << 2);
    st128((sp0 + 128u) & ~15u, c.r[s6]);
    li(c, v0, reg(c, a0) + reg(c, v0));
    st128((sp0 + 112u) & ~15u, c.r[s5]);
    li(c, s6, sp0 + 212u);
    st128((sp0 + 96u) & ~15u, c.r[s4]);
    c.r[s5].d[0] = c.r[t0].d[0] & 255ull;
    st128((sp0 + 80u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0 + 64u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a3].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = 0ull + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s0]);
    li(c, s7, sp0 + 216u);
    st32((sp0 + 20u), c.f[25]);
    li(c, s8, sp0 + 220u);
    st32((sp0 + 16u), c.f[24]);
    li(c, s0, reg(c, v0) + 276u);
    st32((sp0 + 12u), c.f[23]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    c.f[25] = c.f[12];
    c.f[24] = c.f[13];
    c.f[23] = c.f[14];
    c.f[22] = c.f[15];
    c.f[21] = c.f[16];
    c.f[20] = c.f[17];
    c.budget -= 36;
    { bool again;
    do {
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 3;
        c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0028A510u, 0x0027BB0Cu);
        c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 3;
        if (c.r[s1].d[0] != 0ull) {
            c.budget -= 2;
            if (c.r[s1].d[0] != c.r[s3].d[0]) {
                li(c, t9, ld32((reg(c, s1) + luchador::tabla_virtual)));
                li(c, t9, ld32((reg(c, t9) + 92u)));
                c.budget -= 4;
                c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0027BB30u);
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    li(c, v0, ld32((reg(c, s1) + luchador::puntero_nodo)));
                    c.r[v1].sd[0] = sx(0x3F800000u);
                    st32((sp0 + 208u), 0u);
                    c.f[3] = ld32((reg(c, s4) + 4u));
                    st32((reg(c, s6)), 0u);
                    c.f[5] = ld32((reg(c, s4) + 8u));
                    st32((reg(c, s7)), 0u);
                    c.f[1] = ld32((reg(c, s4)));
                    st32((reg(c, s8)), reg(c, v1));
                    li(c, a0, sp0 + 192u);
                    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
                    st128((sp0 + 208u) & ~15u, c.r[v0]);
                    c.f[2] = ld32((reg(c, s6)));
                    li(c, v0, sp0 + 204u);
                    c.f[4] = ld32((reg(c, s7)));
                    st32((reg(c, v0)), reg(c, v1));
                    c.f[0] = ld32((sp0 + 208u));
                    li(c, v0, sp0 + 196u);
                    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                    st32((reg(c, v0)), c.f[2]);
                    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
                    li(c, v0, sp0 + 200u);
                    st32((sp0 + 192u), c.f[0]);
                    c.budget -= 26;
                    st32((reg(c, v0)), c.f[4]); CALL(0x00323E30u, 0x0027BBA0u);
                    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[25]));
                    c.budget -= 3;
                    if (!(!(c.fcr31 & kFpuCondition))) {
                        c.r[a0].d[0] = ld16((reg(c, gp) - 30780u));
                        c.r[v1].d[0] = ld16((reg(c, s1) + luchador::estado_accion));
                        c.budget -= 4;
                        if (c.r[a0].d[0] != c.r[v1].d[0]) {
                            li(c, t9, ld32((reg(c, s1) + luchador::tabla_virtual)));
                            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                            c.f[12] = c.f[24];
                            li(c, t9, ld32((reg(c, t9) + 396u)));
                            c.budget -= 6;
                            c.r[a1].d[0] = 0ull + 0ull; VCALL(0x0027BBD4u);
                            st8((reg(c, s1) + 17688u), static_cast<std::uint8_t>(0u));
                            c.f[1] = 0u;
                            st32((reg(c, s1) + 16864u), 0u);
                            st32((reg(c, s1) + 16932u), c.f[21]);
                            c.budget -= 6;
                            { const bool t = c.r[s5].d[0] == 0ull; st32((reg(c, s1) + 16936u), c.f[20]);
                                if (t) {
                                    c.budget -= 2;
                                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x00299280u, 0x0027BC5Cu);
                                    c.budget -= 2;
                                    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027BC18u | kUnwind; return true; } goto L_0027BC18; } }
                                }
                            }
                            c.f[0] = ld32((reg(c, s1) + luchador::tiempo_invulnerable));
                            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
                            c.budget -= 4;
                            { const bool t = !(c.fcr31 & kFpuCondition); li(c, v0, 0u + 1u);
                                if (!t) {
                                    c.r[v0].d[0] = 0ull + 0ull;
                                    c.budget -= 1;
                                }
                            }
                            c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                            c.budget -= 3;
                            if (c.r[v0].d[0] == 0ull) {
                                c.budget -= 2;
                                c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x002991C0u, 0x0027BC14u);
                                c.budget -= 1;
                            }
L_0027BC18:;
                            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                            c.f[12] = c.f[23];
                            c.budget -= 4;
                            c.f[13] = c.f[22]; CALL(0x0013EF70u, 0x0027BC28u);
                            c.budget -= 2;
                            li(c, a0, reg(c, s1) + 15104u); CALL(0x0028F6B0u, 0x0027BC30u);
                            li(c, v1, 0u + 1u);
                            st8((reg(c, s1) + 15108u), static_cast<std::uint8_t>(reg(c, v1)));
                            c.budget -= 2;
                        }
                    }
                }
            }
        }
        li(c, v1, reg(c, s2) + 1u);
        c.r[s2].d[0] = c.r[v1].d[0] & 65535ull;
        c.r[v1].d[0] = c.r[s2].sd[0] < 16ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v1].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027BB00u | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 176u));
    ld128((sp0 + 160u) & ~15u, c.r[s8]);
    c.f[25] = ld32((sp0 + 20u));
    ld128((sp0 + 144u) & ~15u, c.r[s7]);
    c.f[24] = ld32((sp0 + 16u));
    ld128((sp0 + 128u) & ~15u, c.r[s6]);
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 112u) & ~15u, c.r[s5]);
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 96u) & ~15u, c.r[s4]);
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 80u) & ~15u, c.r[s3]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 64u) & ~15u, c.r[s2]);
    ld128((sp0 + 48u) & ~15u, c.r[s1]);
    ld128((sp0 + 32u) & ~15u, c.r[s0]);
    c.budget -= 18;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
}

// FUN_0027C070: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 135C90, 1363C0, 13B180, 153FE0, 154110, 154200, 154CD0, 154D40, 1CE8B0, 1CEAA0, 1CF210, 1CF330, 1CF3B0, 1CF5B0, 25CB70, 281200, 292140, 2921C0, 331E70, 3322B0; 9 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool battle_phase_event_script_0027C070(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 192u); sp0 = reg(c, sp);
    st64((sp0 + 80u), c.r[ra].d[0]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    c.budget -= 9;
    st128((sp0) & ~15u, c.r[s0]); CALL(0x00281200u, 0x0027C094u);
    c.r[a0].d[0] = ld16((reg(c, s2) + 60u));
    li(c, v1, 0u + 13u);
    c.budget -= 4;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 0u + 12u);
        c.budget -= 3;
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            c.budget -= 2;
            li(c, a0, ld32((reg(c, s2) + 1156u))); CALL(0x002921C0u, 0x0027C470u);
            li(c, a0, ld32((reg(c, s2) + 2256u)));
            li(c, t9, ld32((reg(c, a0) + 768u)));
            li(c, t9, ld32((reg(c, t9) + 376u)));
            c.budget -= 5;
            VCALL(0x0027C484u);
            c.r[v1].d[0] = ld16((reg(c, s2) + 60u));
            li(c, v1, reg(c, v1) + 1u);
            c.budget -= 4;
            st16((reg(c, s2) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
        } else {
            li(c, v1, 0u + 11u);
            c.budget -= 3;
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                li(c, v1, 0u + 10u);
                c.budget -= 3;
                if (c.r[a0].d[0] != c.r[v1].d[0]) {
                    li(c, v1, 0u + 1u);
                    c.budget -= 3;
                    if (c.r[a0].d[0] != c.r[v1].d[0]) {
                        c.budget -= 2;
                        if (c.r[a0].d[0] != 0ull) {
                            c.budget -= 2;
                        } else {
                            c.budget -= 2;
                            li(c, a0, 0u + 20u); CALL(0x00100590u, 0x0027C0ECu);
                            c.budget -= 2;
                            { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                                if (!t) {
                                    c.budget -= 2;
                                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00154D40u, 0x0027C0FCu);
                                }
                            }
                            st32((reg(c, s2) + 2248u), reg(c, s0));
                            c.r[v0].sd[0] = sx(0x00470000u);
                            li(c, a0, ld32((reg(c, s2) + 2248u)));
                            li(c, v0, reg(c, v0) - 3472u);
                            c.r[v1].d[0] = ld16((reg(c, s2) + 2242u));
                            li(c, t9, ld32((reg(c, a0) + 16u)));
                            li(c, v1, reg(c, v1) << 2);
                            li(c, v0, reg(c, v0) + reg(c, v1));
                            li(c, t9, ld32((reg(c, t9) + 12u)));
                            c.budget -= 11;
                            li(c, a1, ld32((reg(c, v0)))); VCALL(0x0027C128u);
                            li(c, a0, ld32((reg(c, s2) + 2248u)));
                            li(c, t9, ld32((reg(c, a0) + 16u)));
                            li(c, t9, ld32((reg(c, t9) + 32u)));
                            c.budget -= 5;
                            VCALL(0x0027C13Cu);
                            c.budget -= 2;
                            c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00100480u, 0x0027C144u);
                            st32((reg(c, s2) + 2252u), reg(c, v0));
                            c.r[a2].d[0] = 0ull + 0ull;
                            li(c, a0, ld32((reg(c, s2) + 2248u)));
                            li(c, a1, ld32((reg(c, s2) + 2252u)));
                            li(c, t9, ld32((reg(c, a0) + 16u)));
                            li(c, t9, ld32((reg(c, t9) + 20u)));
                            c.budget -= 8;
                            c.r[a3].d[0] = 0ull + 0ull; VCALL(0x0027C164u);
                            c.budget -= 2;
                            li(c, a0, ld32((reg(c, s2) + 1156u))); CALL(0x00292140u, 0x0027C16Cu);
                            c.r[v1].d[0] = ld16((reg(c, s2) + 60u));
                            li(c, v1, reg(c, v1) + 1u);
                            c.budget -= 4;
                            st16((reg(c, s2) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
                        }
                    } else {
                        li(c, a0, ld32((reg(c, s2) + 2248u)));
                        li(c, t9, ld32((reg(c, a0) + 16u)));
                        li(c, t9, ld32((reg(c, t9) + 24u)));
                        c.budget -= 5;
                        VCALL(0x0027C190u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            c.r[ra].d[0] = ld64((sp0 + 80u));
                            c.budget -= 1;
                            ld128((sp0 + 64u) & ~15u, c.r[s4]);
                            ld128((sp0 + 48u) & ~15u, c.r[s3]);
                            ld128((sp0 + 32u) & ~15u, c.r[s2]);
                            ld128((sp0 + 16u) & ~15u, c.r[s1]);
                            ld128((sp0) & ~15u, c.r[s0]);
                            c.budget -= 7;
                            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 192u);  c.pc = to; return true; }
                        }
                        li(c, a0, ld32((reg(c, s2) + 2248u)));
                        c.budget -= 3;
                        if (c.r[a0].d[0] != 0ull) {
                            li(c, t9, ld32((reg(c, a0) + 16u)));
                            li(c, t9, ld32((reg(c, t9) + 8u)));
                            c.budget -= 4;
                            li(c, a1, 0u + 1u); VCALL(0x0027C1B4u);
                        }
                        li(c, a0, 0u + 4u);
                        c.budget -= 3;
                        st32((reg(c, s2) + 2248u), 0u); CALL(0x00100590u, 0x0027C1C0u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            li(c, v1, ld32((reg(c, s2) + 2252u)));
                            c.budget -= 3;
                            st32((reg(c, v0)), reg(c, v1));
                            if (c.budget < 0 && preempt(c)) { c.pc = 0x0027C1C8u | kUnwind; return true; }
                        }
                        st32((reg(c, s2) + 2260u), reg(c, v0));
                        c.budget -= 3;
                        li(c, a0, 0u + 976u); CALL(0x00100590u, 0x0027C1D4u);
                        c.budget -= 2;
                        { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                            if (!t) {
                                c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                                c.budget -= 3;
                                li(c, a1, 0u + 1u); CALL(0x003322B0u, 0x0027C1E8u);
                            }
                        }
                        st32((reg(c, s2) + 2256u), reg(c, s0));
                        c.r[v0].sd[0] = sx(0x00480000u);
                        ld128((reg(c, v0) - 28336u) & ~15u, c.r[v1]);
                        c.r[a0].sd[0] = sx(0x3F800000u);
                        c.f[2] = ld32((reg(c, gp) - 30788u));
                        st32((sp0 + 160u), 0u);
                        st32((sp0 + 164u), 0u);
                        li(c, a1, sp0 + 168u);
                        st32((sp0 + 172u), reg(c, a0));
                        st32((sp0 + 156u), reg(c, a0));
                        st32((sp0 + 144u), 0u);
                        c.r[v0].sd[0] = sx(0x00480000u);
                        st128((sp0 + 160u) & ~15u, c.r[v1]);
                        c.f[1] = ld32((reg(c, v0) - 28376u));
                        st32((sp0 + 148u), 0u);
                        st32((reg(c, a1)), c.f[2]);
                        st32((sp0 + 152u), 0u);
                        c.r[v0].sd[0] = sx(0x00480000u);
                        c.f[0] = ld32((reg(c, v0) - 28372u));
                        st32((sp0 + 176u), c.f[1]);
                        ld128((sp0 + 160u) & ~15u, c.r[v0]);
                        st32((sp0 + 180u), c.f[0]);
                        c.budget -= 24;
                        st128((sp0 + 144u) & ~15u, c.r[v0]); CALL(0x001363C0u, 0x0027C248u);
                        li(c, s1, ld32((reg(c, v0))));
                        c.r[s4].d[0] = ld16((reg(c, gp) - 28960u));
                        li(c, s3, ld32((reg(c, s2) + 2260u)));
                        c.budget -= 5;
                        li(c, a0, sp0 + 96u); CALL(0x00154D40u, 0x0027C25Cu);
                        c.r[v0].sd[0] = sx(0x004C0000u);
                        li(c, s0, sp0 + 112u);
                        li(c, v0, reg(c, v0) - 22960u);
                        st32((sp0 + 116u), 0u);
                        st32((sp0 + 120u), 0u);
                        st32((reg(c, s0)), reg(c, v0));
                        st32((sp0 + 124u), 0u);
                        st16((sp0 + 128u), static_cast<std::uint16_t>(0u));
                        st16((sp0 + 130u), static_cast<std::uint16_t>(0u));
                        li(c, a1, ld32((reg(c, s3))));
                        c.budget -= 12;
                        li(c, a0, sp0 + 96u); CALL(0x00153FE0u, 0x0027C28Cu);
                        li(c, a1, ld32((sp0 + 116u)));
                        c.r[v0].d[0] = c.r[s4].d[0] & 65535ull;
                        li(c, a2, reg(c, v0) << 2);
                        li(c, v1, ld32((sp0 + 120u)));
                        c.r[v0].sd[0] = sx(0x004C0000u);
                        li(c, a0, sp0 + 96u);
                        li(c, v0, reg(c, v0) - 22960u);
                        li(c, a1, reg(c, a1) + reg(c, a2));
                        li(c, a1, ld32((reg(c, a1))));
                        st32((reg(c, s0)), reg(c, v0));
                        c.budget -= 12;
                        li(c, s0, reg(c, v1) + reg(c, a1)); CALL(0x00154110u, 0x0027C2BCu);
                        li(c, a0, sp0 + 96u);
                        c.budget -= 3;
                        c.r[a1].d[0] = 0ull + 0ull; CALL(0x00154CD0u, 0x0027C2C8u);
                        c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                        c.budget -= 3;
                        li(c, a1, 0u + 1u); CALL(0x0025CB70u, 0x0027C2D4u);
                        li(c, a0, ld32((reg(c, s2) + 2256u)));
                        c.r[t0].d[0] = c.r[v0].d[0] + 0ull;
                        li(c, t2, ld32((reg(c, s2) + 1152u)));
                        c.r[t1].d[0] = c.r[s0].d[0] + 0ull;
                        li(c, a1, sp0 + 144u);
                        li(c, a2, sp0 + 176u);
                        c.budget -= 8;
                        li(c, a3, 0u + 1u); CALL(0x00331E70u, 0x0027C2F4u);
                        li(c, a0, ld32((reg(c, s2) + 2256u)));
                        li(c, t9, ld32((reg(c, a0) + 768u)));
                        li(c, t9, ld32((reg(c, t9) + 180u)));
                        c.budget -= 5;
                        c.r[a1].d[0] = 0ull + 0ull; VCALL(0x0027C308u);
                        li(c, v1, 0u + 10u);
                        c.budget -= 3;
                        st16((reg(c, s2) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
                    }
                } else {
                    c.budget -= 2;
                    c.r[s0].d[0] = ld16((reg(c, gp) - 28964u)); CALL(0x001363C0u, 0x0027C31Cu);
                    c.budget -= 2;
                    CALL(0x001363C0u, 0x0027C324u);
                    c.r[a2].d[0] = c.r[s0].d[0] + 0ull;
                    c.r[v1].d[0] = ld16((reg(c, s2) + 2242u));
                    li(c, s0, ld32((reg(c, v0) + juego::reproductor_flujos)));
                    c.r[a1].sd[0] = sx(0x00470000u);
                    li(c, v1, reg(c, v1) << 2);
                    c.r[v0].sd[0] = sx(0x00480000u);
                    li(c, v0, reg(c, v0) - 28256u);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, a0, ld32((reg(c, v0))));
                    c.budget -= 11;
                    li(c, a1, reg(c, a1) - 3360u); CALL(0x00154200u, 0x0027C350u);
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                    c.budget -= 3;
                    c.r[a1].d[0] = c.r[v0].d[0] + 0ull; CALL(0x001CEAA0u, 0x0027C35Cu);
                    st32((reg(c, s2) + 2204u), reg(c, v0));
                    c.budget -= 3;
                    li(c, s1, ld32((reg(c, s2) + 2204u))); CALL(0x001363C0u, 0x0027C368u);
                    c.budget -= 2;
                    CALL(0x001363C0u, 0x0027C370u);
                    c.budget -= 2;
                    { const bool t = c.r[s1].sd[0] < 0; li(c, s0, ld32((reg(c, v0) + juego::reproductor_flujos)));
                        if (!t) {
                            c.r[v0].sd[0] = sx(0x3F800000u);
                            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                            c.f[12] = reg(c, v0);
                            c.budget -= 5;
                            c.r[a1].d[0] = c.r[s1].d[0] + 0ull; CALL(0x001CE8B0u, 0x0027C38Cu);
                            li(c, v0, ld32((reg(c, s0) + 4u)));
                            li(c, v1, reg(c, s1) << 2);
                            li(c, v1, reg(c, v1) + reg(c, s1));
                            c.r[a1].d[0] = 0ull + 0ull;
                            li(c, v1, reg(c, v1) << 3);
                            c.f[12] = 0u;
                            c.budget -= 8;
                            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF5B0u, 0x0027C3ACu);
                        }
                    }
                    c.budget -= 2;
                    CALL(0x001363C0u, 0x0027C3B4u);
                    li(c, a1, ld32((reg(c, v0) + 8u)));
                    c.budget -= 3;
                    if (c.r[a1].d[0] != 0ull) {
                        li(c, a1, reg(c, a1) + 672u);
                        c.budget -= 1;
                    }
                    li(c, a0, ld32((reg(c, s2) + 2256u)));
                    li(c, t9, ld32((reg(c, a0) + 768u)));
                    li(c, t9, ld32((reg(c, t9) + 372u)));
                    c.budget -= 5;
                    VCALL(0x0027C3D8u);
                    c.r[v1].d[0] = ld16((reg(c, s2) + 60u));
                    li(c, v1, reg(c, v1) + 1u);
                    c.budget -= 4;
                    st16((reg(c, s2) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
                }
            } else {
                c.budget -= 2;
                CALL(0x00135C90u, 0x0027C3F0u);
                c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
                c.budget -= 3;
                c.r[a1].d[0] = 0ull + 0ull; CALL(0x0013B180u, 0x0027C3FCu);
                c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[v0].d[0] = c.r[v0].d[0] & 16384ull;
                c.budget -= 4;
                { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0027C524; } }
                c.budget -= 2;
                CALL(0x001363C0u, 0x0027C414u);
                c.budget -= 2;
                CALL(0x001363C0u, 0x0027C41Cu);
                li(c, a0, ld32((reg(c, s2) + 2204u)));
                c.budget -= 3;
                { const bool t = c.r[a0].sd[0] < 0; li(c, v1, ld32((reg(c, v0) + juego::reproductor_flujos)));
                    if (!t) {
                        li(c, v0, ld32((reg(c, v1) + 4u)));
                        li(c, v1, reg(c, a0) << 2);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, v1, reg(c, v1) << 3);
                        c.budget -= 6;
                        li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF330u, 0x0027C440u);
                        c.budget -= 2;
                        c.r[v1].d[0] = c.r[v0].d[0] + 0ull;
                    } else {
                        c.r[v1].d[0] = 0ull + 0ull;
                        c.budget -= 1;
                    }
                }
                c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
                c.budget -= 3;
                if (c.r[v1].d[0] != 0ull) {
                    c.r[ra].d[0] = ld64((sp0 + 80u));
                    c.budget -= 1;
                    ld128((sp0 + 64u) & ~15u, c.r[s4]);
                    ld128((sp0 + 48u) & ~15u, c.r[s3]);
                    ld128((sp0 + 32u) & ~15u, c.r[s2]);
                    ld128((sp0 + 16u) & ~15u, c.r[s1]);
                    ld128((sp0) & ~15u, c.r[s0]);
                    c.budget -= 7;
                    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 192u);  c.pc = to; return true; }
                }
                c.r[v1].d[0] = ld16((reg(c, s2) + 60u));
                li(c, v1, reg(c, v1) + 1u);
                c.budget -= 4;
                st16((reg(c, s2) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
            }
        }
    } else {
        li(c, a0, ld32((reg(c, s2) + 2256u)));
        li(c, t9, ld32((reg(c, a0) + 768u)));
        li(c, t9, ld32((reg(c, t9) + 364u)));
        c.budget -= 5;
        VCALL(0x0027C4A8u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.r[ra].d[0] = ld64((sp0 + 80u));
            c.budget -= 1;
            ld128((sp0 + 64u) & ~15u, c.r[s4]);
            ld128((sp0 + 48u) & ~15u, c.r[s3]);
            ld128((sp0 + 32u) & ~15u, c.r[s2]);
            ld128((sp0 + 16u) & ~15u, c.r[s1]);
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 7;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 192u);  c.pc = to; return true; }
        }
        c.budget -= 2;
        CALL(0x001363C0u, 0x0027C4B8u);
        c.budget -= 2;
        CALL(0x001363C0u, 0x0027C4C0u);
        li(c, a0, ld32((reg(c, s2) + 2204u)));
        c.budget -= 3;
        { const bool t = c.r[a0].sd[0] < 0; li(c, v1, ld32((reg(c, v0) + juego::reproductor_flujos)));
            if (!t) {
                li(c, v0, ld32((reg(c, v1) + 4u)));
                li(c, v1, reg(c, a0) << 2);
                li(c, v1, reg(c, v1) + reg(c, a0));
                li(c, v1, reg(c, v1) << 3);
                c.budget -= 6;
                li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF210u, 0x0027C4E4u);
                c.budget -= 2;
                c.r[v1].d[0] = c.r[v0].d[0] + 0ull;
            } else {
                li(c, v1, 0u + 1u);
                c.budget -= 1;
            }
        }
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        c.budget -= 3;
        if (c.r[v1].d[0] == 0ull) {
            c.r[ra].d[0] = ld64((sp0 + 80u));
            c.budget -= 1;
            ld128((sp0 + 64u) & ~15u, c.r[s4]);
            ld128((sp0 + 48u) & ~15u, c.r[s3]);
            ld128((sp0 + 32u) & ~15u, c.r[s2]);
            ld128((sp0 + 16u) & ~15u, c.r[s1]);
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 7;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 192u);  c.pc = to; return true; }
        }
        li(c, a0, 0u - 1u);
        li(c, v1, 0u + 1u);
        st32((reg(c, s2) + 2204u), reg(c, a0));
        st16((reg(c, s2)), static_cast<std::uint16_t>(reg(c, v1)));
        st16((reg(c, s2) + 60u), static_cast<std::uint16_t>(0u));
        c.budget -= 5;
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 192u);  c.pc = to; return true; }
L_0027C524:;
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 188u), reg(c, v0));
    c.budget -= 4;
    li(c, s0, ld32((reg(c, s2) + 2204u))); CALL(0x001363C0u, 0x0027C534u);
    c.budget -= 2;
    CALL(0x001363C0u, 0x0027C53Cu);
    c.budget -= 2;
    { const bool t = c.r[s0].sd[0] >= 0; li(c, v1, ld32((reg(c, v0) + juego::reproductor_flujos)));
        if (t) {
            li(c, v0, ld32((reg(c, v1) + 4u)));
            li(c, a1, sp0 + 188u);
            li(c, v1, reg(c, s0) << 2);
            li(c, v1, reg(c, v1) + reg(c, s0));
            li(c, v1, reg(c, v1) << 3);
            c.budget -= 7;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF3B0u, 0x0027C570u);
            c.budget -= 2;
            c.r[v1].d[0] = ld16((reg(c, s2) + 60u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0027C548u | kUnwind; return true; }
        } else {
            c.r[v1].d[0] = ld16((reg(c, s2) + 60u));
            c.budget -= 1;
        }
    }
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 3;
    st16((reg(c, s2) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0027C510u | kUnwind; return true; }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 192u);  c.pc = to; return true; }
}

// FUN_0027C5A0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool battle_start_run_end_phase_0027C5A0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 16u); sp0 = reg(c, sp);
    li(c, v1, 0u + 1u);
    st8((reg(c, a0) + combate::control_bloqueado), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, a1, 0u + 6u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st16((reg(c, a0)), static_cast<std::uint16_t>(reg(c, a1)));
    st16((reg(c, a0) + combate::paso), static_cast<std::uint16_t>(0u));
    st32((sp0), reg(c, v1));
    st32((sp0 + 4u), reg(c, v1));
    st32((sp0 + 8u), reg(c, v1));
    li(c, v1, ld32((reg(c, a0) + 128u)));
    st32((sp0 + 12u), 0u);
    ld128((sp0) & ~15u, c.r[a2]);
    li(c, v1, ld32((reg(c, v1))));
    st128((reg(c, v1) + 48u) & ~15u, c.r[a2]);
    li(c, v1, ld32((reg(c, a0) + 128u)));
    li(c, a1, ld32((reg(c, v1))));
    ld128((reg(c, a1) + 48u) & ~15u, c.r[v1]);
    st128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
    st32((reg(c, a1)), 0u);
    st128((reg(c, a1) + 16u) & ~15u, c.r[a2]);
    li(c, v1, ld32((reg(c, a0) + 128u)));
    li(c, v1, ld32((reg(c, v1))));
    st32((reg(c, v1) + 4u), 0u);
    st8((reg(c, a0) + combate::fin_fase_6), static_cast<std::uint8_t>(0u));
    c.budget -= 27;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 16u);  c.pc = to; return true; }
}

// FUN_0027C640: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1363C0, 1524E0, 155110, 15A210, 15A280, 15E490, 15F010, 1C7420, 1C7690, 1C96B0, 1C9A50, 1CE750, 1CE930, 1CEAA0, 1CF3B0, 1CF5B0, 1D4490, 27F5B0, 27F980, 27FA90, 288BA0, 288D30, 289400, 292140, 2929E0, 29DE50, 2A3B70, 2A4B40, 2A7C70, 2A7CD0, 2AF7A0, 2AFA30, 2B0C20, 3189D0, 322CE0, 322D30; 16 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool battle_phase_win_lose_scene_0027C640(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
L_0027C640:;
    for (;;) {
        li(c, sp, reg(c, sp) - 448u); sp0 = reg(c, sp);
        st64((sp0 + 144u), c.r[ra].d[0]);
        st128((sp0 + 128u) & ~15u, c.r[s4]);
        st128((sp0 + 112u) & ~15u, c.r[s3]);
        st128((sp0 + 96u) & ~15u, c.r[s2]);
        st128((sp0 + 80u) & ~15u, c.r[s1]);
        st128((sp0 + 64u) & ~15u, c.r[s0]);
        c.r[v1].d[0] = ld16((reg(c, a0) + 60u));
        c.r[at].d[0] = c.r[v1].d[0] < static_cast<std::uint64_t>(7ll) ? 1ull : 0ull;
        c.budget -= 11;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
            if (t) {
                c.r[ra].d[0] = ld64((sp0 + 144u));
                c.budget -= 1;
                ld128((sp0 + 128u) & ~15u, c.r[s4]);
                ld128((sp0 + 112u) & ~15u, c.r[s3]);
                ld128((sp0 + 96u) & ~15u, c.r[s2]);
                ld128((sp0 + 80u) & ~15u, c.r[s1]);
                ld128((sp0 + 64u) & ~15u, c.r[s0]);
                c.budget -= 7;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
            }
        }
        c.r[a1].sd[0] = sx(0x00470000u);
        li(c, v1, reg(c, v1) << 2);
        li(c, a1, reg(c, a1) - 3216u);
        li(c, v1, reg(c, v1) + reg(c, a1));
        li(c, v1, ld32((reg(c, v1))));
        c.budget -= 7;
        { const std::uint32_t tt = reg(c, v1); c.pc = tt; switch (tt) { case 0x0027C640u: goto L_0027C640; case 0x0027C688u: goto L_0027C688; case 0x0027C6ACu: goto L_0027C6AC; case 0x0027C6F4u: goto L_0027C6F4; case 0x0027C718u: goto L_0027C718; case 0x0027C760u: goto L_0027C760; case 0x0027C768u: goto L_0027C768; case 0x0027C794u: goto L_0027C794; case 0x0027C7BCu: goto L_0027C7BC; case 0x0027C7E0u: goto L_0027C7E0; case 0x0027C7F4u: goto L_0027C7F4; case 0x0027C808u: goto L_0027C808; case 0x0027C824u: goto L_0027C824; case 0x0027C834u: goto L_0027C834; case 0x0027C83Cu: goto L_0027C83C; case 0x0027C860u: goto L_0027C860; case 0x0027C8A0u: goto L_0027C8A0; case 0x0027C8A8u: goto L_0027C8A8; case 0x0027C8D0u: goto L_0027C8D0; case 0x0027C8F8u: goto L_0027C8F8; case 0x0027C900u: goto L_0027C900; case 0x0027C938u: goto L_0027C938; case 0x0027C974u: goto L_0027C974; case 0x0027C9B0u: goto L_0027C9B0; case 0x0027C9DCu: goto L_0027C9DC; case 0x0027C9E4u: goto L_0027C9E4; case 0x0027CA44u: goto L_0027CA44; case 0x0027CA54u: goto L_0027CA54; case 0x0027CA64u: goto L_0027CA64; case 0x0027CA70u: goto L_0027CA70; case 0x0027CA78u: goto L_0027CA78; case 0x0027CA9Cu: goto L_0027CA9C; case 0x0027CAB4u: goto L_0027CAB4; case 0x0027CAC8u: goto L_0027CAC8; case 0x0027CAD0u: goto L_0027CAD0; case 0x0027CADCu: goto L_0027CADC; case 0x0027CB14u: goto L_0027CB14; case 0x0027CB24u: goto L_0027CB24; case 0x0027CB2Cu: goto L_0027CB2C; case 0x0027CB38u: goto L_0027CB38; case 0x0027CB4Cu: goto L_0027CB4C; case 0x0027CB5Cu: goto L_0027CB5C; case 0x0027CB60u: goto L_0027CB60; case 0x0027CB6Cu: goto L_0027CB6C; case 0x0027CB80u: goto L_0027CB80; case 0x0027CB88u: goto L_0027CB88; case 0x0027CB98u: goto L_0027CB98; case 0x0027CBA0u: goto L_0027CBA0; case 0x0027CBB8u: goto L_0027CBB8; case 0x0027CBD8u: goto L_0027CBD8; case 0x0027CBF4u: goto L_0027CBF4; case 0x0027CC10u: goto L_0027CC10; case 0x0027CC20u: goto L_0027CC20; case 0x0027CC28u: goto L_0027CC28; case 0x0027CC4Cu: goto L_0027CC4C; case 0x0027CC5Cu: goto L_0027CC5C; case 0x0027CC74u: goto L_0027CC74; case 0x0027CC88u: goto L_0027CC88; case 0x0027CC98u: goto L_0027CC98; case 0x0027CCA0u: goto L_0027CCA0; case 0x0027CCA8u: goto L_0027CCA8; case 0x0027CCC4u: goto L_0027CCC4; case 0x0027CCD4u: goto L_0027CCD4; case 0x0027CCECu: goto L_0027CCEC; case 0x0027CD04u: goto L_0027CD04; case 0x0027CD0Cu: goto L_0027CD0C; case 0x0027CD14u: goto L_0027CD14; case 0x0027CD2Cu: goto L_0027CD2C; case 0x0027CD40u: goto L_0027CD40; case 0x0027CD50u: goto L_0027CD50; case 0x0027CD70u: goto L_0027CD70; case 0x0027CD84u: goto L_0027CD84; case 0x0027CD9Cu: goto L_0027CD9C; case 0x0027CDB0u: goto L_0027CDB0; case 0x0027CDC8u: goto L_0027CDC8; case 0x0027CDD0u: goto L_0027CDD0; case 0x0027CE0Cu: goto L_0027CE0C; case 0x0027CE48u: goto L_0027CE48; case 0x0027CE84u: goto L_0027CE84; case 0x0027CE8Cu: goto L_0027CE8C; case 0x0027CE90u: goto L_0027CE90; case 0x0027CEB8u: goto L_0027CEB8; case 0x0027CEE4u: goto L_0027CEE4; case 0x0027CEECu: goto L_0027CEEC; case 0x0027CF40u: goto L_0027CF40; case 0x0027CF4Cu: goto L_0027CF4C; case 0x0027CF54u: goto L_0027CF54; case 0x0027CF70u: goto L_0027CF70; case 0x0027CF94u: goto L_0027CF94; case 0x0027CFB8u: goto L_0027CFB8; case 0x0027CFCCu: goto L_0027CFCC; case 0x0027CFF4u: goto L_0027CFF4; case 0x0027D00Cu: goto L_0027D00C; case 0x0027D01Cu: goto L_0027D01C; case 0x0027D024u: goto L_0027D024; case 0x0027D040u: goto L_0027D040; case 0x0027D060u: goto L_0027D060; case 0x0027D07Cu: goto L_0027D07C; case 0x0027D084u: goto L_0027D084; case 0x0027D090u: goto L_0027D090; case 0x0027D0B4u: goto L_0027D0B4; case 0x0027D0D0u: goto L_0027D0D0; case 0x0027D130u: goto L_0027D130; default: break; } return tail(c, tt, depth); }
        break;
    }
L_0027C688:;
    li(c, v0, ld32((reg(c, s0) + 1156u)));
    li(c, s1, ld32((reg(c, v0) + 76u)));
    c.budget -= 4;
    { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_0027C6F4; } }
    li(c, a0, ld32((reg(c, s1) + 88u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a1, 0u + 1u); CALL(0x001C9A50u, 0x0027C6ACu);
    }
L_0027C6AC:;
    st32((sp0 + 436u), 0u);
    c.r[v1].d[0] = ld16((reg(c, s1) + 66u));
    c.r[v0].d[0] = c.r[v1].d[0] & 2ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[a0].d[0] = 0ull + 0ull;
        if (!t) {
            c.r[v0].d[0] = c.r[v1].d[0] & 4ull;
            c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
            c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
            c.budget -= 5;
            if (c.r[v0].d[0] != 0ull) {
                c.r[a0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                c.budget -= 1;
            }
        }
    }
    c.budget -= 2;
    if (c.r[a0].d[0] != 0ull) {
        li(c, a0, ld32((reg(c, s1) + 96u)));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            li(c, a1, sp0 + 436u); CALL(0x001C96B0u, 0x0027C6F4u);
        }
    }
L_0027C6F4:;
    li(c, v0, ld32((reg(c, s0) + 1156u)));
    li(c, s1, ld32((reg(c, v0) + 80u)));
    c.budget -= 4;
    { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_0027C760; } }
    li(c, a0, ld32((reg(c, s1) + 88u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a1, 0u + 1u); CALL(0x001C9A50u, 0x0027C718u);
    }
L_0027C718:;
    st32((sp0 + 432u), 0u);
    c.r[v1].d[0] = ld16((reg(c, s1) + 66u));
    c.r[v0].d[0] = c.r[v1].d[0] & 2ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[a0].d[0] = 0ull + 0ull;
        if (!t) {
            c.r[v0].d[0] = c.r[v1].d[0] & 4ull;
            c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
            c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
            c.budget -= 5;
            if (c.r[v0].d[0] != 0ull) {
                c.r[a0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                c.budget -= 1;
            }
        }
    }
    c.budget -= 2;
    if (c.r[a0].d[0] != 0ull) {
        li(c, a0, ld32((reg(c, s1) + 96u)));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            li(c, a1, sp0 + 432u); CALL(0x001C96B0u, 0x0027C760u);
        }
    }
L_0027C760:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 1156u))); CALL(0x00292140u, 0x0027C768u);
L_0027C768:;
    li(c, v1, ld32((reg(c, s0) + 1156u)));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[s1].d[0] = 0ull + 0ull;
    li(c, a0, ld32((reg(c, v1) + 84u)));
    c.r[v1].d[0] = ld16((reg(c, a0) + 66u));
    c.r[v1].d[0] = c.r[v1].d[0] & 65533ull;
    st16((reg(c, a0) + 66u), static_cast<std::uint16_t>(reg(c, v1)));
    st32((reg(c, s0) + 104u), 0u);
    st32((reg(c, s0) + 100u), 0u);
    st8((reg(c, s0) + 96u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s0) + 84u), reg(c, v0));
    c.budget -= 11;
L_0027C794:;
    c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
    li(c, a1, ld32((reg(c, s0) + 120u)));
    li(c, v0, reg(c, v1) << 5);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, s0) + reg(c, v0));
    li(c, t9, ld32((reg(c, v0) + 288u)));
    li(c, t9, ld32((reg(c, t9) + 40u)));
    c.budget -= 10;
    li(c, a0, reg(c, v0) + 276u); VCALL(0x0027C7BCu);
L_0027C7BC:;
    li(c, v0, reg(c, s1) + 1u);
    c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027C794u | kUnwind; return true; } goto L_0027C794; } }
    st8((reg(c, s0) + 2017u), static_cast<std::uint8_t>(0u));
    li(c, a0, ld32((reg(c, s0) + 132u)));
    c.budget -= 4;
    li(c, a1, reg(c, gp) - 30872u); CALL(0x0015A280u, 0x0027C7E0u);
L_0027C7E0:;
    li(c, s1, ld32((reg(c, s0) + 132u)));
    c.f[12] = ld32((reg(c, gp) - 30776u));
    li(c, v0, ld32((reg(c, s1) + 8u)));
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x0027C7F4u);
L_0027C7F4:;
    li(c, a0, ld32((reg(c, s1) + 8u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x0027C808u);
L_0027C808:;
    li(c, v0, ld32((reg(c, s0) + 132u)));
    li(c, v0, ld32((reg(c, v0))));
    li(c, a0, ld32((reg(c, v0) + 256u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 7;
    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x0027C824u);
L_0027C824:;
    c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    ld128((sp0 + 128u) & ~15u, c.r[s4]);
    ld128((sp0 + 112u) & ~15u, c.r[s3]);
    ld128((sp0 + 96u) & ~15u, c.r[s2]);
    ld128((sp0 + 80u) & ~15u, c.r[s1]);
    ld128((sp0 + 64u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
L_0027C834:;
    c.r[s2].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 2;
L_0027C83C:;
    c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
    li(c, v0, reg(c, v1) << 5);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, s0) + reg(c, v0));
    li(c, t9, ld32((reg(c, v0) + 288u)));
    li(c, t9, ld32((reg(c, t9) + 44u)));
    c.budget -= 9;
    li(c, a0, reg(c, v0) + 276u); VCALL(0x0027C860u);
L_0027C860:;
    c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        li(c, v1, reg(c, s2) + 1u);
        c.r[s2].d[0] = c.r[v1].d[0] & 65535ull;
        c.budget -= 3;
    }
    li(c, v1, reg(c, s1) + 1u);
    c.r[s1].d[0] = c.r[v1].d[0] & 65535ull;
    c.r[v1].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027C83Cu | kUnwind; return true; } goto L_0027C83C; } }
    c.r[v1].d[0] = c.r[s2].d[0] & 65535ull;
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 144u));
        c.budget -= 1;
        ld128((sp0 + 128u) & ~15u, c.r[s4]);
        ld128((sp0 + 112u) & ~15u, c.r[s3]);
        ld128((sp0 + 96u) & ~15u, c.r[s2]);
        ld128((sp0 + 80u) & ~15u, c.r[s1]);
        ld128((sp0 + 64u) & ~15u, c.r[s0]);
        c.budget -= 7;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 2008u))); CALL(0x002929E0u, 0x0027C8A0u);
L_0027C8A0:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 2012u))); CALL(0x002929E0u, 0x0027C8A8u);
L_0027C8A8:;
    c.r[v0].d[0] = ld8((reg(c, s0) + 2234u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0027C9B8; } }
    li(c, s1, ld32((reg(c, s0) + 1160u)));
    c.budget -= 3;
    { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_0027C8F8; } }
    c.r[a1].d[0] = ld16((reg(c, s1) + 448u));
    li(c, a0, sp0 + 352u);
    c.budget -= 4;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x002AF7A0u, 0x0027C8D0u);
L_0027C8D0:;
    ld128((sp0 + 352u) & ~15u, c.r[v0]);
    li(c, a0, reg(c, s1) + 64u);
    st128((reg(c, s1) + 64u) & ~15u, c.r[v0]);
    ld128((sp0 + 368u) & ~15u, c.r[v0]);
    st128((reg(c, s1) + 80u) & ~15u, c.r[v0]);
    ld128((sp0 + 384u) & ~15u, c.r[v0]);
    st128((reg(c, s1) + 96u) & ~15u, c.r[v0]);
    ld128((sp0 + 400u) & ~15u, c.r[v0]);
    c.budget -= 10;
    st128((reg(c, s1) + 112u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x0027C8F8u);
L_0027C8F8:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 2008u))); CALL(0x002A7C70u, 0x0027C900u);
L_0027C900:;
    li(c, v1, ld32((reg(c, s0) + 2008u)));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[a1].d[0] = ld16((reg(c, s1) + 448u));
    li(c, v0, reg(c, v0) - 13664u);
    li(c, t9, ld32((reg(c, v1) + 468u)));
    li(c, a0, reg(c, v1) + 192u);
    li(c, v1, reg(c, a1) << 2);
    li(c, t9, ld32((reg(c, t9) + 164u)));
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, reg(c, v1) << 1);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, reg(c, v1) << 4);
    c.budget -= 14;
    li(c, a1, reg(c, v0) + reg(c, v1)); VCALL(0x0027C938u);
L_0027C938:;
    li(c, v1, ld32((reg(c, s0) + 2008u)));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[a1].d[0] = ld16((reg(c, s1) + 448u));
    li(c, v0, reg(c, v0) - 13664u);
    li(c, t9, ld32((reg(c, v1) + 468u)));
    li(c, a0, reg(c, v1) + 192u);
    li(c, v1, reg(c, a1) << 2);
    li(c, t9, ld32((reg(c, t9) + 164u)));
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, reg(c, v1) << 1);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, reg(c, v1) << 4);
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.budget -= 15;
    li(c, a1, reg(c, v0) + 48u); VCALL(0x0027C974u);
L_0027C974:;
    li(c, a2, ld32((reg(c, s0) + 2008u)));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[a1].d[0] = ld16((reg(c, s1) + 448u));
    li(c, v0, reg(c, v0) - 13664u);
    li(c, t9, ld32((reg(c, a2) + 468u)));
    li(c, a0, reg(c, a2) + 192u);
    li(c, v1, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, reg(c, v1) << 1);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, reg(c, v1) << 4);
    li(c, t9, ld32((reg(c, t9) + 164u)));
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.budget -= 15;
    li(c, a1, reg(c, v0) + 112u); VCALL(0x0027C9B0u);
L_0027C9B0:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, v0, ld32((reg(c, s0) + 2008u)));  if (t) { goto L_0027CA48; } }
L_0027C9B8:;
    li(c, s1, ld32((reg(c, s0) + 1160u)));
    c.budget -= 3;
    { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_0027CA44; } }
    li(c, v0, ld32((reg(c, s0) + 2008u)));
    li(c, a0, sp0 + 272u);
    li(c, v0, ld32((reg(c, v0) + 80u)));
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    c.budget -= 6;
    st128((sp0 + 336u) & ~15u, c.r[v0]); CALL(0x00322CE0u, 0x0027C9DCu);
L_0027C9DC:;
    c.budget -= 2;
    li(c, a0, sp0 + 272u); CALL(0x00322CE0u, 0x0027C9E4u);
L_0027C9E4:;
    c.f[2] = ld32((sp0 + 336u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[1] = ld32((sp0 + 340u));
    st32((sp0 + 268u), reg(c, v0));
    c.f[0] = ld32((sp0 + 344u));
    ld128((sp0 + 272u) & ~15u, c.r[v0]);
    c.f[3] = 0u;
    li(c, a0, reg(c, s1) + 64u);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[3], c.f[1]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[3], c.f[0]);
    st32((sp0 + 256u), c.f[2]);
    st32((sp0 + 260u), c.f[1]);
    st32((sp0 + 264u), c.f[0]);
    ld128((sp0 + 256u) & ~15u, c.r[v1]);
    st128((sp0 + 320u) & ~15u, c.r[v1]);
    st128((reg(c, s1) + 64u) & ~15u, c.r[v0]);
    ld128((sp0 + 288u) & ~15u, c.r[v0]);
    st128((reg(c, s1) + 80u) & ~15u, c.r[v0]);
    ld128((sp0 + 304u) & ~15u, c.r[v0]);
    st128((reg(c, s1) + 96u) & ~15u, c.r[v0]);
    ld128((sp0 + 320u) & ~15u, c.r[v0]);
    c.budget -= 24;
    st128((reg(c, s1) + 112u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x0027CA44u);
L_0027CA44:;
    li(c, v0, ld32((reg(c, s0) + 2008u)));
    c.budget -= 1;
L_0027CA48:;
    c.r[a1].d[0] = 0ull + 0ull;
    c.budget -= 3;
    li(c, a0, reg(c, v0) + 192u); CALL(0x00155110u, 0x0027CA54u);
L_0027CA54:;
    li(c, v0, ld32((reg(c, s0) + 2012u)));
    c.r[a1].d[0] = 0ull + 0ull;
    c.budget -= 4;
    li(c, a0, reg(c, v0) + 192u); CALL(0x00155110u, 0x0027CA64u);
L_0027CA64:;
    c.r[v0].d[0] = ld8((reg(c, s0) + 2234u));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        li(c, v1, ld32((reg(c, gp) - 30796u)));
        li(c, v0, ld32((reg(c, s0) + 1980u)));
        c.budget -= 4;
        st32((reg(c, v0) + 300u), reg(c, v1));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0027CA70u | kUnwind; return true; }
    }
L_0027CA70:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 2008u))); CALL(0x002B0C20u, 0x0027CA78u);
L_0027CA78:;
    c.r[v0].d[0] = ld16((reg(c, v0) + 60u));
    li(c, a1, sp0 + 444u);
    li(c, a2, 0u + 10u);
    st32((sp0 + 444u), reg(c, v0));
    li(c, a0, ld32((reg(c, s0) + 1980u)));
    li(c, a3, ld32((reg(c, s0) + 2008u)));
    li(c, t0, ld32((reg(c, s0) + 2012u)));
    c.budget -= 9;
    li(c, t1, reg(c, gp) - 30868u); CALL(0x001D4490u, 0x0027CA9Cu);
L_0027CA9C:;
    li(c, a0, ld32((reg(c, s0) + 1980u)));
    li(c, a2, ld32((reg(c, s0) + 124u)));
    li(c, t9, ld32((reg(c, a0) + 192u)));
    li(c, t9, ld32((reg(c, t9) + 56u)));
    c.budget -= 6;
    li(c, a1, ld32((reg(c, s0) + 120u))); VCALL(0x0027CAB4u);
L_0027CAB4:;
    c.r[v0].d[0] = ld8((reg(c, s0) + 2016u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0027CB1C; } }
    c.budget -= 2;
    CALL(0x001363C0u, 0x0027CAC8u);
L_0027CAC8:;
    c.budget -= 2;
    CALL(0x001363C0u, 0x0027CAD0u);
L_0027CAD0:;
    li(c, a0, ld32((reg(c, v0) + 20u)));
    c.budget -= 3;
    li(c, a1, 0u + 2257u); CALL(0x001CEAA0u, 0x0027CADCu);
L_0027CADC:;
    st32((reg(c, s0) + 2200u), reg(c, v0));
    c.r[v0].d[0] = ld8((reg(c, s0) + 2234u));
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0027CFFC; } }
    li(c, v0, ld32((reg(c, s0) + 2008u)));
    c.f[0] = 0u;
    c.f[1] = ld32((reg(c, v0) + 16336u));
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
    c.budget -= 6;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0027CFE4; } }
    li(c, v0, ld32((reg(c, s0) + 1156u)));
    li(c, a0, ld32((reg(c, v0) + 96u)));
    c.budget -= 4;
    li(c, a1, reg(c, gp) - 30852u); CALL(0x001C7420u, 0x0027CB14u);
L_0027CB14:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, s1, ld32((reg(c, s0) + 2200u)));  if (t) { goto L_0027CB50; } }
L_0027CB1C:;
    c.budget -= 2;
    CALL(0x001363C0u, 0x0027CB24u);
L_0027CB24:;
    c.budget -= 2;
    CALL(0x001363C0u, 0x0027CB2Cu);
L_0027CB2C:;
    li(c, a0, ld32((reg(c, v0) + 20u)));
    c.budget -= 3;
    li(c, a1, 0u + 1482u); CALL(0x001CEAA0u, 0x0027CB38u);
L_0027CB38:;
    st32((reg(c, s0) + 2200u), reg(c, v0));
    li(c, v0, ld32((reg(c, s0) + 1156u)));
    li(c, a0, ld32((reg(c, v0) + 96u)));
    c.budget -= 5;
    li(c, a1, reg(c, gp) - 30844u); CALL(0x001C7420u, 0x0027CB4Cu);
L_0027CB4C:;
    li(c, s1, ld32((reg(c, s0) + 2200u)));
    c.budget -= 1;
L_0027CB50:;
    li(c, v1, 0u - 1u);
    c.budget -= 3;
    { const bool t = c.r[s1].d[0] != c.r[v1].d[0];  if (t) { goto L_0027D014; } }
L_0027CB5C:;
    c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
    c.budget -= 1;
L_0027CB60:;
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 3;
    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    ld128((sp0 + 128u) & ~15u, c.r[s4]);
    ld128((sp0 + 112u) & ~15u, c.r[s3]);
    ld128((sp0 + 96u) & ~15u, c.r[s2]);
    ld128((sp0 + 80u) & ~15u, c.r[s1]);
    ld128((sp0 + 64u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
L_0027CB6C:;
    li(c, a0, ld32((reg(c, s0) + 132u)));
    li(c, a1, reg(c, gp) - 30792u);
    li(c, a2, reg(c, gp) - 30880u);
    c.budget -= 5;
    c.r[a3].d[0] = 0ull + 0ull; CALL(0x0015A210u, 0x0027CB80u);
L_0027CB80:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0027F5B0u, 0x0027CB88u);
L_0027CB88:;
    c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    ld128((sp0 + 128u) & ~15u, c.r[s4]);
    ld128((sp0 + 112u) & ~15u, c.r[s3]);
    ld128((sp0 + 96u) & ~15u, c.r[s2]);
    ld128((sp0 + 80u) & ~15u, c.r[s1]);
    ld128((sp0 + 64u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
L_0027CB98:;
    c.budget -= 2;
    CALL(0x0027F5B0u, 0x0027CBA0u);
L_0027CBA0:;
    c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 144u));
        c.budget -= 1;
        ld128((sp0 + 128u) & ~15u, c.r[s4]);
        ld128((sp0 + 112u) & ~15u, c.r[s3]);
        ld128((sp0 + 96u) & ~15u, c.r[s2]);
        ld128((sp0 + 80u) & ~15u, c.r[s1]);
        ld128((sp0 + 64u) & ~15u, c.r[s0]);
        c.budget -= 7;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
    }
    li(c, v0, ld32((reg(c, s0) + 1156u)));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, v0) + 96u))); CALL(0x001C7690u, 0x0027CBB8u);
L_0027CBB8:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 144u));
        c.budget -= 1;
        ld128((sp0 + 128u) & ~15u, c.r[s4]);
        ld128((sp0 + 112u) & ~15u, c.r[s3]);
        ld128((sp0 + 96u) & ~15u, c.r[s2]);
        ld128((sp0 + 80u) & ~15u, c.r[s1]);
        ld128((sp0 + 64u) & ~15u, c.r[s0]);
        c.budget -= 7;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
    }
    li(c, v1, 0u + 1u);
    st8((reg(c, s0) + 2017u), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 6;
    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    ld128((sp0 + 128u) & ~15u, c.r[s4]);
    ld128((sp0 + 112u) & ~15u, c.r[s3]);
    ld128((sp0 + 96u) & ~15u, c.r[s2]);
    ld128((sp0 + 80u) & ~15u, c.r[s1]);
    ld128((sp0 + 64u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
L_0027CBD8:;
    c.r[v1].d[0] = ld8((reg(c, s0) + 2017u));
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 144u));
        c.budget -= 1;
        ld128((sp0 + 128u) & ~15u, c.r[s4]);
        ld128((sp0 + 112u) & ~15u, c.r[s3]);
        ld128((sp0 + 96u) & ~15u, c.r[s2]);
        ld128((sp0 + 80u) & ~15u, c.r[s1]);
        ld128((sp0 + 64u) & ~15u, c.r[s0]);
        c.budget -= 7;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
    }
    li(c, v1, ld32((reg(c, s0) + 2200u)));
    li(c, v0, 0u - 1u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0027D068; } }
L_0027CBF4:;
    li(c, a0, ld32((reg(c, s0) + 136u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, a0) + 68u)));
        li(c, t9, ld32((reg(c, t9) + 116u)));
        c.budget -= 4;
        li(c, a1, 0u + 1u); VCALL(0x0027CC10u);
    }
L_0027CC10:;
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[0] = ld32((reg(c, v0) + 21720u));
    c.budget -= 4;
    st32((sp0 + 440u), c.f[0]); CALL(0x001363C0u, 0x0027CC20u);
L_0027CC20:;
    c.budget -= 2;
    CALL(0x001363C0u, 0x0027CC28u);
L_0027CC28:;
    li(c, s2, ld32((reg(c, v0) + 20u)));
    c.r[v1].sd[0] = sx(0x00470000u);
    li(c, s1, ld32((reg(c, v1) - 31088u)));
    c.r[v0].sd[0] = sx(0x00470000u);
    li(c, v0, ld32((reg(c, v0) - 31088u)));
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 8;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s3].d[0] = 0ull + 0ull;  if (t) { goto L_0027D0BC; } }
    c.r[s4].d[0] = 0ull + 0ull;
    c.budget -= 1;
L_0027CC4C:;
    li(c, v0, ld32((reg(c, s2) + 4u)));
    li(c, a1, sp0 + 440u);
    c.budget -= 4;
    li(c, a0, reg(c, v0) + reg(c, s4)); CALL(0x001CF3B0u, 0x0027CC5Cu);
L_0027CC5C:;
    li(c, s3, reg(c, s3) + 1u);
    c.r[v0].d[0] = c.r[s3].sd[0] < c.r[s1].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s4, reg(c, s4) + 40u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027CC4Cu | kUnwind; return true; } goto L_0027CC4C; } }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 1980u)));
    li(c, t9, ld32((reg(c, a0) + 192u)));
    li(c, t9, ld32((reg(c, t9) + 60u)));
    c.budget -= 4;
    li(c, a1, ld32((reg(c, s0) + 120u))); VCALL(0x0027D0D0u);
    c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0027CFCCu | kUnwind; return true; }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    ld128((sp0 + 128u) & ~15u, c.r[s4]);
    ld128((sp0 + 112u) & ~15u, c.r[s3]);
    ld128((sp0 + 96u) & ~15u, c.r[s2]);
    ld128((sp0 + 80u) & ~15u, c.r[s1]);
    ld128((sp0 + 64u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
L_0027CC74:;
    li(c, a0, ld32((reg(c, s0) + 1980u)));
    li(c, t9, ld32((reg(c, a0) + 192u)));
    li(c, t9, ld32((reg(c, t9) + 68u)));
    c.budget -= 5;
    VCALL(0x0027CC88u);
L_0027CC88:;
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 144u));
        c.budget -= 1;
        ld128((sp0 + 128u) & ~15u, c.r[s4]);
        ld128((sp0 + 112u) & ~15u, c.r[s3]);
        ld128((sp0 + 96u) & ~15u, c.r[s2]);
        ld128((sp0 + 80u) & ~15u, c.r[s1]);
        ld128((sp0 + 64u) & ~15u, c.r[s0]);
        c.budget -= 7;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    CALL(0x001363C0u, 0x0027CC98u);
L_0027CC98:;
    c.budget -= 2;
    CALL(0x001363C0u, 0x0027CCA0u);
L_0027CCA0:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, v0) + 20u))); CALL(0x001CE750u, 0x0027CCA8u);
L_0027CCA8:;
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 144u));
        c.budget -= 1;
        ld128((sp0 + 128u) & ~15u, c.r[s4]);
        ld128((sp0 + 112u) & ~15u, c.r[s3]);
        ld128((sp0 + 96u) & ~15u, c.r[s2]);
        ld128((sp0 + 80u) & ~15u, c.r[s1]);
        ld128((sp0 + 64u) & ~15u, c.r[s0]);
        c.budget -= 7;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
    }
    li(c, a0, ld32((reg(c, s0) + 1980u)));
    li(c, t9, ld32((reg(c, a0) + 192u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x0027CCC4u);
L_0027CCC4:;
    c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    ld128((sp0 + 128u) & ~15u, c.r[s4]);
    ld128((sp0 + 112u) & ~15u, c.r[s3]);
    ld128((sp0 + 96u) & ~15u, c.r[s2]);
    ld128((sp0 + 80u) & ~15u, c.r[s1]);
    ld128((sp0 + 64u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
L_0027CCD4:;
    li(c, a0, ld32((reg(c, s0) + 112u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x00470000u);
        c.budget -= 3;
        c.f[12] = ld32((reg(c, v0) + 8u)); CALL(0x0015E490u, 0x0027CCECu);
    }
L_0027CCEC:;
    li(c, a0, ld32((reg(c, s0) + 124u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x00470000u);
        c.budget -= 3;
        c.f[12] = ld32((reg(c, v0) + 8u)); CALL(0x0015E490u, 0x0027CD04u);
    }
L_0027CD04:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0027F980u, 0x0027CD0Cu);
L_0027CD0C:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0027FA90u, 0x0027CD14u);
L_0027CD14:;
    li(c, v0, ld32((reg(c, s0) + 2008u)));
    c.r[v1].d[0] = 0ull | 65535ull;
    st16((reg(c, v0) + 1736u), static_cast<std::uint16_t>(reg(c, v1)));
    li(c, v0, ld32((reg(c, s0) + 2008u)));
    c.budget -= 6;
    li(c, a0, reg(c, v0) + 896u); CALL(0x001524E0u, 0x0027CD2Cu);
L_0027CD2C:;
    li(c, a0, ld32((reg(c, s0) + 2008u)));
    c.r[v0].sd[0] = sx(0x40800000u);
    c.f[12] = reg(c, v0);
    c.budget -= 5;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x0027CD40u);
L_0027CD40:;
    c.r[v0].sd[0] = sx(0x41200000u);
    c.f[12] = reg(c, v0);
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s0) + 2008u))); CALL(0x002A4B40u, 0x0027CD50u);
L_0027CD50:;
    c.r[v0].d[0] = ld8((reg(c, s0) + 2234u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0027CE8C; } }
    li(c, v0, ld32((reg(c, s0) + 1160u)));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0027CE8C; } }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 2008u))); CALL(0x002B0C20u, 0x0027CD70u);
L_0027CD70:;
    c.r[a2].d[0] = ld16((reg(c, v0) + 60u));
    li(c, v0, ld32((reg(c, s0) + 1160u)));
    c.r[a1].d[0] = ld16((reg(c, v0) + 448u));
    c.budget -= 5;
    li(c, a0, sp0 + 240u); CALL(0x002AFA30u, 0x0027CD84u);
L_0027CD84:;
    li(c, v0, ld32((reg(c, s0) + 2008u)));
    ld128((sp0 + 240u) & ~15u, c.r[v1]);
    li(c, v0, ld32((reg(c, v0) + 80u)));
    st128((reg(c, v0) + 48u) & ~15u, c.r[v1]);
    c.budget -= 6;
    li(c, a0, ld32((reg(c, s0) + 2012u))); CALL(0x002B0C20u, 0x0027CD9Cu);
L_0027CD9C:;
    c.r[a2].d[0] = ld16((reg(c, v0) + 60u));
    li(c, v0, ld32((reg(c, s0) + 1160u)));
    c.r[a1].d[0] = ld16((reg(c, v0) + 448u));
    c.budget -= 5;
    li(c, a0, sp0 + 224u); CALL(0x002AFA30u, 0x0027CDB0u);
L_0027CDB0:;
    li(c, v0, ld32((reg(c, s0) + 2012u)));
    ld128((sp0 + 224u) & ~15u, c.r[v1]);
    li(c, v0, ld32((reg(c, v0) + 80u)));
    st128((reg(c, v0) + 48u) & ~15u, c.r[v1]);
    c.budget -= 6;
    li(c, a0, ld32((reg(c, s0) + 2008u))); CALL(0x002A3B70u, 0x0027CDC8u);
L_0027CDC8:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 2012u))); CALL(0x002A3B70u, 0x0027CDD0u);
L_0027CDD0:;
    li(c, v1, ld32((reg(c, s0) + 2008u)));
    c.r[v0].sd[0] = sx(0x00490000u);
    li(c, s1, ld32((reg(c, s0) + 1160u)));
    li(c, v0, reg(c, v0) - 13664u);
    li(c, t9, ld32((reg(c, v1) + 468u)));
    li(c, a0, reg(c, v1) + 192u);
    c.r[a1].d[0] = ld16((reg(c, s1) + 448u));
    li(c, t9, ld32((reg(c, t9) + 168u)));
    li(c, v1, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, reg(c, v1) << 1);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, reg(c, v1) << 4);
    c.budget -= 15;
    li(c, a1, reg(c, v0) + reg(c, v1)); VCALL(0x0027CE0Cu);
L_0027CE0C:;
    li(c, v1, ld32((reg(c, s0) + 2008u)));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[a1].d[0] = ld16((reg(c, s1) + 448u));
    li(c, v0, reg(c, v0) - 13664u);
    li(c, t9, ld32((reg(c, v1) + 468u)));
    li(c, a0, reg(c, v1) + 192u);
    li(c, v1, reg(c, a1) << 2);
    li(c, t9, ld32((reg(c, t9) + 168u)));
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, reg(c, v1) << 1);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, reg(c, v1) << 4);
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.budget -= 15;
    li(c, a1, reg(c, v0) + 48u); VCALL(0x0027CE48u);
L_0027CE48:;
    li(c, a2, ld32((reg(c, s0) + 2008u)));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[a1].d[0] = ld16((reg(c, s1) + 448u));
    li(c, v0, reg(c, v0) - 13664u);
    li(c, t9, ld32((reg(c, a2) + 468u)));
    li(c, a0, reg(c, a2) + 192u);
    li(c, v1, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, reg(c, v1) << 1);
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, reg(c, v1) << 4);
    li(c, t9, ld32((reg(c, t9) + 168u)));
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.budget -= 15;
    li(c, a1, reg(c, v0) + 112u); VCALL(0x0027CE84u);
L_0027CE84:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 2008u))); CALL(0x002A7CD0u, 0x0027CE8Cu);
L_0027CE8C:;
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 1;
L_0027CE90:;
    c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
    li(c, a1, ld32((reg(c, s0) + 120u)));
    li(c, v0, reg(c, v1) << 5);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, s0) + reg(c, v0));
    li(c, t9, ld32((reg(c, v0) + 288u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 10;
    li(c, a0, reg(c, v0) + 276u); VCALL(0x0027CEB8u);
L_0027CEB8:;
    li(c, v0, reg(c, s1) + 1u);
    c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027CE90u | kUnwind; return true; } goto L_0027CE90; } }
    li(c, s1, ld32((reg(c, s0) + 1160u)));
    c.budget -= 3;
    { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_0027CF40; } }
    c.r[v0].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 29164u)));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0027D0E0; } }
L_0027CEE4:;
    c.budget -= 2;
    li(c, a0, sp0 + 160u); CALL(0x00322CE0u, 0x0027CEECu);
L_0027CEEC:;
    c.r[v0].sd[0] = sx(0x00410000u);
    li(c, a3, sp0 + 160u);
    li(c, v0, reg(c, v0) - 30736u);
    li(c, a0, reg(c, s1) + 64u);
    ld128((reg(c, v0)) & ~15u, c.r[a2]);
    ld128((reg(c, v0) + 16u) & ~15u, c.r[a1]);
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a3)) & ~15u, c.r[a2]);
    st128((reg(c, a3) + 16u) & ~15u, c.r[a1]);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, a3) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a3) + 48u) & ~15u, c.r[v0]);
    ld128((sp0 + 160u) & ~15u, c.r[v0]);
    st128((reg(c, s1) + 64u) & ~15u, c.r[v0]);
    ld128((sp0 + 176u) & ~15u, c.r[v0]);
    st128((reg(c, s1) + 80u) & ~15u, c.r[v0]);
    ld128((sp0 + 192u) & ~15u, c.r[v0]);
    st128((reg(c, s1) + 96u) & ~15u, c.r[v0]);
    ld128((sp0 + 208u) & ~15u, c.r[v0]);
    c.budget -= 21;
    st128((reg(c, s1) + 112u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x0027CF40u);
L_0027CF40:;
    li(c, a1, ld32((reg(c, s0) + 2008u)));
    c.budget -= 3;
    li(c, a0, reg(c, s0) + 544u); CALL(0x00288BA0u, 0x0027CF4Cu);
L_0027CF4C:;
    c.budget -= 2;
    li(c, a0, reg(c, s0) + 544u); CALL(0x00289400u, 0x0027CF54u);
L_0027CF54:;
    c.r[v0].sd[0] = sx(0x3DCC0000u);
    c.r[v1].sd[0] = sx(0x40400000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    c.f[12] = reg(c, v1);
    c.f[13] = reg(c, v0);
    c.budget -= 7;
    li(c, a0, reg(c, s0) + 544u); CALL(0x00288D30u, 0x0027CF70u);
L_0027CF70:;
    li(c, v1, ld32((reg(c, s0) + 1156u)));
    li(c, v1, ld32((reg(c, v1) + 76u)));
    c.budget -= 4;
    if (c.r[v1].d[0] != 0ull) {
        li(c, a0, ld32((reg(c, v1) + 88u)));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            c.r[a1].d[0] = 0ull + 0ull; CALL(0x001C9A50u, 0x0027CF94u);
        }
    }
L_0027CF94:;
    li(c, v1, ld32((reg(c, s0) + 1156u)));
    li(c, v1, ld32((reg(c, v1) + 80u)));
    c.budget -= 4;
    if (c.r[v1].d[0] != 0ull) {
        li(c, a0, ld32((reg(c, v1) + 88u)));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            c.r[a1].d[0] = 0ull + 0ull; CALL(0x001C9A50u, 0x0027CFB8u);
        }
    }
L_0027CFB8:;
    st32((reg(c, s0) + 2012u), 0u);
    li(c, v1, 0u + 1u);
    st32((reg(c, s0) + 2008u), 0u);
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));
    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(0u));
    c.budget -= 5;
L_0027CFCC:;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    ld128((sp0 + 128u) & ~15u, c.r[s4]);
    ld128((sp0 + 112u) & ~15u, c.r[s3]);
    ld128((sp0 + 96u) & ~15u, c.r[s2]);
    ld128((sp0 + 80u) & ~15u, c.r[s1]);
    ld128((sp0 + 64u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
L_0027CFE4:;
    li(c, v0, ld32((reg(c, s0) + 1156u)));
    li(c, a0, ld32((reg(c, v0) + 96u)));
    c.budget -= 4;
    li(c, a1, reg(c, gp) - 30848u); CALL(0x001C7420u, 0x0027CFF4u);
L_0027CFF4:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027CB4Cu | kUnwind; return true; } goto L_0027CB4C; } }
L_0027CFFC:;
    li(c, v0, ld32((reg(c, s0) + 1156u)));
    li(c, a0, ld32((reg(c, v0) + 96u)));
    c.budget -= 4;
    li(c, a1, reg(c, gp) - 30856u); CALL(0x001C7420u, 0x0027D00Cu);
L_0027D00C:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027CB4Cu | kUnwind; return true; } goto L_0027CB4C; } }
L_0027D014:;
    c.budget -= 2;
    CALL(0x001363C0u, 0x0027D01Cu);
L_0027D01C:;
    c.budget -= 2;
    CALL(0x001363C0u, 0x0027D024u);
L_0027D024:;
    c.budget -= 2;
    { const bool t = c.r[s1].sd[0] < 0; li(c, s2, ld32((reg(c, v0) + 20u)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027CB5Cu | kUnwind; return true; } goto L_0027CB5C; } }
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    c.f[12] = reg(c, v0);
    c.budget -= 5;
    c.r[a1].d[0] = c.r[s1].d[0] + 0ull; CALL(0x001CE930u, 0x0027D040u);
L_0027D040:;
    li(c, v0, ld32((reg(c, s2) + 4u)));
    li(c, v1, reg(c, s1) << 2);
    li(c, v1, reg(c, v1) + reg(c, s1));
    c.r[a1].d[0] = 0ull + 0ull;
    li(c, v1, reg(c, v1) << 3);
    c.f[12] = 0u;
    c.budget -= 8;
    li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF5B0u, 0x0027D060u);
L_0027D060:;
    c.budget -= 2;
    c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0027CB60u | kUnwind; return true; }
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 3;
    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    ld128((sp0 + 128u) & ~15u, c.r[s4]);
    ld128((sp0 + 112u) & ~15u, c.r[s3]);
    ld128((sp0 + 96u) & ~15u, c.r[s2]);
    ld128((sp0 + 80u) & ~15u, c.r[s1]);
    ld128((sp0 + 64u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
L_0027D068:;
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[0] = ld32((reg(c, v0) + 21720u));
    st32((sp0 + 428u), c.f[0]);
    c.budget -= 5;
    li(c, s1, ld32((reg(c, s0) + 2200u))); CALL(0x001363C0u, 0x0027D07Cu);
L_0027D07C:;
    c.budget -= 2;
    CALL(0x001363C0u, 0x0027D084u);
L_0027D084:;
    c.budget -= 2;
    { const bool t = c.r[s1].sd[0] >= 0; li(c, v0, ld32((reg(c, v0) + 20u)));  if (t) { goto L_0027D098; } }
    li(c, v0, 0u - 1u);
    c.budget -= 1;
L_0027D090:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 2200u), reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027CBF4u | kUnwind; return true; } goto L_0027CBF4; } }
L_0027D098:;
    li(c, v0, ld32((reg(c, v0) + 4u)));
    li(c, v1, reg(c, s1) << 2);
    li(c, v1, reg(c, v1) + reg(c, s1));
    li(c, a1, sp0 + 428u);
    li(c, v1, reg(c, v1) << 3);
    c.budget -= 7;
    li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF3B0u, 0x0027D0B4u);
L_0027D0B4:;
    c.budget -= 2;
    li(c, v0, 0u - 1u);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0027D090u | kUnwind; return true; }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 2200u), reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027CBF4u | kUnwind; return true; } goto L_0027CBF4; } }
L_0027D0BC:;
    li(c, a0, ld32((reg(c, s0) + 1980u)));
    c.budget -= 1;
    li(c, t9, ld32((reg(c, a0) + 192u)));
    li(c, t9, ld32((reg(c, t9) + 60u)));
    c.budget -= 4;
    li(c, a1, ld32((reg(c, s0) + 120u))); VCALL(0x0027D0D0u);
L_0027D0D0:;
    c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0027CFCCu | kUnwind; return true; }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    ld128((sp0 + 128u) & ~15u, c.r[s4]);
    ld128((sp0 + 112u) & ~15u, c.r[s3]);
    ld128((sp0 + 96u) & ~15u, c.r[s2]);
    ld128((sp0 + 80u) & ~15u, c.r[s1]);
    ld128((sp0 + 64u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
L_0027D0E0:;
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
    c.f[19] = c.f[13]; CALL(0x00322D30u, 0x0027D130u);
L_0027D130:;
    li(c, v0, 0u + 1u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st8((reg(c, gp) - 29164u), static_cast<std::uint8_t>(reg(c, v0)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027CEE4u | kUnwind; return true; } goto L_0027CEE4; } }
}

// FUN_0027D250: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 188AC0. Evidencia: traduccion. Confianza: baja.
bool battle_set_winner_and_loser_0027D250(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[v1].d[0] = ld8((reg(c, a0) + 2231u));
    c.budget -= 6;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            st32((reg(c, s0) + combate::ganador), reg(c, a1));
            li(c, v0, 0u + 1u);
            st32((reg(c, s0) + combate::perdedor), reg(c, a2));
            li(c, v1, 0u + 4u);
            st8((reg(c, s0) + combate::control_bloqueado), static_cast<std::uint8_t>(reg(c, v0)));
            c.r[v0].sd[0] = sx(0x3F800000u);
            st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));
            c.f[12] = reg(c, v0);
            st16((reg(c, s0) + combate::paso), static_cast<std::uint16_t>(0u));
            st32((sp0 + 32u), reg(c, v0));
            st32((sp0 + 36u), reg(c, v0));
            st32((sp0 + 40u), reg(c, v0));
            li(c, v0, ld32((reg(c, s0) + 128u)));
            st32((sp0 + 44u), 0u);
            ld128((sp0 + 32u) & ~15u, c.r[a0]);
            li(c, v0, ld32((reg(c, v0))));
            st128((reg(c, v0) + 48u) & ~15u, c.r[a0]);
            li(c, v0, ld32((reg(c, s0) + 128u)));
            li(c, v1, ld32((reg(c, v0))));
            ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
            st128((reg(c, v1) + 32u) & ~15u, c.r[v0]);
            st32((reg(c, v1)), 0u);
            st128((reg(c, v1) + 16u) & ~15u, c.r[a0]);
            li(c, v0, ld32((reg(c, s0) + 128u)));
            li(c, v0, ld32((reg(c, v0))));
            st32((reg(c, v0) + 4u), 0u);
            li(c, v0, ld32((reg(c, s0) + 128u)));
            c.budget -= 29;
            li(c, a0, ld32((reg(c, v0)))); CALL(0x00188AC0u, 0x0027D2DCu);
            li(c, v1, 0u + 1u);
            st8((reg(c, s0) + 832u), static_cast<std::uint8_t>(reg(c, v1)));
            c.budget -= 2;
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 48u);  c.pc = to; return true; }
}

// FUN_0027D300: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1363C0, 145610, 155110, 15E490, 188A10, 188AC0, 188CB0, 188E40, 189000, 1CE930, 1CEAA0, 1CF3B0, 1CF5B0, 1D0700, 1D1780, 1D1880, 1D42A0, 1D4480, 27B7C0, 27B8A0, 27DBF0, 27DFB0, 27E220, 27F980, 27FA90, 281200, 2921C0, 2929E0, 292FD0, 294800, 2A4E20, 2A7C70, 2A7CD0, 2B0C20, 2B3C50, 3B5340; 10 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool battle_phase_reborn_scene_0027D300(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    li(c, v1, 0u + 21u);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    c.r[a1].d[0] = ld16((reg(c, a0) + 60u));
    c.budget -= 11;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0]; li(c, s1, reg(c, s0) + 2208u);
        if (!t) {
            li(c, v1, 0u + 20u);
            c.budget -= 3;
            if (c.r[a1].d[0] != c.r[v1].d[0]) {
                li(c, v1, 0u + 11u);
                c.budget -= 3;
                if (c.r[a1].d[0] != c.r[v1].d[0]) {
                    li(c, v1, 0u + 10u);
                    c.budget -= 3;
                    if (c.r[a1].d[0] != c.r[v1].d[0]) {
                        li(c, v1, 0u + 4u);
                        c.budget -= 3;
                        if (c.r[a1].d[0] != c.r[v1].d[0]) {
                            li(c, v1, 0u + 3u);
                            c.budget -= 3;
                            if (c.r[a1].d[0] != c.r[v1].d[0]) {
                                li(c, v1, 0u + 2u);
                                c.budget -= 3;
                                if (c.r[a1].d[0] != c.r[v1].d[0]) {
                                    li(c, v1, 0u + 1u);
                                    c.budget -= 3;
                                    if (c.r[a1].d[0] != c.r[v1].d[0]) {
                                        c.budget -= 2;
                                        if (c.r[a1].d[0] != 0ull) {
                                            c.budget -= 2;
                                            c.budget -= 2;
                                            c.r[ra].d[0] = ld64((sp0 + 64u));
                                            c.f[20] = ld32((sp0));
                                            ld128((sp0 + 48u) & ~15u, c.r[s2]);
                                            ld128((sp0 + 32u) & ~15u, c.r[s1]);
                                            ld128((sp0 + 16u) & ~15u, c.r[s0]);
                                            c.budget -= 6;
                                            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
                                        }
                                        c.budget -= 2;
                                        CALL(0x0027E220u, 0x0027D398u);
                                        c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
                                        li(c, v1, reg(c, v1) + 1u);
                                        c.budget -= 4;
                                        st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
                                        c.budget -= 2;
                                        c.r[ra].d[0] = ld64((sp0 + 64u));
                                        c.f[20] = ld32((sp0));
                                        ld128((sp0 + 48u) & ~15u, c.r[s2]);
                                        ld128((sp0 + 32u) & ~15u, c.r[s1]);
                                        ld128((sp0 + 16u) & ~15u, c.r[s0]);
                                        c.budget -= 6;
                                        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
                                    }
                                    c.budget -= 2;
                                    CALL(0x00281200u, 0x0027D3B0u);
                                    c.budget -= 2;
                                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0027DFB0u, 0x0027D3B8u);
                                    c.budget -= 2;
                                    if (c.r[v0].d[0] == 0ull) {
                                        c.r[ra].d[0] = ld64((sp0 + 64u));
                                        c.budget -= 1;
                                        c.f[20] = ld32((sp0));
                                        ld128((sp0 + 48u) & ~15u, c.r[s2]);
                                        ld128((sp0 + 32u) & ~15u, c.r[s1]);
                                        ld128((sp0 + 16u) & ~15u, c.r[s0]);
                                        c.budget -= 6;
                                        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
                                    }
                                    c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
                                    li(c, v1, reg(c, v1) + 1u);
                                    c.budget -= 4;
                                    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
                                    c.budget -= 2;
                                    c.r[ra].d[0] = ld64((sp0 + 64u));
                                    c.f[20] = ld32((sp0));
                                    ld128((sp0 + 48u) & ~15u, c.r[s2]);
                                    ld128((sp0 + 32u) & ~15u, c.r[s1]);
                                    ld128((sp0 + 16u) & ~15u, c.r[s0]);
                                    c.budget -= 6;
                                    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
                                }
                                c.budget -= 2;
                                CALL(0x001363C0u, 0x0027D3D8u);
                                li(c, a1, ld32((reg(c, v0) + 8u)));
                                c.budget -= 3;
                                if (c.r[a1].d[0] != 0ull) {
                                    li(c, a1, reg(c, a1) + 672u);
                                    c.budget -= 1;
                                }
                                c.r[v0].sd[0] = sx(0x3F800000u);
                                li(c, v1, ld32((reg(c, s0) + 128u)));
                                c.f[1] = reg(c, v0);
                                c.r[v0].sd[0] = sx(0x00470000u);
                                c.f[0] = ld32((reg(c, v0) + 384u));
                                li(c, a0, ld32((reg(c, v1))));
                                c.f[12] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
                                c.budget -= 11;
                                CALL(0x00188CB0u, 0x0027D414u);
                                c.r[v0].d[0] = ld16((reg(c, s0) + 60u));
                                li(c, v0, reg(c, v0) + 1u);
                                st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v0)));
                                c.budget -= 3;
                            }
                            li(c, v1, ld32((reg(c, s0) + 128u)));
                            c.r[v0].sd[0] = sx(0x00510000u);
                            li(c, a0, ld32((reg(c, v1))));
                            c.budget -= 5;
                            c.f[12] = ld32((reg(c, v0) + 5904u)); CALL(0x00188AC0u, 0x0027D434u);
                            li(c, v0, ld32((reg(c, s0) + 128u)));
                            c.budget -= 3;
                            li(c, a0, ld32((reg(c, v0)))); CALL(0x00188A10u, 0x0027D440u);
                            c.budget -= 2;
                            if (c.r[v0].d[0] == 0ull) {
                                c.r[ra].d[0] = ld64((sp0 + 64u));
                                c.budget -= 1;
                                c.f[20] = ld32((sp0));
                                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                                c.budget -= 6;
                                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
                            }
                            st32((reg(c, s1)), 0u);
                            li(c, v0, ld32((reg(c, s0) + 132u)));
                            li(c, v0, ld32((reg(c, v0))));
                            li(c, a0, ld32((reg(c, v0) + 256u)));
                            li(c, t9, ld32((reg(c, a0) + 16u)));
                            li(c, t9, ld32((reg(c, t9) + 28u)));
                            c.budget -= 8;
                            li(c, a1, 0u + 1u); VCALL(0x0027D468u);
                            c.budget -= 2;
                            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0027F980u, 0x0027D470u);
                            li(c, a0, ld32((reg(c, s0) + 1160u)));
                            c.budget -= 3;
                            if (c.r[a0].d[0] != 0ull) {
                                li(c, t9, ld32((reg(c, a0) + 56u)));
                                li(c, a2, ld32((reg(c, s0) + 120u)));
                                li(c, t9, ld32((reg(c, t9) + 136u)));
                                c.budget -= 5;
                                li(c, a1, ld32((reg(c, s0) + 116u))); VCALL(0x0027D490u);
                            }
                            c.r[s1].d[0] = 0ull + 0ull;
                            c.budget -= 1;
                            { bool again;
                            do {
                                c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
                                li(c, a1, ld32((reg(c, s0) + 120u)));
                                li(c, v0, reg(c, v1) << 5);
                                li(c, v0, reg(c, v0) + reg(c, v1));
                                li(c, v0, reg(c, v0) << 2);
                                li(c, v0, reg(c, s0) + reg(c, v0));
                                li(c, t9, ld32((reg(c, v0) + 288u)));
                                li(c, t9, ld32((reg(c, t9) + 40u)));
                                c.budget -= 10;
                                li(c, a0, reg(c, v0) + 276u); VCALL(0x0027D4BCu);
                                li(c, v1, reg(c, s1) + 1u);
                                c.r[s1].d[0] = c.r[v1].d[0] & 65535ull;
                                c.r[v1].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
                                c.budget -= 5;
                                again = c.r[v1].d[0] != 0ull;
                                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027D494u | kUnwind; return true; } }
                            } while (again); }
                            c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
                            li(c, v1, reg(c, v1) + 1u);
                            c.budget -= 4;
                            st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
                            c.budget -= 2;
                            c.r[ra].d[0] = ld64((sp0 + 64u));
                            c.f[20] = ld32((sp0));
                            ld128((sp0 + 48u) & ~15u, c.r[s2]);
                            ld128((sp0 + 32u) & ~15u, c.r[s1]);
                            ld128((sp0 + 16u) & ~15u, c.r[s0]);
                            c.budget -= 6;
                            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
                        }
                        c.f[2] = ld32((reg(c, s0) + 88u));
                        c.r[v1].sd[0] = sx(0x42700000u);
                        c.f[1] = ld32((reg(c, s1)));
                        c.f[0] = reg(c, v1);
                        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
                        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
                        c.budget -= 9;
                        { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s1)), c.f[1]);
                            if (t) {
                                c.r[ra].d[0] = ld64((sp0 + 64u));
                                c.budget -= 1;
                                c.f[20] = ld32((sp0));
                                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                                c.budget -= 6;
                                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
                            }
                        }
                        c.budget -= 2;
                        li(c, a0, ld32((reg(c, s0) + 1992u))); CALL(0x002929E0u, 0x0027D50Cu);
                        c.budget -= 2;
                        li(c, a0, ld32((reg(c, s0) + 1996u))); CALL(0x002929E0u, 0x0027D514u);
                        li(c, a1, ld32((reg(c, s0) + 1992u)));
                        c.budget -= 3;
                        li(c, a0, reg(c, s0) + 2032u); CALL(0x0027B8A0u, 0x0027D520u);
                        li(c, a1, ld32((reg(c, s0) + 1996u)));
                        c.budget -= 3;
                        li(c, a0, reg(c, s0) + 2112u); CALL(0x0027B8A0u, 0x0027D52Cu);
                        li(c, a0, reg(c, s0) + 848u);
                        c.budget -= 3;
                        li(c, a1, reg(c, s0) + 544u); CALL(0x0027DBF0u, 0x0027D538u);
                        li(c, v1, 0u + 10u);
                        c.budget -= 3;
                        st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
                        c.budget -= 2;
                        c.r[ra].d[0] = ld64((sp0 + 64u));
                        c.f[20] = ld32((sp0));
                        ld128((sp0 + 48u) & ~15u, c.r[s2]);
                        ld128((sp0 + 32u) & ~15u, c.r[s1]);
                        ld128((sp0 + 16u) & ~15u, c.r[s0]);
                        c.budget -= 6;
                        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
                    }
                    c.r[s2].d[0] = 0ull + 0ull;
                    c.r[s1].d[0] = 0ull + 0ull;
                    c.budget -= 2;
                    { bool again;
                    do {
                        c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
                        li(c, v0, reg(c, v1) << 5);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        li(c, v0, reg(c, v0) << 2);
                        li(c, v0, reg(c, s0) + reg(c, v0));
                        li(c, t9, ld32((reg(c, v0) + 288u)));
                        li(c, t9, ld32((reg(c, t9) + 44u)));
                        c.budget -= 9;
                        li(c, a0, reg(c, v0) + 276u); VCALL(0x0027D570u);
                        c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
                        c.budget -= 3;
                        if (c.r[v1].d[0] == 0ull) {
                            li(c, v1, reg(c, s2) + 1u);
                            c.r[s2].d[0] = c.r[v1].d[0] & 65535ull;
                            c.budget -= 3;
                        }
                        li(c, v1, reg(c, s1) + 1u);
                        c.r[s1].d[0] = c.r[v1].d[0] & 65535ull;
                        c.r[v1].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
                        c.budget -= 5;
                        again = c.r[v1].d[0] != 0ull;
                        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027D54Cu | kUnwind; return true; } }
                    } while (again); }
                    li(c, a0, ld32((reg(c, s0) + 1160u)));
                    c.budget -= 3;
                    if (c.r[a0].d[0] != 0ull) {
                        li(c, t9, ld32((reg(c, a0) + 56u)));
                        li(c, t9, ld32((reg(c, t9) + 124u)));
                        c.budget -= 4;
                        VCALL(0x0027D5B8u);
                        c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
                        c.budget -= 3;
                        if (c.r[v1].d[0] == 0ull) {
                            li(c, v1, reg(c, s2) + 1u);
                            c.r[s2].d[0] = c.r[v1].d[0] & 65535ull;
                            c.budget -= 2;
                        }
                    }
                    c.r[v1].d[0] = c.r[s2].d[0] & 65535ull;
                    c.budget -= 3;
                    if (c.r[v1].d[0] != 0ull) {
                        c.r[ra].d[0] = ld64((sp0 + 64u));
                        c.budget -= 1;
                        c.f[20] = ld32((sp0));
                        ld128((sp0 + 48u) & ~15u, c.r[s2]);
                        ld128((sp0 + 32u) & ~15u, c.r[s1]);
                        ld128((sp0 + 16u) & ~15u, c.r[s0]);
                        c.budget -= 6;
                        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
                    }
                    li(c, v0, ld32((reg(c, s0) + 1996u)));
                    c.r[a1].d[0] = 0ull + 0ull;
                    c.budget -= 4;
                    li(c, a0, reg(c, v0) + 192u); CALL(0x00155110u, 0x0027D5E8u);
                    c.budget -= 2;
                    li(c, a0, ld32((reg(c, s0) + 1996u))); CALL(0x002A7C70u, 0x0027D5F0u);
                    li(c, a0, ld32((reg(c, s0) + 1996u)));
                    c.budget -= 3;
                    c.r[s1].d[0] = ld16((reg(c, a0) + 16524u)); CALL(0x002B0C20u, 0x0027D5FCu);
                    c.r[v0].d[0] = ld16((reg(c, v0) + 60u));
                    c.r[a3].d[0] = c.r[s1].d[0] + 0ull;
                    st32((sp0 + 220u), reg(c, v0));
                    li(c, a0, ld32((reg(c, s0) + 1980u)));
                    li(c, a2, ld32((reg(c, s0) + 1996u)));
                    c.budget -= 7;
                    li(c, a1, sp0 + 220u); CALL(0x001D42A0u, 0x0027D618u);
                    li(c, v1, ld32((reg(c, s0) + 1992u)));
                    li(c, v0, ld32((reg(c, s0) + 1996u)));
                    li(c, a1, ld32((reg(c, v1) + 16620u)));
                    li(c, a2, ld32((reg(c, v0) + 16620u)));
                    c.budget -= 6;
                    li(c, a0, ld32((reg(c, s0) + 1980u))); CALL(0x001D4480u, 0x0027D630u);
                    li(c, a1, ld32((reg(c, s0) + 116u)));
                    li(c, a2, ld32((reg(c, s0) + 124u)));
                    c.budget -= 4;
                    li(c, a0, ld32((reg(c, s0) + 1980u))); CALL(0x001D1880u, 0x0027D640u);
                    c.r[v0].sd[0] = sx(0x00470000u);
                    li(c, v1, ld32((reg(c, s0) + 1996u)));
                    c.f[4] = ld32((reg(c, v0) - 2064u));
                    li(c, a1, 0u + 9u);
                    c.f[0] = 0u;
                    c.f[3] = ld32((reg(c, v1) + 16324u));
                    li(c, a0, reg(c, v1) + 16224u);
                    c.r[v0].sd[0] = sx(0x43480000u);
                    c.f[2] = reg(c, v0);
                    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[4]);
                    c.r[v0].sd[0] = sx(0x00470000u);
                    c.f[1] = ld32((reg(c, v0) - 2056u));
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[4]);
                    c.f[1] = fp::ee::div(c.fcr31, c.f[3], c.f[2]);
                    c.budget -= 18;
                    c.f[20] = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[1]); CALL(0x002B3C50u, 0x0027D688u);
                    c.budget -= 2;
                    if (c.r[v0].d[0] != 0ull) {
                        c.r[v0].sd[0] = sx(0x40000000u);
                        c.f[0] = reg(c, v0);
                        c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                        c.budget -= 4;
                    }
                    li(c, v0, ld32((reg(c, s0) + 1980u)));
                    c.budget -= 3;
                    st32((reg(c, v0) + 252u), c.f[20]); CALL(0x001363C0u, 0x0027D6ACu);
                    li(c, a1, ld32((reg(c, v0) + 8u)));
                    c.budget -= 3;
                    if (c.r[a1].d[0] != 0ull) {
                        li(c, a1, reg(c, a1) + 672u);
                        c.budget -= 1;
                    }
                    li(c, v1, ld32((reg(c, s0) + 128u)));
                    c.r[v0].sd[0] = sx(0x00460000u);
                    li(c, a0, ld32((reg(c, v1))));
                    c.budget -= 5;
                    c.f[12] = ld32((reg(c, v0) + 21712u)); CALL(0x00188E40u, 0x0027D6D0u);
                    c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
                    li(c, v1, reg(c, v1) + 1u);
                    c.budget -= 4;
                    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
                    c.budget -= 2;
                    c.r[ra].d[0] = ld64((sp0 + 64u));
                    c.f[20] = ld32((sp0));
                    ld128((sp0 + 48u) & ~15u, c.r[s2]);
                    ld128((sp0 + 32u) & ~15u, c.r[s1]);
                    ld128((sp0 + 16u) & ~15u, c.r[s0]);
                    c.budget -= 6;
                    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
                }
                li(c, v1, ld32((reg(c, s0) + 128u)));
                c.r[v0].sd[0] = sx(0x00510000u);
                li(c, a0, ld32((reg(c, v1))));
                c.budget -= 5;
                c.f[12] = ld32((reg(c, v0) + 5904u)); CALL(0x00188AC0u, 0x0027D6F4u);
                li(c, v1, ld32((reg(c, s0) + 1996u)));
                c.r[v0].sd[0] = sx(0x00470000u);
                li(c, a0, ld32((reg(c, s0) + 1980u)));
                li(c, v0, reg(c, v0) + 448u);
                c.r[v1].d[0] = ld16((reg(c, v1) + 16524u));
                li(c, v1, reg(c, v1) << 2);
                c.budget -= 8;
                li(c, a1, reg(c, v0) + reg(c, v1)); CALL(0x001D0700u, 0x0027D714u);
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[ra].d[0] = ld64((sp0 + 64u));
                    c.budget -= 1;
                    c.f[20] = ld32((sp0));
                    ld128((sp0 + 48u) & ~15u, c.r[s2]);
                    ld128((sp0 + 32u) & ~15u, c.r[s1]);
                    ld128((sp0 + 16u) & ~15u, c.r[s0]);
                    c.budget -= 6;
                    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
                }
                li(c, v1, 0u + 20u);
                c.budget -= 3;
                st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
                c.budget -= 2;
                c.r[ra].d[0] = ld64((sp0 + 64u));
                c.f[20] = ld32((sp0));
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 6;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
            }
            li(c, v0, ld32((reg(c, s0) + 1980u)));
            c.r[v0].d[0] = ld8((reg(c, v0) + 334u));
            c.budget -= 4;
            { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0027DA28; } }
            c.budget -= 2;
            CALL(0x001363C0u, 0x0027D740u);
            li(c, a1, ld32((reg(c, v0) + 8u)));
            c.budget -= 3;
            if (c.r[a1].d[0] != 0ull) {
                li(c, a1, reg(c, a1) + 672u);
                c.budget -= 1;
            }
            li(c, v1, ld32((reg(c, s0) + 128u)));
            c.r[v0].sd[0] = sx(0x00460000u);
            li(c, a0, ld32((reg(c, v1))));
            c.budget -= 5;
            c.f[12] = ld32((reg(c, v0) + 21712u)); CALL(0x00189000u, 0x0027D764u);
            st8((reg(c, s0) + 2192u), static_cast<std::uint8_t>(0u));
            c.budget -= 1;
            li(c, a1, ld32((reg(c, s0) + 116u)));
            c.budget -= 3;
            li(c, a0, ld32((reg(c, s0) + 1980u))); CALL(0x001D1780u, 0x0027D774u);
            li(c, v0, ld32((reg(c, s0) + 128u)));
            c.f[12] = 0u;
            c.budget -= 4;
            li(c, a0, ld32((reg(c, v0)))); CALL(0x00188AC0u, 0x0027D784u);
            c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
            li(c, v1, reg(c, v1) + 1u);
            c.budget -= 4;
            st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 64u));
            c.f[20] = ld32((sp0));
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 6;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
        }
    }
    li(c, a0, ld32((reg(c, s0) + 1980u)));
    li(c, t9, ld32((reg(c, a0) + 192u)));
    li(c, t9, ld32((reg(c, t9) + 68u)));
    c.budget -= 5;
    VCALL(0x0027D7A8u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 64u));
        c.budget -= 1;
        c.f[20] = ld32((sp0));
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 6;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
    }
    li(c, a0, ld32((reg(c, s0) + 1980u)));
    li(c, t9, ld32((reg(c, a0) + 192u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x0027D7C4u);
    li(c, v1, ld32((reg(c, s0) + 2200u)));
    li(c, v0, 0u - 1u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0027DAA8; } }
L_0027D7D4:;
    li(c, a0, ld32((reg(c, s0) + 136u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, a0) + 68u)));
        li(c, t9, ld32((reg(c, t9) + 116u)));
        c.budget -= 4;
        li(c, a1, 0u + 1u); VCALL(0x0027DB04u);
        c.budget -= 2;
        li(c, v0, ld32((reg(c, s0) + 2196u)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0027D7E4u | kUnwind; return true; }
    } else {
        li(c, v0, ld32((reg(c, s0) + 2196u)));
        c.budget -= 1;
    }
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        CALL(0x001363C0u, 0x0027DB14u);
        c.budget -= 2;
        CALL(0x001363C0u, 0x0027DB1Cu);
        li(c, a1, ld32((reg(c, s0) + 2196u)));
        c.budget -= 3;
        li(c, a0, ld32((reg(c, v0) + juego::reproductor_flujos))); CALL(0x001CEAA0u, 0x0027DB28u);
        st32((reg(c, s0) + 2200u), reg(c, v0));
        li(c, s1, ld32((reg(c, s0) + 2200u)));
        li(c, v0, 0u - 1u);
        c.budget -= 5;
        { const bool t = c.r[s1].d[0] == c.r[v0].d[0];  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027D7ECu | kUnwind; return true; } goto L_0027D7EC; } }
        c.budget -= 2;
        CALL(0x001363C0u, 0x0027DB44u);
        c.budget -= 2;
        CALL(0x001363C0u, 0x0027DB4Cu);
        c.budget -= 2;
        { const bool t = c.r[s1].sd[0] < 0; li(c, s2, ld32((reg(c, v0) + juego::reproductor_flujos)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027D7ECu | kUnwind; return true; } goto L_0027D7EC; } }
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
        c.f[12] = reg(c, v0);
        c.budget -= 5;
        c.r[a1].d[0] = c.r[s1].d[0] + 0ull; CALL(0x001CE930u, 0x0027DB68u);
        li(c, v1, ld32((reg(c, s2) + 4u)));
        li(c, v0, reg(c, s1) << 2);
        li(c, a0, reg(c, v0) + reg(c, s1));
        li(c, a1, 0u + 1u);
        c.r[v0].sd[0] = sx(0x40000000u);
        li(c, a0, reg(c, a0) << 3);
        c.f[12] = reg(c, v0);
        c.budget -= 9;
        li(c, a0, reg(c, v1) + reg(c, a0)); CALL(0x001CF5B0u, 0x0027DB8Cu);
        c.budget -= 2;
        { const bool t = 0ull == 0ull; li(c, a0, ld32((reg(c, s0) + 112u)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027D7F0u | kUnwind; return true; } goto L_0027D7F0; } }
    }
L_0027D7EC:;
    li(c, a0, ld32((reg(c, s0) + 112u)));
    c.budget -= 1;
L_0027D7F0:;
    c.budget -= 2;
    if (c.r[a0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x00470000u);
        c.budget -= 3;
        c.f[12] = ld32((reg(c, v0) + 8u)); CALL(0x0015E490u, 0x0027D804u);
    }
    li(c, a0, ld32((reg(c, s0) + 124u)));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_0027DB94; } }
    c.r[v0].sd[0] = sx(0x00470000u);
    c.budget -= 3;
    c.f[12] = ld32((reg(c, v0) + 8u)); CALL(0x0015E490u, 0x0027D81Cu);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[a0].d[0] = c.r[s0].d[0] + 0ull;  if (t) { goto L_0027DB98; } }
L_0027D838:;
    li(c, v0, ld32((reg(c, s0) + 1992u)));
    c.budget -= 3;
    li(c, a0, reg(c, v0) + 17744u); CALL(0x00292FD0u, 0x0027D844u);
    c.r[t0].sd[0] = sx(0x3F800000u);
    c.budget -= 1;
L_0027D848:;
    c.r[v0].sd[0] = sx(0xBF800000u);
    st32((sp0 + 192u), 0u);
    li(c, a1, sp0 + 144u);
    st32((sp0 + 196u), reg(c, v0));
    li(c, a2, sp0 + 128u);
    st32((sp0 + 200u), 0u);
    li(c, a3, sp0 + 192u);
    st32((sp0 + 204u), reg(c, t0));
    li(c, v1, ld32((reg(c, s0) + 1996u)));
    li(c, v0, ld32((reg(c, s0) + 1992u)));
    st32((sp0 + 160u), 0u);
    st32((sp0 + 164u), 0u);
    st32((sp0 + 168u), 0u);
    st32((sp0 + 172u), reg(c, t0));
    li(c, v1, ld32((reg(c, v1) + 80u)));
    li(c, s1, ld32((reg(c, v0) + 80u)));
    c.f[1] = ld32((reg(c, v1) + 56u));
    ld128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
    c.f[0] = ld32((reg(c, v1) + 48u));
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    st128((sp0 + 160u) & ~15u, c.r[v0]);
    st32((sp0 + 128u), c.f[0]);
    st32((sp0 + 136u), c.f[1]);
    st32((sp0 + 140u), reg(c, t0));
    c.f[1] = ld32((sp0 + 160u));
    st32((sp0 + 156u), reg(c, t0));
    c.f[0] = ld32((sp0 + 168u));
    st32((sp0 + 132u), 0u);
    st32((sp0 + 148u), 0u);
    st32((sp0 + 144u), c.f[1]);
    c.budget -= 32;
    st32((sp0 + 152u), c.f[0]); CALL(0x00145610u, 0x0027D8C8u);
    c.f[0] = ld32((sp0 + 164u));
    c.r[t0].sd[0] = sx(0x3F800000u);
    c.r[v0].sd[0] = sx(0xBF800000u);
    st32((sp0 + 112u), 0u);
    st32((sp0 + 116u), 0u);
    li(c, a1, sp0 + 96u);
    st32((sp0 + 120u), 0u);
    li(c, a2, sp0 + 80u);
    st32((sp0 + 124u), reg(c, t0));
    li(c, a3, sp0 + 176u);
    st32((reg(c, s1) + 52u), c.f[0]);
    st32((sp0 + 180u), reg(c, v0));
    st32((sp0 + 176u), 0u);
    st32((sp0 + 184u), 0u);
    st32((sp0 + 188u), reg(c, t0));
    li(c, v1, ld32((reg(c, s0) + 1992u)));
    li(c, v0, ld32((reg(c, s0) + 1996u)));
    li(c, v1, ld32((reg(c, v1) + 80u)));
    li(c, s1, ld32((reg(c, v0) + 80u)));
    c.f[1] = ld32((reg(c, v1) + 56u));
    ld128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
    c.f[0] = ld32((reg(c, v1) + 48u));
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    st128((sp0 + 112u) & ~15u, c.r[v0]);
    st32((sp0 + 80u), c.f[0]);
    st32((sp0 + 88u), c.f[1]);
    st32((sp0 + 92u), reg(c, t0));
    c.f[1] = ld32((sp0 + 112u));
    st32((sp0 + 108u), reg(c, t0));
    c.f[0] = ld32((sp0 + 120u));
    st32((sp0 + 84u), 0u);
    st32((sp0 + 100u), 0u);
    st32((sp0 + 96u), c.f[1]);
    c.budget -= 35;
    st32((sp0 + 104u), c.f[0]); CALL(0x00145610u, 0x0027D954u);
    c.f[0] = ld32((sp0 + 116u));
    st32((reg(c, s1) + 52u), c.f[0]);
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s0) + 1996u))); CALL(0x002A7CD0u, 0x0027D964u);
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 1;
    { bool again;
    do {
        c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
        li(c, a1, ld32((reg(c, s0) + 120u)));
        li(c, v0, reg(c, v1) << 5);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, s0) + reg(c, v0));
        li(c, t9, ld32((reg(c, v0) + 288u)));
        li(c, t9, ld32((reg(c, t9) + 36u)));
        c.budget -= 10;
        li(c, a0, reg(c, v0) + 276u); VCALL(0x0027D990u);
        li(c, v0, reg(c, s1) + 1u);
        c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027D968u | kUnwind; return true; } }
    } while (again); }
    li(c, a0, ld32((reg(c, s0) + 1160u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, a0) + 56u)));
        li(c, a2, ld32((reg(c, s0) + 120u)));
        li(c, t9, ld32((reg(c, t9) + 128u)));
        c.budget -= 5;
        li(c, a1, ld32((reg(c, s0) + 116u))); VCALL(0x0027D9C4u);
    }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 1156u))); CALL(0x002921C0u, 0x0027D9CCu);
    li(c, a0, reg(c, s0) + 544u);
    c.budget -= 3;
    li(c, a1, reg(c, s0) + 848u); CALL(0x0027DBF0u, 0x0027D9D8u);
    st32((reg(c, s0) + 1996u), 0u);
    c.r[a0].sd[0] = sx(0x3F800000u);
    st32((reg(c, s0) + 1992u), 0u);
    li(c, v1, 0u + 1u);
    st32((reg(c, s0) + 104u), 0u);
    st32((reg(c, s0) + 100u), 0u);
    st8((reg(c, s0) + 96u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s0) + 84u), reg(c, a0));
    li(c, a0, ld32((reg(c, s0) + 1156u)));
    li(c, a1, ld32((reg(c, a0) + 84u)));
    c.r[a0].d[0] = ld16((reg(c, a1) + 66u));
    c.r[a0].d[0] = c.r[a0].d[0] | 2ull;
    st16((reg(c, a1) + 66u), static_cast<std::uint16_t>(reg(c, a0)));
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));
    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(0u));
    st32((reg(c, s0) + 2216u), 0u);
    st32((reg(c, s0) + 2220u), 0u);
    st32((reg(c, s0) + 2224u), 0u);
    c.budget -= 18;
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
L_0027DA28:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 1996u))); CALL(0x002A4E20u, 0x0027DA30u);
    li(c, a0, ld32((reg(c, s0) + 1996u)));
    c.r[v0].d[0] = ld16((reg(c, a0) + 16524u));
    li(c, v0, reg(c, v0) + 1u);
    st16((reg(c, a0) + 16524u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[at].d[0] = c.r[v0].sd[0] < 4ll ? 1ull : 0ull;
    c.budget -= 8;
    { const bool t = c.r[at].d[0] == 0ull; li(c, v1, reg(c, a0) + 16224u);
        if (t) {
            li(c, v0, 0u + 4u);
            c.budget -= 3;
            st16((reg(c, v1) + 300u), static_cast<std::uint16_t>(reg(c, v0)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0027DA50u | kUnwind; return true; }
        }
    }
    li(c, v1, ld32((reg(c, s0) + 1996u)));
    c.r[v0].sd[0] = sx(0x00480000u);
    c.r[a1].d[0] = ld16((reg(c, v0) + 1816u));
    c.budget -= 5;
    li(c, a0, reg(c, v1) + 16532u); CALL(0x003B5340u, 0x0027DA64u);
    c.budget -= 2;
    CALL(0x001363C0u, 0x0027DA6Cu);
    li(c, a1, ld32((reg(c, v0) + 8u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    li(c, v1, ld32((reg(c, s0) + 128u)));
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, a0, ld32((reg(c, v1))));
    c.budget -= 5;
    c.f[12] = ld32((reg(c, v0) + 21712u)); CALL(0x00188E40u, 0x0027DA90u);
    li(c, v0, 0u + 1u);
    c.budget -= 3;
    st8((reg(c, s0) + 2192u), static_cast<std::uint8_t>(reg(c, v0)));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0027D768u | kUnwind; return true; }
    li(c, a1, ld32((reg(c, s0) + 116u)));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s0) + 1980u))); CALL(0x001D1780u, 0x0027D774u);
    li(c, v0, ld32((reg(c, s0) + 128u)));
    c.f[12] = 0u;
    c.budget -= 4;
    li(c, a0, ld32((reg(c, v0)))); CALL(0x00188AC0u, 0x0027D784u);
    c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
L_0027DAA8:;
    st32((sp0 + 216u), 0u);
    c.budget -= 3;
    li(c, s1, ld32((reg(c, s0) + 2200u))); CALL(0x001363C0u, 0x0027DAB4u);
    c.budget -= 2;
    CALL(0x001363C0u, 0x0027DABCu);
    c.budget -= 2;
    { const bool t = c.r[s1].sd[0] >= 0; li(c, v0, ld32((reg(c, v0) + juego::reproductor_flujos)));
        if (t) {
            li(c, v0, ld32((reg(c, v0) + 4u)));
            li(c, v1, reg(c, s1) << 2);
            li(c, v1, reg(c, v1) + reg(c, s1));
            li(c, a1, sp0 + 216u);
            li(c, v1, reg(c, v1) << 3);
            c.budget -= 7;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF3B0u, 0x0027DAECu);
            c.budget -= 2;
            li(c, v0, 0u - 1u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0027DAC8u | kUnwind; return true; }
        } else {
            li(c, v0, 0u - 1u);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 2200u), reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027D7D4u | kUnwind; return true; } goto L_0027D7D4; } }
L_0027DB94:;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 1;
L_0027DB98:;
    c.budget -= 2;
    CALL(0x0027FA90u, 0x0027DBA0u);
    li(c, a1, ld32((reg(c, s0) + 1992u)));
    li(c, a0, reg(c, s0) + 2032u);
    c.budget -= 4;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x0027B7C0u, 0x0027DBB0u);
    li(c, a1, ld32((reg(c, s0) + 1996u)));
    li(c, a0, reg(c, s0) + 2112u);
    c.budget -= 4;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x0027B7C0u, 0x0027DBC0u);
    c.r[v0].d[0] = ld8((reg(c, s0) + 2192u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027D838u | kUnwind; return true; } goto L_0027D838; } }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 1996u)));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0027D828u | kUnwind; return true; }
    c.budget -= 2;
    li(c, a1, 0u + 1u); CALL(0x00294800u, 0x0027D830u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[t0].sd[0] = sx(0x3F800000u);  if (t) { goto L_0027D848; } }
}

// ---- bloque 51 ---------------------------------------------------------------------------------------------------------

// FUN_0027DBF0(a0, a1): copia campos de *a1 a *a0: 12 bytes de +0, 13 words desde +12, u16 +64, float +68; llama *(*(a1+76)+8)(a1+72), luego
// *(*(a0+76)+12)(a0+72) con f12 = f0 tal como lo deja la primera; igual con +84/+80; sigue con float +88, 16 bytes de +96 y +112, floats +128 y +132, u8 +136
// y +144, 6 bytes desde +145 y 14 bytes desde +151 (de a 2), u8 +165 y +166, 16 bytes de +176, u16 +192, 16 bytes de +208, float +224, u16 +228,
// float +232, 16 bytes de +240, +256 y +272, u8 +288 y +289. Deja a0 en v0. Evidencia: traduccion. Confianza: baja.
bool object_copy_fields_and_call_children(Cpu &c, std::uint32_t depth) {
    enter(c, 48, 32);
    li(c, v1, 13u);
    save(c, s1, 16);
    save(c, s0, 0);
    move(c, s1, a0);
    c.f[0] = ld32(reg(c, a1));
    move(c, s0, a1);
    li(c, a2, reg(c, s1) + 12u);
    li(c, a3, reg(c, s0) + 12u);
    st32(reg(c, a0), c.f[0]);
    c.f[0] = ld32(reg(c, a1) + 4u);
    st32(reg(c, a0) + 4u, c.f[0]);
    li(c, v0, ld32(reg(c, a1) + 8u));
    st32(reg(c, a0) + 8u, reg(c, v0));
    c.budget -= 15;
    for (;;) {
        li(c, v0, ld32(reg(c, a3)));
        li(c, v1, reg(c, v1) - 1u);
        st32(reg(c, a2), reg(c, v0));
        li(c, a3, reg(c, a3) + 4u);
        li(c, a2, reg(c, a2) + 4u);
        c.budget -= 7;
        if (c.r[v1].sd[0] > 0) {
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x0027DC2Cu | kUnwind;
                return true;
            }
            continue;
        }
        break;
    }
    c.r[v0].d[0] = ld16(reg(c, s0) + 64u);
    st16(reg(c, s1) + 64u, static_cast<std::uint16_t>(reg(c, v0)));
    c.f[0] = ld32(reg(c, s0) + 68u);
    st32(reg(c, s1) + 68u, c.f[0]);
    li(c, t9, ld32(reg(c, s0) + 76u));
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 8;
    li(c, a0, reg(c, s0) + 72u);
    if (!jalv(c, 0x0027DC68u, depth)) return true;
    li(c, t9, ld32(reg(c, s1) + 76u));
    c.f[12] = c.f[0];
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 5;
    li(c, a0, reg(c, s1) + 72u);
    if (!jalv(c, 0x0027DC7Cu, depth)) return true;
    li(c, t9, ld32(reg(c, s0) + 84u));
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 80u);
    if (!jalv(c, 0x0027DC8Cu, depth)) return true;
    li(c, t9, ld32(reg(c, s1) + 84u));
    c.f[12] = c.f[0];
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 5;
    li(c, a0, reg(c, s1) + 80u);
    if (!jalv(c, 0x0027DCA0u, depth)) return true;
    c.f[0] = ld32(reg(c, s0) + 88u);
    li(c, a2, reg(c, s0) + 145u);
    li(c, a1, reg(c, s1) + 145u);
    li(c, a0, 3u);
    st32(reg(c, s1) + 88u, c.f[0]);
    ld128((reg(c, s0) + 96u) & ~15u, c.r[v0]);
    st128((reg(c, s1) + 96u) & ~15u, c.r[v0]);
    ld128((reg(c, s0) + 112u) & ~15u, c.r[v0]);
    st128((reg(c, s1) + 112u) & ~15u, c.r[v0]);
    c.f[0] = ld32(reg(c, s0) + 128u);
    st32(reg(c, s1) + 128u, c.f[0]);
    c.f[0] = ld32(reg(c, s0) + 132u);
    st32(reg(c, s1) + 132u, c.f[0]);
    c.r[v0].d[0] = ld8(reg(c, s0) + 136u);
    st8(reg(c, s1) + 136u, static_cast<std::uint8_t>(reg(c, v0)));
    c.r[v0].d[0] = ld8(reg(c, s0) + 144u);
    st8(reg(c, s1) + 144u, static_cast<std::uint8_t>(reg(c, v0)));
    c.budget -= 17;
    for (int pass = 0; pass < 2; ++pass) {
        const std::uint32_t pc = pass == 0 ? 0x0027DCE4u : 0x0027DD10u;
        for (;;) {
            c.r[v1].sd[0] = static_cast<std::int8_t>(ld8(reg(c, a2)));
            li(c, a0, reg(c, a0) - 1u);
            c.r[v0].sd[0] = static_cast<std::int8_t>(ld8(reg(c, a2) + 1u));
            st8(reg(c, a1), static_cast<std::uint8_t>(reg(c, v1)));
            li(c, a2, reg(c, a2) + 2u);
            st8(reg(c, a1) + 1u, static_cast<std::uint8_t>(reg(c, v0)));
            c.budget -= 8;
            const bool again = c.r[a0].sd[0] > 0;
            li(c, a1, reg(c, a1) + 2u);
            if (again) {
                if (c.budget < 0 && preempt(c)) {
                    c.pc = pc | kUnwind;
                    return true;
                }
                continue;
            }
            break;
        }
        if (pass == 0) {
            li(c, a2, reg(c, s0) + 151u);
            li(c, a1, reg(c, s1) + 151u);
            li(c, a0, 7u);
            c.budget -= 3;
        }
    }
    c.r[v1].d[0] = ld8(reg(c, s0) + 165u);
    move(c, v0, s1);
    st8(reg(c, s1) + 165u, static_cast<std::uint8_t>(reg(c, v1)));
    c.r[v1].d[0] = ld8(reg(c, s0) + 166u);
    st8(reg(c, s1) + 166u, static_cast<std::uint8_t>(reg(c, v1)));
    ld128((reg(c, s0) + 176u) & ~15u, c.r[v1]);
    st128((reg(c, s1) + 176u) & ~15u, c.r[v1]);
    c.r[v1].d[0] = ld16(reg(c, s0) + 192u);
    st16(reg(c, s1) + 192u, static_cast<std::uint16_t>(reg(c, v1)));
    ld128((reg(c, s0) + 208u) & ~15u, c.r[v1]);
    st128((reg(c, s1) + 208u) & ~15u, c.r[v1]);
    c.f[0] = ld32(reg(c, s0) + 224u);
    st32(reg(c, s1) + 224u, c.f[0]);
    c.r[v1].d[0] = ld16(reg(c, s0) + 228u);
    st16(reg(c, s1) + 228u, static_cast<std::uint16_t>(reg(c, v1)));
    c.f[0] = ld32(reg(c, s0) + 232u);
    st32(reg(c, s1) + 232u, c.f[0]);
    ld128((reg(c, s0) + 240u) & ~15u, c.r[v1]);
    st128((reg(c, s1) + 240u) & ~15u, c.r[v1]);
    ld128((reg(c, s0) + 256u) & ~15u, c.r[v1]);
    st128((reg(c, s1) + 256u) & ~15u, c.r[v1]);
    ld128((reg(c, s0) + 272u) & ~15u, c.r[v1]);
    st128((reg(c, s1) + 272u) & ~15u, c.r[v1]);
    c.r[v1].d[0] = ld8(reg(c, s0) + 288u);
    st8(reg(c, s1) + 288u, static_cast<std::uint8_t>(reg(c, v1)));
    c.r[v1].d[0] = ld8(reg(c, s0) + 289u);
    st8(reg(c, s1) + 289u, static_cast<std::uint8_t>(reg(c, v1)));
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 32;
    return leave(c, 48);
}

// FUN_0027E360: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1363C0, 145610, 155110, 156540, 15A210, 15A280, 15E490, 15F010, 188AC0, 1C96B0, 1C9A50, 1CF0F0, 1D06D0, 1D4480, 1D4490, 1D4E10, 27B7C0, 27B8A0, 27BA70, 27DBF0, 27F5B0, 27F980, 27FA90, 281200, 288BA0, 289400, 28A510, 28A690, 28D970, 28F6B0, 292140, 2921C0, 2929E0, 292CA0, 294180, 2941B0, 295660, 297940, 29DE50, 2A3B70, 2A4B40, 2A51D0, 2A7C70, 2A7CD0, 2AF500, 2AFA30, 2B0C20, 2B3C50, 3189D0, 322CE0, 322D30, 3B50F0, 3B5340; 22 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool battle_phase_bba_scene_0027E360(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 496u); sp0 = reg(c, sp);
    li(c, v1, 0u + 15u);
    st64((sp0 + 144u), c.r[ra].d[0]);
    st128((sp0 + 128u) & ~15u, c.r[s3]);
    st128((sp0 + 112u) & ~15u, c.r[s2]);
    st128((sp0 + 96u) & ~15u, c.r[s1]);
    st128((sp0 + 80u) & ~15u, c.r[s0]);
    st32((sp0 + 72u), c.f[22]);
    st32((sp0 + 68u), c.f[21]);
    st32((sp0 + 64u), c.f[20]);
    c.r[a2].d[0] = ld16((reg(c, a0) + 60u));
    c.budget -= 13;
    { const bool t = c.r[a2].d[0] == c.r[v1].d[0]; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;  if (t) { goto L_0027EBFC; } }
    li(c, v1, 0u + 14u);
    c.budget -= 3;
    { const bool t = c.r[a2].d[0] == c.r[v1].d[0];  if (t) { goto L_0027EB60; } }
    li(c, v1, 0u + 13u);
    c.budget -= 3;
    { const bool t = c.r[a2].d[0] == c.r[v1].d[0];  if (t) { goto L_0027EAC4; } }
    li(c, v1, 0u + 12u);
    c.budget -= 3;
    { const bool t = c.r[a2].d[0] == c.r[v1].d[0];  if (t) { goto L_0027EA4C; } }
    li(c, v1, 0u + 11u);
    c.budget -= 3;
    { const bool t = c.r[a2].d[0] == c.r[v1].d[0];  if (t) { goto L_0027E84C; } }
    li(c, v1, 0u + 10u);
    c.budget -= 3;
    { const bool t = c.r[a2].d[0] == c.r[v1].d[0];  if (t) { goto L_0027E6EC; } }
    li(c, a1, 0u + 1u);
    c.budget -= 3;
    { const bool t = c.r[a2].d[0] == c.r[a1].d[0];  if (t) { goto L_0027E524; } }
    c.budget -= 2;
    if (c.r[a2].d[0] != 0ull) {
        c.budget -= 2;
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 144u));
        c.f[22] = ld32((sp0 + 72u));
        ld128((sp0 + 128u) & ~15u, c.r[s3]);
        c.f[21] = ld32((sp0 + 68u));
        ld128((sp0 + 112u) & ~15u, c.r[s2]);
        c.f[20] = ld32((sp0 + 64u));
        ld128((sp0 + 96u) & ~15u, c.r[s1]);
        ld128((sp0 + 80u) & ~15u, c.r[s0]);
        c.budget -= 9;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 496u);  c.pc = to; return true; }
    }
    li(c, v0, ld32((reg(c, s0) + 1156u)));
    c.r[v1].d[0] = ld16((reg(c, s0) + 2000u));
    li(c, s1, ld32((reg(c, v0) + 76u)));
    c.r[v1].d[0] = c.r[v1].d[0] ^ 9ull;
    c.budget -= 6;
    { const bool t = c.r[s1].d[0] == 0ull; c.r[s2].d[0] = c.r[v1].d[0] < static_cast<std::uint64_t>(1ll) ? 1ull : 0ull;
        if (!t) {
            li(c, a0, ld32((reg(c, s1) + 88u)));
            c.budget -= 3;
            if (c.r[a0].d[0] != 0ull) {
                c.budget -= 2;
                CALL(0x001C9A50u, 0x0027E418u);
            }
            st32((sp0 + 488u), 0u);
            c.r[v1].d[0] = ld16((reg(c, s1) + 66u));
            c.r[v0].d[0] = c.r[v1].d[0] & 2ull;
            c.budget -= 5;
            { const bool t = c.r[v0].d[0] == 0ull; c.r[a0].d[0] = 0ull + 0ull;
                if (!t) {
                    c.r[v0].d[0] = c.r[v1].d[0] & 4ull;
                    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                    c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
                    c.budget -= 5;
                    if (c.r[v0].d[0] != 0ull) {
                        c.r[a0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                        c.budget -= 1;
                    }
                }
            }
            c.budget -= 2;
            if (c.r[a0].d[0] != 0ull) {
                li(c, a0, ld32((reg(c, s1) + 96u)));
                c.budget -= 3;
                if (c.r[a0].d[0] != 0ull) {
                    c.budget -= 2;
                    li(c, a1, sp0 + 488u); CALL(0x001C96B0u, 0x0027E460u);
                }
            }
        }
    }
    li(c, v0, ld32((reg(c, s0) + 1156u)));
    li(c, s1, ld32((reg(c, v0) + 80u)));
    c.budget -= 4;
    { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_0027ED24; } }
    li(c, a0, ld32((reg(c, s1) + 88u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a1, 0u + 1u); CALL(0x001C9A50u, 0x0027E484u);
    }
    st32((sp0 + 484u), 0u);
    c.r[v1].d[0] = ld16((reg(c, s1) + 66u));
    c.r[v0].d[0] = c.r[v1].d[0] & 2ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[a0].d[0] = 0ull + 0ull;
        if (!t) {
            c.r[v0].d[0] = c.r[v1].d[0] & 4ull;
            c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
            c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
            c.budget -= 5;
            if (c.r[v0].d[0] != 0ull) {
                c.r[a0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                c.budget -= 1;
            }
        }
    }
    c.budget -= 2;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_0027ED24; } }
    li(c, a0, ld32((reg(c, s1) + 96u)));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_0027ED24; } }
    c.budget -= 2;
    li(c, a1, sp0 + 484u); CALL(0x001C96B0u, 0x0027E4CCu);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[s1].d[0] = c.r[s2].d[0] & 255ull;  if (t) { goto L_0027ED28; } }
L_0027E4D4:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 1156u))); CALL(0x00292140u, 0x0027E4DCu);
L_0027E4DC:;
    li(c, a1, ld32((reg(c, s0) + 1992u)));
    c.budget -= 3;
    li(c, a0, reg(c, s0) + 2032u); CALL(0x0027B8A0u, 0x0027E4E8u);
    li(c, a1, ld32((reg(c, s0) + 1996u)));
    c.budget -= 3;
    li(c, a0, reg(c, s0) + 2112u); CALL(0x0027B8A0u, 0x0027E4F4u);
    li(c, a0, reg(c, s0) + 848u);
    c.budget -= 3;
    li(c, a1, reg(c, s0) + 544u); CALL(0x0027DBF0u, 0x0027E500u);
    c.budget -= 2;
    if (c.r[s1].d[0] == 0ull) {
        c.r[v0].d[0] = ld16((reg(c, s0) + 60u));
        li(c, v0, reg(c, v0) + 1u);
        st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v0)));
        c.budget -= 5;
        st32((reg(c, s0) + 2208u), 0u);
    } else {
        li(c, v0, 0u + 10u);
        st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v0)));
        c.budget -= 2;
    }
L_0027E524:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00281200u, 0x0027E52Cu);
    c.r[a0].sd[0] = sx(0x00470000u);
    c.r[v1].sd[0] = sx(0x00470000u);
    c.r[a2].d[0] = ld16((reg(c, a0) - 392u));
    c.budget -= 5;
    { const bool t = c.r[a2].sd[0] < 0; c.f[4] = ld32((reg(c, v1) - 408u));
        if (!t) {
            c.f[0] = reg(c, a2);
            c.budget -= 3;
            c.f[3] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, a0, reg(c, a2) >> 1);
            c.r[v1].d[0] = c.r[a2].d[0] & 1ull;
            c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
            c.f[0] = reg(c, a0);
            c.f[3] = fp::cvt_s_w(c.f[0]);
            c.f[3] = fp::ee::add(c.fcr31, c.f[3], c.f[3]);
            c.budget -= 7;
        }
    }
    c.f[2] = ld32((reg(c, s0) + 2208u));
    c.r[v1].sd[0] = sx(0x00470000u);
    c.f[1] = ld32((reg(c, v1) - 400u));
    c.r[a1].sd[0] = sx(0x3F800000u);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[4]);
    c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[3]);
    st32((reg(c, s0) + 104u), 0u);
    st32((reg(c, s0) + 100u), 0u);
    c.r[v1].sd[0] = sx(0x00510000u);
    st8((reg(c, s0) + 96u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s0) + 84u), reg(c, a1));
    st32((reg(c, s0) + 104u), 0u);
    st32((reg(c, s0) + 100u), 0u);
    st8((reg(c, s0) + 96u), static_cast<std::uint8_t>(0u));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[4], c.f[1]);
    c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[0], c.f[2]);
    st32((reg(c, s0) + 84u), c.f[0]);
    st32((reg(c, s0) + 316u), 0u);
    st32((reg(c, s0) + 312u), 0u);
    st8((reg(c, s0) + 308u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s0) + 296u), reg(c, a1));
    st32((reg(c, s0) + 316u), 0u);
    st32((reg(c, s0) + 312u), 0u);
    st8((reg(c, s0) + 308u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s0) + 296u), reg(c, a1));
    st32((reg(c, s0) + 448u), 0u);
    st32((reg(c, s0) + 444u), 0u);
    st8((reg(c, s0) + 440u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s0) + 428u), reg(c, a1));
    st32((reg(c, s0) + 448u), 0u);
    st32((reg(c, s0) + 444u), 0u);
    st8((reg(c, s0) + 440u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s0) + 428u), reg(c, a1));
    li(c, a0, ld32((reg(c, s0) + 1992u)));
    st32((reg(c, a0) + 40u), 0u);
    st32((reg(c, a0) + 36u), 0u);
    st8((reg(c, a0) + 32u), static_cast<std::uint8_t>(0u));
    st32((reg(c, a0) + 20u), reg(c, a1));
    li(c, a0, ld32((reg(c, s0) + 1992u)));
    st32((reg(c, a0) + 40u), 0u);
    st32((reg(c, a0) + 36u), 0u);
    st8((reg(c, a0) + 32u), static_cast<std::uint8_t>(0u));
    st32((reg(c, a0) + 20u), reg(c, a1));
    li(c, a0, ld32((reg(c, s0) + 1996u)));
    st32((reg(c, a0) + 40u), 0u);
    st32((reg(c, a0) + 36u), 0u);
    st8((reg(c, a0) + 32u), static_cast<std::uint8_t>(0u));
    st32((reg(c, a0) + 20u), reg(c, a1));
    li(c, a0, ld32((reg(c, s0) + 1996u)));
    st32((reg(c, a0) + 40u), 0u);
    st32((reg(c, a0) + 36u), 0u);
    st8((reg(c, a0) + 32u), static_cast<std::uint8_t>(0u));
    st32((reg(c, a0) + 20u), reg(c, a1));
    c.f[0] = ld32((reg(c, v1) + 5904u));
    c.f[1] = ld32((reg(c, s0) + 2208u));
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 60;
    { const bool t = c.r[a2].sd[0] < 0; st32((reg(c, s0) + 2208u), c.f[1]);
        if (!t) {
            c.f[0] = reg(c, a2);
            c.budget -= 3;
            c.f[0] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, a0, reg(c, a2) >> 1);
            c.r[v1].d[0] = c.r[a2].d[0] & 1ull;
            c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
            c.f[0] = reg(c, a0);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
            c.budget -= 7;
        }
    }
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 3;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.r[ra].d[0] = ld64((sp0 + 144u));
        c.budget -= 1;
        c.f[22] = ld32((sp0 + 72u));
        ld128((sp0 + 128u) & ~15u, c.r[s3]);
        c.f[21] = ld32((sp0 + 68u));
        ld128((sp0 + 112u) & ~15u, c.r[s2]);
        c.f[20] = ld32((sp0 + 64u));
        ld128((sp0 + 96u) & ~15u, c.r[s1]);
        ld128((sp0 + 80u) & ~15u, c.r[s0]);
        c.budget -= 9;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 496u);  c.pc = to; return true; }
    }
    st32((reg(c, s0) + 104u), 0u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((reg(c, s0) + 100u), 0u);
    st8((reg(c, s0) + 96u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s0) + 84u), reg(c, v0));
    c.budget -= 7;
    li(c, a0, ld32((reg(c, s0) + 1992u))); CALL(0x002941B0u, 0x0027E6A8u);
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 1996u))); CALL(0x00294180u, 0x0027E6B0u);
    li(c, a0, ld32((reg(c, s0) + 1156u)));
    li(c, v1, 0u - 1u);
    li(c, a1, ld32((reg(c, a0) + 84u)));
    c.r[a0].d[0] = ld16((reg(c, a1) + 66u));
    c.r[a0].d[0] = c.r[a0].d[0] & 65533ull;
    st16((reg(c, a1) + 66u), static_cast<std::uint16_t>(reg(c, a0)));
    li(c, s1, ld32((reg(c, s0) + 2200u)));
    c.budget -= 9;
    if (c.r[s1].d[0] != c.r[v1].d[0]) {
        c.budget -= 2;
        CALL(0x001363C0u, 0x0027ED40u);
        c.budget -= 2;
        CALL(0x001363C0u, 0x0027ED48u);
        c.budget -= 2;
        { const bool t = c.r[s1].sd[0] < 0; li(c, v1, ld32((reg(c, v0) + juego::reproductor_flujos)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027E6D4u | kUnwind; return true; } goto L_0027E6D4; } }
        li(c, v0, ld32((reg(c, v1) + 4u)));
        li(c, a1, 0u + 1u);
        li(c, v1, reg(c, s1) << 2);
        li(c, v1, reg(c, v1) + reg(c, s1));
        li(c, v1, reg(c, v1) << 3);
        c.budget -= 7;
        li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF0F0u, 0x0027ED6Cu);
        c.budget -= 2;
        { const bool t = 0ull == 0ull; li(c, a0, ld32((reg(c, s0) + 136u)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027E6D8u | kUnwind; return true; } goto L_0027E6D8; } }
    }
L_0027E6D4:;
    li(c, a0, ld32((reg(c, s0) + 136u)));
    c.budget -= 1;
L_0027E6D8:;
    c.budget -= 2;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, a0) + 68u)));
        li(c, t9, ld32((reg(c, t9) + 116u)));
        c.budget -= 4;
        li(c, a1, 0u + 1u); VCALL(0x0027ED84u);
        c.budget -= 2;
        li(c, v1, 0u + 10u);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0027E6E4u | kUnwind; return true; }
    } else {
        li(c, v1, 0u + 10u);
        c.budget -= 1;
    }
    c.budget -= 2;
    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    c.f[22] = ld32((sp0 + 72u));
    ld128((sp0 + 128u) & ~15u, c.r[s3]);
    c.f[21] = ld32((sp0 + 68u));
    ld128((sp0 + 112u) & ~15u, c.r[s2]);
    c.f[20] = ld32((sp0 + 64u));
    ld128((sp0 + 96u) & ~15u, c.r[s1]);
    ld128((sp0 + 80u) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 496u);  c.pc = to; return true; }
L_0027E6EC:;
    c.budget -= 2;
    CALL(0x0027F980u, 0x0027E6F4u);
    li(c, a0, ld32((reg(c, s0) + 1160u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.r[v1].d[0] = ld16((reg(c, s0) + 2000u));
        li(c, v0, 0u + 9u);
        c.budget -= 4;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            li(c, t9, ld32((reg(c, a0) + 56u)));
            li(c, a2, ld32((reg(c, s0) + 120u)));
            li(c, t9, ld32((reg(c, t9) + 136u)));
            c.budget -= 5;
            li(c, a1, ld32((reg(c, s0) + 116u))); VCALL(0x0027E724u);
        }
    }
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 1;
    { bool again;
    do {
        c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
        li(c, a1, ld32((reg(c, s0) + 120u)));
        li(c, v0, reg(c, v1) << 5);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, s0) + reg(c, v0));
        li(c, t9, ld32((reg(c, v0) + 288u)));
        li(c, t9, ld32((reg(c, t9) + 40u)));
        c.budget -= 10;
        li(c, a0, reg(c, v0) + 276u); VCALL(0x0027E750u);
        li(c, v0, reg(c, s1) + 1u);
        c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027E728u | kUnwind; return true; } }
    } while (again); }
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 476u), 0u);
    c.f[12] = reg(c, v0);
    st32((sp0 + 464u), reg(c, v0));
    st32((sp0 + 468u), reg(c, v0));
    st32((sp0 + 472u), reg(c, v0));
    li(c, v0, ld32((reg(c, s0) + 128u)));
    ld128((sp0 + 464u) & ~15u, c.r[a0]);
    li(c, v0, ld32((reg(c, v0))));
    st128((reg(c, v0) + 48u) & ~15u, c.r[a0]);
    li(c, v0, ld32((reg(c, s0) + 128u)));
    li(c, v1, ld32((reg(c, v0))));
    ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 32u) & ~15u, c.r[v0]);
    st32((reg(c, v1)), 0u);
    st128((reg(c, v1) + 16u) & ~15u, c.r[a0]);
    li(c, v0, ld32((reg(c, s0) + 128u)));
    li(c, v0, ld32((reg(c, v0))));
    st32((reg(c, v0) + 4u), 0u);
    li(c, v0, ld32((reg(c, s0) + 128u)));
    c.budget -= 22;
    li(c, a0, ld32((reg(c, v0)))); CALL(0x00188AC0u, 0x0027E7BCu);
    li(c, v0, ld32((reg(c, s0) + 1992u)));
    li(c, a1, reg(c, gp) - 30820u);
    li(c, t9, ld32((reg(c, v0) + 468u)));
    li(c, t9, ld32((reg(c, t9) + 212u)));
    c.budget -= 6;
    li(c, a0, reg(c, v0) + 192u); VCALL(0x0027E7D4u);
    li(c, v0, ld32((reg(c, s0) + 1996u)));
    li(c, a1, reg(c, gp) - 30816u);
    li(c, t9, ld32((reg(c, v0) + 468u)));
    li(c, t9, ld32((reg(c, t9) + 212u)));
    c.budget -= 6;
    li(c, a0, reg(c, v0) + 192u); VCALL(0x0027E7ECu);
    li(c, a0, ld32((reg(c, s0) + 132u)));
    c.budget -= 3;
    li(c, a1, reg(c, gp) - 30872u); CALL(0x0015A280u, 0x0027E7F8u);
    li(c, s1, ld32((reg(c, s0) + 132u)));
    c.f[12] = ld32((reg(c, gp) - 30776u));
    li(c, v0, ld32((reg(c, s1) + 8u)));
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x0027E80Cu);
    li(c, a0, ld32((reg(c, s1) + 8u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x0027E820u);
    li(c, v0, ld32((reg(c, s0) + 132u)));
    li(c, v0, ld32((reg(c, v0))));
    li(c, a0, ld32((reg(c, v0) + 256u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 7;
    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x0027E83Cu);
    c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    c.f[22] = ld32((sp0 + 72u));
    ld128((sp0 + 128u) & ~15u, c.r[s3]);
    c.f[21] = ld32((sp0 + 68u));
    ld128((sp0 + 112u) & ~15u, c.r[s2]);
    c.f[20] = ld32((sp0 + 64u));
    ld128((sp0 + 96u) & ~15u, c.r[s1]);
    ld128((sp0 + 80u) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 496u);  c.pc = to; return true; }
L_0027E84C:;
    c.r[s2].d[0] = 0ull + 0ull;
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 2;
    { bool again;
    do {
        c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
        li(c, v0, reg(c, v1) << 5);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, s0) + reg(c, v0));
        li(c, t9, ld32((reg(c, v0) + 288u)));
        li(c, t9, ld32((reg(c, t9) + 44u)));
        c.budget -= 9;
        li(c, a0, reg(c, v0) + 276u); VCALL(0x0027E878u);
        c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
        c.budget -= 3;
        if (c.r[v1].d[0] == 0ull) {
            li(c, v1, reg(c, s2) + 1u);
            c.r[s2].d[0] = c.r[v1].d[0] & 65535ull;
            c.budget -= 3;
        }
        li(c, v1, reg(c, s1) + 1u);
        c.r[s1].d[0] = c.r[v1].d[0] & 65535ull;
        c.r[v1].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v1].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027E854u | kUnwind; return true; } }
    } while (again); }
    c.r[a0].d[0] = ld16((reg(c, s0) + 2000u));
    li(c, v1, 0u + 9u);
    c.budget -= 4;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, a0, ld32((reg(c, s0) + 1160u)));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            li(c, t9, ld32((reg(c, a0) + 56u)));
            li(c, t9, ld32((reg(c, t9) + 124u)));
            c.budget -= 4;
            VCALL(0x0027E8D0u);
            c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
            c.budget -= 3;
            if (c.r[v1].d[0] == 0ull) {
                li(c, v1, reg(c, s2) + 1u);
                c.r[s2].d[0] = c.r[v1].d[0] & 65535ull;
                c.budget -= 2;
            }
        }
    }
    c.r[v1].d[0] = c.r[s2].d[0] & 65535ull;
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 144u));
        c.budget -= 1;
        c.f[22] = ld32((sp0 + 72u));
        ld128((sp0 + 128u) & ~15u, c.r[s3]);
        c.f[21] = ld32((sp0 + 68u));
        ld128((sp0 + 112u) & ~15u, c.r[s2]);
        c.f[20] = ld32((sp0 + 64u));
        ld128((sp0 + 96u) & ~15u, c.r[s1]);
        ld128((sp0 + 80u) & ~15u, c.r[s0]);
        c.budget -= 9;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 496u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 1992u))); CALL(0x002929E0u, 0x0027E8F8u);
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 1996u))); CALL(0x002929E0u, 0x0027E900u);
    c.r[v1].d[0] = ld16((reg(c, s0) + 2000u));
    li(c, v0, 0u + 9u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, s1, ld32((reg(c, s0) + 1160u)));
        c.budget -= 3;
        if (c.r[s1].d[0] != 0ull) {
            c.r[a1].d[0] = ld16((reg(c, s1) + 448u));
            c.r[a2].d[0] = ld16((reg(c, s0) + 2244u));
            c.budget -= 4;
            li(c, a0, sp0 + 400u); CALL(0x002AF500u, 0x0027E92Cu);
            ld128((sp0 + 400u) & ~15u, c.r[v0]);
            li(c, a0, reg(c, s1) + 64u);
            st128((reg(c, s1) + 64u) & ~15u, c.r[v0]);
            ld128((sp0 + 416u) & ~15u, c.r[v0]);
            st128((reg(c, s1) + 80u) & ~15u, c.r[v0]);
            ld128((sp0 + 432u) & ~15u, c.r[v0]);
            st128((reg(c, s1) + 96u) & ~15u, c.r[v0]);
            ld128((sp0 + 448u) & ~15u, c.r[v0]);
            c.budget -= 10;
            st128((reg(c, s1) + 112u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x0027E954u);
        }
    }
    li(c, v0, ld32((reg(c, s0) + 1992u)));
    c.r[a1].d[0] = 0ull + 0ull;
    c.budget -= 4;
    li(c, a0, reg(c, v0) + 192u); CALL(0x00155110u, 0x0027E964u);
    li(c, v0, ld32((reg(c, s0) + 1996u)));
    c.r[a1].d[0] = 0ull + 0ull;
    c.budget -= 4;
    li(c, a0, reg(c, v0) + 192u); CALL(0x00155110u, 0x0027E974u);
    c.r[v1].d[0] = ld16((reg(c, s0) + 2000u));
    li(c, v0, 0u + 9u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_0027ED8C; } }
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 1992u))); CALL(0x002A7C70u, 0x0027E98Cu);
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 1996u))); CALL(0x002A7C70u, 0x0027E994u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, a0, ld32((reg(c, s0) + 1992u)));  if (t) { goto L_0027ED90; } }
L_0027E9A0:;
    c.f[0] = reg(c, v0);
    c.f[22] = fp::ee::mul(c.fcr31, c.f[22], c.f[0]);
    c.budget -= 3;
L_0027E9AC:;
    li(c, v0, ld32((reg(c, s0) + 1992u)));
    li(c, a0, ld32((reg(c, v0) + 16620u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 172u)));
    c.budget -= 6;
    VCALL(0x0027E9C4u);
    li(c, v1, ld32((reg(c, s0) + 1980u)));
    c.r[v0].sd[0] = sx(0x43480000u);
    c.f[0] = 0u;
    li(c, a1, 0u + 9u);
    c.f[1] = reg(c, v0);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
    st32((reg(c, v1) + 252u), c.f[22]);
    li(c, v0, ld32((reg(c, s0) + 1996u)));
    c.f[0] = ld32((reg(c, v0) + 16324u));
    li(c, a0, reg(c, v0) + 16224u);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 16;
    c.f[20] = fp::ee::madd(c.fcr31, c.facc, c.f[21], c.f[0]); CALL(0x002B3C50u, 0x0027EA04u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x40000000u);
        c.f[0] = reg(c, v0);
        c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
        c.budget -= 4;
    }
    li(c, v0, ld32((reg(c, s0) + 1996u)));
    li(c, a0, ld32((reg(c, v0) + 16620u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 172u)));
    c.budget -= 6;
    VCALL(0x0027EA34u);
    li(c, v1, ld32((reg(c, s0) + 1980u)));
    st32((reg(c, v1) + 256u), c.f[20]);
    c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 6;
    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    c.f[22] = ld32((sp0 + 72u));
    ld128((sp0 + 128u) & ~15u, c.r[s3]);
    c.f[21] = ld32((sp0 + 68u));
    ld128((sp0 + 112u) & ~15u, c.r[s2]);
    c.f[20] = ld32((sp0 + 64u));
    ld128((sp0 + 96u) & ~15u, c.r[s1]);
    ld128((sp0 + 80u) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 496u);  c.pc = to; return true; }
L_0027EA4C:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 1980u))); CALL(0x001D4E10u, 0x0027EA54u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 144u));
        c.budget -= 1;
        c.f[22] = ld32((sp0 + 72u));
        ld128((sp0 + 128u) & ~15u, c.r[s3]);
        c.f[21] = ld32((sp0 + 68u));
        ld128((sp0 + 112u) & ~15u, c.r[s2]);
        c.f[20] = ld32((sp0 + 64u));
        ld128((sp0 + 96u) & ~15u, c.r[s1]);
        ld128((sp0 + 80u) & ~15u, c.r[s0]);
        c.budget -= 9;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 496u);  c.pc = to; return true; }
    }
    c.r[v1].d[0] = ld16((reg(c, s0) + 2000u));
    li(c, v0, 0u + 9u);
    c.budget -= 4;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, a0, ld32((reg(c, s0) + 132u)));
        li(c, a1, reg(c, gp) - 30812u);
        li(c, a2, reg(c, gp) - 30880u);
        c.budget -= 5;
        c.r[a3].d[0] = 0ull + 0ull; CALL(0x0015A210u, 0x0027EA80u);
        c.budget -= 2;
        li(c, a0, ld32((reg(c, s0) + 1980u)));
    } else {
        li(c, a0, ld32((reg(c, s0) + 132u)));
        li(c, a1, reg(c, gp) - 30808u);
        li(c, a2, reg(c, gp) - 30880u);
        c.budget -= 5;
        c.r[a3].d[0] = 0ull + 0ull; CALL(0x0015A210u, 0x0027EA9Cu);
        li(c, a0, ld32((reg(c, s0) + 1980u)));
        c.budget -= 1;
    }
    li(c, a2, ld32((reg(c, s0) + 124u)));
    li(c, t9, ld32((reg(c, a0) + 192u)));
    li(c, t9, ld32((reg(c, t9) + 56u)));
    c.budget -= 5;
    li(c, a1, ld32((reg(c, s0) + 120u))); VCALL(0x0027EAB4u);
    c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    c.f[22] = ld32((sp0 + 72u));
    ld128((sp0 + 128u) & ~15u, c.r[s3]);
    c.f[21] = ld32((sp0 + 68u));
    ld128((sp0 + 112u) & ~15u, c.r[s2]);
    c.f[20] = ld32((sp0 + 64u));
    ld128((sp0 + 96u) & ~15u, c.r[s1]);
    ld128((sp0 + 80u) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 496u);  c.pc = to; return true; }
L_0027EAC4:;
    c.r[v0].d[0] = ld8((reg(c, s0) + 2230u));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, ld32((reg(c, s0) + 1980u))); CALL(0x001D06D0u, 0x0027EAD8u);
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0027F5B0u, 0x0027EAE0u);
    c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 144u));
        c.budget -= 1;
        c.f[22] = ld32((sp0 + 72u));
        ld128((sp0 + 128u) & ~15u, c.r[s3]);
        c.f[21] = ld32((sp0 + 68u));
        ld128((sp0 + 112u) & ~15u, c.r[s2]);
        c.f[20] = ld32((sp0 + 64u));
        ld128((sp0 + 96u) & ~15u, c.r[s1]);
        ld128((sp0 + 80u) & ~15u, c.r[s0]);
        c.budget -= 9;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 496u);  c.pc = to; return true; }
    }
    li(c, a0, ld32((reg(c, s0) + 132u)));
    c.budget -= 3;
    li(c, a1, reg(c, gp) - 30872u); CALL(0x0015A280u, 0x0027EAF8u);
    li(c, s1, ld32((reg(c, s0) + 132u)));
    c.f[12] = ld32((reg(c, gp) - 30776u));
    li(c, v0, ld32((reg(c, s1) + 8u)));
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x0027EB0Cu);
    li(c, a0, ld32((reg(c, s1) + 8u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x0027EB20u);
    li(c, v0, ld32((reg(c, s0) + 132u)));
    li(c, v0, ld32((reg(c, v0))));
    li(c, a0, ld32((reg(c, v0) + 256u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 7;
    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x0027EB3Cu);
    li(c, a0, ld32((reg(c, s0) + 1980u)));
    li(c, t9, ld32((reg(c, a0) + 192u)));
    li(c, t9, ld32((reg(c, t9) + 60u)));
    c.budget -= 5;
    li(c, a1, ld32((reg(c, s0) + 120u))); VCALL(0x0027EB50u);
    c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    c.f[22] = ld32((sp0 + 72u));
    ld128((sp0 + 128u) & ~15u, c.r[s3]);
    c.f[21] = ld32((sp0 + 68u));
    ld128((sp0 + 112u) & ~15u, c.r[s2]);
    c.f[20] = ld32((sp0 + 64u));
    ld128((sp0 + 96u) & ~15u, c.r[s1]);
    ld128((sp0 + 80u) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 496u);  c.pc = to; return true; }
L_0027EB60:;
    li(c, a0, ld32((reg(c, s0) + 1980u)));
    li(c, t9, ld32((reg(c, a0) + 192u)));
    li(c, t9, ld32((reg(c, t9) + 68u)));
    c.budget -= 5;
    VCALL(0x0027EB74u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 144u));
        c.budget -= 1;
        c.f[22] = ld32((sp0 + 72u));
        ld128((sp0 + 128u) & ~15u, c.r[s3]);
        c.f[21] = ld32((sp0 + 68u));
        ld128((sp0 + 112u) & ~15u, c.r[s2]);
        c.f[20] = ld32((sp0 + 64u));
        ld128((sp0 + 96u) & ~15u, c.r[s1]);
        ld128((sp0 + 80u) & ~15u, c.r[s0]);
        c.budget -= 9;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 496u);  c.pc = to; return true; }
    }
    li(c, a0, ld32((reg(c, s0) + 132u)));
    li(c, a1, reg(c, gp) - 30804u);
    li(c, a2, reg(c, gp) - 30880u);
    c.budget -= 5;
    c.r[a3].d[0] = 0ull + 0ull; CALL(0x0015A210u, 0x0027EB90u);
    li(c, a0, ld32((reg(c, s0) + 1980u)));
    li(c, t9, ld32((reg(c, a0) + 192u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x0027EBA4u);
    li(c, v1, ld32((reg(c, s0) + 1156u)));
    li(c, v1, ld32((reg(c, v1) + 76u)));
    c.budget -= 4;
    if (c.r[v1].d[0] != 0ull) {
        li(c, a0, ld32((reg(c, v1) + 88u)));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            c.r[a1].d[0] = 0ull + 0ull; CALL(0x001C9A50u, 0x0027EBC8u);
        }
    }
    li(c, v1, ld32((reg(c, s0) + 1156u)));
    li(c, v1, ld32((reg(c, v1) + 80u)));
    c.budget -= 4;
    if (c.r[v1].d[0] != 0ull) {
        li(c, a0, ld32((reg(c, v1) + 88u)));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            c.r[a1].d[0] = 0ull + 0ull; CALL(0x001C9A50u, 0x0027EBECu);
        }
    }
    c.r[v1].d[0] = ld16((reg(c, s0) + 60u));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    c.f[22] = ld32((sp0 + 72u));
    ld128((sp0 + 128u) & ~15u, c.r[s3]);
    c.f[21] = ld32((sp0 + 68u));
    ld128((sp0 + 112u) & ~15u, c.r[s2]);
    c.f[20] = ld32((sp0 + 64u));
    ld128((sp0 + 96u) & ~15u, c.r[s1]);
    ld128((sp0 + 80u) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 496u);  c.pc = to; return true; }
L_0027EBFC:;
    li(c, s1, ld32((reg(c, s0) + 2200u)));
    li(c, v0, 0u - 1u);
    c.budget -= 4;
    if (c.r[s1].d[0] != c.r[v0].d[0]) {
        c.budget -= 2;
        CALL(0x001363C0u, 0x0027EE34u);
        c.budget -= 2;
        CALL(0x001363C0u, 0x0027EE3Cu);
        c.budget -= 2;
        { const bool t = c.r[s1].sd[0] < 0; li(c, v0, ld32((reg(c, v0) + juego::reproductor_flujos)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027EC0Cu | kUnwind; return true; } goto L_0027EC0C; } }
        li(c, v0, ld32((reg(c, v0) + 4u)));
        li(c, v1, reg(c, s1) << 2);
        li(c, v1, reg(c, v1) + reg(c, s1));
        c.r[a1].d[0] = 0ull + 0ull;
        li(c, v1, reg(c, v1) << 3);
        c.budget -= 7;
        li(c, a0, reg(c, v0) + reg(c, v1)); CALL(0x001CF0F0u, 0x0027EE60u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull; li(c, a0, ld32((reg(c, s0) + 112u)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027EC10u | kUnwind; return true; } goto L_0027EC10; } }
    }
L_0027EC0C:;
    li(c, a0, ld32((reg(c, s0) + 112u)));
    c.budget -= 1;
L_0027EC10:;
    c.budget -= 2;
    if (c.r[a0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x00470000u);
        c.budget -= 3;
        c.f[12] = ld32((reg(c, v0) + 8u)); CALL(0x0015E490u, 0x0027EC24u);
    }
    li(c, a0, ld32((reg(c, s0) + 124u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x00470000u);
        c.budget -= 3;
        c.f[12] = ld32((reg(c, v0) + 8u)); CALL(0x0015E490u, 0x0027EC3Cu);
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0027FA90u, 0x0027EC44u);
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 1;
    { bool again;
    do {
        c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
        li(c, a1, ld32((reg(c, s0) + 120u)));
        li(c, v0, reg(c, v1) << 5);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, s0) + reg(c, v0));
        li(c, t9, ld32((reg(c, v0) + 288u)));
        li(c, t9, ld32((reg(c, t9) + 36u)));
        c.budget -= 10;
        li(c, a0, reg(c, v0) + 276u); VCALL(0x0027EC70u);
        li(c, v0, reg(c, s1) + 1u);
        c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027EC48u | kUnwind; return true; } }
    } while (again); }
    c.r[v0].d[0] = ld8((reg(c, s0) + 2234u));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[s3].d[0] = 0ull + 0ull;
        li(c, s1, reg(c, s0) + 408u);
        c.budget -= 2;
        { bool again;
        do {
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 3;
            c.r[a1].d[0] = c.r[s3].d[0] + 0ull; CALL(0x0028A510u, 0x0027EE7Cu);
            c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 3;
            if (c.r[s2].d[0] != 0ull) {
                li(c, t9, ld32((reg(c, s2) + 12u)));
                li(c, t9, ld32((reg(c, t9) + 92u)));
                c.budget -= 4;
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x0027EE98u);
                c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                c.budget -= 3;
                if (c.r[v0].d[0] == 0ull) {
                    c.r[v0].d[0] = ld16((reg(c, s2) + 16838u));
                    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    if (c.r[v0].d[0] == 0ull) {
                        li(c, t9, ld32((reg(c, s2) + 468u)));
                        li(c, a0, reg(c, s2) + 192u);
                        li(c, t9, ld32((reg(c, t9) + 212u)));
                        c.budget -= 5;
                        li(c, a1, reg(c, gp) - 30784u); VCALL(0x0027EECCu);
                        li(c, t9, ld32((reg(c, s2) + 468u)));
                        li(c, a0, reg(c, s2) + 192u);
                        li(c, t9, ld32((reg(c, t9) + 184u)));
                        c.budget -= 5;
                        li(c, a1, 0u + 1u); VCALL(0x0027EEE0u);
                    }
                }
            }
            li(c, v0, reg(c, s3) + 1u);
            c.r[s3].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = c.r[s3].sd[0] < 16ll ? 1ull : 0ull;
            c.budget -= 5;
            again = c.r[v0].d[0] != 0ull;
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027EE70u | kUnwind; return true; } }
        } while (again); }
        c.budget -= 2;
        li(c, s1, ld32((reg(c, s0) + 1160u)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0027EC94u | kUnwind; return true; }
    } else {
        li(c, s1, ld32((reg(c, s0) + 1160u)));
        c.budget -= 1;
    }
    c.budget -= 2;
    { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_0027EF14; } }
    c.r[v1].d[0] = ld16((reg(c, s0) + 2000u));
    li(c, v0, 0u + 9u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0027EEFC; } }
    c.r[v0].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 29164u)));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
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
        c.f[19] = c.f[13]; CALL(0x00322D30u, 0x0027F4A8u);
        li(c, v0, 0u + 1u);
        c.budget -= 3;
        st8((reg(c, gp) - 29164u), static_cast<std::uint8_t>(reg(c, v0)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0027ECB8u | kUnwind; return true; }
    }
    c.budget -= 2;
    li(c, a0, sp0 + 320u); CALL(0x00322CE0u, 0x0027ECC0u);
    c.r[v0].sd[0] = sx(0x00410000u);
    li(c, a3, sp0 + 320u);
    li(c, v0, reg(c, v0) - 30736u);
    li(c, a0, reg(c, s1) + 64u);
    ld128((reg(c, v0)) & ~15u, c.r[a2]);
    ld128((reg(c, v0) + 16u) & ~15u, c.r[a1]);
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a3)) & ~15u, c.r[a2]);
    st128((reg(c, a3) + 16u) & ~15u, c.r[a1]);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, a3) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a3) + 48u) & ~15u, c.r[v0]);
    ld128((sp0 + 320u) & ~15u, c.r[v0]);
    st128((reg(c, s1) + 64u) & ~15u, c.r[v0]);
    ld128((sp0 + 336u) & ~15u, c.r[v0]);
    st128((reg(c, s1) + 80u) & ~15u, c.r[v0]);
    ld128((sp0 + 352u) & ~15u, c.r[v0]);
    st128((reg(c, s1) + 96u) & ~15u, c.r[v0]);
    ld128((sp0 + 368u) & ~15u, c.r[v0]);
    c.budget -= 21;
    st128((reg(c, s1) + 112u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x0027ED14u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, a0, ld32((reg(c, s0) + 1156u)));  if (t) { goto L_0027EF18; } }
L_0027ED24:;
    c.r[s1].d[0] = c.r[s2].d[0] & 255ull;
    c.budget -= 1;
L_0027ED28:;
    c.budget -= 2;
    { const bool t = c.r[s1].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027E4DCu | kUnwind; return true; } goto L_0027E4DC; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027E4D4u | kUnwind; return true; } goto L_0027E4D4; } }
L_0027ED8C:;
    li(c, a0, ld32((reg(c, s0) + 1992u)));
    c.budget -= 1;
L_0027ED90:;
    c.budget -= 2;
    CALL(0x002B0C20u, 0x0027ED98u);
    c.r[v0].d[0] = ld16((reg(c, v0) + 60u));
    li(c, a1, sp0 + 492u);
    st32((sp0 + 492u), reg(c, v0));
    c.r[a2].d[0] = ld16((reg(c, s0) + 2000u));
    li(c, a0, ld32((reg(c, s0) + 1980u)));
    li(c, a3, ld32((reg(c, s0) + 1992u)));
    li(c, t0, ld32((reg(c, s0) + 1996u)));
    c.budget -= 9;
    li(c, t1, reg(c, gp) - 30868u); CALL(0x001D4490u, 0x0027EDBCu);
    li(c, v1, ld32((reg(c, s0) + 1992u)));
    li(c, v0, ld32((reg(c, s0) + 1996u)));
    li(c, a1, ld32((reg(c, v1) + 16620u)));
    li(c, a2, ld32((reg(c, v0) + 16620u)));
    c.budget -= 6;
    li(c, a0, ld32((reg(c, s0) + 1980u))); CALL(0x001D4480u, 0x0027EDD4u);
    c.r[v0].sd[0] = sx(0x00470000u);
    li(c, v1, ld32((reg(c, s0) + 1992u)));
    c.f[20] = ld32((reg(c, v0) - 2080u));
    li(c, a1, 0u + 9u);
    c.f[0] = 0u;
    c.f[2] = ld32((reg(c, v1) + 16324u));
    li(c, a0, reg(c, v1) + 16224u);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[3] = ld32((reg(c, v0) - 2072u));
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
    c.r[v0].sd[0] = sx(0x43480000u);
    c.f[1] = reg(c, v0);
    c.f[21] = fp::ee::sub(c.fcr31, c.f[3], c.f[20]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    c.budget -= 18;
    c.f[22] = fp::ee::madd(c.fcr31, c.facc, c.f[21], c.f[0]); CALL(0x002B3C50u, 0x0027EE1Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027E9ACu | kUnwind; return true; } goto L_0027E9AC; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].sd[0] = sx(0x40000000u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027E9A0u | kUnwind; return true; } goto L_0027E9A0; } }
L_0027EEFC:;
    li(c, t9, ld32((reg(c, s1) + 56u)));
    li(c, a1, ld32((reg(c, s0) + 116u)));
    li(c, a2, ld32((reg(c, s0) + 120u)));
    li(c, t9, ld32((reg(c, t9) + 128u)));
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0027EF14u);
L_0027EF14:;
    li(c, a0, ld32((reg(c, s0) + 1156u)));
    c.budget -= 1;
L_0027EF18:;
    c.budget -= 2;
    CALL(0x002921C0u, 0x0027EF20u);
    li(c, a1, ld32((reg(c, s0) + 1992u)));
    li(c, a0, reg(c, s0) + 2032u);
    c.budget -= 4;
    li(c, a2, 0u + 1u); CALL(0x0027B7C0u, 0x0027EF30u);
    li(c, a1, ld32((reg(c, s0) + 1996u)));
    li(c, a0, reg(c, s0) + 2112u);
    c.budget -= 4;
    li(c, a2, 0u + 1u); CALL(0x0027B7C0u, 0x0027EF40u);
    c.r[v0].d[0] = ld8((reg(c, s0) + 2234u));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, ld32((reg(c, s0) + 1160u)));
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            c.budget -= 2;
            li(c, a0, ld32((reg(c, s0) + 1992u))); CALL(0x002B0C20u, 0x0027EF60u);
            c.r[a2].d[0] = ld16((reg(c, v0) + 60u));
            li(c, v0, ld32((reg(c, s0) + 1160u)));
            c.r[a1].d[0] = ld16((reg(c, v0) + 448u));
            c.budget -= 5;
            li(c, a0, sp0 + 304u); CALL(0x002AFA30u, 0x0027EF74u);
            li(c, v0, ld32((reg(c, s0) + 1992u)));
            ld128((sp0 + 304u) & ~15u, c.r[v1]);
            li(c, v0, ld32((reg(c, v0) + 80u)));
            st128((reg(c, v0) + 48u) & ~15u, c.r[v1]);
            c.budget -= 6;
            li(c, a0, ld32((reg(c, s0) + 1996u))); CALL(0x002B0C20u, 0x0027EF8Cu);
            c.r[a2].d[0] = ld16((reg(c, v0) + 60u));
            li(c, v0, ld32((reg(c, s0) + 1160u)));
            c.r[a1].d[0] = ld16((reg(c, v0) + 448u));
            c.budget -= 5;
            li(c, a0, sp0 + 288u); CALL(0x002AFA30u, 0x0027EFA0u);
            li(c, v0, ld32((reg(c, s0) + 1996u)));
            ld128((sp0 + 288u) & ~15u, c.r[v1]);
            li(c, v0, ld32((reg(c, v0) + 80u)));
            st128((reg(c, v0) + 48u) & ~15u, c.r[v1]);
            c.budget -= 6;
            li(c, a0, ld32((reg(c, s0) + 1992u))); CALL(0x002A3B70u, 0x0027EFB8u);
            c.budget -= 2;
            li(c, a0, ld32((reg(c, s0) + 1996u))); CALL(0x002A3B70u, 0x0027EFC0u);
        }
    }
    c.r[t0].sd[0] = sx(0x3F800000u);
    c.r[v0].sd[0] = sx(0xBF800000u);
    st32((sp0 + 272u), 0u);
    li(c, a1, sp0 + 224u);
    st32((sp0 + 276u), reg(c, v0));
    li(c, a2, sp0 + 208u);
    st32((sp0 + 280u), 0u);
    li(c, a3, sp0 + 272u);
    st32((sp0 + 284u), reg(c, t0));
    li(c, v1, ld32((reg(c, s0) + 1996u)));
    li(c, v0, ld32((reg(c, s0) + 1992u)));
    st32((sp0 + 240u), 0u);
    st32((sp0 + 244u), 0u);
    st32((sp0 + 248u), 0u);
    st32((sp0 + 252u), reg(c, t0));
    li(c, v1, ld32((reg(c, v1) + 80u)));
    li(c, s1, ld32((reg(c, v0) + 80u)));
    c.f[1] = ld32((reg(c, v1) + 56u));
    ld128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
    c.f[0] = ld32((reg(c, v1) + 48u));
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    st128((sp0 + 240u) & ~15u, c.r[v0]);
    st32((sp0 + 208u), c.f[0]);
    st32((sp0 + 216u), c.f[1]);
    st32((sp0 + 220u), reg(c, t0));
    c.f[1] = ld32((sp0 + 240u));
    st32((sp0 + 236u), reg(c, t0));
    c.f[0] = ld32((sp0 + 248u));
    st32((sp0 + 212u), 0u);
    st32((sp0 + 228u), 0u);
    st32((sp0 + 224u), c.f[1]);
    c.budget -= 33;
    st32((sp0 + 232u), c.f[0]); CALL(0x00145610u, 0x0027F044u);
    c.f[0] = ld32((sp0 + 244u));
    c.r[t0].sd[0] = sx(0x3F800000u);
    c.r[v0].sd[0] = sx(0xBF800000u);
    st32((sp0 + 192u), 0u);
    st32((sp0 + 196u), 0u);
    li(c, a1, sp0 + 176u);
    st32((sp0 + 200u), 0u);
    li(c, a2, sp0 + 160u);
    st32((sp0 + 204u), reg(c, t0));
    li(c, a3, sp0 + 256u);
    st32((reg(c, s1) + 52u), c.f[0]);
    st32((sp0 + 260u), reg(c, v0));
    st32((sp0 + 256u), 0u);
    st32((sp0 + 264u), 0u);
    st32((sp0 + 268u), reg(c, t0));
    li(c, v1, ld32((reg(c, s0) + 1992u)));
    li(c, v0, ld32((reg(c, s0) + 1996u)));
    li(c, v1, ld32((reg(c, v1) + 80u)));
    li(c, s1, ld32((reg(c, v0) + 80u)));
    c.f[1] = ld32((reg(c, v1) + 56u));
    ld128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
    c.f[0] = ld32((reg(c, v1) + 48u));
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    st128((sp0 + 192u) & ~15u, c.r[v0]);
    st32((sp0 + 160u), c.f[0]);
    st32((sp0 + 168u), c.f[1]);
    st32((sp0 + 172u), reg(c, t0));
    c.f[1] = ld32((sp0 + 192u));
    st32((sp0 + 188u), reg(c, t0));
    c.f[0] = ld32((sp0 + 200u));
    st32((sp0 + 164u), 0u);
    st32((sp0 + 180u), 0u);
    st32((sp0 + 176u), c.f[1]);
    c.budget -= 35;
    st32((sp0 + 184u), c.f[0]); CALL(0x00145610u, 0x0027F0D0u);
    c.f[0] = ld32((sp0 + 196u));
    st32((reg(c, s1) + 52u), c.f[0]);
    li(c, v0, ld32((reg(c, s0) + 1980u)));
    c.r[v0].d[0] = ld8((reg(c, v0) + 334u));
    c.budget -= 6;
    { const bool t = c.r[v0].d[0] == 0ull; c.f[12] = ld32((reg(c, s0) + 2004u));  if (t) { goto L_0027F4C0; } }
    li(c, a0, ld32((reg(c, s0) + 1996u)));
    c.r[v0].d[0] = ld16((reg(c, a0) + 16526u));
    li(c, v0, reg(c, v0) + 1u);
    st16((reg(c, a0) + 16526u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[at].d[0] = c.r[v0].sd[0] < 256ll ? 1ull : 0ull;
    c.budget -= 8;
    { const bool t = c.r[at].d[0] == 0ull; li(c, v1, reg(c, a0) + 16224u);
        if (t) {
            li(c, v0, 0u + 256u);
            c.budget -= 3;
            st16((reg(c, v1) + 302u), static_cast<std::uint16_t>(reg(c, v0)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0027F108u | kUnwind; return true; }
        }
    }
    li(c, v0, ld32((reg(c, s0) + 1980u)));
    c.f[0] = 0u;
    li(c, v0, ld32((reg(c, v0) + 240u)));
    c.f[1] = ld32((reg(c, v0) + 84u));
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; li(c, v1, 0u + 1u);
        if (!t) {
            c.r[v1].d[0] = 0ull + 0ull;
            c.budget -= 1;
        }
    }
    c.r[v0].d[0] = c.r[v1].d[0] & 255ull;
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].sd[0] = sx(0x00470000u);
        li(c, a0, ld32((reg(c, s0) + 1996u)));
        c.f[0] = ld32((reg(c, v0) - 432u));
        li(c, a1, ld32((reg(c, s0) + 1992u)));
        c.budget -= 6;
        c.f[12] = fp::ee::mul(c.fcr31, c.f[12], c.f[0]); CALL(0x002A51D0u, 0x0027F14Cu);
        li(c, v1, ld32((reg(c, s0) + 1996u)));
        li(c, a0, 0u + 1u);
        c.r[v0].sd[0] = sx(0x40800000u);
        c.f[12] = reg(c, v0);
        st8((reg(c, v1) + 16340u), static_cast<std::uint8_t>(reg(c, a0)));
        li(c, a0, ld32((reg(c, s0) + 1992u)));
        c.budget -= 8;
        c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x0027F16Cu);
        c.r[a0].d[0] = ld16((reg(c, s0) + 2000u));
        li(c, v1, 0u + 2u);
        c.budget -= 4;
        { const bool t = c.r[a0].d[0] == c.r[v1].d[0]; c.r[a2].d[0] = 0ull + 0ull;
            if (!t) {
                li(c, v0, 0u + 1u);
                c.budget -= 3;
                if (c.r[a0].d[0] != c.r[v0].d[0]) {
                    c.budget -= 2;
                    if (c.r[a0].d[0] != 0ull) {
                        li(c, v0, 0u + 9u);
                        c.budget -= 3;
                        { const bool t = c.r[a0].d[0] == c.r[v0].d[0];  if (t) { goto L_0027F1B8; } }
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; li(c, a0, ld32((reg(c, s0) + 1996u)));  if (t) { goto L_0027F1BC; } }
                    }
                    c.budget -= 2;
                    c.r[a2].d[0] = c.r[v0].d[0] & 65535ull;
                } else {
                    c.budget -= 2;
                    c.r[a2].d[0] = c.r[v1].d[0] & 65535ull;
                }
            } else {
                c.r[a2].d[0] = 0ull + static_cast<std::uint64_t>(3ll);
                c.budget -= 1;
            }
        }
L_0027F1B8:;
        li(c, a0, ld32((reg(c, s0) + 1996u)));
        c.budget -= 1;
L_0027F1BC:;
        c.budget -= 2;
        li(c, a1, ld32((reg(c, s0) + 1992u))); CALL(0x00297940u, 0x0027F1C4u);
        c.budget -= 2;
        li(c, a0, ld32((reg(c, s0) + 1996u)));
    } else {
        li(c, a1, ld32((reg(c, s0) + 1996u)));
        c.budget -= 3;
        li(c, a0, ld32((reg(c, s0) + 1992u))); CALL(0x002A51D0u, 0x0027F1D8u);
        li(c, v1, ld32((reg(c, s0) + 1992u)));
        li(c, a0, 0u + 1u);
        c.r[v0].sd[0] = sx(0x40800000u);
        c.f[12] = reg(c, v0);
        st8((reg(c, v1) + 16340u), static_cast<std::uint8_t>(reg(c, a0)));
        li(c, a0, ld32((reg(c, s0) + 1996u)));
        c.budget -= 8;
        c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x0027F1F8u);
        li(c, a0, ld32((reg(c, s0) + 1992u)));
        li(c, a1, ld32((reg(c, s0) + 1996u)));
        c.budget -= 4;
        li(c, a2, 0u + 1u); CALL(0x00297940u, 0x0027F208u);
        c.r[v0].sd[0] = sx(0x00470000u);
        li(c, s1, ld32((reg(c, s0) + 1992u)));
        c.f[1] = ld32((reg(c, v0) + 176u));
        c.r[a1].d[0] = 0ull | 65535ull;
        li(c, v1, 0u + 1u);
        st16((reg(c, s1) + 17428u), static_cast<std::uint16_t>(reg(c, a1)));
        li(c, a0, reg(c, s1) + 17476u);
        c.r[v0].sd[0] = sx(0x00470000u);
        st16((reg(c, s1) + 17430u), static_cast<std::uint16_t>(0u));
        c.f[0] = ld32((reg(c, v0) + 184u));
        st8((reg(c, s1) + 17432u), static_cast<std::uint8_t>(reg(c, v1)));
        st32((reg(c, s1) + 17436u), 0u);
        st32((reg(c, s1) + 17440u), 0u);
        st32((reg(c, s1) + 17444u), c.f[1]);
        c.r[v0].sd[0] = sx(0x3C230000u);
        st32((reg(c, s1) + 17448u), c.f[0]);
        c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
        st8((reg(c, s1) + 17452u), static_cast<std::uint8_t>(reg(c, v1)));
        st32((reg(c, s1) + 17456u), reg(c, v0));
        st32((reg(c, s1) + 17460u), 0u);
        st32((reg(c, s1) + 17464u), 0u);
        st32((reg(c, s1) + 17468u), 0u);
        c.budget -= 24;
        st16((reg(c, s1) + 17472u), static_cast<std::uint16_t>(reg(c, a1))); CALL(0x00295660u, 0x0027F268u);
        c.budget -= 2;
        li(c, a0, reg(c, s1) + 15104u); CALL(0x0028F6B0u, 0x0027F270u);
        li(c, v1, ld32((reg(c, s0) + 1996u)));
        c.r[v0].sd[0] = sx(0x00480000u);
        c.r[a1].d[0] = ld16((reg(c, v0) + 1800u));
        c.budget -= 5;
        li(c, a0, reg(c, v1) + 16532u); CALL(0x003B5340u, 0x0027F284u);
        li(c, v0, ld32((reg(c, s0) + 1996u)));
        c.r[a1].d[0] = 0ull + 0ull;
        c.budget -= 4;
        li(c, a0, reg(c, v0) + 16532u); CALL(0x003B50F0u, 0x0027F294u);
        li(c, a0, ld32((reg(c, s0) + 1996u)));
        c.budget -= 1;
    }
    c.budget -= 2;
    CALL(0x00292CA0u, 0x0027F2A0u);
L_0027F2A0:;
    c.r[v0].d[0] = ld16((reg(c, s0) + 2000u));
    c.budget -= 1;
L_0027F2A4:;
    c.r[v0].d[0] = c.r[v0].d[0] ^ 9ull;
    c.r[v0].d[0] = c.r[v0].d[0] < static_cast<std::uint64_t>(1ll) ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        li(c, a0, ld32((reg(c, s0) + 1992u))); CALL(0x002A7CD0u, 0x0027F2BCu);
        c.budget -= 2;
        li(c, a0, ld32((reg(c, s0) + 1996u))); CALL(0x002A7CD0u, 0x0027F2C4u);
    }
    li(c, v0, ld32((reg(c, s0) + 1992u)));
    c.budget -= 3;
    li(c, a0, reg(c, v0) + 192u); CALL(0x00156540u, 0x0027F2D0u);
    li(c, v0, ld32((reg(c, s0) + 1996u)));
    c.budget -= 3;
    li(c, a0, reg(c, v0) + 192u); CALL(0x00156540u, 0x0027F2DCu);
    li(c, v0, ld32((reg(c, s0) + 1992u)));
    c.budget -= 3;
    li(c, a0, reg(c, v0) + 192u); CALL(0x0028D970u, 0x0027F2E8u);
    li(c, v0, ld32((reg(c, s0) + 1996u)));
    c.budget -= 3;
    li(c, a0, reg(c, v0) + 192u); CALL(0x0028D970u, 0x0027F2F4u);
    c.r[v0].sd[0] = sx(0x41200000u);
    c.f[12] = reg(c, v0);
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s0) + 1992u))); CALL(0x002A4B40u, 0x0027F304u);
    c.r[v0].sd[0] = sx(0x41200000u);
    c.f[12] = reg(c, v0);
    c.budget -= 4;
    li(c, a0, ld32((reg(c, s0) + 1996u))); CALL(0x002A4B40u, 0x0027F314u);
    c.r[v0].d[0] = ld8((reg(c, s0) + 2234u));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        li(c, a0, ld32((reg(c, s0) + 1992u))); CALL(0x002B0C20u, 0x0027F328u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0028A690u, 0x0027F330u);
        li(c, a0, ld32((reg(c, s0) + 1992u)));
        c.r[v1].sd[0] = sx(0x3F800000u);
        c.r[a1].d[0] = ld16((reg(c, v0) + 60u));
        li(c, a0, ld32((reg(c, a0) + 80u)));
        li(c, v0, 0u + 9u);
        st32((sp0 + 396u), reg(c, v1));
        st32((sp0 + 384u), 0u);
        st32((sp0 + 388u), 0u);
        st32((sp0 + 392u), 0u);
        ld128((reg(c, a0) + 48u) & ~15u, c.r[v1]);
        st128((sp0 + 384u) & ~15u, c.r[v1]);
        c.r[v1].d[0] = ld16((reg(c, s0) + 2000u));
        c.budget -= 14;
        if (c.r[v1].d[0] == c.r[v0].d[0]) {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.budget -= 3;
            c.f[12] = ld32((reg(c, v0) - 2280u));
        } else {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[12] = ld32((reg(c, v0) - 2288u));
            c.budget -= 2;
        }
        li(c, v0, 0u + 9u);
        c.budget -= 3;
        if (c.r[v1].d[0] == c.r[v0].d[0]) {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.budget -= 3;
            c.f[0] = ld32((reg(c, v0) - 2264u));
        } else {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 2272u));
            c.budget -= 2;
        }
        c.r[v0].sd[0] = sx(0x00470000u);
        li(c, a3, ld32((reg(c, s0) + 1996u)));
        c.f[14] = ld32((reg(c, v0) - 2256u));
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.f[13] = c.f[0] ^ fp::kSign;
        li(c, a2, sp0 + 384u);
        c.r[v0].sd[0] = sx(0x00470000u);
        c.f[15] = ld32((reg(c, v0) - 2248u));
        c.r[v0].sd[0] = sx(0x00470000u);
        c.f[16] = ld32((reg(c, v0) - 2240u));
        c.r[v0].sd[0] = sx(0x00470000u);
        c.f[17] = ld32((reg(c, v0) - 2232u));
        c.budget -= 14;
        c.r[t0].d[0] = 0ull + 0ull; CALL(0x0027BA70u, 0x0027F3D4u);
    }
    c.r[v0].d[0] = ld8((reg(c, s0) + 2234u));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        li(c, a1, ld32((reg(c, s0) + 1992u)));
        c.budget -= 3;
        li(c, a0, reg(c, s0) + 544u); CALL(0x00288BA0u, 0x0027F3ECu);
        c.budget -= 2;
        li(c, a0, reg(c, s0) + 544u); CALL(0x00289400u, 0x0027F3F4u);
        c.budget -= 2;
        st8((reg(c, s0) + 2235u), static_cast<std::uint8_t>(0u));
    } else {
        li(c, a0, reg(c, s0) + 544u);
        c.budget -= 3;
        li(c, a1, reg(c, s0) + 848u); CALL(0x0027DBF0u, 0x0027F408u);
        st8((reg(c, s0) + 2235u), static_cast<std::uint8_t>(0u));
        c.budget -= 1;
    }
    c.r[a1].sd[0] = sx(0x3F800000u);
    st32((reg(c, s0) + 104u), 0u);
    c.r[a0].d[0] = 0ull | 65535ull;
    st32((reg(c, s0) + 100u), 0u);
    li(c, v1, 0u + 1u);
    st8((reg(c, s0) + 96u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s0) + 84u), reg(c, a1));
    li(c, a1, ld32((reg(c, s0) + 1156u)));
    li(c, a2, ld32((reg(c, a1) + 84u)));
    c.r[a1].d[0] = ld16((reg(c, a2) + 66u));
    c.r[a1].d[0] = c.r[a1].d[0] | 2ull;
    st16((reg(c, a2) + 66u), static_cast<std::uint16_t>(reg(c, a1)));
    st16((reg(c, s0) + 2000u), static_cast<std::uint16_t>(reg(c, a0)));
    st32((reg(c, s0) + 1996u), 0u);
    st32((reg(c, s0) + 1992u), 0u);
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));
    st16((reg(c, s0) + 60u), static_cast<std::uint16_t>(0u));
    c.budget -= 19;
    st8((reg(c, s0) + 2230u), static_cast<std::uint8_t>(0u));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0027ED1Cu | kUnwind; return true; }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    c.f[22] = ld32((sp0 + 72u));
    ld128((sp0 + 128u) & ~15u, c.r[s3]);
    c.f[21] = ld32((sp0 + 68u));
    ld128((sp0 + 112u) & ~15u, c.r[s2]);
    c.f[20] = ld32((sp0 + 64u));
    ld128((sp0 + 96u) & ~15u, c.r[s1]);
    ld128((sp0 + 80u) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 496u);  c.pc = to; return true; }
L_0027F4C0:;
    li(c, a1, ld32((reg(c, s0) + 1992u)));
    c.budget -= 3;
    li(c, a0, ld32((reg(c, s0) + 1996u))); CALL(0x002A51D0u, 0x0027F4CCu);
    c.r[v0].d[0] = ld16((reg(c, s0) + 2000u));
    c.r[at].d[0] = c.r[v0].sd[0] < 4ll ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[at].d[0] != 0ull) {
        li(c, v0, ld32((reg(c, s0) + 1996u)));
        li(c, v1, 0u + 1u);
        c.budget -= 4;
        st8((reg(c, v0) + 16340u), static_cast<std::uint8_t>(reg(c, v1)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0027F4DCu | kUnwind; return true; }
    }
    li(c, a0, ld32((reg(c, s0) + 1992u)));
    c.r[v0].sd[0] = sx(0x40800000u);
    c.f[12] = reg(c, v0);
    c.budget -= 5;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x0027F4F0u);
    c.r[v0].d[0] = ld8((reg(c, s0) + 2230u));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, ld32((reg(c, s0) + 1996u)));
        c.r[v0].sd[0] = sx(0x40800000u);
        c.f[12] = reg(c, v0);
        c.budget -= 5;
        c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x0027F580u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027F2A0u | kUnwind; return true; } goto L_0027F2A0; } }
    }
    c.r[a0].d[0] = ld16((reg(c, s0) + 2000u));
    li(c, v1, 0u + 2u);
    c.budget -= 4;
    { const bool t = c.r[a0].d[0] == c.r[v1].d[0]; c.r[a2].d[0] = 0ull + 0ull;
        if (!t) {
            li(c, v0, 0u + 1u);
            c.budget -= 3;
            if (c.r[a0].d[0] != c.r[v0].d[0]) {
                c.budget -= 2;
                if (c.r[a0].d[0] != 0ull) {
                    li(c, v0, 0u + 9u);
                    c.budget -= 3;
                    { const bool t = c.r[a0].d[0] == c.r[v0].d[0];  if (t) { goto L_0027F548; } }
                    c.budget -= 2;
                    li(c, a0, ld32((reg(c, s0) + 1996u)));
                    c.budget -= 2;
                    li(c, a1, ld32((reg(c, s0) + 1992u))); CALL(0x00297940u, 0x0027F554u);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld16((reg(c, s0) + 2000u));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027F2A4u | kUnwind; return true; } goto L_0027F2A4; } }
                }
                c.budget -= 2;
                c.r[a2].d[0] = c.r[v0].d[0] & 65535ull;
            } else {
                c.budget -= 2;
                c.r[a2].d[0] = c.r[v1].d[0] & 65535ull;
            }
        } else {
            c.r[a2].d[0] = 0ull + static_cast<std::uint64_t>(3ll);
            c.budget -= 1;
        }
    }
L_0027F548:;
    li(c, a0, ld32((reg(c, s0) + 1996u)));
    c.budget -= 1;
    c.budget -= 2;
    li(c, a1, ld32((reg(c, s0) + 1992u))); CALL(0x00297940u, 0x0027F554u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld16((reg(c, s0) + 2000u));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027F2A4u | kUnwind; return true; } goto L_0027F2A4; } }
}

// FUN_0027F5B0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 15FF50, 1D1BB0, 288F70, 2A7080, 2A71D0, 2A74B0; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0027F5B0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 176u); sp0 = reg(c, sp);
    st64((sp0 + 80u), c.r[ra].d[0]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    c.f[20] = ld32((reg(c, a0) + 88u));
    st32((sp0 + 172u), c.f[20]);
    li(c, a0, ld32((reg(c, a0) + 1980u)));
    c.budget -= 13;
    li(c, a1, sp0 + 172u); CALL(0x001D1BB0u, 0x0027F5E4u);
    c.r[s2].d[0] = c.r[v0].d[0] & 255ull;
    c.budget -= 3;
    if (c.r[s2].d[0] != 0ull) {
        c.r[s1].d[0] = 0ull + 0ull;
        c.r[s0].d[0] = 0ull + 0ull;
        c.budget -= 2;
        { bool again;
        do {
            c.budget -= 2;
            if (c.r[s1].d[0] == 0ull) {
                li(c, a0, ld32((reg(c, s3) + 1992u)));
                c.budget -= 3;
                if (c.r[a0].d[0] == 0ull) {
                    li(c, a0, ld32((reg(c, s3) + 2008u)));
                    c.budget -= 1;
                }
                c.budget -= 2;
                li(c, v0, ld32((reg(c, s3) + 1980u)));
            } else {
                li(c, a0, ld32((reg(c, s3) + 1996u)));
                c.budget -= 3;
                if (c.r[a0].d[0] == 0ull) {
                    c.budget -= 2;
                    li(c, a0, ld32((reg(c, s3) + 2012u)));
                }
                li(c, v0, ld32((reg(c, s3) + 1980u)));
                c.budget -= 1;
            }
            li(c, v1, ld32((reg(c, v0) + 200u)));
            c.budget -= 3;
            if (c.r[v1].d[0] == 0ull) {
                c.budget -= 2;
                { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027F65Cu | kUnwind; return true; } goto L_0027F65C; } }
            }
            li(c, v0, ld32((reg(c, v1) + 64u)));
            c.r[at].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[at].d[0] == 0ull; c.r[a1].d[0] = 0ull + 0ull;
                if (!t) {
                    li(c, v0, ld32((reg(c, v1))));
                    li(c, v0, reg(c, v0) + reg(c, s0));
                    c.r[a1].d[0] = ld16((reg(c, v0) + 4u));
                    c.budget -= 3;
                }
            }
            c.r[v0].d[0] = c.r[a1].d[0] & 65535ull;
            c.budget -= 1;
L_0027F65C:;
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                c.r[a1].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[v0].d[0] = c.r[a1].sd[0] < 100ll ? 1ull : 0ull;
                c.budget -= 4;
                if (c.r[v0].d[0] != 0ull) {
                    c.budget -= 2;
                    c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A74B0u, 0x0027F780u);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027F69Cu | kUnwind; return true; } goto L_0027F69C; } }
                }
                c.r[at].d[0] = c.r[a1].sd[0] < 200ll ? 1ull : 0ull;
                c.budget -= 3;
                if (c.r[at].d[0] != 0ull) {
                    c.budget -= 2;
                    li(c, a1, reg(c, a1) - 100u); CALL(0x002A7080u, 0x0027F688u);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; li(c, v0, ld32((reg(c, s3) + 1980u)));  if (t) { goto L_0027F6A0; } }
                }
                li(c, a1, reg(c, a1) - 200u);
                c.budget -= 3;
                c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A71D0u, 0x0027F69Cu);
L_0027F69C:;
                li(c, v0, ld32((reg(c, s3) + 1980u)));
                c.budget -= 1;
L_0027F6A0:;
                li(c, v1, ld32((reg(c, v0) + 200u)));
                c.budget -= 3;
                if (c.r[v1].d[0] != 0ull) {
                    li(c, v0, ld32((reg(c, v1) + 64u)));
                    c.r[at].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 4;
                    if (c.r[at].d[0] != 0ull) {
                        li(c, v0, ld32((reg(c, v1))));
                        li(c, v0, reg(c, v0) + reg(c, s0));
                        st16((reg(c, v0) + 4u), static_cast<std::uint16_t>(0u));
                        c.budget -= 3;
                    }
                }
            }
            li(c, s1, reg(c, s1) + 1u);
            c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
            c.budget -= 4;
            again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 32u);
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027F5F8u | kUnwind; return true; } }
        } while (again); }
        li(c, v0, ld32((reg(c, s3) + 1980u)));
        li(c, s0, ld32((reg(c, s3) + 1160u)));
        c.budget -= 4;
        { const bool t = c.r[s0].d[0] == 0ull; li(c, s1, ld32((reg(c, v0) + 80u)));
            if (!t) {
                c.r[v1].sd[0] = sx(0x3F800000u);
                st32((sp0 + 128u), 0u);
                st32((sp0 + 132u), 0u);
                c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                st32((sp0 + 136u), 0u);
                li(c, a1, sp0 + 144u);
                st32((sp0 + 140u), reg(c, v1));
                li(c, a2, sp0 + 128u);
                ld128((reg(c, s1) + 32u) & ~15u, c.r[v0]);
                st128((sp0 + 128u) & ~15u, c.r[v0]);
                st32((sp0 + 156u), reg(c, v1));
                st32((sp0 + 144u), 0u);
                st32((sp0 + 148u), 0u);
                st32((sp0 + 152u), 0u);
                ld128((reg(c, s1) + 16u) & ~15u, c.r[v0]);
                c.budget -= 17;
                st128((sp0 + 144u) & ~15u, c.r[v0]); CALL(0x0015FF50u, 0x0027F72Cu);
                c.r[v1].d[0] = ld16((reg(c, s3) + 2000u));
                li(c, v0, 0u + 9u);
                c.budget -= 4;
                if (c.r[v1].d[0] == c.r[v0].d[0]) {
                    li(c, t9, ld32((reg(c, s0) + 56u)));
                    c.f[12] = c.f[20];
                    li(c, t9, ld32((reg(c, t9) + 152u)));
                    c.budget -= 5;
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0027F750u);
                }
            }
        }
        ld128((reg(c, s1) + 16u) & ~15u, c.r[v0]);
        li(c, a0, reg(c, s3) + 544u);
        st128((reg(c, s3) + 784u) & ~15u, c.r[v0]);
        ld128((reg(c, s1) + 32u) & ~15u, c.r[v0]);
        c.budget -= 6;
        st128((reg(c, s3) + 800u) & ~15u, c.r[v0]); CALL(0x00288F70u, 0x0027F768u);
    }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s2].d[0] + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 8;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 176u);  c.pc = to; return true; }
}

// FUN_0027FF80: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 28A550; 3 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0027FF80(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 448u); sp0 = reg(c, sp);
    st64((sp0 + 144u), c.r[ra].d[0]);
    st16((sp0 + 186u), static_cast<std::uint16_t>(reg(c, t0)));
    st128((sp0 + 128u) & ~15u, c.r[s8]);
    c.r[v0].d[0] = ld16((sp0 + 186u));
    st128((sp0 + 112u) & ~15u, c.r[s7]);
    st128((sp0 + 96u) & ~15u, c.r[s6]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    c.r[s5].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = 0ull + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[v1].d[0] = c.r[v0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    li(c, v0, reg(c, v1) - 1u);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[a1].d[0] = c.r[v0].d[0] & 65535ull;
    c.budget -= 20;
    { const bool t = c.r[v1].sd[0] <= 0; st32((sp0 + 188u), reg(c, a3));
        if (!t) {
            { bool again;
            do {
                st32((reg(c, a3)), 0u);
                c.r[v0].d[0] = c.r[a1].d[0] & 65535ull;
                li(c, v1, reg(c, a1) - 1u);
                li(c, a3, reg(c, a3) + 4u);
                c.r[a1].d[0] = c.r[v1].d[0] & 65535ull;
                c.budget -= 7;
                again = c.r[v0].sd[0] > 0;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027FFD0u | kUnwind; return true; } }
            } while (again); }
            c.budget -= 1;
        }
    }
    c.r[a1].d[0] = 0ull + 0ull;
    c.budget -= 1;
    { bool again;
    do {
        c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
        li(c, v0, reg(c, a1) + 8u);
        li(c, v1, reg(c, v1) << 2);
        c.budget -= 3;
        c.r[a1].d[0] = c.r[v0].d[0] & 65535ull;
        li(c, v1, reg(c, v1) + sp0);
        c.r[v0].d[0] = c.r[a1].sd[0] < 16ll ? 1ull : 0ull;
        li(c, v1, reg(c, v1) + 384u);
        st32((reg(c, v1)), 0u);
        c.budget -= 5;
        st32((reg(c, v1) + 4u), 0u);
        c.budget -= 1;
        st32((reg(c, v1) + 8u), 0u);
        st32((reg(c, v1) + 12u), 0u);
        c.budget -= 2;
        st32((reg(c, v1) + 16u), 0u);
        st32((reg(c, v1) + 20u), 0u);
        st32((reg(c, v1) + 24u), 0u);
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull; st32((reg(c, v1) + 28u), 0u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0027FFF4u | kUnwind; return true; } }
    } while (again); }
    c.r[v1].d[0] = c.r[a2].d[0] & 65535ull;
    c.r[s3].d[0] = 0ull + 0ull;
    li(c, v0, reg(c, v1) << 5);
    c.r[s2].d[0] = 0ull + 0ull;
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, a0) + reg(c, v0));
    li(c, s0, reg(c, v0) + 276u);
    c.budget -= 8;
    { bool again;
    do {
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 3;
        c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0028A550u, 0x00280060u);
        c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 3;
        if (c.r[s1].d[0] != 0ull) {
            li(c, t9, ld32((reg(c, s1) + 12u)));
            li(c, t9, ld32((reg(c, t9) + 96u)));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0028007Cu);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                c.r[v1].d[0] = c.r[s3].d[0] & 65535ull;
                li(c, v0, reg(c, s3) + 1u);
                li(c, v1, reg(c, v1) << 2);
                c.r[s3].d[0] = c.r[v0].d[0] & 65535ull;
                li(c, v0, reg(c, v1) + sp0);
                st32((reg(c, v0) + 384u), reg(c, s1));
                c.budget -= 7;
            }
        }
        li(c, v0, reg(c, s2) + 1u);
        c.r[s2].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[s2].sd[0] < 16ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00280054u | kUnwind; return true; } }
    } while (again); }
    li(c, s8, sp0 + 372u);
    li(c, s3, sp0 + 356u);
    li(c, s2, sp0 + 360u);
    c.budget -= 3;
L_002800C0:;
    for (;;) {
        c.r[s7].d[0] = 0ull + 0ull;
        c.budget -= 2;
        { bool again;
        do {
            c.r[v0].d[0] = c.r[s7].d[0] & 65535ull;
            li(c, v0, reg(c, v0) << 2);
            li(c, v0, reg(c, v0) + sp0);
            li(c, s6, reg(c, v0) + 384u);
            li(c, s1, ld32((reg(c, s6))));
            li(c, v0, reg(c, s6) + 4u);
            li(c, s0, ld32((reg(c, s6) + 4u)));
            c.budget -= 9;
            { const bool t = c.r[s1].d[0] == 0ull; st128((sp0 + 160u) & ~15u, c.r[v0]);
                if (!t) {
                    c.budget -= 2;
                    if (c.r[s0].d[0] != 0ull) {
                        li(c, t9, ld32((reg(c, s1) + 12u)));
                        li(c, a0, sp0 + 288u);
                        li(c, t9, ld32((reg(c, t9) + 60u)));
                        c.budget -= 5;
                        c.r[a1].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x00280108u);
                        li(c, t9, ld32((reg(c, s0) + 12u)));
                        li(c, v0, sp0 + 288u);
                        ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
                        li(c, a0, sp0 + 224u);
                        c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
                        li(c, t9, ld32((reg(c, t9) + 60u)));
                        c.budget -= 8;
                        st128((sp0 + 368u) & ~15u, c.r[v0]); VCALL(0x00280128u);
                        li(c, v0, sp0 + 224u);
                        c.r[a0].sd[0] = sx(0x3F800000u);
                        ld128((reg(c, v0) + 48u) & ~15u, c.r[v1]);
                        c.f[6] = ld32((reg(c, s5) + 4u));
                        c.f[2] = ld32((reg(c, s8)));
                        st32((sp0 + 352u), 0u);
                        st32((reg(c, s3)), 0u);
                        c.f[8] = ld32((reg(c, s5) + 8u));
                        st32((reg(c, s2)), 0u);
                        c.f[4] = ld32((reg(c, s5)));
                        c.f[3] = ld32((sp0 + 368u));
                        li(c, v0, sp0 + 376u);
                        c.f[0] = ld32((reg(c, v0)));
                        c.f[5] = fp::ee::sub(c.fcr31, c.f[6], c.f[2]);
                        c.facc = fp::ee::mul(c.fcr31, c.f[5], c.f[5]);
                        li(c, v0, sp0 + 364u);
                        st32((reg(c, v0)), reg(c, a0));
                        c.f[7] = fp::ee::sub(c.fcr31, c.f[8], c.f[0]);
                        st128((sp0 + 352u) & ~15u, c.r[v1]);
                        li(c, v0, sp0 + 220u);
                        st32((reg(c, v0)), reg(c, a0));
                        li(c, v0, sp0 + 204u);
                        c.f[1] = ld32((reg(c, s2)));
                        st32((reg(c, v0)), reg(c, a0));
                        c.f[0] = ld32((sp0 + 352u));
                        li(c, v0, sp0 + 212u);
                        st32((reg(c, v0)), c.f[5]);
                        li(c, v0, sp0 + 216u);
                        st32((reg(c, v0)), c.f[7]);
                        li(c, v0, sp0 + 200u);
                        c.f[2] = fp::ee::sub(c.fcr31, c.f[8], c.f[1]);
                        c.f[1] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
                        c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[1]);
                        st32((sp0 + 208u), c.f[1]);
                        c.f[1] = ld32((reg(c, s3)));
                        c.f[0] = fp::ee::sub(c.fcr31, c.f[4], c.f[0]);
                        st32((reg(c, v0)), c.f[2]);
                        c.f[1] = fp::ee::sub(c.fcr31, c.f[6], c.f[1]);
                        li(c, v0, sp0 + 196u);
                        c.f[3] = fp::ee::madd(c.fcr31, c.facc, c.f[7], c.f[7]);
                        c.facc = fp::ee::mul(c.fcr31, c.f[1], c.f[1]);
                        st32((sp0 + 192u), c.f[0]);
                        c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[0]);
                        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[2]);
                        fpu_compare(c, fp::key(c.f[3]) <= fp::key(c.f[0]));
                        c.budget -= 47;
                        { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, v0)), c.f[1]);
                            if (!t) {
                                ld128((sp0 + 160u) & ~15u, c.r[v0]);
                                st32((reg(c, s6)), reg(c, s0));
                                c.budget -= 4;
                                { const bool t = 0ull == 0ull; st32((reg(c, v0)), reg(c, s1));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002800C0u | kUnwind; return true; } goto L_002800C0; } }
                            }
                        }
                    }
                }
            }
            li(c, v0, reg(c, s7) + 1u);
            c.r[s7].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = c.r[s7].sd[0] < 15ll ? 1ull : 0ull;
            c.budget -= 5;
            again = c.r[v0].d[0] != 0ull;
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002800C8u | kUnwind; return true; } }
        } while (again); }
        break;
    }
    c.r[v0].d[0] = ld16((sp0 + 186u));
    c.r[a2].d[0] = 0ull + 0ull;
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    { bool again;
    do {
        c.r[v0].d[0] = c.r[a2].d[0] & 65535ull;
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, v0) + sp0);
        li(c, a0, ld32((reg(c, v0) + 384u)));
        c.budget -= 6;
        if (c.r[a0].d[0] != 0ull) {
            c.r[v1].d[0] = c.r[s4].d[0] & 65535ull;
            li(c, v0, reg(c, s4) + 1u);
            c.r[s4].d[0] = c.r[v0].d[0] & 65535ull;
            li(c, v1, reg(c, v1) << 2);
            li(c, v0, ld32((sp0 + 188u)));
            c.r[at].d[0] = c.r[s4].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
            li(c, v0, reg(c, v0) + reg(c, v1));
            c.budget -= 9;
            { const bool t = c.r[at].d[0] == 0ull; st32((reg(c, v0)), reg(c, a0));
                if (t) {
                    c.r[v0].d[0] = c.r[s4].d[0] + 0ull;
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
                    c.budget -= 13;
                    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
                }
            }
            c.budget -= 1;
        }
        li(c, v0, reg(c, a2) + 1u);
        c.r[a2].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[a2].sd[0] < 16ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00280218u | kUnwind; return true; } }
    } while (again); }
    c.budget -= 1;
    c.r[v0].d[0] = c.r[s4].d[0] + 0ull;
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
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
}

// FUN_00280420: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 145610, 1CC730, 28A510, 28A550, 28D1E0, 29DE50, 29F790, 2A3B70, 2A6550, 2A69A0, 2AFA30, 322CE0, 389770; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00280420(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 272u); sp0 = reg(c, sp);
    st64((sp0 + 144u), c.r[ra].d[0]);
    st128((sp0 + 128u) & ~15u, c.r[s8]);
    st128((sp0 + 112u) & ~15u, c.r[s7]);
    st128((sp0 + 96u) & ~15u, c.r[s6]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    li(c, a0, ld32((reg(c, a0) + 1988u)));
    c.budget -= 15;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        CALL(0x00389770u, 0x00280464u);
    }
    st16((sp0 + 176u), static_cast<std::uint16_t>(0u));
    li(c, s7, sp0 + 228u);
    li(c, s8, sp0 + 232u);
    c.budget -= 3;
    { bool again;
    do {
        c.r[v0].d[0] = ld16((sp0 + 176u));
        c.r[s4].d[0] = 0ull + 0ull;
        c.r[s6].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 4;
        { bool again;
        do {
            c.r[v0].d[0] = c.r[s4].d[0] & 65535ull;
            li(c, v0, reg(c, v0) + 1u);
            c.r[a1].d[0] = 0ull + 0ull;
            c.r[v1].d[0] = c.r[v0].d[0] & 1ull;
            li(c, v0, reg(c, v1) << 5);
            li(c, v0, reg(c, v0) + reg(c, v1));
            li(c, v0, reg(c, v0) << 2);
            li(c, v0, reg(c, s5) + reg(c, v0));
            c.budget -= 10;
            li(c, a0, reg(c, v0) + 276u); CALL(0x0028A550u, 0x002804A8u);
            c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
            c.r[v1].d[0] = c.r[s4].d[0] & 65535ull;
            li(c, v0, reg(c, v1) << 5);
            c.r[s2].d[0] = 0ull + 0ull;
            li(c, v0, reg(c, v0) + reg(c, v1));
            li(c, v0, reg(c, v0) << 2);
            li(c, v0, reg(c, s5) + reg(c, v0));
            li(c, v0, reg(c, v0) + 276u);
            st32((sp0 + 160u), reg(c, v0));
            c.budget -= 10;
            { bool again;
            do {
                li(c, a0, ld32((sp0 + 160u)));
                c.budget -= 3;
                c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0028A510u, 0x002804DCu);
                c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
                c.budget -= 3;
                if (c.r[s1].d[0] != 0ull) {
                    c.budget -= 2;
                    if (c.r[s6].d[0] == 0ull) {
                        li(c, v0, ld32((reg(c, s5) + combate::escenario)));
                        c.budget -= 3;
                        if (c.r[v0].d[0] != 0ull) {
                            c.budget -= 2;
                            li(c, a0, ld32((reg(c, s1) + luchador::puntero_nodo))); CALL(0x00322CE0u, 0x0028069Cu);
                            li(c, v0, ld32((reg(c, s5) + combate::escenario)));
                            li(c, a0, sp0 + 256u);
                            c.r[a1].d[0] = ld16((reg(c, v0) + 448u));
                            c.budget -= 5;
                            c.r[a2].d[0] = c.r[s4].d[0] + 0ull; CALL(0x002AFA30u, 0x002806B0u);
                            ld128((sp0 + 256u) & ~15u, c.r[v1]);
                            li(c, v0, ld32((reg(c, s1) + luchador::puntero_nodo)));
                            c.budget -= 4;
                            { const bool t = 0ull == 0ull; st128((reg(c, v0) + 48u) & ~15u, c.r[v1]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00280500u | kUnwind; return true; } goto L_00280500; } }
                        }
                        c.budget -= 1;
L_00280500:;
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x002A6550u, 0x00280508u);
                        c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                        c.budget -= 3;
                        st32((reg(c, s1) + 16832u), 0u); CALL(0x002A3B70u, 0x00280514u);
                        li(c, a0, reg(c, s1) + 192u);
                        li(c, a1, 0u + 1u);
                        c.budget -= 4;
                        st8((reg(c, s1) + 1764u), static_cast<std::uint8_t>(0u)); CALL(0x0028D1E0u, 0x00280524u);
                        li(c, a0, ld32((reg(c, s1) + 16612u)));
                        c.budget -= 3;
                        { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_00280638; } }
                        c.r[a1].d[0] = 0ull + 0ull;
                        c.budget -= 3;
                        li(c, a2, 0u + 250u); CALL(0x001CC730u, 0x0028053Cu);
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_00280638; } }
                    }
                    c.budget -= 2;
                    if (c.r[s3].d[0] != 0ull) {
                        c.r[v1].sd[0] = sx(0xBF800000u);
                        li(c, v0, sp0 + 244u);
                        st32((reg(c, v0)), reg(c, v1));
                        li(c, a1, sp0 + 208u);
                        li(c, v0, sp0 + 248u);
                        c.r[v1].sd[0] = sx(0x3F800000u);
                        st32((reg(c, v0)), 0u);
                        li(c, a2, sp0 + 192u);
                        li(c, v0, sp0 + 252u);
                        st32((sp0 + 240u), 0u);
                        st32((reg(c, v0)), reg(c, v1));
                        li(c, a3, sp0 + 240u);
                        li(c, v0, sp0 + 236u);
                        li(c, s0, ld32((reg(c, s1) + luchador::puntero_nodo)));
                        st32((reg(c, v0)), reg(c, v1));
                        li(c, v0, ld32((reg(c, s3) + luchador::puntero_nodo)));
                        st32((sp0 + 224u), 0u);
                        st32((reg(c, s7)), 0u);
                        st32((reg(c, s8)), 0u);
                        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                        c.f[1] = ld32((reg(c, v0) + 56u));
                        c.f[0] = ld32((reg(c, v0) + 48u));
                        ld128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
                        st128((sp0 + 224u) & ~15u, c.r[v0]);
                        st32((sp0 + 192u), c.f[0]);
                        li(c, v0, sp0 + 200u);
                        st32((reg(c, v0)), c.f[1]);
                        li(c, v0, sp0 + 196u);
                        st32((reg(c, v0)), 0u);
                        c.f[0] = ld32((sp0 + 224u));
                        li(c, v0, sp0 + 204u);
                        st32((reg(c, v0)), reg(c, v1));
                        c.f[1] = ld32((reg(c, s8)));
                        li(c, v0, sp0 + 220u);
                        st32((reg(c, v0)), reg(c, v1));
                        li(c, v0, sp0 + 212u);
                        st32((reg(c, v0)), 0u);
                        st32((sp0 + 208u), c.f[0]);
                        li(c, v0, sp0 + 216u);
                        c.budget -= 41;
                        st32((reg(c, v0)), c.f[1]); CALL(0x00145610u, 0x002805F4u);
                        c.f[0] = ld32((reg(c, s7)));
                        c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                        c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
                        c.budget -= 5;
                        st32((reg(c, s0) + 52u), c.f[0]); CALL(0x0029F790u, 0x00280608u);
                    }
                    c.r[v0].sd[0] = sx(0x40800000u);
                    c.f[12] = reg(c, v0);
                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                    c.budget -= 5;
                    c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x0028061Cu);
                    c.budget -= 2;
                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x002A69A0u, 0x00280624u);
                    li(c, t9, ld32((reg(c, s1) + luchador::tabla_virtual)));
                    li(c, t9, ld32((reg(c, t9) + 84u)));
                    c.budget -= 4;
                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x00280634u);
                    c.budget -= 1;
L_00280638:;
                    li(c, t9, ld32((reg(c, s1) + 468u)));
                    li(c, t9, ld32((reg(c, t9) + 232u)));
                    c.budget -= 4;
                    li(c, a0, reg(c, s1) + 192u); VCALL(0x00280648u);
                }
                li(c, v1, reg(c, s2) + 1u);
                c.r[s2].d[0] = c.r[v1].d[0] & 65535ull;
                c.r[v1].d[0] = c.r[s2].sd[0] < 16ll ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002804D0u | kUnwind; return true; } }
            } while (again); }
            li(c, v1, reg(c, s4) + 1u);
            c.r[s4].d[0] = c.r[v1].d[0] & 65535ull;
            c.r[v1].d[0] = c.r[s4].sd[0] < 2ll ? 1ull : 0ull;
            c.budget -= 5;
            again = c.r[v1].d[0] != 0ull;
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00280480u | kUnwind; return true; } }
        } while (again); }
        c.r[v1].d[0] = ld16((sp0 + 176u));
        li(c, v1, reg(c, v1) + 1u);
        st16((sp0 + 176u), static_cast<std::uint16_t>(reg(c, v1)));
        c.r[v1].d[0] = ld16((sp0 + 176u));
        c.r[v1].d[0] = c.r[v1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 7;
        again = c.r[v1].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00280470u | kUnwind; return true; } }
    } while (again); }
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
    c.budget -= 12;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 272u);  c.pc = to; return true; }
}

// ---- bloque 29 ---------------------------------------------------------------------------------------------------------

// FUN_00280CF0: si p = *(a0+272) != 0: recorre i = 0..15 llamando FUN_0028A510(a0+408, i) (r) y, si r != 0, la funcion indirecta
// *(*(r+12)+96)(r) devuelve != 0 y u16(r+16838) & 1 != 0, se queda con r (s1). Si se quedo con uno: llama FUN_00322CE0(sp+240),
// *(*(s1+12)+60)(sp+96, s1), guarda en sp+288 la Vec4 de sp+96+48 y llama *(*(p+144)+100)(p, sp+240). Si no: llama FUN_00322CE0(sp+176),
// pone en sp+224 la Vec4 (0, 0x7F7FFFFF, 0, 1.0 como float) y llama *(*(p+144)+100)(p, sp+176). Evidencia: traduccion. Confianza: baja.
bool object_find_flagged_entry_and_call(Cpu &c, std::uint32_t depth) {
    enter(c, 304, 64);
    save(c, s3, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    li(c, v1, ld32(reg(c, a0) + 272u));
    c.budget -= 9;
    move(c, s2, a0);
    if (c.r[v1].d[0] != 0ull) {
        li(c, s1, 0u);
        li(c, s0, 0u);
        c.budget -= 2;
        for (;;) {
            c.budget -= 3;
            li(c, a0, reg(c, s2) + 408u);
            move(c, a1, s0);
            CALL(0x0028A510u, 0x00280D30u);
            move(c, s3, v0);
            c.budget -= 3;
            if (c.r[s3].d[0] != 0ull) {
                li(c, t9, ld32(reg(c, s3) + 12u));
                li(c, t9, ld32(reg(c, t9) + 96u));
                c.budget -= 4;
                move(c, a0, s3);
                if (!jalv(c, 0x00280D4Cu, depth)) return true;
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[v0].d[0] = ld16(reg(c, s3) + 16838u);
                    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                    c.budget -= 4;
                    if (c.r[v0].d[0] != 0ull) {
                        move(c, s1, s3);
                        c.budget -= 1;
                        break;
                    }
                }
            }
            li(c, v0, reg(c, s0) + 1u);
            c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = c.r[s0].sd[0] < 16ll ? 1ull : 0ull;
            c.budget -= 5;
            if (c.r[v0].d[0] != 0ull) {
                if (c.budget < 0 && preempt(c)) {
                    c.pc = 0x00280D24u | kUnwind;
                    return true;
                }
                continue;
            }
            c.budget -= 2;
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x00280D68u | kUnwind;
                return true;
            }
            break;
        }
        c.budget -= 2;
        if (c.r[s1].d[0] != 0ull) {
            c.budget -= 2;
            li(c, a0, t + 240u);
            CALL(0x00322CE0u, 0x00280D78u);
            li(c, t9, ld32(reg(c, s1) + 12u));
            li(c, a0, t + 96u);
            li(c, t9, ld32(reg(c, t9) + 60u));
            c.budget -= 5;
            move(c, a1, s1);
            if (!jalv(c, 0x00280D8Cu, depth)) return true;
            li(c, v0, t + 96u);
            ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
            st128((t + 288u) & ~15u, c.r[v0]);
            li(c, a0, ld32(reg(c, s2) + 272u));
            li(c, t9, ld32(reg(c, a0) + 144u));
            li(c, t9, ld32(reg(c, t9) + 100u));
            c.budget -= 8;
            li(c, a1, t + 240u);
            if (!jalv(c, 0x00280DACu, depth)) return true;
            c.budget -= 2;
        } else {
            c.budget -= 2;
            li(c, a0, t + 176u);
            CALL(0x00322CE0u, 0x00280DD8u);
            li(c, v0, 0x7F7F0000u);
            st32(t + 80u, 0u);
            c.r[v0].d[0] = c.r[v0].d[0] | 65535ull;
            st32(t + 88u, 0u);
            st32(t + 84u, reg(c, v0));
            li(c, v0, 0x3F800000u);
            st32(t + 92u, reg(c, v0));
            ld128((t + 80u) & ~15u, c.r[v0]);
            st128((t + 224u) & ~15u, c.r[v0]);
            li(c, a0, ld32(reg(c, s2) + 272u));
            li(c, t9, ld32(reg(c, a0) + 144u));
            li(c, t9, ld32(reg(c, t9) + 100u));
            c.budget -= 14;
            li(c, a1, t + 176u);
            if (!jalv(c, 0x00280E10u, depth)) return true;
            c.budget -= 2;
        }
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x00280D14u | kUnwind;
            return true;
        }
    }
    c.budget -= 2;
    restore_ra(c, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 6;
    return leave(c, 304);
}

// FUN_00280E30: si *(a0+268) != 0: r = FUN_0028A510(a0+276, 0); si r != 0, p = *(r+96) != 0, *(*(p+12)+96)(p) != 0, y tras *(*(p+12)+64)(sp+96, p),
// toma la fila +48 de sp+96 en sp+304, le resta 3.0 al float de sp+308 y marca que hubo p. Con p: FUN_00322CE0(sp+240), copia sp+304 a sp+288 y llama
// *(*(*(a0+268)+144)+100)(*(a0+268), sp+240). Sin p: FUN_00322CE0(sp+176), pone en sp+224 la Vec4 (0, 0x7F7FFFFF, 0, 1.0) y llama esa misma funcion
// indirecta con sp+176. Evidencia: traduccion. Confianza: baja.
bool object_call_virtual_with_vec4_or_default(Cpu &c, std::uint32_t depth) {
    enter(c, 320, 64);
    save(c, s3, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    li(c, v1, ld32(reg(c, a0) + 268u));
    c.budget -= 9;
    move(c, s1, a0);
    if (c.r[v1].d[0] != 0ull) {
        li(c, v0, 0x3F800000u);
        li(c, s0, t + 308u);
        st32(t + 316u, reg(c, v0));
        li(c, a0, reg(c, s1) + 276u);
        li(c, a1, 0u);
        st32(t + 304u, 0u);
        st32(reg(c, s0), 0u);
        li(c, s3, 0u);
        c.budget -= 10;
        st32(t + 312u, 0u);
        CALL(0x0028A510u, 0x00280E84u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            li(c, s2, ld32(reg(c, v0) + 96u));
            c.budget -= 3;
            if (c.r[s2].d[0] != 0ull) {
                li(c, t9, ld32(reg(c, s2) + 12u));
                li(c, t9, ld32(reg(c, t9) + 96u));
                c.budget -= 4;
                move(c, a0, s2);
                if (!jalv(c, 0x00280EA8u, depth)) return true;
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    li(c, t9, ld32(reg(c, s2) + 12u));
                    li(c, a0, t + 96u);
                    li(c, t9, ld32(reg(c, t9) + 64u));
                    c.budget -= 5;
                    move(c, a1, s2);
                    if (!jalv(c, 0x00280EC4u, depth)) return true;
                    li(c, v1, t + 96u);
                    li(c, v0, 0x40400000u);
                    ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
                    c.f[0] = reg(c, v0);
                    li(c, s3, 1u);
                    st128((t + 304u) & ~15u, c.r[v1]);
                    c.f[1] = ld32(reg(c, s0));
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                    c.budget -= 10;
                    st32(reg(c, s0), c.f[0]);
                }
            }
        }
        // 0x280F60
        c.budget -= 2;
        if (c.r[s3].d[0] == 0ull) {
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x00280F18u | kUnwind;
                return true;
            }
            c.budget -= 2;
            li(c, a0, t + 176u);
            CALL(0x00322CE0u, 0x00280F20u);
            li(c, v0, 0x7F7F0000u);
            st32(t + 80u, 0u);
            c.r[v0].d[0] = c.r[v0].d[0] | 65535ull;
            st32(t + 88u, 0u);
            st32(t + 84u, reg(c, v0));
            li(c, v0, 0x3F800000u);
            st32(t + 92u, reg(c, v0));
            ld128((t + 80u) & ~15u, c.r[v0]);
            st128((t + 224u) & ~15u, c.r[v0]);
            li(c, a0, ld32(reg(c, s1) + 268u));
            li(c, t9, ld32(reg(c, a0) + 144u));
            li(c, t9, ld32(reg(c, t9) + 100u));
            c.budget -= 14;
            li(c, a1, t + 176u);
            if (!jalv(c, 0x00280F58u, depth)) return true;
            c.budget -= 2;
        } else {
            c.budget -= 2;
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x00280EECu | kUnwind;
                return true;
            }
            c.budget -= 2;
            li(c, a0, t + 240u);
            CALL(0x00322CE0u, 0x00280EF4u);
            ld128((t + 304u) & ~15u, c.r[v0]);
            st128((t + 288u) & ~15u, c.r[v0]);
            li(c, a0, ld32(reg(c, s1) + 268u));
            li(c, t9, ld32(reg(c, a0) + 144u));
            li(c, t9, ld32(reg(c, t9) + 100u));
            c.budget -= 7;
            li(c, a1, t + 240u);
            if (!jalv(c, 0x00280F10u, depth)) return true;
            c.budget -= 2;
        }
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x00280E54u | kUnwind;
            return true;
        }
    }
    c.budget -= 2;
    restore_ra(c, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 6;
    return leave(c, 320);
}

// FUN_00280F90: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 322CE0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00280F90(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    li(c, s0, ld32((reg(c, a1) + 80u)));
    c.budget -= 7;
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull; CALL(0x00322CE0u, 0x00280FACu);
    ld128((reg(c, s0)) & ~15u, c.r[v1]);
    st128((reg(c, s1)) & ~15u, c.r[v1]);
    ld128((reg(c, s0) + 16u) & ~15u, c.r[v1]);
    st128((reg(c, s1) + 16u) & ~15u, c.r[v1]);
    ld128((reg(c, s0) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, s1) + 32u) & ~15u, c.r[v1]);
    ld128((reg(c, s0) + 48u) & ~15u, c.r[v1]);
    st128((reg(c, s1) + 48u) & ~15u, c.r[v1]);
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 48u);  c.pc = to; return true; }
}

// FUN_00281200: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 188AC0, 27FE40, 280320, 280A10, 280CF0, 280E30, 281080, 287B50, 2883E0, 2896C0, 289E20, 28A120, 28A1A0, 28A280, 28A510, 28B2A0, 28BCA0, 332530, 388C80; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool battle_update_00281200(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 144u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x00510000u);
    st64((sp0 + 80u), c.r[ra].d[0]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    c.f[20] = ld32((reg(c, a0) + 88u));
    c.f[0] = ld32((reg(c, a0) + 108u));
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
    st32((reg(c, a0) + 108u), c.f[0]);
    c.f[12] = ld32((reg(c, v0) + 5904u));
    li(c, v0, ld32((reg(c, a0) + 128u)));
    c.budget -= 17;
    li(c, a0, ld32((reg(c, v0)))); CALL(0x00188AC0u, 0x00281244u);
    li(c, a0, ld32((reg(c, s0) + 1988u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        c.f[12] = c.f[20]; CALL(0x00388C80u, 0x00281258u);
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00280320u, 0x00281260u);
    li(c, a0, ld32((reg(c, s0) + 1984u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        c.f[12] = ld32((reg(c, s0) + 88u)); CALL(0x00332530u, 0x00281274u);
    }
    c.r[s3].d[0] = 0ull + 0ull;
    c.budget -= 1;
    { bool again;
    do {
        c.r[v1].d[0] = c.r[s3].d[0] & 65535ull;
        c.r[s2].d[0] = 0ull + 0ull;
        li(c, v0, reg(c, v1) << 5);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, s0) + reg(c, v0));
        li(c, s1, reg(c, v0) + 276u);
        c.budget -= 8;
        { bool again;
        do {
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 3;
            c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0028A510u, 0x002812A4u);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                c.r[a1].d[0] = 0ull + 0ull;
                c.budget -= 1;
                { bool again;
                do {
                    li(c, a0, reg(c, v0) + reg(c, a1));
                    st8((reg(c, a0) + 14976u), static_cast<std::uint8_t>(0u));
                    li(c, a1, reg(c, a1) + 8u);
                    st8((reg(c, a0) + 14977u), static_cast<std::uint8_t>(0u));
                    c.r[v1].d[0] = c.r[a1].d[0] < static_cast<std::uint64_t>(18ll) ? 1ull : 0ull;
                    st8((reg(c, a0) + 14978u), static_cast<std::uint8_t>(0u));
                    st8((reg(c, a0) + 14979u), static_cast<std::uint8_t>(0u));
                    st8((reg(c, a0) + 14980u), static_cast<std::uint8_t>(0u));
                    st8((reg(c, a0) + 14981u), static_cast<std::uint8_t>(0u));
                    st8((reg(c, a0) + 14982u), static_cast<std::uint8_t>(0u));
                    c.budget -= 12;
                    again = c.r[v1].d[0] != 0ull; st8((reg(c, a0) + 14983u), static_cast<std::uint8_t>(0u));
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002812B0u | kUnwind; return true; } }
                } while (again); }
                li(c, v0, reg(c, v0) + reg(c, a1));
                st8((reg(c, v0) + 14976u), static_cast<std::uint8_t>(0u));
                st8((reg(c, v0) + 14977u), static_cast<std::uint8_t>(0u));
                c.budget -= 4;
            }
            li(c, v0, reg(c, s2) + 1u);
            c.r[s2].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = c.r[s2].sd[0] < 16ll ? 1ull : 0ull;
            c.budget -= 5;
            again = c.r[v0].d[0] != 0ull;
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00281298u | kUnwind; return true; } }
        } while (again); }
        li(c, v0, reg(c, s3) + 1u);
        c.r[s3].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[s3].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00281278u | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    li(c, a0, reg(c, s0) + 1164u); CALL(0x0028BCA0u, 0x00281320u);
    c.budget -= 2;
    li(c, a0, reg(c, s0) + 1164u); CALL(0x0028B2A0u, 0x00281328u);
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 1;
    { bool again;
    do {
        c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
        li(c, v0, reg(c, v1) << 5);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, s0) + reg(c, v0));
        c.budget -= 7;
        li(c, a0, reg(c, v0) + 276u); CALL(0x0028A280u, 0x00281348u);
        li(c, v0, reg(c, s1) + 1u);
        c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0028132Cu | kUnwind; return true; } }
    } while (again); }
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 1;
    { bool again;
    do {
        c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
        li(c, v0, reg(c, v1) << 5);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, s0) + reg(c, v0));
        c.budget -= 7;
        li(c, a0, reg(c, v0) + 276u); CALL(0x0028A1A0u, 0x0028137Cu);
        li(c, v0, reg(c, s1) + 1u);
        c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00281360u | kUnwind; return true; } }
    } while (again); }
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 1;
    { bool again;
    do {
        c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
        li(c, v0, reg(c, v1) << 5);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, s0) + reg(c, v0));
        c.budget -= 7;
        li(c, a0, reg(c, v0) + 276u); CALL(0x0028A120u, 0x002813B0u);
        li(c, v0, reg(c, s1) + 1u);
        c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00281394u | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00281080u, 0x002813CCu);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0027FE40u, 0x002813D4u);
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 1;
    { bool again;
    do {
        c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
        li(c, v0, reg(c, v1) << 5);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, s0) + reg(c, v0));
        c.budget -= 7;
        li(c, a0, reg(c, v0) + 276u); CALL(0x00289E20u, 0x002813F4u);
        li(c, v0, reg(c, s1) + 1u);
        c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002813D8u | kUnwind; return true; } }
    } while (again); }
    c.r[v0].d[0] = ld8((reg(c, s0) + 2240u));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        li(c, v1, ld32((reg(c, gp) - 28968u)));
        li(c, v0, 0u + 6u);
        c.r[v1].d[0] = ld16((reg(c, v1) + combate::camara_pelea + camara_pelea::modo));
        c.budget -= 5;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            li(c, a0, reg(c, s0) + 276u);
            c.budget -= 3;
            c.r[a1].d[0] = 0ull + 0ull; CALL(0x0028A510u, 0x00281434u);
            c.r[v1].d[0] = ld8((reg(c, s0) + 2234u));
            c.budget -= 3;
            { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_00281538; } }
            li(c, a1, ld32((reg(c, gp) - 28968u)));
            li(c, v1, 0u + 3u);
            li(c, a0, reg(c, a1) + combate::camara_pelea);
            c.r[a1].d[0] = ld16((reg(c, a1) + combate::camara_pelea + camara_pelea::modo));
            c.budget -= 6;
            if (c.r[a1].d[0] == c.r[v1].d[0]) {
                c.budget -= 2;
                c.r[a1].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00287B50u, 0x00281460u);
            }
        }
    }
    li(c, a0, reg(c, s0) + 544u);
    c.budget -= 1;
L_00281464:;
    c.budget -= 2;
    c.f[12] = c.f[20]; CALL(0x002896C0u, 0x0028146Cu);
    li(c, a0, ld32((reg(c, s0) + 1160u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, a0) + 56u)));
        li(c, t9, ld32((reg(c, t9) + 152u)));
        c.budget -= 4;
        c.f[12] = c.f[20]; VCALL(0x00281488u);
    }
    li(c, a1, ld32((reg(c, s0) + 1160u)));
    c.r[a0].sd[0] = sx(0x3F800000u);
    li(c, v1, sp0 + 132u);
    li(c, v0, sp0 + 136u);
    c.f[0] = reg(c, a0);
    st32((sp0 + 140u), reg(c, a0));
    c.f[1] = 0u;
    st32((sp0 + 128u), 0u);
    st32((reg(c, v1)), 0u);
    c.r[a0].d[0] = ld16((reg(c, a1) + 352u));
    c.budget -= 12;
    { const bool t = c.r[a0].sd[0] <= 0; st32((reg(c, v0)), 0u);
        if (t) {
            c.r[a0].sd[0] = sx(0x3C230000u);
            c.r[t1].d[0] = ld16((reg(c, a1) + 448u));
            c.r[a0].d[0] = c.r[a0].d[0] | 55050ull;
            c.r[a3].sd[0] = sx(0x00490000u);
            c.f[4] = reg(c, a0);
            c.r[t0].sd[0] = sx(0x00490000u);
            c.r[a2].sd[0] = sx(0x00490000u);
            li(c, a3, reg(c, a3) - 19614u);
            st32((sp0 + 124u), c.f[0]);
            c.r[a0].sd[0] = sx(0x44160000u);
            c.f[0] = reg(c, a0);
            li(c, t0, reg(c, t0) - 19616u);
            c.r[a1].sd[0] = sx(0x44480000u);
            li(c, a2, reg(c, a2) - 19612u);
            li(c, a0, reg(c, t1) << 3);
            li(c, a0, reg(c, a0) - reg(c, t1));
            li(c, a0, reg(c, a0) << 2);
            c.f[2] = reg(c, a1);
            li(c, t0, reg(c, t0) + reg(c, a0));
            li(c, a1, reg(c, a3) + reg(c, a0));
            c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a1))));
            li(c, a0, reg(c, a2) + reg(c, a0));
            c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, t0))));
            c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a0))));
            c.f[1] = reg(c, a1);
            c.f[3] = reg(c, a2);
            c.f[1] = fp::cvt_s_w(c.f[1]);
            st32((sp0 + 116u), c.f[1]);
            c.f[1] = reg(c, a0);
            c.f[3] = fp::cvt_s_w(c.f[3]);
            c.f[1] = fp::cvt_s_w(c.f[1]);
            st32((sp0 + 112u), c.f[3]);
            st32((sp0 + 120u), c.f[1]);
            ld128((sp0 + 112u) & ~15u, c.r[a0]);
            st128((sp0 + 128u) & ~15u, c.r[a0]);
            c.f[5] = ld32((sp0 + 128u));
            c.f[3] = ld32((reg(c, v0)));
            c.f[1] = ld32((reg(c, v1)));
            c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
            c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            st32((sp0 + 128u), c.f[4]);
            st32((reg(c, v0)), c.f[2]);
            c.budget -= 45;
            st32((reg(c, v1)), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0028150Cu | kUnwind; return true; }
        } else {
            li(c, a0, ld32((reg(c, a1) + 356u)));
            ld128((reg(c, a0)) & ~15u, c.r[a0]);
            st128((sp0 + 128u) & ~15u, c.r[a0]);
            c.f[0] = ld32((sp0 + 128u));
            fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
            c.budget -= 7;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.f[0] = ld32((reg(c, gp) - 30840u));
                c.budget -= 3;
                st32((sp0 + 128u), c.f[0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x002814D4u | kUnwind; return true; }
            }
            c.f[0] = ld32((sp0 + 132u));
            c.f[1] = 0u;
            fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
            c.budget -= 6;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.f[0] = ld32((reg(c, gp) - 30836u));
                c.budget -= 3;
                st32((reg(c, v1)), c.f[0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x002814ECu | kUnwind; return true; }
            }
            c.f[0] = ld32((sp0 + 136u));
            c.f[1] = 0u;
            fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
            c.budget -= 6;
            if (!(!(c.fcr31 & kFpuCondition))) {
                c.f[0] = ld32((reg(c, gp) - 30832u));
                st32((reg(c, v0)), c.f[0]);
                c.budget -= 2;
            }
        }
    }
    ld128((sp0 + 128u) & ~15u, c.r[v1]);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    li(c, v0, ld32((reg(c, s0) + 1160u)));
    c.budget -= 5;
    st128((reg(c, v0) + 432u) & ~15u, c.r[v1]); CALL(0x00280A10u, 0x00281520u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00280E30u, 0x00281528u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00280CF0u, 0x00281530u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
L_00281538:;
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    c.budget -= 4;
    li(c, a0, reg(c, v0) + combate::camara_pelea); CALL(0x002883E0u, 0x00281548u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, a0, reg(c, s0) + 544u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00281464u | kUnwind; return true; } goto L_00281464; } }
}

// FUN_00283680: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1AF5B0, 322CE0; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00283680(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 144u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x42700000u);
    st64((sp0 + 64u), c.r[ra].d[0]);
    c.f[2] = reg(c, v1);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[a2].d[0] = 0ull + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    li(c, a1, reg(c, s3) + 116u);
    st128((sp0) & ~15u, c.r[s0]);
    c.f[0] = ld32((reg(c, a0) + 116u));
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[12]);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[2]));
    c.budget -= 16;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, a0) + 116u), c.f[0]);
        if (!t) {
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[2]));
            c.budget -= 3;
            { const bool t = (c.fcr31 & kFpuCondition) != 0; c.r[a2].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                if (!t) {
                    c.r[v1].sd[0] = sx(0x42740000u);
                    c.f[1] = reg(c, v1);
                    c.budget -= 2;
                    { bool again;
                    do {
                        c.f[0] = ld32((reg(c, a1)));
                        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[2]));
                        st32((reg(c, a1)), c.f[0]);
                        c.budget -= 7;
                        again = !(c.fcr31 & kFpuCondition);
                        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002836D4u | kUnwind; return true; } }
                    } while (again); }
                }
            }
        }
    }
    c.budget -= 2;
    if (c.r[a2].d[0] != 0ull) {
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        li(c, a1, 0u + 14u);
        c.r[a2].d[0] = 0ull + 0ull;
        li(c, a0, ld32((reg(c, v0) + 1976u)));
        li(c, a3, ld32((reg(c, v0) + 120u)));
        li(c, t9, ld32((reg(c, a0) + 56u)));
        li(c, t9, ld32((reg(c, t9) + 128u)));
        c.budget -= 9;
        c.r[t0].d[0] = 0ull + 0ull; VCALL(0x00283724u);
        c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 3;
        if (c.r[s2].d[0] == 0ull) {
            c.r[ra].d[0] = ld64((sp0 + 64u));
            c.budget -= 1;
            ld128((sp0 + 48u) & ~15u, c.r[s3]);
            ld128((sp0 + 32u) & ~15u, c.r[s2]);
            ld128((sp0 + 16u) & ~15u, c.r[s1]);
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 6;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
        }
        li(c, v0, ld32((reg(c, s3) + 4u)));
        li(c, a0, sp0 + 80u);
        c.r[v1].d[0] = ld16((reg(c, s3) + 16u));
        li(c, v0, ld32((reg(c, v0) + 316u)));
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, ld32((reg(c, v0))));
        c.budget -= 9;
        li(c, s1, reg(c, v0) + 288u); CALL(0x00322CE0u, 0x00283754u);
        ld128((reg(c, s1)) & ~15u, c.r[v0]);
        li(c, v1, sp0 + 80u);
        li(c, s0, sp0 + 128u);
        st128((reg(c, v1)) & ~15u, c.r[v0]);
        ld128((reg(c, s1) + 16u) & ~15u, c.r[v0]);
        st128((reg(c, v1) + 16u) & ~15u, c.r[v0]);
        ld128((reg(c, s1) + 32u) & ~15u, c.r[v0]);
        st128((reg(c, v1) + 32u) & ~15u, c.r[v0]);
        ld128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
        st128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
        ld128((reg(c, s3) + 96u) & ~15u, c.r[v0]);
        c.budget -= 13;
        st128((reg(c, s0)) & ~15u, c.r[v0]); CALL(0x001AF5B0u, 0x00283788u);
        c.budget -= 2;
        { const bool t = c.r[v0].sd[0] < 0;  if (t) { goto L_0028379C; } }
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        { const bool t = 0ull == 0ull; c.f[1] = fp::cvt_s_w(c.f[0]);  if (t) { goto L_002837B8; } }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
L_0028379C:;
    li(c, v1, reg(c, v0) >> 1);
    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
    c.f[0] = reg(c, v1);
    c.f[1] = fp::cvt_s_w(c.f[0]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
    c.budget -= 7;
L_002837B8:;
    c.r[v0].sd[0] = sx(0x4F800000u);
    c.r[v1].sd[0] = sx(0x42200000u);
    c.f[0] = reg(c, v0);
    c.f[3] = reg(c, v1);
    c.f[4] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.r[v0].sd[0] = sx(0xC1A00000u);
    c.f[0] = ld32((reg(c, s0)));
    c.f[2] = reg(c, v0);
    c.f[1] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[4]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 15;
    st32((reg(c, s0)), c.f[0]); CALL(0x001AF5B0u, 0x002837F4u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 1;
        c.budget -= 2;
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
    c.r[v1].sd[0] = sx(0x42200000u);
    c.f[1] = reg(c, v0);
    c.f[0] = ld32((sp0 + 136u));
    c.f[4] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    c.r[v0].sd[0] = sx(0xC1A00000u);
    c.f[2] = reg(c, v0);
    c.f[1] = 0u;
    c.f[3] = reg(c, v1);
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[4]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 15;
    st32((sp0 + 136u), c.f[0]); CALL(0x001AF5B0u, 0x00283860u);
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
    c.r[v1].sd[0] = sx(0x4F800000u);
    c.r[v0].sd[0] = sx(0xC0A00000u);
    c.f[1] = reg(c, v1);
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    c.f[0] = ld32((sp0 + 132u));
    c.f[3] = fp::ee::div(c.fcr31, c.f[3], c.f[1]);
    c.f[1] = 0u;
    c.f[2] = reg(c, v0);
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    st32((sp0 + 132u), c.f[0]);
    li(c, t9, ld32((reg(c, s2) + 144u)));
    li(c, t9, ld32((reg(c, t9) + 100u)));
    c.budget -= 16;
    li(c, a1, sp0 + 80u); VCALL(0x002838D0u);
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x002836F8u | kUnwind; return true; }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
}

// FUN_00283900: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137BF0, 137CA0, 137DB0, 19EE40, 21F580, 283680, 3189D0, 322740, 322CE0, 3239D0, 323B10; 9 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00283900(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 912u); sp0 = reg(c, sp);
    st64((sp0 + 112u), c.r[ra].d[0]);
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    li(c, v0, ld32((reg(c, a0) + 4u)));
    c.f[20] = c.f[12];
    c.r[v1].d[0] = ld16((reg(c, a0) + 16u));
    li(c, v0, ld32((reg(c, v0) + 316u)));
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, s3, ld32((reg(c, v0))));
    c.budget -= 19;
    li(c, a0, sp0 + 832u); CALL(0x00322CE0u, 0x0028394Cu);
    ld128((reg(c, s3) + 288u) & ~15u, c.r[a0]);
    li(c, a1, sp0 + 832u);
    li(c, v1, 0u + 4u);
    st128((reg(c, a1)) & ~15u, c.r[a0]);
    ld128((reg(c, s3) + 304u) & ~15u, c.r[a0]);
    st128((reg(c, a1) + 16u) & ~15u, c.r[a0]);
    ld128((reg(c, s3) + 320u) & ~15u, c.r[a0]);
    st128((reg(c, a1) + 32u) & ~15u, c.r[a0]);
    ld128((reg(c, s3) + 336u) & ~15u, c.r[a0]);
    st128((reg(c, a1) + 48u) & ~15u, c.r[a0]);
    c.r[a0].d[0] = ld16((reg(c, s4)));
    c.budget -= 13;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 0u + 3u);
        c.budget -= 3;
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            li(c, v1, 0u + 2u);
            c.budget -= 3;
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                li(c, v1, 0u + 1u);
                c.budget -= 3;
                if (c.r[a0].d[0] != c.r[v1].d[0]) {
                    c.budget -= 2;
                    c.r[ra].d[0] = ld64((sp0 + 112u));
                    c.f[20] = ld32((sp0));
                    ld128((sp0 + 96u) & ~15u, c.r[s5]);
                    ld128((sp0 + 80u) & ~15u, c.r[s4]);
                    ld128((sp0 + 64u) & ~15u, c.r[s3]);
                    ld128((sp0 + 48u) & ~15u, c.r[s2]);
                    ld128((sp0 + 32u) & ~15u, c.r[s1]);
                    ld128((sp0 + 16u) & ~15u, c.r[s0]);
                    c.budget -= 9;
                    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 912u);  c.pc = to; return true; }
                }
                li(c, t9, ld32((reg(c, s3) + 276u)));
                c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                li(c, t9, ld32((reg(c, t9) + 108u)));
                c.budget -= 5;
                c.r[a1].d[0] = 0ull + 0ull; VCALL(0x002839C0u);
                c.r[a0].d[0] = ld16((reg(c, s4) + 18u));
                c.r[v1].d[0] = 0ull | 65535ull;
                c.budget -= 4;
                if (c.r[a0].d[0] != c.r[v1].d[0]) {
                    li(c, v0, ld32((reg(c, s4) + 4u)));
                    li(c, v1, reg(c, a0) << 2);
                    li(c, v0, ld32((reg(c, v0) + 340u)));
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, a0, ld32((reg(c, v0))));
                    li(c, t9, ld32((reg(c, a0) + 144u)));
                    li(c, t9, ld32((reg(c, t9) + 76u)));
                    c.budget -= 9;
                    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x002839F4u);
                    c.budget -= 2;
                }
            } else {
                li(c, t9, ld32((reg(c, s3) + 276u)));
                c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                li(c, t9, ld32((reg(c, t9) + 108u)));
                c.budget -= 5;
                c.r[a1].d[0] = 0ull + 0ull; VCALL(0x00283A10u);
                c.r[v1].d[0] = ld16((reg(c, s4) + 18u));
                c.r[v0].d[0] = 0ull | 65535ull;
                c.budget -= 4;
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    li(c, v0, ld32((reg(c, s4) + 4u)));
                    li(c, v1, reg(c, v1) << 2);
                    li(c, v0, ld32((reg(c, v0) + 340u)));
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, a0, ld32((reg(c, v0))));
                    li(c, t9, ld32((reg(c, a0) + 144u)));
                    li(c, t9, ld32((reg(c, t9) + 76u)));
                    c.budget -= 9;
                    li(c, a1, 0u + 1u); VCALL(0x00283A44u);
                }
                c.f[1] = ld32((sp0 + 884u));
                c.r[v0].sd[0] = sx(0x3DCC0000u);
                c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;
                li(c, a0, reg(c, s3) + 288u);
                c.f[0] = 0u;
                ld128((sp0 + 832u) & ~15u, c.r[v0]);
                c.f[2] = reg(c, v1);
                c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[20]);
                st32((sp0 + 884u), c.f[0]);
                st128((reg(c, s3) + 288u) & ~15u, c.r[v0]);
                ld128((sp0 + 848u) & ~15u, c.r[v0]);
                st128((reg(c, s3) + 304u) & ~15u, c.r[v0]);
                ld128((sp0 + 864u) & ~15u, c.r[v0]);
                st128((reg(c, s3) + 320u) & ~15u, c.r[v0]);
                ld128((sp0 + 880u) & ~15u, c.r[v0]);
                c.budget -= 18;
                st128((reg(c, s3) + 336u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x00283A8Cu);
                c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                c.budget -= 3;
                c.f[12] = c.f[20]; CALL(0x00283680u, 0x00283A98u);
                c.f[1] = ld32((reg(c, s4) + 192u));
                c.f[0] = 0u;
                c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[20]);
                fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                c.budget -= 7;
                { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s4) + 192u), c.f[1]);
                    if (!t) {
                        li(c, v1, 0u + 3u);
                        c.budget -= 3;
                        st16((reg(c, s4)), static_cast<std::uint16_t>(reg(c, v1)));
                    }
                }
            }
        } else {
            li(c, t9, ld32((reg(c, s3) + 276u)));
            c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
            li(c, t9, ld32((reg(c, t9) + 108u)));
            c.budget -= 5;
            c.r[a1].d[0] = 0ull + 0ull; VCALL(0x00283AD4u);
            c.r[v1].d[0] = ld16((reg(c, s4) + 18u));
            c.r[v0].d[0] = 0ull | 65535ull;
            c.budget -= 4;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                li(c, v0, ld32((reg(c, s4) + 4u)));
                li(c, v1, reg(c, v1) << 2);
                li(c, v0, ld32((reg(c, v0) + 340u)));
                li(c, v0, reg(c, v0) + reg(c, v1));
                li(c, a0, ld32((reg(c, v0))));
                li(c, t9, ld32((reg(c, a0) + 144u)));
                li(c, t9, ld32((reg(c, t9) + 76u)));
                c.budget -= 9;
                li(c, a1, 0u + 1u); VCALL(0x00283B08u);
            }
            li(c, a0, sp0 + 784u);
            li(c, a1, reg(c, s4) + 128u);
            c.budget -= 4;
            c.f[12] = c.f[20]; CALL(0x00323B10u, 0x00283B18u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            li(c, s2, sp0 + 880u);
            st32((sp0 + 812u), reg(c, v0));
            c.f[5] = ld32((reg(c, s2)));
            ld128((sp0 + 784u) & ~15u, c.r[v0]);
            c.f[3] = ld32((reg(c, s2) + 4u));
            st32((sp0 + 800u), 0u);
            c.f[1] = ld32((reg(c, s2) + 8u));
            st32((sp0 + 804u), 0u);
            li(c, a0, sp0 + 752u);
            st32((sp0 + 808u), 0u);
            li(c, a1, reg(c, s4) + 144u);
            c.f[12] = c.f[20];
            st128((sp0 + 800u) & ~15u, c.r[v0]);
            c.f[4] = ld32((sp0 + 800u));
            c.f[2] = ld32((sp0 + 804u));
            c.f[0] = ld32((sp0 + 808u));
            c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
            c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            st32((reg(c, s2)), c.f[4]);
            st32((reg(c, s2) + 4u), c.f[2]);
            c.budget -= 24;
            st32((reg(c, s2) + 8u), c.f[0]); CALL(0x00323B10u, 0x00283B78u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 768u), 0u);
            st32((sp0 + 780u), reg(c, v0));
            c.f[4] = ld32((reg(c, s4) + 128u));
            c.r[v0].sd[0] = sx(0x3F660000u);
            st32((sp0 + 772u), 0u);
            c.r[v0].d[0] = c.r[v0].d[0] | 26214ull;
            st32((sp0 + 776u), 0u);
            c.f[1] = reg(c, v0);
            c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
            c.f[12] = c.f[20];
            ld128((sp0 + 752u) & ~15u, c.r[v0]);
            st128((sp0 + 768u) & ~15u, c.r[v0]);
            c.f[3] = ld32((sp0 + 768u));
            c.f[2] = ld32((sp0 + 772u));
            c.f[0] = ld32((sp0 + 776u));
            c.f[3] = fp::ee::add(c.fcr31, c.f[4], c.f[3]);
            st32((reg(c, s4) + 128u), c.f[3]);
            c.f[3] = ld32((reg(c, s4) + 132u));
            c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
            st32((reg(c, s4) + 132u), c.f[2]);
            c.f[2] = ld32((reg(c, s4) + 136u));
            c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
            st32((reg(c, s4) + 136u), c.f[0]);
            c.f[0] = ld32((reg(c, s4) + 144u));
            c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
            st32((reg(c, s4) + 144u), c.f[0]);
            c.f[0] = ld32((reg(c, s4) + 152u));
            c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 31;
            st32((reg(c, s4) + 152u), c.f[0]); CALL(0x00283680u, 0x00283BF4u);
            c.f[0] = ld32((reg(c, s4) + 160u));
            c.r[s1].d[0] = c.r[s2].d[0] + 0ull;
            ld128((reg(c, s1)) & ~15u, c.r[v0]);
            li(c, a0, sp0 + 192u);
            c.f[0] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            st128((sp0 + 816u) & ~15u, c.r[v0]);
            c.budget -= 8;
            st32((sp0 + 908u), c.f[0]); CALL(0x00137DB0u, 0x00283C14u);
            li(c, a0, sp0 + 192u);
            c.budget -= 3;
            li(c, a1, sp0 + 908u); CALL(0x0019EE40u, 0x00283C20u);
            c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a0, sp0 + 624u); CALL(0x00137CA0u, 0x00283C2Cu);
            li(c, a0, sp0 + 320u);
            li(c, a1, sp0 + 832u);
            c.budget -= 4;
            li(c, a2, sp0 + 624u); CALL(0x00322740u, 0x00283C3Cu);
            c.budget -= 2;
            li(c, a0, sp0 + 688u); CALL(0x00322CE0u, 0x00283C44u);
            li(c, v0, sp0 + 320u);
            li(c, a3, sp0 + 688u);
            ld128((reg(c, v0)) & ~15u, c.r[a2]);
            li(c, s0, sp0 + 848u);
            ld128((reg(c, v0) + 16u) & ~15u, c.r[a1]);
            li(c, s5, sp0 + 864u);
            ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
            li(c, a0, sp0 + 128u);
            st128((reg(c, a3)) & ~15u, c.r[a2]);
            st128((reg(c, a3) + 16u) & ~15u, c.r[a1]);
            ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
            st128((reg(c, a3) + 32u) & ~15u, c.r[v1]);
            ld128((sp0 + 688u) & ~15u, c.r[a2]);
            ld128((sp0 + 704u) & ~15u, c.r[a1]);
            ld128((sp0 + 720u) & ~15u, c.r[v1]);
            st128((reg(c, a3) + 48u) & ~15u, c.r[v0]);
            ld128((sp0 + 736u) & ~15u, c.r[v0]);
            st128((sp0 + 832u) & ~15u, c.r[a2]);
            st128((reg(c, s0)) & ~15u, c.r[a1]);
            st128((reg(c, s5)) & ~15u, c.r[v1]);
            st128((reg(c, s1)) & ~15u, c.r[v0]);
            c.f[0] = ld32((reg(c, s4) + 168u));
            c.f[0] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 25;
            st32((sp0 + 904u), c.f[0]); CALL(0x00137DB0u, 0x00283CA8u);
            li(c, a0, sp0 + 128u);
            c.budget -= 3;
            li(c, a1, sp0 + 904u); CALL(0x00137BF0u, 0x00283CB4u);
            c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a0, sp0 + 496u); CALL(0x00137CA0u, 0x00283CC0u);
            li(c, a0, sp0 + 256u);
            li(c, a1, sp0 + 832u);
            c.budget -= 4;
            li(c, a2, sp0 + 496u); CALL(0x00322740u, 0x00283CD0u);
            c.budget -= 2;
            li(c, a0, sp0 + 560u); CALL(0x00322CE0u, 0x00283CD8u);
            li(c, v0, sp0 + 256u);
            li(c, t0, sp0 + 560u);
            ld128((reg(c, v0)) & ~15u, c.r[a3]);
            li(c, a0, reg(c, s3) + 288u);
            ld128((reg(c, v0) + 16u) & ~15u, c.r[a2]);
            ld128((reg(c, v0) + 32u) & ~15u, c.r[a1]);
            ld128((reg(c, v0) + 48u) & ~15u, c.r[v1]);
            st128((reg(c, t0)) & ~15u, c.r[a3]);
            st128((reg(c, t0) + 16u) & ~15u, c.r[a2]);
            st128((reg(c, t0) + 32u) & ~15u, c.r[a1]);
            ld128((sp0 + 816u) & ~15u, c.r[v0]);
            ld128((sp0 + 560u) & ~15u, c.r[a3]);
            ld128((sp0 + 576u) & ~15u, c.r[a2]);
            ld128((sp0 + 592u) & ~15u, c.r[a1]);
            st128((reg(c, t0) + 48u) & ~15u, c.r[v1]);
            st128((reg(c, s2)) & ~15u, c.r[v0]);
            st128((sp0 + 832u) & ~15u, c.r[a3]);
            st128((reg(c, s0)) & ~15u, c.r[a2]);
            st128((reg(c, s5)) & ~15u, c.r[a1]);
            st128((reg(c, s3) + 288u) & ~15u, c.r[a3]);
            ld128((sp0 + 848u) & ~15u, c.r[v0]);
            st128((reg(c, s3) + 304u) & ~15u, c.r[v0]);
            ld128((sp0 + 864u) & ~15u, c.r[v0]);
            st128((reg(c, s3) + 320u) & ~15u, c.r[v0]);
            ld128((sp0 + 880u) & ~15u, c.r[v0]);
            c.budget -= 27;
            st128((reg(c, s3) + 336u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x00283D44u);
            c.f[1] = ld32((sp0 + 884u));
            c.r[v1].sd[0] = sx(0x41A00000u);
            c.f[0] = reg(c, v1);
            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
            c.budget -= 7;
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.r[v1].d[0] = ld16((reg(c, s4)));
                li(c, v0, 0u + 3u);
                c.budget -= 4;
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    li(c, v0, 0u + 2u);
                    c.budget -= 3;
                    if (c.r[v1].d[0] != c.r[v0].d[0]) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; li(c, a1, ld32((reg(c, gp) - 28968u)));  if (t) { goto L_00283DB4; } }
                    }
                }
                li(c, v0, 0u + 4u);
                st16((reg(c, s4)), static_cast<std::uint16_t>(reg(c, v0)));
                li(c, a0, ld32((reg(c, s4) + 112u)));
                c.budget -= 5;
                if (c.r[a0].d[0] != 0ull) {
                    li(c, t9, ld32((reg(c, a0) + 144u)));
                    li(c, a1, 0u + 1u);
                    li(c, t9, ld32((reg(c, t9) + 88u)));
                    c.budget -= 5;
                    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x00283DACu);
                    st32((reg(c, s4) + 112u), 0u);
                    c.budget -= 1;
                }
                li(c, a1, ld32((reg(c, gp) - 28968u)));
                c.budget -= 1;
L_00283DB4:;
                c.r[v1].sd[0] = sx(0x3F800000u);
                ld128((reg(c, s1)) & ~15u, c.r[v0]);
                li(c, s0, ld32((reg(c, a1) + 124u)));
                st32((sp0 + 492u), reg(c, v1));
                st32((sp0 + 480u), 0u);
                st32((sp0 + 484u), 0u);
                st32((sp0 + 488u), 0u);
                st128((sp0 + 480u) & ~15u, c.r[v0]);
                li(c, s1, ld32((reg(c, a1) + 136u)));
                c.budget -= 11;
                li(c, a0, sp0 + 384u); CALL(0x00322CE0u, 0x00283DE0u);
                ld128((reg(c, s0)) & ~15u, c.r[v0]);
                li(c, a2, sp0 + 384u);
                li(c, a0, sp0 + 448u);
                li(c, a1, sp0 + 480u);
                st128((reg(c, a2)) & ~15u, c.r[v0]);
                ld128((reg(c, s0) + 16u) & ~15u, c.r[v0]);
                st128((reg(c, a2) + 16u) & ~15u, c.r[v0]);
                ld128((reg(c, s0) + 32u) & ~15u, c.r[v0]);
                st128((reg(c, a2) + 32u) & ~15u, c.r[v0]);
                ld128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
                c.budget -= 12;
                st128((reg(c, a2) + 48u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x00283E10u);
                c.r[v0].sd[0] = sx(0x3F800000u);
                st32((sp0 + 464u), 0u);
                st32((sp0 + 476u), reg(c, v0));
                c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                ld128((sp0 + 448u) & ~15u, c.r[v0]);
                li(c, a1, 0u + 60u);
                st32((sp0 + 468u), 0u);
                li(c, a2, sp0 + 464u);
                st32((sp0 + 472u), 0u);
                c.budget -= 11;
                st128((sp0 + 464u) & ~15u, c.r[v0]); CALL(0x0021F580u, 0x00283E3Cu);
                c.budget -= 2;
            }
        }
    } else {
        li(c, t9, ld32((reg(c, s3) + 276u)));
        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
        li(c, t9, ld32((reg(c, t9) + 108u)));
        c.budget -= 5;
        li(c, a1, 0u + 1u); VCALL(0x00283E58u);
        c.r[a0].d[0] = ld16((reg(c, s4) + 18u));
        c.r[v1].d[0] = 0ull | 65535ull;
        c.budget -= 4;
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            li(c, v0, ld32((reg(c, s4) + 4u)));
            li(c, v1, reg(c, a0) << 2);
            li(c, v0, ld32((reg(c, v0) + 340u)));
            li(c, v0, reg(c, v0) + reg(c, v1));
            li(c, a0, ld32((reg(c, v0))));
            li(c, t9, ld32((reg(c, a0) + 144u)));
            li(c, t9, ld32((reg(c, t9) + 76u)));
            c.budget -= 9;
            li(c, a1, 0u + 1u); VCALL(0x00283E8Cu);
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 112u));
    c.budget -= 1;
    c.f[20] = ld32((sp0));
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 912u);  c.pc = to; return true; }
}

// FUN_00283F30: copia la Mat4 (+288 de la entrada indexada por el u16 +16 de a1 en la tabla *(*(a1 + 4) + 316)) a a0,
// despues de llamar a mat4_set_identity_00322CE0(a0). Confianza: baja.
bool mat4_copy_from_indexed_table(Cpu &c, std::uint32_t depth) {
    enter(c, 48, 32);
    li(c, v0, ld32(reg(c, a1) + 4u));
    save(c, s1, 16);
    save(c, s0, 0);
    c.r[v1].d[0] = ld16(reg(c, a1) + 16u);
    move(c, s0, a0);
    li(c, v0, ld32(reg(c, v0) + 316u));
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v0, ld32(reg(c, v0)));
    c.budget -= 13;
    li(c, s1, reg(c, v0) + 288u);
    CALL(0x00322CE0u, 0x00283F64u);
    for (unsigned i = 0; i < 4; ++i) {
        ld128((reg(c, s1) + 16u * i) & ~15u, c.r[v1]);
        st128((reg(c, s0) + 16u * i) & ~15u, c.r[v1]);
    }
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 13;
    return leave(c, 48);
}

// FUN_00283FA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CF48, 137BF0, 137CA0, 137DB0, 145610, 19EE40, 1AF5B0, 27B9C0, 283FA0, 2AEB50, 3189D0, 322740, 322CE0, 3239D0, 323B10, 323F00; 3 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00283FA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 1056u); sp0 = reg(c, sp);
    st64((sp0 + 128u), c.r[ra].d[0]);
    st128((sp0 + 112u) & ~15u, c.r[s7]);
    st128((sp0 + 96u) & ~15u, c.r[s6]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[v1].d[0] = ld16((reg(c, a0) + 2u));
    c.r[a0].d[0] = c.r[v1].d[0] & 6ull;
    c.r[v1].d[0] = c.r[v1].d[0] & 4ull;
    c.r[a0].d[0] = 0ull < c.r[a0].d[0] ? 1ull : 0ull;
    c.budget -= 18;
    { const bool t = c.r[a0].d[0] == 0ull; c.r[s1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;  if (t) { goto L_0028403C; } }
    c.r[v1].d[0] = ld16((reg(c, s4)));
    li(c, v0, 0u + 1u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00284058; } }
L_00283FF8:;
    li(c, a0, ld32((reg(c, s4) + 4u)));
    c.r[a1].d[0] = ld16((reg(c, s4) + 16u));
    c.budget -= 2;
    c.budget -= 2;
    li(c, a2, 0u + 1u); CALL(0x002AEB50u, 0x00284008u);
    c.r[a0].d[0] = ld16((reg(c, s4) + 18u));
    c.r[v1].d[0] = 0ull | 65535ull;
    c.budget -= 4;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v0, ld32((reg(c, s4) + 4u)));
        li(c, v1, reg(c, a0) << 2);
        li(c, v0, ld32((reg(c, v0) + 340u)));
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a0, ld32((reg(c, v0))));
        li(c, t9, ld32((reg(c, a0) + 144u)));
        li(c, t9, ld32((reg(c, t9) + 76u)));
        c.budget -= 9;
        li(c, a1, 0u + 1u); VCALL(0x0028403Cu);
    }
L_0028403C:;
    c.budget -= 2;
    if (c.r[s1].d[0] != 0ull) {
        li(c, v1, 0u + 4u);
        c.budget -= 3;
        st16((reg(c, s4)), static_cast<std::uint16_t>(reg(c, v1)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00284044u | kUnwind; return true; }
    }
    li(c, a0, ld32((reg(c, s4) + 12u)));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[a1].d[0] = c.r[s3].d[0] + 0ull; CALL(0x00283FA0u, 0x00284744u);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00284050u | kUnwind; return true; }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 128u));
    ld128((sp0 + 112u) & ~15u, c.r[s7]);
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 10;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1056u);  c.pc = to; return true; }
L_00284058:;
    li(c, v0, 0u + 2u);
    st32((sp0 + 432u), 0u);
    st16((reg(c, s4)), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 436u), 0u);
    st32((sp0 + 444u), reg(c, v0));
    st32((sp0 + 440u), 0u);
    ld128((sp0 + 432u) & ~15u, c.r[v0]);
    st128((reg(c, s4) + 128u) & ~15u, c.r[v0]);
    li(c, v0, ld32((reg(c, s4) + 4u)));
    c.r[v1].d[0] = ld16((reg(c, s4) + 16u));
    li(c, v0, ld32((reg(c, v0) + 316u)));
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, s2, ld32((reg(c, v0))));
    c.budget -= 17;
    li(c, a0, sp0 + 976u); CALL(0x00322CE0u, 0x0028409Cu);
    ld128((reg(c, s2) + 288u) & ~15u, c.r[v1]);
    li(c, a0, sp0 + 976u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 816u), 0u);
    st32((sp0 + 820u), 0u);
    st32((sp0 + 828u), reg(c, v0));
    st32((sp0 + 824u), 0u);
    ld128((sp0 + 816u) & ~15u, c.r[v0]);
    st128((reg(c, a0)) & ~15u, c.r[v1]);
    ld128((reg(c, s2) + 304u) & ~15u, c.r[v1]);
    st128((reg(c, a0) + 16u) & ~15u, c.r[v1]);
    ld128((reg(c, s2) + 320u) & ~15u, c.r[v1]);
    st128((reg(c, a0) + 32u) & ~15u, c.r[v1]);
    ld128((reg(c, s2) + 336u) & ~15u, c.r[v1]);
    st128((reg(c, a0) + 48u) & ~15u, c.r[v1]);
    c.budget -= 17;
    st128((reg(c, s4) + 144u) & ~15u, c.r[v0]); CALL(0x001AF5B0u, 0x002840E0u);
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
    c.r[v0].sd[0] = sx(0x3B440000u);
    c.f[0] = reg(c, v1);
    c.r[v0].d[0] = c.r[v0].d[0] | 39844ull;
    c.f[2] = reg(c, v0);
    li(c, a0, sp0 + 912u);
    c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.r[v0].sd[0] = sx(0x3BC40000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 39846ull;
    c.f[1] = reg(c, v0);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]);
    c.budget -= 16;
    st32((reg(c, s4) + 148u), c.f[0]); CALL(0x00322CE0u, 0x00284150u);
    c.r[v0].sd[0] = sx(0xBF800000u);
    li(c, s7, sp0 + 1024u);
    st32((sp0 + 788u), reg(c, v0));
    li(c, s0, sp0 + 960u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    ld128((reg(c, s3)) & ~15u, c.r[v1]);
    st32((sp0 + 796u), reg(c, v0));
    li(c, a0, sp0 + 912u);
    st32((sp0 + 812u), reg(c, v0));
    li(c, a1, sp0 + 416u);
    st32((sp0 + 428u), reg(c, v0));
    li(c, a2, sp0 + 800u);
    ld128((reg(c, s7)) & ~15u, c.r[v0]);
    li(c, a3, sp0 + 784u);
    st32((sp0 + 800u), 0u);
    st32((sp0 + 804u), 0u);
    st32((sp0 + 808u), 0u);
    st128((reg(c, s0)) & ~15u, c.r[v1]);
    st32((sp0 + 416u), 0u);
    st128((sp0 + 800u) & ~15u, c.r[v0]);
    ld128((sp0 + 960u) & ~15u, c.r[v0]);
    st32((sp0 + 420u), 0u);
    st32((sp0 + 424u), 0u);
    st32((sp0 + 784u), 0u);
    st32((sp0 + 792u), 0u);
    c.budget -= 27;
    st128((sp0 + 416u) & ~15u, c.r[v0]); CALL(0x00145610u, 0x002841BCu);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 400u), 0u);
    st32((sp0 + 404u), 0u);
    li(c, a0, sp0 + 768u);
    st32((sp0 + 408u), 0u);
    li(c, a1, sp0 + 752u);
    st32((sp0 + 412u), reg(c, v0));
    li(c, a2, sp0 + 912u);
    st32((sp0 + 760u), reg(c, v0));
    st32((sp0 + 764u), reg(c, v0));
    ld128((sp0 + 400u) & ~15u, c.r[v0]);
    st32((sp0 + 752u), 0u);
    st32((sp0 + 756u), 0u);
    c.budget -= 15;
    st128((reg(c, s0)) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x002841F8u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, s0, sp0 + 904u);
    st32((sp0 + 908u), reg(c, v0));
    c.f[0] = ld32((reg(c, gp) - 30772u));
    ld128((sp0 + 768u) & ~15u, c.r[v0]);
    li(c, v1, sp0 + 900u);
    st32((sp0 + 896u), 0u);
    li(c, a0, sp0 + 896u);
    st32((reg(c, s0)), 0u);
    st128((sp0 + 896u) & ~15u, c.r[v0]);
    c.budget -= 12;
    st32((reg(c, v1)), c.f[0]); CALL(0x00323F00u, 0x00284228u);
    c.r[v0].sd[0] = sx(0x3BC40000u);
    li(c, a0, sp0 + 720u);
    c.r[v0].d[0] = c.r[v0].d[0] | 39846ull;
    c.f[12] = reg(c, v0);
    c.budget -= 6;
    li(c, a1, sp0 + 896u); CALL(0x00323B10u, 0x00284240u);
    ld128((sp0 + 720u) & ~15u, c.r[v0]);
    c.budget -= 3;
    st128((sp0 + 896u) & ~15u, c.r[v0]); CALL(0x001AF5B0u, 0x0028424Cu);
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
    c.r[v0].sd[0] = sx(0x3B030000u);
    c.f[0] = reg(c, v1);
    c.r[v0].d[0] = c.r[v0].d[0] | 4719ull;
    c.f[3] = reg(c, v0);
    c.f[4] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.r[v0].sd[0] = sx(0xBA830000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4719ull;
    c.f[0] = ld32((sp0 + 896u));
    c.f[2] = reg(c, v0);
    c.f[1] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[4]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 17;
    st32((sp0 + 896u), c.f[0]); CALL(0x001AF5B0u, 0x002842C0u);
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
    c.r[v0].sd[0] = sx(0x3B030000u);
    c.f[0] = reg(c, v1);
    c.r[v0].d[0] = c.r[v0].d[0] | 4719ull;
    c.f[3] = reg(c, v0);
    li(c, a0, sp0 + 832u);
    c.f[4] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.r[v0].sd[0] = sx(0xBA830000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4719ull;
    c.f[0] = ld32((reg(c, s0)));
    c.f[2] = reg(c, v0);
    c.f[1] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[4]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 18;
    st32((reg(c, s0)), c.f[0]); CALL(0x00322CE0u, 0x00284338u);
    li(c, v0, sp0 + 976u);
    li(c, a2, sp0 + 832u);
    ld128((reg(c, v0)) & ~15u, c.r[a1]);
    ld128((reg(c, v0) + 16u) & ~15u, c.r[a0]);
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a2)) & ~15u, c.r[a1]);
    st128((reg(c, a2) + 16u) & ~15u, c.r[a0]);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, a2) + 32u) & ~15u, c.r[v1]);
    c.budget -= 11;
    st128((reg(c, a2) + 48u) & ~15u, c.r[v0]); CALL(0x001AF5B0u, 0x00284364u);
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
    c.r[v0].sd[0] = sx(0x3E4C0000u);
    c.f[0] = reg(c, v1);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    c.f[2] = reg(c, v0);
    li(c, a0, sp0 + 208u);
    c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.r[v0].sd[0] = sx(0xBDCC0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    c.f[1] = reg(c, v0);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]);
    c.budget -= 16;
    st32((sp0 + 1052u), c.f[0]); CALL(0x00137DB0u, 0x002843D4u);
    li(c, a0, sp0 + 208u);
    c.budget -= 3;
    li(c, a1, sp0 + 1052u); CALL(0x0019EE40u, 0x002843E0u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 592u); CALL(0x00137CA0u, 0x002843ECu);
    li(c, a0, sp0 + 336u);
    li(c, a1, sp0 + 832u);
    c.budget -= 4;
    li(c, a2, sp0 + 592u); CALL(0x00322740u, 0x002843FCu);
    c.budget -= 2;
    li(c, a0, sp0 + 656u); CALL(0x00322CE0u, 0x00284404u);
    li(c, v0, sp0 + 336u);
    li(c, a2, sp0 + 656u);
    ld128((reg(c, v0)) & ~15u, c.r[a1]);
    li(c, s0, sp0 + 848u);
    ld128((reg(c, v0) + 16u) & ~15u, c.r[a0]);
    li(c, s5, sp0 + 864u);
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
    c.budget -= 7;
    li(c, s6, sp0 + 880u);
    st128((reg(c, a2)) & ~15u, c.r[a1]);
    st128((reg(c, a2) + 16u) & ~15u, c.r[a0]);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, a2) + 32u) & ~15u, c.r[v1]);
    ld128((sp0 + 656u) & ~15u, c.r[a1]);
    ld128((sp0 + 672u) & ~15u, c.r[a0]);
    ld128((sp0 + 688u) & ~15u, c.r[v1]);
    st128((reg(c, a2) + 48u) & ~15u, c.r[v0]);
    ld128((sp0 + 704u) & ~15u, c.r[v0]);
    st128((sp0 + 832u) & ~15u, c.r[a1]);
    st128((reg(c, s0)) & ~15u, c.r[a0]);
    st128((reg(c, s5)) & ~15u, c.r[v1]);
    c.budget -= 15;
    st128((reg(c, s6)) & ~15u, c.r[v0]); CALL(0x001AF5B0u, 0x0028445Cu);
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
    c.r[v0].sd[0] = sx(0x3E4C0000u);
    c.f[0] = reg(c, v1);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    c.f[2] = reg(c, v0);
    li(c, a0, sp0 + 144u);
    c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.r[v0].sd[0] = sx(0xBDCC0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    c.f[1] = reg(c, v0);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]);
    c.budget -= 16;
    st32((sp0 + 1048u), c.f[0]); CALL(0x00137DB0u, 0x002844CCu);
    li(c, a0, sp0 + 144u);
    c.budget -= 3;
    li(c, a1, sp0 + 1048u); CALL(0x00137BF0u, 0x002844D8u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 464u); CALL(0x00137CA0u, 0x002844E4u);
    li(c, a0, sp0 + 272u);
    li(c, a1, sp0 + 832u);
    c.budget -= 4;
    li(c, a2, sp0 + 464u); CALL(0x00322740u, 0x002844F4u);
    c.budget -= 2;
    li(c, a0, sp0 + 528u); CALL(0x00322CE0u, 0x002844FCu);
    li(c, v1, sp0 + 272u);
    li(c, t0, sp0 + 528u);
    ld128((reg(c, v1)) & ~15u, c.r[a3]);
    li(c, a0, reg(c, s2) + 288u);
    ld128((reg(c, v1) + 16u) & ~15u, c.r[a2]);
    ld128((reg(c, v1) + 32u) & ~15u, c.r[a1]);
    ld128((reg(c, s7)) & ~15u, c.r[v0]);
    st128((reg(c, t0)) & ~15u, c.r[a3]);
    st128((reg(c, t0) + 16u) & ~15u, c.r[a2]);
    ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
    st128((reg(c, t0) + 32u) & ~15u, c.r[a1]);
    ld128((sp0 + 528u) & ~15u, c.r[a3]);
    ld128((sp0 + 544u) & ~15u, c.r[a2]);
    ld128((sp0 + 560u) & ~15u, c.r[a1]);
    st128((reg(c, t0) + 48u) & ~15u, c.r[v1]);
    ld128((sp0 + 576u) & ~15u, c.r[v1]);
    st128((sp0 + 832u) & ~15u, c.r[a3]);
    st128((reg(c, s0)) & ~15u, c.r[a2]);
    st128((reg(c, s5)) & ~15u, c.r[a1]);
    st128((reg(c, s6)) & ~15u, c.r[v1]);
    st128((sp0 + 880u) & ~15u, c.r[v0]);
    st128((reg(c, s2) + 288u) & ~15u, c.r[a3]);
    ld128((sp0 + 848u) & ~15u, c.r[v0]);
    st128((reg(c, s2) + 304u) & ~15u, c.r[v0]);
    ld128((sp0 + 864u) & ~15u, c.r[v0]);
    st128((reg(c, s2) + 320u) & ~15u, c.r[v0]);
    ld128((sp0 + 880u) & ~15u, c.r[v0]);
    c.budget -= 29;
    st128((reg(c, s2) + 336u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x00284570u);
    c.budget -= 2;
    CALL(0x001AF5B0u, 0x00284578u);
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
    c.r[v0].sd[0] = sx(0x3CA30000u);
    c.f[0] = reg(c, v1);
    c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
    c.f[2] = reg(c, v0);
    c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.r[v0].sd[0] = sx(0xBC230000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
    c.f[1] = reg(c, v0);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]);
    st32((reg(c, s4) + 160u), c.f[0]);
    c.f[0] = ld32((reg(c, gp) - 30768u));
    c.budget -= 17;
    st32((reg(c, s4) + 164u), c.f[0]); CALL(0x001AF5B0u, 0x002845ECu);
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
    c.r[v0].sd[0] = sx(0x3CA30000u);
    c.f[0] = reg(c, v1);
    c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
    c.f[2] = reg(c, v0);
    c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.r[v0].sd[0] = sx(0xBC230000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 55050ull;
    c.r[v0].sd[0] = sx(0x3D230000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
    c.f[1] = reg(c, v1);
    c.f[0] = 0u;
    c.f[12] = reg(c, v0);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]);
    st32((reg(c, s4) + 168u), c.f[0]);
    c.f[0] = ld32((reg(c, gp) - 30764u));
    st32((reg(c, s4) + 172u), c.f[0]);
    c.budget -= 20;
    li(c, a0, ld32((reg(c, gp) - 28968u))); CALL(0x0027B9C0u, 0x0028466Cu);
    c.f[2] = ld32((reg(c, s4) + 144u));
    ld128((reg(c, s3)) & ~15u, c.r[v0]);
    c.f[0] = ld32((sp0 + 896u));
    c.f[1] = ld32((reg(c, s3) + 4u));
    c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
    st32((reg(c, s4) + 144u), c.f[0]);
    c.f[2] = ld32((reg(c, s4) + 148u));
    c.f[0] = ld32((sp0 + 900u));
    c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
    st32((reg(c, s4) + 148u), c.f[0]);
    c.f[2] = ld32((reg(c, s4) + 152u));
    c.f[0] = ld32((sp0 + 904u));
    c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
    st32((reg(c, s4) + 152u), c.f[0]);
    st128((reg(c, s4) + 176u) & ~15u, c.r[v0]);
    c.f[0] = ld32((sp0 + 1028u));
    c.budget -= 18;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]); CALL(0x0011CF48u, 0x002846B4u);
    c.r[v0].sd[0] = sx(0x42C80000u);
    c.f[1] = reg(c, v0);
    c.budget -= 4;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]); CALL(0x0011CF48u, 0x002846C4u);
    c.r[v0].sd[0] = sx(0x3F660000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 26214ull;
    c.f[1] = reg(c, v0);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    st32((reg(c, s4) + 192u), c.f[0]);
    li(c, a0, ld32((reg(c, s4) + 112u)));
    c.budget -= 9;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, a0) + 144u)));
        li(c, a1, 0u + 1u);
        li(c, t9, ld32((reg(c, t9) + 88u)));
        c.budget -= 5;
        c.r[a2].d[0] = 0ull + 0ull; VCALL(0x002846FCu);
    }
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    c.budget -= 3;
    { const bool t = c.r[s2].d[0] == 0ull; li(c, a3, ld32((reg(c, v0) + 120u)));
        if (!t) {
            li(c, s2, reg(c, s2) + 288u);
            c.budget -= 1;
        }
    }
    li(c, a0, ld32((reg(c, v0) + 1976u)));
    c.r[a2].d[0] = c.r[s2].d[0] + 0ull;
    li(c, a1, 0u + 25u);
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 128u)));
    c.budget -= 7;
    c.r[t0].d[0] = 0ull + 0ull; VCALL(0x00284728u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s4) + 112u), reg(c, v0));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00283FF8u | kUnwind; return true; } goto L_00283FF8; } }
}

// FUN_00284780: copia cuatro Vec4 (+32..+80 de a0) a +288.. de la entrada indexada (u16 +16) de la tabla *(*(a0 + 4) + 316),
// llama a FUN_003189D0(entrada + 288); pone el u16 +0 de a0 en 1 y, si el u16 +18 es distinto de 0xFFFF, llama antes a un
// metodo virtual de la entrada +340 indexada por ese valor. Evidencia: traduccion. Confianza: baja.
bool object_store_vec4_table_entry_and_set_flag(Cpu &c, std::uint32_t depth) {
    enter(c, 32, 16);
    save(c, s0, 0);
    li(c, v1, ld32(reg(c, a0) + 4u));
    move(c, s0, a0);
    ld128((reg(c, s0) + 32u) & ~15u, c.r[v0]);
    c.r[a0].d[0] = ld16(reg(c, a0) + 16u);
    li(c, v1, ld32(reg(c, v1) + 316u));
    li(c, a0, reg(c, a0) << 2);
    li(c, v1, reg(c, v1) + reg(c, a0));
    li(c, v1, ld32(reg(c, v1)));
    st128((reg(c, v1) + 288u) & ~15u, c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    ld128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 304u) & ~15u, c.r[v0]);
    ld128((reg(c, s0) + 64u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 320u) & ~15u, c.r[v0]);
    ld128((reg(c, s0) + 80u) & ~15u, c.r[v0]);
    c.budget -= 20;
    st128((reg(c, v1) + 336u) & ~15u, c.r[v0]);
    CALL(0x003189D0u, 0x002847D0u);
    c.r[a0].d[0] = ld16(reg(c, s0) + 18u);
    c.r[v1].d[0] = 0ull | 65535ull;
    c.budget -= 4;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v0, ld32(reg(c, s0) + 4u));
        li(c, v1, reg(c, a0) << 2);
        li(c, v0, ld32(reg(c, v0) + 340u));
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a0, ld32(reg(c, v0)));
        li(c, t9, ld32(reg(c, a0) + 144u));
        li(c, t9, ld32(reg(c, t9) + 76u));
        c.budget -= 9;
        li(c, a1, 0u);
        if (!jalv(c, 0x00284810u, depth)) return true;
        c.budget -= 2;
        li(c, v1, 1u);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x002847E4u | kUnwind;
            return true;
        }
    } else {
        li(c, v1, 1u);
        c.budget -= 1;
    }
    c.budget -= 2;
    st16(reg(c, s0), static_cast<std::uint16_t>(reg(c, v1)));
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 4;
    return leave(c, 32);
}

// FUN_00284940: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 2ADAA0, 322CE0; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00284940(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    c.r[v0].d[0] = c.r[a2].d[0] & 65535ull;
    st64((sp0 + 48u), c.r[ra].d[0]);
    li(c, v1, reg(c, v0) << 2);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    st32((reg(c, a0) + 4u), reg(c, a1));
    st16((reg(c, a0) + 16u), static_cast<std::uint16_t>(reg(c, a2)));
    li(c, v0, ld32((reg(c, a1) + 316u)));
    li(c, a0, sp0 + 96u);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v0, ld32((reg(c, v0))));
    c.budget -= 16;
    li(c, s1, reg(c, v0) + 288u); CALL(0x00322CE0u, 0x00284980u);
    ld128((reg(c, s1)) & ~15u, c.r[a0]);
    li(c, t0, sp0 + 96u);
    c.r[v1].d[0] = 0ull | 65535ull;
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a1, sp0 + 80u);
    li(c, a2, reg(c, s2) + 96u);
    st128((reg(c, t0)) & ~15u, c.r[a0]);
    ld128((reg(c, s1) + 16u) & ~15u, c.r[a3]);
    ld128((sp0 + 96u) & ~15u, c.r[a0]);
    st128((reg(c, t0) + 16u) & ~15u, c.r[a3]);
    ld128((reg(c, s1) + 32u) & ~15u, c.r[a3]);
    st128((reg(c, t0) + 32u) & ~15u, c.r[a3]);
    ld128((reg(c, s1) + 48u) & ~15u, c.r[a3]);
    st128((reg(c, t0) + 48u) & ~15u, c.r[a3]);
    st128((reg(c, s2) + 32u) & ~15u, c.r[a0]);
    ld128((sp0 + 112u) & ~15u, c.r[a0]);
    st128((reg(c, s2) + 48u) & ~15u, c.r[a0]);
    ld128((sp0 + 128u) & ~15u, c.r[a0]);
    st128((reg(c, s2) + 64u) & ~15u, c.r[a0]);
    ld128((sp0 + 144u) & ~15u, c.r[a0]);
    st128((reg(c, s2) + 80u) & ~15u, c.r[a0]);
    st32((reg(c, s2) + 112u), 0u);
    st16((reg(c, s2) + 18u), static_cast<std::uint16_t>(reg(c, v1)));
    st32((sp0 + 92u), reg(c, v0));
    st32((sp0 + 80u), 0u);
    st32((sp0 + 84u), 0u);
    st32((sp0 + 88u), 0u);
    ld128((reg(c, s2) + 80u) & ~15u, c.r[v0]);
    st128((sp0 + 80u) & ~15u, c.r[v0]);
    li(c, a0, ld32((reg(c, s2) + 4u)));
    c.budget -= 32;
    li(c, s0, reg(c, s2) + 80u); CALL(0x002ADAA0u, 0x00284A00u);
    c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        ld128((reg(c, s0)) & ~15u, c.r[v1]);
        c.budget -= 3;
        st128((reg(c, s2) + 96u) & ~15u, c.r[v1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00284A0Cu | kUnwind; return true; }
    }
    st32((reg(c, s2) + 116u), 0u);
    li(c, v1, ld32((reg(c, s2) + 4u)));
    c.r[a1].d[0] = ld16((reg(c, s2) + 16u));
    li(c, v1, ld32((reg(c, v1) + 312u)));
    li(c, a0, reg(c, a1) << 3);
    li(c, a0, reg(c, a0) - reg(c, a1));
    li(c, a0, reg(c, a0) << 4);
    li(c, v1, reg(c, v1) + reg(c, a0));
    c.r[v1].d[0] = ld16((reg(c, v1) + 98u));
    st16((reg(c, s2) + 2u), static_cast<std::uint16_t>(reg(c, v1)));
    c.r[v1].d[0] = ld16((reg(c, s2) + 2u));
    c.r[v1].d[0] = c.r[v1].d[0] & 4ull;
    c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
    c.budget -= 15;
    if (c.r[v1].d[0] != 0ull) {
        li(c, v0, ld32((reg(c, s2) + 4u)));
        c.r[v1].d[0] = ld16((reg(c, s2) + 16u));
        li(c, v0, ld32((reg(c, v0) + 316u)));
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a0, ld32((reg(c, v0))));
        li(c, t9, ld32((reg(c, a0) + 276u)));
        li(c, t9, ld32((reg(c, t9) + 52u)));
        c.budget -= 10;
        c.r[a1].d[0] = 0ull | 32770ull; VCALL(0x00284A84u);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00284A48u | kUnwind; return true; }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 160u);  c.pc = to; return true; }
}

// FUN_0028A210: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_0028A210(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 32u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 12u), reg(c, v1));
    c.f[5] = ld32((reg(c, a0) + 120u));
    st32((sp0 + 28u), reg(c, v1));
    c.f[3] = ld32((reg(c, a0) + 116u));
    li(c, v1, ld32((reg(c, a0) + 80u)));
    c.f[1] = ld32((reg(c, a0) + 112u));
    st32((sp0), 0u);
    st32((sp0 + 4u), 0u);
    st32((sp0 + 8u), 0u);
    ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
    st128((sp0) & ~15u, c.r[v1]);
    c.f[4] = ld32((sp0 + 8u));
    c.f[2] = ld32((sp0 + 4u));
    c.f[0] = ld32((sp0));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[4], c.f[5]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
    st32((sp0 + 24u), c.f[4]);
    st32((sp0 + 20u), c.f[2]);
    st32((sp0 + 16u), c.f[0]);
    ld128((sp0 + 16u) & ~15u, c.r[v1]);
    st128((reg(c, a0) + 128u) & ~15u, c.r[v1]);
    c.budget -= 26;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 32u);  c.pc = to; return true; }
}

// FUN_0028A2F0: *(a0 + 112) = Vec4 en +48 del objeto al que apunta *(a0 + 80). Confianza: baja.
bool object_copy_vec4_from_80_48_to_112(Cpu &c, std::uint32_t) {
    li(c, v1, ld32(reg(c, a0) + 80u));
    ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
    c.budget -= 4;
    const std::uint32_t back = reg(c, ra);
    st128((reg(c, a0) + 112u) & ~15u, c.r[v1]);
    c.pc = back;
    return true;
}

// FUN_002AFA30: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137D00, 137DB0, 3239D0. Evidencia: traduccion. Confianza: baja.
bool vec_func_002AFA30(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 320u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st64((sp0 + 64u), c.r[ra].d[0]);
    c.f[3] = reg(c, v1);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[s3].d[0] = c.r[a0].d[0] + 0ull;
    c.r[v1].sd[0] = sx(0x00490000u);
    c.r[a0].d[0] = c.r[a1].d[0] & 65535ull;
    li(c, v1, reg(c, v1) - 23872u);
    li(c, v1, reg(c, v1) + reg(c, a0));
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[v1].d[0] = ld8((reg(c, v1)));
    li(c, s2, sp0 + 308u);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
    c.budget -= 18;
    { const bool t = c.r[v1].d[0] != 0ull; li(c, s1, sp0 + 312u);
        if (!t) {
            c.r[v1].d[0] = c.r[a2].d[0] & 65535ull;
            c.budget -= 3;
            if (c.r[v1].d[0] == 0ull) {
                li(c, v1, reg(c, a0) << 3);
                li(c, v1, reg(c, v1) - reg(c, a0));
                c.r[a0].sd[0] = sx(0x00490000u);
                li(c, a2, reg(c, v1) << 2);
                li(c, a0, reg(c, a0) - 19616u);
                c.r[v1].sd[0] = sx(0x00490000u);
                li(c, a1, reg(c, a0) + reg(c, a2));
                li(c, v1, reg(c, v1) - 19614u);
                li(c, a0, reg(c, v1) + reg(c, a2));
                c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a1))));
                c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a0))));
                c.r[v1].sd[0] = sx(0x00490000u);
                li(c, v1, reg(c, v1) - 19612u);
                li(c, v1, reg(c, v1) + reg(c, a2));
                c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v1))));
                st32((sp0 + 284u), c.f[3]);
                c.f[1] = reg(c, a1);
                c.f[0] = reg(c, a0);
                c.f[1] = fp::cvt_s_w(c.f[1]);
                c.f[0] = fp::cvt_s_w(c.f[0]);
                st32((sp0 + 276u), c.f[0]);
                c.f[0] = reg(c, v1);
                st32((sp0 + 272u), c.f[1]);
                c.f[0] = fp::cvt_s_w(c.f[0]);
                st32((sp0 + 280u), c.f[0]);
                ld128((sp0 + 272u) & ~15u, c.r[v1]);
                c.budget -= 30;
                st128((sp0 + 304u) & ~15u, c.r[v1]);
            } else {
                li(c, v1, reg(c, a0) << 3);
                li(c, v1, reg(c, v1) - reg(c, a0));
                c.r[a0].sd[0] = sx(0x00490000u);
                li(c, a2, reg(c, v1) << 2);
                li(c, a0, reg(c, a0) - 19610u);
                c.r[v1].sd[0] = sx(0x00490000u);
                li(c, a1, reg(c, a0) + reg(c, a2));
                li(c, v1, reg(c, v1) - 19608u);
                li(c, a0, reg(c, v1) + reg(c, a2));
                c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a1))));
                c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a0))));
                c.r[v1].sd[0] = sx(0x00490000u);
                li(c, v1, reg(c, v1) - 19606u);
                li(c, v1, reg(c, v1) + reg(c, a2));
                c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v1))));
                st32((sp0 + 268u), c.f[3]);
                c.f[1] = reg(c, a1);
                c.f[0] = reg(c, a0);
                c.f[1] = fp::cvt_s_w(c.f[1]);
                c.f[0] = fp::cvt_s_w(c.f[0]);
                st32((sp0 + 260u), c.f[0]);
                c.f[0] = reg(c, v1);
                st32((sp0 + 256u), c.f[1]);
                c.f[0] = fp::cvt_s_w(c.f[0]);
                st32((sp0 + 264u), c.f[0]);
                ld128((sp0 + 256u) & ~15u, c.r[v1]);
                st128((sp0 + 304u) & ~15u, c.r[v1]);
                c.budget -= 29;
            }
            st32((reg(c, s3)), 0u);
            c.r[v1].sd[0] = sx(0x3F800000u);
            st32((reg(c, s3) + 4u), 0u);
            st32((reg(c, s3) + 8u), 0u);
            st32((reg(c, s3) + 12u), reg(c, v1));
            ld128((sp0 + 304u) & ~15u, c.r[v1]);
            c.budget -= 8;
            st128((reg(c, s3)) & ~15u, c.r[v1]);
            c.r[ra].d[0] = ld64((sp0 + 64u));
            ld128((sp0 + 48u) & ~15u, c.r[s3]);
            ld128((sp0 + 32u) & ~15u, c.r[s2]);
            ld128((sp0 + 16u) & ~15u, c.r[s1]);
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 7;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 320u);  c.pc = to; return true; }
        }
    }
    li(c, v1, reg(c, a0) << 3);
    c.r[a1].sd[0] = sx(0x00490000u);
    li(c, v1, reg(c, v1) - reg(c, a0));
    c.r[v0].d[0] = c.r[a2].d[0] & 65535ull;
    c.r[a0].sd[0] = sx(0x00490000u);
    li(c, a2, reg(c, v1) << 2);
    li(c, a0, reg(c, a0) - 19614u);
    c.r[v1].sd[0] = sx(0x00490000u);
    li(c, a0, reg(c, a0) + reg(c, a2));
    li(c, a1, reg(c, a1) - 19616u);
    c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a0))));
    li(c, v1, reg(c, v1) - 19612u);
    li(c, s0, reg(c, a1) + reg(c, a2));
    li(c, v1, reg(c, v1) + reg(c, a2));
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v1))));
    st32((sp0 + 252u), c.f[3]);
    c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s0))));
    c.f[1] = reg(c, a0);
    c.f[1] = fp::cvt_s_w(c.f[1]);
    c.f[0] = reg(c, v1);
    c.f[2] = reg(c, a1);
    st32((sp0 + 244u), c.f[1]);
    c.f[1] = fp::cvt_s_w(c.f[2]);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    st32((sp0 + 240u), c.f[1]);
    st32((sp0 + 248u), c.f[0]);
    ld128((sp0 + 240u) & ~15u, c.r[v1]);
    c.budget -= 30;
    { const bool t = c.r[v0].d[0] != 0ull; st128((sp0 + 304u) & ~15u, c.r[v1]);
        if (!t) {
            c.r[v0].sd[0] = sx(0xBF800000u);
            c.f[3] = reg(c, v0);
            c.budget -= 2;
        }
    }
    c.r[v0].sd[0] = sx(0x3F000000u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[1] = reg(c, v0);
    st32((sp0 + 300u), reg(c, v1));
    li(c, a0, sp0 + 80u);
    st32((sp0 + 288u), 0u);
    c.r[v0].sd[0] = sx(0x00470000u);
    st32((sp0 + 292u), 0u);
    c.f[0] = ld32((reg(c, v0) - 8u));
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[3]);
    c.budget -= 13;
    st32((sp0 + 296u), c.f[0]); CALL(0x00137DB0u, 0x002AFC44u);
    li(c, a1, reg(c, s0) + 24u);
    c.budget -= 3;
    li(c, a0, sp0 + 80u); CALL(0x00137D00u, 0x002AFC50u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 144u); CALL(0x00137CA0u, 0x002AFC5Cu);
    li(c, a0, sp0 + 208u);
    li(c, a1, sp0 + 288u);
    c.budget -= 4;
    li(c, a2, sp0 + 144u); CALL(0x003239D0u, 0x002AFC6Cu);
    ld128((sp0 + 208u) & ~15u, c.r[v1]);
    c.f[3] = ld32((reg(c, s2)));
    c.f[5] = ld32((sp0 + 304u));
    c.f[1] = ld32((reg(c, s1)));
    st128((sp0 + 288u) & ~15u, c.r[v1]);
    c.f[4] = ld32((sp0 + 288u));
    c.f[2] = ld32((sp0 + 292u));
    c.f[0] = ld32((sp0 + 296u));
    c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 304u), c.f[4]);
    st32((reg(c, s2)), c.f[2]);
    c.budget -= 15;
    st32((reg(c, s1)), c.f[0]);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x002AFB70u | kUnwind; return true; }
    st32((reg(c, s3)), 0u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((reg(c, s3) + 4u), 0u);
    st32((reg(c, s3) + 8u), 0u);
    st32((reg(c, s3) + 12u), reg(c, v1));
    ld128((sp0 + 304u) & ~15u, c.r[v1]);
    c.budget -= 8;
    st128((reg(c, s3)) & ~15u, c.r[v1]);
    c.r[ra].d[0] = ld64((sp0 + 64u));
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 320u);  c.pc = to; return true; }
}

// FUN_00330FB0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_00330FB0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    li(c, v1, ld32((reg(c, a1))));
    ld128((reg(c, v1) + 192u) & ~15u, c.r[v1]);
    c.r[a1].sd[0] = sx(0x3F800000u);
    st32((reg(c, a0)), 0u);
    st32((reg(c, a0) + 4u), 0u);
    st32((reg(c, a0) + 8u), 0u);
    st32((reg(c, a0) + 12u), reg(c, a1));
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); st128((reg(c, a0)) & ~15u, c.r[v1]);  c.pc = to; return true; }
}

// FUN_00330FE0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14BBD0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00330FE0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 32u); sp0 = reg(c, sp);
    ld128((reg(c, a1)) & ~15u, c.r[v1]);
    st64((sp0), c.r[ra].d[0]);
    li(c, v0, ld32((reg(c, a0))));
    st128((reg(c, v0) + 192u) & ~15u, c.r[v1]);
    c.budget -= 7;
    li(c, a0, ld32((reg(c, a0)))); CALL(0x0014BBD0u, 0x00330FFCu);
    c.r[ra].d[0] = ld64((sp0));
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 32u);  c.pc = to; return true; }
}

// FUN_00332530: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 287CF0, 289D00, 28A510, 2931D0, 293830, 293980, 293A10, 2A6AA0, 2B4320, 2B4330, 333520, 388BF0, 388C20, 389760; 14 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool event_script_run_00332530(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
L_00332530:;
    for (;;) {
        li(c, sp, reg(c, sp) - 288u); sp0 = reg(c, sp);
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
        c.r[v1].d[0] = ld8((reg(c, a0) + 12u));
        c.budget -= 16;
        { const bool t = c.r[v1].d[0] != 0ull; c.f[20] = c.f[12];
            if (t) {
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
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 288u);  c.pc = to; return true; }
            }
        }
        li(c, s6, sp0 + 244u);
        li(c, s7, sp0 + 248u);
        li(c, s8, sp0 + 228u);
        c.budget -= 3;
L_0033257C:;
        for (;;) {
            li(c, s1, ld32((reg(c, s4) + 4u)));
            c.budget -= 3;
            { const bool t = c.r[s1].d[0] == 0ull; c.r[s0].d[0] = 0ull + 0ull;
                if (!t) {
                    c.r[a1].d[0] = ld16((reg(c, s1)));
                    c.r[at].d[0] = c.r[a1].d[0] < static_cast<std::uint64_t>(15ll) ? 1ull : 0ull;
                    c.budget -= 4;
                    if (c.r[at].d[0] != 0ull) {
                        c.r[a0].sd[0] = sx(0x00480000u);
                        li(c, v1, reg(c, a1) << 2);
                        li(c, a0, reg(c, a0) - 28304u);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, v1, ld32((reg(c, v1))));
                        c.budget -= 7;
                        { const std::uint32_t tt = reg(c, v1); c.pc = tt; switch (tt) { case 0x00332530u: goto L_00332530; case 0x0033257Cu: goto L_0033257C; case 0x003325B8u: goto L_003325B8; case 0x00332608u: goto L_00332608; case 0x00332618u: goto L_00332618; case 0x00332638u: goto L_00332638; case 0x0033265Cu: goto L_0033265C; case 0x00332678u: goto L_00332678; case 0x00332688u: goto L_00332688; case 0x00332734u: goto L_00332734; case 0x00332744u: goto L_00332744; case 0x00332750u: goto L_00332750; case 0x00332794u: goto L_00332794; case 0x003327A0u: goto L_003327A0; case 0x003327ACu: goto L_003327AC; case 0x003327E0u: goto L_003327E0; case 0x003327F0u: goto L_003327F0; case 0x00332848u: goto L_00332848; case 0x00332854u: goto L_00332854; case 0x0033287Cu: goto L_0033287C; case 0x00332890u: goto L_00332890; case 0x003328B4u: goto L_003328B4; case 0x003328BCu: goto L_003328BC; case 0x003328E4u: goto L_003328E4; case 0x003328ECu: goto L_003328EC; case 0x00332948u: goto L_00332948; case 0x00332960u: goto L_00332960; case 0x00332984u: goto L_00332984; case 0x003329A0u: goto L_003329A0; case 0x003329B0u: goto L_003329B0; case 0x003329D0u: goto L_003329D0; case 0x00332A38u: goto L_00332A38; case 0x00332A48u: goto L_00332A48; case 0x00332A68u: goto L_00332A68; case 0x00332ACCu: goto L_00332ACC; case 0x00332AE0u: goto L_00332AE0; case 0x00332B44u: goto L_00332B44; case 0x00332B58u: goto L_00332B58; case 0x00332B7Cu: goto L_00332B7C; case 0x00332B98u: goto L_00332B98; case 0x00332BB8u: goto L_00332BB8; case 0x00332C10u: goto L_00332C10; case 0x00332C28u: goto L_00332C28; case 0x00332C4Cu: goto L_00332C4C; case 0x00332C68u: goto L_00332C68; case 0x00332CE0u: goto L_00332CE0; case 0x00332CF8u: goto L_00332CF8; case 0x00332D1Cu: goto L_00332D1C; case 0x00332D38u: goto L_00332D38; case 0x00332D60u: goto L_00332D60; case 0x00332DB8u: goto L_00332DB8; case 0x00332DD0u: goto L_00332DD0; case 0x00332E20u: goto L_00332E20; case 0x00332E38u: goto L_00332E38; case 0x00332E48u: goto L_00332E48; case 0x00332EA0u: goto L_00332EA0; case 0x00332EB8u: goto L_00332EB8; case 0x00332F00u: goto L_00332F00; case 0x00332F58u: goto L_00332F58; case 0x00332F78u: goto L_00332F78; case 0x00332FD0u: goto L_00332FD0; case 0x0033300Cu: goto L_0033300C; case 0x00333064u: goto L_00333064; case 0x003330BCu: goto L_003330BC; case 0x00333140u: goto L_00333140; case 0x00333174u: goto L_00333174; case 0x0033327Cu: goto L_0033327C; case 0x00333280u: goto L_00333280; case 0x003332A0u: goto L_003332A0; case 0x003332BCu: goto L_003332BC; default: break; } return tail(c, tt, depth); }
L_003325B8:;
                        c.budget -= 2;
                        { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_00333280; } }
                        li(c, v1, 0u + 11u);
                        c.budget -= 3;
                        { const bool t = c.r[a1].d[0] == c.r[v1].d[0];  if (t) { goto L_00332610; } }
                        c.r[v1].d[0] = ld16((reg(c, s4) + 18u));
                        li(c, v1, reg(c, v1) + 1u);
                        st16((reg(c, s4) + 18u), static_cast<std::uint16_t>(reg(c, v1)));
                        c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, v1, ld32((reg(c, s4))));
                        li(c, v1, ld32((reg(c, v1) + 16u)));
                        c.r[at].d[0] = c.r[a0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                        c.budget -= 9;
                        { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_00332610; } }
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                        c.r[v0].d[0] = ld16((reg(c, v1) + 2u));
                        li(c, v0, reg(c, v1) + reg(c, v0));
                        c.budget -= 6;
                        st32((reg(c, s4) + 4u), reg(c, v0)); CALL(0x00333520u, 0x00332608u);
L_00332608:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_00333280; } }
L_00332610:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; st32((reg(c, s4) + 4u), 0u);  if (t) { goto L_00333280; } }
L_00332618:;
                        c.r[v1].d[0] = ld8((reg(c, s1) + 17u));
                        li(c, s0, reg(c, s1) + 16u);
                        c.r[v0].d[0] = c.r[v1].d[0] < static_cast<std::uint64_t>(100ll) ? 1ull : 0ull;
                        c.budget -= 5;
                        { const bool t = c.r[v0].d[0] != 0ull; c.r[s5].d[0] = 0ull + 0ull;  if (t) { goto L_00333098; } }
                        li(c, s2, reg(c, v1) - 100u);
                        c.r[s1].d[0] = 0ull + 0ull;
                        c.budget -= 3;
L_00332638:;
                        c.r[a0].d[0] = ld16((reg(c, s4) + 16u));
                        li(c, v0, ld32((reg(c, gp) - 28968u)));
                        c.r[a1].d[0] = c.r[s2].d[0] & 65535ull;
                        li(c, v1, reg(c, a0) << 5);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        c.budget -= 9;
                        li(c, a0, reg(c, v0) + 276u); CALL(0x0028A510u, 0x0033265Cu);
L_0033265C:;
                        c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
                        c.budget -= 3;
                        { const bool t = c.r[s3].d[0] == 0ull;  if (t) { goto L_00333080; } }
                        li(c, t9, ld32((reg(c, s3) + 12u)));
                        li(c, t9, ld32((reg(c, t9) + 92u)));
                        c.budget -= 4;
                        c.r[a0].d[0] = c.r[s3].d[0] + 0ull; VCALL(0x00332678u);
L_00332678:;
                        c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
                        c.budget -= 3;
                        { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_00333080; } }
                        c.r[s5].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                        c.budget -= 1;
L_00332688:;
                        c.budget -= 2;
                        { const bool t = c.r[s3].d[0] == 0ull;  if (t) { goto L_003328F0; } }
                        c.budget -= 2;
                        { const bool t = c.r[s5].d[0] == 0ull;  if (t) { goto L_003328F0; } }
                        c.r[v0].sd[0] = sx(0x43340000u);
                        c.r[v1].sd[0] = sx(0x004C0000u);
                        c.f[2] = reg(c, v0);
                        c.r[a1].sd[0] = sx(0x3F800000u);
                        c.f[4] = ld32((reg(c, s0) + 24u));
                        li(c, v1, reg(c, v1) - 26720u);
                        c.r[v0].sd[0] = sx(0x40490000u);
                        li(c, a0, sp0 + 280u);
                        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                        c.f[0] = reg(c, v0);
                        c.f[3] = ld32((reg(c, s0) + 20u));
                        c.f[1] = ld32((reg(c, s0) + 16u));
                        li(c, v0, sp0 + 260u);
                        st32((reg(c, v0)), c.f[3]);
                        li(c, v0, sp0 + 264u);
                        st32((reg(c, v0)), c.f[4]);
                        li(c, v0, sp0 + 268u);
                        st32((reg(c, v0)), reg(c, a1));
                        st32((sp0 + 256u), c.f[1]);
                        c.f[4] = ld32((reg(c, s0) + 40u));
                        li(c, v0, sp0 + 252u);
                        c.f[3] = ld32((reg(c, s0) + 36u));
                        c.f[1] = ld32((reg(c, s0) + 32u));
                        st32((reg(c, v0)), reg(c, a1));
                        st32((reg(c, s6)), c.f[3]);
                        st32((sp0 + 240u), c.f[1]);
                        li(c, v0, sp0 + 284u);
                        st32((reg(c, s7)), c.f[4]);
                        c.f[1] = ld32((reg(c, s0) + 28u));
                        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[2]);
                        st32((reg(c, v0)), reg(c, v1));
                        li(c, t9, ld32((reg(c, a0) + 4u)));
                        c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
                        li(c, t9, ld32((reg(c, t9) + 12u)));
                        c.f[12] = fp::ee::div(c.fcr31, c.f[0], c.f[2]);
                        c.budget -= 39;
                        VCALL(0x00332734u);
L_00332734:;
                        li(c, t9, ld32((reg(c, s3) + 12u)));
                        li(c, t9, ld32((reg(c, t9) + 92u)));
                        c.budget -= 4;
                        c.r[a0].d[0] = c.r[s3].d[0] + 0ull; VCALL(0x00332744u);
L_00332744:;
                        c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                        c.budget -= 3;
                        if (c.r[v0].d[0] == 0ull) {
                            c.r[v0].d[0] = ld16((reg(c, s4) + 20u));
                            li(c, v0, reg(c, v0) + 1u);
                            c.budget -= 4;
                            { const bool t = 0ull == 0ull; st16((reg(c, s4) + 20u), static_cast<std::uint16_t>(reg(c, v0)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00332750u | kUnwind; return true; } goto L_00332750; } }
                        }
L_00332750:;
                        c.r[v0].d[0] = ld16((reg(c, s0) + 2u));
                        c.budget -= 3;
                        if (c.r[v0].sd[0] >= 0) {
                            c.f[0] = reg(c, v0);
                            c.budget -= 3;
                            c.f[12] = fp::cvt_s_w(c.f[0]);
                        } else {
                            li(c, v1, reg(c, v0) >> 1);
                            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                            c.f[0] = reg(c, v1);
                            c.f[12] = fp::cvt_s_w(c.f[0]);
                            c.f[12] = fp::ee::add(c.fcr31, c.f[12], c.f[12]);
                            c.budget -= 7;
                        }
                        li(c, t9, ld32((reg(c, s3) + 12u)));
                        li(c, t9, ld32((reg(c, t9) + 100u)));
                        c.budget -= 4;
                        c.r[a0].d[0] = c.r[s3].d[0] + 0ull; VCALL(0x00332794u);
L_00332794:;
                        c.f[12] = ld32((reg(c, s0) + 4u));
                        c.budget -= 3;
                        li(c, a0, reg(c, s3) + 16224u); CALL(0x002B4330u, 0x003327A0u);
L_003327A0:;
                        c.f[12] = ld32((reg(c, s0) + 8u));
                        c.budget -= 3;
                        li(c, a0, reg(c, s3) + 16224u); CALL(0x002B4320u, 0x003327ACu);
L_003327AC:;
                        c.r[a2].d[0] = ld8((reg(c, s0) + 14u));
                        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                        c.r[v1].d[0] = ld8((reg(c, s0) + 13u));
                        c.r[v0].d[0] = ld8((reg(c, s0) + 12u));
                        st16((sp0 + 272u), static_cast<std::uint16_t>(reg(c, v0)));
                        li(c, v0, sp0 + 274u);
                        st16((reg(c, v0)), static_cast<std::uint16_t>(reg(c, v1)));
                        li(c, v0, sp0 + 276u);
                        st16((reg(c, v0)), static_cast<std::uint16_t>(reg(c, a2)));
                        li(c, t9, ld32((reg(c, s3) + 12u)));
                        li(c, t9, ld32((reg(c, t9) + 108u)));
                        c.budget -= 13;
                        li(c, a1, sp0 + 272u); VCALL(0x003327E0u);
L_003327E0:;
                        c.r[v1].d[0] = ld8((reg(c, s0)));
                        c.budget -= 3;
                        if (c.r[v1].d[0] != 0ull) {
                            c.r[v1].d[0] = ld16((reg(c, s3) + 16838u));
                            c.r[v1].d[0] = c.r[v1].d[0] | 1ull;
                            c.budget -= 4;
                            { const bool t = 0ull == 0ull; st16((reg(c, s3) + 16838u), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003327F0u | kUnwind; return true; } goto L_003327F0; } }
                        }
                        c.budget -= 1;
L_003327F0:;
                        c.r[a0].d[0] = ld8((reg(c, s0) + 15u));
                        li(c, v1, 0u + 2u);
                        c.budget -= 4;
                        { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_003328C8; } }
                        li(c, v1, 0u + 3u);
                        c.budget -= 3;
                        { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00332898; } }
                        li(c, v1, 0u + 4u);
                        c.budget -= 3;
                        { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00332860; } }
                        li(c, a3, 0u + 1u);
                        c.budget -= 3;
                        if (c.r[a0].d[0] != c.r[a3].d[0]) {
                            c.budget -= 2;
                            { const bool t = 0ull == 0ull;  if (t) { goto L_003328F0; } }
                        }
                        li(c, t9, ld32((reg(c, s3) + 12u)));
                        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                        li(c, a1, sp0 + 256u);
                        li(c, t9, ld32((reg(c, t9) + 392u)));
                        c.budget -= 6;
                        li(c, a2, sp0 + 280u); VCALL(0x00332848u);
L_00332848:;
                        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                        c.budget -= 3;
                        li(c, a1, sp0 + 240u); CALL(0x002931D0u, 0x00332854u);
L_00332854:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_003328F0; } }
L_00332860:;
                        li(c, t9, ld32((reg(c, s3) + 12u)));
                        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                        li(c, a1, sp0 + 256u);
                        li(c, a2, sp0 + 280u);
                        li(c, t9, ld32((reg(c, t9) + 392u)));
                        c.budget -= 7;
                        c.r[a3].d[0] = 0ull + 0ull; VCALL(0x0033287Cu);
L_0033287C:;
                        c.f[12] = ld32((sp0 + 240u));
                        c.f[13] = ld32((reg(c, s6)));
                        c.f[14] = ld32((reg(c, s7)));
                        c.budget -= 5;
                        c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x00293830u, 0x00332890u);
L_00332890:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_003328F0; } }
L_00332898:;
                        li(c, t9, ld32((reg(c, s3) + 12u)));
                        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                        li(c, a1, sp0 + 256u);
                        li(c, a2, sp0 + 280u);
                        li(c, t9, ld32((reg(c, t9) + 392u)));
                        c.budget -= 7;
                        c.r[a3].d[0] = 0ull + 0ull; VCALL(0x003328B4u);
L_003328B4:;
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x00293980u, 0x003328BCu);
L_003328BC:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_003328F0; } }
L_003328C8:;
                        li(c, t9, ld32((reg(c, s3) + 12u)));
                        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                        li(c, a1, sp0 + 256u);
                        li(c, a2, sp0 + 280u);
                        li(c, t9, ld32((reg(c, t9) + 392u)));
                        c.budget -= 7;
                        c.r[a3].d[0] = 0ull + 0ull; VCALL(0x003328E4u);
L_003328E4:;
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x00293A10u, 0x003328ECu);
L_003328EC:;
                        c.budget -= 1;
L_003328F0:;
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.budget -= 3;
                        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_00332958; } }
                        c.r[a0].d[0] = ld16((reg(c, v1)));
                        li(c, v1, 0u + 11u);
                        c.budget -= 4;
                        { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00332950; } }
                        c.r[v1].d[0] = ld16((reg(c, s4) + 18u));
                        li(c, v1, reg(c, v1) + 1u);
                        st16((reg(c, s4) + 18u), static_cast<std::uint16_t>(reg(c, v1)));
                        c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, v1, ld32((reg(c, s4))));
                        li(c, v1, ld32((reg(c, v1) + 16u)));
                        c.r[at].d[0] = c.r[a0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                        c.budget -= 9;
                        { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_00332950; } }
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                        c.r[v0].d[0] = ld16((reg(c, v1) + 2u));
                        li(c, v0, reg(c, v1) + reg(c, v0));
                        c.budget -= 6;
                        st32((reg(c, s4) + 4u), reg(c, v0)); CALL(0x00333520u, 0x00332948u);
L_00332948:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_00332958; } }
L_00332950:;
                        st32((reg(c, s4) + 4u), 0u);
                        c.budget -= 2;
L_00332958:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { goto L_00333280; } }
L_00332960:;
                        c.r[a0].d[0] = ld16((reg(c, s4) + 16u));
                        li(c, v0, ld32((reg(c, gp) - 28968u)));
                        c.r[a1].d[0] = ld16((reg(c, s1) + 4u));
                        li(c, v1, reg(c, a0) << 5);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        c.budget -= 9;
                        li(c, a0, reg(c, v0) + 276u); CALL(0x0028A510u, 0x00332984u);
L_00332984:;
                        c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
                        c.budget -= 3;
                        { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_003330E8; } }
                        li(c, t9, ld32((reg(c, a0) + 12u)));
                        li(c, t9, ld32((reg(c, t9) + 92u)));
                        c.budget -= 4;
                        VCALL(0x003329A0u);
L_003329A0:;
                        c.budget -= 2;
                        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00333280; } }
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_003330E8; } }
L_003329B0:;
                        c.r[a0].d[0] = ld16((reg(c, s4) + 16u));
                        li(c, v0, ld32((reg(c, gp) - 28968u)));
                        li(c, v1, reg(c, a0) << 5);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        c.budget -= 8;
                        li(c, a0, reg(c, v0) + 276u); CALL(0x00289D00u, 0x003329D0u);
L_003329D0:;
                        li(c, v1, ld32((reg(c, s1) + 4u)));
                        c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
                        c.r[at].d[0] = c.r[v1].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
                        c.budget -= 5;
                        { const bool t = c.r[at].d[0] != 0ull;  if (t) { goto L_00333280; } }
                        c.budget -= 2;
                        { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_00333280; } }
                        c.r[a0].d[0] = ld16((reg(c, s1)));
                        li(c, v1, 0u + 11u);
                        c.budget -= 4;
                        { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00332A40; } }
                        c.r[v1].d[0] = ld16((reg(c, s4) + 18u));
                        li(c, v1, reg(c, v1) + 1u);
                        st16((reg(c, s4) + 18u), static_cast<std::uint16_t>(reg(c, v1)));
                        c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, v1, ld32((reg(c, s4))));
                        li(c, v1, ld32((reg(c, v1) + 16u)));
                        c.r[at].d[0] = c.r[a0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                        c.budget -= 9;
                        { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_00332A40; } }
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                        c.r[v0].d[0] = ld16((reg(c, v1) + 2u));
                        li(c, v0, reg(c, v1) + reg(c, v0));
                        c.budget -= 6;
                        st32((reg(c, s4) + 4u), reg(c, v0)); CALL(0x00333520u, 0x00332A38u);
L_00332A38:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_00333280; } }
L_00332A40:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; st32((reg(c, s4) + 4u), 0u);  if (t) { goto L_00333280; } }
L_00332A48:;
                        c.r[a0].d[0] = ld16((reg(c, s4) + 16u));
                        li(c, v0, ld32((reg(c, gp) - 28968u)));
                        li(c, v1, reg(c, a0) << 5);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        c.budget -= 8;
                        li(c, a0, reg(c, v0) + 276u); CALL(0x00289D00u, 0x00332A68u);
L_00332A68:;
                        c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
                        c.budget -= 3;
                        { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_00333280; } }
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.budget -= 3;
                        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_00333280; } }
                        c.r[a0].d[0] = ld16((reg(c, v1)));
                        li(c, v1, 0u + 11u);
                        c.budget -= 4;
                        { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00332AD8; } }
                        c.r[v1].d[0] = ld16((reg(c, s4) + 18u));
                        li(c, v1, reg(c, v1) + 1u);
                        st16((reg(c, s4) + 18u), static_cast<std::uint16_t>(reg(c, v1)));
                        c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, v1, ld32((reg(c, s4))));
                        li(c, v1, ld32((reg(c, v1) + 16u)));
                        c.r[at].d[0] = c.r[a0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                        c.budget -= 9;
                        { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_00332AD8; } }
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                        c.r[v0].d[0] = ld16((reg(c, v1) + 2u));
                        li(c, v0, reg(c, v1) + reg(c, v0));
                        c.budget -= 6;
                        st32((reg(c, s4) + 4u), reg(c, v0)); CALL(0x00333520u, 0x00332ACCu);
L_00332ACC:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_00333280; } }
L_00332AD8:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; st32((reg(c, s4) + 4u), 0u);  if (t) { goto L_00333280; } }
L_00332AE0:;
                        c.f[1] = ld32((reg(c, s4) + 8u));
                        c.f[0] = ld32((reg(c, s1) + 8u));
                        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                        c.budget -= 5;
                        { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00333280; } }
                        c.budget -= 2;
                        { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_00333280; } }
                        li(c, v1, 0u + 11u);
                        c.budget -= 3;
                        { const bool t = c.r[a1].d[0] == c.r[v1].d[0];  if (t) { goto L_00332B50; } }
                        c.r[v1].d[0] = ld16((reg(c, s4) + 18u));
                        li(c, v1, reg(c, v1) + 1u);
                        st16((reg(c, s4) + 18u), static_cast<std::uint16_t>(reg(c, v1)));
                        c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, v1, ld32((reg(c, s4))));
                        li(c, v1, ld32((reg(c, v1) + 16u)));
                        c.r[at].d[0] = c.r[a0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                        c.budget -= 9;
                        { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_00332B50; } }
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                        c.r[v0].d[0] = ld16((reg(c, v1) + 2u));
                        li(c, v0, reg(c, v1) + reg(c, v0));
                        c.budget -= 6;
                        st32((reg(c, s4) + 4u), reg(c, v0)); CALL(0x00333520u, 0x00332B44u);
L_00332B44:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_00333280; } }
L_00332B50:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; st32((reg(c, s4) + 4u), 0u);  if (t) { goto L_00333280; } }
L_00332B58:;
                        c.r[a0].d[0] = ld16((reg(c, s4) + 16u));
                        li(c, v0, ld32((reg(c, gp) - 28968u)));
                        c.r[a1].d[0] = ld16((reg(c, s1) + 4u));
                        li(c, v1, reg(c, a0) << 5);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        c.budget -= 9;
                        li(c, a0, reg(c, v0) + 276u); CALL(0x0028A510u, 0x00332B7Cu);
L_00332B7C:;
                        c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                        c.budget -= 3;
                        { const bool t = c.r[s0].d[0] == 0ull;  if (t) { goto L_00332BB8; } }
                        li(c, t9, ld32((reg(c, s0) + 12u)));
                        li(c, t9, ld32((reg(c, t9) + 92u)));
                        c.budget -= 4;
                        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x00332B98u);
L_00332B98:;
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            li(c, v0, ld32((reg(c, s4) + 4u)));
                            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                            c.r[a1].d[0] = ld16((reg(c, v0) + 12u));
                            c.f[12] = ld32((reg(c, v0) + 8u));
                            c.budget -= 6;
                            c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A6AA0u, 0x00332BB8u);
                        }
L_00332BB8:;
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.budget -= 3;
                        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_00332C20; } }
                        c.r[a0].d[0] = ld16((reg(c, v1)));
                        li(c, v1, 0u + 11u);
                        c.budget -= 4;
                        { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00332C18; } }
                        c.r[v1].d[0] = ld16((reg(c, s4) + 18u));
                        li(c, v1, reg(c, v1) + 1u);
                        st16((reg(c, s4) + 18u), static_cast<std::uint16_t>(reg(c, v1)));
                        c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, v1, ld32((reg(c, s4))));
                        li(c, v1, ld32((reg(c, v1) + 16u)));
                        c.r[at].d[0] = c.r[a0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                        c.budget -= 9;
                        { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_00332C18; } }
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                        c.r[v0].d[0] = ld16((reg(c, v1) + 2u));
                        li(c, v0, reg(c, v1) + reg(c, v0));
                        c.budget -= 6;
                        st32((reg(c, s4) + 4u), reg(c, v0)); CALL(0x00333520u, 0x00332C10u);
L_00332C10:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_00332C20; } }
L_00332C18:;
                        st32((reg(c, s4) + 4u), 0u);
                        c.budget -= 2;
L_00332C20:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { goto L_00333280; } }
L_00332C28:;
                        c.r[a0].d[0] = ld16((reg(c, s4) + 16u));
                        li(c, v0, ld32((reg(c, gp) - 28968u)));
                        c.r[a1].d[0] = ld16((reg(c, s1) + 4u));
                        li(c, v1, reg(c, a0) << 5);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        c.budget -= 9;
                        li(c, a0, reg(c, v0) + 276u); CALL(0x0028A510u, 0x00332C4Cu);
L_00332C4C:;
                        c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                        c.budget -= 3;
                        { const bool t = c.r[s0].d[0] == 0ull;  if (t) { goto L_00332C88; } }
                        li(c, t9, ld32((reg(c, s0) + 12u)));
                        li(c, t9, ld32((reg(c, t9) + 92u)));
                        c.budget -= 4;
                        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x00332C68u);
L_00332C68:;
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            li(c, a0, ld32((reg(c, s0) + 16620u)));
                            c.budget -= 3;
                            if (c.r[a0].d[0] != 0ull) {
                                li(c, v1, 0u + 1u);
                                st8((reg(c, a0) + 64u), static_cast<std::uint8_t>(reg(c, v1)));
                                c.budget -= 3;
                            }
                        }
L_00332C88:;
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.budget -= 3;
                        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_00332CF0; } }
                        c.r[a0].d[0] = ld16((reg(c, v1)));
                        li(c, v1, 0u + 11u);
                        c.budget -= 4;
                        { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00332CE8; } }
                        c.r[v1].d[0] = ld16((reg(c, s4) + 18u));
                        li(c, v1, reg(c, v1) + 1u);
                        st16((reg(c, s4) + 18u), static_cast<std::uint16_t>(reg(c, v1)));
                        c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, v1, ld32((reg(c, s4))));
                        li(c, v1, ld32((reg(c, v1) + 16u)));
                        c.r[at].d[0] = c.r[a0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                        c.budget -= 9;
                        { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_00332CE8; } }
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                        c.r[v0].d[0] = ld16((reg(c, v1) + 2u));
                        li(c, v0, reg(c, v1) + reg(c, v0));
                        c.budget -= 6;
                        st32((reg(c, s4) + 4u), reg(c, v0)); CALL(0x00333520u, 0x00332CE0u);
L_00332CE0:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_00332CF0; } }
L_00332CE8:;
                        st32((reg(c, s4) + 4u), 0u);
                        c.budget -= 2;
L_00332CF0:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { goto L_00333280; } }
L_00332CF8:;
                        c.r[a0].d[0] = ld16((reg(c, s4) + 16u));
                        li(c, v0, ld32((reg(c, gp) - 28968u)));
                        c.r[a1].d[0] = ld16((reg(c, s1) + 4u));
                        li(c, v1, reg(c, a0) << 5);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        c.budget -= 9;
                        li(c, a0, reg(c, v0) + 276u); CALL(0x0028A510u, 0x00332D1Cu);
L_00332D1C:;
                        c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                        c.budget -= 3;
                        { const bool t = c.r[s0].d[0] == 0ull;  if (t) { goto L_00332D60; } }
                        li(c, t9, ld32((reg(c, s0) + 12u)));
                        li(c, t9, ld32((reg(c, t9) + 92u)));
                        c.budget -= 4;
                        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x00332D38u);
L_00332D38:;
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            li(c, a0, ld32((reg(c, s0) + 16620u)));
                            c.budget -= 3;
                            if (c.r[a0].d[0] != 0ull) {
                                st8((reg(c, a0) + 64u), static_cast<std::uint8_t>(0u));
                                li(c, t9, ld32((reg(c, a0) + 56u)));
                                li(c, t9, ld32((reg(c, t9) + 188u)));
                                c.budget -= 5;
                                VCALL(0x00332D60u);
                            }
                        }
L_00332D60:;
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.budget -= 3;
                        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_00332DC8; } }
                        c.r[a0].d[0] = ld16((reg(c, v1)));
                        li(c, v1, 0u + 11u);
                        c.budget -= 4;
                        { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00332DC0; } }
                        c.r[v1].d[0] = ld16((reg(c, s4) + 18u));
                        li(c, v1, reg(c, v1) + 1u);
                        st16((reg(c, s4) + 18u), static_cast<std::uint16_t>(reg(c, v1)));
                        c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, v1, ld32((reg(c, s4))));
                        li(c, v1, ld32((reg(c, v1) + 16u)));
                        c.r[at].d[0] = c.r[a0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                        c.budget -= 9;
                        { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_00332DC0; } }
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                        c.r[v0].d[0] = ld16((reg(c, v1) + 2u));
                        li(c, v0, reg(c, v1) + reg(c, v0));
                        c.budget -= 6;
                        st32((reg(c, s4) + 4u), reg(c, v0)); CALL(0x00333520u, 0x00332DB8u);
L_00332DB8:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_00332DC8; } }
L_00332DC0:;
                        st32((reg(c, s4) + 4u), 0u);
                        c.budget -= 2;
L_00332DC8:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { goto L_00333280; } }
L_00332DD0:;
                        c.budget -= 2;
                        { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_00332E30; } }
                        li(c, v1, 0u + 11u);
                        c.budget -= 3;
                        { const bool t = c.r[a1].d[0] == c.r[v1].d[0];  if (t) { goto L_00332E28; } }
                        c.r[v1].d[0] = ld16((reg(c, s4) + 18u));
                        li(c, v1, reg(c, v1) + 1u);
                        st16((reg(c, s4) + 18u), static_cast<std::uint16_t>(reg(c, v1)));
                        c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, v1, ld32((reg(c, s4))));
                        li(c, v1, ld32((reg(c, v1) + 16u)));
                        c.r[at].d[0] = c.r[a0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                        c.budget -= 9;
                        { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_00332E28; } }
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                        c.r[v0].d[0] = ld16((reg(c, v1) + 2u));
                        li(c, v0, reg(c, v1) + reg(c, v0));
                        c.budget -= 6;
                        st32((reg(c, s4) + 4u), reg(c, v0)); CALL(0x00333520u, 0x00332E20u);
L_00332E20:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_00332E30; } }
L_00332E28:;
                        st32((reg(c, s4) + 4u), 0u);
                        c.budget -= 2;
L_00332E30:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { goto L_00333280; } }
L_00332E38:;
                        li(c, v0, ld32((reg(c, gp) - 28968u)));
                        li(c, a0, ld32((reg(c, v0) + 1988u)));
                        c.budget -= 4;
                        c.r[a1].d[0] = ld16((reg(c, s1) + 12u)); CALL(0x00389760u, 0x00332E48u);
L_00332E48:;
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.budget -= 3;
                        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_00332EB0; } }
                        c.r[a0].d[0] = ld16((reg(c, v1)));
                        li(c, v1, 0u + 11u);
                        c.budget -= 4;
                        { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00332EA8; } }
                        c.r[v1].d[0] = ld16((reg(c, s4) + 18u));
                        li(c, v1, reg(c, v1) + 1u);
                        st16((reg(c, s4) + 18u), static_cast<std::uint16_t>(reg(c, v1)));
                        c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, v1, ld32((reg(c, s4))));
                        li(c, v1, ld32((reg(c, v1) + 16u)));
                        c.r[at].d[0] = c.r[a0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                        c.budget -= 9;
                        { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_00332EA8; } }
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                        c.r[v0].d[0] = ld16((reg(c, v1) + 2u));
                        li(c, v0, reg(c, v1) + reg(c, v0));
                        c.budget -= 6;
                        st32((reg(c, s4) + 4u), reg(c, v0)); CALL(0x00333520u, 0x00332EA0u);
L_00332EA0:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_00332EB0; } }
L_00332EA8:;
                        st32((reg(c, s4) + 4u), 0u);
                        c.budget -= 2;
L_00332EB0:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { goto L_00333280; } }
L_00332EB8:;
                        li(c, a2, ld32((reg(c, gp) - 28968u)));
                        li(c, a0, ld32((reg(c, s1) + 12u)));
                        li(c, v1, 0u + 2u);
                        li(c, a2, ld32((reg(c, a2) + 1988u)));
                        c.budget -= 6;
                        { const bool t = c.r[a0].d[0] == c.r[v1].d[0]; li(c, a1, reg(c, s1) + 16u);  if (t) { goto L_00332FE0; } }
                        li(c, v1, 0u + 1u);
                        c.budget -= 3;
                        { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00332F68; } }
                        c.budget -= 2;
                        if (c.r[a0].d[0] != 0ull) {
                            c.budget -= 2;
                            { const bool t = 0ull == 0ull;  if (t) { goto L_00333280; } }
                        }
                        li(c, a0, reg(c, a2) + 784u);
                        c.f[12] = ld32((reg(c, s1) + 8u));
                        c.budget -= 4;
                        li(c, a2, reg(c, a1) + 16u); CALL(0x00388C20u, 0x00332F00u);
L_00332F00:;
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.budget -= 3;
                        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_00333280; } }
                        c.r[a0].d[0] = ld16((reg(c, v1)));
                        li(c, v1, 0u + 11u);
                        c.budget -= 4;
                        { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00332F60; } }
                        c.r[v1].d[0] = ld16((reg(c, s4) + 18u));
                        li(c, v1, reg(c, v1) + 1u);
                        st16((reg(c, s4) + 18u), static_cast<std::uint16_t>(reg(c, v1)));
                        c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, v1, ld32((reg(c, s4))));
                        li(c, v1, ld32((reg(c, v1) + 16u)));
                        c.r[at].d[0] = c.r[a0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                        c.budget -= 9;
                        { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_00332F60; } }
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                        c.r[v0].d[0] = ld16((reg(c, v1) + 2u));
                        li(c, v0, reg(c, v1) + reg(c, v0));
                        c.budget -= 6;
                        st32((reg(c, s4) + 4u), reg(c, v0)); CALL(0x00333520u, 0x00332F58u);
L_00332F58:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_00333280; } }
L_00332F60:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; st32((reg(c, s4) + 4u), 0u);  if (t) { goto L_00333280; } }
L_00332F68:;
                        li(c, a0, reg(c, a2) + 784u);
                        c.f[12] = ld32((reg(c, s1) + 8u));
                        c.budget -= 4;
                        c.r[a2].d[0] = ld16((reg(c, s1) + 4u)); CALL(0x00388BF0u, 0x00332F78u);
L_00332F78:;
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.budget -= 3;
                        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_00333280; } }
                        c.r[a0].d[0] = ld16((reg(c, v1)));
                        li(c, v1, 0u + 11u);
                        c.budget -= 4;
                        { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00332FD8; } }
                        c.r[v1].d[0] = ld16((reg(c, s4) + 18u));
                        li(c, v1, reg(c, v1) + 1u);
                        st16((reg(c, s4) + 18u), static_cast<std::uint16_t>(reg(c, v1)));
                        c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, v1, ld32((reg(c, s4))));
                        li(c, v1, ld32((reg(c, v1) + 16u)));
                        c.r[at].d[0] = c.r[a0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                        c.budget -= 9;
                        { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_00332FD8; } }
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                        c.r[v0].d[0] = ld16((reg(c, v1) + 2u));
                        li(c, v0, reg(c, v1) + reg(c, v0));
                        c.budget -= 6;
                        st32((reg(c, s4) + 4u), reg(c, v0)); CALL(0x00333520u, 0x00332FD0u);
L_00332FD0:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_00333280; } }
L_00332FD8:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; st32((reg(c, s4) + 4u), 0u);  if (t) { goto L_00333280; } }
L_00332FE0:;
                        c.f[0] = ld32((reg(c, s1) + 8u));
                        c.f[1] = ld32((reg(c, s4) + 8u));
                        c.f[10] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
                        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                        c.budget -= 8;
                        { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00333150; } }
                        li(c, v0, ld32((reg(c, gp) - 28968u)));
                        c.budget -= 3;
                        li(c, a0, reg(c, v0) + combate::camara_pelea); CALL(0x00287CF0u, 0x0033300Cu);
L_0033300C:;
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.budget -= 3;
                        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_00333280; } }
                        c.r[a0].d[0] = ld16((reg(c, v1)));
                        li(c, v1, 0u + 11u);
                        c.budget -= 4;
                        { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00333070; } }
                        c.r[v1].d[0] = ld16((reg(c, s4) + 18u));
                        li(c, v1, reg(c, v1) + 1u);
                        st16((reg(c, s4) + 18u), static_cast<std::uint16_t>(reg(c, v1)));
                        c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, v1, ld32((reg(c, s4))));
                        li(c, v1, ld32((reg(c, v1) + 16u)));
                        c.r[at].d[0] = c.r[a0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                        c.budget -= 9;
                        { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_00333070; } }
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                        c.r[v0].d[0] = ld16((reg(c, v1) + 2u));
                        li(c, v0, reg(c, v1) + reg(c, v0));
                        c.budget -= 6;
                        st32((reg(c, s4) + 4u), reg(c, v0)); CALL(0x00333520u, 0x00333064u);
L_00333064:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_00333280; } }
L_00333070:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; st32((reg(c, s4) + 4u), 0u);  if (t) { goto L_00333280; } }
L_00333080:;
                        li(c, s1, reg(c, s1) + 1u);
                        c.r[v1].d[0] = c.r[s1].sd[0] < 16ll ? 1ull : 0ull;
                        c.budget -= 4;
                        { const bool t = c.r[v1].d[0] != 0ull; li(c, s2, reg(c, s2) + 1u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00332638u | kUnwind; return true; } goto L_00332638; } }
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00332688u | kUnwind; return true; } goto L_00332688; } }
L_00333098:;
                        c.r[a0].d[0] = ld16((reg(c, s4) + 16u));
                        c.r[a1].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, v0, ld32((reg(c, gp) - 28968u)));
                        li(c, v1, reg(c, a0) << 5);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        c.budget -= 9;
                        li(c, a0, reg(c, v0) + 276u); CALL(0x0028A510u, 0x003330BCu);
L_003330BC:;
                        c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
                        c.budget -= 3;
                        { const bool t = 0ull == 0ull; c.r[s5].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00332688u | kUnwind; return true; } goto L_00332688; } }
L_003330E8:;
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.budget -= 3;
                        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_00333280; } }
                        c.r[a0].d[0] = ld16((reg(c, v1)));
                        li(c, v1, 0u + 11u);
                        c.budget -= 4;
                        { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_00333148; } }
                        c.r[v1].d[0] = ld16((reg(c, s4) + 18u));
                        li(c, v1, reg(c, v1) + 1u);
                        st16((reg(c, s4) + 18u), static_cast<std::uint16_t>(reg(c, v1)));
                        c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, v1, ld32((reg(c, s4))));
                        li(c, v1, ld32((reg(c, v1) + 16u)));
                        c.r[at].d[0] = c.r[a0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                        c.budget -= 9;
                        { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_00333148; } }
                        li(c, v1, ld32((reg(c, s4) + 4u)));
                        c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                        c.r[v0].d[0] = ld16((reg(c, v1) + 2u));
                        li(c, v0, reg(c, v1) + reg(c, v0));
                        c.budget -= 6;
                        st32((reg(c, s4) + 4u), reg(c, v0)); CALL(0x00333520u, 0x00333140u);
L_00333140:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_00333280; } }
L_00333148:;
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; st32((reg(c, s4) + 4u), 0u);  if (t) { goto L_00333280; } }
L_00333150:;
                        li(c, v0, sp0 + 232u);
                        st32((reg(c, v0)), 0u);
                        c.r[v1].sd[0] = sx(0x3F800000u);
                        li(c, v0, sp0 + 236u);
                        li(c, a0, reg(c, a2) + 784u);
                        st32((reg(c, v0)), reg(c, v1));
                        c.f[9] = 0u;
                        li(c, v0, sp0 + 204u);
                        st32((sp0 + 224u), 0u);
                        c.budget -= 9;
L_00333174:;
                        st32((reg(c, v0)), reg(c, v1));
                        c.f[12] = reg(c, v1);
                        li(c, v0, sp0 + 188u);
                        st32((reg(c, s8)), 0u);
                        st32((reg(c, v0)), reg(c, v1));
                        li(c, a2, sp0 + 208u);
                        ld128((reg(c, a1)) & ~15u, c.r[v0]);
                        st128((sp0 + 224u) & ~15u, c.r[v0]);
                        li(c, v0, sp0 + 220u);
                        st32((sp0 + 208u), 0u);
                        st32((reg(c, v0)), reg(c, v1));
                        c.f[5] = ld32((reg(c, s8)));
                        li(c, v0, sp0 + 232u);
                        c.f[7] = ld32((reg(c, v0)));
                        c.f[1] = ld32((sp0 + 224u));
                        li(c, v0, sp0 + 212u);
                        st32((reg(c, v0)), 0u);
                        li(c, v0, sp0 + 216u);
                        st32((reg(c, v0)), 0u);
                        ld128((reg(c, a1) + 16u) & ~15u, c.r[v0]);
                        st128((sp0 + 208u) & ~15u, c.r[v0]);
                        li(c, a1, sp0 + 224u);
                        li(c, v0, sp0 + 216u);
                        c.f[4] = ld32((reg(c, v0)));
                        c.f[8] = ld32((reg(c, s4) + 40u));
                        c.f[6] = ld32((reg(c, s4) + 36u));
                        c.f[3] = ld32((reg(c, s4) + 32u));
                        c.f[0] = ld32((sp0 + 208u));
                        li(c, v0, sp0 + 212u);
                        c.f[2] = ld32((reg(c, v0)));
                        c.f[7] = fp::ee::sub(c.fcr31, c.f[7], c.f[8]);
                        c.facc = fp::ee::add(c.fcr31, c.f[9], c.f[8]);
                        c.f[7] = fp::ee::madd(c.fcr31, c.facc, c.f[10], c.f[7]);
                        li(c, v0, sp0 + 200u);
                        st32((reg(c, v0)), c.f[7]);
                        c.f[5] = fp::ee::sub(c.fcr31, c.f[5], c.f[6]);
                        li(c, v0, sp0 + 196u);
                        c.facc = fp::ee::add(c.fcr31, c.f[9], c.f[6]);
                        c.f[5] = fp::ee::madd(c.fcr31, c.facc, c.f[10], c.f[5]);
                        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[3]);
                        c.facc = fp::ee::add(c.fcr31, c.f[9], c.f[3]);
                        c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[10], c.f[1]);
                        st32((reg(c, v0)), c.f[5]);
                        st32((sp0 + 192u), c.f[1]);
                        ld128((sp0 + 192u) & ~15u, c.r[v0]);
                        st128((sp0 + 224u) & ~15u, c.r[v0]);
                        c.f[5] = ld32((reg(c, s4) + 56u));
                        li(c, v0, sp0 + 184u);
                        c.f[3] = ld32((reg(c, s4) + 52u));
                        c.f[1] = ld32((reg(c, s4) + 48u));
                        c.f[4] = fp::ee::sub(c.fcr31, c.f[4], c.f[5]);
                        c.facc = fp::ee::add(c.fcr31, c.f[9], c.f[5]);
                        c.f[4] = fp::ee::madd(c.fcr31, c.facc, c.f[10], c.f[4]);
                        st32((reg(c, v0)), c.f[4]);
                        c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
                        li(c, v0, sp0 + 180u);
                        c.facc = fp::ee::add(c.fcr31, c.f[9], c.f[3]);
                        c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[10], c.f[2]);
                        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                        c.facc = fp::ee::add(c.fcr31, c.f[9], c.f[1]);
                        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[10], c.f[0]);
                        st32((sp0 + 176u), c.f[0]);
                        st32((reg(c, v0)), c.f[2]);
                        ld128((sp0 + 176u) & ~15u, c.r[v0]);
                        c.budget -= 66;
                        st128((sp0 + 208u) & ~15u, c.r[v0]); CALL(0x00388C20u, 0x0033327Cu);
L_0033327C:;
                        c.budget -= 1;
                    }
                }
            }
L_00333280:;
            c.budget -= 2;
            if (c.r[s0].d[0] != 0ull) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0033257Cu | kUnwind; return true; } continue; }
            break;
        }
        break;
    }
    li(c, a1, ld32((reg(c, gp) - 28968u)));
    li(c, v1, 0u + 25u);
    li(c, a0, ld32((reg(c, a1) + combate::escenario)));
    c.r[a0].d[0] = ld16((reg(c, a0) + 448u));
    c.budget -= 6;
    { const bool t = c.r[a0].d[0] == c.r[v1].d[0];  if (t) { goto L_003332B0; } }
L_003332A0:;
    c.f[0] = ld32((reg(c, s4) + 8u));
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
    c.budget -= 4;
    st32((reg(c, s4) + 8u), c.f[0]);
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 288u);  c.pc = to; return true; }
L_003332B0:;
    li(c, a0, reg(c, a1) + 276u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x0028A510u, 0x003332BCu);
L_003332BC:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003332A0u | kUnwind; return true; } goto L_003332A0; } }
    c.r[v1].sd[0] = sx(0x00470000u);
    c.f[0] = ld32((reg(c, v1) - 2296u));
    c.f[1] = ld32((reg(c, v0) + 16316u));
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003332A0u | kUnwind; return true; } goto L_003332A0; } }
    c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    c.r[v1].sd[0] = sx(0x43480000u);
    c.f[0] = reg(c, v1);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; li(c, a0, reg(c, v0) + 16224u);
        if (!t) {
            c.f[1] = c.f[0];
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    st32((reg(c, a0) + 92u), c.f[1]);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x003332A0u | kUnwind; return true; }
    c.f[0] = ld32((reg(c, s4) + 8u));
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
    c.budget -= 4;
    st32((reg(c, s4) + 8u), c.f[0]);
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 288u);  c.pc = to; return true; }
}

// FUN_00333520: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 28A510; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00333520(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    li(c, v1, 0u + 11u);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    li(c, a1, ld32((reg(c, a0) + 4u)));
    c.r[a0].d[0] = ld16((reg(c, a1)));
    c.budget -= 11;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 0u + 9u);
        c.budget -= 3;
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            li(c, v1, 0u + 10u);
            c.budget -= 3;
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                li(c, v1, 0u + 5u);
                c.budget -= 3;
                if (c.r[a0].d[0] != c.r[v1].d[0]) {
                    li(c, v1, 0u + 14u);
                    c.budget -= 3;
                    if (c.r[a0].d[0] != c.r[v1].d[0]) {
                        li(c, v1, 0u + 12u);
                        c.budget -= 3;
                        if (c.r[a0].d[0] != c.r[v1].d[0]) {
                            c.budget -= 2;
                            c.budget -= 2;
                            c.r[ra].d[0] = ld64((sp0 + 48u));
                            ld128((sp0 + 32u) & ~15u, c.r[s2]);
                            ld128((sp0 + 16u) & ~15u, c.r[s1]);
                            ld128((sp0) & ~15u, c.r[s0]);
                            c.budget -= 5;
                            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
                        }
                        li(c, a0, ld32((reg(c, gp) - 28968u)));
                        c.r[v1].sd[0] = sx(0x4F000000u);
                        c.f[0] = reg(c, v1);
                        c.f[1] = ld32((reg(c, a1) + 8u));
                        li(c, v1, ld32((reg(c, a0) + combate::hud)));
                        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
                        li(c, a2, ld32((reg(c, v1) + hud::reloj)));
                        c.r[v1].d[0] = ld16((reg(c, a2) + reloj_combate::banderas));
                        c.r[v1].d[0] = c.r[v1].d[0] | 64ull;
                        c.budget -= 11;
                        { const bool t = (c.fcr31 & kFpuCondition) != 0; st16((reg(c, a2) + reloj_combate::banderas), static_cast<std::uint16_t>(reg(c, v1)));
                            if (!t) {
                                c.f[0] = fp::cvt_w_s(c.f[1]);
                                li(c, a1, c.f[0]);
                                c.budget -= 4;
                                c.r[a1].d[0] = c.r[a1].d[0] & 65535ull;
                            } else {
                                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                                c.r[v1].sd[0] = sx(0x80000000u);
                                c.f[0] = fp::cvt_w_s(c.f[0]);
                                li(c, a1, c.f[0]);
                                c.r[a1].d[0] = c.r[a1].d[0] | c.r[v1].d[0];
                                c.r[a1].d[0] = c.r[a1].d[0] & 65535ull;
                                c.budget -= 7;
                            }
                        }
                        c.budget -= 2;
                        if (c.r[a1].sd[0] >= 0) {
                            c.f[0] = reg(c, a1);
                            c.budget -= 3;
                            c.f[1] = fp::cvt_s_w(c.f[0]);
                        } else {
                            li(c, a0, reg(c, a1) >> 1);
                            c.r[v1].d[0] = c.r[a1].d[0] & 1ull;
                            c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
                            c.f[0] = reg(c, a0);
                            c.f[1] = fp::cvt_s_w(c.f[0]);
                            c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
                            c.budget -= 7;
                        }
                        c.r[v1].sd[0] = sx(0x3F7D0000u);
                        c.r[v1].d[0] = c.r[v1].d[0] | 28836ull;
                        c.f[0] = reg(c, v1);
                        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                        c.budget -= 7;
                        st32((reg(c, a2) + 80u), c.f[0]);
                        c.budget -= 2;
                        c.r[ra].d[0] = ld64((sp0 + 48u));
                        ld128((sp0 + 32u) & ~15u, c.r[s2]);
                        ld128((sp0 + 16u) & ~15u, c.r[s1]);
                        ld128((sp0) & ~15u, c.r[s0]);
                        c.budget -= 5;
                        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
                    }
                    li(c, v1, ld32((reg(c, gp) - 28968u)));
                    li(c, a0, ld32((reg(c, v1) + 1988u)));
                    ld128((reg(c, a0) + 800u) & ~15u, c.r[v1]);
                    st128((reg(c, s2) + 32u) & ~15u, c.r[v1]);
                    ld128((reg(c, a0) + 816u) & ~15u, c.r[v1]);
                    st128((reg(c, s2) + 48u) & ~15u, c.r[v1]);
                    c.budget -= 6;
                }
                c.budget -= 2;
                st32((reg(c, s2) + 8u), 0u);
            } else {
                li(c, v1, ld32((reg(c, gp) - 28968u)));
                li(c, a0, 0u + 1u);
                c.budget -= 4;
                st8((reg(c, v1) + 2239u), static_cast<std::uint8_t>(reg(c, a0)));
            }
        } else {
            c.r[v1].d[0] = ld16((reg(c, s2) + 20u));
            c.budget -= 3;
            if (c.r[v1].d[0] != 0ull) {
                c.r[s1].d[0] = 0ull + 0ull;
                c.r[s0].d[0] = 0ull + 0ull;
                c.budget -= 2;
                { bool again;
                do {
                    c.r[a0].d[0] = ld16((reg(c, s2) + 16u));
                    c.r[a1].d[0] = c.r[s0].d[0] & 65535ull;
                    li(c, v0, ld32((reg(c, gp) - 28968u)));
                    li(c, v1, reg(c, a0) << 5);
                    li(c, v1, reg(c, v1) + reg(c, a0));
                    li(c, v1, reg(c, v1) << 2);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    c.budget -= 9;
                    li(c, a0, reg(c, v0) + 276u); CALL(0x0028A510u, 0x003336C0u);
                    c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
                    c.budget -= 3;
                    if (c.r[a0].d[0] != 0ull) {
                        li(c, t9, ld32((reg(c, a0) + luchador::tabla_virtual)));
                        li(c, t9, ld32((reg(c, t9) + 92u)));
                        c.budget -= 4;
                        VCALL(0x003336DCu);
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            li(c, v1, reg(c, s1) + 1u);
                            c.r[s1].d[0] = c.r[v1].d[0] & 65535ull;
                            c.budget -= 3;
                        }
                    }
                    li(c, s0, reg(c, s0) + 1u);
                    c.r[v1].d[0] = c.r[s0].sd[0] < 16ll ? 1ull : 0ull;
                    c.budget -= 4;
                    again = c.r[v1].d[0] != 0ull;
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0033369Cu | kUnwind; return true; } }
                } while (again); }
                c.r[a1].d[0] = ld16((reg(c, s2) + 20u));
                c.r[a0].d[0] = c.r[s1].d[0] & 65535ull;
                c.r[v1].d[0] = ld16((reg(c, s2) + 22u));
                li(c, a0, reg(c, a1) - reg(c, a0));
                c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
                li(c, v1, reg(c, v1) + reg(c, a0));
                st16((reg(c, s2) + 22u), static_cast<std::uint16_t>(reg(c, v1)));
                c.budget -= 9;
                st16((reg(c, s2) + 20u), static_cast<std::uint16_t>(0u));
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00333670u | kUnwind; return true; }
            }
            c.r[v1].d[0] = ld16((reg(c, s2) + 14u));
            li(c, v1, reg(c, v1) + 1u);
            c.budget -= 4;
            st16((reg(c, s2) + 14u), static_cast<std::uint16_t>(reg(c, v1)));
        }
    } else {
        li(c, v1, ld32((reg(c, gp) - 28968u)));
        li(c, a0, 0u + 1u);
        st8((reg(c, v1) + combate::saltar_entrada), static_cast<std::uint8_t>(reg(c, a0)));
        c.budget -= 3;
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
}

// FUN_00388AB0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 28A510; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00388AB0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    li(c, v1, 0u + 2u);
    st64((sp0 + 64u), c.r[ra].d[0]);
    c.r[a2].d[0] = 0ull + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0), c.f[20]);
    c.r[a0].d[0] = ld16((reg(c, a0)));
    c.budget -= 12;
    { const bool t = c.r[a0].d[0] == c.r[v1].d[0]; c.f[20] = c.f[12];
        if (!t) {
            li(c, a1, 0u + 1u);
            c.budget -= 3;
            if (c.r[a0].d[0] != c.r[a1].d[0]) {
                c.budget -= 2;
            } else {
                li(c, a0, ld32((reg(c, gp) - 28968u)));
                c.f[0] = 0u;
                ld128((reg(c, s1) + 16u) & ~15u, c.r[v1]);
                st128((reg(c, a0) + combate::camara_pelea + camara_pelea::ojo) & ~15u, c.r[v1]);
                ld128((reg(c, s1) + 32u) & ~15u, c.r[v1]);
                st128((reg(c, a0) + combate::camara_pelea + camara_pelea::objetivo) & ~15u, c.r[v1]);
                c.f[1] = ld32((reg(c, s1) + 52u));
                c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[20]);
                fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
                c.budget -= 11;
                { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s1) + 52u), c.f[1]);
                    if (!t) {
                        c.r[a1].d[0] = 0ull + 0ull;
                        c.budget -= 1;
                    }
                }
                c.budget -= 2;
                c.r[a2].d[0] = c.r[a1].d[0] & 255ull;
            }
        } else {
            li(c, v0, ld32((reg(c, gp) - 28968u)));
            c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            c.r[a1].d[0] = ld16((reg(c, s1) + 48u));
            c.budget -= 5;
            li(c, a0, reg(c, v0) + 408u); CALL(0x0028A510u, 0x00388B40u);
            c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 3;
            if (c.r[s2].d[0] != 0ull) {
                li(c, t9, ld32((reg(c, s2) + luchador::tabla_virtual)));
                li(c, t9, ld32((reg(c, t9) + 92u)));
                c.budget -= 4;
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x00388B5Cu);
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    li(c, t9, ld32((reg(c, s2) + luchador::tabla_virtual)));
                    li(c, a0, sp0 + 80u);
                    li(c, t9, ld32((reg(c, t9) + 60u)));
                    c.budget -= 5;
                    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x00388B78u);
                    li(c, v1, sp0 + 80u);
                    li(c, a0, ld32((reg(c, gp) - 28968u)));
                    ld128((reg(c, v1) + 48u) & ~15u, c.r[a1]);
                    c.f[1] = 0u;
                    ld128((reg(c, s1) + 16u) & ~15u, c.r[v1]);
                    st128((reg(c, a0) + combate::camara_pelea + camara_pelea::ojo) & ~15u, c.r[v1]);
                    st128((reg(c, a0) + combate::camara_pelea + camara_pelea::objetivo) & ~15u, c.r[a1]);
                    c.f[0] = ld32((reg(c, s1) + 52u));
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
                    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
                    c.budget -= 12;
                    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s1) + 52u), c.f[0]);
                        if (!t) {
                            c.r[s0].d[0] = 0ull + 0ull;
                            c.budget -= 1;
                        }
                    }
                }
            }
            c.r[a2].d[0] = c.r[s0].d[0] & 255ull;
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    if (c.r[a2].d[0] != 0ull) {
        st16((reg(c, s1)), static_cast<std::uint16_t>(0u));
        li(c, v1, ld32((reg(c, gp) - 28968u)));
        c.budget -= 4;
        st8((reg(c, v1) + 832u), static_cast<std::uint8_t>(0u));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00388BB8u | kUnwind; return true; }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 160u);  c.pc = to; return true; }
}

// FUN_00388BF0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_00388BF0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    ld128((reg(c, a1)) & ~15u, c.r[v1]);
    li(c, a3, 0u + 2u);
    st16((reg(c, a0)), static_cast<std::uint16_t>(reg(c, a3)));
    st32((reg(c, a0) + 52u), c.f[12]);
    st128((reg(c, a0) + 16u) & ~15u, c.r[v1]);
    li(c, a1, 0u + 1u);
    st16((reg(c, a0) + 48u), static_cast<std::uint16_t>(reg(c, a2)));
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    c.budget -= 10;
    { const std::uint32_t to = reg(c, ra); st8((reg(c, v1) + 832u), static_cast<std::uint8_t>(reg(c, a1)));  c.pc = to; return true; }
}

// FUN_00388C20: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 2897B0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00388C20(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 16u); sp0 = reg(c, sp);
    ld128((reg(c, a1)) & ~15u, c.r[v1]);
    ld128((reg(c, a2)) & ~15u, c.r[v0]);
    st64((sp0), c.r[ra].d[0]);
    li(c, a1, 0u + 1u);
    st16((reg(c, a0)), static_cast<std::uint16_t>(reg(c, a1)));
    st32((reg(c, a0) + 52u), c.f[12]);
    st128((reg(c, a0) + 16u) & ~15u, c.r[v1]);
    st128((reg(c, a0) + 32u) & ~15u, c.r[v0]);
    li(c, a1, ld32((reg(c, gp) - 28968u)));
    ld128((reg(c, a0) + 16u) & ~15u, c.r[v0]);
    li(c, v1, reg(c, a1) + combate::camara_pelea);
    st128((reg(c, a1) + combate::camara_pelea + camara_pelea::ojo) & ~15u, c.r[v0]);
    ld128((reg(c, a0) + 32u) & ~15u, c.r[v0]);
    st128((reg(c, a1) + combate::camara_pelea + camara_pelea::objetivo) & ~15u, c.r[v0]);
    c.budget -= 17;
    c.r[a0].d[0] = c.r[v1].d[0] + 0ull; CALL(0x002897B0u, 0x00388C64u);
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    li(c, a0, 0u + 1u);
    st8((reg(c, v1) + 832u), static_cast<std::uint8_t>(reg(c, a0)));
    c.r[ra].d[0] = ld64((sp0));
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 16u);  c.pc = to; return true; }
}

// FUN_00388DE0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 28A510, 33EF60, 389010, 389120, 3892D0. Evidencia: traduccion. Confianza: baja.
bool vec_func_00388DE0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 144u); sp0 = reg(c, sp);
    st64((sp0 + 112u), c.r[ra].d[0]);
    st128((sp0 + 96u) & ~15u, c.r[s6]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.budget -= 11;
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull; CALL(0x003892D0u, 0x00388E0Cu);
    c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[a1].d[0] = 0ull + 0ull;
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    c.budget -= 5;
    li(c, a0, reg(c, v0) + combate::equipos); CALL(0x0028A510u, 0x00388E20u);
    li(c, v1, ld32((reg(c, v0) + luchador::puntero_nodo)));
    c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    li(c, a2, sp0 + 128u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 128u), 0u);
    st32((sp0 + 140u), reg(c, v0));
    st32((sp0 + 132u), 0u);
    st32((sp0 + 136u), 0u);
    ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
    c.budget -= 12;
    st128((sp0 + 128u) & ~15u, c.r[v0]); CALL(0x00389120u, 0x00388E50u);
    c.r[v0].sd[0] = sx(0x3F330000u);
    c.r[a1].d[0] = ld16((reg(c, s0)));
    c.r[v0].d[0] = c.r[v0].d[0] | 13107ull;
    c.r[a2].d[0] = ld16((reg(c, s0) + 2u));
    c.f[1] = reg(c, v0);
    c.r[v0].sd[0] = sx(0x4F000000u);
    c.f[0] = reg(c, v0);
    li(c, v0, reg(c, a2) - reg(c, a1));
    c.f[2] = reg(c, v0);
    c.f[2] = fp::cvt_s_w(c.f[2]);
    c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[2]);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 15;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[1]);
        li(c, v1, c.f[0]);
        c.budget -= 4;
        c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.r[v0].sd[0] = sx(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
        c.budget -= 7;
    }
    c.r[s1].d[0] = c.r[v1].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[a1].d[0] & 65535ull;
    li(c, v0, reg(c, v0) + reg(c, s1));
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    li(c, v0, reg(c, a2) - reg(c, v0));
    c.budget -= 7;
    c.r[s6].d[0] = c.r[v0].d[0] & 65535ull; CALL(0x00389010u, 0x00388ED4u);
    c.r[s3].d[0] = c.r[s1].d[0] & 65535ull;
    c.r[s5].d[0] = 0ull + 0ull;
    c.r[s4].d[0] = 0ull + 0ull;
    c.budget -= 3;
    { bool again;
    do {
        c.r[v1].d[0] = c.r[s5].d[0] & 65535ull;
        c.r[at].d[0] = c.r[v1].sd[0] < c.r[s3].sd[0] ? 1ull : 0ull;
        c.budget -= 4;
        if (c.r[at].d[0] != 0ull) {
            c.r[a0].d[0] = c.r[s4].d[0] & 65535ull;
            li(c, v1, reg(c, a0) << 1);
            li(c, v1, reg(c, v1) + reg(c, a0));
            li(c, v1, reg(c, v1) << 4);
            li(c, a1, reg(c, s0) + reg(c, v1));
            c.r[v1].d[0] = ld8((reg(c, a1) + 52u));
            c.budget -= 8;
            { const bool t = c.r[v1].d[0] != 0ull; li(c, s2, reg(c, a1) + 52u);
                if (!t) {
                    li(c, a0, ld32((reg(c, a1) + 16u)));
                    c.budget -= 3;
                    if (c.r[a0].d[0] != 0ull) {
                        li(c, s1, reg(c, a1) + 16u);
                        c.budget -= 3;
                        li(c, a1, 0u + 1u); CALL(0x0033EF60u, 0x00388F28u);
                        li(c, a0, 0u + 1u);
                        li(c, v1, reg(c, s5) + 1u);
                        st8((reg(c, s2)), static_cast<std::uint8_t>(reg(c, a0)));
                        c.r[s5].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, v1, ld32((reg(c, s1))));
                        st8((reg(c, v1) + 65u), static_cast<std::uint8_t>(reg(c, a0)));
                        li(c, v1, ld32((reg(c, s1))));
                        st8((reg(c, v1) + 66u), static_cast<std::uint8_t>(0u));
                        c.budget -= 8;
                    }
                }
            }
        }
        li(c, v1, reg(c, s4) + 1u);
        c.r[s4].d[0] = c.r[v1].d[0] & 65535ull;
        c.r[v1].d[0] = c.r[s4].sd[0] < 16ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v1].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00388EE0u | kUnwind; return true; } }
    } while (again); }
    c.r[s2].d[0] = c.r[s6].d[0] & 65535ull;
    c.r[s5].d[0] = 0ull + 0ull;
    c.r[s4].d[0] = 0ull + 0ull;
    c.budget -= 3;
    { bool again;
    do {
        c.r[v1].d[0] = c.r[s5].d[0] & 65535ull;
        c.r[at].d[0] = c.r[v1].sd[0] < c.r[s2].sd[0] ? 1ull : 0ull;
        c.budget -= 4;
        if (c.r[at].d[0] != 0ull) {
            c.r[a0].d[0] = c.r[s4].d[0] & 65535ull;
            li(c, v1, reg(c, a0) << 1);
            li(c, v1, reg(c, v1) + reg(c, a0));
            li(c, v1, reg(c, v1) << 4);
            li(c, a1, reg(c, s0) + reg(c, v1));
            c.r[v1].d[0] = ld8((reg(c, a1) + 52u));
            c.budget -= 8;
            { const bool t = c.r[v1].d[0] != 0ull; li(c, s1, reg(c, a1) + 52u);
                if (!t) {
                    li(c, a0, ld32((reg(c, a1) + 16u)));
                    c.budget -= 3;
                    if (c.r[a0].d[0] != 0ull) {
                        li(c, s3, reg(c, a1) + 16u);
                        c.budget -= 3;
                        c.r[a1].d[0] = 0ull + 0ull; CALL(0x0033EF60u, 0x00388FB0u);
                        li(c, a0, 0u + 1u);
                        li(c, v1, reg(c, s5) + 1u);
                        st8((reg(c, s1)), static_cast<std::uint8_t>(reg(c, a0)));
                        c.r[s5].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, v1, ld32((reg(c, s3))));
                        st8((reg(c, v1) + 65u), static_cast<std::uint8_t>(reg(c, a0)));
                        li(c, v1, ld32((reg(c, s3))));
                        st8((reg(c, v1) + 66u), static_cast<std::uint8_t>(0u));
                        c.budget -= 8;
                    }
                }
            }
        }
        li(c, v1, reg(c, s4) + 1u);
        c.r[s4].d[0] = c.r[v1].d[0] & 65535ull;
        c.r[v1].d[0] = c.r[s4].sd[0] < 16ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v1].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00388F68u | kUnwind; return true; } }
    } while (again); }
    c.r[ra].d[0] = ld64((sp0 + 112u));
    ld128((sp0 + 96u) & ~15u, c.r[s6]);
    ld128((sp0 + 80u) & ~15u, c.r[s5]);
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 10;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
}

// FUN_00389120: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_00389120(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    c.r[t3].d[0] = c.r[a1].d[0] & 65535ull;
    c.r[v1].d[0] = c.r[t3].sd[0] < 2ll ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull; st128((sp0) & ~15u, c.r[s0]);
        if (!t) {
            c.r[at].d[0] = 0ll < c.r[t3].sd[0] ? 1ull : 0ull;
            c.budget -= 3;
            { const bool t = c.r[at].d[0] == 0ull; c.r[t4].d[0] = 0ull + 0ull;
                if (!t) {
                    c.f[5] = ld32((reg(c, a2) + 8u));
                    li(c, t2, sp0 + 68u);
                    c.f[3] = ld32((reg(c, a2) + 4u));
                    li(c, t1, sp0 + 72u);
                    c.f[1] = ld32((reg(c, a2)));
                    li(c, t0, sp0 + 76u);
                    c.r[a1].sd[0] = sx(0x3F800000u);
                    c.budget -= 7;
                    { bool again;
                    do {
                        c.r[a3].d[0] = c.r[t4].d[0] & 65535ull;
                        li(c, v1, reg(c, t4) + 1u);
                        li(c, a2, reg(c, a3) << 1);
                        c.r[t4].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, a2, reg(c, a2) + reg(c, a3));
                        c.r[v1].d[0] = c.r[t4].sd[0] < c.r[t3].sd[0] ? 1ull : 0ull;
                        li(c, a2, reg(c, a2) << 4);
                        st32((reg(c, t0)), reg(c, a1));
                        li(c, a2, reg(c, a0) + reg(c, a2));
                        c.f[2] = ld32((reg(c, a2) + 36u));
                        c.f[0] = ld32((reg(c, a2) + 32u));
                        c.f[4] = ld32((reg(c, a2) + 40u));
                        c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
                        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                        c.f[4] = fp::ee::sub(c.fcr31, c.f[4], c.f[5]);
                        c.facc = fp::ee::mul(c.fcr31, c.f[2], c.f[2]);
                        st32((sp0 + 64u), c.f[0]);
                        c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[0]);
                        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[4]);
                        st32((reg(c, t2)), c.f[2]);
                        st32((reg(c, t1)), c.f[4]);
                        c.budget -= 23;
                        again = c.r[v1].d[0] != 0ull; st32((reg(c, a2) + 48u), c.f[0]);
                        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0038915Cu | kUnwind; return true; } }
                    } while (again); }
                }
            }
            li(c, t3, reg(c, t3) - 1u);
            li(c, t2, sp0 + 32u);
            li(c, t1, sp0 + 36u);
            li(c, t0, sp0 + 40u);
            li(c, a3, sp0 + 44u);
            li(c, a2, sp0 + 48u);
            li(c, a1, sp0 + 52u);
            li(c, t9, 0u + 1u);
            c.r[t7].sd[0] = sx(0x3F800000u);
            c.budget -= 9;
L_003891DC:;
            for (;;) {
                c.r[at].d[0] = 0ll < c.r[t3].sd[0] ? 1ull : 0ull;
                c.budget -= 3;
                { const bool t = c.r[at].d[0] == 0ull; c.r[t4].d[0] = 0ull + 0ull;
                    if (!t) {
                        { bool again;
                        do {
                            c.r[t6].d[0] = c.r[t4].d[0] & 65535ull;
                            li(c, v1, reg(c, t6) << 1);
                            li(c, t5, reg(c, t6) + 1u);
                            li(c, t6, reg(c, v1) + reg(c, t6));
                            li(c, v1, reg(c, t5) << 1);
                            li(c, v1, reg(c, v1) + reg(c, t5));
                            li(c, t5, reg(c, t6) << 4);
                            li(c, v1, reg(c, v1) << 4);
                            li(c, t6, reg(c, a0) + reg(c, t5));
                            li(c, t5, reg(c, a0) + reg(c, v1));
                            c.f[1] = ld32((reg(c, t6) + 48u));
                            li(c, s0, reg(c, t5) + 16u);
                            c.f[0] = ld32((reg(c, t5) + 48u));
                            li(c, v1, reg(c, t6) + 16u);
                            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
                            c.budget -= 17;
                            { const bool t = !(c.fcr31 & kFpuCondition); c.r[t5].d[0] = c.r[t9].d[0] + 0ull;
                                if (!t) {
                                    c.r[t5].d[0] = 0ull + 0ull;
                                    c.budget -= 1;
                                }
                            }
                            c.r[t5].d[0] = c.r[t5].d[0] ^ 1ull;
                            c.budget -= 3;
                            if (c.r[t5].d[0] == 0ull) {
                                c.f[1] = ld32((reg(c, s0) + 32u));
                                li(c, t8, ld32((reg(c, s0))));
                                c.r[t5].d[0] = ld8((reg(c, s0) + 36u));
                                ld128((reg(c, s0) + 16u) & ~15u, c.r[t6]);
                                li(c, t4, ld32((reg(c, v1))));
                                st32((reg(c, t2)), 0u);
                                st32((reg(c, t1)), 0u);
                                st32((reg(c, t0)), 0u);
                                st32((reg(c, a2)), c.f[1]);
                                st8((reg(c, a1)), static_cast<std::uint8_t>(reg(c, t5)));
                                st32((reg(c, a3)), reg(c, t7));
                                st32((reg(c, s0)), reg(c, t4));
                                ld128((reg(c, v1) + 16u) & ~15u, c.r[t5]);
                                c.r[t4].d[0] = ld8((reg(c, a1)));
                                st32((sp0 + 16u), reg(c, t8));
                                st128((reg(c, t2)) & ~15u, c.r[t6]);
                                st128((reg(c, s0) + 16u) & ~15u, c.r[t5]);
                                c.f[0] = ld32((reg(c, v1) + 32u));
                                st32((reg(c, s0) + 32u), c.f[0]);
                                c.r[t5].d[0] = ld8((reg(c, v1) + 36u));
                                st8((reg(c, s0) + 36u), static_cast<std::uint8_t>(reg(c, t5)));
                                st32((reg(c, v1)), reg(c, t8));
                                st128((reg(c, v1) + 16u) & ~15u, c.r[t6]);
                                st32((reg(c, v1) + 32u), c.f[1]);
                                c.budget -= 26;
                                { const bool t = 0ull == 0ull; st8((reg(c, v1) + 36u), static_cast<std::uint8_t>(reg(c, t4)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003891DCu | kUnwind; return true; } goto L_003891DC; } }
                            }
                            li(c, v1, reg(c, t4) + 1u);
                            c.r[t4].d[0] = c.r[v1].d[0] & 65535ull;
                            c.r[v1].d[0] = c.r[t4].sd[0] < c.r[t3].sd[0] ? 1ull : 0ull;
                            c.budget -= 5;
                            again = c.r[v1].d[0] != 0ull;
                            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003891E8u | kUnwind; return true; } }
                        } while (again); }
                        c.budget -= 1;
                    }
                }
                break;
            }
        }
    }
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
}

// FUN_003892D0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 28A510, 2B15F0; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_003892D0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
    st64((sp0 + 80u), c.r[ra].d[0]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[a0].d[0] = 0ull + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.budget -= 9;
    { bool again;
    do {
        c.r[v1].d[0] = c.r[a0].d[0] & 65535ull;
        li(c, v0, reg(c, a0) + 8u);
        c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
        li(c, v0, reg(c, v1) << 1);
        li(c, v1, reg(c, v0) + reg(c, v1));
        li(c, v1, reg(c, v1) << 4);
        c.r[v0].d[0] = c.r[a0].sd[0] < 16ll ? 1ull : 0ull;
        li(c, v1, reg(c, s4) + reg(c, v1));
        st32((reg(c, v1) + 16u), 0u);
        st32((reg(c, v1) + 64u), 0u);
        st32((reg(c, v1) + 112u), 0u);
        st32((reg(c, v1) + 160u), 0u);
        st32((reg(c, v1) + 208u), 0u);
        st32((reg(c, v1) + 256u), 0u);
        st32((reg(c, v1) + 304u), 0u);
        c.budget -= 17;
        again = c.r[v0].d[0] != 0ull; st32((reg(c, v1) + 352u), 0u);
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003892F4u | kUnwind; return true; } }
    } while (again); }
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    c.r[s3].d[0] = 0ull + 0ull;
    c.r[s2].d[0] = 0ull + 0ull;
    li(c, s1, reg(c, v0) + 408u);
    c.budget -= 4;
    { bool again;
    do {
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
        c.budget -= 3;
        c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0028A510u, 0x00389354u);
        c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 3;
        if (c.r[s0].d[0] != 0ull) {
            li(c, t9, ld32((reg(c, s0) + 12u)));
            li(c, t9, ld32((reg(c, t9) + 92u)));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x00389370u);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                li(c, a0, ld32((reg(c, s0) + 16620u)));
                c.budget -= 3;
                if (c.r[a0].d[0] != 0ull) {
                    li(c, t9, ld32((reg(c, a0) + 56u)));
                    li(c, t9, ld32((reg(c, t9) + 200u)));
                    c.budget -= 4;
                    VCALL(0x00389394u);
                    c.budget -= 2;
                    if (c.r[v0].d[0] != 0ull) {
                        c.r[a0].d[0] = c.r[s3].d[0] & 65535ull;
                        li(c, v1, reg(c, s3) + 1u);
                        c.r[s3].d[0] = c.r[v1].d[0] & 65535ull;
                        li(c, v1, reg(c, a0) << 1);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, v1, reg(c, v1) << 4);
                        li(c, v1, reg(c, s4) + reg(c, v1));
                        st32((reg(c, v1) + 16u), reg(c, v0));
                        li(c, a0, ld32((reg(c, v1) + 16u)));
                        c.budget -= 11;
                        li(c, s0, reg(c, v1) + 16u); CALL(0x002B15F0u, 0x003893C8u);
                        li(c, v0, ld32((reg(c, v0) + 80u)));
                        ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
                        st128((reg(c, s0) + 16u) & ~15u, c.r[v0]);
                        st8((reg(c, s0) + 36u), static_cast<std::uint8_t>(0u));
                        c.budget -= 4;
                    }
                }
            }
        }
        li(c, v0, reg(c, s2) + 1u);
        c.r[s2].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[s2].sd[0] < 16ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00389348u | kUnwind; return true; } }
    } while (again); }
    c.r[v0].d[0] = c.r[s3].d[0] + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 112u);  c.pc = to; return true; }
}

// FUN_00389410: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 28A510, 322CE0, 3239D0; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00389410(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 352u); sp0 = reg(c, sp);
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
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    li(c, s0, ld32((reg(c, v0) + combate::camara)));
    c.budget -= 16;
    li(c, a0, sp0 + 272u); CALL(0x00322CE0u, 0x00389450u);
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    li(c, a2, sp0 + 272u);
    ld128((reg(c, s0)) & ~15u, c.r[v1]);
    c.r[a1].d[0] = 0ull + 0ull;
    li(c, a0, reg(c, v0) + combate::equipos);
    st128((reg(c, a2)) & ~15u, c.r[v1]);
    ld128((reg(c, s0) + 16u) & ~15u, c.r[v0]);
    st128((reg(c, a2) + 16u) & ~15u, c.r[v0]);
    ld128((reg(c, s0) + 32u) & ~15u, c.r[v0]);
    st128((reg(c, a2) + 32u) & ~15u, c.r[v0]);
    ld128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
    c.budget -= 13;
    st128((reg(c, a2) + 48u) & ~15u, c.r[v0]); CALL(0x0028A510u, 0x00389484u);
    li(c, v1, ld32((reg(c, v0) + luchador::puntero_nodo)));
    li(c, a0, sp0 + 208u);
    li(c, a1, sp0 + 192u);
    li(c, a2, sp0 + 272u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 192u), 0u);
    st32((sp0 + 204u), reg(c, v0));
    st32((sp0 + 196u), 0u);
    st32((sp0 + 200u), 0u);
    ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
    c.budget -= 12;
    st128((sp0 + 192u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x003894B4u);
    ld128((sp0 + 208u) & ~15u, c.r[v1]);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 236u), reg(c, v0));
    c.r[s0].d[0] = 0ull + 0ull;
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    li(c, s6, sp0 + 260u);
    st32((sp0 + 224u), 0u);
    li(c, s7, sp0 + 264u);
    st32((sp0 + 228u), 0u);
    li(c, s8, sp0 + 268u);
    st32((sp0 + 232u), 0u);
    li(c, s3, sp0 + 244u);
    st128((sp0 + 224u) & ~15u, c.r[v1]);
    li(c, s2, sp0 + 248u);
    c.f[20] = ld32((sp0 + 232u));
    li(c, s1, sp0 + 252u);
    li(c, s4, reg(c, v0) + 408u);
    c.budget -= 17;
    { bool again;
    do {
        c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
        c.budget -= 3;
        c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0028A510u, 0x00389504u);
        c.r[s5].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 3;
        if (c.r[s5].d[0] != 0ull) {
            li(c, t9, ld32((reg(c, s5) + luchador::tabla_virtual)));
            li(c, t9, ld32((reg(c, t9) + 92u)));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s5].d[0] + 0ull; VCALL(0x00389520u);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                li(c, v1, ld32((reg(c, s5) + luchador::puntero_nodo)));
                c.r[v0].sd[0] = sx(0x3F800000u);
                li(c, a0, sp0 + 176u);
                li(c, a1, sp0 + 256u);
                li(c, a2, sp0 + 272u);
                st32((reg(c, s8)), reg(c, v0));
                st32((sp0 + 256u), 0u);
                st32((reg(c, s6)), 0u);
                st32((reg(c, s7)), 0u);
                ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
                c.budget -= 12;
                st128((sp0 + 256u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x00389558u);
                c.r[v0].sd[0] = sx(0x40800000u);
                c.r[v1].sd[0] = sx(0x3F800000u);
                c.f[0] = reg(c, v0);
                st32((sp0 + 240u), 0u);
                st32((reg(c, s3)), 0u);
                ld128((sp0 + 176u) & ~15u, c.r[v0]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[20], c.f[0]);
                st32((reg(c, s2)), 0u);
                st32((reg(c, s1)), reg(c, v1));
                st128((sp0 + 240u) & ~15u, c.r[v0]);
                c.f[1] = ld32((reg(c, s2)));
                fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                c.budget -= 14;
                { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((sp0 + 348u), reg(c, v1));
                    if (t) {
                        c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[20]);
                        c.r[v0].sd[0] = sx(0x3F000000u);
                        c.f[0] = reg(c, v0);
                        c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
                        c.budget -= 9;
                        { const bool t = 0ull == 0ull; st32((sp0 + 348u), c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00389590u | kUnwind; return true; } goto L_00389590; } }
                    }
                }
L_00389590:;
                c.r[v0].sd[0] = sx(0x3F800000u);
                c.f[1] = ld32((sp0 + 348u));
                c.f[0] = reg(c, v0);
                fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
                c.budget -= 7;
                if (!(c.fcr31 & kFpuCondition)) {
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; st32((sp0 + 348u), c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003895B0u | kUnwind; return true; } goto L_003895B0; } }
                }
                c.budget -= 1;
L_003895B0:;
                c.r[v0].sd[0] = sx(0x3ECC0000u);
                c.f[1] = ld32((sp0 + 348u));
                c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
                c.f[0] = reg(c, v0);
                fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                c.budget -= 8;
                if ((c.fcr31 & kFpuCondition) != 0) {
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; st32((sp0 + 348u), c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003895D0u | kUnwind; return true; } goto L_003895D0; } }
                }
L_003895D0:;
                li(c, t9, ld32((reg(c, s5) + 468u)));
                li(c, a0, reg(c, s5) + 192u);
                li(c, t9, ld32((reg(c, t9) + 212u)));
                c.budget -= 5;
                li(c, a1, sp0 + 348u); VCALL(0x003895E4u);
                c.budget -= 1;
            }
        }
        li(c, v1, reg(c, s0) + 1u);
        c.r[s0].d[0] = c.r[v1].d[0] & 65535ull;
        c.r[v1].d[0] = c.r[s0].sd[0] < 16ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v1].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003894F8u | kUnwind; return true; } }
    } while (again); }
    c.budget -= 2;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 352u);  c.pc = to; return true; }
}
