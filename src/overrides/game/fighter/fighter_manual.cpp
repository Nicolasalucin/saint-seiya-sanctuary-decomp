// Modulo fighter: funciones a mano. Lo incluye overrides_manual.cpp; rango de direcciones y evidencia en config/modules.csv.

// FUN_0028ABE0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323A50, 323DD0, 323F00. Evidencia: traduccion. Confianza: baja.
bool vec_func_0028ABE0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 320u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    li(c, a0, sp0 + 96u);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[a1].sd[0] = sx(0x3F800000u);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s2].d[0] = c.r[a2].d[0] + 0ull;
    ld128((reg(c, s3) + 512u) & ~15u, c.r[v1]);
    li(c, s1, reg(c, s3) + 64u);
    ld128((reg(c, s3) + 64u) & ~15u, c.r[v0]);
    st32((sp0 + 224u), 0u);
    st32((sp0 + 228u), 0u);
    st32((sp0 + 232u), 0u);
    st32((sp0 + 236u), reg(c, a1));
    st128((sp0 + 224u) & ~15u, c.r[v1]);
    st32((sp0 + 240u), 0u);
    c.f[4] = ld32((sp0 + 224u));
    st32((sp0 + 244u), 0u);
    c.f[2] = ld32((sp0 + 228u));
    st32((sp0 + 248u), 0u);
    c.f[0] = ld32((sp0 + 232u));
    st32((sp0 + 252u), reg(c, a1));
    st128((sp0 + 240u) & ~15u, c.r[v0]);
    c.f[5] = ld32((sp0 + 240u));
    st32((sp0 + 268u), reg(c, a1));
    c.f[3] = ld32((sp0 + 244u));
    st32((sp0 + 108u), reg(c, a1));
    c.f[1] = ld32((sp0 + 248u));
    st32((sp0 + 96u), 0u);
    st32((sp0 + 100u), 0u);
    st32((sp0 + 104u), 0u);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 256u), c.f[4]);
    st32((sp0 + 260u), c.f[2]);
    st32((sp0 + 264u), c.f[0]);
    ld128((sp0 + 256u) & ~15u, c.r[v0]);
    c.budget -= 43;
    st128((sp0 + 96u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x0028AC8Cu);
    ld128((sp0 + 96u) & ~15u, c.r[v0]);
    c.r[a1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 304u), 0u);
    li(c, a0, sp0 + 80u);
    st32((sp0 + 308u), 0u);
    li(c, s0, reg(c, s2) + 64u);
    st32((sp0 + 312u), 0u);
    st32((sp0 + 316u), reg(c, a1));
    st32((sp0 + 176u), 0u);
    st128((sp0 + 304u) & ~15u, c.r[v0]);
    ld128((reg(c, s2) + 512u) & ~15u, c.r[v1]);
    ld128((reg(c, s2) + 64u) & ~15u, c.r[v0]);
    st32((sp0 + 180u), 0u);
    st32((sp0 + 184u), 0u);
    st32((sp0 + 188u), reg(c, a1));
    st32((sp0 + 192u), 0u);
    st128((sp0 + 176u) & ~15u, c.r[v1]);
    st32((sp0 + 196u), 0u);
    c.f[4] = ld32((sp0 + 176u));
    st32((sp0 + 200u), 0u);
    c.f[2] = ld32((sp0 + 180u));
    st32((sp0 + 204u), reg(c, a1));
    c.f[0] = ld32((sp0 + 184u));
    st128((sp0 + 192u) & ~15u, c.r[v0]);
    c.f[5] = ld32((sp0 + 192u));
    st32((sp0 + 220u), reg(c, a1));
    c.f[3] = ld32((sp0 + 196u));
    st32((sp0 + 92u), reg(c, a1));
    c.f[1] = ld32((sp0 + 200u));
    st32((sp0 + 80u), 0u);
    st32((sp0 + 84u), 0u);
    st32((sp0 + 88u), 0u);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 208u), c.f[4]);
    st32((sp0 + 212u), c.f[2]);
    st32((sp0 + 216u), c.f[0]);
    ld128((sp0 + 208u) & ~15u, c.r[v0]);
    c.budget -= 41;
    st128((sp0 + 80u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x0028AD30u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 288u), 0u);
    st32((sp0 + 300u), reg(c, v0));
    li(c, a0, sp0 + 304u);
    ld128((sp0 + 80u) & ~15u, c.r[v0]);
    li(c, a1, sp0 + 288u);
    st32((sp0 + 292u), 0u);
    st32((sp0 + 296u), 0u);
    c.budget -= 10;
    st128((sp0 + 288u) & ~15u, c.r[v0]); CALL(0x00323DD0u, 0x0028AD58u);
    c.r[v1].sd[0] = sx(0x3F7D0000u);
    c.r[v1].d[0] = c.r[v1].d[0] | 28836ull;
    c.f[1] = reg(c, v1);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 7;
    if (!(!(c.fcr31 & kFpuCondition))) {
        c.r[v1].sd[0] = sx(0xBF7D0000u);
        c.r[v1].d[0] = c.r[v1].d[0] | 28836ull;
        c.f[1] = reg(c, v1);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 64u));
            ld128((sp0 + 48u) & ~15u, c.r[s3]);
            ld128((sp0 + 32u) & ~15u, c.r[s2]);
            ld128((sp0 + 16u) & ~15u, c.r[s1]);
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 6;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 320u);  c.pc = to; return true; }
        }
    }
    ld128((reg(c, s0)) & ~15u, c.r[a2]);
    c.r[a3].sd[0] = sx(0x3F800000u);
    ld128((reg(c, s1)) & ~15u, c.r[v1]);
    c.r[v0].sd[0] = sx(0x40000000u);
    st32((sp0 + 112u), 0u);
    c.f[12] = reg(c, v0);
    st32((sp0 + 116u), 0u);
    li(c, a0, sp0 + 160u);
    st32((sp0 + 120u), 0u);
    li(c, a1, sp0 + 144u);
    st32((sp0 + 124u), reg(c, a3));
    st128((sp0 + 112u) & ~15u, c.r[a2]);
    st32((sp0 + 128u), 0u);
    c.f[4] = ld32((sp0 + 112u));
    st32((sp0 + 132u), 0u);
    c.f[2] = ld32((sp0 + 116u));
    st32((sp0 + 136u), 0u);
    c.f[0] = ld32((sp0 + 120u));
    st32((sp0 + 140u), reg(c, a3));
    st128((sp0 + 128u) & ~15u, c.r[v1]);
    c.f[5] = ld32((sp0 + 128u));
    st32((sp0 + 156u), reg(c, a3));
    c.f[3] = ld32((sp0 + 132u));
    c.f[1] = ld32((sp0 + 136u));
    c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 144u), c.f[4]);
    st32((sp0 + 148u), c.f[2]);
    c.budget -= 31;
    st32((sp0 + 152u), c.f[0]); CALL(0x00323A50u, 0x0028AE14u);
    ld128((sp0 + 160u) & ~15u, c.r[v1]);
    st128((reg(c, s3) + 528u) & ~15u, c.r[v1]);
    c.budget -= 4;
    st128((reg(c, s2) + 528u) & ~15u, c.r[v1]);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0028AD90u | kUnwind; return true; }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 320u);  c.pc = to; return true; }
}

// FUN_0028AE40: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 145530, 1E4230, 1FD020, 1FD070, 1FD0B0, 1FD0E0, 28ABE0, 3239D0; 21 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0028AE40(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 560u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a2].d[0] + 0ull;
    li(c, t9, ld32((reg(c, a1) + 336u)));
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    li(c, t9, ld32((reg(c, t9) + 44u)));
    c.budget -= 14;
    c.r[s0].d[0] = 0ull + 0ull; VCALL(0x0028AE78u);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, v0, 0u + 4u);
    c.budget -= 4;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 0u + 3u);
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            li(c, v0, 0u + 2u);
            c.budget -= 3;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                li(c, a1, 0u + 1u);
                c.budget -= 3;
                if (c.r[v1].d[0] != c.r[a1].d[0]) {
                    c.budget -= 2;
                    if (c.r[v1].d[0] != 0ull) {
                        c.budget -= 2;
                        c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
                        c.r[ra].d[0] = ld64((sp0 + 64u));
                        ld128((sp0 + 48u) & ~15u, c.r[s3]);
                        ld128((sp0 + 32u) & ~15u, c.r[s2]);
                        ld128((sp0 + 16u) & ~15u, c.r[s1]);
                        ld128((sp0) & ~15u, c.r[s0]);
                        c.budget -= 7;
                        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 560u);  c.pc = to; return true; }
                    }
                    li(c, t9, ld32((reg(c, s2) + 336u)));
                    li(c, t9, ld32((reg(c, t9) + 32u)));
                    c.budget -= 4;
                    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x0028AECCu);
                    li(c, t9, ld32((reg(c, s1) + 336u)));
                    li(c, t9, ld32((reg(c, t9) + 52u)));
                    c.budget -= 4;
                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0028AEDCu);
                    li(c, t9, ld32((reg(c, s1) + 336u)));
                    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
                    c.r[v0].d[0] = c.r[v0].d[0] | 1ull;
                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                    li(c, t9, ld32((reg(c, t9) + 56u)));
                    c.budget -= 7;
                    c.r[a1].d[0] = c.r[v0].d[0] & 65535ull; VCALL(0x0028AEF8u);
                    c.budget -= 2;
                    c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                } else {
                    li(c, t9, ld32((reg(c, s1) + 336u)));
                    li(c, t9, ld32((reg(c, t9) + 44u)));
                    c.budget -= 4;
                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0028AF10u);
                    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
                    c.budget -= 3;
                    if (c.r[v0].sd[0] > 0) {
                        li(c, t9, ld32((reg(c, s2) + 336u)));
                        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                        li(c, t9, ld32((reg(c, t9) + 32u)));
                        c.budget -= 5;
                        li(c, a1, 0u + 1u); VCALL(0x0028AF30u);
                    }
                    li(c, t9, ld32((reg(c, s2) + 336u)));
                    li(c, t9, ld32((reg(c, t9) + 36u)));
                    c.budget -= 4;
                    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x0028AF40u);
                    c.budget -= 2;
                    if (c.r[v0].d[0] != 0ull) {
                        c.r[v0].sd[0] = sx(0x3F800000u);
                        st32((sp0 + 480u), 0u);
                        st32((sp0 + 492u), reg(c, v0));
                        li(c, a0, sp0 + 496u);
                        st32((sp0 + 484u), 0u);
                        li(c, a1, sp0 + 480u);
                        st32((sp0 + 488u), 0u);
                        ld128((reg(c, s2) + 528u) & ~15u, c.r[v0]);
                        c.budget -= 10;
                        st128((sp0 + 480u) & ~15u, c.r[v0]); CALL(0x001E4230u, 0x0028AF70u);
                        li(c, a0, sp0 + 336u);
                        c.budget -= 3;
                        li(c, a1, sp0 + 496u); CALL(0x00137CA0u, 0x0028AF7Cu);
                        c.budget -= 2;
                        li(c, a0, sp0 + 336u); CALL(0x00145530u, 0x0028AF84u);
                        c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
                        li(c, a0, sp0 + 240u);
                        c.budget -= 4;
                        li(c, a1, sp0 + 336u); CALL(0x001FD0E0u, 0x0028AF94u);
                        li(c, a0, sp0 + 304u);
                        li(c, a1, reg(c, s2) + 464u);
                        c.budget -= 4;
                        li(c, a2, sp0 + 240u); CALL(0x003239D0u, 0x0028AFA4u);
                        li(c, a0, sp0 + 320u);
                        c.budget -= 3;
                        li(c, a1, sp0 + 304u); CALL(0x001FD0B0u, 0x0028AFB0u);
                        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                        c.budget -= 3;
                        c.r[a1].d[0] = c.r[v0].d[0] + 0ull; CALL(0x001FD070u, 0x0028AFBCu);
                        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                        c.budget -= 3;
                        li(c, a1, sp0 + 336u); CALL(0x001FD020u, 0x0028AFC8u);
                    }
                    li(c, t9, ld32((reg(c, s1) + 336u)));
                    li(c, t9, ld32((reg(c, t9) + 52u)));
                    c.budget -= 4;
                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0028AFD8u);
                    li(c, t9, ld32((reg(c, s1) + 336u)));
                    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
                    c.r[v0].d[0] = c.r[v0].d[0] | 2ull;
                    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                    li(c, t9, ld32((reg(c, t9) + 56u)));
                    c.budget -= 7;
                    c.r[a1].d[0] = c.r[v0].d[0] & 65535ull; VCALL(0x0028AFF4u);
                    c.budget -= 2;
                }
            } else {
                li(c, t9, ld32((reg(c, s1) + 336u)));
                li(c, t9, ld32((reg(c, t9) + 44u)));
                c.budget -= 4;
                c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0028B00Cu);
                c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[v0].d[0] = c.r[v0].sd[0] < 2ll ? 1ull : 0ull;
                c.budget -= 4;
                if (c.r[v0].d[0] == 0ull) {
                    li(c, t9, ld32((reg(c, s2) + 336u)));
                    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                    li(c, t9, ld32((reg(c, t9) + 32u)));
                    c.budget -= 5;
                    li(c, a1, 0u + 1u); VCALL(0x0028B030u);
                }
                li(c, t9, ld32((reg(c, s1) + 336u)));
                li(c, t9, ld32((reg(c, t9) + 44u)));
                c.budget -= 4;
                c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0028B040u);
                c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
                li(c, v0, 0u + 2u);
                c.budget -= 4;
                if (c.r[v1].d[0] == c.r[v0].d[0]) {
                    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
                    c.budget -= 4;
                    c.r[a2].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0028ABE0u, 0x0028B060u);
                }
                li(c, t9, ld32((reg(c, s2) + 336u)));
                li(c, t9, ld32((reg(c, t9) + 36u)));
                c.budget -= 4;
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x0028B070u);
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    st32((sp0 + 400u), 0u);
                    st32((sp0 + 412u), reg(c, v0));
                    li(c, a0, sp0 + 416u);
                    st32((sp0 + 404u), 0u);
                    li(c, a1, sp0 + 400u);
                    st32((sp0 + 408u), 0u);
                    ld128((reg(c, s2) + 528u) & ~15u, c.r[v0]);
                    c.budget -= 10;
                    st128((sp0 + 400u) & ~15u, c.r[v0]); CALL(0x001E4230u, 0x0028B0A0u);
                    li(c, a0, sp0 + 176u);
                    c.budget -= 3;
                    li(c, a1, sp0 + 416u); CALL(0x00137CA0u, 0x0028B0ACu);
                    c.budget -= 2;
                    li(c, a0, sp0 + 176u); CALL(0x00145530u, 0x0028B0B4u);
                    c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
                    li(c, a0, sp0 + 80u);
                    c.budget -= 4;
                    li(c, a1, sp0 + 176u); CALL(0x001FD0E0u, 0x0028B0C4u);
                    li(c, a0, sp0 + 144u);
                    li(c, a1, reg(c, s2) + 464u);
                    c.budget -= 4;
                    li(c, a2, sp0 + 80u); CALL(0x003239D0u, 0x0028B0D4u);
                    li(c, a0, sp0 + 160u);
                    c.budget -= 3;
                    li(c, a1, sp0 + 144u); CALL(0x001FD0B0u, 0x0028B0E0u);
                    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                    c.budget -= 3;
                    c.r[a1].d[0] = c.r[v0].d[0] + 0ull; CALL(0x001FD070u, 0x0028B0ECu);
                    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                    c.budget -= 3;
                    li(c, a1, sp0 + 176u); CALL(0x001FD020u, 0x0028B0F8u);
                }
                li(c, t9, ld32((reg(c, s1) + 336u)));
                li(c, t9, ld32((reg(c, t9) + 52u)));
                c.budget -= 4;
                c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0028B108u);
                li(c, t9, ld32((reg(c, s1) + 336u)));
                c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[v0].d[0] = c.r[v0].d[0] | 4ull;
                c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                li(c, t9, ld32((reg(c, t9) + 56u)));
                c.budget -= 7;
                c.r[a1].d[0] = c.r[v0].d[0] & 65535ull; VCALL(0x0028B124u);
                c.budget -= 2;
            }
        } else {
            li(c, t9, ld32((reg(c, s1) + 336u)));
            li(c, t9, ld32((reg(c, t9) + 44u)));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0028B13Cu);
            c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = c.r[v0].sd[0] < 4ll ? 1ull : 0ull;
            c.budget -= 4;
            if (c.r[v0].d[0] == 0ull) {
                li(c, t9, ld32((reg(c, s2) + 336u)));
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                li(c, t9, ld32((reg(c, t9) + 32u)));
                c.budget -= 5;
                li(c, a1, 0u + 1u); VCALL(0x0028B160u);
                c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                c.budget -= 1;
            }
            li(c, t9, ld32((reg(c, s1) + 336u)));
            li(c, t9, ld32((reg(c, t9) + 52u)));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0028B174u);
            li(c, t9, ld32((reg(c, s1) + 336u)));
            c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = c.r[v0].d[0] | 8ull;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            li(c, t9, ld32((reg(c, t9) + 56u)));
            c.budget -= 7;
            c.r[a1].d[0] = c.r[v0].d[0] & 65535ull; VCALL(0x0028B190u);
            c.budget -= 2;
        }
    } else {
        li(c, t9, ld32((reg(c, s1) + 336u)));
        li(c, t9, ld32((reg(c, t9) + 52u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0028B1A8u);
        li(c, t9, ld32((reg(c, s1) + 336u)));
        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[v0].d[0] | 16ull;
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
        li(c, t9, ld32((reg(c, t9) + 56u)));
        c.budget -= 7;
        c.r[a1].d[0] = c.r[v0].d[0] & 65535ull; VCALL(0x0028B1C4u);
    }
    c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 1;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 560u);  c.pc = to; return true; }
}

// FUN_0028BF00: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 145500, 145530, 1467C0, 28C310, 322CE0; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0028BF00(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 352u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0), c.f[20]);
    li(c, t9, ld32((reg(c, a0) + 336u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 10;
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull; VCALL(0x0028BF28u);
    li(c, t9, ld32((reg(c, s1) + 336u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0028BF38u);
    li(c, t9, ld32((reg(c, s0) + 336u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0028BF48u);
    li(c, t9, ld32((reg(c, s0) + 336u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0028BF58u);
    c.f[20] = ld32((reg(c, s0) + 144u));
    c.budget -= 3;
    li(c, a0, sp0 + 144u); CALL(0x00322CE0u, 0x0028BF64u);
    ld128((reg(c, s0) + 16u) & ~15u, c.r[v0]);
    li(c, a1, sp0 + 144u);
    li(c, a0, sp0 + 64u);
    st128((reg(c, a1)) & ~15u, c.r[v0]);
    ld128((reg(c, s0) + 32u) & ~15u, c.r[v0]);
    st128((reg(c, a1) + 16u) & ~15u, c.r[v0]);
    ld128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, a1) + 32u) & ~15u, c.r[v0]);
    ld128((reg(c, s0) + 64u) & ~15u, c.r[v0]);
    c.budget -= 11;
    st128((reg(c, a1) + 48u) & ~15u, c.r[v0]); CALL(0x00137CA0u, 0x0028BF90u);
    c.budget -= 2;
    li(c, a0, sp0 + 64u); CALL(0x00145530u, 0x0028BF98u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00145500u, 0x0028BFA0u);
    li(c, a0, sp0 + 208u);
    c.budget -= 3;
    li(c, a1, sp0 + 64u); CALL(0x00137CA0u, 0x0028BFACu);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 272u), 0u);
    st32((sp0 + 276u), 0u);
    c.f[12] = c.f[20];
    st32((sp0 + 284u), reg(c, v0));
    li(c, a0, sp0 + 288u);
    st32((sp0 + 280u), 0u);
    c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
    ld128((reg(c, s0) + 64u) & ~15u, c.r[v0]);
    li(c, a2, sp0 + 272u);
    li(c, a3, sp0 + 208u);
    c.budget -= 13;
    st128((sp0 + 272u) & ~15u, c.r[v0]); CALL(0x0028C310u, 0x0028BFE0u);
    c.f[12] = ld32((reg(c, s1) + 144u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 288u);
    li(c, a1, sp0 + 128u);
    li(c, a2, reg(c, s1) + 528u);
    st32((sp0 + 140u), reg(c, v0));
    st32((sp0 + 128u), 0u);
    st32((sp0 + 132u), 0u);
    c.budget -= 8;
    st32((sp0 + 136u), 0u);
    ld128((reg(c, s1) + 64u) & ~15u, c.r[v0]);
    c.budget -= 4;
    st128((sp0 + 128u) & ~15u, c.r[v0]); CALL(0x001467C0u, 0x0028C010u);
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 352u);  c.pc = to; return true; }
}

// FUN_0028C0F0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 145500, 145530, 146E10, 28C310, 322CE0; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0028C0F0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 368u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0), c.f[20]);
    li(c, t9, ld32((reg(c, a0) + 336u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 10;
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull; VCALL(0x0028C118u);
    li(c, t9, ld32((reg(c, s1) + 336u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0028C128u);
    li(c, t9, ld32((reg(c, s0) + 336u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0028C138u);
    li(c, t9, ld32((reg(c, s0) + 336u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0028C148u);
    c.f[20] = ld32((reg(c, s0) + 144u));
    c.budget -= 3;
    li(c, a0, sp0 + 160u); CALL(0x00322CE0u, 0x0028C154u);
    ld128((reg(c, s0) + 16u) & ~15u, c.r[v0]);
    li(c, a1, sp0 + 160u);
    li(c, a0, sp0 + 64u);
    st128((reg(c, a1)) & ~15u, c.r[v0]);
    ld128((reg(c, s0) + 32u) & ~15u, c.r[v0]);
    st128((reg(c, a1) + 16u) & ~15u, c.r[v0]);
    ld128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, a1) + 32u) & ~15u, c.r[v0]);
    ld128((reg(c, s0) + 64u) & ~15u, c.r[v0]);
    c.budget -= 11;
    st128((reg(c, a1) + 48u) & ~15u, c.r[v0]); CALL(0x00137CA0u, 0x0028C180u);
    c.budget -= 2;
    li(c, a0, sp0 + 64u); CALL(0x00145530u, 0x0028C188u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00145500u, 0x0028C190u);
    li(c, a0, sp0 + 224u);
    c.budget -= 3;
    li(c, a1, sp0 + 64u); CALL(0x00137CA0u, 0x0028C19Cu);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 288u), 0u);
    st32((sp0 + 292u), 0u);
    c.f[12] = c.f[20];
    st32((sp0 + 300u), reg(c, v0));
    li(c, a0, sp0 + 304u);
    st32((sp0 + 296u), 0u);
    c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
    ld128((reg(c, s0) + 64u) & ~15u, c.r[v0]);
    li(c, a2, sp0 + 288u);
    li(c, a3, sp0 + 224u);
    c.budget -= 13;
    st128((sp0 + 288u) & ~15u, c.r[v0]); CALL(0x0028C310u, 0x0028C1D0u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 128u), 0u);
    st32((sp0 + 132u), 0u);
    li(c, a0, sp0 + 304u);
    st32((sp0 + 136u), 0u);
    li(c, a1, sp0 + 144u);
    st32((sp0 + 140u), reg(c, v1));
    li(c, a2, sp0 + 128u);
    ld128((reg(c, s1) + 64u) & ~15u, c.r[v0]);
    li(c, a3, reg(c, s1) + 528u);
    c.r[t0].d[0] = 0ull + 0ull;
    st128((sp0 + 128u) & ~15u, c.r[v0]);
    st32((sp0 + 156u), reg(c, v1));
    st32((sp0 + 144u), 0u);
    st32((sp0 + 148u), 0u);
    st32((sp0 + 152u), 0u);
    ld128((reg(c, s1) + 512u) & ~15u, c.r[v0]);
    c.budget -= 19;
    st128((sp0 + 144u) & ~15u, c.r[v0]); CALL(0x00146E10u, 0x0028C21Cu);
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        ld128((reg(c, s1) + 528u) & ~15u, c.r[v1]);
        c.budget -= 3;
        st128((reg(c, s0) + 528u) & ~15u, c.r[v1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0028C228u | kUnwind; return true; }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 368u);  c.pc = to; return true; }
}

// FUN_0028C310: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 147510, 3239D0. Evidencia: traduccion. Confianza: baja.
bool vec_func_0028C310(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 272u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st64((sp0 + 64u), c.r[ra].d[0]);
    li(c, a1, sp0 + 176u);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a3].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 4u), c.f[21]);
    c.r[s0].d[0] = c.r[a2].d[0] + 0ull;
    st32((sp0), c.f[20]);
    li(c, a0, sp0 + 192u);
    c.f[21] = c.f[12];
    st32((sp0 + 188u), reg(c, v0));
    c.f[20] = c.f[21] ^ fp::kSign;
    c.r[a2].d[0] = c.r[s2].d[0] + 0ull;
    st32((sp0 + 184u), 0u);
    st32((sp0 + 176u), c.f[20]);
    c.budget -= 21;
    st32((sp0 + 180u), c.f[20]); CALL(0x003239D0u, 0x0028C364u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 208u), 0u);
    st32((sp0 + 220u), reg(c, v0));
    c.f[5] = ld32((reg(c, s0) + 8u));
    st32((sp0 + 268u), reg(c, v0));
    c.f[3] = ld32((reg(c, s0) + 4u));
    st32((sp0 + 140u), reg(c, v0));
    c.f[1] = ld32((reg(c, s0)));
    ld128((sp0 + 192u) & ~15u, c.r[v0]);
    li(c, a0, sp0 + 144u);
    st32((sp0 + 212u), 0u);
    li(c, a1, sp0 + 128u);
    st32((sp0 + 216u), 0u);
    c.r[a2].d[0] = c.r[s2].d[0] + 0ull;
    st32((sp0 + 128u), c.f[21]);
    st32((sp0 + 136u), 0u);
    st32((sp0 + 132u), c.f[20]);
    st128((sp0 + 208u) & ~15u, c.r[v0]);
    c.f[4] = ld32((sp0 + 216u));
    c.f[2] = ld32((sp0 + 212u));
    c.f[0] = ld32((sp0 + 208u));
    c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 264u), c.f[4]);
    st32((sp0 + 260u), c.f[2]);
    c.budget -= 28;
    st32((sp0 + 256u), c.f[0]); CALL(0x003239D0u, 0x0028C3D4u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 160u), 0u);
    st32((sp0 + 172u), reg(c, v0));
    c.f[5] = ld32((reg(c, s0) + 8u));
    st32((sp0 + 252u), reg(c, v0));
    c.f[3] = ld32((reg(c, s0) + 4u));
    st32((sp0 + 92u), reg(c, v0));
    c.f[1] = ld32((reg(c, s0)));
    ld128((sp0 + 144u) & ~15u, c.r[v0]);
    c.r[a2].d[0] = c.r[s2].d[0] + 0ull;
    st32((sp0 + 164u), 0u);
    li(c, a0, sp0 + 96u);
    st32((sp0 + 168u), 0u);
    li(c, a1, sp0 + 80u);
    st32((sp0 + 80u), c.f[20]);
    st32((sp0 + 88u), 0u);
    st32((sp0 + 84u), c.f[21]);
    st128((sp0 + 160u) & ~15u, c.r[v0]);
    c.f[4] = ld32((sp0 + 168u));
    c.f[2] = ld32((sp0 + 164u));
    c.f[0] = ld32((sp0 + 160u));
    c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 248u), c.f[4]);
    st32((sp0 + 244u), c.f[2]);
    c.budget -= 28;
    st32((sp0 + 240u), c.f[0]); CALL(0x003239D0u, 0x0028C444u);
    ld128((sp0 + 96u) & ~15u, c.r[v0]);
    c.r[a0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 112u), 0u);
    c.f[5] = ld32((reg(c, s0) + 8u));
    st32((sp0 + 116u), 0u);
    c.f[3] = ld32((reg(c, s0) + 4u));
    st32((sp0 + 120u), 0u);
    c.f[1] = ld32((reg(c, s0)));
    st32((sp0 + 124u), reg(c, a0));
    li(c, a1, reg(c, s1) + 16u);
    li(c, v1, reg(c, s1) + 48u);
    st32((sp0 + 236u), reg(c, a0));
    st128((sp0 + 112u) & ~15u, c.r[v0]);
    c.r[at].d[0] = c.r[a1].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
    c.f[4] = ld32((sp0 + 120u));
    st32((reg(c, s1)), 0u);
    c.f[2] = ld32((sp0 + 116u));
    st32((reg(c, s1) + 4u), 0u);
    c.f[0] = ld32((sp0 + 112u));
    st32((reg(c, s1) + 8u), 0u);
    st32((reg(c, s1) + 12u), reg(c, a0));
    c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 232u), c.f[4]);
    st32((sp0 + 228u), c.f[2]);
    c.budget -= 28;
    { const bool t = c.r[at].d[0] == 0ull; st32((sp0 + 224u), c.f[0]);
        if (!t) {
            c.r[at].d[0] = c.r[a1].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
            c.budget -= 3;
            if (c.r[at].d[0] != 0ull) {
                { bool again;
                do {
                    st32((reg(c, a1)), 0u);
                    st32((reg(c, a1) + 4u), 0u);
                    st32((reg(c, a1) + 8u), 0u);
                    st32((reg(c, a1) + 12u), reg(c, a0));
                    li(c, a1, reg(c, a1) + 16u);
                    c.r[v0].d[0] = c.r[a1].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                    c.budget -= 8;
                    again = c.r[v0].d[0] != 0ull;
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0028C4C0u | kUnwind; return true; } }
                } while (again); }
            }
        }
    }
    st32((reg(c, s1) + 48u), 0u);
    st32((reg(c, s1) + 52u), 0u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((reg(c, s1) + 56u), 0u);
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    st32((reg(c, s1) + 60u), reg(c, v0));
    ld128((sp0 + 256u) & ~15u, c.r[a1]);
    ld128((sp0 + 240u) & ~15u, c.r[v1]);
    ld128((sp0 + 224u) & ~15u, c.r[v0]);
    st128((reg(c, s1)) & ~15u, c.r[a1]);
    st128((reg(c, s1) + 16u) & ~15u, c.r[v1]);
    c.budget -= 13;
    st128((reg(c, s1) + 32u) & ~15u, c.r[v0]); CALL(0x00147510u, 0x0028C514u);
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 8;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 272u);  c.pc = to; return true; }
}

// FUN_0028C540: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 147610; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0028C540(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 128u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    li(c, t9, ld32((reg(c, a0) + 336u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 9;
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull; VCALL(0x0028C564u);
    li(c, t9, ld32((reg(c, s1) + 336u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0028C574u);
    li(c, t9, ld32((reg(c, s0) + 336u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0028C584u);
    li(c, t9, ld32((reg(c, s0) + 336u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0028C594u);
    ld128((reg(c, s1) + 64u) & ~15u, c.r[a1]);
    li(c, v0, sp0 + 96u);
    ld128((reg(c, s1) + 512u) & ~15u, c.r[a0]);
    c.r[a2].sd[0] = sx(0x3F800000u);
    li(c, a3, reg(c, v0) + 16u);
    li(c, v1, sp0 + 128u);
    c.r[at].d[0] = c.r[a3].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
    st128((sp0 + 64u) & ~15u, c.r[a1]);
    st128((sp0 + 80u) & ~15u, c.r[a0]);
    st32((reg(c, v0)), 0u);
    st32((reg(c, v0) + 4u), 0u);
    st32((reg(c, v0) + 8u), 0u);
    c.budget -= 14;
    { const bool t = c.r[at].d[0] == 0ull; st32((reg(c, v0) + 12u), reg(c, a2));
        if (!t) {
            c.r[at].d[0] = c.r[a3].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
            c.budget -= 3;
            if (c.r[at].d[0] != 0ull) {
                { bool again;
                do {
                    st32((reg(c, a3)), 0u);
                    st32((reg(c, a3) + 4u), 0u);
                    st32((reg(c, a3) + 8u), 0u);
                    st32((reg(c, a3) + 12u), reg(c, a2));
                    li(c, a3, reg(c, a3) + 16u);
                    c.r[v0].d[0] = c.r[a3].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                    c.budget -= 8;
                    again = c.r[v0].d[0] != 0ull;
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0028C5D8u | kUnwind; return true; } }
                } while (again); }
            }
        }
    }
    ld128((sp0 + 80u) & ~15u, c.r[a3]);
    ld128((sp0 + 64u) & ~15u, c.r[v1]);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 96u);
    li(c, a1, sp0 + 48u);
    li(c, a2, reg(c, s1) + 528u);
    st128((sp0 + 96u) & ~15u, c.r[a3]);
    st128((sp0 + 112u) & ~15u, c.r[v1]);
    c.f[1] = ld32((reg(c, s0) + 144u));
    c.f[0] = ld32((reg(c, s1) + 144u));
    st32((sp0 + 60u), reg(c, v0));
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    st32((sp0 + 48u), 0u);
    st32((sp0 + 52u), 0u);
    st32((sp0 + 56u), 0u);
    ld128((reg(c, s0) + 64u) & ~15u, c.r[v0]);
    c.budget -= 18;
    st128((sp0 + 48u) & ~15u, c.r[v0]); CALL(0x00147610u, 0x0028C640u);
    ld128((reg(c, s1) + 528u) & ~15u, c.r[v1]);
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    st128((reg(c, s0) + 528u) & ~15u, c.r[v1]);
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 8;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
}

// FUN_0028C6C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 147610; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0028C6C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 128u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    li(c, t9, ld32((reg(c, a0) + 336u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 9;
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull; VCALL(0x0028C6E4u);
    li(c, t9, ld32((reg(c, s1) + 336u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0028C6F4u);
    li(c, t9, ld32((reg(c, s0) + 336u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0028C704u);
    li(c, t9, ld32((reg(c, s0) + 336u)));
    li(c, t9, ld32((reg(c, t9) + 16u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0028C714u);
    ld128((reg(c, s0) + 64u) & ~15u, c.r[a1]);
    li(c, v0, sp0 + 96u);
    ld128((reg(c, s0) + 512u) & ~15u, c.r[a0]);
    c.r[a2].sd[0] = sx(0x3F800000u);
    li(c, a3, reg(c, v0) + 16u);
    li(c, v1, sp0 + 128u);
    c.r[at].d[0] = c.r[a3].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
    st128((sp0 + 64u) & ~15u, c.r[a1]);
    st128((sp0 + 80u) & ~15u, c.r[a0]);
    st32((reg(c, v0)), 0u);
    st32((reg(c, v0) + 4u), 0u);
    st32((reg(c, v0) + 8u), 0u);
    c.budget -= 14;
    { const bool t = c.r[at].d[0] == 0ull; st32((reg(c, v0) + 12u), reg(c, a2));
        if (!t) {
            c.r[at].d[0] = c.r[a3].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
            c.budget -= 3;
            if (c.r[at].d[0] != 0ull) {
                { bool again;
                do {
                    st32((reg(c, a3)), 0u);
                    st32((reg(c, a3) + 4u), 0u);
                    st32((reg(c, a3) + 8u), 0u);
                    st32((reg(c, a3) + 12u), reg(c, a2));
                    li(c, a3, reg(c, a3) + 16u);
                    c.r[v0].d[0] = c.r[a3].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                    c.budget -= 8;
                    again = c.r[v0].d[0] != 0ull;
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0028C758u | kUnwind; return true; } }
                } while (again); }
            }
        }
    }
    ld128((sp0 + 80u) & ~15u, c.r[a3]);
    ld128((sp0 + 64u) & ~15u, c.r[v1]);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 96u);
    li(c, a1, sp0 + 48u);
    li(c, a2, reg(c, s1) + 528u);
    st128((sp0 + 96u) & ~15u, c.r[a3]);
    st128((sp0 + 112u) & ~15u, c.r[v1]);
    c.f[1] = ld32((reg(c, s0) + 144u));
    c.f[0] = ld32((reg(c, s1) + 144u));
    st32((sp0 + 60u), reg(c, v0));
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    st32((sp0 + 48u), 0u);
    st32((sp0 + 52u), 0u);
    st32((sp0 + 56u), 0u);
    ld128((reg(c, s1) + 64u) & ~15u, c.r[v0]);
    c.budget -= 18;
    st128((sp0 + 48u) & ~15u, c.r[v0]); CALL(0x00147610u, 0x0028C7C0u);
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
}

// FUN_0028C7E0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 16AE70, 28C6C0, 323A50; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0028C7E0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 144u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    li(c, t9, ld32((reg(c, a1) + 336u)));
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    li(c, t9, ld32((reg(c, t9) + 20u)));
    c.budget -= 11;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x0028C80Cu);
    c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    if (c.r[s1].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s0) + 336u)));
        li(c, t9, ld32((reg(c, t9) + 52u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0028C828u);
        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[v0].d[0] & 16ull;
        c.budget -= 4;
        if (c.r[v0].d[0] == 0ull) {
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 3;
            c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0016AE70u, 0x0028C844u);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                c.r[v0].sd[0] = sx(0x40000000u);
                c.r[a2].sd[0] = sx(0x3F800000u);
                c.f[12] = reg(c, v0);
                ld128((reg(c, s2) + 64u) & ~15u, c.r[v1]);
                st32((sp0 + 64u), 0u);
                li(c, a0, sp0 + 112u);
                ld128((reg(c, s0) + 64u) & ~15u, c.r[v0]);
                li(c, a1, sp0 + 96u);
                st32((sp0 + 68u), 0u);
                st32((sp0 + 72u), 0u);
                st32((sp0 + 76u), reg(c, a2));
                st128((sp0 + 64u) & ~15u, c.r[v1]);
                st32((sp0 + 80u), 0u);
                c.f[4] = ld32((sp0 + 64u));
                st32((sp0 + 84u), 0u);
                c.f[2] = ld32((sp0 + 68u));
                st32((sp0 + 88u), 0u);
                c.f[0] = ld32((sp0 + 72u));
                st32((sp0 + 92u), reg(c, a2));
                st128((sp0 + 80u) & ~15u, c.r[v0]);
                c.f[5] = ld32((sp0 + 80u));
                st32((sp0 + 108u), reg(c, a2));
                c.f[3] = ld32((sp0 + 84u));
                c.f[1] = ld32((sp0 + 88u));
                c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
                c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
                c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                st32((sp0 + 96u), c.f[4]);
                st32((sp0 + 100u), c.f[2]);
                c.budget -= 31;
                st32((sp0 + 104u), c.f[0]); CALL(0x00323A50u, 0x0028C8C8u);
                ld128((sp0 + 112u) & ~15u, c.r[v1]);
                li(c, v0, 0u + 1u);
                st128((reg(c, s0) + 528u) & ~15u, c.r[v1]);
                c.f[0] = ld32((reg(c, gp) - 30640u));
                c.budget -= 6;
                st32((reg(c, s0) + 540u), c.f[0]);
                c.r[ra].d[0] = ld64((sp0 + 48u));
                c.budget -= 1;
                ld128((sp0 + 32u) & ~15u, c.r[s2]);
                ld128((sp0 + 16u) & ~15u, c.r[s1]);
                ld128((sp0) & ~15u, c.r[s0]);
                c.budget -= 5;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
            }
        }
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
        c.budget -= 3;
        c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0028C6C0u, 0x0028C8ECu);
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 48u));
        ld128((sp0 + 32u) & ~15u, c.r[s2]);
        ld128((sp0 + 16u) & ~15u, c.r[s1]);
        ld128((sp0) & ~15u, c.r[s0]);
        c.budget -= 5;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
    }
    c.r[v0].d[0] = 0ull + 0ull;
    c.budget -= 1;
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.budget -= 1;
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
}

// FUN_0028C910: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 16AE70, 28C6C0, 323A50; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0028C910(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 144u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0] + 0ull;
    li(c, t9, ld32((reg(c, a1) + 336u)));
    li(c, t9, ld32((reg(c, t9) + 20u)));
    c.budget -= 11;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0028C93Cu);
    c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    if (c.r[s0].d[0] != 0ull) {
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
        c.budget -= 3;
        c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0016AE70u, 0x0028C954u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.budget -= 3;
            c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0028C6C0u, 0x0028C968u);
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 48u));
            ld128((sp0 + 32u) & ~15u, c.r[s2]);
            ld128((sp0 + 16u) & ~15u, c.r[s1]);
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 5;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
        }
        ld128((reg(c, s1) + 64u) & ~15u, c.r[a2]);
        c.r[a3].sd[0] = sx(0x3F800000u);
        ld128((reg(c, s2) + 64u) & ~15u, c.r[v1]);
        c.r[v0].sd[0] = sx(0x40000000u);
        st32((sp0 + 64u), 0u);
        c.f[12] = reg(c, v0);
        st32((sp0 + 68u), 0u);
        li(c, a0, sp0 + 112u);
        st32((sp0 + 72u), 0u);
        li(c, a1, sp0 + 96u);
        st32((sp0 + 76u), reg(c, a3));
        st128((sp0 + 64u) & ~15u, c.r[a2]);
        st32((sp0 + 80u), 0u);
        c.f[4] = ld32((sp0 + 64u));
        st32((sp0 + 84u), 0u);
        c.f[2] = ld32((sp0 + 68u));
        st32((sp0 + 88u), 0u);
        c.f[0] = ld32((sp0 + 72u));
        st32((sp0 + 92u), reg(c, a3));
        st128((sp0 + 80u) & ~15u, c.r[v1]);
        c.f[5] = ld32((sp0 + 80u));
        st32((sp0 + 108u), reg(c, a3));
        c.f[3] = ld32((sp0 + 84u));
        c.f[1] = ld32((sp0 + 88u));
        c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
        c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        st32((sp0 + 96u), c.f[4]);
        st32((sp0 + 100u), c.f[2]);
        c.budget -= 31;
        st32((sp0 + 104u), c.f[0]); CALL(0x00323A50u, 0x0028C9ECu);
        ld128((sp0 + 112u) & ~15u, c.r[v1]);
        li(c, v0, 0u + 1u);
        st128((reg(c, s0) + 528u) & ~15u, c.r[v1]);
        c.f[0] = ld32((reg(c, gp) - 30644u));
        c.budget -= 6;
        st32((reg(c, s0) + 540u), c.f[0]);
    } else {
        c.r[v0].d[0] = 0ull + 0ull;
        c.budget -= 1;
    }
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.budget -= 1;
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
}

// ---- bloque 11 ---------------------------------------------------------------------------------------------------------

// FUN_0028D450: toma la entrada que empieza en a0 + 6944 + 1680 * (u16 de a1) (la cuenta sale de la traduccion), guarda en +544
// un valor leido de FUN_0014F080, escala el Vec4 a3 por 0.5 con vec4_scale_00323B10, le suma el Vec3 de a2 y llama a FUN_0016AF20. Despues
// pone +480 = 1 y +484 = *(a0 + 6928). Evidencia: traduccion de 0x28D450. Confianza: baja.
bool object_setup_entry_with_offset(Cpu &c, std::uint32_t depth) {
    enter(c, 128, 64);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    li(c, v0, reg(c, v0) - 3088u);
    save(c, s3, 48);
    save(c, s2, 32);
    move(c, s3, a0);
    move(c, s2, a2);
    save(c, s1, 16);
    c.r[a2].d[0] = c.r[a1].d[0] & 65535ull;
    save(c, s0, 0);
    li(c, v1, reg(c, a2) << 1);
    li(c, a1, reg(c, a2) << 3);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, a1, reg(c, a1) - reg(c, a2));
    c.r[v1].d[0] = ld16(reg(c, v0));
    li(c, v0, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) << 2);
    li(c, a1, reg(c, a1) + reg(c, v0));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x003E0000u);
    li(c, a1, reg(c, a1) << 4);
    li(c, v0, reg(c, v0) - 96u);
    li(c, a1, reg(c, s3) + reg(c, a1));
    li(c, s0, reg(c, a1) + 6944u);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, a1, ld32(reg(c, v0)));
    c.budget -= 28;
    move(c, s1, a3);
    CALL(0x0014F080u, 0x0028D4C0u);
    st16(reg(c, s0) + 544u, static_cast<std::uint16_t>(reg(c, v0)));
    move(c, a1, s1);
    li(c, v0, 0x3F000000u);
    c.f[12] = reg(c, v0);
    c.budget -= 6;
    li(c, a0, reg(c, sp) + 80u);
    CALL(0x00323B10u, 0x0028D4D8u);
    const std::uint32_t t = reg(c, sp);
    li(c, v0, 0x3F800000u);
    st32(t + 112u, 0u);
    st32(t + 124u, reg(c, v0));
    c.f[5] = ld32(reg(c, s2) + 8u);
    st32(t + 108u, reg(c, v0));
    c.f[3] = ld32(reg(c, s2) + 4u);
    ld128((t + 80u) & ~15u, c.r[v0]);
    c.f[1] = ld32(reg(c, s2));
    st32(t + 116u, 0u);
    move(c, a0, s0);
    st32(t + 120u, 0u);
    li(c, a1, t + 112u);
    st128((t + 112u) & ~15u, c.r[v0]);
    c.f[4] = ld32(t + 120u);
    c.f[2] = ld32(t + 116u);
    c.f[0] = ld32(t + 112u);
    c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32(t + 104u, c.f[4]);
    st32(t + 100u, c.f[2]);
    st32(t + 96u, c.f[0]);
    ld128((t + 96u) & ~15u, c.r[v0]);
    c.budget -= 25;
    st128((reg(c, s0) + 464u) & ~15u, c.r[v0]);
    CALL(0x0016AF20u, 0x0028D53Cu);
    li(c, v1, 1u);
    st8(reg(c, s0) + 480u, static_cast<std::uint8_t>(reg(c, v1)));
    li(c, v1, ld32(reg(c, s3) + 6928u));
    st32(reg(c, s0) + 484u, reg(c, v1));
    restore_ra(c, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 11;
    return leave(c, 128);
}

// ---- bloque 50 ---------------------------------------------------------------------------------------------------------

// FUN_0028D570(a0, a1, a2): k = a1 & 0xFFFF, m = u16(a0+886); copia 16 bytes de *a2 a sp+160 y 16 bytes de la direccion 0x490000-7696 + 448*m + 32*k + 16 a sp+176;
// e = a0 + 6944 + 560*k. Si k es 13, 12, 11 o 10: arma sp+112 con (0, 0, 0, 1.0) pisado por 16 bytes de e, llama FUN_00323B10(sp+128, sp+112) con f12 = 0.5 y
// resta con la FPU (sp+160) - (sp+144), (sp+164) - (sp+148) y (sp+168) - (sp+152) dejando el resultado en sp+160, sp+164 y sp+168 (sp+144 = copia de sp+128).
// En todos los casos termina llamando FUN_0028D450(a0, a1, sp+160, sp+96) con sp+96 = (0, 0, 0, 1.0) pisado por 16 bytes de e. Sin valor de retorno propio.
// Evidencia: traduccion. Confianza: baja.
bool object_adjust_vec3_for_kind(Cpu &c, std::uint32_t depth) {
    enter(c, 192, 80);
    li(c, t2, 0x00490000u);
    li(c, t0, 0x3F800000u);
    save(c, s4, 64);
    li(c, t2, reg(c, t2) - 7696u);
    save(c, s3, 48);
    li(c, s4, reg(c, sp) + 164u);
    save(c, s2, 32);
    li(c, s3, reg(c, sp) + 168u);
    save(c, s1, 16);
    li(c, a3, reg(c, sp) + 176u);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a0);
    c.r[t4].d[0] = ld16(reg(c, a0) + 886u);
    move(c, s0, a1);
    c.r[v0].d[0] = c.r[s0].d[0] & 65535ull;
    ld128(reg(c, a2) & ~15u, c.r[a1]);
    li(c, t1, reg(c, v0) << 5);
    li(c, v1, 0u);
    li(c, t3, reg(c, t4) << 3);
    li(c, a0, reg(c, v0) << 3);
    li(c, t3, reg(c, t3) - reg(c, t4));
    st32(t + 160u, 0u);
    li(c, a2, reg(c, a0) - reg(c, v0));
    li(c, t3, reg(c, t3) << 6);
    li(c, t2, reg(c, t2) + reg(c, t3));
    st32(reg(c, s4), 0u);
    st32(reg(c, s3), 0u);
    li(c, t1, reg(c, t1) + reg(c, t2));
    st32(t + 172u, reg(c, t0));
    li(c, a0, 13u);
    st128((t + 160u) & ~15u, c.r[a1]);
    li(c, a1, reg(c, a2) << 2);
    st32(t + 188u, reg(c, t0));
    li(c, a1, reg(c, a2) + reg(c, a1));
    st32(reg(c, a3), 0u);
    li(c, a1, reg(c, a1) << 4);
    ld128((reg(c, t1) + 16u) & ~15u, c.r[a2]);
    li(c, a1, reg(c, s1) + reg(c, a1));
    st32(t + 180u, 0u);
    st32(t + 184u, 0u);
    li(c, s2, reg(c, a1) + 6944u);
    c.budget -= 45;
    st128(reg(c, a3) & ~15u, c.r[a2]);
    bool hit = c.r[v0].d[0] == c.r[a0].d[0];
    if (!hit) {
        li(c, a0, 12u);
        c.budget -= 3;
        hit = c.r[v0].d[0] == c.r[a0].d[0];
    }
    if (!hit) {
        li(c, a0, 11u);
        c.budget -= 3;
        hit = c.r[v0].d[0] == c.r[a0].d[0];
    }
    if (!hit) {
        li(c, a0, 10u);
        c.budget -= 3;
        hit = c.r[v0].d[0] == c.r[a0].d[0];
    }
    if (!hit) {
        c.budget -= 2;
    } else {
        li(c, v1, 1u);
        c.budget -= 1;
    }
    c.budget -= 2;
    if (c.r[v1].d[0] != 0ull) {
        li(c, v0, 0x3F800000u);
        st32(t + 112u, 0u);
        st32(t + 124u, reg(c, v0));
        li(c, a0, t + 128u);
        li(c, v0, 0x3F000000u);
        st32(t + 116u, 0u);
        c.f[12] = reg(c, v0);
        st32(t + 120u, 0u);
        li(c, a1, t + 112u);
        ld128(reg(c, s2) & ~15u, c.r[v0]);
        c.budget -= 12;
        st128((t + 112u) & ~15u, c.r[v0]);
        CALL(0x00323B10u, 0x0028D6C4u);
        li(c, v0, 0x3F800000u);
        st32(t + 144u, 0u);
        st32(t + 156u, reg(c, v0));
        c.f[3] = ld32(reg(c, s4));
        ld128((t + 128u) & ~15u, c.r[v0]);
        c.f[1] = ld32(reg(c, s3));
        st32(t + 148u, 0u);
        c.f[5] = ld32(t + 160u);
        st32(t + 152u, 0u);
        st128((t + 144u) & ~15u, c.r[v0]);
        c.f[4] = ld32(t + 144u);
        c.f[2] = ld32(t + 148u);
        c.f[0] = ld32(t + 152u);
        c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32(t + 160u, c.f[4]);
        st32(reg(c, s4), c.f[2]);
        c.budget -= 20;
        st32(reg(c, s3), c.f[0]);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0028D65Cu | kUnwind;
            return true;
        }
    }
    // 0x28D65C
    li(c, v0, 0x3F800000u);
    st32(t + 96u, 0u);
    st32(t + 108u, reg(c, v0));
    move(c, a0, s1);
    st32(t + 100u, 0u);
    move(c, a1, s0);
    st32(t + 104u, 0u);
    li(c, a2, t + 160u);
    ld128(reg(c, s2) & ~15u, c.r[v0]);
    li(c, a3, t + 96u);
    c.budget -= 12;
    st128((t + 96u) & ~15u, c.r[v0]);
    CALL(0x0028D450u, 0x0028D68Cu);
    c.budget -= 2;
    restore_ra(c, 80);
    restore(c, s4, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 7;
    return leave(c, 192);
}

// FUN_0028D730: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 28D450, 323B10. Evidencia: traduccion. Confianza: baja.
bool vec_func_0028D730(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 240u); sp0 = reg(c, sp);
    st64((sp0 + 80u), c.r[ra].d[0]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[v0].d[0] = c.r[s3].d[0] & 65535ull;
    st128((sp0) & ~15u, c.r[s0]);
    li(c, v1, reg(c, v0) << 5);
    c.r[a3].d[0] = ld16((reg(c, a0) + 886u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, s2, sp0 + 224u);
    li(c, s1, sp0 + 212u);
    li(c, s0, sp0 + 216u);
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    li(c, a2, reg(c, a3) << 3);
    c.r[a0].sd[0] = sx(0x00490000u);
    li(c, a2, reg(c, a2) - reg(c, a3));
    li(c, a0, reg(c, a0) - 7696u);
    li(c, a2, reg(c, a2) << 6);
    st32((sp0 + 220u), reg(c, v0));
    li(c, a0, reg(c, a0) + reg(c, a2));
    st32((sp0 + 236u), reg(c, v0));
    li(c, a2, reg(c, v1) + reg(c, a0));
    st32((sp0 + 208u), 0u);
    ld128((reg(c, a2)) & ~15u, c.r[v1]);
    li(c, a0, sp0 + 160u);
    ld128((reg(c, a2) + 16u) & ~15u, c.r[v0]);
    st32((reg(c, s1)), 0u);
    st32((reg(c, s0)), 0u);
    st32((reg(c, s2)), 0u);
    st32((sp0 + 228u), 0u);
    st32((sp0 + 232u), 0u);
    st128((sp0 + 208u) & ~15u, c.r[v1]);
    c.budget -= 38;
    st128((reg(c, s2)) & ~15u, c.r[v0]); CALL(0x00323B10u, 0x0028D7C8u);
    c.r[v0].sd[0] = sx(0x3F000000u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[12] = reg(c, v0);
    st32((sp0 + 192u), 0u);
    st32((sp0 + 196u), 0u);
    c.f[4] = ld32((reg(c, s2)));
    ld128((sp0 + 160u) & ~15u, c.r[v0]);
    c.f[2] = ld32((sp0 + 228u));
    st32((sp0 + 200u), 0u);
    c.f[0] = ld32((sp0 + 232u));
    st32((sp0 + 204u), reg(c, v1));
    li(c, a0, sp0 + 128u);
    st32((sp0 + 188u), reg(c, v1));
    li(c, a1, sp0 + 176u);
    st128((sp0 + 192u) & ~15u, c.r[v0]);
    c.f[5] = ld32((sp0 + 192u));
    ld128((sp0 + 192u) & ~15u, c.r[v0]);
    c.f[3] = ld32((sp0 + 196u));
    c.f[1] = ld32((sp0 + 200u));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    st128((reg(c, s2)) & ~15u, c.r[v0]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 176u), c.f[4]);
    st32((sp0 + 180u), c.f[2]);
    c.budget -= 27;
    st32((sp0 + 184u), c.f[0]); CALL(0x00323B10u, 0x0028D834u);
    ld128((sp0 + 128u) & ~15u, c.r[a0]);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 156u), reg(c, v0));
    c.f[3] = ld32((reg(c, s1)));
    st32((sp0 + 144u), 0u);
    c.f[1] = ld32((reg(c, s0)));
    st32((sp0 + 148u), 0u);
    c.f[5] = ld32((sp0 + 208u));
    st32((sp0 + 152u), 0u);
    c.r[v1].d[0] = c.r[s3].d[0] & 65535ull;
    li(c, v0, 0u + 13u);
    c.r[a1].d[0] = 0ull + 0ull;
    st128((sp0 + 144u) & ~15u, c.r[a0]);
    c.f[4] = ld32((sp0 + 144u));
    c.f[2] = ld32((sp0 + 148u));
    c.f[0] = ld32((sp0 + 152u));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 208u), c.f[4]);
    st32((reg(c, s1)), c.f[2]);
    c.budget -= 23;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; st32((reg(c, s0)), c.f[0]);
        if (!t) {
            li(c, v0, 0u + 12u);
            c.budget -= 3;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                li(c, v0, 0u + 11u);
                c.budget -= 3;
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    li(c, v0, 0u + 10u);
                    c.budget -= 3;
                    if (c.r[v1].d[0] != c.r[v0].d[0]) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_0028D8C0; } }
                    }
                }
            }
        }
    }
    c.r[a1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 1;
L_0028D8C0:;
    c.budget -= 2;
    if (c.r[a1].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x3F000000u);
        li(c, a0, sp0 + 96u);
        c.f[12] = reg(c, v0);
        c.budget -= 5;
        li(c, a1, sp0 + 176u); CALL(0x00323B10u, 0x0028D8F8u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 112u), 0u);
        st32((sp0 + 124u), reg(c, v0));
        c.f[3] = ld32((reg(c, s1)));
        ld128((sp0 + 96u) & ~15u, c.r[v0]);
        c.f[1] = ld32((reg(c, s0)));
        st32((sp0 + 116u), 0u);
        c.f[5] = ld32((sp0 + 208u));
        st32((sp0 + 120u), 0u);
        st128((sp0 + 112u) & ~15u, c.r[v0]);
        c.f[4] = ld32((sp0 + 112u));
        c.f[2] = ld32((sp0 + 116u));
        c.f[0] = ld32((sp0 + 120u));
        c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32((sp0 + 208u), c.f[4]);
        st32((reg(c, s1)), c.f[2]);
        c.budget -= 20;
        st32((reg(c, s0)), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0028D8C8u | kUnwind; return true; }
    }
    c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.r[a3].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 5;
    li(c, a2, sp0 + 208u); CALL(0x0028D450u, 0x0028D8DCu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
}

// FUN_0028DD80: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 28DF30, 2B4D00. Evidencia: traduccion. Confianza: baja.
bool vec_func_0028DD80(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull; CALL(0x0028DF30u, 0x0028DD94u);
    c.r[v1].sd[0] = sx(0x004D0000u);
    li(c, v0, 0u - 1u);
    li(c, v1, reg(c, v1) - 20800u);
    st32((reg(c, s0) + 336u), reg(c, v1));
    st16((reg(c, s0) + 544u), static_cast<std::uint16_t>(reg(c, v0)));
    st8((reg(c, s0) + 352u), static_cast<std::uint8_t>(0u));
    c.r[v0].d[0] = ld8((reg(c, s0) + 352u));
    c.budget -= 9;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, reg(c, s0) + 368u); CALL(0x002B4D00u, 0x0028DE20u);
        c.budget -= 2;
        c.r[v0].d[0] = 0ull | 65535ull;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0028DDBCu | kUnwind; return true; }
    } else {
        c.r[v0].d[0] = 0ull | 65535ull;
        c.budget -= 1;
    }
    st32((sp0 + 32u), 0u);
    st16((reg(c, s0) + 494u), static_cast<std::uint16_t>(reg(c, v0)));
    li(c, a1, 0u + 1u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st16((reg(c, s0) + 448u), static_cast<std::uint16_t>(0u));
    st32((sp0 + 44u), reg(c, v0));
    li(c, v1, 0u - 1u);
    st32((sp0 + 36u), 0u);
    c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
    st32((sp0 + 40u), 0u);
    ld128((sp0 + 32u) & ~15u, c.r[a0]);
    st8((reg(c, s0) + 450u), static_cast<std::uint8_t>(reg(c, a1)));
    st128((reg(c, s0) + 464u) & ~15u, c.r[a0]);
    st8((reg(c, s0) + 480u), static_cast<std::uint8_t>(0u));
    st16((reg(c, s0) + 508u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s0) + 496u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s0) + 498u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s0) + 500u), static_cast<std::uint16_t>(reg(c, a1)));
    st16((reg(c, s0) + 502u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s0) + 504u), static_cast<std::uint16_t>(reg(c, a1)));
    st32((reg(c, s0) + 484u), reg(c, v1));
    c.budget -= 23;
    st32((reg(c, s0) + 488u), reg(c, v1));
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 48u);  c.pc = to; return true; }
}

// FUN_0028DE40: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 2B4D00. Evidencia: traduccion. Confianza: baja.
bool vec_func_0028DE40(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    st8((reg(c, a0) + 352u), static_cast<std::uint8_t>(0u));
    c.r[v1].d[0] = ld8((reg(c, a0) + 352u));
    c.budget -= 7;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (t) {
            c.budget -= 2;
            li(c, a0, reg(c, s0) + 368u); CALL(0x002B4D00u, 0x0028DEC0u);
            c.budget -= 2;
            c.r[v1].d[0] = 0ull | 65535ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0028DE60u | kUnwind; return true; }
        } else {
            c.r[v1].d[0] = 0ull | 65535ull;
            c.budget -= 1;
        }
    }
    st32((sp0 + 32u), 0u);
    st16((reg(c, s0) + 494u), static_cast<std::uint16_t>(reg(c, v1)));
    li(c, a1, 0u + 1u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st16((reg(c, s0) + 448u), static_cast<std::uint16_t>(0u));
    st32((sp0 + 44u), reg(c, v1));
    st32((sp0 + 36u), 0u);
    li(c, v1, 0u - 1u);
    st32((sp0 + 40u), 0u);
    ld128((sp0 + 32u) & ~15u, c.r[a0]);
    st8((reg(c, s0) + 450u), static_cast<std::uint8_t>(reg(c, a1)));
    st128((reg(c, s0) + 464u) & ~15u, c.r[a0]);
    st8((reg(c, s0) + 480u), static_cast<std::uint8_t>(0u));
    st16((reg(c, s0) + 508u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s0) + 496u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s0) + 498u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s0) + 500u), static_cast<std::uint16_t>(reg(c, a1)));
    st16((reg(c, s0) + 502u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s0) + 504u), static_cast<std::uint16_t>(reg(c, a1)));
    st32((reg(c, s0) + 484u), reg(c, v1));
    c.budget -= 22;
    st32((reg(c, s0) + 488u), reg(c, v1));
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 48u);  c.pc = to; return true; }
}

// FUN_0028DF30: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 13B800, 16AF20, 28E3B0, 2B4D00, 322CE0; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0028DF30(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x004C0000u);
    st64((sp0 + 48u), c.r[ra].d[0]);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st128((sp0 + 32u) & ~15u, c.r[s0]);
    li(c, v0, reg(c, v0) - 20256u);
    st32((sp0 + 16u), c.f[20]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 96u), reg(c, v1));
    st32((sp0 + 100u), reg(c, v1));
    st32((sp0 + 104u), reg(c, v1));
    st32((sp0 + 108u), reg(c, v1));
    st32((reg(c, a0) + 336u), reg(c, v0));
    st32((reg(c, a0)), 0u);
    st32((reg(c, a0) + 4u), 0u);
    st32((reg(c, a0) + 8u), 0u);
    st32((reg(c, a0) + 12u), reg(c, v1));
    c.budget -= 19;
    li(c, a0, reg(c, s0) + 16u); CALL(0x00322CE0u, 0x0028DF7Cu);
    c.budget -= 2;
    li(c, a0, reg(c, s0) + 80u); CALL(0x00322CE0u, 0x0028DF84u);
    st32((reg(c, s0) + 160u), 0u);
    li(c, a1, reg(c, s0) + 160u);
    st32((reg(c, s0) + 164u), 0u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((reg(c, s0) + 168u), 0u);
    li(c, a2, reg(c, a1) + 16u);
    st32((reg(c, s0) + 172u), reg(c, v0));
    li(c, v0, reg(c, s0) + 288u);
    c.r[at].d[0] = c.r[a2].d[0] < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 11;
    if (c.r[at].d[0] != 0ull) {
        li(c, a0, reg(c, s0) + 176u);
        li(c, v0, reg(c, v0) - reg(c, a0));
        li(c, v1, reg(c, v0) + 15u);
        c.budget -= 5;
        { const bool t = c.r[v1].sd[0] >= 0; li(c, v0, static_cast<std::uint32_t>(sx(reg(c, v1)) >> 4));
            if (!t) {
                li(c, v0, reg(c, v1) + 15u);
                li(c, v0, static_cast<std::uint32_t>(sx(reg(c, v0)) >> 4));
                c.budget -= 2;
            }
        }
        li(c, v0, reg(c, v0) + 1u);
        c.r[at].d[0] = c.r[v0].sd[0] < 9ll ? 1ull : 0ull;
        c.budget -= 4;
        if (c.r[at].d[0] == 0ull) {
            li(c, v0, reg(c, s0) + 288u);
            c.r[at].d[0] = c.r[v0].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
            c.budget -= 4;
            if (c.r[at].d[0] == 0ull) {
                c.r[v1].sd[0] = sx(0x3F800000u);
                c.budget -= 1;
                { bool again;
                do {
                    st32((reg(c, a2)), 0u);
                    st32((reg(c, a2) + 4u), 0u);
                    st32((reg(c, a2) + 8u), 0u);
                    st32((reg(c, a2) + 12u), reg(c, v1));
                    st32((reg(c, a2) + 16u), 0u);
                    st32((reg(c, a2) + 20u), 0u);
                    st32((reg(c, a2) + 24u), 0u);
                    st32((reg(c, a2) + 28u), reg(c, v1));
                    st32((reg(c, a2) + 32u), 0u);
                    st32((reg(c, a2) + 36u), 0u);
                    st32((reg(c, a2) + 40u), 0u);
                    st32((reg(c, a2) + 44u), reg(c, v1));
                    st32((reg(c, a2) + 48u), 0u);
                    st32((reg(c, a2) + 52u), 0u);
                    st32((reg(c, a2) + 56u), 0u);
                    st32((reg(c, a2) + 60u), reg(c, v1));
                    st32((reg(c, a2) + 64u), 0u);
                    st32((reg(c, a2) + 68u), 0u);
                    st32((reg(c, a2) + 72u), 0u);
                    st32((reg(c, a2) + 76u), reg(c, v1));
                    st32((reg(c, a2) + 80u), 0u);
                    st32((reg(c, a2) + 84u), 0u);
                    st32((reg(c, a2) + 88u), 0u);
                    st32((reg(c, a2) + 92u), reg(c, v1));
                    st32((reg(c, a2) + 96u), 0u);
                    st32((reg(c, a2) + 100u), 0u);
                    st32((reg(c, a2) + 104u), 0u);
                    st32((reg(c, a2) + 108u), reg(c, v1));
                    st32((reg(c, a2) + 112u), 0u);
                    st32((reg(c, a2) + 116u), 0u);
                    st32((reg(c, a2) + 120u), 0u);
                    st32((reg(c, a2) + 124u), reg(c, v1));
                    li(c, a2, reg(c, a2) + 128u);
                    c.r[v0].d[0] = c.r[a2].d[0] < c.r[a1].d[0] ? 1ull : 0ull;
                    c.budget -= 36;
                    again = c.r[v0].d[0] != 0ull;
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0028DFF0u | kUnwind; return true; } }
                } while (again); }
            }
        }
        li(c, a0, reg(c, s0) + 288u);
        c.r[at].d[0] = c.r[a2].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
        c.budget -= 4;
        if (c.r[at].d[0] != 0ull) {
            c.r[v1].sd[0] = sx(0x3F800000u);
            c.budget -= 1;
            { bool again;
            do {
                st32((reg(c, a2)), 0u);
                st32((reg(c, a2) + 4u), 0u);
                st32((reg(c, a2) + 8u), 0u);
                st32((reg(c, a2) + 12u), reg(c, v1));
                li(c, a2, reg(c, a2) + 16u);
                c.r[v0].d[0] = c.r[a2].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
                c.budget -= 8;
                again = c.r[v0].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0028E094u | kUnwind; return true; } }
            } while (again); }
            c.budget -= 1;
        }
    }
    li(c, v0, reg(c, s0) + 288u);
    st32((reg(c, s0) + 288u), 0u);
    li(c, a2, reg(c, v0) + 16u);
    st32((reg(c, s0) + 292u), 0u);
    li(c, v0, reg(c, s0) + 336u);
    st32((reg(c, s0) + 296u), 0u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.r[at].d[0] = c.r[a2].d[0] < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 10;
    { const bool t = c.r[at].d[0] == 0ull; st32((reg(c, s0) + 300u), reg(c, v1));
        if (!t) {
            li(c, a1, reg(c, s0) + 304u);
            li(c, a0, reg(c, s0) + 208u);
            li(c, v0, reg(c, v0) - reg(c, a1));
            li(c, v1, reg(c, v0) + 15u);
            c.budget -= 6;
            { const bool t = c.r[v1].sd[0] >= 0; li(c, v0, static_cast<std::uint32_t>(sx(reg(c, v1)) >> 4));
                if (!t) {
                    li(c, v0, reg(c, v1) + 15u);
                    li(c, v0, static_cast<std::uint32_t>(sx(reg(c, v0)) >> 4));
                    c.budget -= 2;
                }
            }
            li(c, v0, reg(c, v0) + 1u);
            c.r[at].d[0] = c.r[v0].sd[0] < 9ll ? 1ull : 0ull;
            c.budget -= 4;
            if (c.r[at].d[0] == 0ull) {
                li(c, v0, reg(c, s0) + 336u);
                c.r[at].d[0] = c.r[v0].d[0] < c.r[a1].d[0] ? 1ull : 0ull;
                c.budget -= 4;
                if (c.r[at].d[0] == 0ull) {
                    c.r[v1].sd[0] = sx(0x3F800000u);
                    c.budget -= 1;
                    { bool again;
                    do {
                        st32((reg(c, a2)), 0u);
                        st32((reg(c, a2) + 4u), 0u);
                        st32((reg(c, a2) + 8u), 0u);
                        st32((reg(c, a2) + 12u), reg(c, v1));
                        st32((reg(c, a2) + 16u), 0u);
                        st32((reg(c, a2) + 20u), 0u);
                        st32((reg(c, a2) + 24u), 0u);
                        st32((reg(c, a2) + 28u), reg(c, v1));
                        st32((reg(c, a2) + 32u), 0u);
                        st32((reg(c, a2) + 36u), 0u);
                        st32((reg(c, a2) + 40u), 0u);
                        st32((reg(c, a2) + 44u), reg(c, v1));
                        st32((reg(c, a2) + 48u), 0u);
                        st32((reg(c, a2) + 52u), 0u);
                        st32((reg(c, a2) + 56u), 0u);
                        st32((reg(c, a2) + 60u), reg(c, v1));
                        st32((reg(c, a2) + 64u), 0u);
                        st32((reg(c, a2) + 68u), 0u);
                        st32((reg(c, a2) + 72u), 0u);
                        st32((reg(c, a2) + 76u), reg(c, v1));
                        st32((reg(c, a2) + 80u), 0u);
                        st32((reg(c, a2) + 84u), 0u);
                        st32((reg(c, a2) + 88u), 0u);
                        st32((reg(c, a2) + 92u), reg(c, v1));
                        st32((reg(c, a2) + 96u), 0u);
                        st32((reg(c, a2) + 100u), 0u);
                        st32((reg(c, a2) + 104u), 0u);
                        st32((reg(c, a2) + 108u), reg(c, v1));
                        st32((reg(c, a2) + 112u), 0u);
                        st32((reg(c, a2) + 116u), 0u);
                        st32((reg(c, a2) + 120u), 0u);
                        st32((reg(c, a2) + 124u), reg(c, v1));
                        li(c, a2, reg(c, a2) + 128u);
                        c.r[v0].d[0] = c.r[a2].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
                        c.budget -= 36;
                        again = c.r[v0].d[0] != 0ull;
                        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0028E124u | kUnwind; return true; } }
                    } while (again); }
                    c.budget -= 1;
                }
            }
            li(c, a0, reg(c, s0) + 336u);
            c.r[at].d[0] = c.r[a2].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
            c.budget -= 4;
            if (c.r[at].d[0] != 0ull) {
                c.r[v1].sd[0] = sx(0x3F800000u);
                c.budget -= 1;
                { bool again;
                do {
                    st32((reg(c, a2)), 0u);
                    st32((reg(c, a2) + 4u), 0u);
                    st32((reg(c, a2) + 8u), 0u);
                    st32((reg(c, a2) + 12u), reg(c, v1));
                    li(c, a2, reg(c, a2) + 16u);
                    c.r[v0].d[0] = c.r[a2].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
                    c.budget -= 8;
                    again = c.r[v0].d[0] != 0ull;
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0028E1CCu | kUnwind; return true; } }
                } while (again); }
                c.budget -= 1;
            }
        }
    }
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, sp0 + 96u); CALL(0x0016AF20u, 0x0028E1FCu);
    li(c, t9, ld32((reg(c, s0) + 336u)));
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0028E20Cu);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v0].d[0] = ld16((reg(c, v0) - 2048u));
    c.budget -= 4;
    { const bool t = c.r[v0].sd[0] < 0; st8((reg(c, s0) + 352u), static_cast<std::uint8_t>(0u));
        if (!t) {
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
    }
    c.f[12] = 0u;
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[15] = reg(c, v0);
    li(c, a0, sp0 + 64u);
    c.f[13] = c.f[12];
    c.budget -= 7;
    c.f[14] = c.f[12]; CALL(0x0013B800u, 0x0028E260u);
    c.r[t0].d[0] = c.r[v0].d[0] + 0ull;
    st64((sp0), 0ull);
    li(c, v0, 0u + 1u);
    li(c, a0, reg(c, s0) + 368u);
    st64((sp0 + 8u), c.r[v0].d[0]);
    c.f[12] = 0u;
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[a1].d[0] = 0ull + 0ull;
    c.f[13] = reg(c, v0);
    c.r[a2].d[0] = 0ull + 0ull;
    c.f[16] = c.f[20];
    c.r[a3].d[0] = 0ull + 0ull;
    c.f[14] = c.f[13];
    c.r[t1].d[0] = 0ull + 0ull;
    c.f[15] = c.f[13];
    c.r[t2].d[0] = 0ull + 0ull;
    c.f[17] = c.f[13];
    c.r[t3].d[0] = 0ull + 0ull;
    c.budget -= 20;
    c.f[18] = c.f[12]; CALL(0x0028E3B0u, 0x0028E2B0u);
    c.r[v1].sd[0] = sx(0x004D0000u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, v1, reg(c, v1) - 19904u);
    st32((reg(c, s0) + 336u), reg(c, v1));
    st32((reg(c, s0) + 464u), 0u);
    st32((reg(c, s0) + 468u), 0u);
    st32((reg(c, s0) + 472u), 0u);
    st32((reg(c, s0) + 476u), reg(c, v0));
    st32((reg(c, s0) + 512u), 0u);
    st32((reg(c, s0) + 516u), 0u);
    st32((reg(c, s0) + 520u), 0u);
    st32((reg(c, s0) + 524u), reg(c, v0));
    st32((reg(c, s0) + 528u), 0u);
    st32((reg(c, s0) + 532u), 0u);
    st32((reg(c, s0) + 536u), 0u);
    st32((reg(c, s0) + 540u), reg(c, v0));
    st8((reg(c, s0) + 352u), static_cast<std::uint8_t>(0u));
    c.r[v0].d[0] = ld8((reg(c, s0) + 352u));
    c.budget -= 20;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, reg(c, s0) + 368u); CALL(0x002B4D00u, 0x0028E37Cu);
        c.budget -= 2;
        c.r[v0].d[0] = 0ull | 65535ull;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0028E304u | kUnwind; return true; }
    } else {
        c.r[v0].d[0] = 0ull | 65535ull;
        c.budget -= 1;
    }
    st32((sp0 + 80u), 0u);
    st16((reg(c, s0) + 494u), static_cast<std::uint16_t>(reg(c, v0)));
    li(c, a0, 0u + 1u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st16((reg(c, s0) + 448u), static_cast<std::uint16_t>(0u));
    st32((sp0 + 92u), reg(c, v0));
    st32((sp0 + 84u), 0u);
    li(c, v0, 0u - 1u);
    st32((sp0 + 88u), 0u);
    ld128((sp0 + 80u) & ~15u, c.r[v1]);
    st8((reg(c, s0) + 450u), static_cast<std::uint8_t>(reg(c, a0)));
    st128((reg(c, s0) + 464u) & ~15u, c.r[v1]);
    st8((reg(c, s0) + 480u), static_cast<std::uint8_t>(0u));
    st16((reg(c, s0) + 508u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s0) + 496u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s0) + 498u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s0) + 500u), static_cast<std::uint16_t>(reg(c, a0)));
    st16((reg(c, s0) + 502u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s0) + 504u), static_cast<std::uint16_t>(reg(c, a0)));
    st32((reg(c, s0) + 484u), reg(c, v0));
    st32((reg(c, s0) + 488u), reg(c, v0));
    st16((reg(c, s0) + 492u), static_cast<std::uint16_t>(0u));
    st8((reg(c, s0) + 352u), static_cast<std::uint8_t>(0u));
    c.r[v0].d[0] = ld8((reg(c, s0) + 352u));
    c.budget -= 26;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, reg(c, s0) + 368u); CALL(0x002B4D00u, 0x0028E38Cu);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0028E36Cu | kUnwind; return true; }
    }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.f[20] = ld32((sp0 + 16u));
    ld128((sp0 + 32u) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 112u);  c.pc = to; return true; }
}

// FUN_0028E3B0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_0028E3B0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    st32((reg(c, a0)), c.f[12]);
    ld128((reg(c, t0)) & ~15u, c.r[t4]);
    st32((reg(c, a0) + 4u), c.f[13]);
    c.r[t5].sd[0] = sx(0x3F800000u);
    st32((reg(c, a0) + 8u), c.f[14]);
    c.r[v1].d[0] = ld8((sp0 + 8u));
    st32((reg(c, a0) + 12u), c.f[15]);
    c.r[v0].d[0] = c.r[a0].d[0] + 0ull;
    st32((reg(c, a0) + 16u), c.f[16]);
    st16((reg(c, a0) + 20u), static_cast<std::uint16_t>(reg(c, a1)));
    st16((reg(c, a0) + 22u), static_cast<std::uint16_t>(reg(c, a2)));
    st16((reg(c, a0) + 24u), static_cast<std::uint16_t>(reg(c, a3)));
    st32((reg(c, a0) + 32u), 0u);
    st32((reg(c, a0) + 36u), 0u);
    st32((reg(c, a0) + 40u), 0u);
    st32((reg(c, a0) + 44u), reg(c, t5));
    st128((reg(c, a0) + 32u) & ~15u, c.r[t4]);
    st32((reg(c, a0) + 48u), c.f[17]);
    c.r[t0].d[0] = ld8((sp0));
    st32((reg(c, a0) + 52u), c.f[18]);
    st16((reg(c, a0) + 56u), static_cast<std::uint16_t>(reg(c, t1)));
    st16((reg(c, a0) + 58u), static_cast<std::uint16_t>(reg(c, t2)));
    st16((reg(c, a0) + 68u), static_cast<std::uint16_t>(reg(c, t3)));
    st8((reg(c, a0) + 70u), static_cast<std::uint8_t>(reg(c, t0)));
    c.budget -= 26;
    { const std::uint32_t to = reg(c, ra); st8((reg(c, a0) + 71u), static_cast<std::uint8_t>(reg(c, v1)));  c.pc = to; return true; }
}

// FUN_0028E480: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_0028E480(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    li(c, v0, reg(c, a0) + 8u);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[t7].d[0] = c.r[a1].d[0] & 65535ull;
    st16((sp0 + 40u), static_cast<std::uint16_t>(0u));
    c.r[t8].d[0] = 0ull + 0ull;
    st16((sp0 + 42u), static_cast<std::uint16_t>(0u));
    li(c, t6, sp0 + 20u);
    st16((sp0 + 44u), static_cast<std::uint16_t>(0u));
    li(c, t5, sp0 + 24u);
    st16((sp0 + 46u), static_cast<std::uint16_t>(0u));
    li(c, t4, sp0 + 28u);
    li(c, t3, ld32((reg(c, v0))));
    li(c, v1, 0u + 111u);
    li(c, a0, 0u + 112u);
    li(c, a1, 0u + 113u);
    li(c, a3, 0u + 114u);
    li(c, t1, 0u + 21u);
    c.r[v0].sd[0] = sx(0x42C80000u);
    c.f[2] = reg(c, v0);
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.budget -= 21;
    for (;;) {
        c.r[t0].d[0] = c.r[t8].d[0] & 65535ull;
        li(c, t0, reg(c, t0) << 4);
        li(c, t2, reg(c, t3) + reg(c, t0));
        c.r[t9].d[0] = ld16((reg(c, t2) + 2u));
        c.budget -= 6;
        if (c.r[t9].d[0] != c.r[t1].d[0]) {
            c.r[t0].d[0] = c.r[t9].sd[0] < 111ll ? 1ull : 0ull;
            c.budget -= 3;
            if (c.r[t0].d[0] == 0ull) {
                c.r[at].d[0] = c.r[t9].sd[0] < 115ll ? 1ull : 0ull;
                c.budget -= 3;
                if (c.r[at].d[0] != 0ull) {
                    li(c, t0, reg(c, t9) - 111u);
                    c.r[t0].d[0] = c.r[t0].d[0] & 65535ull;
                    li(c, t0, reg(c, t0) << 1);
                    li(c, t0, reg(c, t0) + sp0);
                    li(c, t0, reg(c, t0) + 40u);
                    c.r[s0].d[0] = ld16((reg(c, t0)));
                    c.budget -= 8;
                    if (c.r[t7].d[0] == c.r[s0].d[0]) {
                        c.budget -= 2;
                        if (c.r[t9].d[0] != c.r[a3].d[0]) {
                            c.budget -= 2;
                            if (c.r[t9].d[0] != c.r[a1].d[0]) {
                                c.budget -= 2;
                                if (c.r[t9].d[0] != c.r[a0].d[0]) {
                                    c.budget -= 2;
                                    if (c.r[t9].d[0] != c.r[v1].d[0]) {
                                        c.budget -= 2;
                                        { const bool t = 0ull == 0ull;  if (t) { goto L_0028E628; } }
                                    }
                                    c.r[t2].d[0] = ld16((reg(c, t2) + 4u));
                                    c.budget -= 3;
                                    { const bool t = 0ull == 0ull; st16((reg(c, a2)), static_cast<std::uint16_t>(reg(c, t2)));  if (t) { goto L_0028E628; } }
                                }
                                c.r[t2].d[0] = ld16((reg(c, t2) + 4u));
                                c.budget -= 3;
                                { const bool t = 0ull == 0ull; st16((reg(c, a2) + 2u), static_cast<std::uint16_t>(reg(c, t2)));  if (t) { goto L_0028E628; } }
                            }
                            st32((reg(c, t4)), reg(c, v0));
                            c.f[3] = ld32((reg(c, t2) + 12u));
                            c.f[1] = ld32((reg(c, t2) + 8u));
                            c.f[0] = ld32((reg(c, t2) + 4u));
                            st32((reg(c, t5)), c.f[3]);
                            st32((reg(c, t6)), c.f[1]);
                            st32((sp0 + 16u), c.f[0]);
                            ld128((sp0 + 16u) & ~15u, c.r[t2]);
                            c.budget -= 10;
                            st128((reg(c, a2) + 16u) & ~15u, c.r[t2]);
                        } else {
                            c.r[t9].d[0] = ld16((reg(c, t2) + 4u));
                            c.budget -= 3;
                            if (c.r[t9].sd[0] >= 0) {
                                c.f[0] = reg(c, t9);
                                c.budget -= 3;
                                c.f[0] = fp::cvt_s_w(c.f[0]);
                            } else {
                                li(c, s0, reg(c, t9) >> 1);
                                c.r[t9].d[0] = c.r[t9].d[0] & 1ull;
                                c.r[s0].d[0] = c.r[s0].d[0] | c.r[t9].d[0];
                                c.f[0] = reg(c, s0);
                                c.f[0] = fp::cvt_s_w(c.f[0]);
                                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                                c.budget -= 7;
                            }
                            c.f[1] = fp::ee::div(c.fcr31, c.f[0], c.f[2]);
                            c.f[0] = ld32((reg(c, t2) + 8u));
                            st32((reg(c, a2) + 32u), c.f[0]);
                            st32((reg(c, a2) + 36u), c.f[1]);
                            c.f[0] = ld32((reg(c, t2) + 12u));
                            st32((reg(c, a2) + 40u), c.f[0]);
                            c.r[t2].d[0] = ld16((reg(c, t2) + 6u));
                            c.budget -= 11;
                            if (c.r[t2].sd[0] >= 0) {
                                c.f[0] = reg(c, t2);
                                c.budget -= 3;
                                c.f[0] = fp::cvt_s_w(c.f[0]);
                            } else {
                                li(c, t9, reg(c, t2) >> 1);
                                c.r[t2].d[0] = c.r[t2].d[0] & 1ull;
                                c.r[t9].d[0] = c.r[t9].d[0] | c.r[t2].d[0];
                                c.f[0] = reg(c, t9);
                                c.f[0] = fp::cvt_s_w(c.f[0]);
                                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                                c.budget -= 7;
                            }
                            st32((reg(c, a2) + 44u), c.f[0]);
                            c.budget -= 2;
                        }
                    }
L_0028E628:;
                    c.r[t2].d[0] = ld16((reg(c, t0)));
                    li(c, t2, reg(c, t2) + 1u);
                    st16((reg(c, t0)), static_cast<std::uint16_t>(reg(c, t2)));
                    c.budget -= 4;
                }
            }
            li(c, t0, reg(c, t8) + 1u);
            c.budget -= 3;
            c.r[t8].d[0] = c.r[t0].d[0] & 65535ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0028E4D4u | kUnwind; return true; } continue;
        }
        break;
    }
    ld128((sp0) & ~15u, c.r[s0]);
    li(c, v0, 0u + 1u);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 48u);  c.pc = to; return true; }
}

// FUN_002928E0: toma *(*(gp-28968)+1160); si no es 0, para i = 0 y 1 llama un metodo virtual (+16 del vtable de *(a0 + 64*i +
// 16720)) con (a0 + 64*i + 16688, puntero tabla + indice*176 + 64*i + 48 (tabla de 0x490000 - 18416, indice u16 de +448)) y copia un
// Vec4; al final copia un Vec4 de la tabla a a0+17776 y llama a un metodo virtual (+16) del objeto de a0+16672. Evidencia:
// traduccion. Confianza: baja.
bool object_update_two_slots_from_table(Cpu &c, std::uint32_t depth) {
    enter(c, 128, 96);
    save(c, s5, 80);
    save(c, s4, 64);
    save(c, s3, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    li(c, v1, ld32(reg(c, gp) - 28968u));
    li(c, s2, ld32(reg(c, v1) + 1160u));
    c.budget -= 12;
    const bool none = c.r[s2].d[0] == 0ull;
    move(c, s4, a0);
    if (!none) {
        c.r[a0].d[0] = ld16(reg(c, s2) + 448u);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x00490000u);
        li(c, v0, reg(c, v0) - 18416u);
        li(c, s3, 0u);
        li(c, v1, reg(c, a0) << 2);
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, reg(c, v1) << 1);
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, reg(c, v1) << 4);
        li(c, s1, reg(c, v0) + reg(c, v1));
        c.budget -= 10;
        for (;;) {
            c.r[v0].d[0] = c.r[s3].d[0] & 65535ull;
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x00490000u);
            li(c, a2, reg(c, v0) << 6);
            c.r[a1].d[0] = ld16(reg(c, s2) + 448u);
            li(c, v0, reg(c, s4) + reg(c, a2));
            li(c, v1, reg(c, v1) - 18416u);
            li(c, t9, ld32(reg(c, v0) + 16720u));
            li(c, s0, reg(c, v0) + 16688u);
            move(c, a0, s0);
            li(c, v0, reg(c, a1) << 2);
            li(c, t9, ld32(reg(c, t9) + 16u));
            li(c, v0, reg(c, v0) + reg(c, a1));
            li(c, v0, reg(c, v0) << 1);
            li(c, v0, reg(c, v0) + reg(c, a1));
            li(c, v0, reg(c, v0) << 4);
            li(c, v0, reg(c, v1) + reg(c, v0));
            li(c, v0, reg(c, a2) + reg(c, v0));
            li(c, s5, reg(c, v0) + 48u);
            c.budget -= 20;
            move(c, a1, s5);
            if (!jalv(c, 0x00292988u, depth)) return true;
            ld128((reg(c, s5) + 48u) & ~15u, c.r[v1]);
            li(c, v0, reg(c, s3) + 1u);
            c.r[s3].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = c.r[s3].sd[0] < 2ll ? 1ull : 0ull;
            c.budget -= 6;
            st128((reg(c, s0) + 48u) & ~15u, c.r[v1]);
            if (c.r[v0].d[0] != 0ull) {
                if (c.budget < 0 && preempt(c)) {
                    c.pc = 0x00292938u | kUnwind;
                    return true;
                }
                continue;
            }
            break;
        }
        ld128(reg(c, s1) & ~15u, c.r[v0]);
        li(c, a0, reg(c, s4) + 16640u);
        st128((reg(c, s4) + 17776u) & ~15u, c.r[v0]);
        li(c, t9, ld32(reg(c, s4) + 16672u));
        li(c, t9, ld32(reg(c, t9) + 16u));
        c.budget -= 7;
        li(c, a1, reg(c, s4) + 17776u);
        if (!jalv(c, 0x002929BCu, depth)) return true;
    }
    restore_ra(c, 96);
    restore(c, s5, 80);
    restore(c, s4, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 9;
    return leave(c, 128);
}

// ---- bloque 9 ----------------------------------------------------------------------------------------------------------

// FUN_002929E0: llama cuatro veces a FUN_002B3C30(a0 + 16224, 15 / 16 / 17 / 16), deja +17792 = (0, 0, 0, 1), llama a
// FUN_002928E0(a0), a un metodo virtual del objeto +3520 (si existe), a otro del objeto +468 y a FUN_002B3D30 y call_member_method72_001F9E60.
// Evidencia: traduccion. Confianza: baja.
bool object_setup_slots_and_notify(Cpu &c, std::uint32_t depth) {
    enter(c, 48, 16);
    save(c, s0, 0);
    li(c, a1, 15u);
    move(c, s0, a0);
    c.budget -= 7;
    li(c, a0, reg(c, s0) + 16224u);
    CALL(0x002B3C30u, 0x002929FCu);
    li(c, a0, reg(c, s0) + 16224u);
    c.budget -= 3;
    li(c, a1, 16u);
    CALL(0x002B3C30u, 0x00292A08u);
    li(c, a0, reg(c, s0) + 16224u);
    c.budget -= 3;
    li(c, a1, 17u);
    CALL(0x002B3C30u, 0x00292A14u);
    const std::uint32_t t = reg(c, sp);
    li(c, v0, 0x3F800000u);
    st32(t + 32u, 0u);
    st32(t + 44u, reg(c, v0));
    li(c, a0, reg(c, s0) + 16224u);
    st32(t + 36u, 0u);
    li(c, a1, 16u);
    st32(t + 40u, 0u);
    ld128((t + 32u) & ~15u, c.r[v0]);
    c.budget -= 10;
    st128((reg(c, s0) + 17792u) & ~15u, c.r[v0]);
    CALL(0x002B3C30u, 0x00292A3Cu);
    c.budget -= 2;
    move(c, a0, s0);
    CALL(0x002928E0u, 0x00292A44u);
    li(c, a0, ld32(reg(c, s0) + 3520u));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32(reg(c, a0) + 56u));
        li(c, t9, ld32(reg(c, t9) + 132u));
        c.budget -= 4;
        li(c, a1, 0u);
        if (!jalv(c, 0x00292A60u, depth)) return true;
    }
    li(c, t9, ld32(reg(c, s0) + 468u));
    li(c, a0, reg(c, s0) + 192u);
    li(c, t9, ld32(reg(c, t9) + 212u));
    c.budget -= 5;
    li(c, a1, reg(c, gp) - 30432u);
    if (!jalv(c, 0x00292A74u, depth)) return true;
    c.budget -= 2;
    li(c, a0, reg(c, s0) + 16224u);
    CALL(0x002B3D30u, 0x00292A7Cu);
    c.budget -= 2;
    li(c, a0, reg(c, s0) + 192u);
    CALL(0x001F9E60u, 0x00292A84u);
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 4;
    return leave(c, 48);
}

// FUN_00292FF0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 145610, 28DBD0, 29DE50, 323E30; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool fighter_update_scripted_0D03_00292FF0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 144u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x41200000u);
    st64((sp0 + 32u), c.r[ra].d[0]);
    c.f[0] = reg(c, v0);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.f[1] = ld32((reg(c, a0) + 16872u));
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 10;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (t) {
            c.budget -= 2;
            st32((reg(c, s0) + 16872u), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00293018u | kUnwind; return true; }
        }
    }
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.r[v0].sd[0] = sx(0xBF800000u);
    st32((sp0 + 128u), 0u);
    li(c, a1, sp0 + 80u);
    st32((sp0 + 132u), reg(c, v0));
    li(c, a2, sp0 + 64u);
    st32((sp0 + 136u), 0u);
    li(c, a3, sp0 + 128u);
    st32((sp0 + 140u), reg(c, v1));
    li(c, s1, ld32((reg(c, s0) + 80u)));
    c.f[1] = ld32((reg(c, s0) + 17720u));
    c.f[0] = ld32((reg(c, s0) + 17712u));
    st32((sp0 + 96u), 0u);
    st32((sp0 + 100u), 0u);
    st32((sp0 + 104u), 0u);
    st32((sp0 + 108u), reg(c, v1));
    ld128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    st128((sp0 + 96u) & ~15u, c.r[v0]);
    st32((sp0 + 64u), c.f[0]);
    st32((sp0 + 72u), c.f[1]);
    st32((sp0 + 76u), reg(c, v1));
    c.f[1] = ld32((sp0 + 96u));
    st32((sp0 + 92u), reg(c, v1));
    c.f[0] = ld32((sp0 + 104u));
    st32((sp0 + 68u), 0u);
    st32((sp0 + 84u), 0u);
    st32((sp0 + 80u), c.f[1]);
    c.budget -= 30;
    st32((sp0 + 88u), c.f[0]); CALL(0x00145610u, 0x00293090u);
    c.f[0] = ld32((sp0 + 100u));
    c.r[a1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 112u), 0u);
    li(c, v0, sp0 + 52u);
    st32((sp0 + 116u), 0u);
    li(c, a0, sp0 + 48u);
    st32((sp0 + 120u), 0u);
    st32((sp0 + 124u), reg(c, a1));
    st32((reg(c, s1) + 52u), c.f[0]);
    li(c, v1, ld32((reg(c, s0) + 80u)));
    c.f[3] = ld32((reg(c, s0) + 17720u));
    c.f[1] = ld32((reg(c, s0) + 17712u));
    c.f[0] = ld32((reg(c, gp) - 30420u));
    ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
    st128((sp0 + 112u) & ~15u, c.r[v1]);
    st32((reg(c, v0)), c.f[0]);
    c.f[2] = ld32((sp0 + 120u));
    st32((sp0 + 60u), reg(c, a1));
    c.f[0] = ld32((sp0 + 112u));
    c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
    st32((sp0 + 56u), c.f[2]);
    c.budget -= 24;
    st32((sp0 + 48u), c.f[0]); CALL(0x00323E30u, 0x002930F0u);
    c.r[v1].sd[0] = sx(0x41200000u);
    c.f[1] = reg(c, v1);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
    c.budget -= 6;
    if (!(!(c.fcr31 & kFpuCondition))) {
        c.f[1] = ld32((reg(c, s0) + 17728u));
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 4;
        if (!(!(c.fcr31 & kFpuCondition))) {
            c.budget -= 2;
            li(c, a0, reg(c, s0) + 192u); CALL(0x0028DBD0u, 0x00293120u);
            c.r[v0].sd[0] = sx(0x40800000u);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 2;
            c.f[12] = reg(c, v0);
            c.budget -= 3;
            c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x00293134u);
            c.r[a0].d[0] = ld16((reg(c, s0) + 1078u));
            c.r[v1].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
            c.budget -= 4;
            if (c.r[v1].d[0] != 0ull) {
                c.budget -= 2;
                c.r[v1].d[0] = 0ull + 0ull;
                if (c.budget < 0 && preempt(c)) { c.pc = 0x0029315Cu | kUnwind; return true; }
            } else {
                c.r[at].d[0] = c.r[a0].sd[0] < 38ll ? 1ull : 0ull;
                c.budget -= 3;
                if (c.r[at].d[0] != 0ull) {
                    c.budget -= 2;
                    c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                } else {
                    c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(2ll);
                    c.budget -= 1;
                }
            }
            c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
            c.r[v1].d[0] = c.r[v1].d[0] ^ 0ull;
            c.r[v1].d[0] = c.r[v1].d[0] < static_cast<std::uint64_t>(1ll) ? 1ull : 0ull;
            c.budget -= 5;
            if (c.r[v1].d[0] == 0ull) {
                li(c, t9, ld32((reg(c, s0) + 468u)));
                li(c, a0, reg(c, s0) + 192u);
                li(c, t9, ld32((reg(c, t9) + 212u)));
                c.budget -= 5;
                li(c, a1, reg(c, gp) - 30540u); VCALL(0x002931B0u);
                c.budget -= 2;
                li(c, v1, 0u + 1u);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00293174u | kUnwind; return true; }
            } else {
                li(c, v1, 0u + 1u);
                c.budget -= 1;
            }
            st8((reg(c, s0) + 17216u), static_cast<std::uint8_t>(reg(c, v1)));
            st8((reg(c, s0) + 17296u), static_cast<std::uint8_t>(reg(c, v1)));
            st8((reg(c, s0) + 17217u), static_cast<std::uint8_t>(reg(c, v1)));
            st8((reg(c, s0) + 17297u), static_cast<std::uint8_t>(reg(c, v1)));
            c.budget -= 4;
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 32u));
            ld128((sp0 + 16u) & ~15u, c.r[s1]);
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 4;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
        }
    }
    c.budget -= 2;
    st32((reg(c, s0) + 17728u), c.f[0]);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00293184u | kUnwind; return true; }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
}

// FUN_002931D0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 145610, 156540, 28D350, 29E440, 2A6AA0, 322CE0, 322D30; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_scripted_0D03_002931D0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 272u); sp0 = reg(c, sp);
    c.r[v0].d[0] = 0ull + 0ull;
    st64((sp0 + 96u), c.r[ra].d[0]);
    c.r[a3].d[0] = c.r[v0].d[0] << 48;
    st128((sp0 + 80u) & ~15u, c.r[s1]);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st128((sp0 + 64u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0] + 0ull;
    st32((reg(c, a0) + 40u), 0u);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    st32((reg(c, a0) + 36u), 0u);
    c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
    st8((reg(c, a0) + 32u), static_cast<std::uint8_t>(0u));
    li(c, a2, 0u + 3331u);
    st32((reg(c, a0) + 20u), reg(c, v1));
    c.budget -= 17;
    li(c, a1, 0u + 8u); CALL(0x0029E440u, 0x00293214u);
    c.f[12] = 0u;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    li(c, a1, 0u + 90u);
    c.budget -= 5;
    li(c, a2, 0u + 1u); CALL(0x002A6AA0u, 0x00293228u);
    c.r[t1].sd[0] = sx(0x3F800000u);
    c.r[v0].sd[0] = sx(0x7F7F0000u);
    st32((sp0 + 224u), 0u);
    c.r[v1].d[0] = c.r[v0].d[0] | 65535ull;
    st32((sp0 + 228u), 0u);
    c.r[v0].sd[0] = sx(0xBF800000u);
    st32((sp0 + 232u), 0u);
    li(c, a1, sp0 + 192u);
    st32((sp0 + 236u), reg(c, t1));
    li(c, a2, sp0 + 176u);
    ld128((sp0 + 224u) & ~15u, c.r[t0]);
    li(c, a3, sp0 + 240u);
    ld128((reg(c, s1)) & ~15u, c.r[a0]);
    st32((sp0 + 208u), 0u);
    st32((sp0 + 212u), 0u);
    st32((sp0 + 216u), 0u);
    st32((sp0 + 220u), reg(c, t1));
    st128((reg(c, s0) + 16848u) & ~15u, c.r[t0]);
    c.f[0] = ld32((reg(c, gp) - 30608u));
    st32((reg(c, s0) + 16860u), c.f[0]);
    st8((reg(c, s0) + 17073u), static_cast<std::uint8_t>(0u));
    st128((reg(c, s0) + 17712u) & ~15u, c.r[a0]);
    st32((reg(c, s0) + 17728u), reg(c, v1));
    st32((sp0 + 244u), reg(c, v0));
    st32((sp0 + 240u), 0u);
    st32((sp0 + 248u), 0u);
    st32((sp0 + 252u), reg(c, t1));
    li(c, s1, ld32((reg(c, s0) + 80u)));
    c.f[1] = ld32((reg(c, s0) + 17720u));
    c.f[0] = ld32((reg(c, s0) + 17712u));
    ld128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    st128((sp0 + 208u) & ~15u, c.r[v0]);
    st32((sp0 + 176u), c.f[0]);
    st32((sp0 + 184u), c.f[1]);
    st32((sp0 + 188u), reg(c, t1));
    c.f[1] = ld32((sp0 + 208u));
    st32((sp0 + 204u), reg(c, t1));
    c.f[0] = ld32((sp0 + 216u));
    st32((sp0 + 180u), 0u);
    st32((sp0 + 196u), 0u);
    st32((sp0 + 192u), c.f[1]);
    c.budget -= 44;
    st32((sp0 + 200u), c.f[0]); CALL(0x00145610u, 0x002932D8u);
    c.f[0] = ld32((sp0 + 212u));
    li(c, a0, reg(c, s0) + 192u);
    c.budget -= 4;
    st32((reg(c, s1) + 52u), c.f[0]); CALL(0x00156540u, 0x002932E8u);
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
        c.f[19] = c.f[13]; CALL(0x00322D30u, 0x002933B8u);
        li(c, v0, 0u + 1u);
        c.budget -= 3;
        st8((reg(c, gp) - 29164u), static_cast<std::uint8_t>(reg(c, v0)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002932F4u | kUnwind; return true; }
    }
    c.budget -= 2;
    li(c, a0, sp0 + 112u); CALL(0x00322CE0u, 0x002932FCu);
    c.r[v0].sd[0] = sx(0x00410000u);
    li(c, a1, sp0 + 112u);
    li(c, v0, reg(c, v0) - 30736u);
    li(c, a0, reg(c, s0) + 192u);
    ld128((reg(c, v0)) & ~15u, c.r[t0]);
    ld128((reg(c, v0) + 16u) & ~15u, c.r[a3]);
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a1)) & ~15u, c.r[t0]);
    st128((reg(c, a1) + 16u) & ~15u, c.r[a3]);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
    c.budget -= 11;
    st128((reg(c, a1) + 48u) & ~15u, c.r[v0]);
    li(c, t9, ld32((reg(c, s0) + 468u)));
    li(c, t9, ld32((reg(c, t9) + 144u)));
    c.budget -= 5;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x0029333Cu);
    c.f[1] = ld32((reg(c, s0) + 16872u));
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 6;
    { const bool t = !(c.fcr31 & kFpuCondition); li(c, a1, 0u + 1u);
        if (!t) {
            c.r[a1].d[0] = 0ull + 0ull;
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    li(c, a0, reg(c, s0) + 192u); CALL(0x0028D350u, 0x00293360u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 96u));
    ld128((sp0 + 80u) & ~15u, c.r[s1]);
    ld128((sp0 + 64u) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 272u);  c.pc = to; return true; }
}

// FUN_002933E0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 2936B0, 29DE50, 2A3B70, 2A6AA0, 2AD810, 2B3C50. Evidencia: traduccion. Confianza: baja.
bool fighter_update_scripted_0D02_002933E0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 128u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x41200000u);
    st64((sp0 + 64u), c.r[ra].d[0]);
    c.f[0] = reg(c, v1);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    c.f[1] = ld32((reg(c, a0) + 16872u));
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 12;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
        if (t) {
            c.budget -= 2;
            st32((reg(c, s2) + 16872u), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00293410u | kUnwind; return true; }
        }
    }
    c.r[a0].d[0] = ld16((reg(c, s2) + 17696u));
    li(c, v1, 0u + 3u);
    c.budget -= 4;
    { const bool t = c.r[a0].d[0] == c.r[v1].d[0]; li(c, s0, reg(c, s2) + 17696u);  if (t) { goto L_00293624; } }
    li(c, v1, 0u + 2u);
    c.budget -= 3;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 0u + 1u);
        c.budget -= 3;
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            c.budget -= 2;
            if (c.r[a0].d[0] != 0ull) {
                c.budget -= 2;
                c.budget -= 2;
                c.r[ra].d[0] = ld64((sp0 + 64u));
                c.f[20] = ld32((sp0));
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 6;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
            }
            st8((reg(c, s2) + 17073u), static_cast<std::uint8_t>(0u));
            c.r[v1].d[0] = ld8((reg(c, s2) + 1024u));
            c.budget -= 4;
            if (c.r[v1].d[0] == 0ull) {
                c.r[ra].d[0] = ld64((sp0 + 64u));
                c.budget -= 1;
                c.f[20] = ld32((sp0));
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 6;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
            }
            c.f[12] = 0u;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            li(c, a1, 0u + 2010u);
            c.budget -= 5;
            c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A6AA0u, 0x0029346Cu);
            c.r[v1].d[0] = ld16((reg(c, s0)));
            li(c, v1, reg(c, v1) + 1u);
            c.budget -= 4;
            st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 64u));
            c.f[20] = ld32((sp0));
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 6;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
        }
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
        c.budget -= 3;
        st8((reg(c, s2) + 17073u), static_cast<std::uint8_t>(0u)); CALL(0x002936B0u, 0x00293488u);
        c.f[0] = ld32((reg(c, s2) + 17716u));
        c.f[12] = 0u;
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[12]));
        c.budget -= 6;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[ra].d[0] = ld64((sp0 + 64u));
            c.budget -= 1;
            c.f[20] = ld32((sp0));
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 6;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
        }
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
        li(c, a1, 0u + 2020u);
        c.budget -= 4;
        c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A6AA0u, 0x002934B0u);
        c.r[v1].d[0] = ld16((reg(c, s0)));
        li(c, v1, reg(c, v1) + 1u);
        c.budget -= 4;
        st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 64u));
        c.f[20] = ld32((sp0));
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 6;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
    }
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 3;
    st8((reg(c, s2) + 17073u), static_cast<std::uint8_t>(0u)); CALL(0x002936B0u, 0x002934CCu);
    c.f[20] = ld32((reg(c, s2) + 24u));
    li(c, a0, reg(c, s2) + 16224u);
    c.budget -= 4;
    li(c, a1, 0u + 11u); CALL(0x002B3C50u, 0x002934DCu);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x00293660u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002934F0u | kUnwind; return true; } goto L_002934F0; } }
        c.r[v0].sd[0] = sx(0x00470000u);
        c.f[0] = ld32((reg(c, v0) - 336u));
        c.budget -= 4;
        c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002934F0u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0x00470000u);
        c.f[0] = ld32((reg(c, v0) - 328u));
        c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
        c.budget -= 3;
    }
L_002934F0:;
    li(c, a0, reg(c, s2) + 16224u);
    c.budget -= 3;
    li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x002934FCu);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x00470000u);
        c.f[0] = ld32((reg(c, v0) - 288u));
        c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
        c.budget -= 3;
    }
    c.r[v0].sd[0] = sx(0xC1200000u);
    c.f[0] = reg(c, v0);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]);
    st32((reg(c, s2) + 17108u), c.f[0]);
    c.r[v0].d[0] = ld8((reg(c, s2) + 17080u));
    c.budget -= 8;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = 0ull + 0ull;
        if (t) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029354Cu | kUnwind; return true; }
        } else {
            c.r[v0].d[0] = ld8((reg(c, s2) + 17218u));
            c.budget -= 3;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00293680; } }
            c.r[v0].d[0] = ld8((reg(c, s2) + 17298u));
            c.budget -= 3;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00293680; } }
            c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            c.budget -= 1;
        }
    }
L_0029354C:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        c.budget -= 1;
    }
    c.r[a0].sd[0] = sx(0x3F800000u);
    c.r[v0].sd[0] = sx(0x42C80000u);
    st32((sp0 + 112u), 0u);
    c.f[12] = reg(c, v0);
    st32((sp0 + 116u), 0u);
    li(c, a1, sp0 + 96u);
    st32((sp0 + 120u), 0u);
    st32((sp0 + 124u), reg(c, a0));
    li(c, v1, ld32((reg(c, s2) + 80u)));
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    st32((sp0 + 108u), reg(c, a0));
    st32((sp0 + 96u), 0u);
    st32((sp0 + 100u), 0u);
    st32((sp0 + 104u), 0u);
    ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
    st128((sp0 + 96u) & ~15u, c.r[v1]);
    li(c, a0, ld32((reg(c, v0) + combate::escenario)));
    c.budget -= 19;
    li(c, a2, sp0 + 112u); CALL(0x002AD810u, 0x002935A4u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, ld32((reg(c, s2) + 80u)));
        c.f[1] = ld32((sp0 + 116u));
        c.f[0] = ld32((reg(c, v1) + 52u));
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
        c.budget -= 6;
        if ((c.fcr31 & kFpuCondition) == 0) {
            st32((reg(c, v1) + 52u), c.f[1]);
            c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            c.budget -= 2;
        }
    }
    c.budget -= 2;
    if (c.r[s1].d[0] == 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 64u));
        c.budget -= 1;
        c.f[20] = ld32((sp0));
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 6;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
    }
    c.f[12] = 0u;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    li(c, a1, 0u + 2030u);
    c.budget -= 5;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A6AA0u, 0x002935E8u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002A3B70u, 0x002935F0u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 80u), 0u);
    st32((sp0 + 92u), reg(c, v1));
    st32((sp0 + 84u), 0u);
    st32((sp0 + 88u), 0u);
    ld128((sp0 + 80u) & ~15u, c.r[v1]);
    st128((reg(c, s2) + 16848u) & ~15u, c.r[v1]);
    c.f[0] = ld32((reg(c, gp) - 30608u));
    st32((reg(c, s2) + 16860u), c.f[0]);
    c.r[v1].d[0] = ld16((reg(c, s0)));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 13;
    st16((reg(c, s0)), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
L_00293624:;
    c.r[v1].d[0] = ld8((reg(c, s2) + 1024u));
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 64u));
        c.budget -= 1;
        c.f[20] = ld32((sp0));
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 6;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
    }
    c.r[v0].sd[0] = sx(0x40800000u);
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    c.f[12] = reg(c, v0);
    c.budget -= 5;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x00293644u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
L_00293680:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029354Cu | kUnwind; return true; } goto L_0029354C; } }
}

// FUN_00293830: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 29E440, 2A6AA0. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_scripted_0D02_00293830(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    c.r[v0].d[0] = 0ull + 0ull;
    st64((sp0 + 32u), c.r[ra].d[0]);
    c.r[a3].d[0] = c.r[v0].d[0] << 48;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 8u), c.f[22]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 4u), c.f[21]);
    c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
    st32((sp0), c.f[20]);
    li(c, a2, 0u + 3330u);
    st32((reg(c, a0) + 40u), 0u);
    c.f[22] = c.f[12];
    st32((reg(c, a0) + 36u), 0u);
    c.f[21] = c.f[13];
    st8((reg(c, a0) + 32u), static_cast<std::uint8_t>(0u));
    c.f[20] = c.f[14];
    st32((reg(c, a0) + 20u), reg(c, v1));
    c.budget -= 21;
    li(c, a1, 0u + 8u); CALL(0x0029E440u, 0x00293884u);
    c.f[12] = 0u;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    li(c, a1, 0u + 2000u);
    c.budget -= 5;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A6AA0u, 0x00293898u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 48u), 0u);
    st32((sp0 + 60u), reg(c, v1));
    st32((sp0 + 52u), 0u);
    st32((sp0 + 56u), 0u);
    ld128((sp0 + 48u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 16848u) & ~15u, c.r[v1]);
    c.f[0] = ld32((reg(c, gp) - 30608u));
    st32((reg(c, s0) + 16860u), c.f[0]);
    st32((reg(c, s0) + 17712u), c.f[22]);
    st32((reg(c, s0) + 17716u), c.f[21]);
    st32((reg(c, s0) + 17720u), c.f[20]);
    st16((reg(c, s0) + 17696u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s0) + 16964u), static_cast<std::uint16_t>(0u));
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.f[21] = ld32((sp0 + 4u));
    c.f[20] = ld32((sp0));
    c.budget -= 21;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
}

// FUN_00293980: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 29E440, 2A6AA0. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_scripted_fall_0D01_00293980(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st64((sp0 + 16u), c.r[ra].d[0]);
    li(c, a2, 0u + 3329u);
    st128((sp0) & ~15u, c.r[s0]);
    li(c, a1, 0u + 8u);
    st32((reg(c, a0) + 40u), 0u);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    st32((reg(c, a0) + 36u), 0u);
    st8((reg(c, a0) + 32u), static_cast<std::uint8_t>(0u));
    st32((reg(c, a0) + 20u), reg(c, v0));
    c.r[v0].d[0] = 0ull + 0ull;
    c.r[a3].d[0] = c.r[v0].d[0] << 48;
    c.budget -= 15;
    c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48); CALL(0x0029E440u, 0x002939BCu);
    c.f[12] = 0u;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    li(c, a1, 0u + 170u);
    c.budget -= 5;
    li(c, a2, 0u + 1u); CALL(0x002A6AA0u, 0x002939D0u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 32u), 0u);
    st32((sp0 + 44u), reg(c, v1));
    st32((sp0 + 36u), 0u);
    st32((sp0 + 40u), 0u);
    ld128((sp0 + 32u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 16848u) & ~15u, c.r[v1]);
    c.f[0] = ld32((reg(c, gp) - 30608u));
    st32((reg(c, s0) + 16860u), c.f[0]);
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
}

// FUN_00293A10: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 29E440, 2A6AA0. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_scripted_0D00_00293A10(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st64((sp0 + 16u), c.r[ra].d[0]);
    li(c, a2, 0u + 3328u);
    st128((sp0) & ~15u, c.r[s0]);
    li(c, a1, 0u + 2u);
    st32((reg(c, a0) + 40u), 0u);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    st32((reg(c, a0) + 36u), 0u);
    st8((reg(c, a0) + 32u), static_cast<std::uint8_t>(0u));
    st32((reg(c, a0) + 20u), reg(c, v0));
    c.r[v0].d[0] = 0ull + 0ull;
    c.r[a3].d[0] = c.r[v0].d[0] << 48;
    c.budget -= 15;
    c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48); CALL(0x0029E440u, 0x00293A4Cu);
    c.f[12] = 0u;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    li(c, a1, 0u + 180u);
    c.budget -= 5;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A6AA0u, 0x00293A60u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 32u), 0u);
    st32((sp0 + 44u), reg(c, v1));
    st32((sp0 + 36u), 0u);
    st32((sp0 + 40u), 0u);
    ld128((sp0 + 32u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 16848u) & ~15u, c.r[v1]);
    c.f[0] = ld32((reg(c, gp) - 30608u));
    st32((reg(c, s0) + 16860u), c.f[0]);
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
}

// FUN_00293AA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 145610, 1479B0, 29DE50, 2B3C50, 323E30. Evidencia: traduccion. Confianza: baja.
bool fighter_update_follow_curve_0C00_00293AA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 208u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    st32((sp0 + 160u), 0u);
    li(c, v0, ld32((reg(c, a0) + 80u)));
    c.f[5] = ld32((reg(c, a0) + 17032u));
    st32((sp0 + 164u), 0u);
    c.f[3] = ld32((reg(c, a0) + 17028u));
    st32((sp0 + 168u), 0u);
    c.f[1] = ld32((reg(c, a0) + 17024u));
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 172u), reg(c, v1));
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    li(c, a0, sp0 + 112u);
    st128((sp0 + 160u) & ~15u, c.r[v0]);
    c.f[4] = ld32((sp0 + 168u));
    st32((sp0 + 124u), reg(c, v1));
    c.f[2] = ld32((sp0 + 164u));
    c.f[0] = ld32((sp0 + 160u));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 120u), c.f[4]);
    st32((sp0 + 116u), c.f[2]);
    c.budget -= 29;
    st32((sp0 + 112u), c.f[0]); CALL(0x00323E30u, 0x00293B14u);
    c.f[2] = ld32((reg(c, s0) + 17012u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[3] = reg(c, v0);
    c.r[v0].sd[0] = sx(0x3DCC0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    c.f[1] = reg(c, v0);
    c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
    st32((reg(c, s0) + 17012u), c.f[0]);
    li(c, v0, ld32((reg(c, s0) + 80u)));
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, s0) + 17024u) & ~15u, c.r[v0]);
    c.f[2] = ld32((reg(c, s0) + 17008u));
    c.f[0] = ld32((reg(c, s0) + 17012u));
    c.f[2] = fp::ee::div(c.fcr31, c.f[3], c.f[2]);
    c.f[12] = fp::ee::mul(c.fcr31, c.f[2], c.f[0]);
    c.f[20] = fp::ee::add(c.fcr31, c.f[1], c.f[12]);
    fpu_compare(c, fp::key(c.f[20]) < fp::key(c.f[3]));
    c.budget -= 20;
    if ((c.fcr31 & kFpuCondition) != 0) {
        li(c, a1, ld32((reg(c, s0) + 17004u)));
        li(c, a0, sp0 + 192u);
        c.budget -= 4;
        li(c, a2, 0u - 1u); CALL(0x001479B0u, 0x00293BF8u);
        li(c, a1, ld32((reg(c, s0) + 17004u)));
        c.f[12] = c.f[20];
        li(c, a0, sp0 + 176u);
        c.budget -= 5;
        li(c, a2, 0u - 1u); CALL(0x001479B0u, 0x00293C0Cu);
        c.r[v1].sd[0] = sx(0x3F800000u);
        c.r[v0].sd[0] = sx(0xBF800000u);
        st32((sp0 + 128u), 0u);
        c.f[1] = ld32((sp0 + 176u));
        st32((sp0 + 132u), reg(c, v0));
        c.f[0] = ld32((sp0 + 184u));
        st32((sp0 + 136u), 0u);
        li(c, a1, sp0 + 80u);
        st32((sp0 + 140u), reg(c, v1));
        li(c, a2, sp0 + 64u);
        li(c, s1, ld32((reg(c, s0) + 80u)));
        li(c, a3, sp0 + 128u);
        st32((sp0 + 96u), 0u);
        st32((sp0 + 100u), 0u);
        st32((sp0 + 104u), 0u);
        st32((sp0 + 108u), reg(c, v1));
        ld128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
        st128((sp0 + 96u) & ~15u, c.r[v0]);
        st32((sp0 + 64u), c.f[1]);
        st32((sp0 + 72u), c.f[0]);
        st32((sp0 + 76u), reg(c, v1));
        c.f[1] = ld32((sp0 + 96u));
        st32((sp0 + 92u), reg(c, v1));
        c.f[0] = ld32((sp0 + 104u));
        st32((sp0 + 68u), 0u);
        st32((sp0 + 84u), 0u);
        st32((sp0 + 80u), c.f[1]);
        c.budget -= 30;
        st32((sp0 + 88u), c.f[0]); CALL(0x00145610u, 0x00293C84u);
        c.f[0] = ld32((sp0 + 100u));
        st32((reg(c, s1) + 52u), c.f[0]);
        c.budget -= 4;
        st32((reg(c, s0) + 16920u), 0u);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00293BE0u | kUnwind; return true; }
    } else {
        c.f[20] = ld32((reg(c, s0) + 24u));
        li(c, a0, reg(c, s0) + 16224u);
        c.budget -= 4;
        li(c, a1, 0u + 11u); CALL(0x002B3C50u, 0x00293B74u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, reg(c, s0) + 16224u);
            c.budget -= 3;
            li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x00293CA0u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00293B88u | kUnwind; return true; } goto L_00293B88; } }
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 336u));
            c.budget -= 4;
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00293B88u | kUnwind; return true; }
        } else {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 328u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
L_00293B88:;
        li(c, a0, reg(c, s0) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x00293B94u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v1].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v1) - 288u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
        c.f[1] = ld32((reg(c, s0) + 16920u));
        c.r[v1].sd[0] = sx(0x41400000u);
        c.f[0] = reg(c, v1);
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 8;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s0) + 16920u), c.f[1]);
            if (t) {
                c.r[ra].d[0] = ld64((sp0 + 48u));
                c.budget -= 1;
                c.f[20] = ld32((sp0));
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 5;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 208u);  c.pc = to; return true; }
            }
        }
        c.r[v0].sd[0] = sx(0x40800000u);
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.f[12] = reg(c, v0);
        c.budget -= 5;
        c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x00293BDCu);
        st32((reg(c, s0) + 17004u), 0u);
        c.budget -= 1;
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 208u);  c.pc = to; return true; }
}

// FUN_00293CD0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 147860, 147890, 29E440, 2A3B70, 2A6AA0. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_follow_curve_0C00_00293CD0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st8((reg(c, a0) + 17040u), static_cast<std::uint8_t>(reg(c, a2)));
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull;
    st32((reg(c, a0) + 40u), 0u);
    li(c, a2, 0u + 3072u);
    st32((reg(c, a0) + 36u), 0u);
    li(c, a1, 0u + 2u);
    st8((reg(c, a0) + 32u), static_cast<std::uint8_t>(0u));
    st32((reg(c, a0) + luchador::escala_tiempo), reg(c, v0));
    c.r[v0].d[0] = 0ull + 0ull;
    c.r[a3].d[0] = c.r[v0].d[0] << 48;
    c.budget -= 18;
    c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48); CALL(0x0029E440u, 0x00293D18u);
    c.f[12] = 0u;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    li(c, a1, 0u + 90u);
    c.budget -= 5;
    li(c, a2, 0u + 1u); CALL(0x002A6AA0u, 0x00293D2Cu);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 48u), 0u);
    st32((sp0 + 60u), reg(c, v0));
    st32((sp0 + 52u), 0u);
    st32((sp0 + 56u), 0u);
    ld128((sp0 + 48u) & ~15u, c.r[v0]);
    st128((reg(c, s1) + luchador::vel_x) & ~15u, c.r[v0]);
    c.f[0] = ld32((reg(c, gp) - 30608u));
    st32((reg(c, s1) + 16860u), c.f[0]);
    st8((reg(c, s1) + 17073u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s1) + 17004u), reg(c, s0));
    c.budget -= 13;
    li(c, a0, ld32((reg(c, s1) + 17004u))); CALL(0x00147890u, 0x00293D60u);
    st32((reg(c, s1) + 17008u), c.f[0]);
    li(c, a1, ld32((reg(c, s1) + 17004u)));
    c.budget -= 4;
    li(c, a0, sp0 + 80u); CALL(0x00147860u, 0x00293D70u);
    ld128((sp0 + 80u) & ~15u, c.r[v1]);
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    li(c, v0, ld32((reg(c, s1) + luchador::puntero_nodo)));
    c.budget -= 5;
    st128((reg(c, v0) + 48u) & ~15u, c.r[v1]); CALL(0x002A3B70u, 0x00293D84u);
    st32((reg(c, s1) + 17012u), 0u);
    li(c, v1, ld32((reg(c, s1) + luchador::puntero_nodo)));
    ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
    st128((reg(c, s1) + 17024u) & ~15u, c.r[v1]);
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 112u);  c.pc = to; return true; }
}

// FUN_002941E0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1F6830, 1F9F90, 27B9C0, 27BA70, 28A690, 28D450, 28FDD0, 29DE50, 29DFB0, 2A7080, 2A74B0, 2AE9A0, 2B0C20, 2B3C50, 2B4550, 2B4580, 2B4CD0, 322CE0; 3 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool fighter_update_revive_0901_002941E0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 336u); sp0 = reg(c, sp);
    st64((sp0 + 80u), c.r[ra].d[0]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    li(c, s2, reg(c, s3) + 16924u);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 12u), c.f[23]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    c.r[v0].d[0] = ld8((reg(c, a0) + 16924u));
    c.budget -= 15;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s3) + 16925u);  if (t) { goto L_00294630; } }
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v0].d[0] = ld16((reg(c, v0) - 1280u));
    c.budget -= 4;
    { const bool t = c.r[v0].sd[0] < 0; c.f[1] = ld32((reg(c, s3) + 16868u));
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
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 3;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00294630; } }
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
    li(c, a1, 0u + 48u);
    c.budget -= 4;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A74B0u, 0x00294270u);
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, 0u + 20u); CALL(0x002A7080u, 0x0029427Cu);
    li(c, a0, ld32((reg(c, s3) + 16620u)));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_00294714; } }
    c.r[a1].sd[0] = sx(0x00470000u);
    li(c, a1, reg(c, a1) - 3004u);
    c.r[v0].d[0] = ld16((reg(c, a1) + 2u));
    c.budget -= 5;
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
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 220u)));
    c.budget -= 4;
    c.r[a1].d[0] = ld8((reg(c, a1))); VCALL(0x002942D4u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld8((reg(c, s3) + 17041u));  if (t) { goto L_00294718; } }
L_002942DC:;
    c.r[v0].d[0] = ld8((reg(c, v0) + 2228u));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        li(c, a0, reg(c, s3) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 4u); CALL(0x002B3C50u, 0x002942F4u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.budget -= 2;
            li(c, a0, reg(c, s3) + 16224u); CALL(0x002B4550u, 0x00294304u);
            c.r[v0].sd[0] = sx(0x3F000000u);
            li(c, a0, reg(c, s3) + 16224u);
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(0x002B4580u, 0x00294318u);
            c.budget -= 2;
            { const bool t = 0ull == 0ull; li(c, s0, ld32((reg(c, s3) + 80u)));  if (t) { goto L_00294330; } }
        }
        c.f[12] = 0u;
        c.budget -= 3;
        li(c, a0, reg(c, s3) + 16224u); CALL(0x002B4580u, 0x0029432Cu);
    }
L_0029432C:;
    li(c, s0, ld32((reg(c, s3) + 80u)));
    c.budget -= 1;
L_00294330:;
    c.budget -= 2;
    li(c, a0, sp0 + 272u); CALL(0x00322CE0u, 0x00294338u);
    ld128((reg(c, s0)) & ~15u, c.r[t2]);
    c.r[t1].sd[0] = sx(0x3F800000u);
    li(c, t3, sp0 + 272u);
    st32((sp0 + 112u), 0u);
    st32((sp0 + 116u), 0u);
    li(c, a1, sp0 + 256u);
    st32((sp0 + 120u), reg(c, t1));
    li(c, a2, 0u + 21u);
    st32((sp0 + 124u), 0u);
    ld128((sp0 + 112u) & ~15u, c.r[v1]);
    st128((reg(c, t3)) & ~15u, c.r[t2]);
    ld128((reg(c, s0) + 16u) & ~15u, c.r[t2]);
    st32((sp0 + 148u), 0u);
    st32((sp0 + 152u), 0u);
    st32((sp0 + 144u), reg(c, t1));
    st32((sp0 + 156u), 0u);
    st32((sp0 + 128u), 0u);
    st128((reg(c, t3) + 16u) & ~15u, c.r[t2]);
    ld128((reg(c, s0) + 32u) & ~15u, c.r[t2]);
    st32((sp0 + 132u), reg(c, t1));
    st32((sp0 + 136u), 0u);
    st32((sp0 + 140u), 0u);
    ld128((sp0 + 144u) & ~15u, c.r[t0]);
    ld128((sp0 + 128u) & ~15u, c.r[a0]);
    st128((reg(c, t3) + 32u) & ~15u, c.r[t2]);
    ld128((reg(c, s0) + 48u) & ~15u, c.r[t2]);
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    st128((reg(c, t3) + 48u) & ~15u, c.r[t2]);
    st128((sp0 + 304u) & ~15u, c.r[v1]);
    ld128((sp0 + 320u) & ~15u, c.r[v1]);
    st32((sp0 + 268u), reg(c, t1));
    st32((sp0 + 256u), 0u);
    st32((sp0 + 260u), 0u);
    st32((sp0 + 264u), 0u);
    st128((sp0 + 272u) & ~15u, c.r[t0]);
    st128((sp0 + 288u) & ~15u, c.r[a0]);
    st128((sp0 + 256u) & ~15u, c.r[v1]);
    li(c, a0, ld32((reg(c, v0) + 1976u)));
    c.budget -= 40;
    c.r[a3].d[0] = 0ull + 0ull; CALL(0x0028FDD0u, 0x002943D8u);
    c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    if (c.r[s0].d[0] != 0ull) {
        li(c, a0, reg(c, s3) + 192u);
        c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 4;
        li(c, a2, 0u + 21u); CALL(0x001F9F90u, 0x002943F4u);
        li(c, t9, ld32((reg(c, s0) + 144u)));
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        li(c, t9, ld32((reg(c, t9) + 100u)));
        c.budget -= 5;
        li(c, a1, sp0 + 272u); VCALL(0x00294408u);
        c.budget -= 2;
        li(c, a0, reg(c, s3) + 192u); CALL(0x001F6830u, 0x00294410u);
        c.r[v1].sd[0] = sx(0x3F800000u);
        st32((sp0 + 240u), 0u);
        st32((sp0 + 252u), reg(c, v1));
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        st32((sp0 + 244u), 0u);
        li(c, a1, 0u + 3u);
        st32((sp0 + 248u), 0u);
        ld128((reg(c, v0)) & ~15u, c.r[v0]);
        st128((sp0 + 240u) & ~15u, c.r[v0]);
        li(c, t9, ld32((reg(c, s0) + 144u)));
        li(c, t9, ld32((reg(c, t9) + 88u)));
        c.budget -= 13;
        li(c, a2, sp0 + 240u); VCALL(0x00294444u);
    }
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    li(c, a0, ld32((reg(c, v0) + combate::escenario)));
    c.budget -= 4;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_00294728; } }
    li(c, a2, ld32((reg(c, s3) + 80u)));
    c.r[v0].sd[0] = sx(0x41F00000u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    li(c, a1, sp0 + 96u);
    c.f[12] = reg(c, v0);
    st32((sp0 + 108u), reg(c, v1));
    st32((sp0 + 96u), 0u);
    st32((sp0 + 100u), 0u);
    st32((sp0 + 104u), 0u);
    ld128((reg(c, a2) + 48u) & ~15u, c.r[v0]);
    c.budget -= 12;
    st128((sp0 + 96u) & ~15u, c.r[v0]); CALL(0x002AE9A0u, 0x00294484u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, v0, ld32((reg(c, gp) - 28968u)));  if (t) { goto L_0029472C; } }
L_0029448C:;
    c.r[v1].sd[0] = sx(0x3F000000u);
    c.f[2] = ld32((reg(c, v0) - 1264u));
    li(c, a0, reg(c, s3) + 192u);
    c.f[1] = reg(c, v1);
    li(c, a1, 0u + 10u);
    li(c, a2, sp0 + 208u);
    li(c, a3, sp0 + 192u);
    c.f[0] = c.f[2] ^ fp::kSign;
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 204u), reg(c, v0));
    st32((sp0 + 220u), reg(c, v0));
    st32((sp0 + 192u), c.f[2]);
    st32((sp0 + 196u), c.f[2]);
    st32((sp0 + 200u), c.f[2]);
    st32((sp0 + 208u), c.f[0]);
    st32((sp0 + 212u), c.f[0]);
    c.budget -= 19;
    st32((sp0 + 216u), c.f[0]); CALL(0x0028D450u, 0x002944D8u);
    li(c, v1, 0u + 2u);
    li(c, v0, 0u + 8u);
    st16((reg(c, s3) + 13232u), static_cast<std::uint16_t>(reg(c, v1)));
    st16((reg(c, s3) + 13244u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s3) + 13234u), static_cast<std::uint16_t>(reg(c, v0)));
    st16((reg(c, s3) + 13236u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[v0].d[0] = ld8((reg(c, s3) + 17041u));
    c.budget -= 9;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00294570; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st16((reg(c, s3) + 16292u), static_cast<std::uint16_t>(reg(c, v1)));  if (t) { goto L_00294570; } }
L_00294504:;
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v1].sd[0] = sx(0x3F000000u);
    c.f[2] = ld32((reg(c, v0) - 1256u));
    li(c, a0, reg(c, s3) + 192u);
    c.f[1] = reg(c, v1);
    li(c, a1, 0u + 10u);
    li(c, a2, sp0 + 176u);
    li(c, a3, sp0 + 160u);
    c.f[0] = c.f[2] ^ fp::kSign;
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 172u), reg(c, v0));
    st32((sp0 + 188u), reg(c, v0));
    st32((sp0 + 160u), c.f[2]);
    st32((sp0 + 164u), c.f[2]);
    st32((sp0 + 168u), c.f[2]);
    st32((sp0 + 176u), c.f[0]);
    st32((sp0 + 180u), c.f[0]);
    c.budget -= 20;
    st32((sp0 + 184u), c.f[0]); CALL(0x0028D450u, 0x00294554u);
    li(c, v1, 0u + 2u);
    li(c, v0, 0u + 8u);
    st16((reg(c, s3) + 13232u), static_cast<std::uint16_t>(reg(c, v1)));
    st16((reg(c, s3) + 13244u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s3) + 13234u), static_cast<std::uint16_t>(reg(c, v0)));
    st16((reg(c, s3) + 13236u), static_cast<std::uint16_t>(reg(c, v0)));
    st16((reg(c, s3) + 16292u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 7;
L_00294570:;
    li(c, v0, 0u + 1u);
    st8((reg(c, s3) + 13216u), static_cast<std::uint8_t>(reg(c, v0)));
    c.r[v0].d[0] = ld8((reg(c, s3) + 17041u));
    c.budget -= 5;
    if (c.r[v0].d[0] != 0ull) {
        c.f[0] = 0u;
        c.budget -= 3;
        st32((reg(c, s3) + 16224u), c.f[0]);
    } else {
        c.r[v0].sd[0] = sx(0x00470000u);
        c.f[0] = ld32((reg(c, v0) - 1288u));
        st32((reg(c, s3) + 16224u), c.f[0]);
        c.budget -= 3;
    }
    c.budget -= 2;
    li(c, a0, reg(c, s3) + 16224u); CALL(0x002B4CD0u, 0x002945A4u);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v1].sd[0] = sx(0x00470000u);
    c.f[23] = ld32((reg(c, v0) - 1248u));
    c.r[a0].sd[0] = sx(0x00470000u);
    c.f[3] = ld32((reg(c, v1) - 1248u));
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[22] = ld32((reg(c, v0) - 1232u));
    c.r[v1].sd[0] = sx(0x00470000u);
    c.f[2] = ld32((reg(c, v1) - 1232u));
    st32((reg(c, s3) + 16228u), c.f[3]);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[1] = ld32((reg(c, v0) - 1240u));
    c.r[v1].sd[0] = sx(0x00470000u);
    c.f[21] = ld32((reg(c, v1) - 1224u));
    st32((reg(c, s3) + 16236u), c.f[2]);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[0] = ld32((reg(c, v0) - 1224u));
    c.r[v1].sd[0] = sx(0x00470000u);
    st32((reg(c, s3) + 16232u), c.f[1]);
    c.f[1] = ld32((reg(c, v1) - 1216u));
    st32((reg(c, s3) + 16272u), c.f[0]);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[0] = ld32((reg(c, v0) - 1208u));
    st32((reg(c, s3) + 16276u), c.f[1]);
    st32((reg(c, s3) + 16240u), c.f[0]);
    c.r[v0].d[0] = ld8((reg(c, s3) + 17041u));
    c.budget -= 28;
    { const bool t = c.r[v0].d[0] != 0ull; c.f[20] = ld32((reg(c, a0) - 1216u));
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x002B0C20u, 0x00294748u);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0028A690u, 0x00294750u);
            c.r[a1].d[0] = ld16((reg(c, v0) + 60u));
            c.r[v1].sd[0] = sx(0x3F800000u);
            li(c, t1, ld32((reg(c, s3) + 80u)));
            c.f[14] = c.f[20];
            li(c, a0, ld32((reg(c, gp) - 28968u)));
            c.f[15] = c.f[21];
            c.f[16] = c.f[23];
            li(c, a2, sp0 + 224u);
            c.f[17] = c.f[22];
            c.r[a3].d[0] = 0ull + 0ull;
            li(c, t0, 0u + 1u);
            c.r[v0].sd[0] = sx(0x80000000u);
            c.f[13] = reg(c, v0);
            st32((sp0 + 236u), reg(c, v1));
            st32((sp0 + 224u), 0u);
            c.r[v0].sd[0] = sx(0x00470000u);
            st32((sp0 + 228u), 0u);
            c.f[12] = ld32((reg(c, v0) - 1264u));
            st32((sp0 + 232u), 0u);
            ld128((reg(c, t1) + 48u) & ~15u, c.r[v0]);
            c.budget -= 22;
            st128((sp0 + 224u) & ~15u, c.r[v0]); CALL(0x0027BA70u, 0x002947A8u);
            c.budget -= 2;
            li(c, v0, 0u + 1u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029462Cu | kUnwind; return true; }
        } else {
            c.r[v0].sd[0] = sx(0x3D230000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
            c.f[12] = reg(c, v0);
            c.budget -= 5;
            li(c, a0, ld32((reg(c, gp) - 28968u))); CALL(0x0027B9C0u, 0x00294628u);
            li(c, v0, 0u + 1u);
            c.budget -= 1;
        }
    }
    st8((reg(c, s2)), static_cast<std::uint8_t>(reg(c, v0)));
    c.budget -= 1;
L_00294630:;
    c.r[v0].d[0] = ld8((reg(c, s1)));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].sd[0] = sx(0x00470000u);
        c.r[v0].d[0] = ld16((reg(c, v0) - 1272u));
        c.budget -= 4;
        { const bool t = c.r[v0].sd[0] < 0; c.f[1] = ld32((reg(c, s3) + 16868u));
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
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 3;
        if ((c.fcr31 & kFpuCondition) == 0) {
            st8((reg(c, s3) + 13216u), static_cast<std::uint8_t>(0u));
            li(c, v0, 0u + 1u);
            st8((reg(c, s1)), static_cast<std::uint8_t>(reg(c, v0)));
            c.budget -= 3;
        }
    }
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v0].d[0] = ld16((reg(c, v0) - 1856u));
    c.budget -= 4;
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
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v0].d[0] = ld16((reg(c, v0) - 1880u));
    c.budget -= 4;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[13] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[13] = fp::cvt_s_w(c.f[0]);
        c.f[13] = fp::ee::add(c.fcr31, c.f[13], c.f[13]);
        c.budget -= 7;
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x0029DFB0u, 0x00294704u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x40800000u);
        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
        c.f[12] = reg(c, v0);
        c.budget -= 5;
        c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x002947C4u);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0029470Cu | kUnwind; return true; }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 10;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
L_00294714:;
    c.r[v0].d[0] = ld8((reg(c, s3) + 17041u));
    c.budget -= 1;
L_00294718:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029432Cu | kUnwind; return true; } goto L_0029432C; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, v0, ld32((reg(c, gp) - 28968u)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002942DCu | kUnwind; return true; } goto L_002942DC; } }
L_00294728:;
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    c.budget -= 1;
L_0029472C:;
    c.r[v0].d[0] = ld8((reg(c, v0) + 2234u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00294504u | kUnwind; return true; } goto L_00294504; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].sd[0] = sx(0x00470000u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029448Cu | kUnwind; return true; } goto L_0029448C; } }
}

// FUN_00294800: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 28F6B0, 29E440, 2A3B70, 2A6AA0, 2B3860, 2B3C30, 2B42D0, 2B42E0, 2B4550, 3B5340. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_revive_0901_00294800(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    c.r[v0].d[0] = c.r[a1].d[0] & 255ull;
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 10;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = 0ull + 0ull;  if (t) { goto L_00294884; } }
    c.r[v1].d[0] = ld16((reg(c, gp) - 30440u));
    c.r[v0].d[0] = ld16((reg(c, s2) + luchador::accion));
    c.budget -= 4;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        c.budget -= 2;
        li(c, a0, reg(c, s2) + luchador::estado); CALL(0x002B4550u, 0x00294854u);
        c.r[v0].sd[0] = sx(0x00470000u);
        c.f[1] = ld32((reg(c, v0) + 72u));
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 5;
        { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00294838u | kUnwind; return true; } goto L_00294838; } }
        c.r[v0].sd[0] = sx(0x00480000u);
        li(c, a0, reg(c, s2) + 16532u);
        c.r[a1].d[0] = ld16((reg(c, v0) + 1784u));
        c.budget -= 5;
        c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll); CALL(0x003B5340u, 0x0029487Cu);
        c.budget -= 2;
        { const bool t = 0ull == 0ull; st8((reg(c, s2) + 17041u), static_cast<std::uint8_t>(0u));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029483Cu | kUnwind; return true; } goto L_0029483C; } }
    }
L_00294838:;
    st8((reg(c, s2) + 17041u), static_cast<std::uint8_t>(0u));
    c.budget -= 1;
L_0029483C:;
    c.budget -= 2;
    { const bool t = c.r[s0].d[0] != 0ull;  if (t) { goto L_0029491C; } }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
L_00294884:;
    c.budget -= 2;
    CALL(0x002A3B70u, 0x0029488Cu);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v0].d[0] = ld16((reg(c, v0) - 352u));
    c.budget -= 4;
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
    c.budget -= 2;
    li(c, a0, reg(c, s2) + luchador::estado); CALL(0x002B42E0u, 0x002948CCu);
    c.budget -= 2;
    c.r[a0].d[0] = ld16((reg(c, s2) + 16524u)); CALL(0x002B3860u, 0x002948D4u);
    c.budget -= 2;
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
    c.budget -= 2;
    li(c, a0, reg(c, s2) + luchador::estado); CALL(0x002B42D0u, 0x0029490Cu);
    li(c, v0, 0u + 1u);
    c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st8((reg(c, s2) + 17041u), static_cast<std::uint8_t>(reg(c, v0)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029483Cu | kUnwind; return true; } goto L_0029483C; } }
L_0029491C:;
    st32((reg(c, s2) + 40u), 0u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((reg(c, s2) + 36u), 0u);
    li(c, a3, 0u + 4u);
    st8((reg(c, s2) + 32u), static_cast<std::uint8_t>(0u));
    li(c, a2, 0u + 2305u);
    st32((reg(c, s2) + luchador::escala_tiempo), reg(c, v0));
    li(c, a1, 0u + 3u);
    c.budget -= 10;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0029E440u, 0x00294944u);
    c.f[12] = 0u;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    li(c, a1, 0u + 130u);
    c.budget -= 5;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A6AA0u, 0x00294958u);
    c.budget -= 2;
    li(c, a0, reg(c, s2) + 15104u); CALL(0x0028F6B0u, 0x00294960u);
    li(c, v1, 0u + 1u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st8((reg(c, s2) + 15108u), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    st8((reg(c, s2) + 16928u), static_cast<std::uint8_t>(0u));
    st16((reg(c, s2) + luchador::golpes_seguidos), static_cast<std::uint16_t>(0u));
    st8((reg(c, s2) + 17216u), static_cast<std::uint8_t>(reg(c, v1)));
    st8((reg(c, s2) + 17296u), static_cast<std::uint8_t>(reg(c, v1)));
    st8((reg(c, s2) + 17217u), static_cast<std::uint8_t>(reg(c, v1)));
    st32((sp0 + 76u), reg(c, v0));
    st32((sp0 + 64u), 0u);
    c.r[v0].sd[0] = sx(0x00470000u);
    st8((reg(c, s2) + 17297u), static_cast<std::uint8_t>(reg(c, v1)));
    st32((sp0 + 68u), 0u);
    st32((sp0 + 72u), 0u);
    ld128((sp0 + 64u) & ~15u, c.r[v1]);
    c.r[v0].d[0] = ld16((reg(c, v0) - 1200u));
    st128((reg(c, s2) + luchador::vel_x) & ~15u, c.r[v1]);
    c.f[0] = ld32((reg(c, gp) - 30608u));
    c.budget -= 21;
    { const bool t = c.r[v0].sd[0] < 0; st32((reg(c, s2) + 16860u), c.f[0]);
        if (!t) {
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
    }
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
    c.budget -= 5;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.budget -= 2;
        st32((reg(c, s2) + luchador::tiempo_invulnerable), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00294A04u | kUnwind; return true; }
    } else {
        c.f[0] = ld32((reg(c, s2) + luchador::tiempo_invulnerable));
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 4;
        if (!(!(c.fcr31 & kFpuCondition))) {
            st32((reg(c, s2) + luchador::tiempo_invulnerable), c.f[1]);
            c.budget -= 1;
        }
    }
    li(c, a0, reg(c, s2) + luchador::estado);
    c.budget -= 3;
    li(c, a1, 0u + 15u); CALL(0x002B3C30u, 0x00294A10u);
    li(c, a0, reg(c, s2) + luchador::estado);
    c.budget -= 3;
    li(c, a1, 0u + 16u); CALL(0x002B3C30u, 0x00294A1Cu);
    li(c, a0, reg(c, s2) + luchador::estado);
    c.budget -= 3;
    li(c, a1, 0u + 17u); CALL(0x002B3C30u, 0x00294A28u);
    c.budget -= 2;
    st8((reg(c, s2) + 16984u), static_cast<std::uint8_t>(0u));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00294844u | kUnwind; return true; }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
}

// FUN_00294A50: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CF48, 137CA0, 137DB0, 160E00, 1AF5B0, 1C6D00, 1F6830, 1F9F90, 292B50, 29DE50, 2A6E50, 2A72F0, 2B3C50, 2B43A0, 2B4550, 2B4740; 7 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool fighter_update_aura_0900_00294A50(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 416u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    c.r[v1].d[0] = ld8((reg(c, v1) + combate::control_bloqueado));
    c.budget -= 11;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            st32((reg(c, s2) + 40u), 0u);
            c.r[v1].sd[0] = sx(0x3F800000u);
            st32((reg(c, s2) + 36u), 0u);
            c.r[s1].d[0] = 0ull + 0ull;
            st8((reg(c, s2) + 32u), static_cast<std::uint8_t>(0u));
            st32((reg(c, s2) + 20u), reg(c, v1));
            li(c, v1, ld32((reg(c, gp) - 28968u)));
            li(c, v1, ld32((reg(c, v1) + combate::hud)));
            c.budget -= 10;
            { const bool t = c.r[v1].d[0] == 0ull; c.r[s0].d[0] = 0ull + 0ull;
                if (!t) {
                    li(c, a0, ld32((reg(c, v1) + hud::reloj)));
                    c.budget -= 3;
                    if (c.r[a0].d[0] != 0ull) {
                        c.budget -= 2;
                        CALL(0x001C6D00u, 0x00294AB8u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                            c.budget -= 1;
                        }
                    }
                }
            }
            c.budget -= 2;
            if (c.r[s0].d[0] != 0ull) {
                c.r[v0].sd[0] = sx(0x40400000u);
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                c.f[12] = reg(c, v0);
                c.budget -= 5;
                c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x00294B08u);
                c.budget -= 2;
                c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00294ACCu | kUnwind; return true; }
            }
            c.budget -= 2;
            { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_00294B10; } }
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 64u));
            c.f[21] = ld32((sp0 + 4u));
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            c.f[20] = ld32((sp0));
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 7;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 416u);  c.pc = to; return true; }
        }
    }
    c.r[v0].sd[0] = sx(0x40800000u);
    c.f[12] = reg(c, v0);
    c.budget -= 4;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x00294AECu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.budget -= 1;
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 416u);  c.pc = to; return true; }
L_00294B10:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00292B50u, 0x00294B18u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        li(c, a0, ld32((reg(c, s2) + 16620u)));
        c.budget -= 3;
        { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_0029502C; } }
        c.r[a1].sd[0] = sx(0x00470000u);
        li(c, a1, reg(c, a1) - 3008u);
        c.r[v0].d[0] = ld16((reg(c, a1) + 2u));
        c.budget -= 5;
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
        li(c, t9, ld32((reg(c, a0) + 56u)));
        li(c, t9, ld32((reg(c, t9) + 220u)));
        c.budget -= 4;
        c.r[a1].d[0] = ld8((reg(c, a1))); VCALL(0x00294B78u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[a0].d[0] = c.r[s2].d[0] + 0ull;  if (t) { goto L_00295030; } }
L_00294B80:;
        c.budget -= 2;
        li(c, a0, reg(c, s2) + 16224u); CALL(0x002B4550u, 0x00294B88u);
        c.r[v0].sd[0] = sx(0x43480000u);
        c.f[1] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 6;
        { const bool t = !(c.fcr31 & kFpuCondition); li(c, v1, 0u + 1u);
            if (!t) {
                c.r[v1].d[0] = 0ull + 0ull;
                c.budget -= 1;
            }
        }
        c.r[v0].d[0] = c.r[v1].d[0] & 255ull;
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.f[20] = ld32((reg(c, s2) + 24u));
            li(c, a0, reg(c, s2) + 16224u);
            c.budget -= 4;
            li(c, a1, 0u + 11u); CALL(0x002B3C50u, 0x00294BC0u);
            c.budget -= 2;
            if (c.r[v0].d[0] == 0ull) {
                li(c, a0, reg(c, s2) + 16224u);
                c.budget -= 3;
                li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x00295068u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00294BD4u | kUnwind; return true; } goto L_00294BD4; } }
                c.r[v0].sd[0] = sx(0x00470000u);
                c.f[0] = ld32((reg(c, v0) - 336u));
                c.budget -= 4;
                c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00294BD4u | kUnwind; return true; }
            } else {
                c.r[v0].sd[0] = sx(0x00470000u);
                c.f[0] = ld32((reg(c, v0) - 328u));
                c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                c.budget -= 3;
            }
L_00294BD4:;
            li(c, a0, reg(c, s2) + 16224u);
            c.budget -= 3;
            li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x00294BE0u);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                c.r[v0].sd[0] = sx(0x00470000u);
                c.f[0] = ld32((reg(c, v0) - 288u));
                c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                c.budget -= 3;
            }
            c.budget -= 2;
            li(c, a0, reg(c, s2) + 16224u); CALL(0x002B4740u, 0x00294BFCu);
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[2] = ld32((reg(c, v0) - 1416u));
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[1] = ld32((reg(c, v0) - 1416u));
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
            c.budget -= 7;
            { const bool t = (c.fcr31 & kFpuCondition) != 0; c.f[21] = c.f[0];
                if (!t) {
                    c.f[21] = c.f[2];
                    c.budget -= 1;
                }
            }
            c.r[v0].sd[0] = sx(0x00470000u);
            c.r[v1].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 1424u));
            fpu_compare(c, fp::key(c.f[21]) < fp::key(c.f[0]));
            c.budget -= 6;
            { const bool t = !(c.fcr31 & kFpuCondition); c.f[1] = ld32((reg(c, v1) - 1424u));
                if (!t) {
                    c.f[21] = c.f[1];
                    c.budget -= 1;
                }
            }
            c.r[v1].sd[0] = sx(0x00470000u);
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[1] = ld32((reg(c, v1) - 1408u));
            c.f[0] = ld32((reg(c, v0) - 1400u));
            c.budget -= 6;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]); CALL(0x0011CF48u, 0x00294C50u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            li(c, a0, reg(c, s2) + 16224u);
            c.f[1] = reg(c, v0);
            c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[21]);
            c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 8;
            c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]); CALL(0x002B43A0u, 0x00294C70u);
        }
L_00294C70:;
        c.f[20] = ld32((reg(c, s2) + 24u));
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 4;
        li(c, a1, 0u + 11u); CALL(0x002B3C50u, 0x00294C80u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, reg(c, s2) + 16224u);
            c.budget -= 3;
            li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x0029508Cu);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00294C94u | kUnwind; return true; } goto L_00294C94; } }
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 336u));
            c.budget -= 4;
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00294C94u | kUnwind; return true; }
        } else {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 328u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
L_00294C94:;
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x00294CA0u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v1].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v1) - 288u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
        c.f[0] = ld32((reg(c, s2) + 16920u));
        c.r[v1].sd[0] = sx(0x41200000u);
        c.f[1] = reg(c, v1);
        c.r[a0].d[0] = 0ull + 0ull;
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
        c.budget -= 8;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s2) + 16920u), c.f[0]);
            if (!t) {
                fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
                c.budget -= 3;
                { const bool t = (c.fcr31 & kFpuCondition) != 0; c.r[a0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                    if (!t) {
                        { bool again;
                        do {
                            c.f[0] = ld32((reg(c, s2) + 16920u));
                            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
                            st32((reg(c, s2) + 16920u), c.f[0]);
                            c.budget -= 7;
                            again = !(c.fcr31 & kFpuCondition);
                            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00294CE0u | kUnwind; return true; } }
                        } while (again); }
                        c.budget -= 1;
                    }
                }
            }
        }
        c.budget -= 2;
        if (c.r[a0].d[0] == 0ull) {
            c.r[ra].d[0] = ld64((sp0 + 64u));
            c.budget -= 1;
            c.f[21] = ld32((sp0 + 4u));
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            c.f[20] = ld32((sp0));
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 7;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 416u);  c.pc = to; return true; }
        }
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        li(c, a1, 0u + 27u);
        c.r[a2].d[0] = 0ull + 0ull;
        li(c, a0, ld32((reg(c, v0) + 1976u)));
        li(c, a3, ld32((reg(c, v0) + 120u)));
        li(c, t9, ld32((reg(c, a0) + 56u)));
        li(c, t9, ld32((reg(c, t9) + 128u)));
        c.budget -= 9;
        c.r[t0].d[0] = 0ull + 0ull; VCALL(0x00294D2Cu);
        c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 3;
        if (c.r[s0].d[0] != 0ull) {
            li(c, a0, reg(c, s2) + 192u);
            c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 4;
            li(c, a2, 0u + 27u); CALL(0x001F9F90u, 0x00294D48u);
            li(c, v1, ld32((reg(c, s2) + 80u)));
            c.r[v0].sd[0] = sx(0x3F800000u);
            li(c, a0, sp0 + 144u);
            st32((sp0 + 316u), reg(c, v0));
            st32((sp0 + 304u), 0u);
            st32((sp0 + 308u), 0u);
            st32((sp0 + 312u), 0u);
            ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
            c.budget -= 10;
            st128((sp0 + 304u) & ~15u, c.r[v0]); CALL(0x00137DB0u, 0x00294D70u);
            li(c, a0, sp0 + 144u);
            c.budget -= 3;
            li(c, a1, sp0 + 304u); CALL(0x00160E00u, 0x00294D7Cu);
            c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a0, sp0 + 320u); CALL(0x00137CA0u, 0x00294D88u);
            li(c, t9, ld32((reg(c, s0) + 144u)));
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            li(c, t9, ld32((reg(c, t9) + 100u)));
            c.budget -= 5;
            li(c, a1, sp0 + 320u); VCALL(0x00294D9Cu);
            c.budget -= 2;
            li(c, a0, reg(c, s2) + 192u); CALL(0x001F6830u, 0x00294DA4u);
            c.r[v1].sd[0] = sx(0x3F800000u);
            st32((sp0 + 384u), 0u);
            st32((sp0 + 396u), reg(c, v1));
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            st32((sp0 + 388u), 0u);
            li(c, a1, 0u + 3u);
            st32((sp0 + 392u), 0u);
            ld128((reg(c, v0)) & ~15u, c.r[v0]);
            st128((sp0 + 384u) & ~15u, c.r[v0]);
            li(c, t9, ld32((reg(c, s0) + 144u)));
            li(c, t9, ld32((reg(c, t9) + 88u)));
            c.budget -= 13;
            li(c, a2, sp0 + 384u); VCALL(0x00294DD8u);
            li(c, v1, ld32((reg(c, s2) + 1084u)));
            li(c, v0, 0u + 2u);
            c.budget -= 4;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                li(c, v0, 0u + 3u);
                c.budget -= 3;
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    li(c, v0, 0u + 1u);
                    c.budget -= 3;
                    if (c.r[v1].d[0] != c.r[v0].d[0]) {
                        c.budget -= 2;
                        if (c.r[v1].d[0] != 0ull) {
                            c.budget -= 2;
                            { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull | 65535ull;  if (t) { goto L_00294E24; } }
                        }
                    }
                }
                c.budget -= 2;
                { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull + 0ull;  if (t) { goto L_00294E28; } }
            }
            c.budget -= 2;
            { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { goto L_00294E28; } }
L_00294E24:;
            c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
            c.budget -= 1;
L_00294E28:;
            c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
            li(c, a1, 0u + 1000u);
            st8((sp0 + 415u), static_cast<std::uint8_t>(reg(c, v0)));
            li(c, t9, ld32((reg(c, s0) + 144u)));
            li(c, t9, ld32((reg(c, t9) + 88u)));
            c.budget -= 9;
            li(c, a2, sp0 + 415u); VCALL(0x00294E4Cu);
        }
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        li(c, a1, 0u + 28u);
        c.r[a2].d[0] = 0ull + 0ull;
        li(c, a0, ld32((reg(c, v0) + 1976u)));
        li(c, a3, ld32((reg(c, v0) + 120u)));
        li(c, t9, ld32((reg(c, a0) + 56u)));
        li(c, t9, ld32((reg(c, t9) + 128u)));
        c.budget -= 9;
        c.r[t0].d[0] = 0ull + 0ull; VCALL(0x00294E70u);
        c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 3;
        if (c.r[s0].d[0] == 0ull) {
            c.r[ra].d[0] = ld64((sp0 + 64u));
            c.budget -= 1;
            c.f[21] = ld32((sp0 + 4u));
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            c.f[20] = ld32((sp0));
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 7;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 416u);  c.pc = to; return true; }
        }
        li(c, a0, reg(c, s2) + 192u);
        c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 4;
        li(c, a2, 0u + 28u); CALL(0x001F9F90u, 0x00294E8Cu);
        c.budget -= 2;
        CALL(0x001AF5B0u, 0x00294E94u);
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
        c.f[21] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        c.budget -= 8;
        CALL(0x001AF5B0u, 0x00294EE4u);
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
        c.f[20] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        c.budget -= 8;
        CALL(0x001AF5B0u, 0x00294F34u);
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
        li(c, v0, ld32((reg(c, s2) + 80u)));
        c.f[0] = reg(c, v1);
        c.r[a3].sd[0] = sx(0x3F800000u);
        c.r[a1].sd[0] = sx(0x41600000u);
        st32((sp0 + 208u), 0u);
        c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        c.r[v1].sd[0] = sx(0xC0E00000u);
        st32((sp0 + 212u), 0u);
        li(c, a0, sp0 + 80u);
        st32((sp0 + 216u), 0u);
        ld128((reg(c, v0) + 48u) & ~15u, c.r[a2]);
        st32((sp0 + 220u), reg(c, a3));
        st128((sp0 + 208u) & ~15u, c.r[a2]);
        c.r[v0].sd[0] = sx(0x40400000u);
        st32((sp0 + 236u), reg(c, a3));
        c.f[7] = 0u;
        c.f[4] = reg(c, v1);
        c.f[2] = ld32((sp0 + 212u));
        c.f[5] = reg(c, a1);
        c.facc = fp::ee::add(c.fcr31, c.f[7], c.f[4]);
        c.f[3] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[3]);
        c.f[6] = ld32((sp0 + 208u));
        c.f[0] = reg(c, v0);
        c.facc = fp::ee::add(c.fcr31, c.f[7], c.f[7]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[20]);
        c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
        c.facc = fp::ee::add(c.fcr31, c.f[7], c.f[4]);
        c.f[3] = fp::ee::add(c.fcr31, c.f[6], c.f[3]);
        c.f[1] = ld32((sp0 + 216u));
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[21]);
        st32((sp0 + 224u), c.f[3]);
        st32((sp0 + 228u), c.f[2]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        c.budget -= 37;
        st32((sp0 + 232u), c.f[0]); CALL(0x00137DB0u, 0x00294FF8u);
        li(c, a0, sp0 + 80u);
        c.budget -= 3;
        li(c, a1, sp0 + 224u); CALL(0x00160E00u, 0x00295004u);
        c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 3;
        li(c, a0, sp0 + 240u); CALL(0x00137CA0u, 0x00295010u);
        li(c, t9, ld32((reg(c, s0) + 144u)));
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        li(c, t9, ld32((reg(c, t9) + 100u)));
        c.budget -= 5;
        li(c, a1, sp0 + 240u); VCALL(0x00295024u);
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 64u));
        c.budget -= 1;
        c.f[21] = ld32((sp0 + 4u));
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        c.f[20] = ld32((sp0));
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 7;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 416u);  c.pc = to; return true; }
L_0029502C:;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
        c.budget -= 1;
L_00295030:;
        c.budget -= 2;
        li(c, a1, 0u + 19u); CALL(0x002A6E50u, 0x00295038u);
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
        c.budget -= 3;
        li(c, a1, 0u + 47u); CALL(0x002A72F0u, 0x00295044u);
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        c.r[v0].d[0] = ld8((reg(c, v0) + combate::golpes_anulados));
        c.budget -= 4;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00294C70u | kUnwind; return true; } goto L_00294C70; } }
        c.budget -= 2;
        { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00294B80u | kUnwind; return true; } goto L_00294B80; } }
    }
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.budget -= 1;
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 416u);  c.pc = to; return true; }
}

// ---- bloque 88 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// FUN_00295120: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137DB0, 19EEF0, 29E440, 2A1750, 2A6AA0, 2A6F40, 2A73E0, 322740, 322CE0. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_aura_0900_00295120(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 336u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    st32((reg(c, a0) + 40u), 0u);
    st32((reg(c, a0) + 36u), 0u);
    st8((reg(c, a0) + 32u), static_cast<std::uint8_t>(0u));
    st32((reg(c, a0) + 20u), reg(c, v1));
    c.r[a1].d[0] = ld16((reg(c, gp) - 30444u));
    c.r[v1].d[0] = ld16((reg(c, a0) + 16818u));
    c.budget -= 13;
    { const bool t = c.r[a1].d[0] != c.r[v1].d[0]; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (t) {
            c.r[v0].d[0] = 0ull + 0ull;
            li(c, a2, 0u + 2304u);
            c.r[a1].d[0] = c.r[v0].d[0] << 48;
            c.r[a1].d[0] = static_cast<std::uint64_t>(c.r[a1].sd[0] >> 48);
            c.budget -= 6;
            c.r[a3].d[0] = c.r[a1].d[0] + 0ull; CALL(0x0029E440u, 0x00295174u);
            c.r[v0].sd[0] = sx(0x41200000u);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.f[12] = reg(c, v0);
            li(c, a1, 0u + 120u);
            c.budget -= 6;
            li(c, a2, 0u + 1u); CALL(0x002A6AA0u, 0x0029518Cu);
            st8((reg(c, s0) + 1760u), static_cast<std::uint8_t>(0u));
            c.r[v0].sd[0] = sx(0x3FE60000u);
            st8((reg(c, s0) + 16928u), static_cast<std::uint8_t>(0u));
            c.r[v1].d[0] = c.r[v0].d[0] | 26214ull;
            li(c, a1, 0u + 1u);
            st16((reg(c, s0) + 17630u), static_cast<std::uint16_t>(0u));
            st8((reg(c, s0) + 17216u), static_cast<std::uint8_t>(reg(c, a1)));
            c.r[v0].sd[0] = sx(0x3F800000u);
            st8((reg(c, s0) + 17296u), static_cast<std::uint8_t>(reg(c, a1)));
            li(c, a0, sp0 + 48u);
            st8((reg(c, s0) + 17217u), static_cast<std::uint8_t>(reg(c, a1)));
            st8((reg(c, s0) + 17297u), static_cast<std::uint8_t>(reg(c, a1)));
            li(c, s1, ld32((reg(c, s0) + 80u)));
            st32((sp0 + 176u), reg(c, v1));
            st32((sp0 + 184u), reg(c, v1));
            st32((sp0 + 180u), reg(c, v0));
            c.budget -= 18;
            st32((sp0 + 188u), reg(c, v0)); CALL(0x00137DB0u, 0x002951D4u);
            li(c, a0, sp0 + 48u);
            c.budget -= 3;
            li(c, a1, sp0 + 176u); CALL(0x0019EEF0u, 0x002951E0u);
            c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a0, sp0 + 192u); CALL(0x00137CA0u, 0x002951ECu);
            c.r[a2].d[0] = c.r[s1].d[0] + 0ull;
            li(c, a0, sp0 + 112u);
            c.budget -= 4;
            li(c, a1, sp0 + 192u); CALL(0x00322740u, 0x002951FCu);
            c.budget -= 2;
            li(c, a0, sp0 + 256u); CALL(0x00322CE0u, 0x00295204u);
            li(c, v0, sp0 + 112u);
            li(c, a1, sp0 + 256u);
            ld128((reg(c, v0)) & ~15u, c.r[t1]);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            ld128((reg(c, v0) + 16u) & ~15u, c.r[t0]);
            li(c, a2, 0u + 17u);
            ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
            c.r[a3].d[0] = 0ull + 0ull;
            st128((reg(c, a1)) & ~15u, c.r[t1]);
            st128((reg(c, a1) + 16u) & ~15u, c.r[t0]);
            ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
            st128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
            c.budget -= 14;
            st128((reg(c, a1) + 48u) & ~15u, c.r[v0]); CALL(0x002A1750u, 0x0029523Cu);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 19u); CALL(0x002A6F40u, 0x00295248u);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 47u); CALL(0x002A73E0u, 0x00295254u);
            c.budget -= 2;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00295154u | kUnwind; return true; }
        }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
}

// FUN_00295710: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137DB0, 13EF70, 160E00, 1C6D00, 1F69C0, 1F9F90, 1F9FC0, 288BA0, 288D30, 28D570, 28D730, 28DBD0, 28F340, 28FCF0, 290440, 295680, 296E60, 29DE50, 29F3F0, 2A1130, 2A1320, 2A1750, 2A6AA0, 2A6CA0, 2A7080, 2A71D0, 2A74B0, 2B0C30, 2B3C50, 2B4340, 2B43A0, 2B4CC0, 2B4CD0, 2B4CF0, 2B4D00, 322740, 322CE0, 3B5120, 3BA400; 9 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool fighter_run_script_command_00295710(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
L_00295710:;
    for (;;) {
        li(c, sp, reg(c, sp) - 720u); sp0 = reg(c, sp);
        c.r[t0].d[0] = ld16((reg(c, a2) + 2u));
        st64((sp0 + 112u), c.r[ra].d[0]);
        st128((sp0 + 96u) & ~15u, c.r[s5]);
        st128((sp0 + 80u) & ~15u, c.r[s4]);
        st128((sp0 + 64u) & ~15u, c.r[s3]);
        c.r[s4].d[0] = c.r[a1].d[0] + 0ull;
        st128((sp0 + 48u) & ~15u, c.r[s2]);
        c.r[s3].d[0] = c.r[a2].d[0] + 0ull;
        st128((sp0 + 32u) & ~15u, c.r[s1]);
        c.r[at].d[0] = c.r[t0].d[0] < static_cast<std::uint64_t>(119ll) ? 1ull : 0ull;
        st128((sp0 + 16u) & ~15u, c.r[s0]);
        c.r[s2].d[0] = c.r[a3].d[0] + 0ull;
        st32((sp0), c.f[20]);
        c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        c.budget -= 17;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s1].d[0] = 0ull + 0ull;
            if (!t) {
                c.r[v1].sd[0] = sx(0x00470000u);
                li(c, v0, reg(c, t0) << 2);
                li(c, v1, reg(c, v1) - 2992u);
                li(c, v0, reg(c, v0) + reg(c, v1));
                li(c, v0, ld32((reg(c, v0))));
                c.budget -= 7;
                { const std::uint32_t tt = reg(c, v0); c.pc = tt; switch (tt) { case 0x00295710u: goto L_00295710; case 0x00295770u: goto L_00295770; case 0x00295794u: goto L_00295794; case 0x002957F4u: goto L_002957F4; case 0x00295808u: goto L_00295808; case 0x00295824u: goto L_00295824; case 0x00295834u: goto L_00295834; case 0x00295838u: goto L_00295838; case 0x0029583Cu: goto L_0029583C; case 0x00295850u: goto L_00295850; case 0x00295858u: goto L_00295858; case 0x002958ACu: goto L_002958AC; case 0x002958CCu: goto L_002958CC; case 0x002958DCu: goto L_002958DC; case 0x002958E4u: goto L_002958E4; case 0x002958F8u: goto L_002958F8; case 0x00295908u: goto L_00295908; case 0x00295924u: goto L_00295924; case 0x00295934u: goto L_00295934; case 0x00295944u: goto L_00295944; case 0x00295960u: goto L_00295960; case 0x00295968u: goto L_00295968; case 0x00295970u: goto L_00295970; case 0x00295978u: goto L_00295978; case 0x00295990u: goto L_00295990; case 0x002959CCu: goto L_002959CC; case 0x002959D4u: goto L_002959D4; case 0x002959F4u: goto L_002959F4; case 0x00295A04u: goto L_00295A04; case 0x00295A48u: goto L_00295A48; case 0x00295A50u: goto L_00295A50; case 0x00295A94u: goto L_00295A94; case 0x00295AA4u: goto L_00295AA4; case 0x00295AB4u: goto L_00295AB4; case 0x00295B44u: goto L_00295B44; case 0x00295B4Cu: goto L_00295B4C; case 0x00295B60u: goto L_00295B60; case 0x00295B94u: goto L_00295B94; case 0x00295BB8u: goto L_00295BB8; case 0x00295BC0u: goto L_00295BC0; case 0x00295BE0u: goto L_00295BE0; case 0x00295BF8u: goto L_00295BF8; case 0x00295C04u: goto L_00295C04; case 0x00295C0Cu: goto L_00295C0C; case 0x00295C1Cu: goto L_00295C1C; case 0x00295C24u: goto L_00295C24; case 0x00295CC8u: goto L_00295CC8; case 0x00295CD8u: goto L_00295CD8; case 0x00295CF8u: goto L_00295CF8; case 0x00295D08u: goto L_00295D08; case 0x00295D1Cu: goto L_00295D1C; case 0x00295D28u: goto L_00295D28; case 0x00295D84u: goto L_00295D84; case 0x00295D94u: goto L_00295D94; case 0x00295DC8u: goto L_00295DC8; case 0x00295DF4u: goto L_00295DF4; case 0x00295E1Cu: goto L_00295E1C; case 0x00295E2Cu: goto L_00295E2C; case 0x00295E34u: goto L_00295E34; case 0x00295E70u: goto L_00295E70; case 0x00295E78u: goto L_00295E78; case 0x00295EACu: goto L_00295EAC; case 0x00295EB4u: goto L_00295EB4; case 0x00295EC8u: goto L_00295EC8; case 0x00295ED8u: goto L_00295ED8; case 0x00295EE8u: goto L_00295EE8; case 0x00295EF8u: goto L_00295EF8; case 0x00295F08u: goto L_00295F08; case 0x00295F18u: goto L_00295F18; case 0x00295F24u: goto L_00295F24; case 0x00295F2Cu: goto L_00295F2C; case 0x00295F38u: goto L_00295F38; case 0x00295F40u: goto L_00295F40; case 0x00295F48u: goto L_00295F48; case 0x00295F50u: goto L_00295F50; case 0x00295FF8u: goto L_00295FF8; case 0x00296000u: goto L_00296000; case 0x0029600Cu: goto L_0029600C; case 0x00296014u: goto L_00296014; case 0x00296020u: goto L_00296020; case 0x00296028u: goto L_00296028; case 0x00296034u: goto L_00296034; case 0x0029603Cu: goto L_0029603C; case 0x00296048u: goto L_00296048; case 0x00296050u: goto L_00296050; case 0x0029605Cu: goto L_0029605C; case 0x00296064u: goto L_00296064; case 0x00296070u: goto L_00296070; case 0x00296078u: goto L_00296078; case 0x00296084u: goto L_00296084; case 0x0029608Cu: goto L_0029608C; case 0x00296098u: goto L_00296098; case 0x002960A0u: goto L_002960A0; case 0x002960ACu: goto L_002960AC; case 0x002960B4u: goto L_002960B4; case 0x002960C0u: goto L_002960C0; case 0x002960C8u: goto L_002960C8; case 0x002960D4u: goto L_002960D4; case 0x002960DCu: goto L_002960DC; case 0x002960E8u: goto L_002960E8; case 0x002960F0u: goto L_002960F0; case 0x002960FCu: goto L_002960FC; case 0x00296104u: goto L_00296104; case 0x00296110u: goto L_00296110; case 0x00296118u: goto L_00296118; case 0x00296124u: goto L_00296124; case 0x0029612Cu: goto L_0029612C; case 0x00296138u: goto L_00296138; case 0x00296140u: goto L_00296140; case 0x0029614Cu: goto L_0029614C; case 0x00296154u: goto L_00296154; case 0x00296160u: goto L_00296160; case 0x00296168u: goto L_00296168; case 0x00296174u: goto L_00296174; case 0x0029617Cu: goto L_0029617C; case 0x00296188u: goto L_00296188; case 0x00296190u: goto L_00296190; case 0x0029619Cu: goto L_0029619C; case 0x002961A4u: goto L_002961A4; case 0x002961B0u: goto L_002961B0; case 0x002961B8u: goto L_002961B8; case 0x002961C4u: goto L_002961C4; case 0x002961CCu: goto L_002961CC; case 0x002961D8u: goto L_002961D8; case 0x002961E0u: goto L_002961E0; case 0x002961ECu: goto L_002961EC; case 0x002961F4u: goto L_002961F4; case 0x00296200u: goto L_00296200; case 0x00296208u: goto L_00296208; case 0x00296214u: goto L_00296214; case 0x0029621Cu: goto L_0029621C; case 0x00296228u: goto L_00296228; case 0x00296230u: goto L_00296230; case 0x0029623Cu: goto L_0029623C; case 0x00296244u: goto L_00296244; case 0x00296250u: goto L_00296250; case 0x00296258u: goto L_00296258; case 0x00296264u: goto L_00296264; case 0x0029626Cu: goto L_0029626C; case 0x00296278u: goto L_00296278; case 0x00296280u: goto L_00296280; case 0x0029628Cu: goto L_0029628C; case 0x00296294u: goto L_00296294; case 0x002962A0u: goto L_002962A0; case 0x002962A8u: goto L_002962A8; case 0x002962B4u: goto L_002962B4; case 0x002962BCu: goto L_002962BC; case 0x002962C8u: goto L_002962C8; case 0x002962D0u: goto L_002962D0; case 0x002962DCu: goto L_002962DC; case 0x002962E4u: goto L_002962E4; case 0x002962F0u: goto L_002962F0; case 0x002962F8u: goto L_002962F8; case 0x00296304u: goto L_00296304; case 0x0029630Cu: goto L_0029630C; case 0x00296318u: goto L_00296318; case 0x00296320u: goto L_00296320; case 0x0029632Cu: goto L_0029632C; case 0x00296334u: goto L_00296334; case 0x00296340u: goto L_00296340; case 0x00296348u: goto L_00296348; case 0x0029637Cu: goto L_0029637C; case 0x002963B0u: goto L_002963B0; case 0x002963C8u: goto L_002963C8; case 0x002963F4u: goto L_002963F4; case 0x00296408u: goto L_00296408; case 0x00296414u: goto L_00296414; case 0x00296420u: goto L_00296420; case 0x00296434u: goto L_00296434; case 0x00296444u: goto L_00296444; case 0x00296450u: goto L_00296450; case 0x00296458u: goto L_00296458; case 0x0029649Cu: goto L_0029649C; case 0x002964E0u: goto L_002964E0; case 0x002964ECu: goto L_002964EC; case 0x002964F8u: goto L_002964F8; case 0x00296508u: goto L_00296508; case 0x00296510u: goto L_00296510; case 0x00296548u: goto L_00296548; case 0x00296558u: goto L_00296558; case 0x00296560u: goto L_00296560; case 0x00296574u: goto L_00296574; case 0x0029657Cu: goto L_0029657C; case 0x00296584u: goto L_00296584; case 0x002965B0u: goto L_002965B0; case 0x00296618u: goto L_00296618; case 0x00296620u: goto L_00296620; case 0x00296628u: goto L_00296628; case 0x00296690u: goto L_00296690; case 0x00296698u: goto L_00296698; case 0x002966A8u: goto L_002966A8; case 0x002966F4u: goto L_002966F4; case 0x002966FCu: goto L_002966FC; case 0x00296748u: goto L_00296748; case 0x00296750u: goto L_00296750; case 0x00296764u: goto L_00296764; case 0x002967ACu: goto L_002967AC; case 0x002967CCu: goto L_002967CC; case 0x002967E4u: goto L_002967E4; case 0x00296804u: goto L_00296804; case 0x00296814u: goto L_00296814; case 0x0029681Cu: goto L_0029681C; case 0x0029682Cu: goto L_0029682C; case 0x00296834u: goto L_00296834; case 0x00296844u: goto L_00296844; case 0x0029684Cu: goto L_0029684C; case 0x0029685Cu: goto L_0029685C; case 0x00296864u: goto L_00296864; case 0x00296874u: goto L_00296874; case 0x0029687Cu: goto L_0029687C; case 0x0029688Cu: goto L_0029688C; case 0x00296894u: goto L_00296894; case 0x00296924u: goto L_00296924; case 0x0029692Cu: goto L_0029692C; case 0x00296970u: goto L_00296970; case 0x00296978u: goto L_00296978; case 0x00296988u: goto L_00296988; case 0x00296990u: goto L_00296990; case 0x002969A0u: goto L_002969A0; case 0x002969A8u: goto L_002969A8; case 0x002969C8u: goto L_002969C8; case 0x002969D0u: goto L_002969D0; case 0x002969E0u: goto L_002969E0; case 0x002969E8u: goto L_002969E8; case 0x00296A00u: goto L_00296A00; case 0x00296A08u: goto L_00296A08; case 0x00296A18u: goto L_00296A18; case 0x00296A20u: goto L_00296A20; case 0x00296A34u: goto L_00296A34; case 0x00296A3Cu: goto L_00296A3C; case 0x00296A58u: goto L_00296A58; case 0x00296A74u: goto L_00296A74; case 0x00296A80u: goto L_00296A80; case 0x00296A94u: goto L_00296A94; case 0x00296A9Cu: goto L_00296A9C; case 0x00296AB0u: goto L_00296AB0; case 0x00296AC4u: goto L_00296AC4; case 0x00296ACCu: goto L_00296ACC; case 0x00296AF8u: goto L_00296AF8; case 0x00296B08u: goto L_00296B08; case 0x00296B18u: goto L_00296B18; case 0x00296B58u: goto L_00296B58; case 0x00296B90u: goto L_00296B90; case 0x00296BB8u: goto L_00296BB8; case 0x00296BCCu: goto L_00296BCC; case 0x00296BD8u: goto L_00296BD8; case 0x00296C4Cu: goto L_00296C4C; case 0x00296C6Cu: goto L_00296C6C; case 0x00296CC4u: goto L_00296CC4; case 0x00296CD8u: goto L_00296CD8; case 0x00296D9Cu: goto L_00296D9C; case 0x00296DBCu: goto L_00296DBC; case 0x00296DCCu: goto L_00296DCC; case 0x00296DE0u: goto L_00296DE0; case 0x00296DF4u: goto L_00296DF4; default: break; } return tail(c, tt, depth); }
            }
        }
        break;
    }
L_00295770:;
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    li(c, v0, ld32((reg(c, v0) + combate::hud)));
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s5].d[0] = 0ull + 0ull;  if (t) { goto L_002957A0; } }
    li(c, a0, ld32((reg(c, v0) + hud::reloj)));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_002957A0; } }
    c.budget -= 2;
    CALL(0x001C6D00u, 0x00295794u);
L_00295794:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[s5].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        c.budget -= 1;
    }
L_002957A0:;
    c.r[v0].d[0] = c.r[s5].d[0] & 255ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
        c.budget -= 1;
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
    }
    c.r[v1].d[0] = ld16((reg(c, s0) + 16816u));
    li(c, v0, 0u + 2u);
    c.budget -= 4;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 0u + 1u);
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            c.budget -= 2;
            if (c.r[v1].d[0] != 0ull) {
                c.budget -= 2;
                c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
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
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
            }
        }
    }
    li(c, a0, ld32((reg(c, s0) + 16620u)));
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
    c.r[a3].d[0] = c.r[s2].d[0] + 0ull;
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 192u)));
    c.budget -= 7;
    c.r[a2].d[0] = c.r[s3].d[0] + 0ull; VCALL(0x002957F4u);
L_002957F4:;
    c.r[s1].d[0] = c.r[v0].d[0] & 255ull;
    c.budget -= 3;
    if (c.r[s1].d[0] == 0ull) {
        c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
        c.budget -= 1;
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00296E60u, 0x00295808u);
L_00295808:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 6u));
    st16((reg(c, s0) + 16820u), static_cast<std::uint16_t>(reg(c, v0)));
    li(c, a0, ld32((reg(c, s0) + 96u)));
    c.budget -= 5;
    if (c.r[a0].d[0] == 0ull) {
        c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
        c.budget -= 1;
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    CALL(0x002B0C30u, 0x00295824u);
L_00295824:;
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
        c.budget -= 1;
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    li(c, a0, reg(c, v0) + 16532u); CALL(0x003B5120u, 0x00295834u);
L_00295834:;
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295838:;
    c.budget -= 1;
L_0029583C:;
    li(c, a0, ld32((reg(c, s0) + 16620u)));
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 192u)));
    c.budget -= 5;
    VCALL(0x00295850u);
L_00295850:;
    c.budget -= 2;
    c.r[s1].d[0] = c.r[v0].d[0] & 255ull;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295858:;
    c.r[v1].d[0] = ld16((reg(c, s0) + 16816u));
    li(c, v0, 0u + 3u);
    c.budget -= 4;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 0u + 2u);
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            li(c, v0, 0u + 1u);
            c.budget -= 3;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                c.budget -= 2;
                if (c.r[v1].d[0] != 0ull) {
                    c.budget -= 2;
                    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
                    c.budget -= 1;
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
                    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
                }
            }
        }
    }
    li(c, a0, ld32((reg(c, s0) + 16620u)));
    c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
    c.r[a2].d[0] = c.r[s3].d[0] + 0ull;
    li(c, t9, ld32((reg(c, a0) + 56u)));
    li(c, t9, ld32((reg(c, t9) + 192u)));
    c.budget -= 7;
    c.r[a3].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x002958ACu);
L_002958AC:;
    c.r[s1].d[0] = c.r[v0].d[0] & 255ull;
    c.budget -= 3;
    if (c.r[s1].d[0] == 0ull) {
        c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
        c.budget -= 1;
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
    }
    li(c, a0, ld32((reg(c, s0) + 96u)));
    c.budget -= 3;
    if (c.r[a0].d[0] == 0ull) {
        c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
        c.budget -= 1;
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    CALL(0x002B0C30u, 0x002958CCu);
L_002958CC:;
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
        c.budget -= 1;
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    li(c, a0, reg(c, v0) + 16532u); CALL(0x003B5120u, 0x002958DCu);
L_002958DC:;
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002958E4:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0029592C; } }
    c.budget -= 2;
    li(c, a0, reg(c, s0) + 192u); CALL(0x0028DBD0u, 0x002958F8u);
L_002958F8:;
    c.f[12] = 0u;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 4;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x00295908u);
L_00295908:;
    li(c, v0, 0u - 1u);
    li(c, a0, reg(c, s0) + 16224u);
    st16((reg(c, s0) + 17476u), static_cast<std::uint16_t>(reg(c, v0)));
    st32((reg(c, s0) + 17480u), 0u);
    st8((reg(c, s0) + 17488u), static_cast<std::uint8_t>(0u));
    c.budget -= 7;
    st8((reg(c, s0) + 17489u), static_cast<std::uint8_t>(0u)); CALL(0x002B4CD0u, 0x00295924u);
L_00295924:;
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_0029592C:;
    c.budget -= 2;
    li(c, a0, reg(c, s0) + 192u); CALL(0x0028DBD0u, 0x00295934u);
L_00295934:;
    c.f[12] = 0u;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 4;
    li(c, a1, 0u + 1u); CALL(0x0029DE50u, 0x00295944u);
L_00295944:;
    li(c, v0, 0u - 1u);
    li(c, a0, reg(c, s0) + 16224u);
    st16((reg(c, s0) + 17476u), static_cast<std::uint16_t>(reg(c, v0)));
    st32((reg(c, s0) + 17480u), 0u);
    st8((reg(c, s0) + 17488u), static_cast<std::uint8_t>(0u));
    c.budget -= 7;
    st8((reg(c, s0) + 17489u), static_cast<std::uint8_t>(0u)); CALL(0x002B4CD0u, 0x00295960u);
L_00295960:;
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295968:;
    c.budget -= 2;
    li(c, a0, reg(c, s0) + 16224u); CALL(0x002B4D00u, 0x00295970u);
L_00295970:;
    c.budget -= 2;
    li(c, a0, reg(c, s0) + 16224u); CALL(0x002B4CD0u, 0x00295978u);
L_00295978:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 6u));
    c.f[12] = ld32((reg(c, s3) + 8u));
    c.r[a1].d[0] = ld16((reg(c, s3) + 4u));
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 6;
    c.r[a2].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull; CALL(0x002A6AA0u, 0x00295990u);
L_00295990:;
    c.f[1] = ld32((reg(c, s3) + 12u));
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
    c.budget -= 6;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00296AE8; } }
    li(c, v0, ld32((reg(c, s0) + 924u)));
    c.r[v0].d[0] = ld16((reg(c, v0) + 16u));
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00296AE8; } }
    li(c, v0, ld32((reg(c, s0) + 960u)));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00296AE8; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, v0) + 28u), c.f[1]);  if (t) { goto L_00296AE8; } }
L_002959CC:;
    c.budget -= 2;
    st8((reg(c, s0) + 17620u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 17621u), static_cast<std::uint8_t>(0u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    st8((reg(c, s0) + 16954u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 16955u), static_cast<std::uint8_t>(0u));
    c.budget -= 6;
    st8((reg(c, s0) + 16956u), static_cast<std::uint8_t>(0u));
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002959D4:;
    c.r[v0].d[0] = 0ull + 0ull;
    st16((reg(c, s0) + 16820u), static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 2;
    st8((reg(c, s0) + 17621u), static_cast<std::uint8_t>(0u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    st8((reg(c, s0) + 16954u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 16955u), static_cast<std::uint8_t>(0u));
    c.budget -= 6;
    st8((reg(c, s0) + 16956u), static_cast<std::uint8_t>(0u));
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002959F4:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 4;
    st16((reg(c, s0) + 16820u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295A04:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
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
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    c.r[v0].d[0] = ld8((reg(c, v0) + combate::golpes_anulados));
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00296B40; } }
L_00295A48:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295A50:;
    c.f[0] = ld32((reg(c, s3) + 8u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s3) + 6u)));
    c.f[1] = ld32((reg(c, s3) + 12u));
    c.r[a0].d[0] = ld16((reg(c, s3) + 4u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    st32((sp0 + 684u), reg(c, v0));
    st32((sp0 + 672u), c.f[0]);
    c.f[0] = reg(c, v1);
    st32((sp0 + 680u), c.f[1]);
    st16((reg(c, s0) + 16244u), static_cast<std::uint16_t>(reg(c, a0)));
    c.f[0] = fp::cvt_s_w(c.f[0]);
    st32((sp0 + 676u), c.f[0]);
    ld128((sp0 + 672u) & ~15u, c.r[v0]);
    c.budget -= 17;
    st128((reg(c, s0) + 16256u) & ~15u, c.r[v0]);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295A94:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 4;
    st16((reg(c, s0) + 16246u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295AA4:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 4;
    st16((reg(c, s0) + 16248u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295AB4:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    c.budget -= 3;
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
    c.r[v1].sd[0] = sx(0x42C80000u);
    c.r[v0].d[0] = ld16((reg(c, s3) + 6u));
    c.f[1] = reg(c, v1);
    c.f[0] = ld32((reg(c, s3) + 8u));
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    st32((reg(c, s0) + 16228u), c.f[0]);
    c.f[0] = ld32((reg(c, s3) + 12u));
    st32((reg(c, s0) + 16232u), c.f[1]);
    c.budget -= 10;
    { const bool t = c.r[v0].sd[0] < 0; st32((reg(c, s0) + 16236u), c.f[0]);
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
    st32((reg(c, s0) + 16240u), c.f[0]);
    c.budget -= 3;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295B44:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295B4C:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    st8((reg(c, s0) + 16966u), static_cast<std::uint8_t>(reg(c, v0)));
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295B60:;
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    c.r[v0].d[0] = ld8((reg(c, v0) + combate::golpes_anulados));
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
        c.budget -= 1;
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
    }
    c.f[20] = ld32((reg(c, s3) + 8u));
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[20]) < fp::key(c.f[0]));
    c.budget -= 6;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_00295BAC; } }
    li(c, a0, reg(c, s0) + 16224u);
    c.budget -= 3;
    li(c, a1, 0u + 4u); CALL(0x002B3C50u, 0x00295B94u);
L_00295B94:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x3F000000u);
        c.f[0] = reg(c, v0);
        c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
        c.budget -= 4;
    }
L_00295BAC:;
    li(c, a0, reg(c, s0) + 16224u);
    c.budget -= 3;
    c.f[12] = c.f[20]; CALL(0x002B43A0u, 0x00295BB8u);
L_00295BB8:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295BC0:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    c.f[1] = ld32((reg(c, s3) + 8u));
    c.f[0] = ld32((reg(c, s3) + 12u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    st16((reg(c, s0) + 16280u), static_cast<std::uint16_t>(reg(c, v0)));
    st32((reg(c, s0) + 16272u), c.f[1]);
    c.budget -= 8;
    st32((reg(c, s0) + 16276u), c.f[0]);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295BE0:;
    c.f[1] = ld32((reg(c, s3) + 8u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.f[0] = ld32((reg(c, s3) + 12u));
    st32((reg(c, s0) + 17444u), c.f[1]);
    c.budget -= 6;
    st32((reg(c, s0) + 17448u), c.f[0]);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295BF8:;
    c.r[a1].d[0] = ld16((reg(c, s3) + 4u));
    c.budget -= 3;
    li(c, a0, reg(c, s0) + 16224u); CALL(0x002B4CF0u, 0x00295C04u);
L_00295C04:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295C0C:;
    c.r[a1].d[0] = ld16((reg(c, s3) + 4u));
    c.f[12] = ld32((reg(c, s3) + 8u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 16224u); CALL(0x002B4CC0u, 0x00295C1Cu);
L_00295C1C:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295C24:;
    c.f[1] = ld32((reg(c, s3) + 12u));
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
    c.budget -= 6;
    if (!(!(c.fcr31 & kFpuCondition))) {
        c.budget -= 2;
        li(c, a3, 0u + 1u);
    } else {
        li(c, a3, 0u + 2u);
        c.budget -= 1;
    }
    c.f[1] = ld32((reg(c, s3) + 8u));
    c.r[v0].sd[0] = sx(0x4F000000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 7;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[1]);
        li(c, a2, c.f[0]);
        c.budget -= 4;
        c.r[a2].d[0] = c.r[a2].d[0] & 65535ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.r[v0].sd[0] = sx(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, a2, c.f[0]);
        c.r[a2].d[0] = c.r[a2].d[0] | c.r[v0].d[0];
        c.r[a2].d[0] = c.r[a2].d[0] & 65535ull;
        c.budget -= 7;
    }
    c.r[v1].d[0] = ld16((reg(c, s3) + 4u));
    li(c, a0, reg(c, s0) + 192u);
    c.r[a1].d[0] = ld16((reg(c, s3) + 6u));
    li(c, v0, reg(c, v1) << 3);
    li(c, v1, reg(c, v0) - reg(c, v1));
    li(c, v0, reg(c, v1) << 2);
    li(c, v0, reg(c, v1) + reg(c, v0));
    li(c, v0, reg(c, v0) << 4);
    li(c, v0, reg(c, v0) + reg(c, s0));
    st16((reg(c, v0) + 7632u), static_cast<std::uint16_t>(reg(c, a3)));
    st16((reg(c, v0) + 7644u), static_cast<std::uint16_t>(0u));
    st16((reg(c, v0) + 7634u), static_cast<std::uint16_t>(reg(c, a1)));
    c.budget -= 14;
    st16((reg(c, v0) + 7636u), static_cast<std::uint16_t>(reg(c, a2))); CALL(0x001F9FC0u, 0x00295CC8u);
L_00295CC8:;
    c.r[v1].d[0] = ld16((reg(c, s3) + 4u));
    c.r[at].d[0] = c.r[v1].sd[0] < 10ll ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[at].d[0] == 0ull) {
        li(c, v0, reg(c, v1) << 3);
        li(c, a0, 0u + 1u);
        li(c, v1, reg(c, v0) - reg(c, v1));
        li(c, v0, reg(c, v1) << 2);
        li(c, v0, reg(c, v1) + reg(c, v0));
        li(c, v0, reg(c, v0) << 4);
        li(c, v0, reg(c, v0) + reg(c, s0));
        c.budget -= 9;
        st8((reg(c, v0) + 7616u), static_cast<std::uint8_t>(reg(c, a0)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00295CD8u | kUnwind; return true; }
    }
L_00295CD8:;
    c.r[v1].d[0] = ld16((reg(c, s3) + 6u));
    li(c, v0, 0u + 18u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, v0, 0u + 3u);
        st16((reg(c, s0) + 16292u), static_cast<std::uint16_t>(reg(c, v0)));
        c.budget -= 2;
    }
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295CF8:;
    c.f[20] = ld32((reg(c, s0) + 24u));
    li(c, a0, reg(c, s0) + 16224u);
    c.budget -= 4;
    li(c, a1, 0u + 11u); CALL(0x002B3C50u, 0x00295D08u);
L_00295D08:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00296B84; } }
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[0] = ld32((reg(c, v0) - 328u));
    c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
    c.budget -= 3;
L_00295D1C:;
    li(c, a0, reg(c, s0) + 16224u);
    c.budget -= 3;
    li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x00295D28u);
L_00295D28:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x00470000u);
        c.f[0] = ld32((reg(c, v0) - 288u));
        c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
        c.budget -= 3;
    }
    c.r[v0].sd[0] = sx(0x40000000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[0]));
    c.budget -= 6;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_00296BA8; } }
    c.r[a0].d[0] = ld16((reg(c, s3) + 4u));
    li(c, v1, reg(c, a0) << 3);
    c.r[v0].d[0] = c.r[a0].sd[0] < 10ll ? 1ull : 0ull;
    li(c, a0, reg(c, v1) - reg(c, a0));
    li(c, v1, reg(c, a0) << 2);
    li(c, v1, reg(c, a0) + reg(c, v1));
    li(c, v1, reg(c, v1) << 4);
    li(c, v1, reg(c, v1) + reg(c, s0));
    st16((reg(c, v1) + 7632u), static_cast<std::uint16_t>(0u));
    c.budget -= 11;
    { const bool t = c.r[v0].d[0] != 0ull; st16((reg(c, v1) + 7644u), static_cast<std::uint16_t>(0u));
        if (!t) {
            st8((reg(c, v1) + 7616u), static_cast<std::uint8_t>(0u));
            c.budget -= 1;
        }
    }
L_00295D84:;
    li(c, v0, 0u + 1u);
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 4;
    st8((reg(c, s0) + 17621u), static_cast<std::uint8_t>(reg(c, v0)));
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295D94:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 6u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v1].d[0] = ld16((reg(c, s3) + 4u));
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.r[a0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    li(c, v0, reg(c, v1) << 3);
    li(c, v1, reg(c, v0) - reg(c, v1));
    li(c, v0, reg(c, v1) << 2);
    li(c, v0, reg(c, v1) + reg(c, v0));
    li(c, v0, reg(c, v0) << 4);
    li(c, v0, reg(c, v0) + reg(c, s0));
    c.budget -= 13;
    st8((reg(c, v0) + 7586u), static_cast<std::uint8_t>(reg(c, a0)));
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295DC8:;
    c.r[v1].d[0] = ld16((reg(c, s3) + 4u));
    li(c, a0, 0u + 1u);
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    li(c, v0, reg(c, v1) << 3);
    li(c, v1, reg(c, v0) - reg(c, v1));
    li(c, v0, reg(c, v1) << 2);
    li(c, v0, reg(c, v1) + reg(c, v0));
    li(c, v0, reg(c, v0) << 4);
    li(c, v0, reg(c, v0) + reg(c, s0));
    c.budget -= 11;
    st8((reg(c, v0) + 7616u), static_cast<std::uint8_t>(reg(c, a0)));
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295DF4:;
    c.r[v1].d[0] = ld16((reg(c, s3) + 4u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    li(c, v0, reg(c, v1) << 3);
    li(c, v1, reg(c, v0) - reg(c, v1));
    li(c, v0, reg(c, v1) << 2);
    li(c, v0, reg(c, v1) + reg(c, v0));
    li(c, v0, reg(c, v0) << 4);
    li(c, v0, reg(c, v0) + reg(c, s0));
    c.budget -= 10;
    st8((reg(c, v0) + 7616u), static_cast<std::uint8_t>(0u));
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295E1C:;
    c.r[a1].d[0] = ld16((reg(c, s3) + 4u));
    c.f[12] = ld32((reg(c, s3) + 8u));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 192u); CALL(0x0028D730u, 0x00295E2Cu);
L_00295E2C:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295E34:;
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s3) + 6u)));
    c.f[0] = ld32((reg(c, s3) + 8u));
    c.f[2] = ld32((reg(c, s3) + 12u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[a1].d[0] = ld16((reg(c, s3) + 4u));
    li(c, a0, reg(c, s0) + 192u);
    st32((sp0 + 668u), reg(c, v0));
    li(c, a2, sp0 + 656u);
    c.f[1] = reg(c, v1);
    st32((sp0 + 656u), c.f[0]);
    c.f[0] = fp::cvt_s_w(c.f[1]);
    st32((sp0 + 664u), c.f[2]);
    c.budget -= 15;
    st32((sp0 + 660u), c.f[0]); CALL(0x0028D570u, 0x00295E70u);
L_00295E70:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295E78:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    c.r[at].d[0] = c.r[v0].sd[0] < 3000ll ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_00296C64; } }
    c.r[v1].d[0] = ld16((reg(c, s3) + 6u));
    c.f[1] = ld32((reg(c, s3) + 8u));
    st16((reg(c, s0) + 17428u), static_cast<std::uint16_t>(reg(c, v0)));
    c.f[0] = ld32((reg(c, s3) + 12u));
    li(c, v0, 0u + 1u);
    st16((reg(c, s0) + 17430u), static_cast<std::uint16_t>(reg(c, v1)));
    st8((reg(c, s0) + 17432u), static_cast<std::uint8_t>(reg(c, v0)));
    st32((reg(c, s0) + 17436u), c.f[1]);
    st32((reg(c, s0) + 17440u), c.f[0]);
    c.budget -= 9;
L_00295EAC:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295EB4:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    st8((reg(c, s0) + 17452u), static_cast<std::uint8_t>(reg(c, v0)));
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295EC8:;
    c.f[0] = ld32((reg(c, s3) + 8u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 4;
    st32((reg(c, s0) + 17456u), c.f[0]);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295ED8:;
    c.f[0] = ld32((reg(c, s3) + 8u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 4;
    st32((reg(c, s0) + 17460u), c.f[0]);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295EE8:;
    c.f[0] = ld32((reg(c, s3) + 8u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 4;
    st32((reg(c, s0) + 17464u), c.f[0]);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295EF8:;
    c.f[0] = ld32((reg(c, s3) + 8u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 4;
    st32((reg(c, s0) + 17468u), c.f[0]);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295F08:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 4;
    st16((reg(c, s0) + 17472u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295F18:;
    c.r[a1].d[0] = ld16((reg(c, s3) + 4u));
    c.budget -= 3;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A74B0u, 0x00295F24u);
L_00295F24:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295F2C:;
    c.r[a1].d[0] = ld16((reg(c, s3) + 4u));
    c.budget -= 3;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A71D0u, 0x00295F38u);
L_00295F38:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295F40:;
    c.budget -= 2;
    c.r[a1].d[0] = ld16((reg(c, s3) + 4u)); CALL(0x002A7080u, 0x00295F48u);
L_00295F48:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00295F50:;
    c.f[1] = ld32((reg(c, s3) + 8u));
    c.r[v0].sd[0] = sx(0x4F000000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 7;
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
    c.f[1] = ld32((reg(c, s3) + 12u));
    c.r[v0].sd[0] = sx(0x4F000000u);
    c.f[0] = reg(c, v0);
    c.r[a3].d[0] = c.r[v1].d[0] << 48;
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
        if (!t) {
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
    }
    c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s3) + 4u)));
    c.r[t0].d[0] = c.r[v1].d[0] << 48;
    c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s3) + 6u)));
    c.r[t0].d[0] = static_cast<std::uint64_t>(c.r[t0].sd[0] >> 48);
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002A6CA0u, 0x00295FF8u);
L_00295FF8:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296000:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A1320u, 0x0029600Cu);
L_0029600C:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296014:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 1u); CALL(0x002A1320u, 0x00296020u);
L_00296020:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296028:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 2u); CALL(0x002A1320u, 0x00296034u);
L_00296034:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_0029603C:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 3u); CALL(0x002A1320u, 0x00296048u);
L_00296048:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296050:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 4u); CALL(0x002A1320u, 0x0029605Cu);
L_0029605C:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296064:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 5u); CALL(0x002A1320u, 0x00296070u);
L_00296070:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296078:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 6u); CALL(0x002A1320u, 0x00296084u);
L_00296084:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_0029608C:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 7u); CALL(0x002A1320u, 0x00296098u);
L_00296098:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002960A0:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 7u); CALL(0x002A1320u, 0x002960ACu);
L_002960AC:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002960B4:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 8u); CALL(0x002A1320u, 0x002960C0u);
L_002960C0:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002960C8:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 9u); CALL(0x002A1320u, 0x002960D4u);
L_002960D4:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002960DC:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 10u); CALL(0x002A1320u, 0x002960E8u);
L_002960E8:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002960F0:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 10u); CALL(0x002A1320u, 0x002960FCu);
L_002960FC:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296104:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 11u); CALL(0x002A1320u, 0x00296110u);
L_00296110:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296118:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 12u); CALL(0x002A1320u, 0x00296124u);
L_00296124:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_0029612C:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 13u); CALL(0x002A1320u, 0x00296138u);
L_00296138:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296140:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 14u); CALL(0x002A1320u, 0x0029614Cu);
L_0029614C:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296154:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 15u); CALL(0x002A1320u, 0x00296160u);
L_00296160:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296168:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 16u); CALL(0x002A1320u, 0x00296174u);
L_00296174:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_0029617C:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 17u); CALL(0x002A1320u, 0x00296188u);
L_00296188:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296190:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 18u); CALL(0x002A1320u, 0x0029619Cu);
L_0029619C:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002961A4:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A1130u, 0x002961B0u);
L_002961B0:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002961B8:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 1u); CALL(0x002A1130u, 0x002961C4u);
L_002961C4:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002961CC:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 2u); CALL(0x002A1130u, 0x002961D8u);
L_002961D8:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002961E0:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 3u); CALL(0x002A1130u, 0x002961ECu);
L_002961EC:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002961F4:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 4u); CALL(0x002A1130u, 0x00296200u);
L_00296200:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296208:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 5u); CALL(0x002A1130u, 0x00296214u);
L_00296214:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_0029621C:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 6u); CALL(0x002A1130u, 0x00296228u);
L_00296228:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296230:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 7u); CALL(0x002A1130u, 0x0029623Cu);
L_0029623C:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296244:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 7u); CALL(0x002A1130u, 0x00296250u);
L_00296250:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296258:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 8u); CALL(0x002A1130u, 0x00296264u);
L_00296264:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_0029626C:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 9u); CALL(0x002A1130u, 0x00296278u);
L_00296278:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296280:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 10u); CALL(0x002A1130u, 0x0029628Cu);
L_0029628C:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296294:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 10u); CALL(0x002A1130u, 0x002962A0u);
L_002962A0:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002962A8:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 11u); CALL(0x002A1130u, 0x002962B4u);
L_002962B4:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002962BC:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 12u); CALL(0x002A1130u, 0x002962C8u);
L_002962C8:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002962D0:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 13u); CALL(0x002A1130u, 0x002962DCu);
L_002962DC:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002962E4:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 14u); CALL(0x002A1130u, 0x002962F0u);
L_002962F0:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002962F8:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 15u); CALL(0x002A1130u, 0x00296304u);
L_00296304:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_0029630C:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 16u); CALL(0x002A1130u, 0x00296318u);
L_00296318:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296320:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 17u); CALL(0x002A1130u, 0x0029632Cu);
L_0029632C:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296334:;
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a2, 0u + 18u); CALL(0x002A1130u, 0x00296340u);
L_00296340:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296348:;
    c.f[1] = ld32((reg(c, s3) + 12u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s3) + 6u)));
    c.f[0] = ld32((reg(c, s3) + 8u));
    c.r[a0].d[0] = ld16((reg(c, s3) + 4u));
    st32((sp0 + 652u), reg(c, v0));
    st32((sp0 + 648u), c.f[1]);
    c.f[1] = reg(c, v1);
    st32((sp0 + 640u), c.f[0]);
    c.f[0] = fp::cvt_s_w(c.f[1]);
    c.budget -= 13;
    st32((sp0 + 644u), c.f[0]); CALL(0x00290440u, 0x0029637Cu);
L_0029637C:;
    c.r[s2].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[at].d[0] = c.r[s2].sd[0] < 48ll ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_002963D0; } }
    c.budget -= 2;
    { const bool t = c.r[s0].d[0] == 0ull; c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
        if (!t) {
            li(c, a1, reg(c, s0) + 480u);
            c.budget -= 1;
        }
    }
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    c.r[a3].d[0] = c.r[s2].d[0] & 65535ull;
    li(c, a2, sp0 + 640u);
    li(c, a0, ld32((reg(c, v0) + 1976u)));
    c.budget -= 6;
    c.r[t0].d[0] = 0ull + 0ull; CALL(0x0028FCF0u, 0x002963B0u);
L_002963B0:;
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        c.budget -= 1;
        c.budget -= 2;
        c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
        c.budget -= 1;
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
    }
    li(c, a0, reg(c, s0) + 192u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 4;
    c.r[a2].d[0] = c.r[s2].d[0] + 0ull; CALL(0x001F9F90u, 0x002963C8u);
L_002963C8:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002963D0:;
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    li(c, a3, ld32((reg(c, v0) + 120u)));
    c.budget -= 4;
    { const bool t = c.r[s0].d[0] == 0ull; c.r[a2].d[0] = c.r[s0].d[0] + 0ull;
        if (!t) {
            li(c, a2, reg(c, s0) + 480u);
            c.budget -= 1;
        }
    }
    c.r[a1].d[0] = c.r[s2].d[0] & 65535ull;
    li(c, a0, reg(c, s0) + 192u);
    c.budget -= 4;
    c.r[t0].d[0] = 0ull + 0ull; CALL(0x001F69C0u, 0x002963F4u);
L_002963F4:;
    c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    if (c.r[s1].d[0] == 0ull) {
        c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        c.budget -= 1;
        c.budget -= 2;
        c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
        c.budget -= 1;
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    li(c, a0, sp0 + 192u); CALL(0x00137DB0u, 0x00296408u);
L_00296408:;
    li(c, a0, sp0 + 192u);
    c.budget -= 3;
    li(c, a1, sp0 + 640u); CALL(0x00160E00u, 0x00296414u);
L_00296414:;
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 432u); CALL(0x00137CA0u, 0x00296420u);
L_00296420:;
    li(c, t9, ld32((reg(c, s1) + 144u)));
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    li(c, t9, ld32((reg(c, t9) + 100u)));
    c.budget -= 5;
    li(c, a1, sp0 + 432u); VCALL(0x00296434u);
L_00296434:;
    li(c, a0, reg(c, s0) + 192u);
    c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 4;
    c.r[a2].d[0] = c.r[s2].d[0] + 0ull; CALL(0x001F9F90u, 0x00296444u);
L_00296444:;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 1;
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296450:;
    c.budget -= 2;
    c.r[a0].d[0] = ld16((reg(c, s3) + 4u)); CALL(0x00290440u, 0x00296458u);
L_00296458:;
    c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, v0, 0u + 26u);
    c.budget -= 4;
    { const bool t = c.r[s1].d[0] == c.r[v0].d[0]; c.r[s4].d[0] = 0ull + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[v0].d[0] = c.r[s1].sd[0] < 48ll ? 1ull : 0ull;
        } else {
            c.r[s4].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            c.r[v0].d[0] = c.r[s1].sd[0] < 48ll ? 1ull : 0ull;
            c.budget -= 2;
        }
    }
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00296CCC; } }
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    c.r[a1].d[0] = c.r[s1].d[0] & 65535ull;
    li(c, a0, reg(c, s0) + 192u);
    c.r[a2].d[0] = 0ull + 0ull;
    li(c, a3, ld32((reg(c, v0) + 120u)));
    c.budget -= 7;
    c.r[t0].d[0] = 0ull + 0ull; CALL(0x001F69C0u, 0x0029649Cu);
L_0029649C:;
    c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    if (c.r[s2].d[0] == 0ull) {
        c.budget -= 2;
        c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
        c.budget -= 1;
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
    }
    li(c, s4, ld32((reg(c, s0) + 80u)));
    c.f[0] = ld32((reg(c, s3) + 8u));
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s3) + 6u)));
    c.f[1] = ld32((reg(c, s3) + 12u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, sp0 + 128u);
    st32((sp0 + 320u), c.f[0]);
    st32((sp0 + 332u), reg(c, v0));
    c.f[0] = reg(c, v1);
    st32((sp0 + 328u), c.f[1]);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    c.budget -= 14;
    st32((sp0 + 324u), c.f[0]); CALL(0x00137DB0u, 0x002964E0u);
L_002964E0:;
    li(c, a0, sp0 + 128u);
    c.budget -= 3;
    li(c, a1, sp0 + 320u); CALL(0x00160E00u, 0x002964ECu);
L_002964EC:;
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 336u); CALL(0x00137CA0u, 0x002964F8u);
L_002964F8:;
    c.r[a2].d[0] = c.r[s4].d[0] + 0ull;
    li(c, a0, sp0 + 256u);
    c.budget -= 4;
    li(c, a1, sp0 + 336u); CALL(0x00322740u, 0x00296508u);
L_00296508:;
    c.budget -= 2;
    li(c, a0, sp0 + 512u); CALL(0x00322CE0u, 0x00296510u);
L_00296510:;
    li(c, v0, sp0 + 256u);
    li(c, a1, sp0 + 512u);
    ld128((reg(c, v0)) & ~15u, c.r[a3]);
    ld128((reg(c, v0) + 16u) & ~15u, c.r[a2]);
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a1)) & ~15u, c.r[a3]);
    st128((reg(c, a1) + 16u) & ~15u, c.r[a2]);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a1) + 48u) & ~15u, c.r[v0]);
    li(c, t9, ld32((reg(c, s2) + 144u)));
    li(c, t9, ld32((reg(c, t9) + 100u)));
    c.budget -= 14;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x00296548u);
L_00296548:;
    li(c, a0, reg(c, s0) + 192u);
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 4;
    c.r[a2].d[0] = c.r[s1].d[0] + 0ull; CALL(0x001F9F90u, 0x00296558u);
L_00296558:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296560:;
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    c.f[12] = ld32((reg(c, s3) + 8u));
    c.f[13] = ld32((reg(c, s3) + 12u));
    c.budget -= 5;
    li(c, a0, reg(c, v0) + combate::camara_pelea); CALL(0x00288D30u, 0x00296574u);
L_00296574:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_0029657C:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296584:;
    c.r[v1].d[0] = ld16((reg(c, s3) + 4u));
    li(c, v0, 0u + 1u);
    c.budget -= 4;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 0u + 1u);
        c.budget -= 3;
        st16((reg(c, s0) + 16292u), static_cast<std::uint16_t>(reg(c, v0)));
    } else {
        li(c, v0, 0u + 2u);
        st16((reg(c, s0) + 16292u), static_cast<std::uint16_t>(reg(c, v0)));
        c.budget -= 2;
    }
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002965B0:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 6u));
    c.budget -= 3;
    { const bool t = c.r[v0].sd[0] < 0; c.f[2] = ld32((reg(c, s3) + 8u));
        if (!t) {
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
    }
    c.f[0] = ld32((reg(c, s0) + 16868u));
    c.r[v1].d[0] = ld16((reg(c, s3) + 4u));
    c.r[v0].d[0] = c.r[t0].d[0] ^ 48ull;
    li(c, a0, reg(c, s0) + 16224u);
    c.r[a1].d[0] = c.r[v0].d[0] < static_cast<std::uint64_t>(1ll) ? 1ull : 0ull;
    li(c, v0, 0u + 1u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st16((reg(c, s0) + 17476u), static_cast<std::uint16_t>(reg(c, v1)));
    st8((reg(c, s0) + 17478u), static_cast<std::uint8_t>(reg(c, a1)));
    st32((reg(c, s0) + 17480u), c.f[0]);
    st32((reg(c, s0) + 17484u), c.f[2]);
    c.budget -= 13;
    st8((reg(c, s0) + 17489u), static_cast<std::uint8_t>(reg(c, v0))); CALL(0x002B4340u, 0x00296618u);
L_00296618:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00296DD4; } }
L_00296620:;
    c.budget -= 2;
    c.r[s1].d[0] = c.r[s1].d[0] & 255ull;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296628:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 6u));
    c.budget -= 3;
    { const bool t = c.r[v0].sd[0] < 0; c.f[2] = ld32((reg(c, s3) + 8u));
        if (!t) {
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
    }
    c.f[0] = ld32((reg(c, s0) + 16868u));
    c.r[v1].d[0] = ld16((reg(c, s3) + 4u));
    c.r[v0].d[0] = c.r[t0].d[0] ^ 48ull;
    li(c, a0, reg(c, s0) + 16224u);
    c.r[a1].d[0] = c.r[v0].d[0] < static_cast<std::uint64_t>(1ll) ? 1ull : 0ull;
    li(c, v0, 0u + 1u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st16((reg(c, s0) + 17476u), static_cast<std::uint16_t>(reg(c, v1)));
    st8((reg(c, s0) + 17478u), static_cast<std::uint8_t>(reg(c, a1)));
    st32((reg(c, s0) + 17480u), c.f[0]);
    st32((reg(c, s0) + 17484u), c.f[2]);
    c.budget -= 13;
    st8((reg(c, s0) + 17489u), static_cast<std::uint8_t>(reg(c, v0))); CALL(0x002B4340u, 0x00296690u);
L_00296690:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00296DE8; } }
L_00296698:;
    c.r[v0].d[0] = 0ull < c.r[s1].d[0] ? 1ull : 0ull;
    c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
    c.budget -= 4;
    c.r[s1].d[0] = c.r[v0].d[0] & 255ull;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002966A8:;
    c.r[v0].d[0] = ld8((reg(c, s0) + 16955u));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
        c.budget -= 1;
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
    }
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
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
    li(c, a0, reg(c, s0) + 15104u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x0028F340u, 0x002966F4u);
L_002966F4:;
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002966FC:;
    c.r[v0].d[0] = ld8((reg(c, s0) + 16955u));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
        c.budget -= 1;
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
    }
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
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
    li(c, a0, reg(c, s0) + 15104u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x0028F340u, 0x00296748u);
L_00296748:;
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296750:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    st8((reg(c, s0) + 16954u), static_cast<std::uint8_t>(reg(c, v0)));
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296764:;
    c.r[v1].d[0] = ld16((reg(c, s3) + 4u));
    li(c, v0, 0u + 2u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_002967B4; } }
    li(c, v0, 0u + 1u);
    c.budget -= 3;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        c.budget -= 2;
        if (c.r[v1].d[0] != 0ull) {
            c.budget -= 2;
            c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            c.budget -= 2;
            c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 1;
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
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
        }
        st8((reg(c, s0) + 166u), static_cast<std::uint8_t>(0u));
        c.budget -= 3;
        st16((reg(c, s0) + 164u), static_cast<std::uint16_t>(0u));
        c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        c.budget -= 1;
        c.budget -= 2;
        c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
        c.budget -= 1;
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
    }
    li(c, t9, ld32((reg(c, a0) + 12u)));
    li(c, t9, ld32((reg(c, t9) + 72u)));
    c.budget -= 4;
    VCALL(0x002967ACu);
L_002967AC:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 1;
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002967B4:;
    li(c, v0, 0u + 1u);
    st8((reg(c, s0) + 166u), static_cast<std::uint8_t>(reg(c, v0)));
    st16((reg(c, s0) + 164u), static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 3;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 1;
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002967CC:;
    c.r[v1].d[0] = ld16((reg(c, s3) + 6u));
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    c.r[a0].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
    c.r[v1].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[v1].d[0] == 0ull; st8((reg(c, s0) + 17216u), static_cast<std::uint8_t>(reg(c, v1)));
        if (t) {
            c.budget -= 2;
            st32((reg(c, s0) + 17280u), 0u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002967E4u | kUnwind; return true; }
        }
    }
L_002967E4:;
    c.r[v0].d[0] = c.r[a0].d[0] & 255ull;
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull; st8((reg(c, s0) + 17296u), static_cast<std::uint8_t>(reg(c, a0)));
        if (!t) {
            st32((reg(c, s0) + 17360u), 0u);
            c.budget -= 1;
        }
    }
    st8((reg(c, s0) + 17217u), static_cast<std::uint8_t>(reg(c, v1)));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 4;
    st8((reg(c, s0) + 17297u), static_cast<std::uint8_t>(reg(c, a0)));
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296804:;
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[12] = reg(c, v0);
    c.budget -= 4;
    CALL(0x0029F3F0u, 0x00296814u);
L_00296814:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_0029681C:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    li(c, a0, reg(c, s0) + 15008u);
    c.budget -= 4;
    st16((reg(c, s0) + 15008u), static_cast<std::uint16_t>(reg(c, v0))); CALL(0x003BA400u, 0x0029682Cu);
L_0029682C:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296834:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    li(c, a0, reg(c, s0) + 15008u);
    c.budget -= 4;
    st16((reg(c, s0) + 15010u), static_cast<std::uint16_t>(reg(c, v0))); CALL(0x003BA400u, 0x00296844u);
L_00296844:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_0029684C:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    li(c, a0, reg(c, s0) + 15008u);
    c.budget -= 4;
    st16((reg(c, s0) + 15012u), static_cast<std::uint16_t>(reg(c, v0))); CALL(0x003BA400u, 0x0029685Cu);
L_0029685C:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296864:;
    c.f[0] = ld32((reg(c, s3) + 8u));
    li(c, a0, reg(c, s0) + 15008u);
    c.budget -= 4;
    st32((reg(c, s0) + 15016u), c.f[0]); CALL(0x003BA400u, 0x00296874u);
L_00296874:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_0029687C:;
    c.f[0] = ld32((reg(c, s3) + 8u));
    li(c, a0, reg(c, s0) + 15008u);
    c.budget -= 4;
    st32((reg(c, s0) + 15020u), c.f[0]); CALL(0x003BA400u, 0x0029688Cu);
L_0029688C:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296894:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    c.budget -= 3;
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
    c.r[v1].sd[0] = sx(0x42C80000u);
    c.r[v0].d[0] = ld16((reg(c, s3) + 6u));
    c.f[1] = reg(c, v1);
    c.f[0] = ld32((reg(c, s3) + 8u));
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    st32((reg(c, s0) + 15024u), c.f[0]);
    c.f[0] = ld32((reg(c, s3) + 12u));
    st32((reg(c, s0) + 15028u), c.f[1]);
    c.budget -= 10;
    { const bool t = c.r[v0].sd[0] < 0; st32((reg(c, s0) + 15032u), c.f[0]);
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
    st32((reg(c, s0) + 15036u), c.f[0]);
    c.budget -= 3;
    li(c, a0, reg(c, s0) + 15008u); CALL(0x003BA400u, 0x00296924u);
L_00296924:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_0029692C:;
    c.f[0] = ld32((reg(c, s3) + 8u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s3) + 6u)));
    c.f[1] = ld32((reg(c, s3) + 12u));
    c.r[a1].d[0] = ld16((reg(c, s3) + 4u));
    li(c, a0, reg(c, s0) + 15008u);
    st32((sp0 + 508u), reg(c, v0));
    st32((sp0 + 496u), c.f[0]);
    c.f[0] = reg(c, v1);
    st32((sp0 + 504u), c.f[1]);
    st16((reg(c, s0) + 15040u), static_cast<std::uint16_t>(reg(c, a1)));
    c.f[0] = fp::cvt_s_w(c.f[0]);
    st32((sp0 + 500u), c.f[0]);
    ld128((sp0 + 496u) & ~15u, c.r[v0]);
    c.budget -= 17;
    st128((reg(c, s0) + 15056u) & ~15u, c.r[v0]); CALL(0x003BA400u, 0x00296970u);
L_00296970:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296978:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    li(c, a0, reg(c, s0) + 15008u);
    c.budget -= 4;
    st16((reg(c, s0) + 15042u), static_cast<std::uint16_t>(reg(c, v0))); CALL(0x003BA400u, 0x00296988u);
L_00296988:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296990:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    li(c, a0, reg(c, s0) + 15008u);
    c.budget -= 4;
    st16((reg(c, s0) + 15044u), static_cast<std::uint16_t>(reg(c, v0))); CALL(0x003BA400u, 0x002969A0u);
L_002969A0:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002969A8:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    c.f[1] = ld32((reg(c, s3) + 8u));
    c.f[0] = ld32((reg(c, s3) + 12u));
    li(c, a0, reg(c, s0) + 15008u);
    st16((reg(c, s0) + 15080u), static_cast<std::uint16_t>(reg(c, v0)));
    st32((reg(c, s0) + 15072u), c.f[1]);
    c.budget -= 8;
    st32((reg(c, s0) + 15076u), c.f[0]); CALL(0x003BA400u, 0x002969C8u);
L_002969C8:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002969D0:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    li(c, a0, reg(c, s0) + 15008u);
    c.budget -= 4;
    st16((reg(c, s0) + 15082u), static_cast<std::uint16_t>(reg(c, v0))); CALL(0x003BA400u, 0x002969E0u);
L_002969E0:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_002969E8:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    c.f[0] = ld32((reg(c, s3) + 8u));
    li(c, a0, reg(c, s0) + 15008u);
    st16((reg(c, s0) + 15084u), static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 6;
    st32((reg(c, s0) + 15088u), c.f[0]); CALL(0x003BA400u, 0x00296A00u);
L_00296A00:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296A08:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    li(c, a0, reg(c, s0) + 15008u);
    c.budget -= 4;
    st16((reg(c, s0) + 15092u), static_cast<std::uint16_t>(reg(c, v0))); CALL(0x003BA400u, 0x00296A18u);
L_00296A18:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296A20:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    li(c, a0, reg(c, s0) + 15008u);
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    st8((reg(c, s0) + 15094u), static_cast<std::uint8_t>(reg(c, v0))); CALL(0x003BA400u, 0x00296A34u);
L_00296A34:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296A3C:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    li(c, a1, reg(c, s3) + 8u);
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, v1, reg(c, s3) + 12u);  if (t) { goto L_00296A60; } }
    c.f[13] = ld32((reg(c, a1)));
    c.budget -= 3;
    c.f[12] = ld32((reg(c, v1))); CALL(0x0013EF70u, 0x00296A58u);
L_00296A58:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296A60:;
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    c.f[12] = ld32((reg(c, v1)));
    c.f[13] = ld32((reg(c, a1)));
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 64u); CALL(0x0013EF70u, 0x00296A74u);
L_00296A74:;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 1;
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296A80:;
    li(c, t9, ld32((reg(c, s0) + 468u)));
    li(c, a1, reg(c, s3) + 8u);
    li(c, t9, ld32((reg(c, t9) + 212u)));
    c.budget -= 5;
    li(c, a0, reg(c, s0) + 192u); VCALL(0x00296A94u);
L_00296A94:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296A9C:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    st8((reg(c, s0) + 16295u), static_cast<std::uint8_t>(reg(c, v0)));
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296AB0:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    li(c, a0, reg(c, s0) + 15008u);
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    st8((reg(c, s0) + 15095u), static_cast<std::uint8_t>(reg(c, v0))); CALL(0x003BA400u, 0x00296AC4u);
L_00296AC4:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296ACC:;
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    st8((reg(c, s0) + 16984u), static_cast<std::uint8_t>(reg(c, v0)));
    c.budget -= 4;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296AE8:;
    li(c, v0, 0u + 1u);
    li(c, a0, reg(c, s0) + 192u);
    c.budget -= 4;
    st8((reg(c, s0) + 1760u), static_cast<std::uint8_t>(reg(c, v0))); CALL(0x0028DBD0u, 0x00296AF8u);
L_00296AF8:;
    li(c, t9, ld32((reg(c, s0) + 12u)));
    li(c, t9, ld32((reg(c, t9) + 72u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x00296B08u);
L_00296B08:;
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[12] = reg(c, v0);
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029F3F0u, 0x00296B18u);
L_00296B18:;
    li(c, v0, 0u + 1u);
    st8((reg(c, s0) + 17216u), static_cast<std::uint8_t>(reg(c, v0)));
    st8((reg(c, s0) + 17296u), static_cast<std::uint8_t>(reg(c, v0)));
    st8((reg(c, s0) + 17217u), static_cast<std::uint8_t>(reg(c, v0)));
    st8((reg(c, s0) + 17297u), static_cast<std::uint8_t>(reg(c, v0)));
    c.r[v0].d[0] = ld8((reg(c, s0) + 17620u));
    c.budget -= 8;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002959D4u | kUnwind; return true; } goto L_002959D4; } }
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x002959CCu | kUnwind; return true; }
    c.budget -= 2;
    st8((reg(c, s0) + 17620u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 17621u), static_cast<std::uint8_t>(0u));
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    st8((reg(c, s0) + 16954u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 16955u), static_cast<std::uint8_t>(0u));
    c.budget -= 6;
    st8((reg(c, s0) + 16956u), static_cast<std::uint8_t>(0u));
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296B40:;
    c.r[v0].sd[0] = sx(0x00470000u);
    li(c, a0, reg(c, s0) + 16224u);
    c.f[0] = ld32((reg(c, v0) - 1360u));
    st32((reg(c, s0) + 16224u), c.f[1]);
    c.budget -= 6;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(0x002B43A0u, 0x00296B58u);
L_00296B58:;
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00295A48u | kUnwind; return true; }
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296B84:;
    li(c, a0, reg(c, s0) + 16224u);
    c.budget -= 3;
    li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x00296B90u);
L_00296B90:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00295D1Cu | kUnwind; return true; } goto L_00295D1C; } }
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[0] = ld32((reg(c, v0) - 336u));
    c.budget -= 4;
    { const bool t = 0ull == 0ull; c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00295D1Cu | kUnwind; return true; } goto L_00295D1C; } }
L_00296BA8:;
    c.f[20] = ld32((reg(c, s0) + 24u));
    li(c, a0, reg(c, s0) + 16224u);
    c.budget -= 4;
    li(c, a1, 0u + 11u); CALL(0x002B3C50u, 0x00296BB8u);
L_00296BB8:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00296C40; } }
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[0] = ld32((reg(c, v0) - 328u));
    c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
    c.budget -= 3;
L_00296BCC:;
    li(c, a0, reg(c, s0) + 16224u);
    c.budget -= 3;
    li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x00296BD8u);
L_00296BD8:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x00470000u);
        c.f[0] = ld32((reg(c, v0) - 288u));
        c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
        c.budget -= 3;
    }
    c.r[v0].sd[0] = sx(0x4F000000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[20]));
    c.budget -= 6;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[20]);
        li(c, v1, c.f[0]);
        c.budget -= 4;
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[20], c.f[0]);
        c.r[v0].sd[0] = sx(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        c.budget -= 7;
    }
    c.r[v0].d[0] = ld16((reg(c, s3) + 4u));
    li(c, v0, reg(c, v0) + reg(c, s0));
    c.budget -= 4;
    st8((reg(c, v0) + 16940u), static_cast<std::uint8_t>(reg(c, v1)));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00295D84u | kUnwind; return true; }
    li(c, v0, 0u + 1u);
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.budget -= 4;
    st8((reg(c, s0) + 17621u), static_cast<std::uint8_t>(reg(c, v0)));
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296C40:;
    li(c, a0, reg(c, s0) + 16224u);
    c.budget -= 3;
    li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x00296C4Cu);
L_00296C4C:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00296BCCu | kUnwind; return true; } goto L_00296BCC; } }
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[0] = ld32((reg(c, v0) - 336u));
    c.budget -= 4;
    { const bool t = 0ull == 0ull; c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00296BCCu | kUnwind; return true; } goto L_00296BCC; } }
L_00296C64:;
    c.r[v0].d[0] = 0ull | 65535ull;
    li(c, v1, 0u + 1u);
    c.budget -= 2;
L_00296C6C:;
    st16((reg(c, s0) + 17428u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
    c.r[v0].sd[0] = sx(0x00470000u);
    st16((reg(c, s0) + 17430u), static_cast<std::uint16_t>(0u));
    c.f[1] = ld32((reg(c, v0) + 176u));
    st8((reg(c, s0) + 17432u), static_cast<std::uint8_t>(reg(c, v1)));
    st32((reg(c, s0) + 17436u), 0u);
    st32((reg(c, s0) + 17440u), 0u);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[0] = ld32((reg(c, v0) + 184u));
    st32((reg(c, s0) + 17444u), c.f[1]);
    c.r[v0].sd[0] = sx(0x3C230000u);
    st32((reg(c, s0) + 17448u), c.f[0]);
    c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
    st8((reg(c, s0) + 17452u), static_cast<std::uint8_t>(reg(c, v1)));
    st32((reg(c, s0) + 17456u), reg(c, v0));
    st32((reg(c, s0) + 17460u), 0u);
    st32((reg(c, s0) + 17464u), 0u);
    st32((reg(c, s0) + 17468u), 0u);
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    c.budget -= 22;
    li(c, a0, reg(c, v0) + combate::camara_pelea); CALL(0x00288BA0u, 0x00296CC4u);
L_00296CC4:;
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00295EACu | kUnwind; return true; }
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296CCC:;
    li(c, s2, ld32((reg(c, s0) + 80u)));
    c.budget -= 3;
    li(c, a0, sp0 + 576u); CALL(0x00322CE0u, 0x00296CD8u);
L_00296CD8:;
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s3) + 6u)));
    c.f[0] = ld32((reg(c, s3) + 8u));
    st32((sp0 + 428u), reg(c, v0));
    st32((sp0 + 412u), reg(c, v0));
    c.f[1] = ld32((reg(c, s3) + 12u));
    ld128((reg(c, s2)) & ~15u, c.r[v0]);
    li(c, a1, sp0 + 576u);
    li(c, v1, sp0 + 624u);
    st32((sp0 + 400u), 0u);
    st32((sp0 + 404u), 0u);
    c.r[a2].d[0] = c.r[s1].d[0] & 65535ull;
    st32((sp0 + 408u), 0u);
    st32((sp0 + 416u), c.f[0]);
    c.f[0] = reg(c, a0);
    st128((reg(c, a1)) & ~15u, c.r[v0]);
    st32((sp0 + 424u), c.f[1]);
    ld128((reg(c, s2) + 16u) & ~15u, c.r[a0]);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    st128((reg(c, a1) + 16u) & ~15u, c.r[a0]);
    st32((sp0 + 420u), c.f[0]);
    ld128((reg(c, s2) + 32u) & ~15u, c.r[a0]);
    ld128((sp0 + 416u) & ~15u, c.r[v0]);
    st128((reg(c, a1) + 32u) & ~15u, c.r[a0]);
    ld128((reg(c, s2) + 48u) & ~15u, c.r[a0]);
    st128((reg(c, a1) + 48u) & ~15u, c.r[a0]);
    st128((reg(c, v1)) & ~15u, c.r[v0]);
    li(c, v0, ld32((reg(c, s0) + 80u)));
    c.f[5] = ld32((reg(c, v1)));
    c.f[3] = ld32((reg(c, v1) + 4u));
    c.f[1] = ld32((reg(c, v1) + 8u));
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((sp0 + 400u) & ~15u, c.r[v0]);
    c.f[4] = ld32((sp0 + 400u));
    c.f[2] = ld32((sp0 + 404u));
    c.f[0] = ld32((sp0 + 408u));
    c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((reg(c, v1)), c.f[4]);
    st32((reg(c, v1) + 4u), c.f[2]);
    c.budget -= 43;
    { const bool t = c.r[s4].d[0] == 0ull; st32((reg(c, v1) + 8u), c.f[0]);
        if (!t) {
            c.budget -= 2;
            c.r[a3].d[0] = c.r[s0].d[0] + 0ull;
        } else {
            c.r[a3].d[0] = 0ull + 0ull;
            c.budget -= 1;
        }
    }
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, sp0 + 576u); CALL(0x002A1750u, 0x00296D9Cu);
L_00296D9C:;
    c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    { const bool t = c.r[s2].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00296558u | kUnwind; return true; } goto L_00296558; } }
    li(c, t9, ld32((reg(c, s2) + 144u)));
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    li(c, t9, ld32((reg(c, t9) + 100u)));
    c.budget -= 5;
    li(c, a1, sp0 + 576u); VCALL(0x00296DBCu);
L_00296DBC:;
    li(c, a0, reg(c, s0) + 192u);
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 4;
    c.r[a2].d[0] = c.r[s1].d[0] + 0ull; CALL(0x001F9F90u, 0x00296DCCu);
L_00296DCC:;
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00296558u | kUnwind; return true; }
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296DD4:;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, 0u + 3u); CALL(0x00295680u, 0x00296DE0u);
L_00296DE0:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00296620u | kUnwind; return true; }
    c.budget -= 2;
    c.r[s1].d[0] = c.r[s1].d[0] & 255ull;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
L_00296DE8:;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, 0u + 3u); CALL(0x00295680u, 0x00296DF4u);
L_00296DF4:;
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00296698u | kUnwind; return true; }
    c.r[v0].d[0] = 0ull < c.r[s1].d[0] ? 1ull : 0ull;
    c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
    c.budget -= 4;
    c.r[s1].d[0] = c.r[v0].d[0] & 255ull;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.budget -= 1;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 720u);  c.pc = to; return true; }
}

// ---- bloque 75 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// FUN_00297160: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 28D1E0, 28D260, 29E440, 29F3F0, 2A6AA0, 2A6CA0. Evidencia: traduccion. Confianza: baja.
bool fighter_update_lying_00297160(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x41200000u);
    st64((sp0 + 16u), c.r[ra].d[0]);
    c.f[0] = reg(c, v1);
    st128((sp0) & ~15u, c.r[s0]);
    c.f[1] = ld32((reg(c, a0) + luchador::tiempo_invulnerable));
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 9;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (t) {
            c.budget -= 2;
            st32((reg(c, s0) + luchador::tiempo_invulnerable), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00297184u | kUnwind; return true; }
        }
    }
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((reg(c, s0) + 17748u), 0u);
    st32((sp0 + 44u), reg(c, v1));
    c.f[2] = 0u;
    st32((sp0 + 32u), 0u);
    st32((sp0 + 36u), 0u);
    st32((sp0 + 40u), 0u);
    st32((reg(c, s0) + 17752u), 0u);
    st8((reg(c, s0) + 17756u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 17757u), static_cast<std::uint8_t>(0u));
    ld128((sp0 + 32u) & ~15u, c.r[v1]);
    st16((reg(c, s0) + luchador::bba_pedido), static_cast<std::uint16_t>(0u));
    st128((reg(c, s0) + luchador::vel_x) & ~15u, c.r[v1]);
    c.f[0] = ld32((reg(c, gp) - 30608u));
    st32((reg(c, s0) + 16860u), c.f[0]);
    c.f[1] = ld32((reg(c, s0) + luchador::dt));
    c.f[0] = ld32((reg(c, s0) + 16880u));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[2]));
    c.budget -= 21;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s0) + 16880u), c.f[0]);
        if (t) {
            c.budget -= 2;
            st32((reg(c, s0) + 16880u), c.f[2]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002971D8u | kUnwind; return true; }
        }
    }
    c.f[1] = ld32((reg(c, s0) + 16880u));
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 6;
    { const bool t = !(c.fcr31 & kFpuCondition); li(c, v1, 0u + 1u);
        if (!t) {
            c.r[v1].d[0] = 0ull + 0ull;
            c.budget -= 1;
        }
    }
    c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.f[1] = ld32((reg(c, s0) + luchador::estado_vida));
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 6;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.r[a0].d[0] = ld16((reg(c, s0) + luchador::accion));
            li(c, v1, 0u + 1537u);
            c.budget -= 4;
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                li(c, v1, 0u + 1536u);
                c.budget -= 3;
                if (c.r[a0].d[0] != c.r[v1].d[0]) {
                    c.budget -= 2;
                } else {
                    c.r[v0].d[0] = 0ull + 0ull;
                    li(c, a2, 0u + 1792u);
                    c.r[a3].d[0] = c.r[v0].d[0] << 48;
                    li(c, a1, 0u + 7u);
                    c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
                    c.budget -= 7;
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029E440u, 0x00297258u);
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    c.f[12] = reg(c, v0);
                    c.budget -= 4;
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029F3F0u, 0x00297268u);
                    c.f[12] = 0u;
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                    li(c, a1, 0u + 1130u);
                    c.budget -= 5;
                    c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A6AA0u, 0x0029727Cu);
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                    li(c, a1, 0u + 21u);
                    li(c, a2, 0u + 22u);
                    c.r[a3].d[0] = 0ull + 0ull;
                    c.budget -= 6;
                    c.r[t0].d[0] = 0ull + 0ull; CALL(0x002A6CA0u, 0x00297294u);
                    c.budget -= 2;
                    st16((reg(c, s0) + luchador::golpes_seguidos), static_cast<std::uint16_t>(0u));
                }
            } else {
                c.r[v0].d[0] = 0ull + 0ull;
                li(c, a2, 0u + 1793u);
                c.r[a3].d[0] = c.r[v0].d[0] << 48;
                li(c, a1, 0u + 7u);
                c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
                c.budget -= 7;
                c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029E440u, 0x002972B8u);
                c.r[v0].sd[0] = sx(0x3F800000u);
                c.f[12] = reg(c, v0);
                c.budget -= 4;
                c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029F3F0u, 0x002972C8u);
                c.f[12] = 0u;
                c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                li(c, a1, 0u + 1140u);
                c.budget -= 5;
                c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A6AA0u, 0x002972DCu);
                c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                li(c, a1, 0u + 21u);
                li(c, a2, 0u + 22u);
                c.r[a3].d[0] = 0ull + 0ull;
                c.budget -= 6;
                c.r[t0].d[0] = 0ull + 0ull; CALL(0x002A6CA0u, 0x002972F4u);
                c.budget -= 2;
                st16((reg(c, s0) + luchador::golpes_seguidos), static_cast<std::uint16_t>(0u));
            }
        } else {
            c.budget -= 2;
            li(c, a0, reg(c, s0) + 192u); CALL(0x0028D260u, 0x00297314u);
            li(c, a0, reg(c, s0) + 192u);
            c.budget -= 3;
            c.r[a1].d[0] = 0ull + 0ull; CALL(0x0028D1E0u, 0x00297320u);
            c.r[a0].d[0] = ld16((reg(c, s0) + luchador::id_personaje));
            c.r[v1].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
            c.budget -= 4;
            if (c.r[v1].d[0] != 0ull) {
                c.budget -= 2;
                c.r[v1].d[0] = 0ull + 0ull;
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00297348u | kUnwind; return true; }
            } else {
                c.r[at].d[0] = c.r[a0].sd[0] < 38ll ? 1ull : 0ull;
                c.budget -= 3;
                if (c.r[at].d[0] != 0ull) {
                    c.budget -= 2;
                    c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                } else {
                    c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(2ll);
                    c.budget -= 1;
                }
            }
            c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
            c.r[v1].d[0] = c.r[v1].d[0] ^ 0ull;
            c.r[v1].d[0] = c.r[v1].d[0] < static_cast<std::uint64_t>(1ll) ? 1ull : 0ull;
            c.budget -= 5;
            if (c.r[v1].d[0] != 0ull) {
                c.r[ra].d[0] = ld64((sp0 + 16u));
                c.budget -= 1;
                ld128((sp0) & ~15u, c.r[s0]);
                c.budget -= 3;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
            }
            st32((reg(c, s0) + 40u), 0u);
            c.r[v0].d[0] = 0ull + 0ull;
            st32((reg(c, s0) + 36u), 0u);
            c.r[a3].d[0] = c.r[v0].d[0] << 48;
            c.r[v1].sd[0] = sx(0x3F800000u);
            st8((reg(c, s0) + 32u), static_cast<std::uint8_t>(0u));
            c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
            st32((reg(c, s0) + luchador::escala_tiempo), reg(c, v1));
            li(c, a2, 0u + 2816u);
            li(c, a1, 0u + 8u);
            c.budget -= 12;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029E440u, 0x0029738Cu);
            st8((reg(c, s0) + 16984u), static_cast<std::uint8_t>(0u));
            c.budget -= 1;
        }
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 16u));
        ld128((sp0) & ~15u, c.r[s0]);
        c.budget -= 3;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
    }
    c.r[ra].d[0] = ld64((sp0 + 16u));
    c.budget -= 1;
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
}

// FUN_00297640: inicializa el objeto a0: llama FUN_0029E440(a0, 6, 1282, 0), FUN_002A6AA0(a0, 1090, 0), pone bytes +1760 y +1761 a 1,
// un Vec4 (0, 0, 0, 1) en +16848, un float global en +16860, byte +16928 = 0, llama FUN_002A74B0 y FUN_002A7080(a0, 23); si
// *(a0+16620) != 0 convierte un u16 global a float en f12 y llama a un metodo virtual (+220) con el byte global como a1.
// Evidencia: traduccion. Confianza: baja.
bool fighter_enter_ground_hit_0502_00297640(Cpu &c, std::uint32_t depth) {
    enter(c, 64, 16);
    li(c, v0, 0u);
    c.r[a3].d[0] = c.r[v0].d[0] << 48;
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    li(c, a2, 1282u);
    move(c, s0, a0);
    c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
    c.budget -= 10;
    li(c, a1, 6u);
    CALL(0x0029E440u, 0x00297668u);
    c.f[12] = 0u;
    move(c, a0, s0);
    li(c, a1, 1090u);
    c.budget -= 5;
    li(c, a2, 0u);
    CALL(0x002A6AA0u, 0x0029767Cu);
    li(c, v0, 0x3F800000u);
    li(c, a2, 1u);
    st32(t + 32u, 0u);
    move(c, a0, s0);
    st32(t + 44u, reg(c, v0));
    li(c, a1, 36u);
    st32(t + 36u, 0u);
    st32(t + 40u, 0u);
    st8(reg(c, s0) + 1760u, static_cast<std::uint8_t>(reg(c, a2)));
    st8(reg(c, s0) + 1761u, static_cast<std::uint8_t>(reg(c, a2)));
    ld128((t + 32u) & ~15u, c.r[v0]);
    st8(reg(c, s0) + 16928u, 0);
    st128((reg(c, s0) + luchador::vel_x) & ~15u, c.r[v0]);
    c.f[0] = ld32(reg(c, gp) - 30608u);
    c.budget -= 16;
    st32(reg(c, s0) + 16860u, c.f[0]);
    CALL(0x002A74B0u, 0x002976BCu);
    move(c, a0, s0);
    c.budget -= 3;
    li(c, a1, 23u);
    CALL(0x002A7080u, 0x002976C8u);
    li(c, a0, ld32(reg(c, s0) + luchador::control));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.r[a1].sd[0] = static_cast<std::int32_t>(0x00470000u);
        li(c, a1, reg(c, a1) - 3012u);
        c.r[v0].d[0] = ld16(reg(c, a1) + 2u);
        c.budget -= 5;
        if (c.r[v0].sd[0] < 0) {
            li(c, v1, reg(c, v0) >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[12] = fp::cvt_s_w(c.f[0]);
            c.f[12] = fp::ee::add(c.fcr31, c.f[12], c.f[12]);
            c.budget -= 7;
        } else {
            c.f[0] = reg(c, v0);
            c.budget -= 3;
            c.f[12] = fp::cvt_s_w(c.f[0]);
        }
        li(c, t9, ld32(reg(c, a0) + 56u));
        li(c, t9, ld32(reg(c, t9) + 220u));
        c.budget -= 4;
        c.r[a1].d[0] = ld8(reg(c, a1));
        if (!jalv(c, 0x00297720u, depth)) return true;
    }
    st8(reg(c, s0) + 16984u, 0);
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 64);
}

// FUN_00297CB0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_00297CB0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 32u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x447A0000u);
    c.r[a1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 20u), reg(c, v1));
    c.r[v1].sd[0] = sx(0xBF800000u);
    st32((sp0 + 16u), 0u);
    st32((sp0 + 24u), 0u);
    st32((sp0 + 28u), reg(c, a1));
    st32((sp0 + 12u), reg(c, a1));
    ld128((sp0 + 16u) & ~15u, c.r[a1]);
    st32((sp0 + 4u), reg(c, v1));
    st32((sp0), 0u);
    st32((sp0 + 8u), 0u);
    ld128((sp0) & ~15u, c.r[v1]);
    st128((reg(c, a0)) & ~15u, c.r[a1]);
    st128((reg(c, a0) + 16u) & ~15u, c.r[v1]);
    c.budget -= 18;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 32u);  c.pc = to; return true; }
}

// FUN_00297D00: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_00297D00(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 16u); sp0 = reg(c, sp);
    st8((reg(c, a0)), static_cast<std::uint8_t>(0u));
    st8((reg(c, a0) + 1u), static_cast<std::uint8_t>(0u));
    c.r[v1].d[0] = 0ull + 0ull;
    st8((reg(c, a0) + 2u), static_cast<std::uint8_t>(0u));
    st8((reg(c, a0) + 3u), static_cast<std::uint8_t>(0u));
    st8((reg(c, a0) + 4u), static_cast<std::uint8_t>(0u));
    st8((reg(c, a0) + 5u), static_cast<std::uint8_t>(0u));
    st8((reg(c, a0) + 6u), static_cast<std::uint8_t>(0u));
    c.budget -= 9;
    { bool again;
    do {
        c.r[a2].d[0] = c.r[v1].d[0] & 65535ull;
        li(c, a1, reg(c, v1) + 1u);
        li(c, a2, reg(c, a0) + reg(c, a2));
        c.r[a1].d[0] = c.r[a1].d[0] & 65535ull;
        st8((reg(c, a2) + 7u), static_cast<std::uint8_t>(0u));
        li(c, a1, reg(c, a0) + reg(c, a1));
        st8((reg(c, a1) + 7u), static_cast<std::uint8_t>(0u));
        li(c, a1, reg(c, v1) + 2u);
        c.r[a2].d[0] = c.r[a1].d[0] & 65535ull;
        li(c, a1, reg(c, v1) + 3u);
        li(c, a2, reg(c, a0) + reg(c, a2));
        c.r[a1].d[0] = c.r[a1].d[0] & 65535ull;
        st8((reg(c, a2) + 7u), static_cast<std::uint8_t>(0u));
        li(c, a1, reg(c, a0) + reg(c, a1));
        st8((reg(c, a1) + 7u), static_cast<std::uint8_t>(0u));
        li(c, a1, reg(c, v1) + 4u);
        c.r[a2].d[0] = c.r[a1].d[0] & 65535ull;
        li(c, a1, reg(c, v1) + 5u);
        li(c, a2, reg(c, a0) + reg(c, a2));
        c.r[a1].d[0] = c.r[a1].d[0] & 65535ull;
        st8((reg(c, a2) + 7u), static_cast<std::uint8_t>(0u));
        li(c, a1, reg(c, a0) + reg(c, a1));
        st8((reg(c, a1) + 7u), static_cast<std::uint8_t>(0u));
        li(c, a1, reg(c, v1) + 6u);
        c.r[a1].d[0] = c.r[a1].d[0] & 65535ull;
        li(c, v1, reg(c, v1) + 7u);
        li(c, a1, reg(c, a0) + reg(c, a1));
        c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
        st8((reg(c, a1) + 7u), static_cast<std::uint8_t>(0u));
        c.r[a1].d[0] = c.r[v1].sd[0] < 14ll ? 1ull : 0ull;
        c.budget -= 32;
        again = c.r[a1].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00297D24u | kUnwind; return true; } }
    } while (again); }
    c.r[v1].sd[0] = sx(0x3F800000u);
    li(c, a1, 0u + 255u);
    st32((sp0), 0u);
    st32((sp0 + 12u), reg(c, v1));
    st32((sp0 + 4u), 0u);
    st32((sp0 + 8u), 0u);
    ld128((sp0) & ~15u, c.r[v1]);
    st8((reg(c, a0) + 21u), static_cast<std::uint8_t>(reg(c, a1)));
    st8((reg(c, a0) + 22u), static_cast<std::uint8_t>(reg(c, a1)));
    st128((reg(c, a0) + 32u) & ~15u, c.r[v1]);
    st16((reg(c, a0) + 48u), static_cast<std::uint16_t>(0u));
    c.budget -= 13;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 16u);  c.pc = to; return true; }
}

// FUN_00298420: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1F9EA0, 29E440, 2A6AA0. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_airborne_040A_00298420(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 76u), reg(c, v0));
    li(c, a2, 0u + 1034u);
    c.r[v0].d[0] = 0ull + 0ull;
    st64((sp0 + 48u), c.r[ra].d[0]);
    c.r[a3].d[0] = c.r[v0].d[0] << 48;
    st32((sp0 + 64u), 0u);
    st32((sp0 + 68u), 0u);
    c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
    st32((sp0 + 72u), 0u);
    ld128((sp0 + 64u) & ~15u, c.r[v0]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0), c.f[20]);
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull;
    c.f[20] = c.f[12];
    li(c, a1, 0u + 5u);
    st128((reg(c, s1) + 16848u) & ~15u, c.r[v0]);
    c.f[0] = ld32((reg(c, gp) - 30608u));
    st32((reg(c, a0) + 16860u), c.f[0]);
    c.budget -= 24;
    st32((reg(c, a0) + 16872u), 0u); CALL(0x0029E440u, 0x00298480u);
    c.r[a2].d[0] = ld16((reg(c, s1) + 16904u));
    c.budget -= 3;
    if (c.r[a2].d[0] != 0ull) {
        li(c, v0, ld32((reg(c, s1) + 16908u)));
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            li(c, a0, reg(c, v0) + 192u);
            c.budget -= 3;
            c.r[a1].d[0] = c.r[s1].d[0] + 0ull; CALL(0x001F9EA0u, 0x002984A4u);
            st16((reg(c, s1) + 16904u), static_cast<std::uint16_t>(0u));
            st32((reg(c, s1) + 16908u), 0u);
            c.budget -= 2;
        }
    }
    c.f[12] = 0u;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    li(c, a1, 0u + 1061u);
    c.budget -= 5;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A6AA0u, 0x002984C0u);
    st8((reg(c, s1) + 1760u), static_cast<std::uint8_t>(0u));
    li(c, v1, 0u + 1u);
    st8((reg(c, s1) + 1761u), static_cast<std::uint8_t>(reg(c, v1)));
    st8((reg(c, s1) + 16961u), static_cast<std::uint8_t>(0u));
    st16((reg(c, s1) + 16964u), static_cast<std::uint16_t>(0u));
    st32((reg(c, s1) + 16980u), reg(c, s0));
    st32((reg(c, s1) + 16976u), c.f[20]);
    st8((reg(c, s1) + 16928u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s1) + 16984u), static_cast<std::uint8_t>(0u));
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 15;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
}

// FUN_00298C10: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 145500, 145530, 145610, 1F9EA0, 288D30, 29E440, 2A6AA0, 2A7080, 2A74B0, 2AECB0, 3239D0, 323F00. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_airborne_wall_hit_0403_00298C10(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 432u); sp0 = reg(c, sp);
    st64((sp0 + 96u), c.r[ra].d[0]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    c.r[v0].d[0] = ld8((reg(c, a0) + luchador::choque_escenario));
    c.budget -= 11;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;  if (t) { goto L_00298FEC; } }
    c.r[v0].d[0] = ld8((reg(c, s0) + 17124u));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull + 0ull;
        c.r[ra].d[0] = ld64((sp0 + 96u));
        c.f[20] = ld32((sp0));
        ld128((sp0 + 80u) & ~15u, c.r[s4]);
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 9;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 432u);  c.pc = to; return true; }
    }
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    li(c, s3, ld32((reg(c, v0) + combate::escenario)));
    c.budget -= 4;
    { const bool t = c.r[s3].d[0] == 0ull;  if (t) { goto L_00298FEC; } }
    c.r[v0].d[0] = ld8((reg(c, s0) + 17141u));
    li(c, v1, 0u + 255u);
    c.budget -= 4;
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00298C80u | kUnwind; return true; }
    } else {
        c.r[v0].d[0] = ld8((reg(c, s0) + 17142u));
        c.budget -= 3;
        if (c.r[v0].d[0] != c.r[v1].d[0]) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        } else {
            c.r[v0].d[0] = 0ull + 0ull;
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00298FEC; } }
    c.r[s2].d[0] = ld8((reg(c, s0) + 17141u));
    li(c, v0, 0u + 255u);
    c.r[s1].d[0] = ld8((reg(c, s0) + 17142u));
    c.budget -= 5;
    { const bool t = c.r[s2].d[0] != c.r[v0].d[0]; c.r[s4].d[0] = 0ull + 0ull;
        if (t) {
            li(c, v1, ld32((reg(c, s0) + luchador::puntero_nodo)));
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
            c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
            li(c, a2, sp0 + 368u);
            st32((sp0 + 380u), reg(c, v0));
            st32((sp0 + 368u), 0u);
            st32((sp0 + 372u), 0u);
            st32((sp0 + 376u), 0u);
            ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
            c.budget -= 12;
            st128((sp0 + 368u) & ~15u, c.r[v0]); CALL(0x002AECB0u, 0x00298F80u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00298C9Cu | kUnwind; return true; } goto L_00298C9C; } }
            c.budget -= 2;
            c.r[s4].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00298C9Cu | kUnwind; return true; }
        }
    }
L_00298C9C:;
    c.r[a1].d[0] = c.r[s1].d[0] & 255ull;
    li(c, v0, 0u + 255u);
    c.budget -= 4;
    if (c.r[a1].d[0] != c.r[v0].d[0]) {
        li(c, v1, ld32((reg(c, s0) + luchador::puntero_nodo)));
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
        li(c, a2, sp0 + 352u);
        st32((sp0 + 364u), reg(c, v0));
        st32((sp0 + 352u), 0u);
        st32((sp0 + 356u), 0u);
        st32((sp0 + 360u), 0u);
        ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
        c.budget -= 11;
        st128((sp0 + 352u) & ~15u, c.r[v0]); CALL(0x002AECB0u, 0x00298FBCu);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00298CACu | kUnwind; return true; } goto L_00298CAC; } }
        c.budget -= 2;
        c.r[s4].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00298CACu | kUnwind; return true; }
    }
L_00298CAC:;
    c.budget -= 2;
    if (c.r[s4].d[0] != 0ull) {
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        li(c, a1, 0u + 38u);
        c.budget -= 4;
        li(c, a2, 0u + 1u); CALL(0x002A74B0u, 0x00298FDCu);
        c.budget -= 2;
        li(c, v0, 0u + 255u);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00298CB8u | kUnwind; return true; }
    } else {
        li(c, v0, 0u + 255u);
        c.budget -= 1;
    }
    c.budget -= 2;
    if (c.r[s2].d[0] == c.r[v0].d[0]) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull + 0ull;
        c.r[ra].d[0] = ld64((sp0 + 96u));
        c.f[20] = ld32((sp0));
        ld128((sp0 + 80u) & ~15u, c.r[s4]);
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 9;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 432u);  c.pc = to; return true; }
    }
    st32((reg(c, s0) + 40u), 0u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((reg(c, s0) + 36u), 0u);
    c.r[v0].sd[0] = sx(0x40A00000u);
    st8((reg(c, s0) + 32u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s0) + luchador::escala_tiempo), reg(c, v1));
    c.budget -= 8;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 28u), reg(c, v0));  if (t) { goto L_00298FEC; } }
L_00298CE0:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, reg(c, v0) + 192u);
        c.budget -= 3;
        c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x001F9EA0u, 0x00298CF4u);
        st16((reg(c, s0) + 16904u), static_cast<std::uint16_t>(0u));
        st32((reg(c, s0) + 16908u), 0u);
        c.budget -= 2;
    }
L_00298CFC:;
    c.f[12] = 0u;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    li(c, a1, 0u + 1100u);
    c.budget -= 5;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A6AA0u, 0x00298D10u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, 0u + 24u); CALL(0x002A7080u, 0x00298D1Cu);
    li(c, v0, 0u + 1u);
    c.r[a0].sd[0] = sx(0x3F800000u);
    st8((reg(c, s0) + 1760u), static_cast<std::uint8_t>(reg(c, v0)));
    c.r[v1].sd[0] = sx(0x41600000u);
    st8((reg(c, s0) + 1761u), static_cast<std::uint8_t>(reg(c, v0)));
    c.r[v0].sd[0] = sx(0x00470000u);
    st32((reg(c, s0) + 40u), 0u);
    c.f[12] = ld32((reg(c, v0) - 2208u));
    st32((reg(c, s0) + 36u), 0u);
    st8((reg(c, s0) + 32u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s0) + luchador::escala_tiempo), reg(c, a0));
    st32((sp0 + 192u), 0u);
    st32((sp0 + 204u), reg(c, a0));
    st32((sp0 + 196u), 0u);
    c.r[v0].sd[0] = sx(0x00470000u);
    st32((sp0 + 200u), 0u);
    c.f[13] = ld32((reg(c, v0) - 2200u));
    st32((reg(c, s0) + 28u), reg(c, v1));
    ld128((sp0 + 192u) & ~15u, c.r[v0]);
    st128((reg(c, s0) + luchador::vel_x) & ~15u, c.r[v0]);
    c.f[0] = ld32((reg(c, gp) - 30608u));
    st32((reg(c, s0) + 16860u), c.f[0]);
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    c.budget -= 25;
    li(c, a0, reg(c, v0) + combate::camara_pelea); CALL(0x00288D30u, 0x00298D80u);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.f[1] = ld32((reg(c, v0) + 104u));
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
    c.budget -= 7;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.budget -= 2;
        st32((reg(c, s0) + luchador::tiempo_invulnerable), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00298DB0u | kUnwind; return true; }
    } else {
        c.f[0] = ld32((reg(c, s0) + luchador::tiempo_invulnerable));
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 4;
        if (!(!(c.fcr31 & kFpuCondition))) {
            st32((reg(c, s0) + luchador::tiempo_invulnerable), c.f[1]);
            c.budget -= 1;
        }
    }
    st16((reg(c, s0) + 16964u), static_cast<std::uint16_t>(0u));
    c.r[v0].sd[0] = sx(0x3E4C0000u);
    c.f[1] = ld32((reg(c, s0) + 17076u));
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    li(c, a1, ld32((reg(c, s0) + luchador::puntero_nodo)));
    c.f[0] = reg(c, v0);
    li(c, a0, sp0 + 112u);
    c.f[20] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 10;
    li(c, s1, reg(c, a1) + 48u); CALL(0x00137CA0u, 0x00298DD8u);
    c.budget -= 2;
    li(c, a0, sp0 + 112u); CALL(0x00145530u, 0x00298DE0u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00145500u, 0x00298DE8u);
    li(c, a0, sp0 + 256u);
    c.budget -= 3;
    li(c, a1, sp0 + 112u); CALL(0x00137CA0u, 0x00298DF4u);
    c.f[0] = c.f[20] ^ fp::kSign;
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 328u), c.f[0]);
    st32((sp0 + 332u), reg(c, v0));
    li(c, a0, sp0 + 336u);
    li(c, a1, sp0 + 320u);
    li(c, a2, sp0 + 256u);
    st32((sp0 + 320u), 0u);
    c.budget -= 10;
    st32((sp0 + 324u), 0u); CALL(0x003239D0u, 0x00298E1Cu);
    ld128((sp0 + 336u) & ~15u, c.r[v0]);
    c.r[a1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 400u), 0u);
    c.f[3] = ld32((reg(c, s1)));
    st32((sp0 + 404u), 0u);
    li(c, v1, sp0 + 388u);
    st32((sp0 + 408u), 0u);
    li(c, a0, sp0 + 384u);
    st32((sp0 + 412u), reg(c, a1));
    st128((sp0 + 400u) & ~15u, c.r[v0]);
    c.f[2] = ld32((sp0 + 400u));
    c.f[1] = ld32((sp0 + 404u));
    c.f[0] = ld32((sp0 + 408u));
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    st32((reg(c, s1)), c.f[2]);
    c.f[2] = ld32((reg(c, s1) + 4u));
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    st32((reg(c, s1) + 4u), c.f[1]);
    c.f[1] = ld32((reg(c, s1) + 8u));
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((reg(c, s1) + 8u), c.f[0]);
    li(c, s1, ld32((reg(c, s0) + luchador::puntero_nodo)));
    c.f[0] = ld32((reg(c, gp) - 30456u));
    st32((sp0 + 396u), reg(c, a1));
    st32((sp0 + 384u), 0u);
    st32((reg(c, v1)), 0u);
    st32((sp0 + 392u), 0u);
    ld128((reg(c, s0) + 17152u) & ~15u, c.r[v0]);
    st128((sp0 + 384u) & ~15u, c.r[v0]);
    c.budget -= 31;
    st32((reg(c, v1)), c.f[0]); CALL(0x00323F00u, 0x00298E98u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.r[v0].sd[0] = sx(0xBF800000u);
    st32((sp0 + 208u), 0u);
    c.f[4] = ld32((sp0 + 384u));
    st32((sp0 + 212u), reg(c, v0));
    c.f[2] = ld32((sp0 + 388u));
    st32((sp0 + 216u), 0u);
    c.f[0] = ld32((sp0 + 392u));
    st32((sp0 + 220u), reg(c, v1));
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    ld128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
    li(c, a1, sp0 + 176u);
    st32((sp0 + 224u), 0u);
    li(c, a2, sp0 + 240u);
    st32((sp0 + 228u), 0u);
    li(c, a3, sp0 + 208u);
    st32((sp0 + 232u), 0u);
    st32((sp0 + 236u), reg(c, v1));
    st128((sp0 + 224u) & ~15u, c.r[v0]);
    c.f[5] = ld32((sp0 + 224u));
    st32((sp0 + 252u), reg(c, v1));
    c.f[3] = ld32((sp0 + 228u));
    st32((sp0 + 188u), reg(c, v1));
    c.f[1] = ld32((sp0 + 232u));
    st32((sp0 + 176u), 0u);
    st32((sp0 + 180u), 0u);
    st32((sp0 + 184u), 0u);
    c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 240u), c.f[4]);
    st32((sp0 + 244u), c.f[2]);
    st32((sp0 + 248u), c.f[0]);
    ld128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
    c.budget -= 36;
    st128((sp0 + 176u) & ~15u, c.r[v0]); CALL(0x00145610u, 0x00298F28u);
    c.r[v1].sd[0] = sx(0x3E4C0000u);
    li(c, v0, 0u + 1u);
    c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
    st32((reg(c, s0) + 17076u), reg(c, v1));
    c.budget -= 6;
    st8((reg(c, s0) + 16984u), static_cast<std::uint8_t>(0u));
    c.r[ra].d[0] = ld64((sp0 + 96u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 432u);  c.pc = to; return true; }
L_00298FEC:;
    c.r[v0].d[0] = 0ull + 0ull;
    li(c, a2, 0u + 1027u);
    c.r[a3].d[0] = c.r[v0].d[0] << 48;
    li(c, a1, 0u + 5u);
    c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
    c.budget -= 7;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029E440u, 0x00299008u);
    c.r[a2].d[0] = ld16((reg(c, s0) + 16904u));
    c.budget -= 3;
    { const bool t = c.r[a2].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00298CFCu | kUnwind; return true; } goto L_00298CFC; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, v0, ld32((reg(c, s0) + 16908u)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00298CE0u | kUnwind; return true; } goto L_00298CE0; } }
}

// ---- bloque 58 ---------------------------------------------------------------------------------------------------------

// FUN_00299570(a0): con f21 = 16.0 y f20 = -8.0, repite 10 veces (contador u16 en s3): m = *(a0+80); FUN_00322CE0(sp+160); copia 64 bytes de m a sp+160 (4 x 16);
// *(sp+212) = *(sp+212) - 4.0; r1 = FUN_001AF5B0() -> *(sp+208) = *(sp+208) + (0.0 + f20 + f21 * (float(r1) / 4294967296.0));
// r2 = FUN_001AF5B0() -> *(sp+216) = *(sp+216) + (0.0 + f20 + f21 * (float(r2) / 4294967296.0)) (si r < 0, el float se calcula como (r>>1 | r&1) * 2);
// FUN_00299750(a0, sp+160). Despues, si *(*(gp-28968)+1160) != 0: escribe (0, 0, 0, 1.0) en sp+144 y luego lo sobrescribe con los 16 bytes de *(a0+80)+48 y llama
// FUN_002AE9A0(*(*(gp-28968)+1160), sp+144, *(a0+80)) con f12 = 30.0. Sin valor de retorno propio (v0 sale de la ultima llamada). Evidencia: traduccion. Confianza: baja.
bool object_ten_passes_adjust_floats_and_call(Cpu &c, std::uint32_t depth) {
    enter(c, 224, 128);
    const std::uint32_t t = reg(c, sp);
    li(c, v0, 0x41000000u);
    c.f[0] = reg(c, v0);
    save(c, s6, 112);
    save(c, s5, 96);
    li(c, s6, t + 216u);
    save(c, s4, 80);
    li(c, s5, t + 208u);
    save(c, s3, 64);
    move(c, s4, a0);
    save(c, s2, 48);
    li(c, s3, 0u);
    save(c, s1, 32);
    li(c, s2, t + 160u);
    save(c, s0, 16);
    li(c, s1, t + 212u);
    st32(t + 4u, c.f[21]);
    c.f[21] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
    st32(t, c.f[20]);
    c.f[20] = c.f[0] ^ fp::kSign;
    c.budget -= 21;
    auto to_float = [&]() {
        c.budget -= 2;
        if (c.r[v0].sd[0] < 0) {
            li(c, v1, reg(c, v0) >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[2] = fp::cvt_s_w(c.f[0]);
            c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[2]);
            c.budget -= 7;
        } else {
            c.f[0] = reg(c, v0);
            c.budget -= 3;
            c.f[2] = fp::cvt_s_w(c.f[0]);
        }
    };
    for (;;) {
        // 0x2995C4
        li(c, s0, ld32(reg(c, s4) + 80u));
        c.budget -= 3;
        li(c, a0, t + 160u);
        CALL(0x00322CE0u, 0x002995D0u);
        ld128(reg(c, s0) & ~15u, c.r[v1]);
        li(c, v0, 0x40800000u);
        c.f[0] = reg(c, v0);
        st128(reg(c, s2) & ~15u, c.r[v1]);
        ld128((reg(c, s0) + 16u) & ~15u, c.r[v0]);
        st128((reg(c, s2) + 16u) & ~15u, c.r[v0]);
        ld128((reg(c, s0) + 32u) & ~15u, c.r[v0]);
        st128((reg(c, s2) + 32u) & ~15u, c.r[v0]);
        ld128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
        st128((reg(c, s2) + 48u) & ~15u, c.r[v0]);
        c.f[1] = ld32(reg(c, s1));
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.budget -= 14;
        st32(reg(c, s1), c.f[0]);
        CALL(0x001AF5B0u, 0x00299608u);
        to_float();
        li(c, v0, 0x4F800000u);
        c.f[1] = reg(c, v0);
        c.f[0] = 0u;
        c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
        c.f[0] = ld32(reg(c, s5));
        c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[21], c.f[1]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 11;
        st32(reg(c, s5), c.f[0]);
        CALL(0x001AF5B0u, 0x00299664u);
        to_float();
        li(c, v0, 0x4F800000u);
        move(c, a0, s4);
        c.f[1] = reg(c, v0);
        li(c, a1, t + 160u);
        c.f[0] = 0u;
        c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
        c.f[0] = ld32(reg(c, s6));
        c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[21], c.f[1]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 13;
        st32(reg(c, s6), c.f[0]);
        CALL(0x00299750u, 0x002996C8u);
        li(c, v1, reg(c, s3) + 1u);
        c.r[s3].d[0] = c.r[v1].d[0] & 65535ull;
        c.r[v1].d[0] = c.r[s3].sd[0] < 10ll ? 1ull : 0ull;
        c.budget -= 5;
        if (c.r[v1].d[0] != 0ull) {
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x002995C4u | kUnwind;
                return true;
            }
            continue;
        }
        break;
    }
    li(c, v1, ld32(reg(c, gp) - 28968u));
    li(c, a0, ld32(reg(c, v1) + 1160u));
    c.budget -= 4;
    if (c.r[a0].d[0] != 0ull) {
        li(c, a2, ld32(reg(c, s4) + 80u));
        li(c, v0, 0x41F00000u);
        li(c, v1, 0x3F800000u);
        li(c, a1, t + 144u);
        c.f[12] = reg(c, v0);
        st32(t + 156u, reg(c, v1));
        st32(t + 144u, 0u);
        st32(t + 148u, 0u);
        st32(t + 152u, 0u);
        ld128((reg(c, a2) + 48u) & ~15u, c.r[v0]);
        c.budget -= 12;
        st128((t + 144u) & ~15u, c.r[v0]);
        CALL(0x002AE9A0u, 0x0029971Cu);
    }
    restore_ra(c, 128);
    c.f[21] = ld32(t + 4u);
    restore(c, s6, 112);
    c.f[20] = ld32(t);
    restore(c, s5, 96);
    restore(c, s4, 80);
    restore(c, s3, 64);
    restore(c, s2, 48);
    restore(c, s1, 32);
    restore(c, s0, 16);
    c.budget -= 12;
    return leave(c, 224);
}

// FUN_00299AA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1F9EA0, 29A920, 29E440, 2A6AA0, 2A7080. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_stagger_0308_00299AA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    c.r[v0].d[0] = ld8((reg(c, a0) + 17218u));
    c.budget -= 8;
    { const bool t = c.r[v0].d[0] != 0ull; c.f[20] = c.f[12];
        if (t) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00299AD8u | kUnwind; return true; }
        } else {
            c.r[v0].d[0] = ld8((reg(c, s0) + 17298u));
            c.budget -= 3;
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
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029A920u, 0x00299B9Cu);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00299B84u | kUnwind; return true; }
    } else {
        c.r[v0].d[0] = 0ull + 0ull;
        li(c, a2, 0u + 776u);
        c.r[a3].d[0] = c.r[v0].d[0] << 48;
        li(c, a1, 0u + 4u);
        c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
        c.budget -= 7;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029E440u, 0x00299AFCu);
        li(c, v0, 0u + 1u);
        st8((reg(c, s0) + 17216u), static_cast<std::uint8_t>(reg(c, v0)));
        st8((reg(c, s0) + 17296u), static_cast<std::uint8_t>(reg(c, v0)));
        st8((reg(c, s0) + 17217u), static_cast<std::uint8_t>(reg(c, v0)));
        st8((reg(c, s0) + 17297u), static_cast<std::uint8_t>(reg(c, v0)));
        c.r[a2].d[0] = ld16((reg(c, s0) + 16904u));
        c.budget -= 8;
        if (c.r[a2].d[0] != 0ull) {
            li(c, v0, ld32((reg(c, s0) + 16908u)));
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                li(c, a0, reg(c, v0) + 192u);
                c.budget -= 3;
                c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x001F9EA0u, 0x00299B34u);
                st16((reg(c, s0) + 16904u), static_cast<std::uint16_t>(0u));
                st32((reg(c, s0) + 16908u), 0u);
                c.budget -= 2;
            }
        }
        c.f[12] = c.f[20];
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        li(c, a1, 0u + 1150u);
        c.budget -= 5;
        c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A6AA0u, 0x00299B50u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 48u), 0u);
        st32((sp0 + 60u), reg(c, v0));
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        st32((sp0 + 52u), 0u);
        li(c, a1, 0u + 25u);
        st32((sp0 + 56u), 0u);
        ld128((sp0 + 48u) & ~15u, c.r[v0]);
        st128((reg(c, s0) + luchador::vel_x) & ~15u, c.r[v0]);
        c.f[0] = ld32((reg(c, gp) - 30608u));
        c.budget -= 12;
        st32((reg(c, s0) + 16860u), c.f[0]); CALL(0x002A7080u, 0x00299B80u);
        st8((reg(c, s0) + 16961u), static_cast<std::uint8_t>(0u));
        c.budget -= 1;
    }
    c.budget -= 2;
    st8((reg(c, s0) + 16984u), static_cast<std::uint8_t>(0u));
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
}

// FUN_0029ACB0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 292B50, 29B740, 29BA40, 2B3C50, 3B5050. Evidencia: traduccion. Confianza: baja.
bool fighter_update_just_guard_0111_0029ACB0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    c.budget -= 7;
    st32((sp0), c.f[20]); CALL(0x00292B50u, 0x0029ACCCu);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.f[20] = ld32((reg(c, s0) + 24u));
        li(c, a0, reg(c, s0) + 16224u);
        li(c, a1, 0u + 11u);
        c.budget -= 5;
        li(c, s1, reg(c, s0) + 16532u); CALL(0x002B3C50u, 0x0029ACE8u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, reg(c, s0) + 16224u);
            c.budget -= 3;
            li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x0029ADC8u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029ACFCu | kUnwind; return true; } goto L_0029ACFC; } }
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 336u));
            c.budget -= 4;
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029ACFCu | kUnwind; return true; }
        } else {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 328u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
L_0029ACFC:;
        li(c, a0, reg(c, s0) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x0029AD08u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 288u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
        li(c, a1, 0u + 1u);
        c.budget -= 4;
        c.f[12] = c.f[20]; CALL(0x003B5050u, 0x0029AD2Cu);
        st8((reg(c, s0) + 15108u), static_cast<std::uint8_t>(0u));
        c.r[v1].d[0] = ld8((reg(c, s0) + 17080u));
        c.budget -= 4;
        if (c.r[v1].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029AD58u | kUnwind; return true; }
        } else {
            c.r[v1].d[0] = ld8((reg(c, s0) + 17218u));
            c.budget -= 3;
            { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_0029ADE8; } }
            c.r[v1].d[0] = ld8((reg(c, s0) + 17298u));
            c.budget -= 3;
            { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_0029ADE8; } }
            c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            c.budget -= 1;
        }
L_0029AD58:;
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        c.budget -= 3;
        if (c.r[v1].d[0] == 0ull) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029BA40u, 0x0029ADF8u);
            c.budget -= 2;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029ADB4u | kUnwind; return true; }
        } else {
            c.f[1] = ld32((reg(c, s0) + 16868u));
            c.r[v1].sd[0] = sx(0x41700000u);
            c.f[0] = reg(c, v1);
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 7;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.r[ra].d[0] = ld64((sp0 + 48u));
                c.budget -= 1;
                c.f[20] = ld32((sp0));
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 5;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
            }
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 64u), 0u);
            st32((sp0 + 76u), reg(c, v0));
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            st32((sp0 + 68u), 0u);
            c.r[a1].d[0] = 0ull + 0ull;
            st32((sp0 + 72u), 0u);
            li(c, a2, 0u + 1u);
            ld128((sp0 + 64u) & ~15u, c.r[v0]);
            st128((reg(c, s0) + 16848u) & ~15u, c.r[v0]);
            c.f[0] = ld32((reg(c, gp) - 30608u));
            c.budget -= 13;
            st32((reg(c, s0) + 16860u), c.f[0]); CALL(0x0029B740u, 0x0029ADB4u);
        }
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 48u));
        c.f[20] = ld32((sp0));
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 5;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
L_0029ADE8:;
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v1].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029AD58u | kUnwind; return true; } goto L_0029AD58; } }
    }
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.budget -= 1;
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
}

// FUN_0029AE20: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 28F6B0, 29B740, 29BA40, 2B3C50, 3B5050. Evidencia: traduccion. Confianza: baja.
bool fighter_update_guard_hit_0110_0029AE20(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    li(c, a0, reg(c, s1) + 15104u);
    c.budget -= 8;
    st32((sp0), c.f[20]); CALL(0x0028F6B0u, 0x0029AE40u);
    li(c, v0, 0u + 1u);
    li(c, a0, reg(c, s1) + 16224u);
    st8((reg(c, s1) + 15108u), static_cast<std::uint8_t>(reg(c, v0)));
    li(c, a1, 0u + 11u);
    c.f[20] = ld32((reg(c, s1) + 24u));
    c.budget -= 7;
    li(c, s0, reg(c, s1) + 16532u); CALL(0x002B3C50u, 0x0029AE5Cu);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        li(c, a0, reg(c, s1) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x0029AF44u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029AE70u | kUnwind; return true; } goto L_0029AE70; } }
        c.r[v0].sd[0] = sx(0x00470000u);
        c.f[0] = ld32((reg(c, v0) - 336u));
        c.budget -= 4;
        c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0029AE70u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0x00470000u);
        c.f[0] = ld32((reg(c, v0) - 328u));
        c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
        c.budget -= 3;
    }
L_0029AE70:;
    li(c, a0, reg(c, s1) + 16224u);
    c.budget -= 3;
    li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x0029AE7Cu);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x00470000u);
        c.f[0] = ld32((reg(c, v0) - 288u));
        c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
        c.budget -= 3;
    }
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    li(c, a1, 0u + 1u);
    c.budget -= 4;
    c.f[12] = c.f[20]; CALL(0x003B5050u, 0x0029AEA0u);
    c.r[v1].d[0] = ld8((reg(c, s1) + 17080u));
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0029AEC8u | kUnwind; return true; }
    } else {
        c.r[v1].d[0] = ld8((reg(c, s1) + 17218u));
        c.budget -= 3;
        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_0029AF64; } }
        c.r[v1].d[0] = ld8((reg(c, s1) + 17298u));
        c.budget -= 3;
        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_0029AF64; } }
        c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        c.budget -= 1;
    }
L_0029AEC8:;
    c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0029BA40u, 0x0029AF74u);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0029AF30u | kUnwind; return true; }
    } else {
        c.f[1] = ld32((reg(c, s1) + 16876u));
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 6;
        { const bool t = !(c.fcr31 & kFpuCondition); li(c, v1, 0u + 1u);
            if (!t) {
                c.r[v1].d[0] = 0ull + 0ull;
                c.budget -= 1;
            }
        }
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.r[ra].d[0] = ld64((sp0 + 48u));
            c.budget -= 1;
            c.f[20] = ld32((sp0));
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 5;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
        }
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 64u), 0u);
        st32((sp0 + 76u), reg(c, v0));
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
        st32((sp0 + 68u), 0u);
        c.r[a1].d[0] = 0ull + 0ull;
        st32((sp0 + 72u), 0u);
        c.r[a2].d[0] = 0ull + 0ull;
        ld128((sp0 + 64u) & ~15u, c.r[v0]);
        st128((reg(c, s1) + 16848u) & ~15u, c.r[v0]);
        c.f[0] = ld32((reg(c, gp) - 30608u));
        c.budget -= 13;
        st32((reg(c, s1) + 16860u), c.f[0]); CALL(0x0029B740u, 0x0029AF30u);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
L_0029AF64:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v1].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029AEC8u | kUnwind; return true; } goto L_0029AEC8; } }
}

// FUN_0029B970: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 29E440, 2A6AA0, 2A74B0. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_landing_010E_0029B970(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[a1].d[0] = ld16((reg(c, gp) - 30468u));
    c.r[v1].d[0] = ld16((reg(c, a0) + 16818u));
    c.budget -= 7;
    { const bool t = c.r[a1].d[0] != c.r[v1].d[0]; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (t) {
            st32((reg(c, s0) + 40u), 0u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((reg(c, s0) + 36u), 0u);
            li(c, a1, 0u + 51u);
            st8((reg(c, s0) + 32u), static_cast<std::uint8_t>(0u));
            c.r[a2].d[0] = 0ull + 0ull;
            c.budget -= 8;
            st32((reg(c, s0) + 20u), reg(c, v0)); CALL(0x002A74B0u, 0x0029B9B4u);
            c.r[v0].d[0] = 0ull + 0ull;
            li(c, a2, 0u + 270u);
            c.r[a3].d[0] = c.r[v0].d[0] << 48;
            li(c, a1, 0u + 2u);
            c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
            c.budget -= 7;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029E440u, 0x0029B9D0u);
            c.f[12] = 0u;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            li(c, a1, 0u + 180u);
            c.budget -= 5;
            c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A6AA0u, 0x0029B9E4u);
            c.r[v1].sd[0] = sx(0x3F800000u);
            st32((sp0 + 32u), 0u);
            st32((sp0 + 44u), reg(c, v1));
            st32((sp0 + 36u), 0u);
            li(c, v1, 0u + 1u);
            st32((sp0 + 40u), 0u);
            ld128((sp0 + 32u) & ~15u, c.r[a0]);
            st128((reg(c, s0) + 16848u) & ~15u, c.r[a0]);
            c.f[0] = ld32((reg(c, gp) - 30608u));
            st32((reg(c, s0) + 16860u), c.f[0]);
            st16((reg(c, s0) + 17630u), static_cast<std::uint16_t>(0u));
            st8((reg(c, s0) + 17216u), static_cast<std::uint8_t>(reg(c, v1)));
            st8((reg(c, s0) + 17296u), static_cast<std::uint8_t>(reg(c, v1)));
            st8((reg(c, s0) + 17217u), static_cast<std::uint8_t>(reg(c, v1)));
            st8((reg(c, s0) + 17297u), static_cast<std::uint8_t>(reg(c, v1)));
            c.budget -= 17;
            st8((reg(c, s0) + 16984u), static_cast<std::uint8_t>(0u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029B98Cu | kUnwind; return true; }
        }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
}

// FUN_0029BA40: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 29E440, 2A6AA0. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_fall_010D_0029BA40(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[a1].d[0] = ld16((reg(c, gp) - 30472u));
    c.r[v1].d[0] = ld16((reg(c, a0) + luchador::accion));
    c.budget -= 7;
    { const bool t = c.r[a1].d[0] != c.r[v1].d[0]; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (t) {
            st32((reg(c, s0) + 40u), 0u);
            c.r[v0].d[0] = 0ull + 0ull;
            st32((reg(c, s0) + 36u), 0u);
            c.r[a3].d[0] = c.r[v0].d[0] << 48;
            c.r[v1].sd[0] = sx(0x3F800000u);
            st8((reg(c, s0) + 32u), static_cast<std::uint8_t>(0u));
            c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
            st32((reg(c, s0) + luchador::escala_tiempo), reg(c, v1));
            li(c, a2, 0u + 269u);
            c.budget -= 11;
            li(c, a1, 0u + 2u); CALL(0x0029E440u, 0x0029BA90u);
            c.r[v0].sd[0] = sx(0x40400000u);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.f[12] = reg(c, v0);
            li(c, a1, 0u + 170u);
            c.budget -= 6;
            li(c, a2, 0u + 1u); CALL(0x002A6AA0u, 0x0029BAA8u);
            c.r[v1].sd[0] = sx(0x3F800000u);
            st32((sp0 + 32u), 0u);
            st32((sp0 + 44u), reg(c, v1));
            st32((sp0 + 36u), 0u);
            st32((sp0 + 40u), 0u);
            ld128((sp0 + 32u) & ~15u, c.r[v1]);
            st128((reg(c, s0) + luchador::vel_x) & ~15u, c.r[v1]);
            c.f[0] = ld32((reg(c, gp) - 30608u));
            st32((reg(c, s0) + 16860u), c.f[0]);
            st16((reg(c, s0) + luchador::golpes_seguidos), static_cast<std::uint16_t>(0u));
            c.budget -= 12;
            st8((reg(c, s0) + 16984u), static_cast<std::uint8_t>(0u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029BA5Cu | kUnwind; return true; }
        }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
}

// ---- bloque 79 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// FUN_0029BC30: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1C6D00, 28A510, 292B50, 29BAF0, 29DE50, 2A72F0. Evidencia: traduccion. Confianza: baja.
bool fighter_update_run_010B_0029BC30(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 128u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = 0ull + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = 0ull + 0ull;
    st32((reg(c, a0) + 40u), 0u);
    st32((reg(c, a0) + 36u), 0u);
    st8((reg(c, a0) + 32u), static_cast<std::uint8_t>(0u));
    st32((reg(c, a0) + 20u), reg(c, v0));
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    li(c, v0, ld32((reg(c, v0) + combate::hud)));
    c.budget -= 18;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = 0ull + 0ull;
        if (!t) {
            li(c, a0, ld32((reg(c, v0) + hud::reloj)));
            c.budget -= 3;
            if (c.r[a0].d[0] != 0ull) {
                c.budget -= 2;
                CALL(0x001C6D00u, 0x0029BC8Cu);
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                    c.budget -= 1;
                }
            }
        }
    }
    c.budget -= 2;
    if (c.r[s0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x40400000u);
        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
        c.f[12] = reg(c, v0);
        c.budget -= 5;
        c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x0029BE40u);
        c.budget -= 2;
        c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0029BCA0u | kUnwind; return true; }
    }
    c.budget -= 2;
    if (c.r[s1].d[0] != 0ull) {
        c.r[s2].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        c.budget -= 1;
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x00292B50u, 0x0029BCB4u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[s2].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        c.budget -= 1;
    }
    c.f[1] = ld32((reg(c, s3) + 16868u));
    c.r[v1].sd[0] = sx(0x4F000000u);
    c.f[0] = reg(c, v1);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 7;
    if ((c.fcr31 & kFpuCondition) == 0) {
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
    c.r[v1].sd[0] = sx(0x00470000u);
    c.r[v1].d[0] = ld16((reg(c, v1) - 1704u));
    c.budget -= 4;
    if (c.r[v1].sd[0] >= 0) {
        c.f[0] = reg(c, v1);
        c.budget -= 3;
        c.f[0] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, a0, reg(c, v1) >> 1);
        c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
        c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
        c.f[0] = reg(c, a0);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        c.budget -= 7;
    }
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 3;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        st8((reg(c, s3) + 15108u), static_cast<std::uint8_t>(0u));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0029BD7Cu | kUnwind; return true; }
    }
    c.r[a0].d[0] = ld16((reg(c, s3) + 1078u));
    c.r[v1].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v1].d[0] = 0ull + 0ull;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0029BDA4u | kUnwind; return true; }
    } else {
        c.r[at].d[0] = c.r[a0].sd[0] < 38ll ? 1ull : 0ull;
        c.budget -= 3;
        if (c.r[at].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        } else {
            c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(2ll);
            c.budget -= 1;
        }
    }
    c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
        c.budget -= 3;
        li(c, a1, 0u + 45u); CALL(0x002A72F0u, 0x0029BE64u);
        c.budget -= 2;
        c.r[v1].d[0] = ld8((reg(c, s3) + 17120u));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0029BDB4u | kUnwind; return true; }
    } else {
        c.r[v1].d[0] = ld8((reg(c, s3) + 17120u));
        c.budget -= 1;
    }
    c.budget -= 2;
    if (c.r[v1].d[0] != 0ull) {
        c.r[s2].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        c.budget -= 1;
    }
    c.r[v1].d[0] = ld8((reg(c, s3) + 100u));
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.r[s2].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        c.budget -= 1;
    }
    c.r[v1].d[0] = ld8((reg(c, s3) + 17424u));
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.r[s2].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        c.budget -= 1;
    }
    c.r[a0].d[0] = ld16((reg(c, s3) + 1078u));
    c.r[v1].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v1].d[0] = 0ull + 0ull;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0029BE08u | kUnwind; return true; }
    } else {
        c.r[at].d[0] = c.r[a0].sd[0] < 38ll ? 1ull : 0ull;
        c.budget -= 3;
        if (c.r[at].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        } else {
            c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(2ll);
            c.budget -= 1;
        }
    }
    c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
    c.r[v1].d[0] = c.r[v1].d[0] ^ 0ull;
    c.r[v1].d[0] = c.r[v1].d[0] < static_cast<std::uint64_t>(1ll) ? 1ull : 0ull;
    c.budget -= 5;
    if (c.r[v1].d[0] == 0ull) {
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        c.r[a1].d[0] = 0ull + 0ull;
        c.budget -= 4;
        li(c, a0, reg(c, v0) + combate::equipos); CALL(0x0028A510u, 0x0029BE84u);
        c.f[1] = ld32((reg(c, gp) - 30416u));
        c.r[a1].sd[0] = sx(0x3F800000u);
        c.r[v1].sd[0] = sx(0x44610000u);
        li(c, a0, sp0 + 84u);
        c.f[0] = reg(c, v1);
        st32((sp0 + 96u), 0u);
        st32((sp0 + 100u), 0u);
        li(c, v1, ld32((reg(c, s3) + 80u)));
        st32((sp0 + 104u), 0u);
        st32((reg(c, a0)), c.f[1]);
        st32((sp0 + 108u), reg(c, a1));
        li(c, a0, ld32((reg(c, v0) + luchador::puntero_nodo)));
        c.f[1] = ld32((sp0 + 84u));
        st32((sp0 + 112u), 0u);
        st32((sp0 + 116u), 0u);
        ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
        st32((sp0 + 120u), 0u);
        st32((sp0 + 124u), reg(c, a1));
        ld128((reg(c, a0) + 48u) & ~15u, c.r[a0]);
        c.facc = fp::ee::mul(c.fcr31, c.f[1], c.f[1]);
        st32((sp0 + 92u), reg(c, a1));
        st128((sp0 + 112u) & ~15u, c.r[v1]);
        c.f[4] = ld32((sp0 + 112u));
        c.f[2] = ld32((sp0 + 120u));
        st128((sp0 + 96u) & ~15u, c.r[a0]);
        c.f[3] = ld32((sp0 + 96u));
        c.f[1] = ld32((sp0 + 104u));
        c.f[3] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
        c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[3]);
        st32((sp0 + 88u), c.f[1]);
        c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[1]);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 35;
        { const bool t = !(c.fcr31 & kFpuCondition); st32((sp0 + 80u), c.f[3]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029BE1Cu | kUnwind; return true; } goto L_0029BE1C; } }
        c.budget -= 2;
        c.r[s2].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0029BE1Cu | kUnwind; return true; }
    }
L_0029BE1C:;
    c.budget -= 2;
    if (c.r[s2].d[0] == 0ull) {
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 64u));
    } else {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x0029BAF0u, 0x0029BF20u);
        c.r[ra].d[0] = ld64((sp0 + 64u));
        c.budget -= 1;
    }
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
}

// ---- bloque 71 ---------------------------------------------------------------------------------------------------------

// FUN_0029BF40(a0): si u16(a0+16818) == u16(gp-30476), termina. Si no: *(a0+40) = 0, *(a0+36) = 0, u8(a0+32) = 0, *(a0+20) = 1.0; FUN_0028F6B0(a0+15104);
// FUN_0029E440(a0, 2, 267, 0). Con k = u16(a0+1078) y c(k) = 0 si k < 29, 1 si 29 <= k < 38, 2 si k >= 38: si c(k) != 0: f12 = 3.0 (0x40400000),
// FUN_002A6AA0(a0, 90, 1), u8(a0+17216) = u8(a0+17296) = 1 y u8(a0+17217) = u8(a0+17297) = 0 (la traduccion escribe antes 1 en estos dos); si no: FUN_002A6AA0(a0, 51, 1) con f12 = 3.0, FUN_002A73E0(a0, 45). En ambos casos
// sigue FUN_0028F6B0(a0+15104); u8(a0+15108) = 0, u8(a0+17808) = 0, u16(a0+17630) = 0. Si u8(*(gp-28968)+2234) != 0: FUN_0029F410(a0) con f12 = 1.0 y f13 = 0.25. En ambos casos se relee
// k' = u16(a0+1078) (en el segundo, tras esa llamada) y se aplica la misma clasificacion. Con c(k') == 0: m = *(a0+80); FUN_00322CE0(sp+48); copia 64 bytes de m a sp+48; FUN_002A1750(a0, sp+48, 20, 0).
// Sin valor de retorno propio. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_run_010B_0029BF40(Cpu &c, std::uint32_t depth) {
    enum Lb { LBF64, LBF6C, LBFCC, LBFFC, LC024, LC048, LC09C, LC0A4, LC0DC, LC0FC, LC104, LC108 };
    enter(c, 128, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    c.r[v1].d[0] = ld16(reg(c, a0) + 16818u);
    move(c, s0, a0);
    c.r[a0].d[0] = ld16(reg(c, gp) - 30476u);
    c.budget -= 9;
    Lb l = (c.r[a0].d[0] != c.r[v1].d[0]) ? LBF6C : LBF64;
    for (;;) {
        switch (l) {
        case LBF64:
            c.budget -= 2;
            restore_ra(c, 32);
            l = LC108;
            continue;
        case LBF6C:
            st32(reg(c, s0) + 40u, 0u);
            li(c, v0, 0x3F800000u);
            st32(reg(c, s0) + 36u, 0u);
            li(c, a0, reg(c, s0) + 15104u);
            st8(reg(c, s0) + 32u, static_cast<std::uint8_t>(0u));
            c.budget -= 7;
            st32(reg(c, s0) + 20u, reg(c, v0));
            CALL(0x0028F6B0u, 0x0029BF88u);
            c.r[v0].d[0] = 0ull;
            li(c, a2, 267u);
            c.r[a3].d[0] = c.r[v0].d[0] << 48;
            li(c, a1, 2u);
            c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
            c.budget -= 7;
            move(c, a0, s0);
            CALL(0x0029E440u, 0x0029BFA4u);
            c.r[v1].d[0] = ld16(reg(c, s0) + 1078u);
            c.r[v0].d[0] = c.r[v1].sd[0] < 29ll ? 1ull : 0ull;
            c.budget -= 4;
            if (c.r[v0].d[0] != 0ull) {
                l = LC09C;
                continue;
            }
            c.r[at].d[0] = c.r[v1].sd[0] < 38ll ? 1ull : 0ull;
            c.budget -= 3;
            if (c.r[at].d[0] == 0ull) {
                c.r[v0].d[0] = 2ull;
                c.budget -= 1;
            } else {
                c.budget -= 2;
                c.r[v0].d[0] = 1ull;
            }
            l = LBFCC;
            continue;
        case LC09C:
            c.budget -= 2;
            c.r[v0].d[0] = 0ull;
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x0029BFCCu | kUnwind;
                return true;
            }
            l = LBFCC;
            continue;
        case LBFCC:
            c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                l = LC0A4;
                continue;
            }
            li(c, v0, 0x40400000u);
            move(c, a0, s0);
            c.f[12] = reg(c, v0);
            li(c, a1, 51u);
            c.budget -= 6;
            li(c, a2, 1u);
            CALL(0x002A6AA0u, 0x0029BFF0u);
            move(c, a0, s0);
            c.budget -= 3;
            li(c, a1, 45u);
            CALL(0x002A73E0u, 0x0029BFFCu);
            l = LBFFC;
            continue;
        case LC0A4:
            li(c, v0, 0x40400000u);
            move(c, a0, s0);
            c.f[12] = reg(c, v0);
            li(c, a1, 90u);
            c.budget -= 6;
            li(c, a2, 1u);
            CALL(0x002A6AA0u, 0x0029C0BCu);
            li(c, v0, 1u);
            st8(reg(c, s0) + 17216u, static_cast<std::uint8_t>(reg(c, v0)));
            st8(reg(c, s0) + 17296u, static_cast<std::uint8_t>(reg(c, v0)));
            st8(reg(c, s0) + 17217u, static_cast<std::uint8_t>(reg(c, v0)));
            st8(reg(c, s0) + 17297u, static_cast<std::uint8_t>(reg(c, v0)));
            st8(reg(c, s0) + 17217u, static_cast<std::uint8_t>(0u));
            c.budget -= 8;
            st8(reg(c, s0) + 17297u, static_cast<std::uint8_t>(0u));
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x0029BFFCu | kUnwind;
                return true;
            }
            l = LBFFC;
            continue;
        case LBFFC:
            c.budget -= 2;
            li(c, a0, reg(c, s0) + 15104u);
            CALL(0x0028F6B0u, 0x0029C004u);
            st8(reg(c, s0) + 15108u, static_cast<std::uint8_t>(0u));
            st8(reg(c, s0) + 17808u, static_cast<std::uint8_t>(0u));
            st16(reg(c, s0) + 17630u, static_cast<std::uint16_t>(0u));
            li(c, v1, ld32(reg(c, gp) - 28968u));
            c.r[v1].d[0] = ld8(reg(c, v1) + combate::sin_entrada);
            c.budget -= 7;
            if (c.r[v1].d[0] != 0ull) {
                l = LC0DC;
                continue;
            }
            c.r[a0].d[0] = ld16(reg(c, s0) + 1078u);
            c.budget -= 1;
            l = LC024;
            continue;
        case LC0DC:
            li(c, v1, 0x3F800000u);
            li(c, v0, 0x3E800000u);
            c.f[12] = reg(c, v1);
            c.f[13] = reg(c, v0);
            c.budget -= 6;
            move(c, a0, s0);
            CALL(0x0029F410u, 0x0029C0F4u);
            c.budget -= 2;
            c.r[a0].d[0] = ld16(reg(c, s0) + 1078u);
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x0029C024u | kUnwind;
                return true;
            }
            l = LC024;
            continue;
        case LC024:
            c.r[v1].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
            c.budget -= 3;
            if (c.r[v1].d[0] != 0ull) {
                l = LC0FC;
                continue;
            }
            c.r[at].d[0] = c.r[a0].sd[0] < 38ll ? 1ull : 0ull;
            c.budget -= 3;
            if (c.r[at].d[0] == 0ull) {
                c.r[v1].d[0] = 2ull;
                c.budget -= 1;
            } else {
                c.budget -= 2;
                c.r[v1].d[0] = 1ull;
            }
            l = LC048;
            continue;
        case LC0FC:
            c.budget -= 2;
            c.r[v1].d[0] = 0ull;
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x0029C048u | kUnwind;
                return true;
            }
            l = LC048;
            continue;
        case LC048:
            c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
            c.budget -= 3;
            if (c.r[v1].d[0] != 0ull) {
                l = LC104;
                continue;
            }
            li(c, s1, ld32(reg(c, s0) + 80u));
            c.budget -= 3;
            li(c, a0, t + 48u);
            CALL(0x00322CE0u, 0x0029C060u);
            ld128(reg(c, s1) & ~15u, c.r[v0]);
            li(c, a1, t + 48u);
            move(c, a0, s0);
            li(c, a2, 20u);
            c.r[a3].d[0] = 0ull;
            st128(reg(c, a1) & ~15u, c.r[v0]);
            ld128((reg(c, s1) + 16u) & ~15u, c.r[v0]);
            st128((reg(c, a1) + 16u) & ~15u, c.r[v0]);
            ld128((reg(c, s1) + 32u) & ~15u, c.r[v0]);
            st128((reg(c, a1) + 32u) & ~15u, c.r[v0]);
            ld128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
            c.budget -= 13;
            st128((reg(c, a1) + 48u) & ~15u, c.r[v0]);
            CALL(0x002A1750u, 0x0029C094u);
            c.budget -= 2;
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x0029BF64u | kUnwind;
                return true;
            }
            l = LBF64;
            continue;
        case LC104:
            restore_ra(c, 32);
            c.budget -= 1;
            l = LC108;
            continue;
        case LC108:
            restore(c, s1, 16);
            restore(c, s0, 0);
            c.budget -= 4;
            return leave(c, 128);
        }
    }
}

// FUN_0029C5E0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137D00, 137DB0, 145430, 28A510, 28F6B0, 29CE40, 29E440, 29F3F0, 29F570, 2A1750, 2A3B70, 2A6AA0, 2A74B0, 2B0C00, 2B0C20, 322740, 322CE0, 3B4FF0. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_dash_side_down_0109_0029C5E0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 352u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 7;
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull; CALL(0x0029CE40u, 0x0029C5FCu);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        st32((reg(c, s0) + 40u), 0u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((reg(c, s0) + 36u), 0u);
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        st8((reg(c, s0) + 32u), static_cast<std::uint8_t>(0u));
        li(c, a1, 0u + 44u);
        st32((reg(c, s0) + luchador::escala_tiempo), reg(c, v0));
        c.budget -= 9;
        c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A74B0u, 0x0029C630u);
        c.budget -= 2;
        li(c, a0, reg(c, s0) + 15104u); CALL(0x0028F6B0u, 0x0029C638u);
        c.r[v0].d[0] = 0ull + 0ull;
        li(c, a2, 0u + 265u);
        c.r[a3].d[0] = c.r[v0].d[0] << 48;
        li(c, a1, 0u + 2u);
        c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
        c.budget -= 7;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029E440u, 0x0029C654u);
        c.r[v0].sd[0] = sx(0x40400000u);
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.f[12] = reg(c, v0);
        li(c, a1, 0u + 80u);
        c.budget -= 6;
        li(c, a2, 0u + 1u); CALL(0x002A6AA0u, 0x0029C66Cu);
        st8((reg(c, s0) + 17808u), static_cast<std::uint8_t>(0u));
        st16((reg(c, s0) + luchador::golpes_seguidos), static_cast<std::uint16_t>(0u));
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        c.r[v0].d[0] = ld8((reg(c, v0) + combate::sin_entrada));
        c.budget -= 6;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0029C69C; } }
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[12] = reg(c, v0);
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029F3F0u, 0x0029C694u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull; li(c, s1, ld32((reg(c, s0) + luchador::puntero_nodo)));  if (t) { goto L_0029C710; } }
    }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 352u);  c.pc = to; return true; }
L_0029C69C:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002B0C20u, 0x0029C6A4u);
    c.r[v1].d[0] = ld16((reg(c, v0) + 60u));
    li(c, v0, 0u + 1u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002B0C00u, 0x0029C6BCu);
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 3;
        c.r[a1].d[0] = 0ull + 0ull; CALL(0x0028A510u, 0x0029C6C8u);
        li(c, v1, ld32((reg(c, v0) + luchador::puntero_nodo)));
        li(c, a0, sp0 + 328u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 240u), 0u);
        st32((sp0 + 252u), reg(c, v0));
        st32((sp0 + 244u), 0u);
        st32((sp0 + 248u), 0u);
        ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
        st128((sp0 + 240u) & ~15u, c.r[v0]);
        li(c, a1, ld32((reg(c, s0) + luchador::puntero_nodo)));
        c.budget -= 12;
        li(c, a2, sp0 + 240u); CALL(0x00145430u, 0x0029C6F8u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.f[12] = reg(c, v0);
        c.budget -= 5;
        li(c, a1, sp0 + 328u); CALL(0x0029F570u, 0x0029C70Cu);
    }
    li(c, s1, ld32((reg(c, s0) + luchador::puntero_nodo)));
    c.budget -= 1;
L_0029C710:;
    c.budget -= 2;
    li(c, a0, sp0 + 48u); CALL(0x00137DB0u, 0x0029C718u);
    li(c, a0, sp0 + 48u);
    c.budget -= 3;
    li(c, a1, reg(c, gp) - 30496u); CALL(0x00137D00u, 0x0029C724u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 176u); CALL(0x00137CA0u, 0x0029C730u);
    c.r[a2].d[0] = c.r[s1].d[0] + 0ull;
    li(c, a0, sp0 + 112u);
    c.budget -= 4;
    li(c, a1, sp0 + 176u); CALL(0x00322740u, 0x0029C740u);
    c.budget -= 2;
    li(c, a0, sp0 + 256u); CALL(0x00322CE0u, 0x0029C748u);
    li(c, v0, sp0 + 112u);
    li(c, a1, sp0 + 256u);
    ld128((reg(c, v0)) & ~15u, c.r[t1]);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    ld128((reg(c, v0) + 16u) & ~15u, c.r[t0]);
    li(c, a2, 0u + 20u);
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
    c.r[a3].d[0] = 0ull + 0ull;
    st128((reg(c, a1)) & ~15u, c.r[t1]);
    st128((reg(c, a1) + 16u) & ~15u, c.r[t0]);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
    c.budget -= 14;
    st128((reg(c, a1) + 48u) & ~15u, c.r[v0]); CALL(0x002A1750u, 0x0029C780u);
    li(c, a0, reg(c, s0) + 16532u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x003B4FF0u, 0x0029C78Cu);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v0].d[0] = ld16((reg(c, v0) - 1720u));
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
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
    c.budget -= 5;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.budget -= 2;
        st32((reg(c, s0) + luchador::tiempo_invulnerable), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0029C7ECu | kUnwind; return true; }
    } else {
        c.f[0] = ld32((reg(c, s0) + luchador::tiempo_invulnerable));
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 4;
        if (!(!(c.fcr31 & kFpuCondition))) {
            st32((reg(c, s0) + luchador::tiempo_invulnerable), c.f[1]);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002A3B70u, 0x0029C7F4u);
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0029C604u | kUnwind; return true; }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 352u);  c.pc = to; return true; }
}

// FUN_0029C820: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137D00, 137DB0, 145430, 28A510, 28F6B0, 29CE40, 29E440, 29F3F0, 29F570, 2A1750, 2A3B70, 2A6AA0, 2A74B0, 2B0C00, 2B0C20, 322740, 322CE0, 3B4FF0. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_dash_side_up_010A_0029C820(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 352u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 7;
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull; CALL(0x0029CE40u, 0x0029C83Cu);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        st32((reg(c, s0) + 40u), 0u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((reg(c, s0) + 36u), 0u);
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        st8((reg(c, s0) + 32u), static_cast<std::uint8_t>(0u));
        li(c, a1, 0u + 44u);
        st32((reg(c, s0) + luchador::escala_tiempo), reg(c, v0));
        c.budget -= 9;
        c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A74B0u, 0x0029C870u);
        c.budget -= 2;
        li(c, a0, reg(c, s0) + 15104u); CALL(0x0028F6B0u, 0x0029C878u);
        c.r[v0].d[0] = 0ull + 0ull;
        li(c, a2, 0u + 266u);
        c.r[a3].d[0] = c.r[v0].d[0] << 48;
        li(c, a1, 0u + 2u);
        c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
        c.budget -= 7;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029E440u, 0x0029C894u);
        c.r[v0].sd[0] = sx(0x40400000u);
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.f[12] = reg(c, v0);
        li(c, a1, 0u + 70u);
        c.budget -= 6;
        li(c, a2, 0u + 1u); CALL(0x002A6AA0u, 0x0029C8ACu);
        st8((reg(c, s0) + 17808u), static_cast<std::uint8_t>(0u));
        st16((reg(c, s0) + luchador::golpes_seguidos), static_cast<std::uint16_t>(0u));
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        c.r[v0].d[0] = ld8((reg(c, v0) + combate::sin_entrada));
        c.budget -= 6;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0029C8DC; } }
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[12] = reg(c, v0);
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029F3F0u, 0x0029C8D4u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull; li(c, s1, ld32((reg(c, s0) + luchador::puntero_nodo)));  if (t) { goto L_0029C950; } }
    }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 352u);  c.pc = to; return true; }
L_0029C8DC:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002B0C20u, 0x0029C8E4u);
    c.r[v1].d[0] = ld16((reg(c, v0) + 60u));
    li(c, v0, 0u + 1u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002B0C00u, 0x0029C8FCu);
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 3;
        c.r[a1].d[0] = 0ull + 0ull; CALL(0x0028A510u, 0x0029C908u);
        li(c, v1, ld32((reg(c, v0) + luchador::puntero_nodo)));
        li(c, a0, sp0 + 328u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 240u), 0u);
        st32((sp0 + 252u), reg(c, v0));
        st32((sp0 + 244u), 0u);
        st32((sp0 + 248u), 0u);
        ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
        st128((sp0 + 240u) & ~15u, c.r[v0]);
        li(c, a1, ld32((reg(c, s0) + luchador::puntero_nodo)));
        c.budget -= 12;
        li(c, a2, sp0 + 240u); CALL(0x00145430u, 0x0029C938u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.f[12] = reg(c, v0);
        c.budget -= 5;
        li(c, a1, sp0 + 328u); CALL(0x0029F570u, 0x0029C94Cu);
    }
    li(c, s1, ld32((reg(c, s0) + luchador::puntero_nodo)));
    c.budget -= 1;
L_0029C950:;
    c.budget -= 2;
    li(c, a0, sp0 + 48u); CALL(0x00137DB0u, 0x0029C958u);
    li(c, a0, sp0 + 48u);
    c.budget -= 3;
    li(c, a1, reg(c, gp) - 30500u); CALL(0x00137D00u, 0x0029C964u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 176u); CALL(0x00137CA0u, 0x0029C970u);
    c.r[a2].d[0] = c.r[s1].d[0] + 0ull;
    li(c, a0, sp0 + 112u);
    c.budget -= 4;
    li(c, a1, sp0 + 176u); CALL(0x00322740u, 0x0029C980u);
    c.budget -= 2;
    li(c, a0, sp0 + 256u); CALL(0x00322CE0u, 0x0029C988u);
    li(c, v0, sp0 + 112u);
    li(c, a1, sp0 + 256u);
    ld128((reg(c, v0)) & ~15u, c.r[t1]);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    ld128((reg(c, v0) + 16u) & ~15u, c.r[t0]);
    li(c, a2, 0u + 20u);
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
    c.r[a3].d[0] = 0ull + 0ull;
    st128((reg(c, a1)) & ~15u, c.r[t1]);
    st128((reg(c, a1) + 16u) & ~15u, c.r[t0]);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
    c.budget -= 14;
    st128((reg(c, a1) + 48u) & ~15u, c.r[v0]); CALL(0x002A1750u, 0x0029C9C0u);
    li(c, a0, reg(c, s0) + 16532u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x003B4FF0u, 0x0029C9CCu);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v0].d[0] = ld16((reg(c, v0) - 1720u));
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
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
    c.budget -= 5;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.budget -= 2;
        st32((reg(c, s0) + luchador::tiempo_invulnerable), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0029CA2Cu | kUnwind; return true; }
    } else {
        c.f[0] = ld32((reg(c, s0) + luchador::tiempo_invulnerable));
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 4;
        if (!(!(c.fcr31 & kFpuCondition))) {
            st32((reg(c, s0) + luchador::tiempo_invulnerable), c.f[1]);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002A3B70u, 0x0029CA34u);
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0029C844u | kUnwind; return true; }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 352u);  c.pc = to; return true; }
}

// FUN_0029CA60: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137D00, 137DB0, 145430, 28A510, 28F6B0, 29CE40, 29E440, 29F3F0, 29F570, 2A1750, 2A3B70, 2A6AA0, 2A74B0, 2B0C00, 2B0C20, 322740, 322CE0, 3B4FF0. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_dash_back_0108_0029CA60(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 352u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 7;
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull; CALL(0x0029CE40u, 0x0029CA7Cu);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        st32((reg(c, s0) + 40u), 0u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((reg(c, s0) + 36u), 0u);
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        st8((reg(c, s0) + 32u), static_cast<std::uint8_t>(0u));
        li(c, a1, 0u + 44u);
        st32((reg(c, s0) + luchador::escala_tiempo), reg(c, v0));
        c.budget -= 9;
        c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A74B0u, 0x0029CAB0u);
        c.budget -= 2;
        li(c, a0, reg(c, s0) + 15104u); CALL(0x0028F6B0u, 0x0029CAB8u);
        c.r[v0].d[0] = 0ull + 0ull;
        li(c, a2, 0u + 264u);
        c.r[a3].d[0] = c.r[v0].d[0] << 48;
        li(c, a1, 0u + 2u);
        c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
        c.budget -= 7;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029E440u, 0x0029CAD4u);
        c.r[v0].sd[0] = sx(0x40400000u);
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.f[12] = reg(c, v0);
        li(c, a1, 0u + 60u);
        c.budget -= 6;
        li(c, a2, 0u + 1u); CALL(0x002A6AA0u, 0x0029CAECu);
        st8((reg(c, s0) + 17808u), static_cast<std::uint8_t>(0u));
        st16((reg(c, s0) + luchador::golpes_seguidos), static_cast<std::uint16_t>(0u));
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        c.r[v0].d[0] = ld8((reg(c, v0) + combate::sin_entrada));
        c.budget -= 6;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0029CB1C; } }
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[12] = reg(c, v0);
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029F3F0u, 0x0029CB14u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull; li(c, s1, ld32((reg(c, s0) + luchador::puntero_nodo)));  if (t) { goto L_0029CB90; } }
    }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 352u);  c.pc = to; return true; }
L_0029CB1C:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002B0C20u, 0x0029CB24u);
    c.r[v1].d[0] = ld16((reg(c, v0) + 60u));
    li(c, v0, 0u + 1u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002B0C00u, 0x0029CB3Cu);
        c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 3;
        c.r[a1].d[0] = 0ull + 0ull; CALL(0x0028A510u, 0x0029CB48u);
        li(c, v1, ld32((reg(c, v0) + luchador::puntero_nodo)));
        li(c, a0, sp0 + 328u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 240u), 0u);
        st32((sp0 + 252u), reg(c, v0));
        st32((sp0 + 244u), 0u);
        st32((sp0 + 248u), 0u);
        ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
        st128((sp0 + 240u) & ~15u, c.r[v0]);
        li(c, a1, ld32((reg(c, s0) + luchador::puntero_nodo)));
        c.budget -= 12;
        li(c, a2, sp0 + 240u); CALL(0x00145430u, 0x0029CB78u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.f[12] = reg(c, v0);
        c.budget -= 5;
        li(c, a1, sp0 + 328u); CALL(0x0029F570u, 0x0029CB8Cu);
    }
    li(c, s1, ld32((reg(c, s0) + luchador::puntero_nodo)));
    c.budget -= 1;
L_0029CB90:;
    c.budget -= 2;
    li(c, a0, sp0 + 48u); CALL(0x00137DB0u, 0x0029CB98u);
    li(c, a0, sp0 + 48u);
    c.budget -= 3;
    li(c, a1, reg(c, gp) - 30504u); CALL(0x00137D00u, 0x0029CBA4u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 176u); CALL(0x00137CA0u, 0x0029CBB0u);
    c.r[a2].d[0] = c.r[s1].d[0] + 0ull;
    li(c, a0, sp0 + 112u);
    c.budget -= 4;
    li(c, a1, sp0 + 176u); CALL(0x00322740u, 0x0029CBC0u);
    c.budget -= 2;
    li(c, a0, sp0 + 256u); CALL(0x00322CE0u, 0x0029CBC8u);
    li(c, v0, sp0 + 112u);
    li(c, a1, sp0 + 256u);
    ld128((reg(c, v0)) & ~15u, c.r[t1]);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    ld128((reg(c, v0) + 16u) & ~15u, c.r[t0]);
    li(c, a2, 0u + 20u);
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
    c.r[a3].d[0] = 0ull + 0ull;
    st128((reg(c, a1)) & ~15u, c.r[t1]);
    st128((reg(c, a1) + 16u) & ~15u, c.r[t0]);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
    c.budget -= 14;
    st128((reg(c, a1) + 48u) & ~15u, c.r[v0]); CALL(0x002A1750u, 0x0029CC00u);
    li(c, a0, reg(c, s0) + 16532u);
    c.budget -= 3;
    li(c, a1, 0u + 1u); CALL(0x003B4FF0u, 0x0029CC0Cu);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v0].d[0] = ld16((reg(c, v0) - 1728u));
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
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
    c.budget -= 5;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.budget -= 2;
        st32((reg(c, s0) + luchador::tiempo_invulnerable), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0029CC6Cu | kUnwind; return true; }
    } else {
        c.f[0] = ld32((reg(c, s0) + luchador::tiempo_invulnerable));
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 4;
        if (!(!(c.fcr31 & kFpuCondition))) {
            st32((reg(c, s0) + luchador::tiempo_invulnerable), c.f[1]);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002A3B70u, 0x0029CC74u);
    c.budget -= 2;
    c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x0029CA84u | kUnwind; return true; }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0] + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 352u);  c.pc = to; return true; }
}

// ---- bloque 54 ---------------------------------------------------------------------------------------------------------

// FUN_0029CCA0(a0): r = FUN_0029CE40(a0); si r != 0 (si no, devuelve 0): pone u32 +40 y +36 en 0, u8 +32 en 0, float +20 = 1.0 y llama FUN_002A74B0(a0, 44, 0),
// FUN_0028F6B0(a0+15104), FUN_0029E440(a0, 2, 263, 0), FUN_002A6AA0(a0, 50, 1) con f12 = 3.0; u8 +17808 = 0 y u16 +17630 = 0. Si u8(*(gp-28968)+2234) != 0 llama
// FUN_0029F3F0(a0) con f12 = 1.0; si no, con q = FUN_002B0C20(a0): si u16(q+60) == 1 llama FUN_002B0C00(a0), FUN_0028A510(., 0), arma sp+48 con (0, 0, 0, 1.0)
// pisado por la fila +48 de *(r+80) con r = el resultado de FUN_0028A510, FUN_00145430(sp+136, *(a0+80), sp+48) y FUN_0029F570(a0, sp+136) con f12 = 1.0. Despues llama FUN_00322CE0(sp+64), copia 64 bytes
// de *(a0+80) a sp+64, FUN_002A1750(a0, sp+64, 20, 0), FUN_003B4FF0(a0+16532, 0) y FUN_002A3B70(a0); devuelve 1. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_dash_forward_0107_0029CCA0(Cpu &c, std::uint32_t depth) {
    enter(c, 160, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    li(c, s1, 0u);
    c.budget -= 7;
    move(c, s0, a0);
    CALL(0x0029CE40u, 0x0029CCBCu);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        st32(reg(c, s0) + 40u, 0u);
        li(c, v0, 0x3F800000u);
        st32(reg(c, s0) + 36u, 0u);
        move(c, a0, s0);
        st8(reg(c, s0) + 32u, static_cast<std::uint8_t>(0u));
        li(c, a1, 44u);
        st32(reg(c, s0) + luchador::escala_tiempo, reg(c, v0));
        c.budget -= 9;
        li(c, a2, 0u);
        CALL(0x002A74B0u, 0x0029CCF0u);
        c.budget -= 2;
        li(c, a0, reg(c, s0) + 15104u);
        CALL(0x0028F6B0u, 0x0029CCF8u);
        li(c, v0, 0u);
        li(c, a2, 263u);
        c.r[a3].d[0] = c.r[v0].d[0] << 48;
        li(c, a1, 2u);
        c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
        c.budget -= 7;
        move(c, a0, s0);
        CALL(0x0029E440u, 0x0029CD14u);
        li(c, v0, 0x40400000u);
        move(c, a0, s0);
        c.f[12] = reg(c, v0);
        li(c, a1, 50u);
        c.budget -= 6;
        li(c, a2, 1u);
        CALL(0x002A6AA0u, 0x0029CD2Cu);
        st8(reg(c, s0) + 17808u, static_cast<std::uint8_t>(0u));
        st16(reg(c, s0) + luchador::golpes_seguidos, static_cast<std::uint16_t>(0u));
        li(c, v0, ld32(reg(c, gp) - 28968u));
        c.r[v0].d[0] = ld8(reg(c, v0) + combate::sin_entrada);
        c.budget -= 6;
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, 0x3F800000u);
            c.f[12] = reg(c, v0);
            c.budget -= 4;
            move(c, a0, s0);
            CALL(0x0029F3F0u, 0x0029CD54u);
            c.budget -= 2;
            li(c, s1, ld32(reg(c, s0) + luchador::puntero_nodo));
        } else {
            c.budget -= 2;
            move(c, a0, s0);
            CALL(0x002B0C20u, 0x0029CD64u);
            c.r[v1].d[0] = ld16(reg(c, v0) + 60u);
            li(c, v0, 1u);
            c.budget -= 4;
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                c.budget -= 2;
                move(c, a0, s0);
                CALL(0x002B0C00u, 0x0029CD7Cu);
                move(c, a0, v0);
                c.budget -= 3;
                li(c, a1, 0u);
                CALL(0x0028A510u, 0x0029CD88u);
                li(c, v1, ld32(reg(c, v0) + luchador::puntero_nodo));
                li(c, a0, t + 136u);
                li(c, v0, 0x3F800000u);
                st32(t + 48u, 0u);
                st32(t + 60u, reg(c, v0));
                st32(t + 52u, 0u);
                st32(t + 56u, 0u);
                ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
                st128((t + 48u) & ~15u, c.r[v0]);
                li(c, a1, ld32(reg(c, s0) + luchador::puntero_nodo));
                c.budget -= 12;
                li(c, a2, t + 48u);
                CALL(0x00145430u, 0x0029CDB8u);
                li(c, v0, 0x3F800000u);
                move(c, a0, s0);
                c.f[12] = reg(c, v0);
                c.budget -= 5;
                li(c, a1, t + 136u);
                CALL(0x0029F570u, 0x0029CDCCu);
            }
            li(c, s1, ld32(reg(c, s0) + luchador::puntero_nodo));
            c.budget -= 1;
        }
        // 0x29CDD0
        c.budget -= 2;
        li(c, a0, t + 64u);
        CALL(0x00322CE0u, 0x0029CDD8u);
        ld128(reg(c, s1) & ~15u, c.r[v0]);
        li(c, a1, t + 64u);
        move(c, a0, s0);
        li(c, a2, 20u);
        li(c, a3, 0u);
        st128(reg(c, a1) & ~15u, c.r[v0]);
        ld128((reg(c, s1) + 16u) & ~15u, c.r[v0]);
        st128((reg(c, a1) + 16u) & ~15u, c.r[v0]);
        ld128((reg(c, s1) + 32u) & ~15u, c.r[v0]);
        st128((reg(c, a1) + 32u) & ~15u, c.r[v0]);
        ld128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
        c.budget -= 13;
        st128((reg(c, a1) + 48u) & ~15u, c.r[v0]);
        CALL(0x002A1750u, 0x0029CE0Cu);
        li(c, a0, reg(c, s0) + 16532u);
        c.budget -= 3;
        li(c, a1, 0u);
        CALL(0x003B4FF0u, 0x0029CE18u);
        c.budget -= 2;
        move(c, a0, s0);
        CALL(0x002A3B70u, 0x0029CE20u);
        c.budget -= 2;
        li(c, s1, 1u);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0029CCC4u | kUnwind;
            return true;
        }
    }
    // 0x29CCC4
    c.budget -= 2;
    move(c, v0, s1);
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 160);
}

// FUN_0029D0A0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 145500, 145530, 1C6D00, 292B50, 29BA40, 29D9A0, 29DE50, 29F3F0, 2B3C50, 3239D0, 323DD0, 323F00, 3B4FB0, 3B5050. Evidencia: traduccion. Confianza: baja.
bool fighter_update_step_0029D0A0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 304u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    c.r[v1].d[0] = ld8((reg(c, v1) + combate::control_bloqueado));
    c.budget -= 10;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            st8((reg(c, s2) + 16990u), static_cast<std::uint8_t>(0u));
            c.r[v1].sd[0] = sx(0x3F800000u);
            st32((reg(c, s2) + 40u), 0u);
            c.r[s1].d[0] = 0ull + 0ull;
            st32((reg(c, s2) + 36u), 0u);
            st8((reg(c, s2) + 32u), static_cast<std::uint8_t>(0u));
            st32((reg(c, s2) + luchador::escala_tiempo), reg(c, v1));
            li(c, v1, ld32((reg(c, gp) - 28968u)));
            li(c, v1, ld32((reg(c, v1) + combate::hud)));
            c.budget -= 11;
            { const bool t = c.r[v1].d[0] == 0ull; c.r[s0].d[0] = 0ull + 0ull;
                if (!t) {
                    li(c, a0, ld32((reg(c, v1) + hud::reloj)));
                    c.budget -= 3;
                    if (c.r[a0].d[0] != 0ull) {
                        c.budget -= 2;
                        CALL(0x001C6D00u, 0x0029D108u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                            c.budget -= 1;
                        }
                    }
                }
            }
            c.budget -= 2;
            if (c.r[s0].d[0] != 0ull) {
                c.r[v0].sd[0] = sx(0x40400000u);
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                c.f[12] = reg(c, v0);
                c.budget -= 5;
                c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x0029D158u);
                c.budget -= 2;
                c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x0029D11Cu | kUnwind; return true; }
            }
            c.budget -= 2;
            { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_0029D160; } }
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 64u));
            c.f[20] = ld32((sp0));
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 6;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 304u);  c.pc = to; return true; }
        }
    }
    c.r[v0].sd[0] = sx(0x40800000u);
    c.f[12] = reg(c, v0);
    c.budget -= 4;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x0029D13Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.budget -= 1;
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 304u);  c.pc = to; return true; }
L_0029D160:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00292B50u, 0x0029D168u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.f[20] = ld32((reg(c, s2) + luchador::dt));
        li(c, a0, reg(c, s2) + luchador::estado);
        li(c, a1, 0u + 11u);
        c.budget -= 5;
        li(c, s0, reg(c, s2) + 16532u); CALL(0x002B3C50u, 0x0029D184u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, reg(c, s2) + luchador::estado);
            c.budget -= 3;
            li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x0029D390u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029D198u | kUnwind; return true; } goto L_0029D198; } }
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 336u));
            c.budget -= 4;
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029D198u | kUnwind; return true; }
        } else {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 328u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
L_0029D198:;
        li(c, a0, reg(c, s2) + luchador::estado);
        c.budget -= 3;
        li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x0029D1A4u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 288u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.r[a1].d[0] = 0ull + 0ull;
        c.budget -= 4;
        c.f[12] = c.f[20]; CALL(0x003B5050u, 0x0029D1C8u);
        c.r[v1].d[0] = ld16((reg(c, s2) + luchador::accion));
        c.f[20] = ld32((reg(c, s2) + luchador::dt));
        c.r[v0].d[0] = ld16((reg(c, gp) - 30512u));
        li(c, a0, reg(c, s2) + luchador::estado);
        li(c, a1, 0u + 11u);
        li(c, s1, reg(c, s2) + 16532u);
        c.r[s0].d[0] = c.r[v0].d[0] ^ c.r[v1].d[0];
        c.budget -= 9;
        c.r[s0].d[0] = c.r[s0].d[0] < static_cast<std::uint64_t>(1ll) ? 1ull : 0ull; CALL(0x002B3C50u, 0x0029D1ECu);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, reg(c, s2) + luchador::estado);
            c.budget -= 3;
            li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x0029D3B4u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029D200u | kUnwind; return true; } goto L_0029D200; } }
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 336u));
            c.budget -= 4;
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029D200u | kUnwind; return true; }
        } else {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 328u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
L_0029D200:;
        li(c, a0, reg(c, s2) + luchador::estado);
        c.budget -= 3;
        li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x0029D20Cu);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 288u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
        c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 4;
        c.f[12] = c.f[20]; CALL(0x003B4FB0u, 0x0029D230u);
        c.r[v0].d[0] = ld8((reg(c, s2) + luchador::toca_suelo));
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029D258u | kUnwind; return true; }
        } else {
            c.r[v0].d[0] = ld8((reg(c, s2) + 17218u));
            c.budget -= 3;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0029D3D4; } }
            c.r[v0].d[0] = ld8((reg(c, s2) + 17298u));
            c.budget -= 3;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0029D3D4; } }
            c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            c.budget -= 1;
        }
L_0029D258:;
        c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0029BA40u, 0x0029D3E4u);
            c.budget -= 2;
            li(c, v0, ld32((reg(c, s2) + luchador::rival)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029D268u | kUnwind; return true; }
        } else {
            li(c, v0, ld32((reg(c, s2) + luchador::rival)));
            c.budget -= 1;
        }
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0029D9A0u, 0x0029D3F4u);
            c.budget -= 2;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029D37Cu | kUnwind; return true; }
        } else {
            li(c, a1, ld32((reg(c, s2) + luchador::puntero_nodo)));
            c.budget -= 3;
            li(c, a0, sp0 + 80u); CALL(0x00137CA0u, 0x0029D27Cu);
            c.budget -= 2;
            li(c, a0, sp0 + 80u); CALL(0x00145530u, 0x0029D284u);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00145500u, 0x0029D28Cu);
            li(c, a0, sp0 + 176u);
            c.budget -= 3;
            li(c, a1, sp0 + 80u); CALL(0x00137CA0u, 0x0029D298u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            li(c, a0, sp0 + 256u);
            st32((sp0 + 248u), reg(c, v0));
            li(c, a1, sp0 + 240u);
            st32((sp0 + 252u), reg(c, v0));
            li(c, a2, sp0 + 176u);
            st32((sp0 + 240u), 0u);
            c.budget -= 9;
            st32((sp0 + 244u), 0u); CALL(0x003239D0u, 0x0029D2BCu);
            ld128((sp0 + 256u) & ~15u, c.r[v1]);
            c.r[a2].sd[0] = sx(0x3F800000u);
            st32((sp0 + 288u), 0u);
            c.f[0] = ld32((reg(c, gp) - 30508u));
            st32((sp0 + 292u), 0u);
            li(c, v0, sp0 + 276u);
            st32((sp0 + 296u), 0u);
            li(c, a0, sp0 + 272u);
            st32((sp0 + 300u), reg(c, a2));
            st32((sp0 + 144u), 0u);
            st128((sp0 + 288u) & ~15u, c.r[v1]);
            li(c, v1, ld32((reg(c, s2) + luchador::rival)));
            li(c, a1, ld32((reg(c, s2) + luchador::puntero_nodo)));
            st32((sp0 + 148u), 0u);
            st32((sp0 + 152u), 0u);
            st32((sp0 + 156u), reg(c, a2));
            st32((sp0 + 160u), 0u);
            li(c, v1, ld32((reg(c, v1) + luchador::puntero_nodo)));
            ld128((reg(c, a1) + 48u) & ~15u, c.r[a1]);
            st32((sp0 + 164u), 0u);
            st32((sp0 + 168u), 0u);
            st32((sp0 + 172u), reg(c, a2));
            ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
            st128((sp0 + 144u) & ~15u, c.r[a1]);
            c.f[2] = ld32((sp0 + 144u));
            c.f[1] = ld32((sp0 + 152u));
            st128((sp0 + 160u) & ~15u, c.r[v1]);
            st32((reg(c, v0)), c.f[0]);
            c.f[3] = ld32((sp0 + 160u));
            st32((sp0 + 284u), reg(c, a2));
            c.f[0] = ld32((sp0 + 168u));
            c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
            st32((sp0 + 272u), c.f[2]);
            c.budget -= 36;
            st32((sp0 + 280u), c.f[0]); CALL(0x00323F00u, 0x0029D34Cu);
            li(c, a0, sp0 + 288u);
            c.budget -= 3;
            li(c, a1, sp0 + 272u); CALL(0x00323DD0u, 0x0029D358u);
            c.f[1] = 0u;
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
            c.budget -= 5;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.r[ra].d[0] = ld64((sp0 + 64u));
                c.budget -= 1;
                c.f[20] = ld32((sp0));
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 6;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 304u);  c.pc = to; return true; }
            }
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.f[12] = reg(c, v0);
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0029F3F0u, 0x0029D37Cu);
        }
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 64u));
        c.budget -= 1;
        c.f[20] = ld32((sp0));
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 6;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 304u);  c.pc = to; return true; }
L_0029D3D4:;
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029D258u | kUnwind; return true; } goto L_0029D258; } }
    }
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.budget -= 1;
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 304u);  c.pc = to; return true; }
}

// FUN_0029D6E0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1C6D00, 28A510, 292B50, 29BA40, 29DE50, 2B3C50, 3B5050. Evidencia: traduccion. Confianza: baja.
bool fighter_update_free_run_0102_0029D6E0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 128u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    c.r[v1].d[0] = ld8((reg(c, v1) + combate::control_bloqueado));
    c.budget -= 10;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            st8((reg(c, s2) + 16990u), static_cast<std::uint8_t>(0u));
            c.r[v1].sd[0] = sx(0x3F800000u);
            st32((reg(c, s2) + 40u), 0u);
            c.r[s1].d[0] = 0ull + 0ull;
            st32((reg(c, s2) + 36u), 0u);
            st8((reg(c, s2) + 32u), static_cast<std::uint8_t>(0u));
            st32((reg(c, s2) + 20u), reg(c, v1));
            li(c, v1, ld32((reg(c, gp) - 28968u)));
            li(c, v1, ld32((reg(c, v1) + combate::hud)));
            c.budget -= 11;
            { const bool t = c.r[v1].d[0] == 0ull; c.r[s0].d[0] = 0ull + 0ull;
                if (!t) {
                    li(c, a0, ld32((reg(c, v1) + hud::reloj)));
                    c.budget -= 3;
                    if (c.r[a0].d[0] != 0ull) {
                        c.budget -= 2;
                        CALL(0x001C6D00u, 0x0029D748u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                            c.budget -= 1;
                        }
                    }
                }
            }
            c.budget -= 2;
            if (c.r[s0].d[0] != 0ull) {
                c.r[v0].sd[0] = sx(0x40400000u);
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                c.f[12] = reg(c, v0);
                c.budget -= 5;
                c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x0029D798u);
                c.budget -= 2;
                c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x0029D75Cu | kUnwind; return true; }
            }
            c.budget -= 2;
            { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_0029D7A0; } }
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 64u));
            c.f[20] = ld32((sp0));
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 6;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
        }
    }
    c.r[v0].sd[0] = sx(0x40800000u);
    c.f[12] = reg(c, v0);
    c.budget -= 4;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x0029D77Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.budget -= 1;
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
L_0029D7A0:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00292B50u, 0x0029D7A8u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.f[20] = ld32((reg(c, s2) + 24u));
        li(c, a0, reg(c, s2) + 16224u);
        li(c, a1, 0u + 11u);
        c.budget -= 5;
        li(c, s0, reg(c, s2) + 16532u); CALL(0x002B3C50u, 0x0029D7C4u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, reg(c, s2) + 16224u);
            c.budget -= 3;
            li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x0029D890u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029D7D8u | kUnwind; return true; } goto L_0029D7D8; } }
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 336u));
            c.budget -= 4;
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029D7D8u | kUnwind; return true; }
        } else {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 328u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
L_0029D7D8:;
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x0029D7E4u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 288u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.r[a1].d[0] = 0ull + 0ull;
        c.budget -= 4;
        c.f[12] = c.f[20]; CALL(0x003B5050u, 0x0029D808u);
        st8((reg(c, s2) + 15108u), static_cast<std::uint8_t>(0u));
        c.r[v1].d[0] = ld8((reg(c, s2) + 17080u));
        c.budget -= 4;
        if (c.r[v1].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029D834u | kUnwind; return true; }
        } else {
            c.r[v1].d[0] = ld8((reg(c, s2) + 17218u));
            c.budget -= 3;
            { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_0029D8B0; } }
            c.r[v1].d[0] = ld8((reg(c, s2) + 17298u));
            c.budget -= 3;
            { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_0029D8B0; } }
            c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            c.budget -= 1;
        }
L_0029D834:;
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        c.budget -= 3;
        if (c.r[v1].d[0] == 0ull) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0029BA40u, 0x0029D8C0u);
            c.budget -= 2;
            c.r[a0].d[0] = ld16((reg(c, s2) + 1078u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029D844u | kUnwind; return true; }
        } else {
            c.r[a0].d[0] = ld16((reg(c, s2) + 1078u));
            c.budget -= 1;
        }
        c.r[v1].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v1].d[0] = 0ull + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029D868u | kUnwind; return true; }
        } else {
            c.r[at].d[0] = c.r[a0].sd[0] < 38ll ? 1ull : 0ull;
            c.budget -= 3;
            if (c.r[at].d[0] != 0ull) {
                c.budget -= 2;
                c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            } else {
                c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(2ll);
                c.budget -= 1;
            }
        }
        c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
        c.r[v1].d[0] = c.r[v1].d[0] ^ 0ull;
        c.r[v1].d[0] = c.r[v1].d[0] < static_cast<std::uint64_t>(1ll) ? 1ull : 0ull;
        c.budget -= 5;
        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_0029D8D0; } }
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 64u));
        c.budget -= 1;
        c.f[20] = ld32((sp0));
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 6;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
L_0029D8B0:;
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v1].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029D834u | kUnwind; return true; } goto L_0029D834; } }
L_0029D8D0:;
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        c.r[a1].d[0] = 0ull + 0ull;
        c.budget -= 4;
        li(c, a0, reg(c, v0) + combate::equipos); CALL(0x0028A510u, 0x0029D8E0u);
        c.f[1] = ld32((reg(c, gp) - 30416u));
        c.r[a1].sd[0] = sx(0x3F800000u);
        c.r[v1].sd[0] = sx(0x44610000u);
        li(c, a0, sp0 + 84u);
        c.f[0] = reg(c, v1);
        st32((sp0 + 96u), 0u);
        st32((sp0 + 100u), 0u);
        li(c, v1, ld32((reg(c, s2) + 80u)));
        st32((sp0 + 104u), 0u);
        st32((reg(c, a0)), c.f[1]);
        st32((sp0 + 108u), reg(c, a1));
        li(c, a0, ld32((reg(c, v0) + luchador::puntero_nodo)));
        c.f[1] = ld32((sp0 + 84u));
        st32((sp0 + 112u), 0u);
        st32((sp0 + 116u), 0u);
        ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
        st32((sp0 + 120u), 0u);
        st32((sp0 + 124u), reg(c, a1));
        ld128((reg(c, a0) + 48u) & ~15u, c.r[a0]);
        c.facc = fp::ee::mul(c.fcr31, c.f[1], c.f[1]);
        st32((sp0 + 92u), reg(c, a1));
        st128((sp0 + 112u) & ~15u, c.r[v1]);
        c.f[4] = ld32((sp0 + 112u));
        c.f[2] = ld32((sp0 + 120u));
        st128((sp0 + 96u) & ~15u, c.r[a0]);
        c.f[3] = ld32((sp0 + 96u));
        c.f[1] = ld32((sp0 + 104u));
        c.f[3] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
        c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[3]);
        st32((sp0 + 88u), c.f[1]);
        c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[1]);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 35;
        { const bool t = !(c.fcr31 & kFpuCondition); st32((sp0 + 80u), c.f[3]);
            if (!t) {
                c.r[v0].sd[0] = sx(0x40800000u);
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                c.f[12] = reg(c, v0);
                c.budget -= 5;
                c.r[a1].d[0] = 0ull + 0ull; CALL(0x0029DE50u, 0x0029D980u);
            }
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.budget -= 1;
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
}

// ---- bloque 22 ---------------------------------------------------------------------------------------------------------

// FUN_0029DE50: pone a0+40 = a0+36 = 0, byte +32 = 0 y +20 = 1.0f. Si el float de a0+16316 es > 0: llama FUN_0029E440(a0, 0, 256, 0)
// y, si (a1 & 255) == 0, FUN_0029DF70(a0) con f12 y borra los bytes +1760 y +1761; despues llama FUN_0028F6B0(a0 + 15104) y
// rellena campos de a0 (+15108, +16880.., +16848 = (0, 0, 0, 1), +16860 = float global gp-30608, bytes +17216/+17217/+17296/
// +17297 = 1). Si es <= 0: llama solo FUN_0029E250(a0). Evidencia: traduccion. Confianza: baja.
bool fighter_enter_idle_0100_0029DE50(Cpu &c, std::uint32_t depth) {
    enter(c, 96, 48);
    li(c, v1, 0x3F800000u);
    c.f[1] = 0u;
    li(c, v0, 1u);
    save(c, s1, 32);
    save(c, s0, 16);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a0);
    st32(t, c.f[20]);
    move(c, s0, a1);
    st32(reg(c, a0) + 40u, 0u);
    st32(reg(c, a0) + 36u, 0u);
    st8(reg(c, a0) + 32u, 0);
    st32(reg(c, a0) + luchador::escala_tiempo, reg(c, v1));
    c.f[0] = ld32(reg(c, a0) + luchador::estado_vida);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 18;
    const bool le_zero = (c.fcr31 & kFpuCondition) != 0;
    c.f[20] = c.f[12];
    if (le_zero) {
        c.r[v0].d[0] = 0;
        c.budget -= 1;
    }
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, 0u);
        li(c, a2, 256u);
        c.r[a1].d[0] = c.r[v0].d[0] << 48;
        move(c, a0, s1);
        c.r[a1].d[0] = static_cast<std::uint64_t>(c.r[a1].sd[0] >> 48);
        c.budget -= 7;
        move(c, a3, a1);
        CALL(0x0029E440u, 0x0029DEC4u);
        c.r[v0].d[0] = c.r[s0].d[0] & 255ull;
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.f[12] = c.f[20];
            c.budget -= 3;
            move(c, a0, s1);
            CALL(0x0029DF70u, 0x0029DEDCu);
            st8(reg(c, s1) + 1760u, 0);
            st8(reg(c, s1) + 1761u, 0);
            c.budget -= 2;
        }
        c.budget -= 2;
        li(c, a0, reg(c, s1) + 15104u);
        CALL(0x0028F6B0u, 0x0029DEECu);
        st8(reg(c, s1) + 15108u, 0);
        li(c, v1, 0x3F800000u);
        st32(reg(c, s1) + 16880u, 0u);
        li(c, a0, 1u);
        st32(reg(c, s1) + 16884u, 0u);
        st16(reg(c, s1) + 16888u, 0);
        st16(reg(c, s1) + luchador::golpes_seguidos, 0);
        st8(reg(c, s1) + 17216u, static_cast<std::uint8_t>(reg(c, a0)));
        st8(reg(c, s1) + 17296u, static_cast<std::uint8_t>(reg(c, a0)));
        st8(reg(c, s1) + 17217u, static_cast<std::uint8_t>(reg(c, a0)));
        st32(t + 76u, reg(c, v1));
        st32(t + 64u, 0u);
        st32(t + 68u, 0u);
        st32(t + 72u, 0u);
        ld128((t + 64u) & ~15u, c.r[v1]);
        st8(reg(c, s1) + 17297u, static_cast<std::uint8_t>(reg(c, a0)));
        st128((reg(c, s1) + luchador::vel_x) & ~15u, c.r[v1]);
        c.f[0] = ld32(reg(c, gp) - 30608u);
        st32(reg(c, s1) + 16860u, c.f[0]);
        st32(reg(c, s1) + 16864u, 0u);
        c.budget -= 20;
    } else {
        c.budget -= 2;
        move(c, a0, s1);
        CALL(0x0029E250u, 0x0029DF4Cu);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0029DF3Cu | kUnwind;
            return true;
        }
    }
    c.budget -= 2;
    restore_ra(c, 48);
    c.f[20] = ld32(t);
    restore(c, s1, 32);
    restore(c, s0, 16);
    c.budget -= 5;
    return leave(c, 96);
}

// FUN_0029E030: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 285340, 289C50, 28A690, 29E440, 2A3B70, 2A6AA0, 2A73E0, 2B0C20, 2B40B0, 3B5340. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_gauge_full_0005_0029E030(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    c.r[v1].d[0] = ld8((reg(c, v1) + combate::sin_entrada));
    c.budget -= 7;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (t) {
            c.budget -= 2;
            CALL(0x002B0C20u, 0x0029E120u);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0028A690u, 0x0029E128u);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00289C50u, 0x0029E130u);
            c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
            c.budget -= 3;
            { const bool t = c.r[v1].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029E04Cu | kUnwind; return true; } goto L_0029E04C; } }
            c.r[v0].sd[0] = sx(0x00470000u);
            li(c, a0, reg(c, s0) + 16224u);
            c.f[1] = ld32((reg(c, v0) + 216u));
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.f[0] = reg(c, v0);
            c.budget -= 7;
            c.f[12] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]); CALL(0x002B40B0u, 0x0029E158u);
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 16u));
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 3;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
        }
    }
L_0029E04C:;
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    c.r[v1].d[0] = ld8((reg(c, v1) + 2229u));
    c.budget -= 4;
    if (c.r[v1].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x00470000u);
        c.r[v1].sd[0] = sx(0x3F800000u);
        c.f[1] = ld32((reg(c, v0) + 216u));
        li(c, a0, reg(c, s0) + 16224u);
        c.f[0] = reg(c, v1);
        c.budget -= 7;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]); CALL(0x002B40B0u, 0x0029E17Cu);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0029E110u | kUnwind; return true; }
    } else {
        c.f[1] = ld32((reg(c, s0) + 16316u));
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 6;
        if ((c.fcr31 & kFpuCondition) == 0) {
            st32((reg(c, s0) + 40u), c.f[0]);
            c.r[v0].d[0] = 0ull + 0ull;
            st32((reg(c, s0) + 36u), c.f[0]);
            c.r[a3].d[0] = c.r[v0].d[0] << 48;
            c.r[v1].sd[0] = sx(0x3F800000u);
            st8((reg(c, s0) + 32u), static_cast<std::uint8_t>(0u));
            c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
            st32((reg(c, s0) + 20u), reg(c, v1));
            li(c, a2, 0u + 5u);
            li(c, a1, 0u + 8u);
            c.budget -= 12;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029E440u, 0x0029E0A4u);
            c.f[12] = 0u;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            li(c, a1, 0u + 130u);
            c.budget -= 5;
            c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A6AA0u, 0x0029E0B8u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 32u), 0u);
            st32((sp0 + 44u), reg(c, v0));
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            st32((sp0 + 36u), 0u);
            st32((sp0 + 40u), 0u);
            ld128((sp0 + 32u) & ~15u, c.r[v0]);
            st128((reg(c, s0) + 16848u) & ~15u, c.r[v0]);
            c.f[0] = ld32((reg(c, gp) - 30608u));
            c.budget -= 11;
            st32((reg(c, s0) + 16860u), c.f[0]); CALL(0x002A3B70u, 0x0029E0E4u);
            c.r[v0].sd[0] = sx(0x00480000u);
            c.r[a1].d[0] = ld16((reg(c, v0) + 1808u));
            c.budget -= 4;
            li(c, a0, reg(c, s0) + 16532u); CALL(0x003B5340u, 0x0029E0F4u);
            li(c, v0, ld32((reg(c, gp) - 28968u)));
            c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 4;
            li(c, a0, reg(c, v0) + combate::camara_pelea); CALL(0x00285340u, 0x0029E104u);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 56u); CALL(0x002A73E0u, 0x0029E110u);
        }
    }
    c.budget -= 2;
    st8((reg(c, s0) + 16984u), static_cast<std::uint8_t>(0u));
    c.r[ra].d[0] = ld64((sp0 + 16u));
    c.budget -= 1;
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
}

// FUN_0029E250: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 29E440, 2A6AA0. Evidencia: traduccion. Confianza: baja.
bool fighter_enter_standing_defeat_0602_0029E250(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    li(c, v1, 0u + 1u);
    st64((sp0 + 16u), c.r[ra].d[0]);
    c.f[0] = 0u;
    st128((sp0) & ~15u, c.r[s0]);
    c.f[1] = ld32((reg(c, a0) + luchador::estado_vida));
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 9;
    { const bool t = !(c.fcr31 & kFpuCondition); c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            c.r[v1].d[0] = 0ull + 0ull;
            c.budget -= 1;
        }
    }
    c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.r[v0].d[0] = 0ull + 0ull;
        li(c, a2, 0u + 1538u);
        c.r[a3].d[0] = c.r[v0].d[0] << 48;
        li(c, a1, 0u + 8u);
        c.r[a3].d[0] = static_cast<std::uint64_t>(c.r[a3].sd[0] >> 48);
        c.budget -= 7;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029E440u, 0x0029E2A8u);
        c.r[v0].sd[0] = sx(0x41200000u);
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.f[12] = reg(c, v0);
        li(c, a1, 0u + 1150u);
        c.budget -= 6;
        c.r[a2].d[0] = 0ull + 0ull; CALL(0x002A6AA0u, 0x0029E2C0u);
        c.r[v1].sd[0] = sx(0x3F800000u);
        st32((sp0 + 32u), 0u);
        st32((sp0 + 44u), reg(c, v1));
        st32((sp0 + 36u), 0u);
        li(c, v1, 0u + 1u);
        st32((sp0 + 40u), 0u);
        ld128((sp0 + 32u) & ~15u, c.r[a0]);
        st128((reg(c, s0) + luchador::vel_x) & ~15u, c.r[a0]);
        c.f[0] = ld32((reg(c, gp) - 30608u));
        st32((reg(c, s0) + 16860u), c.f[0]);
        st8((reg(c, s0) + 17216u), static_cast<std::uint8_t>(reg(c, v1)));
        st8((reg(c, s0) + 17296u), static_cast<std::uint8_t>(reg(c, v1)));
        st8((reg(c, s0) + 17217u), static_cast<std::uint8_t>(reg(c, v1)));
        c.budget -= 15;
        st8((reg(c, s0) + 17297u), static_cast<std::uint8_t>(reg(c, v1)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0029E284u | kUnwind; return true; }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
}

// ---- bloque 23 ---------------------------------------------------------------------------------------------------------

// FUN_0029F010: si *(a0+96) = o != 0: llama *(*(a0+12)+60)(sp+112, a0) y *(*(o+12)+60)(sp+48, o) (cada una llena un bloque de >= 64
// bytes); toma de sus filas +48 (sp+160 y sp+96) los floats en +0 y +8 de cada una, y calcula con la FPU (mul, sub, madd) la suma
// de cuadrados g^2 + dx^2 + dz^2 (g = float global gp-30416, en lugar de la componente central; "parece una distancia", es
// interpretacion) y la compara con el cuadrado del float en 0x470000. Si es menor llama *(*(o+12)+96) y, si su resultado & 255 es 0,
// FUN_0029F140(a0); si no es menor y el byte *(*(gp-28968)+2234) es 0 llama FUN_0029F140(a0). Evidencia: traduccion. Confianza: baja.
bool object_check_distance_and_call(Cpu &c, std::uint32_t depth) {
    enter(c, 208, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    li(c, v1, ld32(reg(c, a0) + 96u));
    c.budget -= 6;
    const bool has_obj = c.r[v1].d[0] != 0ull;
    move(c, s0, a0);
    unsigned extra = 2;
    if (has_obj) {
        li(c, t9, ld32(reg(c, s0) + 12u));
        li(c, a0, t + 112u);
        li(c, t9, ld32(reg(c, t9) + 60u));
        c.budget -= 5;
        move(c, a1, s0);
        if (!jalv(c, 0x0029F044u, depth)) return true;
        li(c, a1, ld32(reg(c, s0) + 96u));
        li(c, v0, t + 112u);
        ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
        li(c, a0, t + 48u);
        li(c, t9, ld32(reg(c, a1) + 12u));
        li(c, t9, ld32(reg(c, t9) + 60u));
        c.budget -= 8;
        st128((t + 192u) & ~15u, c.r[v0]);
        if (!jalv(c, 0x0029F064u, depth)) return true;
        li(c, v1, t + 48u);
        li(c, a2, 0x3F800000u);
        ld128((reg(c, v1) + 48u) & ~15u, c.r[a1]);
        c.f[1] = ld32(reg(c, gp) - 30416u);
        li(c, a0, t + 36u);
        st32(t + 176u, 0u);
        st32(t + 180u, 0u);
        c.f[5] = ld32(t + 192u);
        st32(t + 184u, 0u);
        c.f[3] = ld32(t + 200u);
        st32(t + 188u, reg(c, a2));
        st32(t + 44u, reg(c, a2));
        st128((t + 176u) & ~15u, c.r[a1]);
        st32(reg(c, a0), c.f[1]);
        c.f[1] = ld32(t + 36u);
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
        c.f[4] = ld32(t + 176u);
        c.f[0] = ld32(reg(c, v1));
        c.f[2] = ld32(t + 184u);
        c.facc = fp::ee::mul(c.fcr31, c.f[1], c.f[1]);
        c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[0]);
        c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[4]);
        st32(t + 40u, c.f[1]);
        c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[1]);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 29;
        const bool closer = (c.fcr31 & kFpuCondition) != 0;
        st32(t + 32u, c.f[4]);
        bool call_it = false;
        if (!closer) {
            li(c, v1, ld32(reg(c, gp) - 28968u));
            c.r[v1].d[0] = ld8(reg(c, v1) + 2234u);
            c.budget -= 4;
            if (c.r[v1].d[0] != 0ull) {
                extra = 1;
            } else {
                call_it = true;
            }
        } else {
            li(c, a0, ld32(reg(c, s0) + 96u));
            li(c, t9, ld32(reg(c, a0) + 12u));
            li(c, t9, ld32(reg(c, t9) + 96u));
            c.budget -= 5;
            if (!jalv(c, 0x0029F10Cu, depth)) return true;
            c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
            c.budget -= 3;
            if (c.r[v1].d[0] != 0ull) {
                extra = 1;
            } else {
                call_it = true;
            }
        }
        if (call_it) {
            c.budget -= 2;
            move(c, a0, s0);
            CALL(0x0029F140u, closer ? 0x0029F120u : 0x0029F0F0u);
            c.budget -= 2;
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x0029F028u | kUnwind;
                return true;
            }
            extra = 2;
        }
    }
    c.budget -= extra;
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 3;
    return leave(c, 208);
}

// ---- bloque 48 ---------------------------------------------------------------------------------------------------------

// FUN_0029F140(a0): p = *(a0+96); *(*(a0+12)+60)(sp+160, a0); arma sp+224 con (0, 0, 0, 1.0) pisado por la fila +48 de sp+160; r = FUN_002B0C00(a0, ...);
// k = FUN_0027FF80(*(gp-28968), sp+224, u16(r+60), sp+248, 2) & 0xFFFF. Segun k elige un puntero q (a partir de *(sp+248), y de *(sp+252) en un caso); con q != 0
// llama *(*(q+12)+60)(sp+80, q), arma sp+144 y compara por FPU una suma de cuadrados (un float de gp-30416, (sp+224-sp+144) y (sp+232-sp+152), al cuadrado) contra el cuadrado del float de la direccion 0x470000; si es menor llama
// FUN_002B0A80(a0, q) y marca. Si no hay marca y u8(*(gp-28968)+2234) == 0 llama FUN_002B0A90(a0). Evidencia: traduccion. Confianza: baja.
bool object_select_pointer_and_call_chain(Cpu &c, std::uint32_t depth) {
    enter(c, 256, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    move(c, s2, a0);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, a1, s2);
    li(c, t9, ld32(reg(c, s2) + 12u));
    li(c, s1, 0u);
    li(c, s0, ld32(reg(c, a0) + 96u));
    li(c, t9, ld32(reg(c, t9) + 60u));
    c.budget -= 13;
    li(c, a0, t + 160u);
    if (!jalv(c, 0x0029F174u, depth)) return true;
    li(c, v0, t + 160u);
    li(c, v1, 0x3F800000u);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    move(c, a0, s2);
    st32(t + 224u, 0u);
    st32(t + 236u, reg(c, v1));
    st32(t + 228u, 0u);
    st32(t + 232u, 0u);
    c.budget -= 10;
    st128((t + 224u) & ~15u, c.r[v0]);
    CALL(0x002B0C00u, 0x0029F19Cu);
    c.r[a2].d[0] = ld16(reg(c, v0) + 60u);
    li(c, a1, t + 224u);
    li(c, a0, ld32(reg(c, gp) - 28968u));
    li(c, a3, t + 248u);
    c.budget -= 6;
    li(c, t0, 2u);
    CALL(0x0027FF80u, 0x0029F1B4u);
    c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, v1, 1u);
    c.budget -= 4;
    bool at_1ec = false;
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        li(c, v1, ld32(t + 248u));
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[s0].d[0]) {
            c.budget -= 2;
            move(c, s1, v1);
        }
    } else {
        c.budget -= 2;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            li(c, s1, ld32(t + 248u));
            at_1ec = true;
        }
    }
    if (at_1ec) {
        c.budget -= 2;
        if (c.r[s1].d[0] == c.r[s0].d[0]) {
            c.budget -= 2;
            li(c, s1, ld32(t + 252u));
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x0029F1F4u | kUnwind;
                return true;
            }
        }
    }
    // 0x29F1F4
    c.budget -= 2;
    li(c, s0, 0u);
    if (c.r[s1].d[0] != 0ull) {
        li(c, t9, ld32(reg(c, s1) + 12u));
        li(c, a0, t + 80u);
        li(c, t9, ld32(reg(c, t9) + 60u));
        c.budget -= 5;
        move(c, a1, s1);
        if (!jalv(c, 0x0029F210u, depth)) return true;
        li(c, v1, t + 80u);
        li(c, a2, 0x3F800000u);
        ld128((reg(c, v1) + 48u) & ~15u, c.r[a1]);
        c.f[1] = ld32(reg(c, gp) - 30416u);
        li(c, a0, t + 68u);
        st32(t + 144u, 0u);
        st32(t + 148u, 0u);
        c.f[5] = ld32(t + 224u);
        st32(t + 152u, 0u);
        c.f[3] = ld32(t + 232u);
        st32(t + 156u, reg(c, a2));
        st32(t + 76u, reg(c, a2));
        st128((t + 144u) & ~15u, c.r[a1]);
        st32(reg(c, a0), c.f[1]);
        c.f[1] = ld32(t + 68u);
        li(c, v1, 0x00470000u);
        c.f[4] = ld32(t + 144u);
        c.f[0] = ld32(reg(c, v1));
        c.f[2] = ld32(t + 152u);
        c.facc = fp::ee::mul(c.fcr31, c.f[1], c.f[1]);
        c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[0]);
        c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[4]);
        st32(t + 72u, c.f[1]);
        c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[1]);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 29;
        st32(t + 64u, c.f[4]);
        if ((c.fcr31 & kFpuCondition) != 0) {
            move(c, a1, s1);
            c.budget -= 3;
            move(c, a0, s2);
            CALL(0x002B0A80u, 0x0029F290u);
            li(c, s0, 1u);
            c.budget -= 1;
        }
    }
    // 0x29F294
    c.r[v1].d[0] = c.r[s0].d[0] & 255ull;
    c.budget -= 3;
    bool skip = c.r[v1].d[0] != 0ull;
    if (!skip) {
        li(c, v1, ld32(reg(c, gp) - 28968u));
        c.r[v1].d[0] = ld8(reg(c, v1) + 2234u);
        c.budget -= 4;
        skip = c.r[v1].d[0] != 0ull;
    }
    if (skip) {
        restore_ra(c, 48);
        c.budget -= 1;
    } else {
        c.budget -= 2;
        move(c, a0, s2);
        CALL(0x002B0A90u, 0x0029F2B8u);
        c.budget -= 2;
        restore_ra(c, 48);
    }
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 256);
}

// FUN_0029F2E0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137D00, 137DB0, 145500, 145530, 322740, 322CE0. Evidencia: traduccion. Confianza: baja.
bool vec_func_0029F2E0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 432u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    li(c, s1, ld32((reg(c, a0) + luchador::rival)));
    c.budget -= 7;
    { const bool t = c.r[s1].d[0] == 0ull; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            li(c, a0, sp0 + 112u); CALL(0x00137DB0u, 0x0029F304u);
            li(c, a0, sp0 + 112u);
            c.budget -= 3;
            li(c, a1, reg(c, gp) - 30548u); CALL(0x00137D00u, 0x0029F310u);
            c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a0, sp0 + 240u); CALL(0x00137CA0u, 0x0029F31Cu);
            li(c, a1, ld32((reg(c, s1) + luchador::puntero_nodo)));
            c.budget -= 3;
            li(c, a0, sp0 + 48u); CALL(0x00137CA0u, 0x0029F328u);
            c.budget -= 2;
            li(c, a0, sp0 + 48u); CALL(0x00145530u, 0x0029F330u);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00145500u, 0x0029F338u);
            li(c, a0, sp0 + 304u);
            c.budget -= 3;
            li(c, a1, sp0 + 48u); CALL(0x00137CA0u, 0x0029F344u);
            li(c, a0, sp0 + 176u);
            li(c, a1, sp0 + 304u);
            c.budget -= 4;
            li(c, a2, sp0 + 240u); CALL(0x00322740u, 0x0029F354u);
            c.budget -= 2;
            li(c, a0, sp0 + 368u); CALL(0x00322CE0u, 0x0029F35Cu);
            li(c, v1, sp0 + 176u);
            li(c, a3, sp0 + 368u);
            ld128((reg(c, v1)) & ~15u, c.r[a2]);
            ld128((reg(c, v1) + 16u) & ~15u, c.r[a1]);
            ld128((reg(c, v1) + 32u) & ~15u, c.r[a0]);
            st128((reg(c, a3)) & ~15u, c.r[a2]);
            st128((reg(c, a3) + 16u) & ~15u, c.r[a1]);
            c.f[0] = ld32((sp0 + 368u));
            ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
            st128((reg(c, a3) + 32u) & ~15u, c.r[a0]);
            st128((reg(c, a3) + 48u) & ~15u, c.r[v1]);
            li(c, v1, ld32((reg(c, s0) + luchador::puntero_nodo)));
            st32((reg(c, v1)), c.f[0]);
            c.f[0] = ld32((sp0 + 384u));
            st32((reg(c, v1) + 16u), c.f[0]);
            c.f[0] = ld32((sp0 + 400u));
            st32((reg(c, v1) + 32u), c.f[0]);
            c.f[0] = ld32((sp0 + 372u));
            st32((reg(c, v1) + 4u), c.f[0]);
            c.f[0] = ld32((sp0 + 388u));
            st32((reg(c, v1) + 20u), c.f[0]);
            c.f[0] = ld32((sp0 + 404u));
            st32((reg(c, v1) + 36u), c.f[0]);
            c.f[0] = ld32((sp0 + 376u));
            st32((reg(c, v1) + 8u), c.f[0]);
            c.f[0] = ld32((sp0 + 392u));
            st32((reg(c, v1) + 24u), c.f[0]);
            c.f[0] = ld32((sp0 + 408u));
            st32((reg(c, v1) + 40u), c.f[0]);
            c.budget -= 29;
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 432u);  c.pc = to; return true; }
}

// FUN_0029F410: con p = *(a0+96) (si es 0 termina): llama FUN_00137CA0(sp+64, *(a0+80)), FUN_00145530(sp+64), FUN_00145500(r), FUN_00137CA0(sp+160,
// sp+64), FUN_003239D0(sp+240, sp+224, sp+160) con (0, 0, 0, 1.0) en sp+224; arma en sp+128 y sp+144 las filas +48 de *(a0+80) y *(p+80), calcula dos
// diferencias de floats con la FPU (sp+144-sp+128 y sp+152-sp+136), guarda el float de gp-30552 en sp+260 y llama FUN_00323F00(sp+256, ...) y
// FUN_00323DD0(sp+272, sp+256); si su float de retorno es menor que f13 (f20) termina; si no llama FUN_001453D0(sp+296, *(a0+80), *(p+80)) y
// FUN_0029F570(a0, sp+296) con f12 = f12 inicial. Evidencia: traduccion. Confianza: baja.
bool object_compare_float_and_call_chain(Cpu &c, std::uint32_t depth) {
    enter(c, 304, 48);
    save(c, s1, 32);
    save(c, s0, 16);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a0);
    st32(t + 4u, c.f[21]);
    st32(t, c.f[20]);
    li(c, s0, ld32(reg(c, a0) + 96u));
    c.f[21] = c.f[12];
    c.budget -= 11;
    c.f[20] = c.f[13];
    if (c.r[s0].d[0] != 0ull) {
        li(c, a1, ld32(reg(c, s1) + 80u));
        c.budget -= 3;
        li(c, a0, t + 64u);
        CALL(0x00137CA0u, 0x0029F448u);
        c.budget -= 2;
        li(c, a0, t + 64u);
        CALL(0x00145530u, 0x0029F450u);
        c.budget -= 2;
        move(c, a0, v0);
        CALL(0x00145500u, 0x0029F458u);
        li(c, a0, t + 160u);
        c.budget -= 3;
        li(c, a1, t + 64u);
        CALL(0x00137CA0u, 0x0029F464u);
        li(c, v0, 0x3F800000u);
        li(c, a0, t + 240u);
        st32(t + 232u, reg(c, v0));
        li(c, a1, t + 224u);
        st32(t + 236u, reg(c, v0));
        li(c, a2, t + 160u);
        st32(t + 224u, 0u);
        c.budget -= 9;
        st32(t + 228u, 0u);
        CALL(0x003239D0u, 0x0029F488u);
        ld128((t + 240u) & ~15u, c.r[v1]);
        li(c, a2, 0x3F800000u);
        st32(t + 272u, 0u);
        c.f[0] = ld32(reg(c, gp) - 30552u);
        st32(t + 276u, 0u);
        li(c, v0, t + 260u);
        st32(t + 280u, 0u);
        li(c, a0, t + 256u);
        st32(t + 284u, reg(c, a2));
        st32(t + 128u, 0u);
        st128((t + 272u) & ~15u, c.r[v1]);
        li(c, a1, ld32(reg(c, s1) + 80u));
        li(c, v1, ld32(reg(c, s0) + 80u));
        st32(t + 132u, 0u);
        st32(t + 136u, 0u);
        st32(t + 140u, reg(c, a2));
        st32(t + 144u, 0u);
        ld128((reg(c, a1) + 48u) & ~15u, c.r[a1]);
        ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
        st32(t + 148u, 0u);
        st32(t + 152u, 0u);
        st32(t + 156u, reg(c, a2));
        st128((t + 128u) & ~15u, c.r[a1]);
        st128((t + 144u) & ~15u, c.r[v1]);
        st32(reg(c, v0), c.f[0]);
        c.f[3] = ld32(t + 144u);
        st32(t + 268u, reg(c, a2));
        c.f[2] = ld32(t + 128u);
        c.f[1] = ld32(t + 152u);
        c.f[0] = ld32(t + 136u);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32(t + 256u, c.f[2]);
        c.budget -= 35;
        st32(t + 264u, c.f[0]);
        CALL(0x00323F00u, 0x0029F514u);
        li(c, a0, t + 272u);
        c.budget -= 3;
        li(c, a1, t + 256u);
        CALL(0x00323DD0u, 0x0029F520u);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[20]));
        c.budget -= 3;
        if ((c.fcr31 & kFpuCondition) == 0) {
            li(c, a2, ld32(reg(c, s0) + 80u));
            li(c, a1, ld32(reg(c, s1) + 80u));
            c.budget -= 4;
            li(c, a0, t + 296u);
            CALL(0x001453D0u, 0x0029F53Cu);
            move(c, a0, s1);
            li(c, a1, t + 296u);
            c.budget -= 4;
            c.f[12] = c.f[21];
            CALL(0x0029F570u, 0x0029F54Cu);
        }
    }
    restore_ra(c, 48);
    c.f[21] = ld32(t + 4u);
    restore(c, s1, 32);
    c.f[20] = ld32(t);
    restore(c, s0, 16);
    c.budget -= 7;
    return leave(c, 304);
}

// FUN_0029FC50: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1520F0, 155110, 1557C0, 1F6260, 1FAB60, 28A510, 28CC50, 28E7F0, 28F340, 28FCF0, 292D80, 29A970, 29E030, 29E7C0, 29F010, 2A3200, 2A40E0, 2A4B90, 2A62C0, 2A6580, 2A72F0, 2A73E0, 2B0A40, 2B0C00, 2B0C30, 2B3C50, 2B3C70, 2B3D40, 2B4220, 2B42E0, 2B43A0, 2B4580, 2B4810, 3189D0, 323E90, 3B52A0, 3BC620; 7 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool fighter_update_0029FC50(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 432u); sp0 = reg(c, sp);
    li(c, a1, 0u + 11u);
    st64((sp0 + 160u), c.r[ra].d[0]);
    st128((sp0 + 144u) & ~15u, c.r[s8]);
    st128((sp0 + 128u) & ~15u, c.r[s7]);
    st128((sp0 + 112u) & ~15u, c.r[s6]);
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 12u), c.f[23]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    c.f[21] = ld32((reg(c, a0) + 24u));
    c.budget -= 20;
    li(c, a0, reg(c, s2) + 16224u); CALL(0x002B3C50u, 0x0029FCA0u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x002A0A04u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029FCB4u | kUnwind; return true; } goto L_0029FCB4; } }
        c.r[v0].sd[0] = sx(0x00470000u);
        c.f[0] = ld32((reg(c, v0) - 336u));
        c.budget -= 4;
        c.f[21] = fp::ee::mul(c.fcr31, c.f[21], c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0029FCB4u | kUnwind; return true; }
    } else {
        c.r[v0].sd[0] = sx(0x00470000u);
        c.f[0] = ld32((reg(c, v0) - 328u));
        c.f[21] = fp::ee::mul(c.fcr31, c.f[21], c.f[0]);
        c.budget -= 3;
    }
L_0029FCB4:;
    li(c, a0, reg(c, s2) + 16224u);
    c.budget -= 3;
    li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x0029FCC0u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x00470000u);
        c.f[0] = ld32((reg(c, v0) - 288u));
        c.f[21] = fp::ee::mul(c.fcr31, c.f[21], c.f[0]);
        c.budget -= 3;
    }
    li(c, a0, reg(c, s2) + 16224u);
    c.budget -= 3;
    c.f[12] = c.f[21]; CALL(0x002B4810u, 0x0029FCE0u);
    li(c, a0, ld32((reg(c, s2) + 448u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 5;
    VCALL(0x0029FCF4u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v1].sd[0] = sx(0x3F800000u);
        st32((sp0 + 224u), 0u);
        st32((sp0 + 236u), reg(c, v1));
        c.f[5] = ld32((reg(c, s2) + 120u));
        st32((sp0 + 252u), reg(c, v1));
        c.f[3] = ld32((reg(c, s2) + 116u));
        li(c, v1, ld32((reg(c, s2) + 80u)));
        c.f[1] = ld32((reg(c, s2) + 112u));
        st32((sp0 + 228u), 0u);
        st32((sp0 + 232u), 0u);
        ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
        st128((sp0 + 224u) & ~15u, c.r[v1]);
        c.f[4] = ld32((sp0 + 232u));
        c.f[2] = ld32((sp0 + 228u));
        c.f[0] = ld32((sp0 + 224u));
        c.f[4] = fp::ee::sub(c.fcr31, c.f[4], c.f[5]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        st32((sp0 + 248u), c.f[4]);
        st32((sp0 + 244u), c.f[2]);
        st32((sp0 + 240u), c.f[0]);
        ld128((sp0 + 240u) & ~15u, c.r[v1]);
        c.budget -= 24;
        st128((reg(c, s2) + 128u) & ~15u, c.r[v1]);
    } else {
        c.r[a1].d[0] = 0ull + 0ull;
        c.budget -= 1;
        { bool again;
        do {
            c.r[a0].d[0] = c.r[a1].d[0] & 65535ull;
            li(c, v1, reg(c, s2) + reg(c, a0));
            c.r[v0].d[0] = ld8((reg(c, v1) + 16940u));
            c.budget -= 5;
            if (c.r[v0].d[0] != 0ull) {
                li(c, v0, reg(c, v0) - 1u);
                st8((reg(c, v1) + 16940u), static_cast<std::uint8_t>(reg(c, v0)));
                c.r[v0].d[0] = ld8((reg(c, v1) + 16940u));
                c.budget -= 5;
                { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029FD18u | kUnwind; return true; } goto L_0029FD18; } }
                li(c, v1, reg(c, a0) << 3);
                c.r[v0].d[0] = c.r[a0].sd[0] < 10ll ? 1ull : 0ull;
                li(c, a0, reg(c, v1) - reg(c, a0));
                li(c, v1, reg(c, a0) << 2);
                li(c, v1, reg(c, a0) + reg(c, v1));
                li(c, v1, reg(c, v1) << 4);
                li(c, a0, reg(c, v1) + reg(c, s2));
                st16((reg(c, a0) + 7632u), static_cast<std::uint16_t>(0u));
                li(c, v1, reg(c, a0) + 7136u);
                c.budget -= 11;
                { const bool t = c.r[v0].d[0] != 0ull; st16((reg(c, a0) + 7644u), static_cast<std::uint16_t>(0u));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029FD18u | kUnwind; return true; } goto L_0029FD18; } }
                c.budget -= 2;
                { const bool t = 0ull == 0ull; st8((reg(c, v1) + 480u), static_cast<std::uint8_t>(0u));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029FD18u | kUnwind; return true; } goto L_0029FD18; } }
            }
            c.budget -= 1;
L_0029FD18:;
            li(c, v0, reg(c, a1) + 1u);
            c.r[a1].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = c.r[a1].sd[0] < 14ll ? 1ull : 0ull;
            c.budget -= 5;
            again = c.r[v0].d[0] != 0ull;
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029FD00u | kUnwind; return true; } }
        } while (again); }
        li(c, v0, 0u + 1u);
        st8((reg(c, s2) + 17081u), static_cast<std::uint8_t>(reg(c, v0)));
        li(c, a0, ld32((reg(c, s2) + 448u)));
        li(c, t9, ld32((reg(c, a0) + 16u)));
        li(c, t9, ld32((reg(c, t9) + 32u)));
        c.budget -= 7;
        VCALL(0x0029FD48u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            li(c, v0, ld32((reg(c, s2) + 80u)));
            ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
            c.budget -= 4;
            st128((reg(c, s2) + 17648u) & ~15u, c.r[v0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029FD50u | kUnwind; return true; }
        }
        c.f[20] = ld32((reg(c, s2) + 24u));
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 4;
        li(c, a1, 0u + 11u); CALL(0x002B3C50u, 0x0029FD60u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, reg(c, s2) + 16224u);
            c.budget -= 3;
            li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x002A0AE4u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029FD74u | kUnwind; return true; } goto L_0029FD74; } }
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 336u));
            c.budget -= 4;
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029FD74u | kUnwind; return true; }
        } else {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 328u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
L_0029FD74:;
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x0029FD80u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 288u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
        c.r[v0].d[0] = ld8((reg(c, s2) + 17489u));
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            c.budget -= 2;
            st8((reg(c, s2) + 17489u), static_cast<std::uint8_t>(0u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029FDDCu | kUnwind; return true; }
        } else {
            c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 17476u)));
            li(c, v0, 0u - 1u);
            c.budget -= 4;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                c.f[1] = ld32((reg(c, s2) + 17480u));
                c.f[0] = 0u;
                c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[20]);
                fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
                c.budget -= 7;
                { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s2) + 17480u), c.f[1]);
                    if (!t) {
                        st16((reg(c, s2) + 17476u), static_cast<std::uint16_t>(reg(c, v0)));
                        st32((reg(c, s2) + 17480u), c.f[0]);
                        st8((reg(c, s2) + 17488u), static_cast<std::uint8_t>(0u));
                        st8((reg(c, s2) + 17489u), static_cast<std::uint8_t>(0u));
                        c.budget -= 4;
                    }
                }
            }
        }
        c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + 17476u)));
        li(c, v1, 0u - 1u);
        c.budget -= 4;
        if (c.r[v0].d[0] != c.r[v1].d[0]) {
            c.r[v0].d[0] = ld8((reg(c, s2) + 17478u));
            c.budget -= 3;
            if (c.r[v0].d[0] == 0ull) {
                c.r[v0].d[0] = ld8((reg(c, s2) + 17488u));
                c.budget -= 3;
                if (c.r[v0].d[0] == 0ull) {
                    c.f[12] = ld32((reg(c, s2) + 17484u));
                    li(c, a0, reg(c, s2) + 15104u);
                    li(c, a1, 0u + 1u);
                    st16((reg(c, s2) + 17476u), static_cast<std::uint16_t>(reg(c, v1)));
                    st32((reg(c, s2) + 17480u), 0u);
                    st8((reg(c, s2) + 17488u), static_cast<std::uint8_t>(0u));
                    c.budget -= 8;
                    st8((reg(c, s2) + 17489u), static_cast<std::uint8_t>(0u)); CALL(0x0028F340u, 0x0029FE24u);
                }
            }
        }
        li(c, a0, reg(c, s2) + 15104u);
        c.budget -= 3;
        c.f[12] = c.f[21]; CALL(0x0028E7F0u, 0x0029FE30u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002A40E0u, 0x0029FE38u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0029E7C0u, 0x0029FE40u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002A62C0u, 0x0029FE48u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0029F010u, 0x0029FE50u);
        c.f[20] = ld32((reg(c, s2) + 20u));
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 4;
        li(c, a1, 0u + 11u); CALL(0x002B3C50u, 0x0029FE60u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, reg(c, s2) + 16224u);
            c.budget -= 3;
            li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x002A0B10u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0029FE74u | kUnwind; return true; } goto L_0029FE74; } }
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 336u));
            c.budget -= 4;
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0029FE74u | kUnwind; return true; }
        } else {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 328u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
L_0029FE74:;
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x0029FE80u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 288u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
        c.f[0] = ld32((reg(c, s2) + 16968u));
        li(c, a0, reg(c, s2) + 192u);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]);
        st32((reg(c, s2) + 3564u), 0u);
        st32((reg(c, s2) + 3560u), 0u);
        st8((reg(c, s2) + 3556u), static_cast<std::uint8_t>(0u));
        st32((reg(c, s2) + 3544u), c.f[0]);
        c.f[0] = ld32((reg(c, s2) + 16968u));
        c.f[20] = fp::ee::mul(c.fcr31, c.f[21], c.f[0]);
        st8((reg(c, s2) + 1080u), static_cast<std::uint8_t>(0u));
        c.budget -= 12;
        c.f[12] = c.f[20]; CALL(0x001FAB60u, 0x0029FEC4u);
        li(c, v0, 0u + 1u);
        st8((reg(c, s2) + 1080u), static_cast<std::uint8_t>(reg(c, v0)));
        li(c, v0, ld32((reg(c, s2) + 16624u)));
        c.budget -= 5;
        if (c.r[v0].d[0] != 0ull) {
            li(c, v0, ld32((reg(c, s2) + 924u)));
            c.r[v0].d[0] = ld16((reg(c, v0) + 16u));
            c.budget -= 4;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                li(c, a0, reg(c, s2) + 896u); CALL(0x001520F0u, 0x0029FEF0u);
                c.r[v0].sd[0] = sx(0x4F000000u);
                c.f[1] = reg(c, v0);
                fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
                c.budget -= 6;
                if ((c.fcr31 & kFpuCondition) == 0) {
                    c.f[0] = fp::cvt_w_s(c.f[0]);
                    li(c, v1, c.f[0]);
                    c.budget -= 4;
                    c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
                } else {
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                    c.r[v0].sd[0] = sx(0x80000000u);
                    c.f[0] = fp::cvt_w_s(c.f[0]);
                    li(c, v1, c.f[0]);
                    c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                    c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
                    c.budget -= 7;
                }
                c.r[v0].sd[0] = sx(0x00410000u);
                li(c, a0, ld32((reg(c, s2) + 16624u)));
                c.f[0] = ld32((reg(c, v0) - 10912u));
                c.r[a1].d[0] = c.r[v1].d[0] & 65535ull;
                li(c, v0, ld32((reg(c, s2) + 960u)));
                c.r[a2].d[0] = ld8((reg(c, v0) + 42u));
                c.budget -= 8;
                c.f[12] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]); CALL(0x003BC620u, 0x0029FF54u);
            }
        }
        c.f[2] = ld32((reg(c, s2) + 152u));
        li(c, a0, reg(c, s2) + 192u);
        c.f[1] = ld32((reg(c, s2) + 148u));
        li(c, a1, 0u + 1u);
        c.f[0] = ld32((reg(c, s2) + 144u));
        c.f[20] = c.f[2] ^ fp::kSign;
        c.f[22] = c.f[1] ^ fp::kSign;
        c.budget -= 9;
        c.f[23] = c.f[0] ^ fp::kSign; CALL(0x001557C0u, 0x0029FF78u);
        c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 3;
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x003189D0u, 0x0029FF84u);
        c.f[1] = ld32((reg(c, s0) + 48u));
        c.r[v0].sd[0] = sx(0x00510000u);
        c.f[0] = 0u;
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[23]);
        st32((reg(c, s0) + 48u), c.f[1]);
        c.f[1] = ld32((reg(c, s0) + 52u));
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[22]);
        st32((reg(c, s0) + 52u), c.f[1]);
        c.f[1] = ld32((reg(c, s0) + 56u));
        c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
        st32((reg(c, s0) + 56u), c.f[1]);
        c.f[1] = ld32((reg(c, v0) + 5904u));
        c.f[2] = ld32((reg(c, s2) + 16872u));
        c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 18;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s2) + 16872u), c.f[1]);
            if (t) {
                c.budget -= 2;
                st32((reg(c, s2) + 16872u), c.f[0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x0029FFCCu | kUnwind; return true; }
            }
        }
        c.f[2] = ld32((reg(c, s2) + 24u));
        c.f[1] = ld32((reg(c, s2) + 16876u));
        c.f[0] = 0u;
        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[2]);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 8;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s2) + 16876u), c.f[1]);
            if (t) {
                c.budget -= 2;
                st32((reg(c, s2) + 16876u), c.f[0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x0029FFECu | kUnwind; return true; }
            }
        }
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002A4B90u, 0x0029FFF4u);
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
        c.budget -= 3;
        c.f[12] = c.f[21]; CALL(0x002A3200u, 0x002A0000u);
        c.f[0] = ld32((reg(c, s2) + 16868u));
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[21]);
        st32((reg(c, s2) + 16868u), c.f[0]);
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        li(c, s0, ld32((reg(c, v0) + combate::escenario)));
        c.budget -= 7;
        if (c.r[s0].d[0] != 0ull) {
            c.r[a0].d[0] = ld16((reg(c, s0) + 448u));
            c.r[v0].sd[0] = sx(0x00490000u);
            li(c, v0, reg(c, v0) - 18416u);
            c.r[s1].d[0] = 0ull + 0ull;
            li(c, s6, sp0 + 420u);
            li(c, s7, sp0 + 424u);
            c.budget -= 6;
            li(c, s8, sp0 + 428u);
            c.budget -= 1;
            li(c, v1, reg(c, a0) << 2);
            li(c, v1, reg(c, v1) + reg(c, a0));
            li(c, v1, reg(c, v1) << 1);
            li(c, v1, reg(c, v1) + reg(c, a0));
            li(c, v1, reg(c, v1) << 4);
            li(c, s5, reg(c, v0) + reg(c, v1));
            c.budget -= 6;
            { bool again;
            do {
                c.r[a0].d[0] = ld16((reg(c, s0) + 448u));
                c.r[v0].d[0] = c.r[s1].d[0] & 65535ull;
                li(c, s3, reg(c, v0) << 6);
                c.budget -= 3;
                c.r[v1].sd[0] = sx(0x00490000u);
                c.r[v0].sd[0] = sx(0x3F800000u);
                li(c, v1, reg(c, v1) - 18416u);
                c.f[13] = reg(c, v0);
                c.f[12] = 0u;
                st32((reg(c, s8)), reg(c, v0));
                li(c, v0, reg(c, a0) << 2);
                st32((sp0 + 416u), 0u);
                li(c, v0, reg(c, v0) + reg(c, a0));
                st32((reg(c, s6)), 0u);
                li(c, v0, reg(c, v0) << 1);
                st32((reg(c, s7)), 0u);
                li(c, v0, reg(c, v0) + reg(c, a0));
                li(c, v0, reg(c, v0) << 4);
                li(c, v0, reg(c, v1) + reg(c, v0));
                li(c, v0, reg(c, s3) + reg(c, v0));
                li(c, s4, reg(c, v0) + 48u);
                ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
                st128((sp0 + 416u) & ~15u, c.r[v0]);
                c.r[v0].d[0] = ld8((reg(c, s2) + 17082u));
                c.budget -= 22;
                if (c.r[v0].d[0] != 0ull) {
                    li(c, v0, sp0 + 388u);
                    ld128((reg(c, s5)) & ~15u, c.r[v1]);
                    st32((reg(c, v0)), c.f[12]);
                    li(c, a0, sp0 + 416u);
                    li(c, v0, sp0 + 392u);
                    st32((reg(c, v0)), c.f[12]);
                    li(c, v0, sp0 + 396u);
                    st32((reg(c, v0)), c.f[13]);
                    li(c, v0, sp0 + 412u);
                    st32((sp0 + 384u), c.f[12]);
                    st32((reg(c, v0)), c.f[13]);
                    st128((sp0 + 384u) & ~15u, c.r[v1]);
                    li(c, v0, sp0 + 392u);
                    c.f[8] = ld32((reg(c, v0)));
                    c.f[7] = ld32((reg(c, s2) + 17784u));
                    c.f[5] = ld32((reg(c, s2) + 17780u));
                    c.f[3] = ld32((reg(c, s2) + 17776u));
                    c.f[4] = ld32((sp0 + 384u));
                    c.f[1] = ld32((reg(c, s6)));
                    li(c, v0, sp0 + 388u);
                    c.f[6] = ld32((reg(c, v0)));
                    c.f[2] = ld32((sp0 + 416u));
                    c.f[0] = ld32((reg(c, s7)));
                    c.f[7] = fp::ee::sub(c.fcr31, c.f[8], c.f[7]);
                    li(c, v0, sp0 + 404u);
                    c.f[5] = fp::ee::sub(c.fcr31, c.f[6], c.f[5]);
                    c.f[3] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
                    c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[5]);
                    c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
                    st32((reg(c, v0)), c.f[1]);
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[7]);
                    li(c, v0, sp0 + 408u);
                    st32((sp0 + 400u), c.f[2]);
                    st32((reg(c, v0)), c.f[0]);
                    ld128((sp0 + 400u) & ~15u, c.r[v0]);
                    c.budget -= 37;
                    st128((sp0 + 416u) & ~15u, c.r[v0]); CALL(0x00323E90u, 0x002A0BCCu);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A00B8u | kUnwind; return true; } goto L_002A00B8; } }
                }
                c.budget -= 1;
L_002A00B8:;
                li(c, v0, reg(c, s2) + reg(c, s3));
                c.f[0] = ld32((reg(c, gp) - 30556u));
                li(c, s3, reg(c, v0) + 16688u);
                c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                st32((reg(c, s8)), c.f[0]);
                li(c, t9, ld32((reg(c, v0) + 16720u)));
                li(c, t9, ld32((reg(c, t9) + 16u)));
                c.budget -= 9;
                li(c, a1, sp0 + 416u); VCALL(0x002A00DCu);
                ld128((reg(c, s4) + 48u) & ~15u, c.r[v1]);
                li(c, v0, reg(c, s1) + 1u);
                c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
                c.budget -= 6;
                again = c.r[v0].d[0] != 0ull; st128((reg(c, s3) + 48u) & ~15u, c.r[v1]);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A0050u | kUnwind; return true; } }
            } while (again); }
            c.budget -= 1;
        }
        li(c, a0, reg(c, s2) + 16224u);
        c.f[20] = ld32((reg(c, s2) + 24u));
        c.budget -= 4;
        li(c, a1, 0u + 11u); CALL(0x002B3C50u, 0x002A0108u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, reg(c, s2) + 16224u);
            c.budget -= 3;
            li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x002A0BE4u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A011Cu | kUnwind; return true; } goto L_002A011C; } }
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 336u));
            c.budget -= 4;
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A011Cu | kUnwind; return true; }
        } else {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 328u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
L_002A011C:;
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x002A0128u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 288u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
        c.r[v1].sd[0] = sx(0x3E4C0000u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
        c.f[1] = reg(c, v1);
        c.f[0] = reg(c, v0);
        c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[20]);
        fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[0]));
        c.budget -= 10;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.f[20] = c.f[0];
            c.budget -= 1;
        }
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 16u); CALL(0x002B3C50u, 0x002A0174u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            li(c, a0, reg(c, s2) + 16224u); CALL(0x002B3D40u, 0x002A0C04u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A01D8u | kUnwind; return true; } goto L_002A01D8; } }
            c.f[1] = ld32((reg(c, s2) + 17776u));
            c.r[v0].sd[0] = sx(0x3FAA0000u);
            c.r[v1].d[0] = c.r[v0].d[0] | 15729ull;
            c.f[2] = 0u;
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.f[3] = reg(c, v1);
            st32((sp0 + 364u), reg(c, v0));
            c.f[5] = ld32((reg(c, s2) + 17784u));
            c.f[4] = ld32((reg(c, s2) + 17780u));
            c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
            c.f[1] = fp::ee::sub(c.fcr31, c.f[3], c.f[1]);
            c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[20], c.f[1]);
            st32((sp0 + 352u), c.f[1]);
            c.f[1] = fp::ee::sub(c.fcr31, c.f[3], c.f[4]);
            c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[4]);
            c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[20], c.f[1]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[3], c.f[5]);
            c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[5]);
            c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[20], c.f[0]);
            st32((sp0 + 356u), c.f[1]);
            st32((sp0 + 360u), c.f[0]);
            ld128((sp0 + 352u) & ~15u, c.r[v0]);
            c.budget -= 24;
            st128((reg(c, s2) + 17776u) & ~15u, c.r[v0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A01D8u | kUnwind; return true; }
        } else {
            c.f[5] = ld32((reg(c, s2) + 17784u));
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.f[4] = ld32((reg(c, s2) + 17800u));
            st32((sp0 + 380u), reg(c, v0));
            c.f[2] = ld32((reg(c, s2) + 17780u));
            c.f[0] = ld32((reg(c, s2) + 17796u));
            c.f[3] = 0u;
            c.f[1] = ld32((reg(c, s2) + 17776u));
            c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[5]);
            c.f[4] = fp::ee::sub(c.fcr31, c.f[4], c.f[5]);
            c.f[4] = fp::ee::madd(c.fcr31, c.facc, c.f[20], c.f[4]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[2]);
            c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
            c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[20], c.f[0]);
            st32((sp0 + 372u), c.f[0]);
            c.f[0] = ld32((reg(c, s2) + 17792u));
            c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[1]);
            st32((sp0 + 376u), c.f[4]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
            c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[20], c.f[0]);
            st32((sp0 + 368u), c.f[0]);
            ld128((sp0 + 368u) & ~15u, c.r[v0]);
            st128((reg(c, s2) + 17776u) & ~15u, c.r[v0]);
            c.budget -= 23;
        }
L_002A01D8:;
        li(c, t9, ld32((reg(c, s2) + 16672u)));
        li(c, a0, reg(c, s2) + 16640u);
        li(c, t9, ld32((reg(c, t9) + 16u)));
        c.budget -= 5;
        li(c, a1, reg(c, s2) + 17776u); VCALL(0x002A01ECu);
        c.r[v1].d[0] = ld16((reg(c, s2) + 1078u));
        c.r[v0].d[0] = c.r[v1].sd[0] < 29ll ? 1ull : 0ull;
        c.budget -= 4;
        if (c.r[v0].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A0214u | kUnwind; return true; }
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
        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[v0].d[0] ^ 0ull;
        c.r[v0].d[0] = c.r[v0].d[0] < static_cast<std::uint64_t>(1ll) ? 1ull : 0ull;
        c.budget -= 5;
        if (c.r[v0].d[0] == 0ull) {
            c.f[12] = 0u;
            c.budget -= 3;
            li(c, a0, reg(c, s2) + 16224u); CALL(0x002B4580u, 0x002A0C80u);
            c.budget -= 2;
            c.r[v1].d[0] = ld16((reg(c, s2) + 1078u));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A022Cu | kUnwind; return true; }
        } else {
            c.r[v1].d[0] = ld16((reg(c, s2) + 1078u));
            c.budget -= 1;
        }
        c.r[v0].d[0] = c.r[v1].sd[0] < 29ll ? 1ull : 0ull;
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A0250u | kUnwind; return true; }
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
        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[2] = ld32((reg(c, v0) + 216u));
            c.f[3] = ld32((reg(c, s2) + 16328u));
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) + 216u));
            fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[3]));
            c.budget -= 8;
            if (!(!(c.fcr31 & kFpuCondition))) {
                c.budget -= 2;
                li(c, v1, 0u + 7u);
            } else {
                c.r[v1].sd[0] = sx(0x40E00000u);
                c.r[v0].sd[0] = sx(0x4F000000u);
                c.f[1] = reg(c, v1);
                c.f[0] = reg(c, v0);
                c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
                c.f[1] = fp::ee::div(c.fcr31, c.f[3], c.f[1]);
                fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
                c.budget -= 13;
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
            }
            c.r[s0].d[0] = c.r[v1].d[0] & 65535ull;
            c.r[v0].d[0] = c.r[s0].sd[0] < 8ll ? 1ull : 0ull;
            c.budget -= 4;
            if (c.r[v0].d[0] == 0ull) {
                c.r[s0].d[0] = 0ull + static_cast<std::uint64_t>(7ll);
                c.budget -= 1;
            }
            li(c, t9, ld32((reg(c, s2) + 12u)));
            li(c, t9, ld32((reg(c, t9) + 92u)));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x002A0308u);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                c.r[a2].d[0] = c.r[s0].d[0] & 65535ull;
                li(c, a0, reg(c, s2) + 192u);
                c.r[v0].d[0] = c.r[a2].sd[0] < 5ll ? 1ull : 0ull;
                c.budget -= 5;
                c.r[a1].d[0] = c.r[v0].d[0] ^ 1ull; CALL(0x001F6260u, 0x002A0324u);
            }
        }
        c.r[v1].d[0] = ld16((reg(c, s2) + 1078u));
        c.r[v0].d[0] = c.r[v1].sd[0] < 29ll ? 1ull : 0ull;
        c.budget -= 4;
        if (c.r[v0].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A034Cu | kUnwind; return true; }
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
        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.r[v1].d[0] = ld16((reg(c, s2) + 16818u));
            li(c, v0, 0u + 2304u);
            c.budget -= 4;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                li(c, v0, 0u + 275u);
                c.budget -= 3;
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    li(c, v0, 0u + 274u);
                    c.budget -= 3;
                    if (c.r[v1].d[0] != c.r[v0].d[0]) {
                        li(c, v0, 0u + 273u);
                        c.budget -= 3;
                        if (c.r[v1].d[0] != c.r[v0].d[0]) {
                            li(c, v0, 0u + 272u);
                            c.budget -= 3;
                            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                                li(c, v0, 0u + 271u);
                                c.budget -= 3;
                                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                                    li(c, v0, 0u + 262u);
                                    c.budget -= 3;
                                    if (c.r[v1].d[0] != c.r[v0].d[0]) {
                                        li(c, v0, 0u + 261u);
                                        c.budget -= 3;
                                        if (c.r[v1].d[0] != c.r[v0].d[0]) {
                                            li(c, v0, 0u + 260u);
                                            c.budget -= 3;
                                            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                                                li(c, v0, 0u + 259u);
                                                c.budget -= 3;
                                                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                                                    li(c, v0, 0u + 258u);
                                                    c.budget -= 3;
                                                    if (c.r[v1].d[0] != c.r[v0].d[0]) {
                                                        li(c, v0, 0u + 257u);
                                                        c.budget -= 3;
                                                        if (c.r[v1].d[0] != c.r[v0].d[0]) {
                                                            li(c, v0, 0u + 256u);
                                                            c.budget -= 3;
                                                            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                                                                c.budget -= 2;
                                                                { const bool t = 0ull == 0ull; c.r[v1].d[0] = ld16((reg(c, s2) + 1078u));  if (t) { goto L_002A048C; } }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            li(c, v1, ld32((reg(c, gp) - 28968u)));
            li(c, v0, 0u + 4u);
            c.r[v1].d[0] = ld16((reg(c, v1) + combate::camara_pelea + camara_pelea::modo));
            c.budget -= 5;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                li(c, v0, 0u + 3u);
                c.budget -= 3;
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    li(c, v0, 0u + 2u);
                    c.budget -= 3;
                    if (c.r[v1].d[0] != c.r[v0].d[0]) {
                        c.budget -= 2;
                        if (c.r[v1].d[0] != 0ull) {
                            c.budget -= 2;
                            { const bool t = 0ull == 0ull;  if (t) { goto L_002A0488; } }
                        }
                    }
                }
            }
            c.budget -= 2;
            li(c, a0, reg(c, s2) + 16224u); CALL(0x002B4220u, 0x002A0444u);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                c.f[12] = 0u;
                c.budget -= 3;
                li(c, a0, reg(c, s2) + 16224u); CALL(0x002B42E0u, 0x002A0CA4u);
                c.budget -= 2;
                if (c.budget < 0 && preempt(c)) { c.pc = 0x002A044Cu | kUnwind; return true; }
            }
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[2] = ld32((reg(c, v0) + 216u));
            c.f[1] = ld32((reg(c, s2) + 16332u));
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) + 216u));
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 8;
            { const bool t = !(c.fcr31 & kFpuCondition); c.f[3] = ld32((reg(c, s2) + 16328u));
                if (!t) {
                    fpu_compare(c, fp::key(c.f[3]) < fp::key(c.f[2]));
                    c.budget -= 3;
                    if ((c.fcr31 & kFpuCondition) == 0) {
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0029E030u, 0x002A0480u);
                    }
                }
            }
            c.f[0] = ld32((reg(c, s2) + 16328u));
            st32((reg(c, s2) + 16332u), c.f[0]);
            c.budget -= 2;
        }
L_002A0488:;
        c.r[v1].d[0] = ld16((reg(c, s2) + 1078u));
        c.budget -= 1;
L_002A048C:;
        c.r[v0].d[0] = c.r[v1].sd[0] < 29ll ? 1ull : 0ull;
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A04B0u | kUnwind; return true; }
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
        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            li(c, v0, ld32((reg(c, gp) - 28968u)));
            c.r[v0].d[0] = ld8((reg(c, v0) + combate::golpes_anulados));
            c.budget -= 4;
            if (c.r[v0].d[0] == 0ull) {
                c.budget -= 2;
                li(c, a0, reg(c, s2) + 16224u); CALL(0x002B3D40u, 0x002A04D4u);
                c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                c.budget -= 3;
                if (c.r[v0].d[0] == 0ull) {
                    c.r[v0].sd[0] = sx(0x00470000u);
                    c.f[0] = ld32((reg(c, s2) + 16328u));
                    c.f[5] = ld32((reg(c, v0) + 240u));
                    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[5]));
                    c.budget -= 6;
                    if ((c.fcr31 & kFpuCondition) == 0) {
                        c.r[a2].sd[0] = sx(0x00470000u);
                        c.r[v1].sd[0] = sx(0x00470000u);
                        c.f[3] = fp::ee::sub(c.fcr31, c.f[0], c.f[5]);
                        c.r[v0].sd[0] = sx(0x00470000u);
                        li(c, a0, reg(c, s2) + 16224u);
                        li(c, a1, 0u + 11u);
                        c.f[4] = ld32((reg(c, a2) + 248u));
                        c.f[0] = 0u;
                        c.f[2] = ld32((reg(c, v1) + 216u));
                        c.f[1] = ld32((reg(c, v0) + 256u));
                        c.f[20] = ld32((reg(c, s2) + 24u));
                        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[4]);
                        c.f[0] = fp::ee::sub(c.fcr31, c.f[2], c.f[5]);
                        c.f[2] = fp::ee::div(c.fcr31, c.f[3], c.f[0]);
                        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[4]);
                        c.budget -= 18;
                        c.f[22] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[0]); CALL(0x002B3C50u, 0x002A0540u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] == 0ull) {
                            li(c, a0, reg(c, s2) + 16224u);
                            c.budget -= 3;
                            li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x002A0CC0u);
                            c.budget -= 2;
                            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A0554u | kUnwind; return true; } goto L_002A0554; } }
                            c.r[v0].sd[0] = sx(0x00470000u);
                            c.f[0] = ld32((reg(c, v0) - 336u));
                            c.budget -= 4;
                            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A0554u | kUnwind; return true; }
                        } else {
                            c.r[v0].sd[0] = sx(0x00470000u);
                            c.f[0] = ld32((reg(c, v0) - 328u));
                            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                            c.budget -= 3;
                        }
L_002A0554:;
                        li(c, a0, reg(c, s2) + 16224u);
                        c.budget -= 3;
                        li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x002A0560u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            c.r[v0].sd[0] = sx(0x00470000u);
                            c.f[0] = ld32((reg(c, v0) - 288u));
                            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                            c.budget -= 3;
                        }
                        c.f[12] = fp::ee::mul(c.fcr31, c.f[22], c.f[20]);
                        c.budget -= 3;
                        li(c, a0, reg(c, s2) + 16224u); CALL(0x002B43A0u, 0x002A0580u);
                    }
                }
            }
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002A6580u, 0x002A0588u);
        }
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
        c.budget -= 3;
        c.r[s3].d[0] = 0ull + 0ull; CALL(0x002B0A40u, 0x002A0594u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002B0C00u, 0x002A05A4u);
            c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
            c.r[s0].d[0] = 0ull + 0ull;
            c.budget -= 2;
            { bool again;
            do {
                c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                c.budget -= 3;
                c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0028A510u, 0x002A05B8u);
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[v0].d[0] = ld16((reg(c, v0) + luchador::golpes_seguidos));
                    li(c, v0, reg(c, s3) + reg(c, v0));
                    c.r[s3].d[0] = c.r[v0].d[0] & 65535ull;
                    c.budget -= 4;
                }
                li(c, v0, reg(c, s0) + 1u);
                c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[v0].d[0] = c.r[s0].sd[0] < 16ll ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A05ACu | kUnwind; return true; } }
            } while (again); }
            c.budget -= 1;
        }
        st16((reg(c, s2) + 17636u), static_cast<std::uint16_t>(reg(c, s3)));
        c.r[a1].d[0] = ld16((reg(c, s2) + 17636u));
        c.budget -= 4;
        li(c, a0, reg(c, s2) + 16532u); CALL(0x003B52A0u, 0x002A05F8u);
        c.r[v0].sd[0] = sx(0x00470000u);
        c.r[v1].d[0] = ld16((reg(c, s2) + 16306u));
        c.r[v0].d[0] = ld16((reg(c, v0) + 320u));
        c.r[at].d[0] = c.r[v0].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
        c.budget -= 6;
        { const bool t = c.r[at].d[0] != 0ull;  if (t) { goto L_002A0CD8; } }
        st32((reg(c, s2) + 17748u), 0u);
        st32((reg(c, s2) + 17752u), 0u);
        st8((reg(c, s2) + 17756u), static_cast<std::uint8_t>(0u));
        st8((reg(c, s2) + 17757u), static_cast<std::uint8_t>(0u));
        st16((reg(c, s2) + 17758u), static_cast<std::uint16_t>(0u));
        c.budget -= 5;
L_002A0624:;
        li(c, v1, ld32((reg(c, gp) - 28968u)));
        c.budget -= 1;
L_002A0628:;
        li(c, v0, 0u + 6u);
        c.r[v1].d[0] = ld16((reg(c, v1) + 772u));
        c.budget -= 4;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            c.r[v0].d[0] = ld16((reg(c, s2) + 17758u));
            c.budget -= 3;
            if (c.r[v0].sd[0] > 0) {
                c.f[20] = ld32((reg(c, s2) + 24u));
                li(c, a0, reg(c, s2) + 16224u);
                li(c, a1, 0u + 11u);
                c.budget -= 5;
                li(c, s0, reg(c, s2) + 17684u); CALL(0x002B3C50u, 0x002A0658u);
                c.budget -= 2;
                if (c.r[v0].d[0] == 0ull) {
                    li(c, a0, reg(c, s2) + 16224u);
                    c.budget -= 3;
                    li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x002A0D64u);
                    c.budget -= 2;
                    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A066Cu | kUnwind; return true; } goto L_002A066C; } }
                    c.r[v0].sd[0] = sx(0x00470000u);
                    c.f[0] = ld32((reg(c, v0) - 336u));
                    c.budget -= 4;
                    c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x002A066Cu | kUnwind; return true; }
                } else {
                    c.r[v0].sd[0] = sx(0x00470000u);
                    c.f[0] = ld32((reg(c, v0) - 328u));
                    c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                    c.budget -= 3;
                }
L_002A066C:;
                li(c, a0, reg(c, s2) + 16224u);
                c.budget -= 3;
                li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x002A0678u);
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[v0].sd[0] = sx(0x00470000u);
                    c.f[0] = ld32((reg(c, v0) - 288u));
                    c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                    c.budget -= 3;
                }
                c.f[0] = ld32((reg(c, s0)));
                c.r[v0].sd[0] = sx(0x41200000u);
                c.f[2] = reg(c, v0);
                c.r[v1].d[0] = 0ull + 0ull;
                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
                fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[2]));
                c.budget -= 8;
                { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s0)), c.f[0]);
                    if (!t) {
                        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[2]));
                        c.budget -= 3;
                        { const bool t = (c.fcr31 & kFpuCondition) != 0; c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                            if (!t) {
                                c.r[v0].sd[0] = sx(0x41300000u);
                                c.f[1] = reg(c, v0);
                                c.budget -= 2;
                                { bool again;
                                do {
                                    c.f[0] = ld32((reg(c, s0)));
                                    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                                    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[2]));
                                    st32((reg(c, s0)), c.f[0]);
                                    c.budget -= 7;
                                    again = !(c.fcr31 & kFpuCondition);
                                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A06C0u | kUnwind; return true; } }
                                } while (again); }
                                c.budget -= 1;
                            }
                        }
                    }
                }
                c.budget -= 2;
                if (c.r[v1].d[0] != 0ull) {
                    li(c, a0, reg(c, s2) + 192u);
                    c.budget -= 3;
                    li(c, a1, 0u + 1u); CALL(0x001557C0u, 0x002A06F4u);
                    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
                    st32((sp0 + 336u), 0u);
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    st32((sp0 + 340u), 0u);
                    st32((sp0 + 348u), reg(c, v0));
                    li(c, a2, sp0 + 336u);
                    li(c, v0, ld32((reg(c, gp) - 28968u)));
                    li(c, a3, 0u + 31u);
                    st32((sp0 + 344u), 0u);
                    li(c, a0, ld32((reg(c, v0) + 1976u)));
                    c.budget -= 12;
                    c.r[t0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0028FCF0u, 0x002A0724u);
                }
            }
        }
        c.r[v0].d[0] = ld8((reg(c, s2) + 16984u));
        li(c, s0, ld32((reg(c, s2) + 96u)));
        c.budget -= 4;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[v1].d[0] = 0ull + 0ull;
            if (!t) {
                c.budget -= 2;
                if (c.r[s0].d[0] != 0ull) {
                    c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                    c.budget -= 1;
                }
            }
        }
        c.budget -= 2;
        if (c.r[v1].d[0] != 0ull) {
            li(c, a0, reg(c, s2) + 192u);
            c.budget -= 3;
            li(c, a1, 0u + 1u); CALL(0x00155110u, 0x002A0D88u);
            li(c, t9, ld32((reg(c, s0) + 12u)));
            li(c, a0, sp0 + 256u);
            li(c, t9, ld32((reg(c, t9) + 64u)));
            c.budget -= 5;
            c.r[a1].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x002A0D9Cu);
            li(c, v0, sp0 + 256u);
            ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
            c.budget -= 4;
            st128((reg(c, s2) + 1840u) & ~15u, c.r[v0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A0754u | kUnwind; return true; }
        } else {
            li(c, a0, reg(c, s2) + 192u);
            c.budget -= 3;
            c.r[a1].d[0] = 0ull + 0ull; CALL(0x00155110u, 0x002A0754u);
        }
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 176u), 0u);
        st32((sp0 + 188u), reg(c, v0));
        c.f[5] = ld32((reg(c, s2) + 120u));
        st32((sp0 + 204u), reg(c, v0));
        c.f[3] = ld32((reg(c, s2) + 116u));
        li(c, v0, ld32((reg(c, s2) + 80u)));
        c.f[1] = ld32((reg(c, s2) + 112u));
        st32((sp0 + 180u), 0u);
        li(c, a0, reg(c, s2) + 192u);
        st32((sp0 + 184u), 0u);
        ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
        st128((sp0 + 176u) & ~15u, c.r[v0]);
        c.f[4] = ld32((sp0 + 184u));
        c.f[2] = ld32((sp0 + 180u));
        c.f[0] = ld32((sp0 + 176u));
        c.f[4] = fp::ee::sub(c.fcr31, c.f[4], c.f[5]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        st32((sp0 + 200u), c.f[4]);
        st32((sp0 + 196u), c.f[2]);
        st32((sp0 + 192u), c.f[0]);
        ld128((sp0 + 192u) & ~15u, c.r[v0]);
        c.budget -= 25;
        st128((reg(c, s2) + 128u) & ~15u, c.r[v0]); CALL(0x0028CC50u, 0x002A07B8u);
        st8((reg(c, s2) + 16989u), static_cast<std::uint8_t>(reg(c, v0)));
        c.budget -= 3;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x0029A970u, 0x002A07C4u);
        c.r[v0].sd[0] = sx(0x00510000u);
        c.f[12] = ld32((reg(c, v0) + 5904u));
        c.budget -= 4;
        li(c, a0, reg(c, s2) + 16224u); CALL(0x002B3C70u, 0x002A07D4u);
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        c.r[v0].d[0] = ld8((reg(c, v0) + combate::control_bloqueado));
        c.budget -= 4;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_002A0948; } }
        li(c, v1, ld32((reg(c, s2) + 16620u)));
        c.budget -= 3;
        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_002A0948; } }
        c.r[v0].d[0] = ld8((reg(c, v1) + 65u));
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A082Cu | kUnwind; return true; }
        } else {
            c.r[v0].d[0] = ld8((reg(c, v1) + 66u));
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                c.r[v0].d[0] = 0ull + 0ull;
                if (c.budget < 0 && preempt(c)) { c.pc = 0x002A082Cu | kUnwind; return true; }
            } else {
                c.r[v0].d[0] = ld8((reg(c, v1) + 67u));
                c.budget -= 3;
                if (c.r[v0].d[0] != 0ull) {
                    c.budget -= 2;
                    c.r[v0].d[0] = 0ull + 0ull;
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x002A082Cu | kUnwind; return true; }
                } else {
                    c.r[v0].d[0] = ld8((reg(c, v1) + 68u));
                    c.budget -= 3;
                    if (c.r[v0].d[0] != 0ull) {
                        c.budget -= 2;
                        c.r[v0].d[0] = 0ull + 0ull;
                    } else {
                        c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                        c.budget -= 1;
                    }
                }
            }
        }
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_002A0948; } }
        c.f[20] = ld32((reg(c, s2) + 16316u));
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[20]) < fp::key(c.f[0]));
        c.budget -= 7;
        { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_002A0DC4; } }
L_002A0850:;
        c.f[1] = ld32((reg(c, s2) + 16316u));
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 6;
        { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_002A0948; } }
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 13u); CALL(0x002B3C50u, 0x002A0874u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.f[22] = ld32((reg(c, s2) + 24u));
            li(c, a0, reg(c, s2) + 16224u);
            c.budget -= 4;
            li(c, a1, 0u + 11u); CALL(0x002B3C50u, 0x002A088Cu);
            c.budget -= 2;
            if (c.r[v0].d[0] == 0ull) {
                li(c, a0, reg(c, s2) + 16224u);
                c.budget -= 3;
                li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x002A0EACu);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A08A0u | kUnwind; return true; } goto L_002A08A0; } }
                c.r[v0].sd[0] = sx(0x00470000u);
                c.f[0] = ld32((reg(c, v0) - 336u));
                c.budget -= 4;
                c.f[22] = fp::ee::mul(c.fcr31, c.f[22], c.f[0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x002A08A0u | kUnwind; return true; }
            } else {
                c.r[v0].sd[0] = sx(0x00470000u);
                c.f[0] = ld32((reg(c, v0) - 328u));
                c.f[22] = fp::ee::mul(c.fcr31, c.f[22], c.f[0]);
                c.budget -= 3;
            }
L_002A08A0:;
            li(c, a0, reg(c, s2) + 16224u);
            c.budget -= 3;
            li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x002A08ACu);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                c.r[v0].sd[0] = sx(0x00470000u);
                c.f[0] = ld32((reg(c, v0) - 288u));
                c.f[22] = fp::ee::mul(c.fcr31, c.f[22], c.f[0]);
                c.budget -= 3;
            }
            c.r[v0].sd[0] = sx(0x00470000u);
            c.r[v1].sd[0] = sx(0x42700000u);
            c.f[2] = ld32((reg(c, v0) - 312u));
            c.f[1] = 0u;
            c.f[3] = reg(c, v1);
            c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
            c.r[v1].sd[0] = sx(0x43480000u);
            c.f[0] = reg(c, v1);
            c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[3]);
            c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[22]);
            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
            c.budget -= 14;
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[1] = c.f[0];
                c.budget -= 1;
            }
            st32((reg(c, s2) + 16316u), c.f[1]);
            c.budget -= 1;
        }
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 14u); CALL(0x002B3C50u, 0x002A090Cu);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_002A0EC4; } }
L_002A0914:;
        c.f[1] = ld32((reg(c, s2) + 16312u));
        c.f[0] = ld32((reg(c, s2) + 16316u));
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
        c.budget -= 5;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.r[v0].sd[0] = sx(0x43480000u);
            c.f[0] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
            c.budget -= 6;
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[1] = c.f[0];
                c.budget -= 1;
            }
            st32((reg(c, s2) + 16316u), c.f[1]);
            c.budget -= 1;
        }
L_002A0948:;
        li(c, t9, ld32((reg(c, s2) + 12u)));
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
        li(c, t9, ld32((reg(c, t9) + 388u)));
        c.budget -= 5;
        c.f[12] = c.f[21]; VCALL(0x002A095Cu);
        li(c, a0, ld32((reg(c, s2) + 96u)));
        c.budget -= 3;
        { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_002A0F70; } }
        c.budget -= 2;
        CALL(0x002B0C30u, 0x002A0970u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_002A0F70; } }
        c.r[v1].d[0] = ld8((reg(c, v0) + 17120u));
        c.budget -= 3;
        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_002A0F70; } }
        li(c, v1, 0u + 1u);
        c.budget -= 3;
        { const bool t = 0ull == 0ull; st8((reg(c, s2) + 16985u), static_cast<std::uint8_t>(reg(c, v1)));  if (t) { goto L_002A0F70; } }
L_002A0994:;
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[21]);
        c.budget -= 3;
        { const bool t = 0ull == 0ull; st32((reg(c, s2) + 17632u), c.f[0]);  if (t) { goto L_002A09A4; } }
L_002A09A0:;
        st32((reg(c, s2) + 17632u), 0u);
        c.budget -= 1;
L_002A09A4:;
        li(c, v1, ld32((reg(c, s2) + 16992u)));
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.f[1] = ld32((reg(c, s2) + 16872u));
            c.r[v1].sd[0] = sx(0x42700000u);
            c.f[0] = reg(c, v1);
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 7;
            if (!(!(c.fcr31 & kFpuCondition))) {
                st32((reg(c, s2) + 16872u), c.f[0]);
                c.budget -= 1;
            }
        }
        li(c, v1, ld32((reg(c, s2) + 16992u)));
        c.budget -= 3;
        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_002A0F84; } }
        c.r[v1].d[0] = ld16((reg(c, s2) + 16996u));
        c.r[at].d[0] = c.r[v1].sd[0] < 4ll ? 1ull : 0ull;
        c.budget -= 4;
        { const bool t = c.r[at].d[0] != 0ull;  if (t) { goto L_002A0F84; } }
        st16((reg(c, s2) + 164u), static_cast<std::uint16_t>(0u));
        c.budget -= 3;
        c.r[ra].d[0] = ld64((sp0 + 160u));
        c.f[23] = ld32((sp0 + 12u));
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 432u);  c.pc = to; return true; }
L_002A0CD8:;
        c.r[v0].sd[0] = sx(0x3F800000u);
        li(c, a0, reg(c, s2) + 16224u);
        c.f[20] = reg(c, v0);
        c.budget -= 5;
        li(c, a1, 0u + 7u); CALL(0x002B3C50u, 0x002A0CECu);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 296u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
        c.f[13] = c.f[20];
        li(c, a0, reg(c, s2) + 17744u);
        c.budget -= 4;
        c.f[12] = c.f[21]; CALL(0x00292D80u, 0x002A0D10u);
        li(c, v1, 0u + 2u);
        c.budget -= 3;
        if (c.r[v0].d[0] != c.r[v1].d[0]) {
            li(c, v1, 0u + 1u);
            c.budget -= 3;
            if (c.r[v0].d[0] != c.r[v1].d[0]) {
                c.budget -= 2;
                { const bool t = 0ull == 0ull; li(c, v1, ld32((reg(c, gp) - 28968u)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A0628u | kUnwind; return true; } goto L_002A0628; } }
            }
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 49u); CALL(0x002A73E0u, 0x002A0D3Cu);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A0624u | kUnwind; return true; } goto L_002A0624; } }
        }
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
        c.budget -= 3;
        li(c, a1, 0u + 49u); CALL(0x002A72F0u, 0x002A0D50u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A0624u | kUnwind; return true; } goto L_002A0624; } }
L_002A0DC4:;
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 12u); CALL(0x002B3C50u, 0x002A0DD0u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A0850u | kUnwind; return true; } goto L_002A0850; } }
        c.f[22] = ld32((reg(c, s2) + 24u));
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 4;
        li(c, a1, 0u + 11u); CALL(0x002B3C50u, 0x002A0DE8u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, reg(c, s2) + 16224u);
            c.budget -= 3;
            li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x002A0E88u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A0DFCu | kUnwind; return true; } goto L_002A0DFC; } }
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 336u));
            c.budget -= 4;
            c.f[22] = fp::ee::mul(c.fcr31, c.f[22], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A0DFCu | kUnwind; return true; }
        } else {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 328u));
            c.f[22] = fp::ee::mul(c.fcr31, c.f[22], c.f[0]);
            c.budget -= 3;
        }
L_002A0DFC:;
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x002A0E08u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 288u));
            c.f[22] = fp::ee::mul(c.fcr31, c.f[22], c.f[0]);
            c.budget -= 3;
        }
        c.r[v0].sd[0] = sx(0x00470000u);
        c.r[v1].sd[0] = sx(0x42700000u);
        c.f[2] = ld32((reg(c, v0) - 320u));
        c.f[1] = 0u;
        c.f[3] = reg(c, v1);
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
        c.r[v1].sd[0] = sx(0x3F800000u);
        c.f[0] = reg(c, v1);
        c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[3]);
        c.f[1] = fp::ee::msub(c.fcr31, c.facc, c.f[1], c.f[22]);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 14;
        if (!(!(c.fcr31 & kFpuCondition))) {
            c.f[1] = c.f[0];
            c.budget -= 1;
        }
        c.r[v0].sd[0] = sx(0x43480000u);
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 6;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.f[1] = c.f[0];
            c.budget -= 1;
        }
        c.budget -= 2;
        { const bool t = 0ull == 0ull; st32((reg(c, s2) + 16316u), c.f[1]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A0850u | kUnwind; return true; } goto L_002A0850; } }
L_002A0EC4:;
        c.f[22] = ld32((reg(c, s2) + 24u));
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 4;
        li(c, a1, 0u + 11u); CALL(0x002B3C50u, 0x002A0ED4u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, reg(c, s2) + 16224u);
            c.budget -= 3;
            li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x002A0F58u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A0EE8u | kUnwind; return true; } goto L_002A0EE8; } }
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 336u));
            c.budget -= 4;
            c.f[22] = fp::ee::mul(c.fcr31, c.f[22], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A0EE8u | kUnwind; return true; }
        } else {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 328u));
            c.f[22] = fp::ee::mul(c.fcr31, c.f[22], c.f[0]);
            c.budget -= 3;
        }
L_002A0EE8:;
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x002A0EF4u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 288u));
            c.f[22] = fp::ee::mul(c.fcr31, c.f[22], c.f[0]);
            c.budget -= 3;
        }
        c.r[v0].sd[0] = sx(0x00470000u);
        c.r[v1].sd[0] = sx(0x42700000u);
        c.f[2] = ld32((reg(c, v0) - 304u));
        c.f[1] = 0u;
        c.f[3] = reg(c, v1);
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
        c.r[v1].sd[0] = sx(0x43480000u);
        c.f[0] = reg(c, v1);
        c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[3]);
        c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[22]);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 14;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.f[1] = c.f[0];
            c.budget -= 1;
        }
        c.budget -= 2;
        { const bool t = 0ull == 0ull; st32((reg(c, s2) + 16316u), c.f[1]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A0914u | kUnwind; return true; } goto L_002A0914; } }
L_002A0F70:;
        c.r[v1].d[0] = ld16((reg(c, s2) + 17630u));
        c.budget -= 3;
        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A09A0u | kUnwind; return true; } goto L_002A09A0; } }
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.f[0] = ld32((reg(c, s2) + 17632u));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A0994u | kUnwind; return true; } goto L_002A0994; } }
    }
L_002A0F84:;
    c.r[ra].d[0] = ld64((sp0 + 160u));
    c.budget -= 1;
    c.f[23] = ld32((sp0 + 12u));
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 432u);  c.pc = to; return true; }
}

// FUN_002A0FD0: llama FUN_00322CE0(sp+176) y luego copia 64 bytes de *(a0+80) a sp+176. Con x = u16(a0+1078) (con signo): si x < 29 llama dos veces FUN_00322CE0(sp+112) y pone
// en sp+112 los floats 0x3FCCCCCD (+0 y +40) y 1.0 (+20); si x >= 29 llama dos veces FUN_00322CE0(sp+48) y pone en sp+48 los floats
// 0x3F333333 (+0 y +40) y 1.0 (+20). En ambos casos llama FUN_001063A0(sp+176, sp+176, esa area). Despues resta 1.0 al float de sp+228,
// llama FUN_002A1750(a0, sp+176, 16, 0) y, si devuelve r != 0, *(*(r+144)+100)(r, sp+176); por ultimo llama FUN_00299570(a0).
// (x se compara tambien con 38 pero ambas ramas >= 29 hacen lo mismo). Evidencia: traduccion. Confianza: baja.
bool object_build_scaled_table_and_dispatch(Cpu &c, std::uint32_t depth) {
    enter(c, 240, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    li(c, s1, ld32(reg(c, a0) + 80u));
    move(c, s0, a0);
    c.budget -= 8;
    li(c, a0, t + 176u);
    CALL(0x00322CE0u, 0x002A0FF0u);
    for (std::uint32_t i = 0; i < 4; ++i) {
        ld128((reg(c, s1) + 16u * i) & ~15u, c.r[v0]);
        st128((t + 176u + 16u * i) & ~15u, c.r[v0]);
    }
    c.r[v1].d[0] = ld16(reg(c, s0) + 1078u);
    c.r[v0].d[0] = c.r[v1].sd[0] < 29ll ? 1ull : 0ull;
    c.budget -= 13;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, v0, 0u);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x002A103Cu | kUnwind;
            return true;
        }
    } else {
        c.r[at].d[0] = c.r[v1].sd[0] < 38ll ? 1ull : 0ull;
        c.budget -= 3;
        if (c.r[at].d[0] == 0ull) {
            li(c, v0, 2u);
            c.budget -= 1;
        } else {
            c.budget -= 2;
            li(c, v0, 1u);
        }
    }
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        li(c, a0, t + 112u);
        CALL(0x00322CE0u, 0x002A1050u);
        c.budget -= 2;
        li(c, a0, t + 112u);
        CALL(0x00322CE0u, 0x002A1058u);
        li(c, v0, 0x3F800000u);
        li(c, a0, t + 176u);
        li(c, v1, 0x3FCC0000u);
        st32(t + 132u, reg(c, v0));
        c.r[v0].d[0] = c.r[v1].d[0] | 52429ull;
        move(c, a1, a0);
        st32(t + 112u, reg(c, v0));
        li(c, a2, t + 112u);
        c.budget -= 10;
        st32(t + 152u, reg(c, v0));
        CALL(0x001063A0u, 0x002A1080u);
        c.budget -= 2;
        c.f[1] = ld32(t + 228u);
    } else {
        c.budget -= 2;
        li(c, a0, t + 48u);
        CALL(0x00322CE0u, 0x002A1090u);
        c.budget -= 2;
        li(c, a0, t + 48u);
        CALL(0x00322CE0u, 0x002A1098u);
        li(c, v0, 0x3F800000u);
        li(c, a0, t + 176u);
        li(c, v1, 0x3F330000u);
        st32(t + 68u, reg(c, v0));
        c.r[v0].d[0] = c.r[v1].d[0] | 13107ull;
        move(c, a1, a0);
        st32(t + 48u, reg(c, v0));
        li(c, a2, t + 48u);
        c.budget -= 10;
        st32(t + 88u, reg(c, v0));
        CALL(0x001063A0u, 0x002A10C0u);
        c.f[1] = ld32(t + 228u);
        c.budget -= 1;
    }
    li(c, v0, 0xBF800000u);
    c.f[0] = reg(c, v0);
    move(c, a0, s0);
    li(c, a1, t + 176u);
    li(c, a2, 16u);
    li(c, a3, 0u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 9;
    st32(t + 228u, c.f[0]);
    CALL(0x002A1750u, 0x002A10E8u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        li(c, t9, ld32(reg(c, v0) + 144u));
        move(c, a0, v0);
        li(c, t9, ld32(reg(c, t9) + 100u));
        c.budget -= 5;
        li(c, a1, t + 176u);
        if (!jalv(c, 0x002A1104u, depth)) return true;
    }
    c.budget -= 2;
    move(c, a0, s0);
    CALL(0x00299570u, 0x002A110Cu);
    c.budget -= 2;
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 4;
    return leave(c, 240);
}

// FUN_002A1130: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137DB0, 1557C0, 160E00, 1F6460, 1F69C0, 1F9F90, 28FCF0, 290440, 322740, 322CE0; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_002A1130(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 496u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a1) + 6u)));
    st64((sp0 + 64u), c.r[ra].d[0]);
    c.f[1] = ld32((reg(c, a1) + 12u));
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.f[0] = ld32((reg(c, a1) + 8u));
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull;
    st32((sp0 + 492u), reg(c, v0));
    st32((sp0 + 488u), c.f[1]);
    li(c, a0, reg(c, s1) + 192u);
    c.f[1] = reg(c, v1);
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    st32((sp0 + 480u), c.f[0]);
    c.f[0] = fp::cvt_s_w(c.f[1]);
    c.budget -= 22;
    st32((sp0 + 484u), c.f[0]); CALL(0x001557C0u, 0x002A1188u);
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    li(c, a0, reg(c, s1) + 192u);
    c.budget -= 4;
    c.r[s2].d[0] = c.r[v0].d[0] + 0ull; CALL(0x001F6460u, 0x002A1198u);
    c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 80u); CALL(0x00137DB0u, 0x002A11A4u);
    li(c, a0, sp0 + 80u);
    c.budget -= 3;
    li(c, a1, sp0 + 480u); CALL(0x00160E00u, 0x002A11B0u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 288u); CALL(0x00137CA0u, 0x002A11BCu);
    c.r[a2].d[0] = c.r[s3].d[0] + 0ull;
    li(c, a0, sp0 + 144u);
    c.budget -= 4;
    li(c, a1, sp0 + 288u); CALL(0x00322740u, 0x002A11CCu);
    c.budget -= 2;
    li(c, a0, sp0 + 352u); CALL(0x00322CE0u, 0x002A11D4u);
    li(c, v0, sp0 + 144u);
    li(c, a1, sp0 + 352u);
    ld128((reg(c, v0)) & ~15u, c.r[t0]);
    li(c, a2, reg(c, s2) + 64u);
    ld128((reg(c, v0) + 16u) & ~15u, c.r[a3]);
    li(c, a0, sp0 + 208u);
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a1)) & ~15u, c.r[t0]);
    st128((reg(c, a1) + 16u) & ~15u, c.r[a3]);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
    c.budget -= 13;
    st128((reg(c, a1) + 48u) & ~15u, c.r[v0]); CALL(0x00322740u, 0x002A1208u);
    c.budget -= 2;
    li(c, a0, sp0 + 416u); CALL(0x00322CE0u, 0x002A1210u);
    li(c, v0, sp0 + 208u);
    c.r[a0].d[0] = ld16((reg(c, s0) + 4u));
    ld128((reg(c, v0)) & ~15u, c.r[a2]);
    li(c, a3, sp0 + 416u);
    ld128((reg(c, v0) + 16u) & ~15u, c.r[a1]);
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a3)) & ~15u, c.r[a2]);
    st128((reg(c, a3) + 16u) & ~15u, c.r[a1]);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, a3) + 32u) & ~15u, c.r[v1]);
    c.budget -= 12;
    st128((reg(c, a3) + 48u) & ~15u, c.r[v0]); CALL(0x00290440u, 0x002A1240u);
    c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[s0].sd[0] < 48ll ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x3F800000u);
        ld128((sp0 + 464u) & ~15u, c.r[v1]);
        st32((sp0 + 284u), reg(c, v0));
        c.r[a3].d[0] = c.r[s0].d[0] & 65535ull;
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        c.r[a1].d[0] = 0ull + 0ull;
        st32((sp0 + 272u), 0u);
        li(c, a2, sp0 + 272u);
        st32((sp0 + 276u), 0u);
        st32((sp0 + 280u), 0u);
        st128((sp0 + 272u) & ~15u, c.r[v1]);
        li(c, a0, ld32((reg(c, v0) + 1976u)));
        c.budget -= 14;
        c.r[t0].d[0] = 0ull + 0ull; CALL(0x0028FCF0u, 0x002A12DCu);
        c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 3;
        { const bool t = c.r[s2].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A129Cu | kUnwind; return true; } goto L_002A129C; } }
        li(c, a0, reg(c, s1) + 192u);
        c.r[a2].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 4;
        c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x001F9F90u, 0x002A12F8u);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002A129Cu | kUnwind; return true; }
    } else {
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        c.r[a1].d[0] = c.r[s0].d[0] & 65535ull;
        li(c, a0, reg(c, s1) + 192u);
        c.r[a2].d[0] = 0ull + 0ull;
        li(c, a3, ld32((reg(c, v0) + 120u)));
        c.budget -= 7;
        c.r[t0].d[0] = 0ull + 0ull; CALL(0x001F69C0u, 0x002A126Cu);
        c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 3;
        if (c.r[s2].d[0] != 0ull) {
            li(c, t9, ld32((reg(c, s2) + 144u)));
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            li(c, t9, ld32((reg(c, t9) + 100u)));
            c.budget -= 5;
            li(c, a1, sp0 + 416u); VCALL(0x002A128Cu);
            li(c, a0, reg(c, s1) + 192u);
            c.r[a2].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 4;
            c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x001F9F90u, 0x002A129Cu);
        }
    }
L_002A129C:;
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s2].d[0] + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 496u);  c.pc = to; return true; }
}

// ---- bloque 42 ---------------------------------------------------------------------------------------------------------

// FUN_002A1320(a0, a1, a2): FUN_001557C0(a0+192, a2) (resultado e); guarda en la pila *(a1+8) en sp+336, (float)(int16)u16(a1+6) en sp+340, *(a1+12) en sp+344 y 1.0 en sp+348, y k = FUN_00290440(u16(a1+4)) & 0xFFFF. Si k < 48: r = FUN_0028FCF0(*(*(gp-28968)+1976), e, sp+336, k, 0) y,
// si r != 0, call_member_method52_001F9F90(a0+192, r, k). Si k >= 48: r = FUN_001F69C0(a0+192, k, e, *(*(gp-28968)+120), 0); si r != 0: m = FUN_001F6460(a0+192, a2), FUN_00137DB0(sp+80), q = FUN_00160E00(sp+80, sp+336), FUN_00137CA0(sp+208, q), FUN_00322740(sp+144, sp+208, m),
// FUN_00322CE0(sp+272), copia 64 bytes de sp+144 a sp+272, llama *(*(r+144)+100)(r) y call_member_method52_001F9F90(a0+192, r, k). Devuelve r. Evidencia: traduccion. Confianza: baja.
bool object_create_entry_by_kind(Cpu &c, std::uint32_t depth) {
    enter(c, 352, 64);
    save(c, s3, 48);
    save(c, s2, 32);
    move(c, s3, a2);
    save(c, s1, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a1);
    move(c, s0, a0);
    move(c, a1, s3);
    c.budget -= 12;
    li(c, a0, reg(c, s0) + 192u);
    CALL(0x001557C0u, 0x002A1350u);
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16(reg(c, s1) + 6u));
    c.f[0] = ld32(reg(c, s1) + 8u);
    c.f[2] = ld32(reg(c, s1) + 12u);
    move(c, s2, v0);
    li(c, v0, 0x3F800000u);
    c.r[a0].d[0] = ld16(reg(c, s1) + 4u);
    st32(t + 348u, reg(c, v0));
    c.f[1] = c.r[v1].w[0];
    st32(t + 336u, c.f[0]);
    c.f[0] = fp::cvt_s_w(c.f[1]);
    st32(t + 344u, c.f[2]);
    c.budget -= 14;
    st32(t + 340u, c.f[0]);
    CALL(0x00290440u, 0x002A1388u);
    c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[at].d[0] = c.r[s1].sd[0] < 48ll ? 1ull : 0ull;
    c.budget -= 4;
    bool tail = false;
    if (c.r[at].d[0] != 0ull) {
        li(c, v0, ld32(reg(c, gp) - 28968u));
        move(c, a1, s2);
        c.r[a3].d[0] = c.r[s1].d[0] & 65535ull;
        li(c, a2, t + 336u);
        li(c, a0, ld32(reg(c, v0) + 1976u));
        c.budget -= 7;
        li(c, t0, 0u);
        CALL(0x0028FCF0u, 0x002A13B4u);
        move(c, s2, v0);
        c.budget -= 3;
        if (c.r[s2].d[0] == 0ull) {
            tail = true;
        } else {
            li(c, a0, reg(c, s0) + 192u);
            move(c, a2, s1);
            c.budget -= 4;
            move(c, a1, s2);
            CALL(0x001F9F90u, 0x002A13D0u);
            c.budget -= 2;
            move(c, v0, s2);
        }
    } else {
        li(c, v0, ld32(reg(c, gp) - 28968u));
        move(c, a2, s2);
        c.r[a1].d[0] = c.r[s1].d[0] & 65535ull;
        li(c, a0, reg(c, s0) + 192u);
        li(c, a3, ld32(reg(c, v0) + 120u));
        c.budget -= 7;
        li(c, t0, 0u);
        CALL(0x001F69C0u, 0x002A13F4u);
        move(c, s2, v0);
        c.budget -= 3;
        if (c.r[s2].d[0] == 0ull) {
            tail = true;
        } else {
            move(c, a1, s3);
            c.budget -= 3;
            li(c, a0, reg(c, s0) + 192u);
            CALL(0x001F6460u, 0x002A140Cu);
            move(c, s3, v0);
            c.budget -= 3;
            li(c, a0, t + 80u);
            CALL(0x00137DB0u, 0x002A1418u);
            li(c, a0, t + 80u);
            c.budget -= 3;
            li(c, a1, t + 336u);
            CALL(0x00160E00u, 0x002A1424u);
            move(c, a1, v0);
            c.budget -= 3;
            li(c, a0, t + 208u);
            CALL(0x00137CA0u, 0x002A1430u);
            move(c, a2, s3);
            li(c, a0, t + 144u);
            c.budget -= 4;
            li(c, a1, t + 208u);
            CALL(0x00322740u, 0x002A1440u);
            c.budget -= 2;
            li(c, a0, t + 272u);
            CALL(0x00322CE0u, 0x002A1448u);
            li(c, v0, t + 144u);
            li(c, a1, t + 272u);
            ld128(reg(c, v0) & ~15u, c.r[a3]);
            ld128((reg(c, v0) + 16u) & ~15u, c.r[a2]);
            ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
            st128(reg(c, a1) & ~15u, c.r[a3]);
            st128((reg(c, a1) + 16u) & ~15u, c.r[a2]);
            ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
            st128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
            st128((reg(c, a1) + 48u) & ~15u, c.r[v0]);
            li(c, t9, ld32(reg(c, s2) + 144u));
            li(c, t9, ld32(reg(c, t9) + 100u));
            c.budget -= 14;
            move(c, a0, s2);
            if (!jalv(c, 0x002A1480u, depth)) return true;
            li(c, a0, reg(c, s0) + 192u);
            move(c, a2, s1);
            c.budget -= 4;
            move(c, a1, s2);
            CALL(0x001F9F90u, 0x002A1490u);
            tail = true;
        }
    }
    if (tail) {
        move(c, v0, s2);
        c.budget -= 1;
    }
    restore_ra(c, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 7;
    return leave(c, 352);
}

// FUN_002A14D0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1063A0, 137CA0, 137DB0, 145610, 155F00, 19EE40, 2B0BE0, 322CE0, 323E30; 3 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_002A14D0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 416u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    c.r[v1].d[0] = ld8((reg(c, v1) + combate::sin_entrada));
    c.budget -= 10;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            CALL(0x002B0BE0u, 0x002A1500u);
            li(c, a0, ld32((reg(c, gp) - 28968u)));
            c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
            li(c, v1, reg(c, v0) << 2);
            c.r[v0].d[0] = ld8((reg(c, s1) + 17408u));
            li(c, v1, reg(c, v1) + reg(c, a0));
            c.budget -= 7;
            { const bool t = c.r[v0].d[0] == 0ull; li(c, s0, ld32((reg(c, v1) + 140u)));
                if (t) {
                    li(c, t9, ld32((reg(c, s0) + 144u)));
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                    li(c, t9, ld32((reg(c, t9) + 76u)));
                    c.budget -= 5;
                    li(c, a1, 0u + 1u); VCALL(0x002A170Cu);
                    c.budget -= 2;
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x002A16F0u | kUnwind; return true; }
                } else {
                    c.budget -= 2;
                    li(c, a0, sp0 + 352u); CALL(0x00322CE0u, 0x002A1524u);
                    c.budget -= 2;
                    li(c, a0, sp0 + 352u); CALL(0x00322CE0u, 0x002A152Cu);
                    c.r[v0].sd[0] = sx(0xBF800000u);
                    st32((sp0 + 224u), 0u);
                    st32((sp0 + 340u), reg(c, v0));
                    li(c, a0, sp0 + 352u);
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    st32((sp0 + 228u), 0u);
                    st32((sp0 + 348u), reg(c, v0));
                    li(c, a1, sp0 + 224u);
                    st32((sp0 + 236u), reg(c, v0));
                    li(c, a2, reg(c, s1) + 17392u);
                    ld128((sp0 + 400u) & ~15u, c.r[v0]);
                    li(c, a3, sp0 + 336u);
                    st32((sp0 + 232u), 0u);
                    st32((sp0 + 336u), 0u);
                    st32((sp0 + 344u), 0u);
                    c.budget -= 17;
                    st128((sp0 + 224u) & ~15u, c.r[v0]); CALL(0x00145610u, 0x002A1570u);
                    c.budget -= 2;
                    li(c, a0, sp0 + 80u); CALL(0x00137DB0u, 0x002A1578u);
                    li(c, a0, sp0 + 80u);
                    c.budget -= 3;
                    li(c, a1, reg(c, gp) - 30560u); CALL(0x0019EE40u, 0x002A1584u);
                    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
                    c.budget -= 3;
                    li(c, a0, sp0 + 272u); CALL(0x00137CA0u, 0x002A1590u);
                    li(c, a0, sp0 + 352u);
                    li(c, a2, sp0 + 272u);
                    c.budget -= 4;
                    c.r[a1].d[0] = c.r[a0].d[0] + 0ull; CALL(0x001063A0u, 0x002A15A0u);
                    li(c, a0, reg(c, s1) + 192u);
                    c.budget -= 3;
                    li(c, a1, 0u + 6u); CALL(0x00155F00u, 0x002A15ACu);
                    c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
                    li(c, a0, reg(c, s1) + 192u);
                    c.budget -= 4;
                    li(c, a1, 0u + 8u); CALL(0x00155F00u, 0x002A15BCu);
                    ld128((reg(c, v0) + 112u) & ~15u, c.r[v1]);
                    c.r[a1].sd[0] = sx(0x3F800000u);
                    st32((sp0 + 240u), 0u);
                    li(c, a0, sp0 + 208u);
                    st32((sp0 + 244u), 0u);
                    st32((sp0 + 248u), 0u);
                    st32((sp0 + 252u), reg(c, a1));
                    st32((sp0 + 256u), 0u);
                    ld128((reg(c, s2) + 112u) & ~15u, c.r[v0]);
                    st128((sp0 + 240u) & ~15u, c.r[v1]);
                    st32((sp0 + 260u), 0u);
                    c.f[4] = ld32((sp0 + 240u));
                    st32((sp0 + 264u), 0u);
                    c.f[2] = ld32((sp0 + 244u));
                    st32((sp0 + 268u), reg(c, a1));
                    c.f[0] = ld32((sp0 + 248u));
                    st128((sp0 + 256u) & ~15u, c.r[v0]);
                    c.f[5] = ld32((sp0 + 256u));
                    st32((sp0 + 220u), reg(c, a1));
                    c.f[3] = ld32((sp0 + 260u));
                    c.f[1] = ld32((sp0 + 264u));
                    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
                    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                    st32((sp0 + 208u), c.f[4]);
                    st32((sp0 + 212u), c.f[2]);
                    c.budget -= 28;
                    st32((sp0 + 216u), c.f[0]); CALL(0x00323E30u, 0x002A162Cu);
                    c.r[v0].sd[0] = sx(0x41500000u);
                    c.f[1] = reg(c, v0);
                    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
                    c.budget -= 6;
                    { const bool t = (c.fcr31 & kFpuCondition) != 0; c.f[20] = c.f[0];
                        if (!t) {
                            c.f[20] = c.f[1];
                            c.budget -= 1;
                        }
                    }
                    c.r[v0].sd[0] = sx(0x41100000u);
                    c.f[0] = reg(c, v0);
                    fpu_compare(c, fp::key(c.f[20]) < fp::key(c.f[0]));
                    c.budget -= 6;
                    if (!(!(c.fcr31 & kFpuCondition))) {
                        c.f[20] = c.f[0];
                        c.budget -= 1;
                    }
                    c.r[v0].sd[0] = sx(0x41000000u);
                    li(c, a0, sp0 + 144u);
                    c.f[0] = reg(c, v0);
                    c.f[20] = fp::ee::div(c.fcr31, c.f[20], c.f[0]);
                    c.budget -= 9;
                    CALL(0x00322CE0u, 0x002A1688u);
                    c.budget -= 2;
                    li(c, a0, sp0 + 144u); CALL(0x00322CE0u, 0x002A1690u);
                    li(c, a0, sp0 + 352u);
                    li(c, a2, sp0 + 144u);
                    c.r[a1].d[0] = c.r[a0].d[0] + 0ull;
                    st32((sp0 + 164u), 0u);
                    st32((sp0 + 144u), c.f[20]);
                    c.budget -= 7;
                    st32((sp0 + 184u), c.f[20]); CALL(0x001063A0u, 0x002A16ACu);
                    ld128((reg(c, s1) + 17376u) & ~15u, c.r[v1]);
                    c.r[v0].sd[0] = sx(0x3F000000u);
                    c.f[0] = reg(c, v0);
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                    st128((sp0 + 400u) & ~15u, c.r[v1]);
                    c.f[1] = ld32((sp0 + 404u));
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                    st32((sp0 + 404u), c.f[0]);
                    li(c, t9, ld32((reg(c, s0) + 144u)));
                    li(c, t9, ld32((reg(c, t9) + 100u)));
                    c.budget -= 12;
                    li(c, a1, sp0 + 352u); VCALL(0x002A16DCu);
                    li(c, t9, ld32((reg(c, s0) + 144u)));
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                    li(c, t9, ld32((reg(c, t9) + 76u)));
                    c.budget -= 5;
                    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x002A16F0u);
                }
            }
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 64u));
        } else {
            c.r[ra].d[0] = ld64((sp0 + 64u));
            c.budget -= 1;
        }
    }
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 416u);  c.pc = to; return true; }
}

// ---- bloque 34 ---------------------------------------------------------------------------------------------------------

// FUN_002A1750: copia 16 bytes desde la direccion a1+48 a sp+144 (resta 0x3DCCCCCD al float de sp+148 con la FPU) y llama r = FUN_0028FDD0(*(*(gp-28968)+1976),
// sp+144). Si r != 0: llama call_member_method52_001F9F90(a0+192, r, a2 & 0xFFFF) y FUN_00322CE0(sp+80), copia 64 bytes de r a sp+80 y, salvo que
// (a2 & 0xFFFF) sea 20 o 17, sobrescribe en sp+80.. nueve floats leidos de *(a0+80) (offsets 0,16,32,4,20,36,8,24,40); si es 20 o 17,
// los lee de a1 (mismos offsets). Luego llama *(*(r+144)+100)(r, sp+80). Devuelve r. Evidencia: traduccion. Confianza: baja.
bool object_lookup_and_copy_basis(Cpu &c, std::uint32_t depth) {
    enter(c, 160, 64);
    li(c, v0, 0x3F800000u);
    save(c, s3, 48);
    save(c, s2, 32);
    move(c, s3, a0);
    move(c, s2, a1);
    save(c, s1, 16);
    const std::uint32_t t = reg(c, sp);
    ld128((reg(c, s2) + 48u) & ~15u, c.r[v1]);
    li(c, a0, t + 148u);
    save(c, s0, 0);
    move(c, s1, a2);
    st32(t + 156u, reg(c, v0));
    li(c, v0, 0x3DCC0000u);
    st32(t + 144u, 0u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    st32(t + 152u, 0u);
    st32(reg(c, a0), 0u);
    c.f[0] = reg(c, v0);
    st128((t + 144u) & ~15u, c.r[v1]);
    c.f[1] = ld32(reg(c, a0));
    li(c, v0, ld32(reg(c, gp) - 28968u));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, a0), c.f[0]);
    li(c, a0, ld32(reg(c, v0) + 1976u));
    c.budget -= 27;
    li(c, a1, t + 144u);
    CALL(0x0028FDD0u, 0x002A17BCu);
    move(c, s0, v0);
    c.budget -= 3;
    if (c.r[s0].d[0] != 0ull) {
        c.r[a2].d[0] = c.r[s1].d[0] & 65535ull;
        li(c, a0, reg(c, s3) + 192u);
        c.budget -= 4;
        move(c, a1, s0);
        CALL(0x001F9F90u, 0x002A17D8u);
        c.budget -= 2;
        li(c, a0, t + 80u);
        CALL(0x00322CE0u, 0x002A17E0u);
        ld128(reg(c, s0) & ~15u, c.r[a0]);
        li(c, a1, t + 80u);
        c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
        li(c, v0, 20u);
        st128(reg(c, a1) & ~15u, c.r[a0]);
        ld128((reg(c, s0) + 16u) & ~15u, c.r[a0]);
        st128((reg(c, a1) + 16u) & ~15u, c.r[a0]);
        ld128((reg(c, s0) + 32u) & ~15u, c.r[a0]);
        st128((reg(c, a1) + 32u) & ~15u, c.r[a0]);
        ld128((reg(c, s0) + 48u) & ~15u, c.r[a0]);
        c.budget -= 12;
        st128((reg(c, a1) + 48u) & ~15u, c.r[a0]);
        bool from_a1 = c.r[v1].d[0] == c.r[v0].d[0];
        if (!from_a1) {
            li(c, v0, 17u);
            c.budget -= 3;
            from_a1 = c.r[v1].d[0] == c.r[v0].d[0];
        }
        if (!from_a1) {
            li(c, v0, ld32(reg(c, s3) + 80u));
            c.f[0] = ld32(reg(c, v0));
            st32(t + 80u, c.f[0]);
            c.f[0] = ld32(reg(c, v0) + 16u);
            st32(t + 96u, c.f[0]);
            c.f[0] = ld32(reg(c, v0) + 32u);
            st32(t + 112u, c.f[0]);
            c.f[0] = ld32(reg(c, v0) + 4u);
            st32(t + 84u, c.f[0]);
            c.f[0] = ld32(reg(c, v0) + 20u);
            st32(t + 100u, c.f[0]);
            c.f[0] = ld32(reg(c, v0) + 36u);
            st32(t + 116u, c.f[0]);
            c.f[0] = ld32(reg(c, v0) + 8u);
            st32(t + 88u, c.f[0]);
            c.f[0] = ld32(reg(c, v0) + 24u);
            st32(t + 104u, c.f[0]);
            c.f[0] = ld32(reg(c, v0) + 40u);
            c.budget -= 20;
            st32(t + 120u, c.f[0]);
        } else {
            c.f[2] = ld32(reg(c, s2));
            c.f[1] = ld32(reg(c, s2) + 16u);
            c.f[0] = ld32(reg(c, s2) + 32u);
            c.f[5] = ld32(reg(c, s2) + 4u);
            c.f[4] = ld32(reg(c, s2) + 20u);
            c.f[3] = ld32(reg(c, s2) + 36u);
            st32(t + 80u, c.f[2]);
            st32(t + 96u, c.f[1]);
            st32(t + 112u, c.f[0]);
            c.f[2] = ld32(reg(c, s2) + 8u);
            c.f[1] = ld32(reg(c, s2) + 24u);
            c.f[0] = ld32(reg(c, s2) + 40u);
            st32(t + 84u, c.f[5]);
            st32(t + 100u, c.f[4]);
            st32(t + 116u, c.f[3]);
            st32(t + 88u, c.f[2]);
            st32(t + 104u, c.f[1]);
            st32(t + 120u, c.f[0]);
            c.budget -= 18;
        }
        li(c, t9, ld32(reg(c, s0) + 144u));
        move(c, a0, s0);
        li(c, t9, ld32(reg(c, t9) + 100u));
        c.budget -= 5;
        li(c, a1, t + 80u);
        if (!jalv(c, 0x002A18C8u, depth)) return true;
    }
    move(c, v0, s0);
    restore_ra(c, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 8;
    return leave(c, 160);
}

// FUN_002A18F0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 145500, 145530, 14F060, 1F9F90, 28FDD0, 322CE0, 3239D0; 3 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_002A18F0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 800u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    c.r[s3].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[a0].d[0] = c.r[a1].d[0] & 65535ull;
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    li(c, v1, reg(c, a0) << 3);
    st128((sp0) & ~15u, c.r[s0]);
    li(c, a0, reg(c, v1) - reg(c, a0));
    st32((sp0 + 796u), reg(c, v0));
    li(c, v1, reg(c, a0) << 2);
    c.r[s1].d[0] = c.r[a3].d[0] + 0ull;
    li(c, v1, reg(c, a0) + reg(c, v1));
    st32((sp0 + 784u), 0u);
    li(c, v1, reg(c, v1) << 4);
    st32((sp0 + 788u), 0u);
    st32((sp0 + 792u), 0u);
    li(c, v1, reg(c, v1) + reg(c, s3));
    ld128((reg(c, v1) + 7200u) & ~15u, c.r[v1]);
    c.r[s2].d[0] = c.r[a2].d[0] + 0ull;
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    c.r[a3].d[0] = c.r[t0].d[0] + 0ull;
    st128((sp0 + 784u) & ~15u, c.r[v1]);
    li(c, a0, ld32((reg(c, v0) + 1976u)));
    c.budget -= 28;
    li(c, a1, sp0 + 784u); CALL(0x0028FDD0u, 0x002A1960u);
    c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    if (c.r[s0].d[0] != 0ull) {
        c.r[a2].d[0] = c.r[s2].d[0] & 65535ull;
        li(c, a0, reg(c, s3) + 192u);
        c.budget -= 4;
        c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x001F9F90u, 0x002A197Cu);
        c.r[v1].d[0] = c.r[s2].d[0] & 65535ull;
        li(c, v0, 0u + 10u);
        c.budget -= 4;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            li(c, v0, 0u + 11u);
            c.budget -= 3;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                li(c, a0, sp0 + 720u);
                c.budget -= 3;
                CALL(0x00322CE0u, 0x002A19A4u);
                ld128((reg(c, s0)) & ~15u, c.r[v0]);
                li(c, a1, sp0 + 720u);
                st128((reg(c, a1)) & ~15u, c.r[v0]);
                ld128((reg(c, s0) + 16u) & ~15u, c.r[v0]);
                st128((reg(c, a1) + 16u) & ~15u, c.r[v0]);
                ld128((reg(c, s0) + 32u) & ~15u, c.r[v0]);
                st128((reg(c, a1) + 32u) & ~15u, c.r[v0]);
                ld128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
                st128((reg(c, a1) + 48u) & ~15u, c.r[v0]);
                li(c, v0, ld32((reg(c, s3) + luchador::puntero_nodo)));
                c.f[0] = ld32((reg(c, v0)));
                st32((sp0 + 720u), c.f[0]);
                c.f[0] = ld32((reg(c, v0) + 16u));
                st32((sp0 + 736u), c.f[0]);
                c.f[0] = ld32((reg(c, v0) + 32u));
                st32((sp0 + 752u), c.f[0]);
                c.f[0] = ld32((reg(c, v0) + 4u));
                st32((sp0 + 724u), c.f[0]);
                c.f[0] = ld32((reg(c, v0) + 20u));
                st32((sp0 + 740u), c.f[0]);
                c.f[0] = ld32((reg(c, v0) + 36u));
                st32((sp0 + 756u), c.f[0]);
                c.f[0] = ld32((reg(c, v0) + 8u));
                st32((sp0 + 728u), c.f[0]);
                c.f[0] = ld32((reg(c, v0) + 24u));
                st32((sp0 + 744u), c.f[0]);
                c.f[0] = ld32((reg(c, v0) + 40u));
                c.budget -= 29;
                { const bool t = c.r[s1].d[0] == 0ull; st32((sp0 + 760u), c.f[0]);
                    if (!t) {
                        c.budget -= 2;
                        li(c, a0, sp0 + 208u); CALL(0x00137CA0u, 0x002A1A20u);
                        c.budget -= 2;
                        li(c, a0, sp0 + 208u); CALL(0x00145530u, 0x002A1A28u);
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00145500u, 0x002A1A30u);
                        li(c, a0, sp0 + 496u);
                        c.budget -= 3;
                        li(c, a1, sp0 + 208u); CALL(0x00137CA0u, 0x002A1A3Cu);
                        c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
                        li(c, a0, sp0 + 560u);
                        c.budget -= 4;
                        li(c, a2, sp0 + 496u); CALL(0x003239D0u, 0x002A1A4Cu);
                        ld128((sp0 + 560u) & ~15u, c.r[v1]);
                        c.r[v0].sd[0] = sx(0x3F800000u);
                        st32((sp0 + 588u), reg(c, v0));
                        li(c, v0, sp0 + 768u);
                        st32((sp0 + 576u), 0u);
                        st32((sp0 + 580u), 0u);
                        c.f[5] = ld32((reg(c, v0)));
                        st32((sp0 + 584u), 0u);
                        c.f[3] = ld32((reg(c, v0) + 4u));
                        c.f[1] = ld32((reg(c, v0) + 8u));
                        st128((sp0 + 576u) & ~15u, c.r[v1]);
                        c.f[4] = ld32((sp0 + 576u));
                        c.f[2] = ld32((sp0 + 580u));
                        c.f[0] = ld32((sp0 + 584u));
                        c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
                        c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
                        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                        st32((reg(c, v0)), c.f[4]);
                        st32((reg(c, v0) + 4u), c.f[2]);
                        st32((reg(c, v0) + 8u), c.f[0]);
                        c.budget -= 20;
                    }
                }
                li(c, t9, ld32((reg(c, s0) + 144u)));
                c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                li(c, t9, ld32((reg(c, t9) + 100u)));
                c.budget -= 5;
                li(c, a1, sp0 + 720u); VCALL(0x002A1AB0u);
                c.budget -= 2;
                c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
                c.r[ra].d[0] = ld64((sp0 + 64u));
                ld128((sp0 + 48u) & ~15u, c.r[s3]);
                ld128((sp0 + 32u) & ~15u, c.r[s2]);
                ld128((sp0 + 16u) & ~15u, c.r[s1]);
                ld128((sp0) & ~15u, c.r[s0]);
                c.budget -= 7;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 800u);  c.pc = to; return true; }
            }
            li(c, s1, ld32((reg(c, s3) + luchador::puntero_nodo)));
            c.budget -= 3;
            li(c, a0, sp0 + 656u); CALL(0x00322CE0u, 0x002A1AC4u);
            ld128((reg(c, s1)) & ~15u, c.r[v0]);
            li(c, a1, sp0 + 656u);
            li(c, a0, sp0 + 144u);
            st128((reg(c, a1)) & ~15u, c.r[v0]);
            ld128((reg(c, s1) + 16u) & ~15u, c.r[v0]);
            st128((reg(c, a1) + 16u) & ~15u, c.r[v0]);
            ld128((reg(c, s1) + 32u) & ~15u, c.r[v0]);
            st128((reg(c, a1) + 32u) & ~15u, c.r[v0]);
            ld128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
            c.budget -= 11;
            st128((reg(c, a1) + 48u) & ~15u, c.r[v0]); CALL(0x00137CA0u, 0x002A1AF0u);
            c.budget -= 2;
            li(c, a0, sp0 + 144u); CALL(0x00145530u, 0x002A1AF8u);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00145500u, 0x002A1B00u);
            li(c, a0, sp0 + 384u);
            c.budget -= 3;
            li(c, a1, sp0 + 144u); CALL(0x00137CA0u, 0x002A1B0Cu);
            c.r[v0].sd[0] = sx(0xC0800000u);
            li(c, a0, sp0 + 464u);
            st32((sp0 + 456u), reg(c, v0));
            li(c, a1, sp0 + 448u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            li(c, a2, sp0 + 384u);
            st32((sp0 + 460u), reg(c, v0));
            st32((sp0 + 448u), 0u);
            c.budget -= 10;
            st32((sp0 + 452u), 0u); CALL(0x003239D0u, 0x002A1B34u);
            ld128((sp0 + 464u) & ~15u, c.r[v1]);
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 492u), reg(c, v0));
            li(c, v0, sp0 + 704u);
            st32((sp0 + 480u), 0u);
            st32((sp0 + 484u), 0u);
            c.f[5] = ld32((reg(c, v0)));
            st32((sp0 + 488u), 0u);
            c.f[3] = ld32((reg(c, v0) + 4u));
            c.f[1] = ld32((reg(c, v0) + 8u));
            st128((sp0 + 480u) & ~15u, c.r[v1]);
            c.f[4] = ld32((sp0 + 480u));
            c.f[2] = ld32((sp0 + 484u));
            c.f[0] = ld32((sp0 + 488u));
            c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
            c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            st32((reg(c, v0)), c.f[4]);
            st32((reg(c, v0) + 4u), c.f[2]);
            st32((reg(c, v0) + 8u), c.f[0]);
            c.r[a1].d[0] = ld16((reg(c, s3) + 1056u));
            c.budget -= 23;
            li(c, a0, reg(c, s3) + 192u); CALL(0x0014F060u, 0x002A1B90u);
            c.f[0] = ld32((reg(c, v0) + 116u));
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            st32((sp0 + 708u), c.f[0]);
            li(c, t9, ld32((reg(c, s0) + 144u)));
            li(c, t9, ld32((reg(c, t9) + 100u)));
            c.budget -= 7;
            li(c, a1, sp0 + 656u); VCALL(0x002A1BACu);
            c.budget -= 2;
        } else {
            li(c, s1, ld32((reg(c, s3) + luchador::puntero_nodo)));
            c.budget -= 3;
            li(c, a0, sp0 + 592u); CALL(0x00322CE0u, 0x002A1BC0u);
            ld128((reg(c, s1)) & ~15u, c.r[v0]);
            li(c, a1, sp0 + 592u);
            li(c, a0, sp0 + 80u);
            st128((reg(c, a1)) & ~15u, c.r[v0]);
            ld128((reg(c, s1) + 16u) & ~15u, c.r[v0]);
            st128((reg(c, a1) + 16u) & ~15u, c.r[v0]);
            ld128((reg(c, s1) + 32u) & ~15u, c.r[v0]);
            st128((reg(c, a1) + 32u) & ~15u, c.r[v0]);
            ld128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
            c.budget -= 11;
            st128((reg(c, a1) + 48u) & ~15u, c.r[v0]); CALL(0x00137CA0u, 0x002A1BECu);
            c.budget -= 2;
            li(c, a0, sp0 + 80u); CALL(0x00145530u, 0x002A1BF4u);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00145500u, 0x002A1BFCu);
            li(c, a0, sp0 + 272u);
            c.budget -= 3;
            li(c, a1, sp0 + 80u); CALL(0x00137CA0u, 0x002A1C08u);
            c.r[v0].sd[0] = sx(0x40A00000u);
            li(c, a0, sp0 + 352u);
            st32((sp0 + 344u), reg(c, v0));
            li(c, a1, sp0 + 336u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            li(c, a2, sp0 + 272u);
            st32((sp0 + 348u), reg(c, v0));
            st32((sp0 + 336u), 0u);
            c.budget -= 10;
            st32((sp0 + 340u), 0u); CALL(0x003239D0u, 0x002A1C30u);
            ld128((sp0 + 352u) & ~15u, c.r[v1]);
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 380u), reg(c, v0));
            li(c, v0, sp0 + 640u);
            st32((sp0 + 368u), 0u);
            st32((sp0 + 372u), 0u);
            c.f[5] = ld32((reg(c, v0)));
            st32((sp0 + 376u), 0u);
            c.f[3] = ld32((reg(c, v0) + 4u));
            c.f[1] = ld32((reg(c, v0) + 8u));
            st128((sp0 + 368u) & ~15u, c.r[v1]);
            c.f[4] = ld32((sp0 + 368u));
            c.f[2] = ld32((sp0 + 372u));
            c.f[0] = ld32((sp0 + 376u));
            c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
            c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            st32((reg(c, v0)), c.f[4]);
            st32((reg(c, v0) + 4u), c.f[2]);
            st32((reg(c, v0) + 8u), c.f[0]);
            c.r[a1].d[0] = ld16((reg(c, s3) + 1056u));
            c.budget -= 23;
            li(c, a0, reg(c, s3) + 192u); CALL(0x0014F060u, 0x002A1C8Cu);
            c.f[0] = ld32((reg(c, v0) + 116u));
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            st32((sp0 + 644u), c.f[0]);
            li(c, t9, ld32((reg(c, s0) + 144u)));
            li(c, t9, ld32((reg(c, t9) + 100u)));
            c.budget -= 7;
            li(c, a1, sp0 + 592u); VCALL(0x002A1CA8u);
        }
    }
    c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 1;
    c.r[ra].d[0] = ld64((sp0 + 64u));
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 800u);  c.pc = to; return true; }
}

// ---- bloque 84 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// FUN_002A1CD0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CF48, 13F7F0, 146EA0, 155F00, 160590, 165350, 2A2460, 2B3C50, 2B4DB0. Evidencia: traduccion. Confianza: baja.
bool vec_func_002A1CD0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 496u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st64((sp0 + 192u), c.r[ra].d[0]);
    st128((sp0 + 176u) & ~15u, c.r[s8]);
    st128((sp0 + 160u) & ~15u, c.r[s7]);
    st128((sp0 + 144u) & ~15u, c.r[s6]);
    st128((sp0 + 128u) & ~15u, c.r[s5]);
    st128((sp0 + 112u) & ~15u, c.r[s4]);
    st128((sp0 + 96u) & ~15u, c.r[s3]);
    st128((sp0 + 80u) & ~15u, c.r[s2]);
    st128((sp0 + 64u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s0]);
    st32((sp0 + 32u), c.f[24]);
    st32((sp0 + 460u), reg(c, v0));
    st32((sp0 + 28u), c.f[23]);
    st32((sp0 + 476u), reg(c, v0));
    st32((sp0 + 24u), c.f[22]);
    st32((sp0 + 448u), 0u);
    st32((sp0 + 20u), c.f[21]);
    st32((sp0 + 452u), 0u);
    st32((sp0 + 16u), c.f[20]);
    st32((sp0 + 456u), 0u);
    c.r[v0].d[0] = ld8((reg(c, a0) + 17218u));
    st32((sp0 + 464u), 0u);
    st32((sp0 + 468u), 0u);
    st32((sp0 + 472u), 0u);
    st8((reg(c, a0) + 17221u), static_cast<std::uint8_t>(reg(c, v0)));
    c.r[v0].d[0] = ld8((reg(c, a0) + 17220u));
    st8((reg(c, a0) + 17222u), static_cast<std::uint8_t>(reg(c, v0)));
    c.r[v0].d[0] = ld8((reg(c, a0) + 17298u));
    st8((reg(c, a0) + 17301u), static_cast<std::uint8_t>(reg(c, v0)));
    c.r[v0].d[0] = ld8((reg(c, a0) + 17300u));
    st8((reg(c, a0) + 17302u), static_cast<std::uint8_t>(reg(c, v0)));
    c.budget -= 36;
    li(c, a0, reg(c, s2) + 17216u); CALL(0x002A2460u, 0x002A1D60u);
    c.r[a0].d[0] = ld16((reg(c, s2) + 1078u));
    c.r[v1].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v1].d[0] = 0ull + 0ull;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002A1D88u | kUnwind; return true; }
    } else {
        c.r[at].d[0] = c.r[a0].sd[0] < 38ll ? 1ull : 0ull;
        c.budget -= 3;
        if (c.r[at].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        } else {
            c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(2ll);
            c.budget -= 1;
        }
    }
    c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
    c.r[v1].d[0] = c.r[v1].d[0] ^ 0ull;
    c.r[v1].d[0] = c.r[v1].d[0] < static_cast<std::uint64_t>(1ll) ? 1ull : 0ull;
    c.budget -= 5;
    if (c.r[v1].d[0] == 0ull) {
        c.r[v1].d[0] = ld8((reg(c, s2) + 17080u));
        st8((reg(c, s2) + 17298u), static_cast<std::uint8_t>(reg(c, v1)));
        c.budget -= 4;
        st8((reg(c, s2) + 17218u), static_cast<std::uint8_t>(reg(c, v1)));
    } else {
        li(c, v1, ld32((reg(c, gp) - 28968u)));
        li(c, s6, ld32((reg(c, v1) + combate::escenario)));
        c.budget -= 4;
        if (c.r[s6].d[0] != 0ull) {
            c.r[s5].d[0] = 0ull + 0ull;
            c.budget -= 1;
            { bool again;
            do {
                c.r[s0].d[0] = c.r[s5].d[0] & 65535ull;
                li(c, v1, 0u + 7u);
                li(c, v0, 0u + 9u);
                li(c, a0, reg(c, s0) << 2);
                if (c.r[s0].d[0] != 0) c.r[v1].d[0] = c.r[v0].d[0];
                li(c, v0, reg(c, a0) + reg(c, s0));
                c.r[s1].d[0] = c.r[v1].d[0] & 65535ull;
                li(c, v0, reg(c, v0) << 4);
                li(c, a0, reg(c, s2) + 192u);
                li(c, s3, reg(c, s2) + reg(c, v0));
                c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
                st8((reg(c, s3) + 17220u), static_cast<std::uint8_t>(0u));
                c.f[0] = ld32((reg(c, gp) - 30564u));
                c.budget -= 15;
                st32((reg(c, s3) + 17236u), c.f[0]); CALL(0x00155F00u, 0x002A1DECu);
                c.r[a0].d[0] = c.r[v0].d[0] + 0ull;
                c.budget -= 3;
                c.r[a1].d[0] = 0ull + 0ull; CALL(0x0013F7F0u, 0x002A1DF8u);
                c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
                c.budget -= 3;
                li(c, a0, reg(c, s2) + 192u); CALL(0x00155F00u, 0x002A1E04u);
                ld128((reg(c, v0) + 112u) & ~15u, c.r[v0]);
                li(c, t0, sp0 + 436u);
                li(c, v1, reg(c, s0) << 4);
                li(c, a1, sp0 + 432u);
                li(c, a0, reg(c, v1) + sp0);
                li(c, a2, sp0 + 492u);
                li(c, s1, reg(c, a0) + 448u);
                c.r[v1].sd[0] = sx(0x3F800000u);
                c.r[a0].sd[0] = sx(0xC0800000u);
                li(c, a3, sp0 + 488u);
                c.f[1] = reg(c, a0);
                st32((reg(c, t0)), 0u);
                li(c, t0, sp0 + 440u);
                c.r[a0].sd[0] = sx(0x41A00000u);
                st32((reg(c, t0)), 0u);
                c.f[3] = reg(c, a0);
                li(c, t0, sp0 + 444u);
                st32((sp0 + 432u), 0u);
                st32((reg(c, t0)), reg(c, v1));
                c.r[a0].d[0] = c.r[s6].d[0] + 0ull;
                st128((sp0 + 432u) & ~15u, c.r[v0]);
                li(c, t0, sp0 + 436u);
                c.f[2] = ld32((reg(c, t0)));
                st32((sp0 + 416u), 0u);
                st128((reg(c, s1)) & ~15u, c.r[v0]);
                li(c, t0, sp0 + 420u);
                st32((reg(c, t0)), 0u);
                c.f[5] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
                li(c, t0, sp0 + 440u);
                c.f[0] = ld32((reg(c, t0)));
                c.f[1] = ld32((sp0 + 432u));
                li(c, t0, sp0 + 424u);
                st32((reg(c, t0)), 0u);
                li(c, t0, sp0 + 428u);
                st32((reg(c, t0)), reg(c, v1));
                st128((sp0 + 416u) & ~15u, c.r[v0]);
                li(c, v0, sp0 + 412u);
                st32((reg(c, v0)), reg(c, v1));
                c.f[2] = ld32((sp0 + 416u));
                li(c, v0, sp0 + 420u);
                c.f[4] = ld32((reg(c, v0)));
                c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
                li(c, v0, sp0 + 436u);
                st32((reg(c, v0)), c.f[5]);
                c.f[3] = fp::ee::add(c.fcr31, c.f[4], c.f[3]);
                li(c, v0, sp0 + 420u);
                st32((sp0 + 400u), c.f[1]);
                st32((reg(c, v0)), c.f[3]);
                c.f[1] = fp::ee::sub(c.fcr31, c.f[3], c.f[5]);
                li(c, v0, sp0 + 404u);
                st32((reg(c, v0)), c.f[1]);
                li(c, v0, sp0 + 424u);
                c.f[1] = ld32((reg(c, v0)));
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                li(c, v0, sp0 + 408u);
                c.budget -= 57;
                st32((reg(c, v0)), c.f[0]); CALL(0x00165350u, 0x002A1EE8u);
                c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((sp0 + 492u)));
                c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((sp0 + 488u)));
                c.budget -= 4;
                c.r[a0].d[0] = c.r[s6].d[0] + 0ull; CALL(0x00160590u, 0x002A1EF8u);
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    li(c, s0, ld32((reg(c, v0))));
                    c.budget -= 3;
                    if (c.r[s0].d[0] != 0ull) {
                        c.r[v1].d[0] = ld16((reg(c, s0)));
                        li(c, s4, ld32((reg(c, s0) + 4u)));
                        c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
                        c.budget -= 5;
                        { const bool t = c.r[at].d[0] == 0ull; c.r[s7].d[0] = 0ull + 0ull;
                            if (!t) {
                                li(c, v1, reg(c, s3) + 17220u);
                                li(c, s8, reg(c, s3) + 17232u);
                                st128((sp0 + 240u) & ~15u, c.r[v1]);
                                li(c, v1, reg(c, s3) + 17218u);
                                st128((sp0 + 224u) & ~15u, c.r[v1]);
                                li(c, v1, reg(c, s3) + 17219u);
                                st128((sp0 + 208u) & ~15u, c.r[v1]);
                                li(c, s3, reg(c, s3) + 17264u);
                                c.budget -= 8;
                                { bool again;
                                do {
                                    li(c, a0, ld32((reg(c, s4) + 64u)));
                                    c.r[v1].sd[0] = sx(0x00010000u);
                                    c.r[v1].d[0] = c.r[a0].d[0] & c.r[v1].d[0];
                                    c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
                                    c.budget -= 6;
                                    if (c.r[v1].d[0] != 0ull) {
                                        c.r[v1].d[0] = ld16((reg(c, s4) + 70u));
                                        c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
                                        c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
                                        c.budget -= 5;
                                        if (c.r[v1].d[0] == 0ull) {
                                            c.r[v1].sd[0] = sx(0x3F800000u);
                                            li(c, v0, sp0 + 396u);
                                            st32((reg(c, v0)), reg(c, v1));
                                            c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                                            li(c, v0, sp0 + 388u);
                                            li(c, a1, sp0 + 432u);
                                            st32((reg(c, v0)), 0u);
                                            li(c, a2, sp0 + 416u);
                                            li(c, v0, sp0 + 392u);
                                            li(c, a3, sp0 + 384u);
                                            st32((reg(c, v0)), 0u);
                                            li(c, t0, sp0 + 400u);
                                            c.budget -= 14;
                                            st32((sp0 + 384u), 0u); CALL(0x00146EA0u, 0x002A1FA4u);
                                            c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
                                            c.budget -= 3;
                                            if (c.r[v1].d[0] != 0ull) {
                                                ld128((sp0 + 240u) & ~15u, c.r[v1]);
                                                li(c, a1, 0u + 1u);
                                                c.f[4] = ld32((reg(c, s1) + 4u));
                                                c.r[a0].sd[0] = sx(0x3F800000u);
                                                c.f[2] = ld32((reg(c, s1)));
                                                c.f[6] = ld32((reg(c, s1) + 8u));
                                                st8((reg(c, v1)), static_cast<std::uint8_t>(reg(c, a1)));
                                                li(c, v1, sp0 + 392u);
                                                c.f[5] = ld32((reg(c, v1)));
                                                c.f[1] = ld32((sp0 + 384u));
                                                li(c, v1, sp0 + 388u);
                                                c.f[3] = ld32((reg(c, v1)));
                                                c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
                                                c.f[5] = fp::ee::sub(c.fcr31, c.f[6], c.f[5]);
                                                li(c, v1, sp0 + 284u);
                                                st32((reg(c, v1)), reg(c, a0));
                                                c.r[v1].sd[0] = sx(0x41800000u);
                                                c.f[3] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
                                                c.f[0] = reg(c, v1);
                                                c.facc = fp::ee::mul(c.fcr31, c.f[3], c.f[3]);
                                                li(c, v1, sp0 + 276u);
                                                st32((reg(c, v1)), c.f[3]);
                                                li(c, v1, sp0 + 280u);
                                                st32((sp0 + 272u), c.f[1]);
                                                c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[1]);
                                                c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[5]);
                                                fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                                                c.budget -= 29;
                                                { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, v1)), c.f[5]);
                                                    if (t) {
                                                        ld128((sp0 + 224u) & ~15u, c.r[v1]);
                                                        c.budget -= 3;
                                                        { const bool t = 0ull == 0ull; st8((reg(c, v1)), static_cast<std::uint8_t>(reg(c, a1)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A2024u | kUnwind; return true; } goto L_002A2024; } }
                                                    }
                                                }
L_002A2024:;
                                                c.r[v1].sd[0] = sx(0x40800000u);
                                                c.f[0] = reg(c, v1);
                                                fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                                                c.budget -= 6;
                                                if ((c.fcr31 & kFpuCondition) != 0) {
                                                    ld128((sp0 + 208u) & ~15u, c.r[v1]);
                                                    li(c, a0, 0u + 1u);
                                                    c.budget -= 4;
                                                    { const bool t = 0ull == 0ull; st8((reg(c, v1)), static_cast<std::uint8_t>(reg(c, a0)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A203Cu | kUnwind; return true; } goto L_002A203C; } }
                                                }
L_002A203C:;
                                                li(c, v1, sp0 + 388u);
                                                c.f[1] = ld32((reg(c, s8) + 4u));
                                                c.f[0] = ld32((reg(c, v1)));
                                                fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
                                                c.budget -= 6;
                                                if ((c.fcr31 & kFpuCondition) == 0) {
                                                    ld128((sp0 + 384u) & ~15u, c.r[v1]);
                                                    st128((reg(c, s8)) & ~15u, c.r[v1]);
                                                    ld128((reg(c, s4) + 48u) & ~15u, c.r[v1]);
                                                    st128((reg(c, s3)) & ~15u, c.r[v1]);
                                                    c.budget -= 4;
                                                }
                                            }
                                        }
                                    }
                                    li(c, v1, reg(c, s7) + 1u);
                                    c.r[s7].d[0] = c.r[v1].d[0] & 65535ull;
                                    c.r[v1].d[0] = ld16((reg(c, s0)));
                                    c.r[v1].d[0] = c.r[s7].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                                    c.budget -= 6;
                                    again = c.r[v1].d[0] != 0ull; li(c, s4, reg(c, s4) + 96u);
                                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A1F40u | kUnwind; return true; } }
                                } while (again); }
                            }
                        }
                    }
                }
                li(c, v1, reg(c, s5) + 1u);
                c.r[s5].d[0] = c.r[v1].d[0] & 65535ull;
                c.r[v1].d[0] = c.r[s5].sd[0] < 2ll ? 1ull : 0ull;
                c.budget -= 3;
                c.budget -= 2;
                again = c.r[v1].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A1DB0u | kUnwind; return true; } }
            } while (again); }
        }
        li(c, v1, ld32((reg(c, gp) - 28968u)));
        li(c, v1, ld32((reg(c, v1) + combate::escenario)));
        c.budget -= 4;
        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_002A2110; } }
        li(c, v1, ld32((reg(c, s2) + 80u)));
        li(c, s8, sp0 + 372u);
        c.r[s1].d[0] = 0ull + 0ull;
        li(c, s7, sp0 + 356u);
        li(c, s6, sp0 + 340u);
        c.budget -= 5;
        ld128((reg(c, v1) + 48u) & ~15u, c.r[a0]);
        c.r[v1].sd[0] = sx(0x00470000u);
        st128((sp0 + 368u) & ~15u, c.r[a0]);
        c.f[22] = ld32((reg(c, v1) - 328u));
        c.r[v1].sd[0] = sx(0x00470000u);
        c.f[21] = ld32((reg(c, v1) - 336u));
        c.r[v1].sd[0] = sx(0x00470000u);
        c.f[20] = ld32((reg(c, v1) - 288u));
        c.budget -= 8;
L_002A20D4:;
        c.r[s4].d[0] = c.r[s1].d[0] & 65535ull;
        li(c, v1, reg(c, s4) << 2);
        li(c, v1, reg(c, v1) + reg(c, s4));
        li(c, v1, reg(c, v1) << 4);
        li(c, s0, reg(c, s2) + reg(c, v1));
        c.r[v1].d[0] = ld8((reg(c, s0) + 17216u));
        c.budget -= 8;
        { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_002A214C; } }
        c.budget -= 1;
L_002A20F8:;
        li(c, v1, reg(c, s1) + 1u);
        c.r[s1].d[0] = c.r[v1].d[0] & 65535ull;
        c.r[v1].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 5;
        { const bool t = c.r[v1].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A20D4u | kUnwind; return true; } goto L_002A20D4; } }
        c.budget -= 1;
L_002A2110:;
        c.budget -= 2;
        { const bool t = 0ull == 0ull;  if (t) { goto L_002A23A8; } }
L_002A214C:;
        li(c, v0, sp0 + 360u);
        c.r[v1].sd[0] = sx(0x40400000u);
        st32((reg(c, v0)), 0u);
        c.r[a2].sd[0] = sx(0x3F800000u);
        li(c, v0, sp0 + 364u);
        st32((sp0 + 352u), 0u);
        st32((reg(c, v0)), reg(c, a2));
        c.f[0] = reg(c, v1);
        st32((reg(c, s7)), 0u);
        li(c, v0, sp0 + 268u);
        c.f[4] = ld32((reg(c, s0) + 17252u));
        st32((reg(c, v0)), reg(c, a2));
        c.f[3] = ld32((reg(c, s0) + 17236u));
        li(c, v0, sp0 + 260u);
        c.f[2] = ld32((reg(c, s0) + 17248u));
        li(c, a1, reg(c, s0) + 17248u);
        c.f[1] = ld32((reg(c, s0) + 17232u));
        li(c, a0, reg(c, s0) + 17232u);
        c.f[6] = ld32((reg(c, s0) + 17256u));
        c.f[5] = ld32((reg(c, s0) + 17240u));
        c.f[3] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
        c.facc = fp::ee::mul(c.fcr31, c.f[3], c.f[3]);
        st32((reg(c, v0)), c.f[3]);
        c.f[5] = fp::ee::sub(c.fcr31, c.f[6], c.f[5]);
        li(c, v0, sp0 + 264u);
        st32((sp0 + 256u), c.f[1]);
        c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[1]);
        c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[5]);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 32;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, v0)), c.f[5]);
            if (!t) {
                ld128((reg(c, a0)) & ~15u, c.r[v0]);
                st128((sp0 + 352u) & ~15u, c.r[v0]);
                ld128((reg(c, a0)) & ~15u, c.r[v0]);
                c.budget -= 5;
                st128((reg(c, a1)) & ~15u, c.r[v0]);
            } else {
                ld128((reg(c, a1)) & ~15u, c.r[v0]);
                st128((sp0 + 352u) & ~15u, c.r[v0]);
                c.budget -= 2;
            }
        }
        c.r[v1].sd[0] = sx(0x3F800000u);
        li(c, v0, sp0 + 348u);
        st32((sp0 + 336u), 0u);
        st32((reg(c, v0)), reg(c, v1));
        c.f[1] = ld32((reg(c, s7)));
        li(c, v0, reg(c, s4) << 4);
        st32((reg(c, s6)), 0u);
        li(c, v1, reg(c, v0) + sp0);
        li(c, a0, reg(c, s2) + 16224u);
        li(c, v0, sp0 + 344u);
        li(c, a1, 0u + 11u);
        st32((reg(c, v0)), 0u);
        c.f[0] = ld32((reg(c, s8)));
        ld128((reg(c, v1) + 448u) & ~15u, c.r[v0]);
        li(c, s3, reg(c, s0) + 17280u);
        st128((sp0 + 336u) & ~15u, c.r[v0]);
        c.f[23] = ld32((reg(c, s2) + 24u));
        c.budget -= 19;
        c.f[24] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]); CALL(0x002B3C50u, 0x002A2234u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, reg(c, s2) + 16224u);
            c.budget -= 3;
            li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x002A237Cu);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A2240u | kUnwind; return true; } goto L_002A2240; } }
            c.budget -= 2;
            c.f[23] = fp::ee::mul(c.fcr31, c.f[23], c.f[21]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A2240u | kUnwind; return true; }
        } else {
            c.f[23] = fp::ee::mul(c.fcr31, c.f[23], c.f[22]);
            c.budget -= 1;
        }
L_002A2240:;
        li(c, a0, reg(c, s2) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x002A224Cu);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.f[23] = fp::ee::mul(c.fcr31, c.f[23], c.f[20]);
            c.budget -= 1;
        }
        c.r[v0].sd[0] = sx(0x3E2E0000u);
        c.f[2] = ld32((reg(c, s3)));
        c.r[v0].d[0] = c.r[v0].d[0] | 5243ull;
        c.f[0] = 0u;
        c.f[1] = reg(c, v0);
        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[24], c.f[2]);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
        c.f[12] = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[23]);
        c.budget -= 12;
        st32((reg(c, s3)), c.f[12]); CALL(0x0011CF48u, 0x002A2288u);
        c.r[v0].sd[0] = sx(0x40800000u);
        c.f[1] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 6;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.f[0] = ld32((reg(c, s3)));
            c.f[1] = ld32((reg(c, s6)));
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 5;
            st32((reg(c, s6)), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A22A0u | kUnwind; return true; }
        }
        li(c, v0, sp0 + 292u);
        st32((reg(c, v0)), 0u);
        c.r[a1].sd[0] = sx(0x3F800000u);
        c.r[v0].sd[0] = sx(0x00470000u);
        li(c, v1, reg(c, s4) << 3);
        li(c, v0, reg(c, v0) - 3040u);
        st32((sp0 + 304u), reg(c, a1));
        li(c, s3, reg(c, v0) + reg(c, v1));
        li(c, a0, reg(c, s2) + 192u);
        li(c, v0, sp0 + 296u);
        st32((reg(c, v0)), reg(c, a1));
        li(c, v0, sp0 + 300u);
        st32((reg(c, v0)), reg(c, a1));
        li(c, v0, sp0 + 308u);
        st32((reg(c, v0)), reg(c, a1));
        li(c, v0, sp0 + 312u);
        st32((reg(c, v0)), reg(c, a1));
        li(c, v0, sp0 + 316u);
        st32((reg(c, v0)), reg(c, a1));
        c.r[a1].d[0] = ld16((reg(c, s3)));
        c.budget -= 22;
        st32((sp0 + 288u), 0u); CALL(0x00155F00u, 0x002A22F8u);
        c.r[a1].d[0] = ld16((reg(c, s3) + 2u));
        c.r[s5].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 4;
        li(c, a0, reg(c, s2) + 192u); CALL(0x00155F00u, 0x002A2308u);
        c.r[a1].d[0] = ld16((reg(c, s3) + 4u));
        c.r[s4].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 4;
        li(c, a0, reg(c, s2) + 192u); CALL(0x00155F00u, 0x002A2318u);
        c.r[a1].d[0] = ld16((reg(c, s3) + 6u));
        li(c, a0, reg(c, s2) + 192u);
        c.budget -= 4;
        c.r[s3].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00155F00u, 0x002A2328u);
        li(c, v1, sp0 + 288u);
        li(c, a0, sp0 + 352u);
        st64((sp0), c.r[v1].d[0]);
        c.r[a1].d[0] = c.r[s5].d[0] + 0ull;
        c.r[v1].sd[0] = sx(0x3D4C0000u);
        st64((sp0 + 8u), c.r[a0].d[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
        c.r[a2].d[0] = c.r[s4].d[0] + 0ull;
        c.f[12] = reg(c, v1);
        c.r[a3].d[0] = c.r[s3].d[0] + 0ull;
        li(c, t2, reg(c, s0) + 17264u);
        li(c, a0, 0u + 20u);
        c.r[t0].d[0] = c.r[v0].d[0] + 0ull;
        li(c, t1, sp0 + 336u);
        c.budget -= 16;
        li(c, t3, sp0 + 304u); CALL(0x002B4DB0u, 0x002A2368u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A20F8u | kUnwind; return true; } goto L_002A20F8; } }
    }
L_002A23A8:;
    c.r[ra].d[0] = ld64((sp0 + 192u));
    ld128((sp0 + 176u) & ~15u, c.r[s8]);
    c.f[24] = ld32((sp0 + 32u));
    ld128((sp0 + 160u) & ~15u, c.r[s7]);
    c.f[23] = ld32((sp0 + 28u));
    ld128((sp0 + 144u) & ~15u, c.r[s6]);
    c.f[22] = ld32((sp0 + 24u));
    ld128((sp0 + 128u) & ~15u, c.r[s5]);
    c.f[21] = ld32((sp0 + 20u));
    ld128((sp0 + 112u) & ~15u, c.r[s4]);
    c.f[20] = ld32((sp0 + 16u));
    ld128((sp0 + 96u) & ~15u, c.r[s3]);
    ld128((sp0 + 80u) & ~15u, c.r[s2]);
    ld128((sp0 + 64u) & ~15u, c.r[s1]);
    ld128((sp0 + 48u) & ~15u, c.r[s0]);
    c.budget -= 17;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 496u);  c.pc = to; return true; }
}

// ---- bloque 6 ----------------------------------------------------------------------------------------------------------

// FUN_002A23F0: deja a cero los bytes +2..+4 del objeto a0 y pone (0, 0, 0, 1) en +16, +32 y +48. Confianza: baja.
bool object_init_three_origin_vec4s(Cpu &c, std::uint32_t) {
    li(c, sp, reg(c, sp) - 48u);
    const std::uint32_t t = reg(c, sp);
    li(c, v1, 0x3F800000u);
    st32(t + 32u, 0u);
    st32(t + 36u, 0u);
    st32(t + 40u, 0u);
    st32(t + 44u, reg(c, v1));
    st8(reg(c, a0) + 2u, 0);
    st8(reg(c, a0) + 3u, 0);
    st32(t + 16u, 0u);
    st32(t + 20u, 0u);
    st32(t + 24u, 0u);
    st32(t + 28u, reg(c, v1));
    ld128((t + 32u) & ~15u, c.r[a2]);
    st8(reg(c, a0) + 4u, 0);
    st32(t + 12u, reg(c, v1));
    st32(t, 0u);
    st32(t + 4u, 0u);
    st32(t + 8u, 0u);
    ld128((t + 16u) & ~15u, c.r[a1]);
    st128((reg(c, a0) + 16u) & ~15u, c.r[a2]);
    ld128(t & ~15u, c.r[v1]);
    st128((reg(c, a0) + 32u) & ~15u, c.r[a1]);
    st128((reg(c, a0) + 48u) & ~15u, c.r[v1]);
    c.budget -= 25;
    return leave(c, 48);
}

// FUN_002A24B0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 145540, 14F060, 155F00, 1F9740, 1F97B0, 1FAB20, 28D350, 2A14D0, 2A1CD0, 2A2DA0, 2AD070, 2B3C50, 3189D0, 322CE0, 322D30, 323E30; 5 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool fighter_update_motion_002A24B0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 768u); sp0 = reg(c, sp);
    st64((sp0 + 192u), c.r[ra].d[0]);
    st128((sp0 + 176u) & ~15u, c.r[s6]);
    st128((sp0 + 160u) & ~15u, c.r[s5]);
    st128((sp0 + 144u) & ~15u, c.r[s4]);
    st128((sp0 + 128u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 112u) & ~15u, c.r[s2]);
    st128((sp0 + 96u) & ~15u, c.r[s1]);
    st128((sp0 + 80u) & ~15u, c.r[s0]);
    st32((sp0 + 64u), c.f[20]);
    li(c, a0, ld32((reg(c, a0) + 448u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 32u)));
    c.budget -= 16;
    VCALL(0x002A24F0u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].sd[0] = sx(0x3F800000u);
        li(c, a0, reg(c, s4) + 192u);
        st32((sp0 + 716u), reg(c, v0));
        li(c, a1, 0u + 1u);
        st32((sp0 + 732u), reg(c, v0));
        li(c, s2, sp0 + 756u);
        st32((sp0 + 748u), reg(c, v0));
        li(c, s1, sp0 + 760u);
        li(c, v0, ld32((reg(c, s4) + 80u)));
        st32((sp0 + 704u), 0u);
        st32((sp0 + 708u), 0u);
        st32((sp0 + 712u), 0u);
        st32((sp0 + 720u), 0u);
        st32((sp0 + 724u), 0u);
        ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
        st32((sp0 + 728u), 0u);
        st32((sp0 + 736u), 0u);
        st32((sp0 + 740u), 0u);
        st32((sp0 + 744u), 0u);
        c.budget -= 21;
        st128((sp0 + 752u) & ~15u, c.r[v0]); CALL(0x0014F060u, 0x002A254Cu);
        ld128((reg(c, v0) + 112u) & ~15u, c.r[v0]);
        li(c, a0, reg(c, s4) + 192u);
        li(c, a1, 0u + 7u);
        c.budget -= 5;
        st128((sp0 + 704u) & ~15u, c.r[v0]); CALL(0x00155F00u, 0x002A2560u);
        ld128((reg(c, v0) + 112u) & ~15u, c.r[v0]);
        li(c, a0, reg(c, s4) + 192u);
        li(c, a1, 0u + 9u);
        c.budget -= 5;
        st128((sp0 + 720u) & ~15u, c.r[v0]); CALL(0x00155F00u, 0x002A2574u);
        ld128((reg(c, v0) + 112u) & ~15u, c.r[v0]);
        c.f[0] = ld32((reg(c, gp) - 30572u));
        c.f[20] = 0u;
        c.r[s3].d[0] = 0ull + 0ull;
        li(c, s0, sp0 + 228u);
        li(c, s5, sp0 + 232u);
        li(c, s6, sp0 + 236u);
        st128((sp0 + 736u) & ~15u, c.r[v0]);
        st32((reg(c, s2)), c.f[0]);
        c.budget -= 9;
        { bool again;
        do {
            c.r[v0].d[0] = c.r[s3].d[0] & 65535ull;
            li(c, a0, sp0 + 224u);
            li(c, v1, reg(c, v0) << 4);
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((reg(c, s6)), reg(c, v0));
            c.f[1] = ld32((sp0 + 752u));
            li(c, v0, reg(c, v1) + sp0);
            li(c, v0, reg(c, v0) + 704u);
            c.f[5] = ld32((reg(c, gp) - 30568u));
            c.f[2] = ld32((reg(c, s2)));
            c.f[0] = ld32((reg(c, v0)));
            c.f[4] = ld32((reg(c, s1)));
            c.f[3] = ld32((reg(c, v0) + 8u));
            st32((reg(c, v0) + 4u), c.f[5]);
            c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[5]);
            c.f[3] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            st32((sp0 + 224u), c.f[0]);
            st32((reg(c, s0)), c.f[2]);
            c.budget -= 21;
            st32((reg(c, s5)), c.f[3]); CALL(0x00323E30u, 0x002A25ECu);
            fpu_compare(c, fp::key(c.f[20]) < fp::key(c.f[0]));
            c.budget -= 3;
            if (!(!(c.fcr31 & kFpuCondition))) {
                c.f[20] = c.f[0];
                c.budget -= 2;
            }
            li(c, v0, reg(c, s3) + 1u);
            c.r[s3].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = c.r[s3].sd[0] < 3ll ? 1ull : 0ull;
            c.budget -= 5;
            again = c.r[v0].d[0] != 0ull;
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A2598u | kUnwind; return true; } }
        } while (again); }
        c.f[3] = ld32((reg(c, s4) + 104u));
        c.r[v0].sd[0] = sx(0x3F000000u);
        c.f[0] = 0u;
        c.f[1] = reg(c, v0);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[20], c.f[3]);
        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[3]);
        c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[2]);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 10;
        if (!(!(c.fcr31 & kFpuCondition))) {
            c.r[v0].sd[0] = sx(0x3DCC0000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
            c.f[1] = reg(c, v0);
            c.budget -= 3;
        }
        c.r[v0].sd[0] = sx(0x41A00000u);
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 6;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.f[1] = c.f[0];
            c.budget -= 1;
        }
        st32((reg(c, s4) + 104u), c.f[1]);
        c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
        li(c, v0, ld32((reg(c, s4) + 80u)));
        ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
        c.budget -= 6;
        st128((reg(c, s4) + 17664u) & ~15u, c.r[v0]); CALL(0x002A2DA0u, 0x002A267Cu);
        st8((reg(c, s4) + 17120u), static_cast<std::uint8_t>(0u));
        c.r[v0].d[0] = 0ull + 0ull;
        st8((reg(c, s4) + 17121u), static_cast<std::uint8_t>(0u));
        st8((reg(c, s4) + 17122u), static_cast<std::uint8_t>(0u));
        st8((reg(c, s4) + 17123u), static_cast<std::uint8_t>(0u));
        st8((reg(c, s4) + 17124u), static_cast<std::uint8_t>(0u));
        st8((reg(c, s4) + 17125u), static_cast<std::uint8_t>(0u));
        st8((reg(c, s4) + 17126u), static_cast<std::uint8_t>(0u));
        c.budget -= 8;
        { bool again;
        do {
            c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
            li(c, v1, reg(c, v0) + 1u);
            li(c, a0, reg(c, s4) + reg(c, a0));
            c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
            st8((reg(c, a0) + 17127u), static_cast<std::uint8_t>(0u));
            li(c, v1, reg(c, s4) + reg(c, v1));
            st8((reg(c, v1) + 17127u), static_cast<std::uint8_t>(0u));
            li(c, v1, reg(c, v0) + 2u);
            c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
            li(c, v1, reg(c, v0) + 3u);
            li(c, a0, reg(c, s4) + reg(c, a0));
            c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
            st8((reg(c, a0) + 17127u), static_cast<std::uint8_t>(0u));
            li(c, v1, reg(c, s4) + reg(c, v1));
            st8((reg(c, v1) + 17127u), static_cast<std::uint8_t>(0u));
            li(c, v1, reg(c, v0) + 4u);
            c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
            li(c, v1, reg(c, v0) + 5u);
            li(c, a0, reg(c, s4) + reg(c, a0));
            c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
            st8((reg(c, a0) + 17127u), static_cast<std::uint8_t>(0u));
            li(c, v1, reg(c, s4) + reg(c, v1));
            st8((reg(c, v1) + 17127u), static_cast<std::uint8_t>(0u));
            li(c, v1, reg(c, v0) + 6u);
            c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
            li(c, v0, reg(c, v0) + 7u);
            li(c, v1, reg(c, s4) + reg(c, v1));
            c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
            st8((reg(c, v1) + 17127u), static_cast<std::uint8_t>(0u));
            c.r[v1].d[0] = c.r[v0].sd[0] < 14ll ? 1ull : 0ull;
            c.budget -= 32;
            again = c.r[v1].d[0] != 0ull;
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A269Cu | kUnwind; return true; } }
        } while (again); }
        c.r[v0].sd[0] = sx(0x3F800000u);
        li(c, v1, 0u + 255u);
        st32((sp0 + 208u), 0u);
        st32((sp0 + 220u), reg(c, v0));
        st32((sp0 + 212u), 0u);
        st32((sp0 + 216u), 0u);
        ld128((sp0 + 208u) & ~15u, c.r[v0]);
        st8((reg(c, s4) + 17141u), static_cast<std::uint8_t>(reg(c, v1)));
        st8((reg(c, s4) + 17142u), static_cast<std::uint8_t>(reg(c, v1)));
        st128((reg(c, s4) + 17152u) & ~15u, c.r[v0]);
        st16((reg(c, s4) + 17168u), static_cast<std::uint16_t>(0u));
        c.r[v0].d[0] = ld16((reg(c, s4) + 16838u));
        c.r[v0].d[0] = c.r[v0].d[0] & 2ull;
        c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
        c.budget -= 16;
        if (c.r[v0].d[0] == 0ull) {
            c.r[v0].d[0] = ld8((reg(c, s4) + 17073u));
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                li(c, v0, ld32((reg(c, gp) - 28968u)));
                li(c, s0, ld32((reg(c, v0) + combate::escenario)));
                c.budget -= 4;
                if (c.r[s0].d[0] != 0ull) {
                    li(c, a0, reg(c, s4) + 192u);
                    c.budget -= 3;
                    li(c, a1, 0u + 1u); CALL(0x0014F060u, 0x002A2784u);
                    li(c, v1, ld32((reg(c, s4) + 80u)));
                    c.f[2] = ld32((reg(c, v0) + 116u));
                    c.f[1] = ld32((reg(c, v1) + 52u));
                    c.r[v0].sd[0] = sx(0xC1100000u);
                    c.f[0] = reg(c, v0);
                    c.f[20] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
                    fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[0]));
                    c.budget -= 10;
                    if ((c.fcr31 & kFpuCondition) == 0) {
                        c.f[20] = c.f[0];
                        c.budget -= 1;
                    }
                    c.r[v0].d[0] = ld8((reg(c, s4) + 17105u));
                    c.budget -= 3;
                    { const bool t = c.r[v0].d[0] == 0ull; c.f[12] = ld32((reg(c, s4) + 17076u));
                        if (!t) {
                            c.f[12] = ld32((reg(c, s4) + 104u));
                            c.budget -= 1;
                        }
                    }
                    li(c, t3, sp0 + 676u);
                    c.r[t2].sd[0] = sx(0x3F800000u);
                    st32((sp0 + 672u), 0u);
                    c.r[v0].sd[0] = sx(0x40000000u);
                    st32((sp0 + 680u), 0u);
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                    st32((reg(c, t3)), 0u);
                    li(c, v1, sp0 + 688u);
                    st32((sp0 + 684u), reg(c, t2));
                    c.f[13] = reg(c, v0);
                    ld128((reg(c, s4) + 17648u) & ~15u, c.r[t1]);
                    li(c, s0, sp0 + 660u);
                    li(c, a1, reg(c, s4) + 17120u);
                    c.r[a2].d[0] = 0ull + 0ull;
                    li(c, a3, sp0 + 672u);
                    li(c, t0, sp0 + 656u);
                    st128((sp0 + 672u) & ~15u, c.r[t1]);
                    c.f[0] = ld32((reg(c, t3)));
                    st32((reg(c, v1)), 0u);
                    st32((sp0 + 692u), 0u);
                    st32((sp0 + 696u), 0u);
                    st32((sp0 + 700u), reg(c, t2));
                    ld128((reg(c, s4) + 17664u) & ~15u, c.r[v0]);
                    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
                    st128((reg(c, v1)) & ~15u, c.r[v0]);
                    st32((reg(c, t3)), c.f[0]);
                    c.f[0] = ld32((sp0 + 692u));
                    st32((sp0 + 668u), reg(c, t2));
                    st32((sp0 + 656u), 0u);
                    st32((reg(c, s0)), 0u);
                    st32((sp0 + 664u), 0u);
                    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
                    c.budget -= 34;
                    st32((sp0 + 692u), c.f[0]); CALL(0x002AD070u, 0x002A2848u);
                    c.budget -= 2;
                    if (c.r[v0].d[0] != 0ull) {
                        c.f[0] = ld32((reg(c, s0)));
                        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
                        st32((reg(c, s0)), c.f[0]);
                        ld128((sp0 + 656u) & ~15u, c.r[v0]);
                        st128((reg(c, s4) + 17664u) & ~15u, c.r[v0]);
                        c.budget -= 5;
                    }
                }
            }
        }
        c.r[v0].d[0] = ld8((reg(c, s4) + 17120u));
        c.budget -= 3;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_002A2B40; } }
        st32((reg(c, s4) + 17200u), 0u);
        c.budget -= 1;
L_002A2874:;
        ld128((reg(c, s4) + 17664u) & ~15u, c.r[v1]);
        li(c, v0, ld32((reg(c, s4) + 80u)));
        st128((reg(c, v0) + 48u) & ~15u, c.r[v1]);
        li(c, s0, ld32((reg(c, s4) + 80u)));
        c.budget -= 6;
        li(c, a0, sp0 + 592u); CALL(0x00322CE0u, 0x002A288Cu);
        ld128((reg(c, s0)) & ~15u, c.r[v0]);
        li(c, v1, sp0 + 592u);
        st128((reg(c, v1)) & ~15u, c.r[v0]);
        ld128((reg(c, s0) + 16u) & ~15u, c.r[v0]);
        st128((reg(c, v1) + 16u) & ~15u, c.r[v0]);
        ld128((reg(c, s0) + 32u) & ~15u, c.r[v0]);
        st128((reg(c, v1) + 32u) & ~15u, c.r[v0]);
        ld128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
        st128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
        c.r[v0].d[0] = ld8((reg(c, s4) + 16961u));
        c.budget -= 12;
        if (c.r[v0].d[0] != 0ull) {
            c.budget -= 2;
            li(c, a0, sp0 + 528u); CALL(0x00322CE0u, 0x002A28C4u);
            ld128((reg(c, s4) + 480u) & ~15u, c.r[v0]);
            li(c, v1, sp0 + 528u);
            li(c, a0, reg(c, s4) + 16224u);
            st128((reg(c, v1)) & ~15u, c.r[v0]);
            ld128((reg(c, s4) + 496u) & ~15u, c.r[v0]);
            st128((reg(c, v1) + 16u) & ~15u, c.r[v0]);
            ld128((reg(c, s4) + 512u) & ~15u, c.r[v0]);
            st128((reg(c, v1) + 32u) & ~15u, c.r[v0]);
            ld128((reg(c, s4) + 528u) & ~15u, c.r[v0]);
            st128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
            c.f[20] = ld32((reg(c, s4) + 24u));
            c.budget -= 13;
            li(c, a1, 0u + 11u); CALL(0x002B3C50u, 0x002A28F8u);
            c.budget -= 2;
            if (c.r[v0].d[0] == 0ull) {
                li(c, a0, reg(c, s4) + 16224u);
                c.budget -= 3;
                li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x002A2BC4u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A290Cu | kUnwind; return true; } goto L_002A290C; } }
                c.r[v0].sd[0] = sx(0x00470000u);
                c.f[0] = ld32((reg(c, v0) - 336u));
                c.budget -= 4;
                c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x002A290Cu | kUnwind; return true; }
            } else {
                c.r[v0].sd[0] = sx(0x00470000u);
                c.f[0] = ld32((reg(c, v0) - 328u));
                c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                c.budget -= 3;
            }
L_002A290C:;
            li(c, a0, reg(c, s4) + 16224u);
            c.budget -= 3;
            li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x002A2918u);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                c.r[v0].sd[0] = sx(0x00470000u);
                c.f[0] = ld32((reg(c, v0) - 288u));
                c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                c.budget -= 3;
            }
            c.r[v0].sd[0] = sx(0x3E190000u);
            li(c, a0, sp0 + 400u);
            c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;
            li(c, a1, sp0 + 528u);
            c.f[0] = reg(c, v0);
            li(c, a2, sp0 + 592u);
            c.budget -= 8;
            c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]); CALL(0x00145540u, 0x002A294Cu);
            ld128((sp0 + 400u) & ~15u, c.r[a2]);
            li(c, a0, reg(c, s4) + 480u);
            ld128((sp0 + 416u) & ~15u, c.r[a1]);
            ld128((sp0 + 432u) & ~15u, c.r[v1]);
            ld128((sp0 + 448u) & ~15u, c.r[v0]);
            st128((sp0 + 528u) & ~15u, c.r[a2]);
            st128((sp0 + 544u) & ~15u, c.r[a1]);
            st128((sp0 + 560u) & ~15u, c.r[v1]);
            st128((sp0 + 576u) & ~15u, c.r[v0]);
            st128((reg(c, s4) + 480u) & ~15u, c.r[a2]);
            ld128((sp0 + 544u) & ~15u, c.r[v0]);
            st128((reg(c, s4) + 496u) & ~15u, c.r[v0]);
            ld128((sp0 + 560u) & ~15u, c.r[v0]);
            st128((reg(c, s4) + 512u) & ~15u, c.r[v0]);
            ld128((sp0 + 576u) & ~15u, c.r[v0]);
            c.budget -= 17;
            st128((reg(c, s4) + 528u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x002A2990u);
            c.budget -= 2;
            c.r[v0].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 29164u)));
        } else {
            ld128((sp0 + 592u) & ~15u, c.r[v0]);
            li(c, a0, reg(c, s4) + 480u);
            st128((reg(c, s4) + 480u) & ~15u, c.r[v0]);
            ld128((sp0 + 608u) & ~15u, c.r[v0]);
            st128((reg(c, s4) + 496u) & ~15u, c.r[v0]);
            ld128((sp0 + 624u) & ~15u, c.r[v0]);
            st128((reg(c, s4) + 512u) & ~15u, c.r[v0]);
            ld128((sp0 + 640u) & ~15u, c.r[v0]);
            c.budget -= 10;
            st128((reg(c, s4) + 528u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x002A29C0u);
            c.r[v0].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 29164u)));
            c.budget -= 1;
        }
        c.budget -= 2;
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
            c.f[19] = c.f[13]; CALL(0x00322D30u, 0x002A2C2Cu);
            li(c, v0, 0u + 1u);
            c.budget -= 3;
            st8((reg(c, gp) - 29164u), static_cast<std::uint8_t>(reg(c, v0)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A29CCu | kUnwind; return true; }
        }
        c.budget -= 2;
        li(c, a0, sp0 + 336u); CALL(0x00322CE0u, 0x002A29D4u);
        c.r[v0].sd[0] = sx(0x00410000u);
        li(c, a1, sp0 + 336u);
        li(c, v0, reg(c, v0) - 30736u);
        li(c, a0, reg(c, s4) + 192u);
        ld128((reg(c, v0)) & ~15u, c.r[t0]);
        ld128((reg(c, v0) + 16u) & ~15u, c.r[a3]);
        ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
        st128((reg(c, a1)) & ~15u, c.r[t0]);
        st128((reg(c, a1) + 16u) & ~15u, c.r[a3]);
        ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
        st128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
        c.budget -= 11;
        st128((reg(c, a1) + 48u) & ~15u, c.r[v0]);
        li(c, t9, ld32((reg(c, s4) + 468u)));
        li(c, t9, ld32((reg(c, t9) + 144u)));
        c.budget -= 5;
        c.r[a2].d[0] = 0ull + 0ull; VCALL(0x002A2A14u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s4].d[0] + 0ull; CALL(0x002A1CD0u, 0x002A2A1Cu);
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
            c.f[19] = c.f[13]; CALL(0x00322D30u, 0x002A2C88u);
            li(c, v0, 0u + 1u);
            c.budget -= 3;
            st8((reg(c, gp) - 29164u), static_cast<std::uint8_t>(reg(c, v0)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A2A28u | kUnwind; return true; }
        }
        c.budget -= 2;
        li(c, a0, sp0 + 272u); CALL(0x00322CE0u, 0x002A2A30u);
        c.r[v0].sd[0] = sx(0x00410000u);
        li(c, a1, sp0 + 272u);
        li(c, v0, reg(c, v0) - 30736u);
        li(c, a0, reg(c, s4) + 192u);
        ld128((reg(c, v0)) & ~15u, c.r[t0]);
        ld128((reg(c, v0) + 16u) & ~15u, c.r[a3]);
        ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
        st128((reg(c, a1)) & ~15u, c.r[t0]);
        st128((reg(c, a1) + 16u) & ~15u, c.r[a3]);
        ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
        st128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
        st128((reg(c, a1) + 48u) & ~15u, c.r[v0]);
        li(c, t9, ld32((reg(c, s4) + 468u)));
        li(c, t9, ld32((reg(c, t9) + 144u)));
        c.budget -= 16;
        c.r[a2].d[0] = 0ull + 0ull; VCALL(0x002A2A70u);
        c.f[1] = ld32((reg(c, s4) + 16872u));
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 6;
        { const bool t = !(c.fcr31 & kFpuCondition); li(c, a1, 0u + 1u);
            if (!t) {
                c.r[a1].d[0] = 0ull + 0ull;
                c.budget -= 1;
            }
        }
        c.budget -= 2;
        li(c, a0, reg(c, s4) + 192u); CALL(0x0028D350u, 0x002A2A94u);
        li(c, t9, ld32((reg(c, s4) + 12u)));
        li(c, a0, sp0 + 256u);
        li(c, t9, ld32((reg(c, t9) + 404u)));
        c.budget -= 5;
        c.r[a1].d[0] = c.r[s4].d[0] + 0ull; VCALL(0x002A2AA8u);
        li(c, v0, sp0 + 256u);
        c.f[12] = ld32((reg(c, v0) + 4u));
        c.budget -= 4;
        li(c, a0, reg(c, s4) + 192u); CALL(0x001F97B0u, 0x002A2AB8u);
        li(c, t9, ld32((reg(c, s4) + 12u)));
        li(c, a0, sp0 + 240u);
        li(c, t9, ld32((reg(c, t9) + 404u)));
        c.budget -= 5;
        c.r[a1].d[0] = c.r[s4].d[0] + 0ull; VCALL(0x002A2ACCu);
        li(c, v0, sp0 + 240u);
        c.f[12] = ld32((reg(c, v0) + 4u));
        c.budget -= 4;
        li(c, a0, reg(c, s4) + 192u); CALL(0x001F9740u, 0x002A2ADCu);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s4].d[0] + 0ull; CALL(0x002A14D0u, 0x002A2AE4u);
        c.f[20] = ld32((reg(c, s4) + 24u));
        li(c, a0, reg(c, s4) + 16224u);
        c.budget -= 4;
        li(c, a1, 0u + 11u); CALL(0x002B3C50u, 0x002A2AF4u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, reg(c, s4) + 16224u);
            c.budget -= 3;
            li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x002A2CA0u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A2B08u | kUnwind; return true; } goto L_002A2B08; } }
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 336u));
            c.budget -= 4;
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A2B08u | kUnwind; return true; }
        } else {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 328u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
L_002A2B08:;
        li(c, a0, reg(c, s4) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x002A2B14u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 288u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
        c.f[0] = ld32((reg(c, s4) + 16968u));
        li(c, a0, reg(c, s4) + 192u);
        c.budget -= 4;
        c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]); CALL(0x001FAB20u, 0x002A2B38u);
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 192u));
        c.f[20] = ld32((sp0 + 64u));
        ld128((sp0 + 176u) & ~15u, c.r[s6]);
        ld128((sp0 + 160u) & ~15u, c.r[s5]);
        ld128((sp0 + 144u) & ~15u, c.r[s4]);
        ld128((sp0 + 128u) & ~15u, c.r[s3]);
        ld128((sp0 + 112u) & ~15u, c.r[s2]);
        ld128((sp0 + 96u) & ~15u, c.r[s1]);
        ld128((sp0 + 80u) & ~15u, c.r[s0]);
        c.budget -= 10;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 768u);  c.pc = to; return true; }
L_002A2B40:;
        c.f[20] = ld32((reg(c, s4) + 24u));
        li(c, a0, reg(c, s4) + 16224u);
        c.budget -= 4;
        li(c, a1, 0u + 11u); CALL(0x002B3C50u, 0x002A2B50u);
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, reg(c, s4) + 16224u);
            c.budget -= 3;
            li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x002A2BA0u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A2B64u | kUnwind; return true; } goto L_002A2B64; } }
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 336u));
            c.budget -= 4;
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A2B64u | kUnwind; return true; }
        } else {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 328u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
L_002A2B64:;
        li(c, a0, reg(c, s4) + 16224u);
        c.budget -= 3;
        li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x002A2B70u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 288u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            c.budget -= 3;
        }
        c.f[0] = ld32((reg(c, s4) + 17200u));
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
        c.budget -= 4;
        { const bool t = 0ull == 0ull; st32((reg(c, s4) + 17200u), c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A2874u | kUnwind; return true; } goto L_002A2874; } }
    }
    c.r[ra].d[0] = ld64((sp0 + 192u));
    c.budget -= 1;
    c.f[20] = ld32((sp0 + 64u));
    ld128((sp0 + 176u) & ~15u, c.r[s6]);
    ld128((sp0 + 160u) & ~15u, c.r[s5]);
    ld128((sp0 + 144u) & ~15u, c.r[s4]);
    ld128((sp0 + 128u) & ~15u, c.r[s3]);
    ld128((sp0 + 112u) & ~15u, c.r[s2]);
    ld128((sp0 + 96u) & ~15u, c.r[s1]);
    ld128((sp0 + 80u) & ~15u, c.r[s0]);
    c.budget -= 10;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 768u);  c.pc = to; return true; }
}

// FUN_002A2DA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CB60, 11D270, 11F118, 137CA0, 137D00, 137DB0, 13B740, 13B780, 13B7A0, 13B800, 2B0C00, 2B0C20, 3239D0, 323E30; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool fighter_limit_rival_distance_002A2DA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 400u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s1]);
    st128((sp0 + 32u) & ~15u, c.r[s0]);
    st32((sp0 + 16u), c.f[24]);
    st32((sp0 + 12u), c.f[23]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    st8((reg(c, a0) + 17424u), static_cast<std::uint8_t>(0u));
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    c.r[v1].d[0] = ld8((reg(c, v1) + combate::sin_entrada));
    c.budget -= 14;
    { const bool t = c.r[v1].d[0] == 0ull; c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            CALL(0x002B0C20u, 0x002A2DE0u);
            c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v0) + 128u)));
            li(c, v1, 0u - 1u);
            c.budget -= 4;
            if (c.r[a0].d[0] == c.r[v1].d[0]) {
                c.budget -= 2;
                c.r[v1].d[0] = 0ull + 0ull;
            } else {
                li(c, v1, reg(c, a0) << 2);
                li(c, v1, reg(c, v1) + reg(c, v0));
                li(c, v1, ld32((reg(c, v1) + 64u)));
                c.budget -= 3;
            }
            c.budget -= 2;
            if (c.r[v1].d[0] == c.r[s1].d[0]) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x002B0C00u, 0x002A2E14u);
                c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v0) + 128u)));
                li(c, v1, 0u - 1u);
                c.budget -= 4;
                if (c.r[a0].d[0] == c.r[v1].d[0]) {
                    c.budget -= 2;
                    c.r[s0].d[0] = 0ull + 0ull;
                } else {
                    li(c, v1, reg(c, a0) << 2);
                    li(c, v1, reg(c, v1) + reg(c, v0));
                    li(c, s0, ld32((reg(c, v1) + 64u)));
                    c.budget -= 3;
                }
                c.budget -= 2;
                if (c.r[s0].d[0] != 0ull) {
                    c.f[4] = ld32((reg(c, s1) + 17656u));
                    li(c, v1, sp0 + 212u);
                    c.f[3] = ld32((reg(c, s1) + 17672u));
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    c.f[2] = ld32((reg(c, s1) + 17648u));
                    li(c, a0, sp0 + 208u);
                    c.f[1] = ld32((reg(c, s1) + 17664u));
                    c.f[0] = ld32((reg(c, gp) - 30420u));
                    c.f[3] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
                    st32((sp0 + 220u), reg(c, v0));
                    st32((reg(c, v1)), c.f[0]);
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
                    st32((sp0 + 216u), c.f[3]);
                    c.budget -= 15;
                    st32((sp0 + 208u), c.f[0]); CALL(0x00323E30u, 0x002A2E7Cu);
                    li(c, a1, ld32((reg(c, s0) + 80u)));
                    c.r[a2].sd[0] = sx(0x3F800000u);
                    li(c, v1, ld32((reg(c, s1) + 80u)));
                    c.f[20] = c.f[0];
                    c.f[0] = ld32((reg(c, gp) - 30420u));
                    st32((sp0 + 336u), 0u);
                    st32((sp0 + 340u), 0u);
                    li(c, v0, sp0 + 228u);
                    st32((sp0 + 344u), 0u);
                    li(c, a0, sp0 + 224u);
                    st32((sp0 + 348u), reg(c, a2));
                    ld128((reg(c, a1) + 48u) & ~15u, c.r[a1]);
                    ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
                    st32((sp0 + 352u), 0u);
                    st32((sp0 + 356u), 0u);
                    st32((sp0 + 360u), 0u);
                    st32((sp0 + 364u), reg(c, a2));
                    st128((sp0 + 336u) & ~15u, c.r[a1]);
                    st128((sp0 + 352u) & ~15u, c.r[v1]);
                    st32((reg(c, v0)), c.f[0]);
                    c.f[3] = ld32((sp0 + 352u));
                    st32((sp0 + 236u), reg(c, a2));
                    c.f[2] = ld32((sp0 + 336u));
                    c.f[1] = ld32((sp0 + 360u));
                    c.f[0] = ld32((sp0 + 344u));
                    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                    st32((sp0 + 224u), c.f[2]);
                    c.budget -= 30;
                    st32((sp0 + 232u), c.f[0]); CALL(0x00323E30u, 0x002A2EF4u);
                    c.f[1] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
                    c.r[v1].sd[0] = sx(0x00470000u);
                    c.f[0] = ld32((reg(c, v1)));
                    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
                    c.budget -= 6;
                    if ((c.fcr31 & kFpuCondition) == 0) {
                        li(c, v0, 0u + 1u);
                        st8((reg(c, s1) + 17424u), static_cast<std::uint8_t>(reg(c, v0)));
                        c.f[22] = 0u;
                        li(c, v0, ld32((reg(c, s0) + 80u)));
                        li(c, v1, ld32((reg(c, s1) + 80u)));
                        c.f[0] = ld32((reg(c, v0) + 48u));
                        c.f[1] = ld32((reg(c, v1) + 48u));
                        c.f[3] = ld32((reg(c, v1) + 56u));
                        c.f[23] = c.f[0] ^ fp::kSign;
                        c.f[24] = c.f[1] ^ fp::kSign;
                        fpu_compare(c, fp::key(c.f[24]) == fp::key(c.f[23]));
                        c.budget -= 13;
                        { const bool t = !(c.fcr31 & kFpuCondition); c.f[2] = ld32((reg(c, v0) + 56u));  if (t) { goto L_002A3038; } }
                        fpu_compare(c, fp::key(c.f[3]) == fp::key(c.f[2]));
                        c.budget -= 3;
                        { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_002A3038; } }
L_002A2F4C:;
                        c.r[v1].sd[0] = sx(0x004C0000u);
                        c.r[v0].sd[0] = sx(0x40490000u);
                        li(c, v1, reg(c, v1) - 26720u);
                        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                        st32((sp0 + 388u), reg(c, v1));
                        li(c, a0, sp0 + 384u);
                        li(c, t9, ld32((reg(c, a0) + 4u)));
                        c.f[0] = reg(c, v0);
                        li(c, t9, ld32((reg(c, t9) + 12u)));
                        c.budget -= 11;
                        c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[22]); VCALL(0x002A2F78u);
                        c.budget -= 2;
                        li(c, a0, sp0 + 80u); CALL(0x00137DB0u, 0x002A2F80u);
                        li(c, a0, sp0 + 80u);
                        c.budget -= 3;
                        li(c, a1, sp0 + 384u); CALL(0x00137D00u, 0x002A2F8Cu);
                        c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
                        c.budget -= 3;
                        li(c, a0, sp0 + 240u); CALL(0x00137CA0u, 0x002A2F98u);
                        c.r[v0].sd[0] = sx(0x3F800000u);
                        li(c, a0, sp0 + 320u);
                        st32((sp0 + 316u), reg(c, v0));
                        li(c, a1, sp0 + 304u);
                        li(c, a2, sp0 + 240u);
                        st32((sp0 + 304u), 0u);
                        st32((sp0 + 312u), c.f[20]);
                        c.budget -= 9;
                        st32((sp0 + 308u), 0u); CALL(0x003239D0u, 0x002A2FBCu);
                        c.r[v1].sd[0] = sx(0x3F800000u);
                        st32((sp0 + 192u), 0u);
                        st32((sp0 + 380u), reg(c, v1));
                        c.f[4] = ld32((reg(c, s1) + 16852u));
                        st32((sp0 + 204u), reg(c, v1));
                        st32((sp0 + 196u), 0u);
                        st32((sp0 + 200u), 0u);
                        ld128((sp0 + 320u) & ~15u, c.r[a0]);
                        ld128((sp0 + 192u) & ~15u, c.r[v1]);
                        st32((sp0 + 368u), 0u);
                        st32((sp0 + 372u), 0u);
                        st32((sp0 + 376u), 0u);
                        st128((sp0 + 368u) & ~15u, c.r[a0]);
                        st128((reg(c, s1) + 16848u) & ~15u, c.r[v1]);
                        c.f[2] = ld32((sp0 + 368u));
                        c.f[3] = ld32((reg(c, gp) - 30608u));
                        c.f[1] = ld32((sp0 + 372u));
                        c.f[0] = ld32((sp0 + 376u));
                        st32((reg(c, s1) + 16860u), c.f[3]);
                        st32((reg(c, s1) + 16852u), c.f[4]);
                        c.f[3] = ld32((reg(c, s1) + 17664u));
                        c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
                        st32((reg(c, s1) + 17664u), c.f[2]);
                        c.f[2] = ld32((reg(c, s1) + 17668u));
                        c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
                        st32((reg(c, s1) + 17668u), c.f[1]);
                        c.f[1] = ld32((reg(c, s1) + 17672u));
                        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                        st32((reg(c, s1) + 17672u), c.f[0]);
                        c.budget -= 31;
                        c.r[ra].d[0] = ld64((sp0 + 64u));
                        c.f[24] = ld32((sp0 + 16u));
                        ld128((sp0 + 48u) & ~15u, c.r[s1]);
                        c.f[23] = ld32((sp0 + 12u));
                        ld128((sp0 + 32u) & ~15u, c.r[s0]);
                        c.f[22] = ld32((sp0 + 8u));
                        c.f[21] = ld32((sp0 + 4u));
                        c.f[20] = ld32((sp0));
                        c.budget -= 9;
                        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 400u);  c.pc = to; return true; }
L_002A3038:;
                        c.f[13] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
                        c.r[v0].sd[0] = sx(0x3F800000u);
                        li(c, a0, sp0 + 160u);
                        c.f[15] = reg(c, v0);
                        c.f[14] = 0u;
                        c.budget -= 7;
                        c.f[12] = fp::ee::sub(c.fcr31, c.f[23], c.f[24]); CALL(0x0013B800u, 0x002A3054u);
                        c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
                        c.budget -= 3;
                        li(c, a0, sp0 + 176u); CALL(0x0013B7A0u, 0x002A3060u);
                        c.r[v0].sd[0] = sx(0xBF800000u);
                        li(c, a0, sp0 + 144u);
                        c.f[13] = reg(c, v0);
                        c.f[12] = 0u;
                        c.r[v0].sd[0] = sx(0x3F800000u);
                        c.f[15] = reg(c, v0);
                        c.budget -= 8;
                        c.f[14] = c.f[12]; CALL(0x0013B800u, 0x002A3080u);
                        c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
                        c.budget -= 3;
                        li(c, a0, sp0 + 176u); CALL(0x0013B780u, 0x002A308Cu);
                        st32((sp0 + 396u), c.f[0]);
                        li(c, a0, sp0 + 396u);
                        li(c, a1, reg(c, gp) - 30424u);
                        c.budget -= 5;
                        li(c, a2, reg(c, gp) - 30428u); CALL(0x0013B740u, 0x002A30A0u);
                        st32((sp0 + 396u), c.f[0]);
                        c.budget -= 3;
                        c.f[12] = c.f[0]; CALL(0x0011D270u, 0x002A30ACu);
                        c.f[21] = c.f[0];
                        c.budget -= 3;
                        c.f[12] = c.f[21]; CALL(0x0011F118u, 0x002A30B8u);
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0011CB60u, 0x002A30C0u);
                        c.budget -= 2;
                        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A2F4Cu | kUnwind; return true; } goto L_002A2F4C; } }
                        fpu_compare(c, fp::key(c.f[23]) < fp::key(c.f[24]));
                        c.budget -= 3;
                        if ((c.fcr31 & kFpuCondition) == 0) {
                            c.budget -= 2;
                            c.f[22] = c.f[21];
                        } else {
                            c.f[21] = c.f[21] ^ fp::kSign;
                            c.f[22] = c.f[21];
                            c.budget -= 2;
                        }
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A2F4Cu | kUnwind; return true; } goto L_002A2F4C; } }
                    }
                }
            }
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.budget -= 1;
    c.f[24] = ld32((sp0 + 16u));
    ld128((sp0 + 48u) & ~15u, c.r[s1]);
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 32u) & ~15u, c.r[s0]);
    c.f[22] = ld32((sp0 + 8u));
    c.f[21] = ld32((sp0 + 4u));
    c.f[20] = ld32((sp0));
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 400u);  c.pc = to; return true; }
}

// FUN_002A3120: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_002A3120(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 16u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0xBF800000u);
    st32((sp0 + 4u), reg(c, v1));
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0), 0u);
    st32((sp0 + 12u), reg(c, v1));
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    c.budget -= 9;
    { const bool t = c.r[v1].d[0] == 0ull; st32((sp0 + 8u), 0u);
        if (!t) {
            c.r[a2].d[0] = ld16((reg(c, v1)));
            li(c, v1, 0u + 1u);
            c.budget -= 4;
            if (c.r[a2].d[0] == c.r[v1].d[0]) {
                c.r[v1].d[0] = ld8((reg(c, a1) + 17408u));
                c.budget -= 3;
                if (c.r[v1].d[0] != 0ull) {
                    ld128((reg(c, a1) + 17392u) & ~15u, c.r[v1]);
                    st128((sp0) & ~15u, c.r[v1]);
                    c.budget -= 2;
                }
            }
        }
    }
    st32((reg(c, a0)), 0u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((reg(c, a0) + 4u), 0u);
    st32((reg(c, a0) + 8u), 0u);
    st32((reg(c, a0) + 12u), reg(c, v1));
    ld128((sp0) & ~15u, c.r[v1]);
    st128((reg(c, a0)) & ~15u, c.r[v1]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 16u);  c.pc = to; return true; }
}

// ---- bloque 87 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// FUN_002A3190: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_002A3190(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 16u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 12u), reg(c, v1));
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    st32((sp0), 0u);
    st32((sp0 + 4u), 0u);
    c.budget -= 8;
    { const bool t = c.r[v1].d[0] == 0ull; st32((sp0 + 8u), 0u);
        if (!t) {
            c.r[a2].d[0] = ld16((reg(c, v1)));
            li(c, v1, 0u + 1u);
            c.budget -= 4;
            if (c.r[a2].d[0] == c.r[v1].d[0]) {
                c.r[v1].d[0] = ld8((reg(c, a1) + 17408u));
                c.budget -= 3;
                if (c.r[v1].d[0] != 0ull) {
                    ld128((reg(c, a1) + 17376u) & ~15u, c.r[v1]);
                    st128((sp0) & ~15u, c.r[v1]);
                    c.budget -= 2;
                }
            }
        }
    }
    st32((reg(c, a0)), 0u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((reg(c, a0) + 4u), 0u);
    st32((reg(c, a0) + 8u), 0u);
    st32((reg(c, a0) + 12u), reg(c, v1));
    ld128((sp0) & ~15u, c.r[v1]);
    st128((reg(c, a0)) & ~15u, c.r[v1]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 16u);  c.pc = to; return true; }
}

// FUN_002A3200: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 146EA0, 160590, 165350, 2A36F0, 2AFA30, 2B0C20. Evidencia: traduccion. Confianza: baja.
bool vec_func_002A3200(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 336u); sp0 = reg(c, sp);
    st64((sp0 + 144u), c.r[ra].d[0]);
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
    st8((reg(c, a0) + 17408u), static_cast<std::uint8_t>(0u));
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    li(c, s0, ld32((reg(c, v1) + combate::escenario)));
    c.budget -= 17;
    { const bool t = c.r[s0].d[0] == 0ull; c.f[20] = c.f[12];
        if (!t) {
            c.r[a1].d[0] = ld16((reg(c, s0) + 448u));
            c.r[v1].sd[0] = sx(0x00490000u);
            li(c, v0, ld32((reg(c, s4) + 80u)));
            li(c, v1, reg(c, v1) - 23840u);
            li(c, a0, reg(c, a1) << 1);
            li(c, a0, reg(c, a0) + reg(c, a1));
            li(c, a2, reg(c, v0) + 48u);
            li(c, a0, reg(c, a0) << 2);
            li(c, a3, reg(c, v1) + reg(c, a0));
            c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 8u)));
            c.f[0] = ld32((reg(c, v0) + 48u));
            c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3))));
            c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 2u)));
            c.f[1] = reg(c, a0);
            c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 10u)));
            c.f[2] = reg(c, a1);
            c.f[4] = fp::cvt_s_w(c.f[1]);
            c.f[2] = fp::cvt_s_w(c.f[2]);
            c.f[1] = reg(c, v1);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[2]));
            c.f[3] = fp::cvt_s_w(c.f[1]);
            c.f[0] = reg(c, v0);
            c.budget -= 25;
            { const bool t = (c.fcr31 & kFpuCondition) != 0; c.f[1] = fp::cvt_s_w(c.f[0]);
                if (t) {
                    c.budget -= 2;
                    st32((reg(c, a2)), c.f[2]);
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x002A32A8u | kUnwind; return true; }
                }
            }
            c.f[0] = ld32((reg(c, a2)));
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[3]));
            c.budget -= 4;
            if (!(c.fcr31 & kFpuCondition)) {
                c.budget -= 2;
                st32((reg(c, a2)), c.f[3]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x002A32B8u | kUnwind; return true; }
            }
            c.f[0] = ld32((reg(c, a2) + 8u));
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[4]));
            c.budget -= 4;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.budget -= 2;
                st32((reg(c, a2) + 8u), c.f[4]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x002A32C8u | kUnwind; return true; }
            }
            c.f[0] = ld32((reg(c, a2) + 8u));
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
            c.budget -= 4;
            if (!(c.fcr31 & kFpuCondition)) {
                c.budget -= 2;
                st32((reg(c, a2) + 8u), c.f[1]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x002A32D8u | kUnwind; return true; }
            }
            c.r[v0].d[0] = ld8((reg(c, s4) + 17072u));
            c.budget -= 3;
            if (c.r[v0].d[0] == 0ull) {
                st8((reg(c, s4) + 17080u), static_cast<std::uint8_t>(0u));
                li(c, v0, 0u + 1u);
                st8((reg(c, s4) + 17081u), static_cast<std::uint8_t>(reg(c, v0)));
                c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                li(c, v1, ld32((reg(c, s4) + 80u)));
                c.r[v0].sd[0] = sx(0x3F800000u);
                li(c, a1, sp0 + 224u);
                li(c, a2, sp0 + 332u);
                li(c, a3, sp0 + 328u);
                st32((sp0 + 236u), reg(c, v0));
                st32((sp0 + 224u), 0u);
                st32((sp0 + 228u), 0u);
                st32((sp0 + 232u), 0u);
                ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
                c.budget -= 16;
                st128((sp0 + 224u) & ~15u, c.r[v0]); CALL(0x00165350u, 0x002A3324u);
                li(c, a2, ld32((sp0 + 332u)));
                c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
                li(c, a3, ld32((sp0 + 328u)));
                c.budget -= 5;
                c.r[a0].d[0] = c.r[s4].d[0] + 0ull; CALL(0x002A36F0u, 0x002A3338u);
                c.budget -= 2;
                { const bool t = 0ull == 0ull; c.r[v1].d[0] = ld8((reg(c, s4) + 17080u));  if (t) { goto L_002A3390; } }
            }
            li(c, v1, ld32((reg(c, s4) + 80u)));
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            li(c, a1, sp0 + 208u);
            li(c, a2, sp0 + 324u);
            li(c, a3, sp0 + 320u);
            st32((sp0 + 220u), reg(c, v0));
            st32((sp0 + 208u), 0u);
            st32((sp0 + 212u), 0u);
            st32((sp0 + 216u), 0u);
            ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
            c.budget -= 13;
            st128((sp0 + 208u) & ~15u, c.r[v0]); CALL(0x00165350u, 0x002A3374u);
            li(c, a2, ld32((sp0 + 324u)));
            c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
            li(c, a3, ld32((sp0 + 320u)));
            c.budget -= 5;
            c.r[a0].d[0] = c.r[s4].d[0] + 0ull; CALL(0x002A36F0u, 0x002A3388u);
            st8((reg(c, s4) + 17080u), static_cast<std::uint8_t>(reg(c, v0)));
            c.budget -= 1;
        }
    }
    c.r[v1].d[0] = ld8((reg(c, s4) + 17080u));
    c.budget -= 1;
L_002A3390:;
    c.budget -= 2;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002A33B4u | kUnwind; return true; }
    } else {
        c.r[v1].d[0] = ld8((reg(c, s4) + 17219u));
        c.budget -= 3;
        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_002A36AC; } }
        c.r[v1].d[0] = ld8((reg(c, s4) + 17299u));
        c.budget -= 3;
        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_002A36AC; } }
        c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        c.budget -= 1;
    }
L_002A33B4:;
    c.budget -= 2;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        st32((reg(c, s4) + 16832u), 0u);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002A3420u | kUnwind; return true; }
    } else {
        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s4) + 16964u)));
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            li(c, a1, ld32((reg(c, s4) + 80u)));
            c.r[v1].sd[0] = sx(0x3DCC0000u);
            c.r[a0].d[0] = c.r[v1].d[0] | 52429ull;
            c.r[v1].sd[0] = sx(0x41A00000u);
            c.f[4] = ld32((reg(c, s4) + 16832u));
            c.f[3] = 0u;
            c.f[2] = reg(c, a0);
            c.f[1] = ld32((reg(c, a1) + 52u));
            c.f[0] = reg(c, v1);
            c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[1]);
            c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[20]);
            st32((reg(c, a1) + 52u), c.f[1]);
            c.f[1] = ld32((reg(c, s4) + 16832u));
            c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[1]);
            c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[20]);
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 19;
            { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s4) + 16832u), c.f[1]);
                if (!t) {
                    c.budget -= 2;
                    st32((reg(c, s4) + 16832u), c.f[0]);
                }
            }
        } else {
            st32((reg(c, s4) + 16832u), 0u);
            c.budget -= 1;
        }
    }
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    c.f[1] = 0u;
    li(c, s0, ld32((reg(c, v1) + combate::escenario)));
    c.budget -= 5;
    if (c.r[s0].d[0] != 0ull) {
        c.r[a1].d[0] = ld16((reg(c, s0) + 448u));
        c.r[v1].sd[0] = sx(0x00490000u);
        li(c, v1, reg(c, v1) - 23840u);
        li(c, a0, reg(c, a1) << 1);
        li(c, a0, reg(c, a0) + reg(c, a1));
        li(c, a0, reg(c, a0) << 2);
        li(c, v1, reg(c, v1) + reg(c, a0));
        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v1) + 6u)));
        c.f[0] = reg(c, v1);
        c.f[1] = fp::cvt_s_w(c.f[0]);
        c.budget -= 11;
    }
    li(c, v1, ld32((reg(c, s4) + 80u)));
    c.f[0] = ld32((reg(c, v1) + 52u));
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 5;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.r[ra].d[0] = ld64((sp0 + 144u));
        c.budget -= 1;
        c.f[20] = ld32((sp0));
        ld128((sp0 + 128u) & ~15u, c.r[s7]);
        ld128((sp0 + 112u) & ~15u, c.r[s6]);
        ld128((sp0 + 96u) & ~15u, c.r[s5]);
        ld128((sp0 + 80u) & ~15u, c.r[s4]);
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 11;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    { const bool t = c.r[s0].d[0] == 0ull; c.r[s3].d[0] = 0ull + 0ull;
        if (!t) {
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 192u), 0u);
            st32((sp0 + 204u), reg(c, v0));
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            st32((sp0 + 196u), 0u);
            li(c, a1, sp0 + 192u);
            st32((sp0 + 200u), 0u);
            li(c, a2, sp0 + 316u);
            ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
            li(c, a3, sp0 + 312u);
            c.budget -= 12;
            st128((sp0 + 192u) & ~15u, c.r[v0]); CALL(0x00165350u, 0x002A34ACu);
            li(c, a2, ld32((sp0 + 316u)));
            c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
            li(c, a3, ld32((sp0 + 312u)));
            c.budget -= 5;
            c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002A36F0u, 0x002A34C0u);
            c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((sp0 + 316u)));
            c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((sp0 + 312u)));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00160590u, 0x002A34D0u);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                li(c, s0, ld32((reg(c, v0))));
                c.budget -= 3;
                if (c.r[s0].d[0] != 0ull) {
                    li(c, a2, ld32((reg(c, s4) + 80u)));
                    c.r[v1].sd[0] = sx(0xC3960000u);
                    li(c, a1, sp0 + 292u);
                    c.r[a0].sd[0] = sx(0x3F800000u);
                    c.f[0] = reg(c, v1);
                    st32((sp0 + 288u), 0u);
                    st32((reg(c, a1)), 0u);
                    st32((sp0 + 296u), 0u);
                    st32((sp0 + 300u), reg(c, a0));
                    ld128((reg(c, a2) + 48u) & ~15u, c.r[v1]);
                    st128((sp0 + 288u) & ~15u, c.r[v1]);
                    c.f[1] = ld32((reg(c, a1)));
                    st32((sp0 + 272u), 0u);
                    st32((sp0 + 276u), 0u);
                    c.f[4] = ld32((sp0 + 288u));
                    st32((sp0 + 280u), 0u);
                    st32((sp0 + 284u), reg(c, a0));
                    st128((sp0 + 272u) & ~15u, c.r[v1]);
                    c.f[5] = ld32((sp0 + 272u));
                    st32((sp0 + 268u), reg(c, a0));
                    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                    st32((reg(c, a1)), c.f[0]);
                    c.f[3] = ld32((sp0 + 276u));
                    c.f[2] = ld32((sp0 + 292u));
                    c.f[1] = ld32((sp0 + 280u));
                    c.f[0] = ld32((sp0 + 296u));
                    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
                    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                    st32((sp0 + 256u), c.f[4]);
                    st32((sp0 + 260u), c.f[2]);
                    st32((sp0 + 264u), c.f[0]);
                    c.r[v1].d[0] = ld16((reg(c, s0)));
                    li(c, s2, ld32((reg(c, s0) + 4u)));
                    c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
                    c.budget -= 37;
                    { const bool t = c.r[at].d[0] == 0ull; c.r[s1].d[0] = 0ull + 0ull;
                        if (!t) {
                            li(c, s5, sp0 + 244u);
                            li(c, s6, sp0 + 248u);
                            li(c, s7, sp0 + 252u);
                            c.budget -= 3;
                            { bool again;
                            do {
                                c.r[v1].d[0] = ld16((reg(c, s2) + 70u));
                                c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
                                c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
                                c.budget -= 5;
                                if (c.r[v1].d[0] == 0ull) {
                                    li(c, a0, ld32((reg(c, s2) + 64u)));
                                    c.r[v1].sd[0] = sx(0x00010000u);
                                    c.r[v1].d[0] = c.r[a0].d[0] & c.r[v1].d[0];
                                    c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
                                    c.budget -= 6;
                                    if (c.r[v1].d[0] != 0ull) {
                                        c.r[v0].sd[0] = sx(0x3F800000u);
                                        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                                        st32((reg(c, s7)), reg(c, v0));
                                        li(c, a1, sp0 + 288u);
                                        li(c, a2, sp0 + 272u);
                                        li(c, a3, sp0 + 240u);
                                        li(c, t0, sp0 + 256u);
                                        st32((sp0 + 240u), 0u);
                                        st32((reg(c, s5)), 0u);
                                        c.budget -= 11;
                                        st32((reg(c, s6)), 0u); CALL(0x00146EA0u, 0x002A35DCu);
                                        c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
                                        c.budget -= 3;
                                        if (c.r[v1].d[0] != 0ull) {
                                            c.f[0] = ld32((sp0 + 244u));
                                            li(c, v1, ld32((reg(c, s4) + 80u)));
                                            c.r[s3].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                                            c.budget -= 5;
                                            st32((reg(c, v1) + 52u), c.f[0]);
                                            break;
                                        }
                                    }
                                }
                                li(c, v1, reg(c, s1) + 1u);
                                c.r[s1].d[0] = c.r[v1].d[0] & 65535ull;
                                c.r[v1].d[0] = ld16((reg(c, s0)));
                                c.r[v1].d[0] = c.r[s1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                                c.budget -= 6;
                                again = c.r[v1].d[0] != 0ull; li(c, s2, reg(c, s2) + 96u);
                                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A3584u | kUnwind; return true; } }
                            } while (again); }
                        }
                    }
                }
            }
        }
    }
    c.r[v1].d[0] = c.r[s3].d[0] & 255ull;
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.r[ra].d[0] = ld64((sp0 + 144u));
        c.budget -= 1;
        c.f[20] = ld32((sp0));
        ld128((sp0 + 128u) & ~15u, c.r[s7]);
        ld128((sp0 + 112u) & ~15u, c.r[s6]);
        ld128((sp0 + 96u) & ~15u, c.r[s5]);
        ld128((sp0 + 80u) & ~15u, c.r[s4]);
        ld128((sp0 + 64u) & ~15u, c.r[s3]);
        ld128((sp0 + 48u) & ~15u, c.r[s2]);
        ld128((sp0 + 32u) & ~15u, c.r[s1]);
        ld128((sp0 + 16u) & ~15u, c.r[s0]);
        c.budget -= 11;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s4].d[0] + 0ull; CALL(0x002B0C20u, 0x002A3628u);
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    c.r[a2].d[0] = ld16((reg(c, v0) + 60u));
    li(c, v0, ld32((reg(c, v1) + combate::escenario)));
    c.r[a1].d[0] = ld16((reg(c, v0) + 448u));
    c.budget -= 6;
    li(c, a0, sp0 + 176u); CALL(0x002AFA30u, 0x002A3640u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    ld128((sp0 + 176u) & ~15u, c.r[a2]);
    li(c, a1, ld32((reg(c, s4) + 80u)));
    st32((sp0 + 172u), reg(c, v1));
    st32((sp0 + 160u), 0u);
    li(c, v1, 0u + 1u);
    st32((sp0 + 164u), 0u);
    st32((sp0 + 168u), 0u);
    ld128((sp0 + 160u) & ~15u, c.r[a0]);
    st128((reg(c, a1) + 48u) & ~15u, c.r[a2]);
    st32((reg(c, s4) + 16832u), 0u);
    st128((reg(c, s4) + 16848u) & ~15u, c.r[a0]);
    c.f[0] = ld32((reg(c, gp) - 30608u));
    st32((reg(c, s4) + 16860u), c.f[0]);
    st8((reg(c, s4) + 17080u), static_cast<std::uint8_t>(reg(c, v1)));
    c.budget -= 17;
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
    c.budget -= 11;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 336u);  c.pc = to; return true; }
L_002A36AC:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v1].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A33B4u | kUnwind; return true; } goto L_002A33B4; } }
}

// FUN_002A36F0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 146EA0, 160590, 2B3C50. Evidencia: traduccion. Confianza: baja.
bool vec_func_002A36F0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 320u); sp0 = reg(c, sp);
    c.r[v0].d[0] = c.r[a2].d[0] << 48;
    st64((sp0 + 128u), c.r[ra].d[0]);
    c.r[a2].d[0] = c.r[a3].d[0] << 48;
    st128((sp0 + 112u) & ~15u, c.r[s6]);
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    c.r[a2].d[0] = static_cast<std::uint64_t>(c.r[a2].sd[0] >> 48);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    c.r[a0].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 18;
    st32((sp0), c.f[20]); CALL(0x00160590u, 0x002A3738u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        li(c, s1, ld32((reg(c, v0))));
        c.budget -= 3;
        if (c.r[s1].d[0] != 0ull) {
            c.r[v0].d[0] = ld8((reg(c, s4) + 17408u));
            c.budget -= 3;
            if (c.r[v0].d[0] == 0ull) {
                li(c, a3, ld32((reg(c, s4) + 80u)));
                c.r[v0].sd[0] = sx(0x42C80000u);
                li(c, a2, sp0 + 308u);
                c.r[a1].sd[0] = sx(0x3F800000u);
                c.r[v1].sd[0] = sx(0xC0400000u);
                li(c, a0, sp0 + 292u);
                c.f[2] = reg(c, v0);
                c.f[0] = reg(c, v1);
                st32((sp0 + 304u), 0u);
                st32((reg(c, a2)), 0u);
                st32((sp0 + 312u), 0u);
                st32((sp0 + 316u), reg(c, a1));
                ld128((reg(c, a3) + 48u) & ~15u, c.r[v0]);
                st128((sp0 + 304u) & ~15u, c.r[v0]);
                c.f[1] = ld32((reg(c, a2)));
                st32((sp0 + 288u), 0u);
                st32((reg(c, a0)), 0u);
                c.f[3] = ld32((sp0 + 304u));
                st32((sp0 + 296u), 0u);
                st32((sp0 + 300u), reg(c, a1));
                st128((sp0 + 288u) & ~15u, c.r[v0]);
                c.f[5] = ld32((reg(c, a0)));
                st32((sp0 + 284u), reg(c, a1));
                c.f[6] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                c.f[4] = ld32((sp0 + 288u));
                c.f[5] = fp::ee::add(c.fcr31, c.f[5], c.f[2]);
                st32((reg(c, a2)), c.f[6]);
                c.f[4] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
                st32((reg(c, a0)), c.f[5]);
                c.f[1] = ld32((sp0 + 296u));
                c.f[0] = ld32((sp0 + 312u));
                c.f[2] = ld32((sp0 + 308u));
                c.f[3] = ld32((sp0 + 292u));
                st32((sp0 + 272u), c.f[4]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                c.f[1] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                st32((sp0 + 280u), c.f[0]);
                st32((sp0 + 276u), c.f[1]);
                c.r[v0].d[0] = ld16((reg(c, s1)));
                li(c, s3, ld32((reg(c, s1) + 4u)));
                c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 43;
                { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull + 0ull;
                    if (!t) {
                        li(c, s0, sp0 + 260u);
                        li(c, s5, sp0 + 264u);
                        li(c, s6, sp0 + 268u);
                        c.budget -= 3;
                        { bool again;
                        do {
                            c.r[v0].d[0] = ld16((reg(c, s3) + 70u));
                            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                            c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                            c.budget -= 5;
                            if (c.r[v0].d[0] == 0ull) {
                                li(c, v1, ld32((reg(c, s3) + 64u)));
                                c.r[v0].sd[0] = sx(0x00010000u);
                                c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
                                c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                                c.budget -= 6;
                                if (c.r[v0].d[0] != 0ull) {
                                    c.r[v0].sd[0] = sx(0x3F800000u);
                                    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                                    st32((reg(c, s6)), reg(c, v0));
                                    li(c, a1, sp0 + 304u);
                                    li(c, a2, sp0 + 288u);
                                    li(c, a3, sp0 + 256u);
                                    li(c, t0, sp0 + 272u);
                                    st32((sp0 + 256u), 0u);
                                    st32((reg(c, s0)), 0u);
                                    c.budget -= 11;
                                    st32((reg(c, s5)), 0u); CALL(0x00146EA0u, 0x002A3868u);
                                    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                                    c.budget -= 3;
                                    if (c.r[v0].d[0] != 0ull) {
                                        li(c, v0, 0u + 1u);
                                        st32((sp0 + 240u), 0u);
                                        st8((reg(c, s4) + 17408u), static_cast<std::uint8_t>(reg(c, v0)));
                                        c.r[v0].sd[0] = sx(0x3F800000u);
                                        st32((sp0 + 244u), 0u);
                                        st32((sp0 + 252u), reg(c, v0));
                                        ld128((sp0 + 256u) & ~15u, c.r[v0]);
                                        st128((reg(c, s4) + 17376u) & ~15u, c.r[v0]);
                                        ld128((reg(c, s3) + 48u) & ~15u, c.r[v0]);
                                        st128((reg(c, s4) + 17392u) & ~15u, c.r[v0]);
                                        li(c, v0, ld32((reg(c, gp) - 28968u)));
                                        li(c, v0, ld32((reg(c, v0) + combate::escenario)));
                                        c.budget -= 14;
                                        { const bool t = c.r[v0].d[0] == 0ull; st32((sp0 + 248u), 0u);
                                            if (!t) {
                                                c.r[a0].d[0] = ld16((reg(c, v0) + 448u));
                                                li(c, v1, reg(c, a0) << 2);
                                                c.r[v0].sd[0] = sx(0x00490000u);
                                                li(c, v1, reg(c, v1) + reg(c, a0));
                                                li(c, v0, reg(c, v0) - 18416u);
                                                li(c, v1, reg(c, v1) << 1);
                                                li(c, v1, reg(c, v1) + reg(c, a0));
                                                li(c, v1, reg(c, v1) << 4);
                                                li(c, v0, reg(c, v0) + reg(c, v1));
                                                ld128((reg(c, v0)) & ~15u, c.r[v0]);
                                                st128((sp0 + 240u) & ~15u, c.r[v0]);
                                                c.budget -= 11;
                                            }
                                        }
                                        c.f[20] = ld32((reg(c, s4) + 24u));
                                        li(c, a0, reg(c, s4) + 16224u);
                                        c.budget -= 4;
                                        li(c, a1, 0u + 11u); CALL(0x002B3C50u, 0x002A38E8u);
                                        c.budget -= 2;
                                        if (c.r[v0].d[0] == 0ull) {
                                            li(c, a0, reg(c, s4) + 16224u);
                                            c.budget -= 3;
                                            li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x002A3B00u);
                                            c.budget -= 2;
                                            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A38FCu | kUnwind; return true; } goto L_002A38FC; } }
                                            c.r[v0].sd[0] = sx(0x00470000u);
                                            c.f[0] = ld32((reg(c, v0) - 336u));
                                            c.budget -= 4;
                                            { const bool t = 0ull == 0ull; c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A38FCu | kUnwind; return true; } goto L_002A38FC; } }
                                        }
                                        c.r[v0].sd[0] = sx(0x00470000u);
                                        c.f[0] = ld32((reg(c, v0) - 328u));
                                        c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                                        c.budget -= 3;
L_002A38FC:;
                                        li(c, a0, reg(c, s4) + 16224u);
                                        c.budget -= 3;
                                        li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x002A3908u);
                                        c.budget -= 2;
                                        if (c.r[v0].d[0] != 0ull) {
                                            c.r[v0].sd[0] = sx(0x00470000u);
                                            c.f[0] = ld32((reg(c, v0) - 288u));
                                            c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                                            c.budget -= 3;
                                        }
                                        c.r[v0].sd[0] = sx(0x3E4C0000u);
                                        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
                                        c.f[2] = reg(c, v0);
                                        c.f[3] = ld32((sp0 + 240u));
                                        c.f[4] = ld32((reg(c, s4) + 17776u));
                                        c.r[v0].sd[0] = sx(0x3F800000u);
                                        c.f[7] = fp::ee::mul(c.fcr31, c.f[2], c.f[20]);
                                        st32((sp0 + 156u), reg(c, v0));
                                        c.f[2] = 0u;
                                        c.f[1] = ld32((sp0 + 244u));
                                        c.f[5] = ld32((reg(c, s4) + 17780u));
                                        c.f[0] = ld32((sp0 + 248u));
                                        c.f[6] = ld32((reg(c, s4) + 17784u));
                                        c.f[3] = fp::ee::sub(c.fcr31, c.f[3], c.f[4]);
                                        c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[4]);
                                        c.f[3] = fp::ee::madd(c.fcr31, c.facc, c.f[7], c.f[3]);
                                        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[5]);
                                        c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[5]);
                                        c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[7], c.f[1]);
                                        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[6]);
                                        c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[6]);
                                        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[7], c.f[0]);
                                        st32((sp0 + 144u), c.f[3]);
                                        st32((sp0 + 148u), c.f[1]);
                                        st32((sp0 + 152u), c.f[0]);
                                        ld128((sp0 + 144u) & ~15u, c.r[v0]);
                                        c.budget -= 28;
                                        st128((reg(c, s4) + 17776u) & ~15u, c.r[v0]);
                                        break;
                                    }
                                }
                            }
                            li(c, v0, reg(c, s2) + 1u);
                            c.r[s2].d[0] = c.r[v0].d[0] & 65535ull;
                            c.r[v0].d[0] = ld16((reg(c, s1)));
                            c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                            c.budget -= 6;
                            again = c.r[v0].d[0] != 0ull; li(c, s3, reg(c, s3) + 96u);
                            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A3810u | kUnwind; return true; } }
                        } while (again); }
                    }
                }
            }
            li(c, v1, ld32((reg(c, s4) + 80u)));
            li(c, a1, sp0 + 228u);
            c.r[a0].sd[0] = sx(0x3F800000u);
            li(c, v0, sp0 + 212u);
            st32((sp0 + 224u), 0u);
            st32((reg(c, a1)), 0u);
            st32((sp0 + 232u), 0u);
            st32((sp0 + 236u), reg(c, a0));
            ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
            st128((sp0 + 224u) & ~15u, c.r[v1]);
            st32((sp0 + 208u), 0u);
            c.f[5] = ld32((reg(c, a1)));
            st32((reg(c, v0)), 0u);
            c.f[0] = ld32((sp0 + 232u));
            st32((sp0 + 216u), 0u);
            c.f[2] = ld32((sp0 + 224u));
            st32((sp0 + 220u), reg(c, a0));
            st128((sp0 + 208u) & ~15u, c.r[v1]);
            c.f[6] = ld32((reg(c, s4) + 17108u));
            c.f[1] = ld32((sp0 + 216u));
            c.f[3] = ld32((sp0 + 208u));
            c.f[4] = ld32((reg(c, v0)));
            c.f[5] = fp::ee::add(c.fcr31, c.f[5], c.f[6]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            st32((reg(c, a1)), c.f[5]);
            c.f[1] = ld32((reg(c, s4) + 17112u));
            c.f[3] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
            c.f[2] = ld32((sp0 + 228u));
            c.f[1] = fp::ee::add(c.fcr31, c.f[4], c.f[1]);
            st32((sp0 + 204u), reg(c, a0));
            st32((sp0 + 200u), c.f[0]);
            st32((reg(c, v0)), c.f[1]);
            c.f[0] = ld32((sp0 + 212u));
            st32((sp0 + 192u), c.f[3]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[2]);
            st32((sp0 + 196u), c.f[0]);
            c.r[v0].d[0] = ld16((reg(c, s1)));
            li(c, s5, ld32((reg(c, s1) + 4u)));
            c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 41;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s3].d[0] = 0ull + 0ull;
                if (!t) {
                    li(c, s2, sp0 + 180u);
                    li(c, s0, sp0 + 184u);
                    li(c, s6, sp0 + 188u);
                    c.budget -= 3;
                    { bool again;
                    do {
                        c.r[v0].d[0] = ld16((reg(c, s5) + 70u));
                        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                        c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                        c.budget -= 5;
                        if (c.r[v0].d[0] == 0ull) {
                            li(c, v1, ld32((reg(c, s5) + 64u)));
                            c.r[v0].sd[0] = sx(0x00010000u);
                            c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
                            c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                            c.budget -= 6;
                            if (c.r[v0].d[0] != 0ull) {
                                c.r[v0].sd[0] = sx(0x3F800000u);
                                c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
                                st32((reg(c, s6)), reg(c, v0));
                                li(c, a1, sp0 + 224u);
                                li(c, a2, sp0 + 208u);
                                li(c, a3, sp0 + 176u);
                                li(c, t0, sp0 + 192u);
                                st32((sp0 + 176u), 0u);
                                st32((reg(c, s2)), 0u);
                                c.budget -= 11;
                                st32((reg(c, s0)), 0u); CALL(0x00146EA0u, 0x002A3AACu);
                                c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                                c.budget -= 3;
                                if (c.r[v0].d[0] != 0ull) {
                                    ld128((reg(c, s5) + 48u) & ~15u, c.r[v1]);
                                    li(c, v0, 0u + 1u);
                                    st128((reg(c, s4) + 17088u) & ~15u, c.r[v1]);
                                    li(c, v1, ld32((reg(c, s4) + 80u)));
                                    c.f[0] = ld32((sp0 + 180u));
                                    c.budget -= 7;
                                    st32((reg(c, v1) + 52u), c.f[0]);
                                    c.r[ra].d[0] = ld64((sp0 + 128u));
                                    c.f[20] = ld32((sp0));
                                    ld128((sp0 + 112u) & ~15u, c.r[s6]);
                                    ld128((sp0 + 96u) & ~15u, c.r[s5]);
                                    ld128((sp0 + 80u) & ~15u, c.r[s4]);
                                    ld128((sp0 + 64u) & ~15u, c.r[s3]);
                                    ld128((sp0 + 48u) & ~15u, c.r[s2]);
                                    ld128((sp0 + 32u) & ~15u, c.r[s1]);
                                    ld128((sp0 + 16u) & ~15u, c.r[s0]);
                                    c.budget -= 11;
                                    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 320u);  c.pc = to; return true; }
                                }
                            }
                        }
                        li(c, v0, reg(c, s3) + 1u);
                        c.r[s3].d[0] = c.r[v0].d[0] & 65535ull;
                        c.r[v0].d[0] = ld16((reg(c, s1)));
                        c.r[v0].d[0] = c.r[s3].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                        c.budget -= 6;
                        again = c.r[v0].d[0] != 0ull; li(c, s5, reg(c, s5) + 96u);
                        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A3A54u | kUnwind; return true; } }
                    } while (again); }
                }
            }
        }
    }
    c.budget -= 2;
    c.r[v0].d[0] = 0ull + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 128u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 11;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 320u);  c.pc = to; return true; }
}

// FUN_002A3B70: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 146EA0, 156540, 160590, 165350, 28D350, 322CE0, 322D30; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_002A3B70(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 352u); sp0 = reg(c, sp);
    st64((sp0 + 176u), c.r[ra].d[0]);
    st128((sp0 + 160u) & ~15u, c.r[s6]);
    st128((sp0 + 144u) & ~15u, c.r[s5]);
    st128((sp0 + 128u) & ~15u, c.r[s4]);
    st128((sp0 + 112u) & ~15u, c.r[s3]);
    st128((sp0 + 96u) & ~15u, c.r[s2]);
    st128((sp0 + 80u) & ~15u, c.r[s1]);
    st128((sp0 + 64u) & ~15u, c.r[s0]);
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    li(c, s0, ld32((reg(c, v0) + combate::escenario)));
    c.budget -= 13;
    { const bool t = c.r[s0].d[0] == 0ull; c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            li(c, v1, ld32((reg(c, s4) + luchador::puntero_nodo)));
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            li(c, a1, sp0 + 256u);
            li(c, a2, sp0 + 348u);
            li(c, a3, sp0 + 344u);
            st32((sp0 + 268u), reg(c, v0));
            st32((sp0 + 256u), 0u);
            st32((sp0 + 260u), 0u);
            st32((sp0 + 264u), 0u);
            ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
            c.budget -= 13;
            st128((sp0 + 256u) & ~15u, c.r[v0]); CALL(0x00165350u, 0x002A3BD8u);
            c.r[a1].sd[0] = static_cast<std::int16_t>(ld16((sp0 + 348u)));
            c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((sp0 + 344u)));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00160590u, 0x002A3BE8u);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                li(c, s1, ld32((reg(c, v0))));
                c.budget -= 3;
                if (c.r[s1].d[0] != 0ull) {
                    li(c, a3, ld32((reg(c, s4) + luchador::puntero_nodo)));
                    c.r[v0].sd[0] = sx(0x42C80000u);
                    li(c, a2, sp0 + 324u);
                    c.r[a1].sd[0] = sx(0x3F800000u);
                    c.r[v1].sd[0] = sx(0xC1F00000u);
                    li(c, a0, sp0 + 308u);
                    c.f[2] = reg(c, v0);
                    c.f[0] = reg(c, v1);
                    st32((sp0 + 320u), 0u);
                    st32((reg(c, a2)), 0u);
                    st32((sp0 + 328u), 0u);
                    st32((sp0 + 332u), reg(c, a1));
                    ld128((reg(c, a3) + 48u) & ~15u, c.r[v0]);
                    st128((sp0 + 320u) & ~15u, c.r[v0]);
                    c.f[1] = ld32((reg(c, a2)));
                    st32((sp0 + 304u), 0u);
                    st32((reg(c, a0)), 0u);
                    c.f[3] = ld32((sp0 + 320u));
                    st32((sp0 + 312u), 0u);
                    st32((sp0 + 316u), reg(c, a1));
                    st128((sp0 + 304u) & ~15u, c.r[v0]);
                    c.f[5] = ld32((reg(c, a0)));
                    st32((sp0 + 300u), reg(c, a1));
                    c.f[6] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                    c.f[4] = ld32((sp0 + 304u));
                    c.f[5] = fp::ee::add(c.fcr31, c.f[5], c.f[2]);
                    st32((reg(c, a2)), c.f[6]);
                    c.f[4] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
                    st32((reg(c, a0)), c.f[5]);
                    c.f[1] = ld32((sp0 + 312u));
                    c.f[0] = ld32((sp0 + 328u));
                    c.f[2] = ld32((sp0 + 324u));
                    c.f[3] = ld32((sp0 + 308u));
                    st32((sp0 + 288u), c.f[4]);
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                    c.f[1] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                    st32((sp0 + 296u), c.f[0]);
                    st32((sp0 + 292u), c.f[1]);
                    c.r[v0].d[0] = ld16((reg(c, s1)));
                    li(c, s3, ld32((reg(c, s1) + 4u)));
                    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 43;
                    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull + 0ull;
                        if (!t) {
                            li(c, s0, sp0 + 276u);
                            li(c, s5, sp0 + 280u);
                            li(c, s6, sp0 + 284u);
                            c.budget -= 3;
                            { bool again;
                            do {
                                c.r[v0].d[0] = ld16((reg(c, s3) + 70u));
                                c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                                c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                                c.budget -= 5;
                                if (c.r[v0].d[0] == 0ull) {
                                    li(c, v1, ld32((reg(c, s3) + 64u)));
                                    c.r[v0].sd[0] = sx(0x00010000u);
                                    c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
                                    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                                    c.budget -= 6;
                                    if (c.r[v0].d[0] != 0ull) {
                                        c.r[v0].sd[0] = sx(0x3F800000u);
                                        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                                        st32((reg(c, s6)), reg(c, v0));
                                        li(c, a1, sp0 + 320u);
                                        li(c, a2, sp0 + 304u);
                                        li(c, a3, sp0 + 272u);
                                        li(c, t0, sp0 + 288u);
                                        st32((sp0 + 272u), 0u);
                                        st32((reg(c, s0)), 0u);
                                        c.budget -= 11;
                                        st32((reg(c, s5)), 0u); CALL(0x00146EA0u, 0x002A3D0Cu);
                                        c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                                        c.budget -= 3;
                                        if (c.r[v0].d[0] != 0ull) {
                                            c.f[0] = ld32((sp0 + 276u));
                                            li(c, v1, ld32((reg(c, s4) + luchador::puntero_nodo)));
                                            li(c, v0, 0u + 1u);
                                            st32((reg(c, v1) + 52u), c.f[0]);
                                            st8((reg(c, s4) + 1764u), static_cast<std::uint8_t>(0u));
                                            ld128((reg(c, s3) + 48u) & ~15u, c.r[v1]);
                                            st128((reg(c, s4) + 17088u) & ~15u, c.r[v1]);
                                            st8((reg(c, s4) + 17298u), static_cast<std::uint8_t>(reg(c, v0)));
                                            st8((reg(c, s4) + 17218u), static_cast<std::uint8_t>(reg(c, v0)));
                                            c.budget -= 11;
                                            st8((reg(c, s4) + luchador::toca_suelo), static_cast<std::uint8_t>(reg(c, v0)));
                                            break;
                                        }
                                    }
                                }
                                li(c, v0, reg(c, s2) + 1u);
                                c.r[s2].d[0] = c.r[v0].d[0] & 65535ull;
                                c.r[v0].d[0] = ld16((reg(c, s1)));
                                c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                                c.budget -= 6;
                                again = c.r[v0].d[0] != 0ull; li(c, s3, reg(c, s3) + 96u);
                                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A3CB4u | kUnwind; return true; } }
                            } while (again); }
                        }
                    }
                }
            }
        }
    }
    li(c, a0, reg(c, s4) + 192u);
    c.budget -= 3;
    st32((reg(c, s4) + 16832u), 0u); CALL(0x00156540u, 0x002A3D68u);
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
        c.f[19] = c.f[13]; CALL(0x00322D30u, 0x002A3E38u);
        li(c, v0, 0u + 1u);
        c.budget -= 3;
        st8((reg(c, gp) - 29164u), static_cast<std::uint8_t>(reg(c, v0)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002A3D74u | kUnwind; return true; }
    }
    c.budget -= 2;
    li(c, a0, sp0 + 192u); CALL(0x00322CE0u, 0x002A3D7Cu);
    c.r[v0].sd[0] = sx(0x00410000u);
    li(c, a1, sp0 + 192u);
    li(c, v0, reg(c, v0) - 30736u);
    li(c, a0, reg(c, s4) + 192u);
    ld128((reg(c, v0)) & ~15u, c.r[t0]);
    ld128((reg(c, v0) + 16u) & ~15u, c.r[a3]);
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a1)) & ~15u, c.r[t0]);
    st128((reg(c, a1) + 16u) & ~15u, c.r[a3]);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a1) + 48u) & ~15u, c.r[v0]);
    li(c, t9, ld32((reg(c, s4) + 468u)));
    li(c, t9, ld32((reg(c, t9) + 144u)));
    c.budget -= 16;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x002A3DBCu);
    c.f[1] = ld32((reg(c, s4) + luchador::tiempo_invulnerable));
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 6;
    { const bool t = !(c.fcr31 & kFpuCondition); li(c, a1, 0u + 1u);
        if (!t) {
            c.r[a1].d[0] = 0ull + 0ull;
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    li(c, a0, reg(c, s4) + 192u); CALL(0x0028D350u, 0x002A3DE0u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 176u));
    ld128((sp0 + 160u) & ~15u, c.r[s6]);
    ld128((sp0 + 144u) & ~15u, c.r[s5]);
    ld128((sp0 + 128u) & ~15u, c.r[s4]);
    ld128((sp0 + 112u) & ~15u, c.r[s3]);
    ld128((sp0 + 96u) & ~15u, c.r[s2]);
    ld128((sp0 + 80u) & ~15u, c.r[s1]);
    ld128((sp0 + 64u) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 352u);  c.pc = to; return true; }
}

// FUN_002A5430: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 13EF70, 16AA80, 1C6D00, 1D8620, 1D8690, 1D8740, 1F9EA0, 1F9F60, 27F910, 288D30, 28A550, 294800, 29A7B0, 2A5AF0, 2B3670, 2B36D0, 2B3C30, 2B3C50, 2B42D0, 2B42E0, 2B43A0, 323E30, 3B5210; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool fighter_take_hit_002A5430(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 240u); sp0 = reg(c, sp);
    st64((sp0 + 96u), c.r[ra].d[0]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    li(c, a0, ld32((reg(c, a1) + 488u)));
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    li(c, v1, reg(c, a0) >> 16);
    c.r[a1].d[0] = c.r[a0].d[0] & 65535ull;
    c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
    li(c, v1, reg(c, a0) << 5);
    li(c, v1, reg(c, v1) + reg(c, a0));
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.budget -= 22;
    li(c, a0, reg(c, v0) + 276u); CALL(0x0028A550u, 0x002A5488u);
    c.budget -= 2;
    { const bool t = c.r[s4].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            li(c, s1, reg(c, s4) + 368u);
        } else {
            li(c, s1, reg(c, s2) + luchador::estado);
            c.budget -= 1;
        }
    }
    c.f[0] = ld32((reg(c, s1)));
    li(c, a0, sp0 + 192u);
    li(c, a1, reg(c, s1) + 32u);
    st32((sp0 + 160u), c.f[0]);
    c.f[0] = ld32((reg(c, s1) + 4u));
    st32((sp0 + 164u), c.f[0]);
    c.f[0] = ld32((reg(c, s1) + 8u));
    st32((sp0 + 168u), c.f[0]);
    c.f[0] = ld32((reg(c, s1) + 12u));
    st32((sp0 + 172u), c.f[0]);
    c.f[0] = ld32((reg(c, s1) + 16u));
    st32((sp0 + 176u), c.f[0]);
    c.r[v0].d[0] = ld16((reg(c, s1) + 20u));
    st16((sp0 + 180u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[v0].d[0] = ld16((reg(c, s1) + 22u));
    st16((sp0 + 182u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[v0].d[0] = ld16((reg(c, s1) + 24u));
    c.budget -= 19;
    st16((sp0 + 184u), static_cast<std::uint16_t>(reg(c, v0))); CALL(0x0016AA80u, 0x002A54E8u);
    c.f[0] = ld32((reg(c, s1) + 48u));
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    c.f[12] = ld32((sp0 + 160u));
    c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
    st32((sp0 + 208u), c.f[0]);
    c.f[0] = ld32((reg(c, s1) + 52u));
    st32((sp0 + 212u), c.f[0]);
    c.r[v0].d[0] = ld16((reg(c, s1) + 56u));
    st16((sp0 + 216u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[v0].d[0] = ld16((reg(c, s1) + 58u));
    st16((sp0 + 218u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[v0].d[0] = ld16((reg(c, s1) + 60u));
    st16((sp0 + 220u), static_cast<std::uint16_t>(reg(c, v0)));
    c.f[0] = ld32((reg(c, s1) + 64u));
    st32((sp0 + 224u), c.f[0]);
    c.r[v0].d[0] = ld16((reg(c, s1) + 68u));
    st16((sp0 + 228u), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[v0].d[0] = ld8((reg(c, s1) + 70u));
    st8((sp0 + 230u), static_cast<std::uint8_t>(reg(c, v0)));
    c.r[v0].d[0] = ld8((reg(c, s1) + 71u));
    c.budget -= 22;
    st8((sp0 + 231u), static_cast<std::uint8_t>(reg(c, v0))); CALL(0x002A5AF0u, 0x002A5540u);
    c.r[a0].d[0] = ld16((reg(c, s0) + luchador::id_personaje));
    c.r[v1].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != 0ull; c.f[20] = c.f[0];
        if (t) {
            c.budget -= 2;
            c.r[v1].d[0] = 0ull + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A5568u | kUnwind; return true; }
        } else {
            c.r[at].d[0] = c.r[a0].sd[0] < 38ll ? 1ull : 0ull;
            c.budget -= 3;
            if (c.r[at].d[0] != 0ull) {
                c.budget -= 2;
                c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            } else {
                c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(2ll);
                c.budget -= 1;
            }
        }
    }
    c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.budget -= 2;
        CALL(0x001D8690u, 0x002A5710u);
        c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
        c.budget -= 3;
        { const bool t = c.r[v1].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A5574u | kUnwind; return true; } goto L_002A5574; } }
        c.r[v1].sd[0] = sx(0x00470000u);
        c.f[0] = ld32((reg(c, v1) - 1328u));
        c.budget -= 4;
        c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002A5574u | kUnwind; return true; }
    }
L_002A5574:;
    c.r[v1].sd[0] = sx(0x00470000u);
    c.f[0] = ld32((reg(c, v1) - 1840u));
    c.budget -= 4;
    { const bool t = c.r[s4].d[0] == 0ull; c.f[21] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
        if (t) {
            li(c, v1, ld32((reg(c, s0) + luchador::puntero_nodo)));
            c.r[a1].sd[0] = sx(0x3F800000u);
            li(c, v0, ld32((reg(c, s2) + luchador::puntero_nodo)));
            li(c, a0, sp0 + 112u);
            st32((sp0 + 128u), 0u);
            st32((sp0 + 132u), 0u);
            st32((sp0 + 136u), 0u);
            st32((sp0 + 140u), reg(c, a1));
            ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
            ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
            st32((sp0 + 144u), 0u);
            st32((sp0 + 148u), 0u);
            st32((sp0 + 152u), 0u);
            st32((sp0 + 156u), reg(c, a1));
            st128((sp0 + 128u) & ~15u, c.r[v1]);
            st128((sp0 + 144u) & ~15u, c.r[v0]);
            c.f[4] = ld32((sp0 + 128u));
            c.f[5] = ld32((sp0 + 144u));
            st32((sp0 + 124u), reg(c, a1));
            c.f[3] = ld32((sp0 + 148u));
            c.f[2] = ld32((sp0 + 132u));
            c.f[1] = ld32((sp0 + 152u));
            c.f[0] = ld32((sp0 + 136u));
            c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
            c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            st32((sp0 + 112u), c.f[4]);
            st32((sp0 + 116u), c.f[2]);
            c.budget -= 30;
            st32((sp0 + 120u), c.f[0]); CALL(0x00323E30u, 0x002A57A4u);
            c.r[v1].sd[0] = sx(0x00470000u);
            c.f[2] = ld32((reg(c, v1) - 1832u));
            c.f[1] = 0u;
            c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[21]);
            c.budget -= 7;
            c.f[21] = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[2]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A5584u | kUnwind; return true; }
        }
    }
    c.r[a0].d[0] = ld16((reg(c, gp) - 30584u));
    c.r[v1].d[0] = ld16((reg(c, s0) + luchador::estado_accion));
    c.budget -= 4;
    { const bool t = c.r[a0].d[0] != c.r[v1].d[0];  if (t) { goto L_002A57C0; } }
L_002A5594:;
    c.budget -= 2;
    { const bool t = c.r[s4].d[0] == 0ull; c.r[s3].d[0] = 0ull + 0ull;  if (t) { goto L_002A580C; } }
L_002A559C:;
    c.r[v1].d[0] = c.r[s3].d[0] & 255ull;
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_002A56E8; } }
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    li(c, v0, ld32((reg(c, v0) + combate::hud)));
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = 0ull + 0ull;  if (t) { goto L_002A5988; } }
    li(c, a0, ld32((reg(c, v0) + hud::reloj)));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_002A5988; } }
    c.budget -= 2;
    CALL(0x001C6D00u, 0x002A55CCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_002A5988; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { goto L_002A5988; } }
L_002A55DC:;
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 5;
    { const bool t = !(c.fcr31 & kFpuCondition); li(c, v0, 0u + 1u);
        if (!t) {
            c.r[v0].d[0] = 0ull + 0ull;
            c.budget -= 1;
        }
    }
    c.r[s1].d[0] = c.r[v0].d[0] & 255ull;
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    c.r[v0].d[0] = ld8((reg(c, v0) + combate::golpes_anulados));
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_002A599C; } }
L_002A5608:;
    c.budget -= 2;
    if (c.r[s1].d[0] != 0ull) {
        c.f[1] = ld32((reg(c, s0) + luchador::estado_vida));
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 6;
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
            li(c, a0, reg(c, s0) + 192u); CALL(0x001F9F60u, 0x002A5640u);
            c.r[a2].d[0] = ld16((reg(c, s0) + 16904u));
            c.budget -= 3;
            if (c.r[a2].d[0] != 0ull) {
                li(c, v0, ld32((reg(c, s0) + 16908u)));
                c.budget -= 3;
                if (c.r[v0].d[0] != 0ull) {
                    li(c, a0, reg(c, v0) + 192u);
                    c.budget -= 3;
                    c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x001F9EA0u, 0x002A5664u);
                    st16((reg(c, s0) + 16904u), static_cast<std::uint16_t>(0u));
                    st32((reg(c, s0) + 16908u), 0u);
                    c.budget -= 2;
                }
            }
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029A7B0u, 0x002A5674u);
        }
    }
L_002A5674:;
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    c.r[v0].d[0] = ld8((reg(c, v0) + combate::golpes_anulados));
    c.budget -= 4;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].sd[0] = sx(0x00470000u);
        li(c, a0, reg(c, s0) + luchador::estado);
        c.f[0] = ld32((reg(c, v0) - 1392u));
        c.budget -= 5;
        c.f[12] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]); CALL(0x002B43A0u, 0x002A5698u);
    }
    li(c, a0, reg(c, s0) + luchador::estado);
    c.budget -= 3;
    li(c, a1, 0u + 5u); CALL(0x002B3C50u, 0x002A56A4u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x00470000u);
        li(c, t9, ld32((reg(c, s2) + luchador::tabla_virtual)));
        c.f[21] = ld32((reg(c, v0) - 344u));
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
        c.f[0] = c.f[20] ^ fp::kSign;
        li(c, a1, 0u + 1u);
        li(c, t9, ld32((reg(c, t9) + 396u)));
        c.budget -= 9;
        c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[21]); VCALL(0x002A56D0u);
        c.r[v0].sd[0] = sx(0x00470000u);
        li(c, a0, reg(c, s2) + luchador::estado);
        c.f[0] = ld32((reg(c, v0) - 1392u));
        c.f[0] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
        c.budget -= 6;
        c.f[12] = fp::ee::mul(c.fcr31, c.f[21], c.f[0]); CALL(0x002B43A0u, 0x002A56E8u);
    }
L_002A56E8:;
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    c.r[v1].d[0] = ld8((reg(c, v1) + combate::golpes_anulados));
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == 0ull; c.f[20] = ld32((sp0 + 160u));  if (t) { goto L_002A5A34; } }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 96u));
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
L_002A57C0:;
    c.r[v1].sd[0] = sx(0x00470000u);
    c.f[1] = ld32((reg(c, v1) - 1848u));
    c.f[2] = ld32((reg(c, s0) + 16880u));
    c.r[v1].sd[0] = sx(0x00470000u);
    c.f[0] = ld32((reg(c, v1) - 1848u));
    c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[21]);
    fpu_compare(c, fp::key(c.f[2]) <= fp::key(c.f[0]));
    c.budget -= 9;
    { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s0) + 16880u), c.f[2]);
        if (t) {
            c.budget -= 2;
            st32((reg(c, s0) + 16880u), c.f[1]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A57E4u | kUnwind; return true; }
        }
    }
    c.f[1] = ld32((reg(c, s0) + 16880u));
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 6;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A5594u | kUnwind; return true; } goto L_002A5594; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 16880u), c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A5594u | kUnwind; return true; } goto L_002A5594; } }
L_002A580C:;
    c.budget -= 2;
    li(c, a0, ld32((reg(c, gp) - 28968u))); CALL(0x0027F910u, 0x002A5814u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A559Cu | kUnwind; return true; } goto L_002A559C; } }
    c.r[a0].d[0] = ld16((reg(c, s2) + luchador::id_personaje));
    c.r[v1].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v1].d[0] = 0ull + 0ull;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002A5844u | kUnwind; return true; }
    } else {
        c.r[at].d[0] = c.r[a0].sd[0] < 38ll ? 1ull : 0ull;
        c.budget -= 3;
        if (c.r[at].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        } else {
            c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(2ll);
            c.budget -= 1;
        }
    }
    c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A559Cu | kUnwind; return true; } goto L_002A559C; } }
    c.r[a1].d[0] = ld16((reg(c, s2) + 17472u));
    c.r[v1].d[0] = 0ull | 65535ull;
    c.budget -= 4;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0];  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A559Cu | kUnwind; return true; } goto L_002A559C; } }
    c.r[v1].d[0] = ld16((reg(c, s2) + 17472u));
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        st32((reg(c, s0) + luchador::bba_atacante), reg(c, s2));
        st16((reg(c, s0) + luchador::bba_recibido), static_cast<std::uint16_t>(reg(c, v1)));
        c.budget -= 4;
        c.r[a0].d[0] = ld16((reg(c, s2) + luchador::id_personaje)); CALL(0x001D8740u, 0x002A595Cu);
        c.r[a1].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[v1].sd[0] = sx(0x00470000u);
        li(c, a0, reg(c, a1) << 3);
        li(c, v1, reg(c, v1) - 1104u);
        li(c, a0, reg(c, a0) - reg(c, a1));
        c.r[s3].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        li(c, a0, reg(c, a0) << 2);
        li(c, v1, reg(c, v1) + reg(c, a0));
        c.f[0] = ld32((reg(c, v1)));
        c.budget -= 11;
        st32((reg(c, s0) + luchador::bba_danio), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002A58F4u | kUnwind; return true; }
    } else {
        c.r[v1].d[0] = ld8((reg(c, s0) + 16988u));
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x00470000u);
            li(c, v1, ld32((reg(c, gp) - 28968u)));
            c.f[12] = ld32((reg(c, v0) - 2224u));
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[13] = ld32((reg(c, v0) - 2216u));
            c.budget -= 7;
            li(c, a0, reg(c, v1) + combate::camara_pelea); CALL(0x00288D30u, 0x002A5928u);
            c.r[v0].sd[0] = sx(0x00470000u);
            li(c, v1, ld32((reg(c, gp) - 28968u)));
            c.f[12] = ld32((reg(c, v0) - 424u));
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[13] = ld32((reg(c, v0) - 416u));
            c.budget -= 7;
            li(c, a0, reg(c, v1) + 64u); CALL(0x0013EF70u, 0x002A5944u);
            c.budget -= 2;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A58F4u | kUnwind; return true; }
        } else {
            c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s2) + luchador::bba_variante)));
            c.f[0] = 0u;
            c.f[1] = reg(c, v1);
            c.f[1] = fp::cvt_s_w(c.f[1]);
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 8;
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.r[s1].d[0] = c.r[v1].d[0] << 48;
                c.budget -= 3;
                c.r[s1].d[0] = static_cast<std::uint64_t>(c.r[s1].sd[0] >> 48); CALL(0x001D8620u, 0x002A58A4u);
                c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[at].d[0] = c.r[s1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                c.budget -= 4;
                if (c.r[at].d[0] != 0ull) {
                    c.budget -= 2;
                    c.r[a0].d[0] = ld16((reg(c, s2) + luchador::id_personaje)); CALL(0x001D8740u, 0x002A58BCu);
                    c.r[a2].d[0] = c.r[v0].d[0] & 65535ull;
                    c.r[a0].sd[0] = sx(0x00470000u);
                    li(c, a1, reg(c, a2) << 3);
                    st32((reg(c, s0) + luchador::bba_atacante), reg(c, s2));
                    li(c, a1, reg(c, a1) - reg(c, a2));
                    li(c, a0, reg(c, a0) - 1104u);
                    li(c, a1, reg(c, a1) << 2);
                    li(c, v1, reg(c, s1) << 2);
                    li(c, a0, reg(c, a0) + reg(c, a1));
                    st16((reg(c, s0) + luchador::bba_recibido), static_cast<std::uint16_t>(reg(c, s1)));
                    li(c, v1, reg(c, v1) + reg(c, a0));
                    c.r[s3].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                    c.f[0] = ld32((reg(c, v1) + 4u));
                    st32((reg(c, s0) + luchador::bba_danio), c.f[0]);
                    c.budget -= 14;
                }
            }
        }
    }
    c.budget -= 2;
    { const bool t = c.r[s3].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A559Cu | kUnwind; return true; } goto L_002A559C; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 16880u), 0u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A559Cu | kUnwind; return true; } goto L_002A559C; } }
L_002A5988:;
    c.r[v0].d[0] = c.r[s1].d[0] & 255ull;
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A5674u | kUnwind; return true; } goto L_002A5674; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.f[1] = ld32((reg(c, s0) + luchador::estado_vida));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A55DCu | kUnwind; return true; } goto L_002A55DC; } }
L_002A599C:;
    li(c, t9, ld32((reg(c, s0) + luchador::tabla_virtual)));
    c.f[12] = c.f[20] ^ fp::kSign;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    li(c, t9, ld32((reg(c, t9) + 396u)));
    c.budget -= 6;
    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x002A59B4u);
    li(c, a0, reg(c, s0) + luchador::estado);
    c.budget -= 3;
    li(c, a1, 0u + 8u); CALL(0x002B3C50u, 0x002A59C0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A5608u | kUnwind; return true; } goto L_002A5608; } }
    c.f[1] = ld32((reg(c, s0) + luchador::estado_vida));
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 6;
    { const bool t = !(c.fcr31 & kFpuCondition); li(c, v0, 0u + 1u);
        if (!t) {
            c.r[v0].d[0] = 0ull + 0ull;
            c.budget -= 1;
        }
    }
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A5608u | kUnwind; return true; } goto L_002A5608; } }
    li(c, a0, reg(c, s0) + luchador::estado);
    c.budget -= 3;
    li(c, a1, 0u + 8u); CALL(0x002B3C30u, 0x002A59FCu);
    c.f[1] = ld32((reg(c, s0) + luchador::estado_vida_max));
    c.r[v0].sd[0] = sx(0x43480000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 7;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[1] = c.f[0];
        c.budget -= 1;
    }
    st32((reg(c, s0) + luchador::estado_vida), c.f[1]);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 4;
    li(c, a1, 0u + 1u); CALL(0x00294800u, 0x002A5A2Cu);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A5608u | kUnwind; return true; } goto L_002A5608; } }
L_002A5A34:;
    c.budget -= 2;
    c.f[12] = c.f[20]; CALL(0x002B36D0u, 0x002A5A3Cu);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a0, reg(c, s2) + luchador::estado);
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]); CALL(0x002B42E0u, 0x002A5A50u);
    c.budget -= 2;
    c.f[12] = c.f[20]; CALL(0x002B3670u, 0x002A5A58u);
    c.f[20] = c.f[0];
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[0] = reg(c, v0);
    li(c, a0, reg(c, s2) + luchador::estado);
    c.budget -= 6;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]); CALL(0x002B42D0u, 0x002A5A70u);
    c.r[v0].sd[0] = sx(0x4F000000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[20]));
    c.budget -= 6;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[20]);
        li(c, a1, c.f[0]);
        c.budget -= 4;
        c.r[a1].d[0] = c.r[a1].d[0] & 65535ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[20], c.f[0]);
        c.r[v0].sd[0] = sx(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, a1, c.f[0]);
        c.r[a1].d[0] = c.r[a1].d[0] | c.r[v0].d[0];
        c.r[a1].d[0] = c.r[a1].d[0] & 65535ull;
        c.budget -= 7;
    }
    c.budget -= 2;
    li(c, a0, reg(c, s2) + 16532u); CALL(0x003B5210u, 0x002A5ABCu);
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x002A56F8u | kUnwind; return true; }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 96u));
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 240u);  c.pc = to; return true; }
}

// FUN_002A61C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 145500, 145530, 29F2E0, 29F3F0, 2B0C30, 3239D0. Evidencia: traduccion. Confianza: baja.
bool vec_func_002A61C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 208u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    li(c, a0, ld32((reg(c, a0) + luchador::rival)));
    c.budget -= 8;
    { const bool t = c.r[a0].d[0] == 0ull; c.r[s1].d[0] = 0ull + 0ull;  if (t) { goto L_002A6298; } }
    c.budget -= 2;
    CALL(0x002B0C30u, 0x002A61E8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_002A6298; } }
    c.r[v0].d[0] = ld16((reg(c, v0) + 16818u));
    c.r[v1].d[0] = ld16((reg(c, gp) - 30588u));
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_002A6298; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { goto L_002A6298; } }
L_002A621C:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029F2E0u, 0x002A6224u);
    c.f[0] = ld32((reg(c, s0) + 16932u));
    c.budget -= 1;
L_002A6228:;
    c.r[v1].sd[0] = sx(0xBF800000u);
    c.f[1] = reg(c, v1);
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 204u), reg(c, v0));
    st32((sp0 + 192u), 0u);
    st32((sp0 + 196u), 0u);
    st32((sp0 + 200u), c.f[0]);
    li(c, a1, ld32((reg(c, s0) + luchador::puntero_nodo)));
    c.budget -= 11;
    li(c, a0, sp0 + 48u); CALL(0x00137CA0u, 0x002A6254u);
    c.budget -= 2;
    li(c, a0, sp0 + 48u); CALL(0x00145530u, 0x002A625Cu);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00145500u, 0x002A6264u);
    li(c, a0, sp0 + 128u);
    c.budget -= 3;
    li(c, a1, sp0 + 48u); CALL(0x00137CA0u, 0x002A6270u);
    li(c, a0, sp0 + 112u);
    li(c, a1, sp0 + 192u);
    c.budget -= 4;
    li(c, a2, sp0 + 128u); CALL(0x003239D0u, 0x002A6280u);
    ld128((sp0 + 112u) & ~15u, c.r[v1]);
    st128((sp0 + 192u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + luchador::vel_x) & ~15u, c.r[v1]);
    c.f[0] = ld32((reg(c, gp) - 30608u));
    c.budget -= 6;
    st32((reg(c, s0) + 16860u), c.f[0]);
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 208u);  c.pc = to; return true; }
L_002A6298:;
    c.r[v0].d[0] = c.r[s1].d[0] & 255ull;
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A621Cu | kUnwind; return true; } goto L_002A621C; } }
    c.budget -= 2;
    c.r[v0].sd[0] = sx(0x3F800000u);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x002A6208u | kUnwind; return true; }
    c.f[12] = reg(c, v0);
    c.budget -= 3;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0029F3F0u, 0x002A6214u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.f[0] = ld32((reg(c, s0) + 16932u));  if (t) { goto L_002A6228; } }
}

// FUN_002A62C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CF48, 2A9550, 2B3C50, 323B10. Evidencia: traduccion. Confianza: baja.
bool fighter_integrate_velocity_002A62C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 144u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    c.f[0] = ld32((reg(c, gp) - 30600u));
    st32((reg(c, a0) + 16860u), c.f[0]);
    c.r[v1].d[0] = ld8((reg(c, a0) + 16986u));
    c.budget -= 13;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            c.f[20] = ld32((reg(c, s0) + 24u));
            li(c, a0, reg(c, s0) + 16224u);
            c.budget -= 4;
            li(c, a1, 0u + 11u); CALL(0x002B3C50u, 0x002A6304u);
            c.budget -= 2;
            if (c.r[v0].d[0] == 0ull) {
                li(c, a0, reg(c, s0) + 16224u);
                c.budget -= 3;
                li(c, a1, 0u + 10u); CALL(0x002B3C50u, 0x002A63D4u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A6318u | kUnwind; return true; } goto L_002A6318; } }
                c.r[v0].sd[0] = sx(0x00470000u);
                c.f[0] = ld32((reg(c, v0) - 336u));
                c.budget -= 4;
                c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x002A6318u | kUnwind; return true; }
            } else {
                c.r[v0].sd[0] = sx(0x00470000u);
                c.f[0] = ld32((reg(c, v0) - 328u));
                c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                c.budget -= 3;
            }
L_002A6318:;
            li(c, a0, reg(c, s0) + 16224u);
            c.budget -= 3;
            li(c, a1, 0u + 15u); CALL(0x002B3C50u, 0x002A6324u);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                c.r[v0].sd[0] = sx(0x00470000u);
                c.f[0] = ld32((reg(c, v0) - 288u));
                c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                c.budget -= 3;
            }
            li(c, v0, ld32((reg(c, s0) + 80u)));
            li(c, a0, sp0 + 96u);
            li(c, a1, reg(c, s0) + 16848u);
            c.f[12] = c.f[20];
            c.budget -= 6;
            li(c, s1, reg(c, v0) + 48u); CALL(0x00323B10u, 0x002A6350u);
            c.r[v1].sd[0] = sx(0x3F800000u);
            st32((sp0 + 112u), 0u);
            c.f[4] = reg(c, v1);
            st32((sp0 + 124u), reg(c, v1));
            st32((sp0 + 116u), 0u);
            c.f[3] = ld32((reg(c, s1)));
            ld128((sp0 + 96u) & ~15u, c.r[v1]);
            c.f[5] = 0u;
            st32((sp0 + 120u), 0u);
            st128((sp0 + 112u) & ~15u, c.r[v1]);
            c.f[2] = ld32((sp0 + 112u));
            c.f[1] = ld32((sp0 + 116u));
            c.f[0] = ld32((sp0 + 120u));
            c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
            st32((reg(c, s1)), c.f[2]);
            c.f[2] = ld32((reg(c, s1) + 4u));
            c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
            st32((reg(c, s1) + 4u), c.f[1]);
            c.f[1] = ld32((reg(c, s1) + 8u));
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            st32((reg(c, s1) + 8u), c.f[0]);
            c.r[v1].d[0] = ld8((reg(c, s0) + 17120u));
            c.budget -= 24;
            if (c.r[v1].d[0] != 0ull) {
                st32((sp0 + 92u), c.f[4]);
                st32((sp0 + 80u), c.f[5]);
                st32((sp0 + 84u), c.f[5]);
                st32((sp0 + 88u), c.f[5]);
                c.f[1] = ld32((reg(c, s0) + 16852u));
                ld128((sp0 + 80u) & ~15u, c.r[v1]);
                st128((reg(c, s0) + 16848u) & ~15u, c.r[v1]);
                c.f[0] = ld32((reg(c, gp) - 30608u));
                st32((reg(c, s0) + 16860u), c.f[0]);
                c.budget -= 11;
                st32((reg(c, s0) + 16852u), c.f[1]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x002A63B0u | kUnwind; return true; }
            }
            c.r[a0].d[0] = ld16((reg(c, gp) - 30596u));
            c.r[v1].d[0] = ld16((reg(c, s0) + 16816u));
            c.budget -= 4;
            { const bool t = c.r[a0].d[0] != c.r[v1].d[0];  if (t) { goto L_002A6418; } }
L_002A63C0:;
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 64u));
            c.f[22] = ld32((sp0 + 8u));
            ld128((sp0 + 48u) & ~15u, c.r[s2]);
            c.f[21] = ld32((sp0 + 4u));
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            c.f[20] = ld32((sp0));
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 8;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
L_002A6418:;
            c.f[1] = ld32((reg(c, s0) + 16856u));
            li(c, s2, reg(c, s0) + 16848u);
            c.f[2] = ld32((reg(c, s0) + 16848u));
            li(c, s1, reg(c, s0) + 16856u);
            c.f[0] = 0u;
            c.facc = fp::ee::mul(c.fcr31, c.f[1], c.f[1]);
            c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[2]);
            c.f[21] = fp::ee::sqrt(c.fcr31, c.f[1]);
            fpu_compare(c, fp::key(c.f[21]) <= fp::key(c.f[0]));
            c.budget -= 14;
            if (!(c.fcr31 & kFpuCondition)) {
                c.f[12] = fp::ee::div(c.fcr31, c.f[2], c.f[21]);
                c.budget -= 7;
                CALL(0x0011CF48u, 0x002A64BCu);
                c.f[22] = c.f[0];
                c.f[0] = ld32((reg(c, s1)));
                c.f[12] = fp::ee::div(c.fcr31, c.f[0], c.f[21]);
                c.budget -= 7;
                CALL(0x0011CF48u, 0x002A64D8u);
                c.f[21] = c.f[0];
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                c.f[0] = ld32((reg(c, s0) + 16232u));
                li(c, a1, sp0 + 140u);
                c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
                c.f[0] = fp::ee::mul(c.fcr31, c.f[20], c.f[22]);
                c.budget -= 8;
                st32((sp0 + 140u), c.f[0]); CALL(0x002A9550u, 0x002A64F8u);
                c.f[1] = fp::ee::mul(c.fcr31, c.f[20], c.f[21]);
                c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
                li(c, a1, sp0 + 136u);
                st32((reg(c, s2)), c.f[0]);
                c.budget -= 6;
                st32((sp0 + 136u), c.f[1]); CALL(0x002A9550u, 0x002A6510u);
                c.budget -= 2;
                st32((reg(c, s1)), c.f[0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x002A6450u | kUnwind; return true; }
            }
            c.r[v1].d[0] = ld8((reg(c, s0) + 17218u));
            c.budget -= 3;
            if (c.r[v1].d[0] != 0ull) {
                c.budget -= 2;
                c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x002A6474u | kUnwind; return true; }
            } else {
                c.r[v1].d[0] = ld8((reg(c, s0) + 17298u));
                c.budget -= 3;
                if (c.r[v1].d[0] != 0ull) {
                    c.budget -= 2;
                    c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                } else {
                    c.r[v1].d[0] = 0ull + 0ull;
                    c.budget -= 1;
                }
            }
            c.budget -= 2;
            if (c.r[v1].d[0] != 0ull) {
                c.f[1] = ld32((reg(c, s0) + 16852u));
                c.f[0] = 0u;
                fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                c.budget -= 6;
                if ((c.fcr31 & kFpuCondition) == 0) {
                    c.f[0] = ld32((reg(c, gp) - 30592u));
                    c.budget -= 3;
                    { const bool t = 0ull == 0ull; st32((reg(c, s0) + 16852u), c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A63C0u | kUnwind; return true; } goto L_002A63C0; } }
                }
            }
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.budget -= 1;
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 8;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
}

// FUN_002A6550: *(a0 + 16848) = (0, 0, 0, 1) y *(a0 + 16860) = el float global de gp - 30608. Confianza: baja.
bool object_init_vec4_16848_and_float_16860(Cpu &c, std::uint32_t) {
    li(c, sp, reg(c, sp) - 16u);
    li(c, v1, 0x3F800000u);
    st32(reg(c, sp), 0u);
    st32(reg(c, sp) + 4u, 0u);
    st32(reg(c, sp) + 12u, reg(c, v1));
    st32(reg(c, sp) + 8u, 0u);
    ld128(reg(c, sp) & ~15u, c.r[v1]);
    st128((reg(c, a0) + 16848u) & ~15u, c.r[v1]);
    c.f[0] = ld32(reg(c, gp) - 30608u);
    st32(reg(c, a0) + 16860u, c.f[0]);
    c.budget -= 12;
    return leave(c, 16);
}

// FUN_002A66C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137D00, 137DB0, 156540, 28D350, 2A3B70, 322CE0, 322D30; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_002A66C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 368u); sp0 = reg(c, sp);
    st64((sp0 + 144u), c.r[ra].d[0]);
    st128((sp0 + 128u) & ~15u, c.r[s4]);
    st128((sp0 + 112u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 96u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0 + 80u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 64u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a3].d[0] + 0ull;
    li(c, s0, ld32((reg(c, a0) + 80u)));
    c.budget -= 14;
    li(c, a0, sp0 + 160u); CALL(0x00137DB0u, 0x002A66F8u);
    c.r[a1].d[0] = c.r[s3].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 160u); CALL(0x00137D00u, 0x002A6704u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 304u); CALL(0x00137CA0u, 0x002A6710u);
    ld128((sp0 + 304u) & ~15u, c.r[a0]);
    c.r[v0].sd[0] = sx(0x3F800000u);
    ld128((reg(c, s4)) & ~15u, c.r[v1]);
    st32((sp0 + 300u), reg(c, v0));
    st32((sp0 + 288u), 0u);
    st32((sp0 + 292u), 0u);
    st32((sp0 + 296u), 0u);
    st128((reg(c, s0)) & ~15u, c.r[a0]);
    ld128((sp0 + 320u) & ~15u, c.r[a0]);
    ld128((sp0 + 288u) & ~15u, c.r[v0]);
    st128((reg(c, s0) + 16u) & ~15u, c.r[a0]);
    ld128((sp0 + 336u) & ~15u, c.r[a0]);
    st128((reg(c, s0) + 32u) & ~15u, c.r[a0]);
    st128((reg(c, s0) + 48u) & ~15u, c.r[v1]);
    st128((reg(c, s2) + 16848u) & ~15u, c.r[v0]);
    c.f[0] = ld32((reg(c, gp) - 30608u));
    st32((reg(c, s2) + 16860u), c.f[0]);
    c.budget -= 19;
    { const bool t = c.r[s1].d[0] == 0ull; st32((reg(c, s2) + 16832u), 0u);
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002A3B70u, 0x002A6764u);
        }
    }
    c.budget -= 2;
    li(c, a0, reg(c, s2) + 192u); CALL(0x00156540u, 0x002A676Cu);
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
        c.f[19] = c.f[13]; CALL(0x00322D30u, 0x002A683Cu);
        li(c, v0, 0u + 1u);
        c.budget -= 3;
        st8((reg(c, gp) - 29164u), static_cast<std::uint8_t>(reg(c, v0)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002A6778u | kUnwind; return true; }
    }
    c.budget -= 2;
    li(c, a0, sp0 + 224u); CALL(0x00322CE0u, 0x002A6780u);
    c.r[v0].sd[0] = sx(0x00410000u);
    li(c, a1, sp0 + 224u);
    li(c, v0, reg(c, v0) - 30736u);
    li(c, a0, reg(c, s2) + 192u);
    ld128((reg(c, v0)) & ~15u, c.r[t0]);
    ld128((reg(c, v0) + 16u) & ~15u, c.r[a3]);
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a1)) & ~15u, c.r[t0]);
    st128((reg(c, a1) + 16u) & ~15u, c.r[a3]);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a1) + 48u) & ~15u, c.r[v0]);
    li(c, t9, ld32((reg(c, s2) + 468u)));
    li(c, t9, ld32((reg(c, t9) + 144u)));
    c.budget -= 16;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x002A67C0u);
    c.f[1] = ld32((reg(c, s2) + 16872u));
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 6;
    { const bool t = !(c.fcr31 & kFpuCondition); li(c, a1, 0u + 1u);
        if (!t) {
            c.r[a1].d[0] = 0ull + 0ull;
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    li(c, a0, reg(c, s2) + 192u); CALL(0x0028D350u, 0x002A67E4u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 144u));
    ld128((sp0 + 128u) & ~15u, c.r[s4]);
    ld128((sp0 + 112u) & ~15u, c.r[s3]);
    ld128((sp0 + 96u) & ~15u, c.r[s2]);
    ld128((sp0 + 80u) & ~15u, c.r[s1]);
    ld128((sp0 + 64u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 368u);  c.pc = to; return true; }
}

// FUN_002A69A0: llama FUN_00156540(a0+192); con la inicializacion unica (byte en gp-29164, FUN_00322D30) y FUN_00322CE0(sp+96);
// copia 64 bytes de la constante en 0x410000-30736 a sp+96 y llama *(*(a0+468)+144)(a0+192, sp+96, 0). Despues llama
// FUN_0028D350(a0+192, x) con x = 1 si !(*(a0+16872) <= 0.0) y 0 si no. Evidencia: traduccion. Confianza: baja.
bool object_init_once_and_call_virtual_then_update(Cpu &c, std::uint32_t depth) {
    enter(c, 160, 80);
    save(c, s0, 64);
    const std::uint32_t t = reg(c, sp);
    move(c, s0, a0);
    c.budget -= 6;
    li(c, a0, reg(c, s0) + 192u);
    CALL(0x00156540u, 0x002A69B8u);
    c.r[v0].sd[0] = static_cast<std::int8_t>(ld8(reg(c, gp) - 29164u));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        st32(t, 0u);
        c.f[13] = 0u;
        li(c, v0, 0x3F800000u);
        st32(t + 8u, 0u);
        st32(t + 16u, reg(c, v0));
        c.f[12] = reg(c, v0);
        st32(t + 24u, 0u);
        li(c, a0, 0x00410000u);
        st32(t + 32u, 0u);
        li(c, a0, reg(c, a0) - 30736u);
        st32(t + 40u, 0u);
        c.f[14] = c.f[13];
        st32(t + 48u, 0u);
        c.f[15] = c.f[13];
        c.f[16] = c.f[13];
        st32(t + 56u, reg(c, v0));
        c.f[17] = c.f[12];
        c.f[18] = c.f[13];
        c.budget -= 20;
        c.f[19] = c.f[13];
        CALL(0x00322D30u, 0x002A6A88u);
        li(c, v0, 1u);
        c.budget -= 3;
        st8(reg(c, gp) - 29164u, static_cast<std::uint8_t>(reg(c, v0)));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x002A69C4u | kUnwind;
            return true;
        }
    }
    c.budget -= 2;
    li(c, a0, t + 96u);
    CALL(0x00322CE0u, 0x002A69CCu);
    li(c, v0, 0x00410000u);
    li(c, a1, t + 96u);
    li(c, v0, reg(c, v0) - 30736u);
    li(c, a0, reg(c, s0) + 192u);
    ld128(reg(c, v0) & ~15u, c.r[t0]);
    ld128((reg(c, v0) + 16u) & ~15u, c.r[a3]);
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
    st128(reg(c, a1) & ~15u, c.r[t0]);
    st128((reg(c, a1) + 16u) & ~15u, c.r[a3]);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a1) + 48u) & ~15u, c.r[v0]);
    li(c, t9, ld32(reg(c, s0) + 468u));
    li(c, t9, ld32(reg(c, t9) + 144u));
    c.budget -= 16;
    li(c, a2, 0u);
    if (!jalv(c, 0x002A6A0Cu, depth)) return true;
    c.f[1] = ld32(reg(c, s0) + 16872u);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 6;
    const bool le = (c.fcr31 & kFpuCondition) != 0;
    li(c, a1, 1u);
    if (le) {
        li(c, a1, 0u);
        c.budget -= 1;
    }
    c.budget -= 2;
    li(c, a0, reg(c, s0) + 192u);
    CALL(0x0028D350u, 0x002A6A30u);
    c.budget -= 2;
    restore_ra(c, 80);
    restore(c, s0, 64);
    c.budget -= 3;
    return leave(c, 160);
}

// ---- bloque 52 ---------------------------------------------------------------------------------------------------------

// FUN_002A6CA0(a0, a1, a2, a3, t0): si *(a0+16616) != 0: guarda en una tabla de u16 en sp+200 los argumentos a1, a2, a3, t0 que sean distintos de 0 (n = cantidad).
// Si n != 0: i = FUN_001AF5B0() % n (sin signo) y s2 = (int16)tabla[i]; si s2 > 0 arma sp+176 con (0, 0, 0, 1.0) pisado por la fila +48 de *(a0+80), llama
// FUN_00322CE0(sp+80), copia 64 bytes de m = *(*(gp-28968)+124) a sp+80, FUN_003239D0(sp+144, sp+176, sp+80) y r = FUN_0021F580(*(a0+16616), s2, sp+160) con sp+160 =
// copia de sp+144 (devuelve r). Si n == 0 o s2 <= 0 llama *(*(*(a0+16616)+68)+116)(*(a0+16616), 0) y devuelve 0 (s1). Con *(a0+16616) == 0 devuelve 0.
// Evidencia: traduccion. Confianza: baja.
bool object_pick_u16_arg_and_resolve(Cpu &c, std::uint32_t depth) {
    enter(c, 208, 64);
    save(c, s3, 48);
    save(c, s2, 32);
    move(c, s3, a0);
    save(c, s1, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    li(c, v0, ld32(reg(c, a0) + 16616u));
    c.budget -= 10;
    li(c, s1, 0u);
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, s0, 0u);
        if (c.r[a1].d[0] != 0ull) {
            li(c, v0, reg(c, s0) + 1u);
            st16(t + 200u, static_cast<std::uint16_t>(reg(c, a1)));
            c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
            c.budget -= 3;
        }
        const Reg args[3] = {a2, a3, t0};
        const std::uint32_t pcs[3] = {0x002A6CE4u, 0x002A6CECu, 0x002A6CF4u};
        for (int k = 0; k < 3; ++k) {
            c.budget -= 2;
            if (c.r[args[k]].d[0] != 0ull) {
                c.r[v1].d[0] = c.r[s0].d[0] & 65535ull;
                li(c, v0, reg(c, s0) + 1u);
                li(c, v1, reg(c, v1) << 1);
                c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
                li(c, v0, reg(c, v1) + t);
                c.budget -= 7;
                st16(reg(c, v0) + 200u, static_cast<std::uint16_t>(reg(c, args[k])));
                if (c.budget < 0 && preempt(c)) {
                    c.pc = pcs[k] | kUnwind;
                    return true;
                }
            }
        }
        c.budget -= 2;
        li(c, s2, 0u);
        if (c.r[s0].d[0] != 0ull) {
            c.budget -= 2;
            CALL(0x001AF5B0u, 0x002A6DF8u);
            c.r[v1].d[0] = c.r[s0].d[0] & 65535ull;
            mmi::divu(c, 0, c.r[v0].w[0], c.r[v1].w[0]);
            c.r[v0].d[0] = c.hi.d[0];
            c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
            li(c, v0, reg(c, v0) << 1);
            li(c, v0, reg(c, v0) + t);
            c.budget -= 8;
            c.r[s2].sd[0] = static_cast<std::int16_t>(ld16(reg(c, v0) + 200u));
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x002A6CFCu | kUnwind;
                return true;
            }
        }
        // 0x2A6CFC
        c.budget -= 2;
        if (c.r[s2].sd[0] <= 0) {
            li(c, a0, ld32(reg(c, s3) + 16616u));
            li(c, t9, ld32(reg(c, a0) + 68u));
            li(c, t9, ld32(reg(c, t9) + 116u));
            c.budget -= 5;
            li(c, a1, 0u);
            if (!jalv(c, 0x002A6E2Cu, depth)) return true;
        } else {
            li(c, a1, ld32(reg(c, gp) - 28968u));
            li(c, v0, 0x3F800000u);
            li(c, v1, ld32(reg(c, s3) + 80u));
            li(c, s1, ld32(reg(c, a1) + 124u));
            st32(t + 188u, reg(c, v0));
            st32(t + 176u, 0u);
            st32(t + 180u, 0u);
            st32(t + 184u, 0u);
            ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
            st128((t + 176u) & ~15u, c.r[v0]);
            li(c, s0, ld32(reg(c, s3) + 16616u));
            c.budget -= 13;
            li(c, a0, t + 80u);
            CALL(0x00322CE0u, 0x002A6D38u);
            ld128(reg(c, s1) & ~15u, c.r[v0]);
            li(c, a2, t + 80u);
            li(c, a0, t + 144u);
            li(c, a1, t + 176u);
            st128(reg(c, a2) & ~15u, c.r[v0]);
            ld128((reg(c, s1) + 16u) & ~15u, c.r[v0]);
            st128((reg(c, a2) + 16u) & ~15u, c.r[v0]);
            ld128((reg(c, s1) + 32u) & ~15u, c.r[v0]);
            st128((reg(c, a2) + 32u) & ~15u, c.r[v0]);
            ld128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
            c.budget -= 12;
            st128((reg(c, a2) + 48u) & ~15u, c.r[v0]);
            CALL(0x003239D0u, 0x002A6D68u);
            li(c, v0, 0x3F800000u);
            st32(t + 160u, 0u);
            st32(t + 172u, reg(c, v0));
            move(c, a0, s0);
            ld128((t + 144u) & ~15u, c.r[v0]);
            move(c, a1, s2);
            st32(t + 164u, 0u);
            li(c, a2, t + 160u);
            st32(t + 168u, 0u);
            c.budget -= 11;
            st128((t + 160u) & ~15u, c.r[v0]);
            CALL(0x0021F580u, 0x002A6D94u);
            c.budget -= 2;
            move(c, s1, v0);
        }
    }
    // 0x2A6E2C
    move(c, v0, s1);
    restore_ra(c, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 8;
    return leave(c, 208);
}

// ---- bloque 24 ---------------------------------------------------------------------------------------------------------

// FUN_002A6F40: si x = *(a0+16616) != 0: arma una Mat4 con FUN_00322CE0 (sp+96) que se sobrescribe con las 4 filas de la Mat4 apuntada por
// *(*(gp-28968)+124), llama FUN_003239D0(sp+160, sp+192, sp+96) con sp+192 = Vec4 de *(*(a0+80)+48), y FUN_0021F410(x, a1,
// sp+176) con sp+176 = copia de sp+160. Si ademas *(a0+16632) = y != 0: llama FUN_00153E90(y, a1 & 0xFFFF, 0), guarda el resultado
// en y+36 y, si no es 0 y su u16 en +14 es 0, (sobre r = *(y+36), si r != 0 y u16(r+14) == 0: u16(r+14) |= 1 y *(r+28) = r+32) y llama siempre FUN_0034B180(y+36). Devuelve el resultado
// de 0x21F410 (o 0). Evidencia: traduccion. Confianza: baja.
bool object_resolve_via_matrix_and_register(Cpu &c, std::uint32_t depth) {
    enter(c, 208, 80);
    save(c, s4, 64);
    save(c, s3, 48);
    move(c, s4, a0);
    save(c, s2, 32);
    move(c, s3, a1);
    save(c, s1, 16);
    li(c, s2, 0u);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    li(c, s1, ld32(reg(c, a0) + 16616u));
    c.budget -= 12;
    if (c.r[s1].d[0] != 0ull) {
        li(c, a1, ld32(reg(c, gp) - 28968u));
        li(c, v0, 0x3F800000u);
        li(c, v1, ld32(reg(c, s4) + 80u));
        li(c, a0, t + 96u);
        li(c, s0, ld32(reg(c, a1) + 124u));
        st32(t + 204u, reg(c, v0));
        st32(t + 192u, 0u);
        st32(t + 196u, 0u);
        st32(t + 200u, 0u);
        ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
        c.budget -= 12;
        st128((t + 192u) & ~15u, c.r[v0]);
        CALL(0x00322CE0u, 0x002A6FA8u);
        ld128(reg(c, s0) & ~15u, c.r[v0]);
        li(c, a2, t + 96u);
        li(c, a0, t + 160u);
        li(c, a1, t + 192u);
        st128(reg(c, a2) & ~15u, c.r[v0]);
        ld128((reg(c, s0) + 16u) & ~15u, c.r[v0]);
        st128((reg(c, a2) + 16u) & ~15u, c.r[v0]);
        ld128((reg(c, s0) + 32u) & ~15u, c.r[v0]);
        st128((reg(c, a2) + 32u) & ~15u, c.r[v0]);
        ld128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
        c.budget -= 12;
        st128((reg(c, a2) + 48u) & ~15u, c.r[v0]);
        CALL(0x003239D0u, 0x002A6FD8u);
        li(c, v0, 0x3F800000u);
        st32(t + 176u, 0u);
        st32(t + 188u, reg(c, v0));
        move(c, a0, s1);
        ld128((t + 160u) & ~15u, c.r[v0]);
        move(c, a1, s3);
        st32(t + 180u, 0u);
        li(c, a2, t + 176u);
        st32(t + 184u, 0u);
        c.budget -= 11;
        st128((t + 176u) & ~15u, c.r[v0]);
        CALL(0x0021F410u, 0x002A7004u);
        li(c, s0, ld32(reg(c, s4) + 16632u));
        c.budget -= 3;
        move(c, s2, v0);
        if (c.r[s0].d[0] == 0ull) {
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x002A6F70u | kUnwind;
                return true;
            }
        } else {
            c.r[a1].d[0] = c.r[s3].d[0] & 65535ull;
            move(c, a0, s0);
            c.budget -= 4;
            li(c, a2, 0u);
            CALL(0x00153E90u, 0x002A7020u);
            st32(reg(c, s0) + 36u, reg(c, v0));
            li(c, a0, ld32(reg(c, s0) + 36u));
            c.budget -= 4;
            bool mark = c.r[a0].d[0] != 0ull;
            if (mark) {
                c.r[v0].d[0] = ld16(reg(c, a0) + 14u);
                c.budget -= 3;
                mark = c.r[v0].d[0] == 0ull;
            }
            if (mark) {
                c.r[v1].d[0] = c.r[v0].d[0] | 1ull;
                li(c, v0, reg(c, a0) + 32u);
                st16(reg(c, a0) + 14u, static_cast<std::uint16_t>(reg(c, v1)));
                st32(reg(c, a0) + 28u, reg(c, v0));
                c.budget -= 4;
            }
            c.budget -= 2;
            li(c, a0, reg(c, s0) + 36u);
            CALL(0x0034B180u, 0x002A7054u);
            c.budget -= 2;
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x002A6F70u | kUnwind;
                return true;
            }
        }
    }
    c.budget -= 2;
    move(c, v0, s2);
    restore_ra(c, 80);
    restore(c, s4, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 8;
    return leave(c, 208);
}

// ---- bloque 38 ---------------------------------------------------------------------------------------------------------

// FUN_002A7080: si *(a0+16616) != 0: m = *(*(gp-28968)+124) si *(gp-28968) != 0 (si no, m = *(FUN_001363C0()+8)); arma sp+176 con
// (0, 0, 0, 1.0) pisado por la fila +48 de *(a0+80), llama FUN_00322CE0(sp+80), copia 64 bytes de m a sp+80, FUN_003239D0(sp+144, sp+176, sp+80)
// y r = FUN_0021F580(*(a0+16616), a1, sp+160) con sp+160 = copia de sp+144. Si y = *(a0+16632) != 0: FUN_00153E90(y, a1 & 0xFFFF, 0), guarda el
// resultado en *(y+36) y, sobre z = *(y+36): si z != 0 y u16(z+14) == 0 pone u16(z+14) |= 1 y *(z+28) = z+32; llama siempre FUN_0034B180(y+36).
// Devuelve r (0 si *(a0+16616) == 0). Evidencia: traduccion. Confianza: baja.
bool fighter_play_voice_002A7080(Cpu &c, std::uint32_t depth) {
    enter(c, 192, 64);
    li(c, v0, ld32(reg(c, a0) + 16616u));
    save(c, s3, 48);
    save(c, s2, 32);
    move(c, s3, a0);
    save(c, s1, 16);
    move(c, s2, a1);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    c.budget -= 11;
    li(c, s1, 0u);
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, ld32(reg(c, gp) - 28968u));
        c.budget -= 3;
        bool use_global = c.r[v0].d[0] != 0ull;
        if (use_global) {
            li(c, v0, ld32(reg(c, gp) - 28968u));
            li(c, s1, ld32(reg(c, v0) + combate::camara));
            c.budget -= 2;
        }
        for (;;) {
            if (!use_global) {
                c.budget -= 2;
                CALL(0x001363C0u, 0x002A71A8u);
                c.budget -= 2;
                li(c, s1, ld32(reg(c, v0) + 8u));
                if (c.budget < 0 && preempt(c)) {
                    c.pc = 0x002A70C0u | kUnwind;
                    return true;
                }
            }
            // 0x2A70C0
            li(c, v0, 0x3F800000u);
            st32(t + 176u, 0u);
            st32(t + 188u, reg(c, v0));
            li(c, a0, t + 80u);
            li(c, v0, ld32(reg(c, s3) + luchador::puntero_nodo));
            st32(t + 180u, 0u);
            st32(t + 184u, 0u);
            li(c, s0, ld32(reg(c, s3) + 16616u));
            ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
            c.budget -= 11;
            st128((t + 176u) & ~15u, c.r[v0]);
            CALL(0x00322CE0u, 0x002A70ECu);
            ld128(reg(c, s1) & ~15u, c.r[v0]);
            li(c, a2, t + 80u);
            li(c, a0, t + 144u);
            li(c, a1, t + 176u);
            st128(reg(c, a2) & ~15u, c.r[v0]);
            ld128((reg(c, s1) + 16u) & ~15u, c.r[v0]);
            st128((reg(c, a2) + 16u) & ~15u, c.r[v0]);
            ld128((reg(c, s1) + 32u) & ~15u, c.r[v0]);
            st128((reg(c, a2) + 32u) & ~15u, c.r[v0]);
            ld128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
            c.budget -= 12;
            st128((reg(c, a2) + 48u) & ~15u, c.r[v0]);
            CALL(0x003239D0u, 0x002A711Cu);
            li(c, v0, 0x3F800000u);
            st32(t + 160u, 0u);
            st32(t + 172u, reg(c, v0));
            move(c, a0, s0);
            ld128((t + 144u) & ~15u, c.r[v0]);
            move(c, a1, s2);
            st32(t + 164u, 0u);
            li(c, a2, t + 160u);
            st32(t + 168u, 0u);
            c.budget -= 11;
            st128((t + 160u) & ~15u, c.r[v0]);
            CALL(0x0021F580u, 0x002A7148u);
            li(c, s0, ld32(reg(c, s3) + 16632u));
            c.budget -= 3;
            move(c, s1, v0);
            if (c.r[s0].d[0] != 0ull) {
                c.r[a1].d[0] = c.r[s2].d[0] & 65535ull;
                move(c, a0, s0);
                c.budget -= 4;
                li(c, a2, 0u);
                CALL(0x00153E90u, 0x002A7164u);
                st32(reg(c, s0) + 36u, reg(c, v0));
                li(c, a0, ld32(reg(c, s0) + 36u));
                c.budget -= 4;
                bool mark = c.r[a0].d[0] != 0ull;
                if (mark) {
                    c.r[v0].d[0] = ld16(reg(c, a0) + 14u);
                    c.budget -= 3;
                    mark = c.r[v0].d[0] == 0ull;
                }
                if (mark) {
                    c.r[v1].d[0] = c.r[v0].d[0] | 1ull;
                    li(c, v0, reg(c, a0) + 32u);
                    st16(reg(c, a0) + 14u, static_cast<std::uint16_t>(reg(c, v1)));
                    st32(reg(c, a0) + 28u, reg(c, v0));
                    c.budget -= 4;
                }
                c.budget -= 2;
                li(c, a0, reg(c, s0) + 36u);
                CALL(0x0034B180u, 0x002A7198u);
            }
            break;
        }
    }
    c.budget -= 2;
    move(c, v0, s1);
    restore_ra(c, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 7;
    return leave(c, 192);
}

// FUN_002A71D0: llama FUN_0027B930(*(gp-28968)) y, si a2 != 0, despues FUN_0027B920(*(gp-28968), a0, a1); relee en ambos casos
// x = *(a0+16612) (a2 solo decide si se llama a 0x27B920). Si x != 0: arma una Mat4 con FUN_00322CE0 (sp+80) que enseguida
// se sobrescribe con las 4 filas de la Mat4 apuntada por *(*(gp-28968)+124), llama FUN_003239D0(sp+144, sp+176, sp+80) con
// sp+176 = Vec4 de *(*(a0+80)+48), y FUN_0021F580(x, a1, sp+160) con sp+160 = copia de la salida sp+144 de 0x3239D0;
// devuelve el resultado de esta ultima, o 0. Evidencia: traduccion. Confianza: baja.
bool fighter_play_bank2_sound_002A71D0(Cpu &c, std::uint32_t depth) {
    enter(c, 192, 64);
    save(c, s3, 48);
    save(c, s2, 32);
    move(c, s3, a0);
    save(c, s1, 16);
    move(c, s2, a1);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a2);
    li(c, a0, ld32(reg(c, gp) - 28968u));
    c.budget -= 12;
    li(c, s0, 0u);
    CALL(0x0027B930u, 0x002A7200u);
    c.budget -= 2;
    if (c.r[s1].d[0] != 0ull) {
        li(c, a0, ld32(reg(c, gp) - 28968u));
        move(c, a1, s3);
        c.budget -= 4;
        move(c, a2, s2);
        CALL(0x0027B920u, 0x002A722Cu);
        c.budget -= 2;
        li(c, s1, ld32(reg(c, s3) + 16612u));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x002A720Cu | kUnwind;
            return true;
        }
    } else {
        li(c, s1, ld32(reg(c, s3) + 16612u));
        c.budget -= 1;
    }
    c.budget -= 2;
    if (c.r[s1].d[0] != 0ull) {
        li(c, a1, ld32(reg(c, gp) - 28968u));
        li(c, v0, 0x3F800000u);
        li(c, v1, ld32(reg(c, s3) + luchador::puntero_nodo));
        li(c, a0, t + 80u);
        li(c, s0, ld32(reg(c, a1) + combate::camara));
        st32(t + 188u, reg(c, v0));
        st32(t + 176u, 0u);
        st32(t + 180u, 0u);
        st32(t + 184u, 0u);
        ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
        c.budget -= 12;
        st128((t + 176u) & ~15u, c.r[v0]);
        CALL(0x00322CE0u, 0x002A7264u);
        ld128(reg(c, s0) & ~15u, c.r[v0]);
        li(c, a2, t + 80u);
        li(c, a0, t + 144u);
        li(c, a1, t + 176u);
        st128(reg(c, a2) & ~15u, c.r[v0]);
        ld128((reg(c, s0) + 16u) & ~15u, c.r[v0]);
        st128((reg(c, a2) + 16u) & ~15u, c.r[v0]);
        ld128((reg(c, s0) + 32u) & ~15u, c.r[v0]);
        st128((reg(c, a2) + 32u) & ~15u, c.r[v0]);
        ld128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
        c.budget -= 12;
        st128((reg(c, a2) + 48u) & ~15u, c.r[v0]);
        CALL(0x003239D0u, 0x002A7294u);
        li(c, v0, 0x3F800000u);
        st32(t + 160u, 0u);
        st32(t + 172u, reg(c, v0));
        move(c, a0, s1);
        ld128((t + 144u) & ~15u, c.r[v0]);
        move(c, a1, s2);
        st32(t + 164u, 0u);
        li(c, a2, t + 160u);
        st32(t + 168u, 0u);
        c.budget -= 11;
        st128((t + 160u) & ~15u, c.r[v0]);
        CALL(0x0021F580u, 0x002A72C0u);
        c.budget -= 2;
        move(c, s0, v0);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x002A7214u | kUnwind;
            return true;
        }
    }
    c.budget -= 2;
    move(c, v0, s0);
    restore_ra(c, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 7;
    return leave(c, 192);
}

// ---- bloque 10 ---------------------------------------------------------------------------------------------------------

// FUN_002A73E0: toma el Vec4 +48 del objeto +80 de a0, lo transforma con vec4_transform_mat4 (con una copia de la Mat4 en +124 del global gp - 28968)
// y llama a FUN_0021F410(objeto global +136, (a1 | alto de +7120), Vec4). Evidencia: traduccion. Confianza: baja.
bool object_transform_position_and_call(Cpu &c, std::uint32_t depth) {
    enter(c, 176, 48);
    li(c, v1, ld32(reg(c, a0) + 7120u));
    c.r[v0].sd[0] = static_cast<std::int32_t>(0xFFFF0000u);
    save(c, s2, 32);
    li(c, a2, 0x3F800000u);
    save(c, s1, 16);
    save(c, s0, 0);
    li(c, t0, ld32(reg(c, gp) - 28968u));
    li(c, a3, ld32(reg(c, a0) + 80u));
    c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
    c.r[s2].d[0] = c.r[a1].d[0] | c.r[v0].d[0];
    li(c, s1, ld32(reg(c, t0) + 124u));
    const std::uint32_t t = reg(c, sp);
    st32(t + 172u, reg(c, a2));
    st32(t + 160u, 0u);
    st32(t + 164u, 0u);
    st32(t + 168u, 0u);
    ld128((reg(c, a3) + 48u) & ~15u, c.r[v0]);
    st128((t + 160u) & ~15u, c.r[v0]);
    li(c, s0, ld32(reg(c, t0) + 136u));
    c.budget -= 22;
    li(c, a0, t + 64u);
    CALL(0x00322CE0u, 0x002A7438u);
    ld128(reg(c, s1) & ~15u, c.r[v0]);
    li(c, a2, t + 64u);
    li(c, a0, t + 128u);
    li(c, a1, t + 160u);
    st128(reg(c, a2) & ~15u, c.r[v0]);
    ld128((reg(c, s1) + 16u) & ~15u, c.r[v0]);
    st128((reg(c, a2) + 16u) & ~15u, c.r[v0]);
    ld128((reg(c, s1) + 32u) & ~15u, c.r[v0]);
    st128((reg(c, a2) + 32u) & ~15u, c.r[v0]);
    ld128((reg(c, s1) + 48u) & ~15u, c.r[v0]);
    c.budget -= 12;
    st128((reg(c, a2) + 48u) & ~15u, c.r[v0]);
    CALL(0x003239D0u, 0x002A7468u);
    li(c, v0, 0x3F800000u);
    st32(t + 144u, 0u);
    st32(t + 156u, reg(c, v0));
    move(c, a0, s0);
    ld128((t + 128u) & ~15u, c.r[v0]);
    move(c, a1, s2);
    st32(t + 148u, 0u);
    li(c, a2, t + 144u);
    st32(t + 152u, 0u);
    c.budget -= 11;
    st128((t + 144u) & ~15u, c.r[v0]);
    CALL(0x0021F410u, 0x002A7494u);
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 6;
    return leave(c, 176);
}

// FUN_002A74B0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 21F580, 21F600, 27B910, 27B930, 322CE0, 3239D0. Evidencia: traduccion. Confianza: baja.
bool fighter_play_common_sound_002A74B0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 400u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    li(c, a0, ld32((reg(c, gp) - 28968u)));
    c.budget -= 10;
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull; CALL(0x0027B930u, 0x002A74D8u);
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        li(c, a0, ld32((reg(c, gp) - 28968u)));
        c.budget -= 3;
        c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0027B910u, 0x002A7660u);
        c.budget -= 2;
        li(c, a1, ld32((reg(c, gp) - 28968u)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002A74E4u | kUnwind; return true; }
    } else {
        li(c, a1, ld32((reg(c, gp) - 28968u)));
        c.budget -= 1;
    }
    c.r[v0].d[0] = ld8((reg(c, a1) + 2234u));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        li(c, s2, ld32((reg(c, a1) + 124u)));
        c.r[v0].sd[0] = sx(0x3F800000u);
        li(c, v1, ld32((reg(c, s1) + 80u)));
        st32((sp0 + 396u), reg(c, v0));
        st32((sp0 + 384u), 0u);
        st32((sp0 + 388u), 0u);
        st32((sp0 + 392u), 0u);
        ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
        st128((sp0 + 384u) & ~15u, c.r[v0]);
        li(c, s1, ld32((reg(c, a1) + 136u)));
        c.budget -= 12;
        li(c, a0, sp0 + 256u); CALL(0x00322CE0u, 0x002A7698u);
        ld128((reg(c, s2)) & ~15u, c.r[v0]);
        li(c, a2, sp0 + 256u);
        li(c, a0, sp0 + 320u);
        li(c, a1, sp0 + 384u);
        st128((reg(c, a2)) & ~15u, c.r[v0]);
        ld128((reg(c, s2) + 16u) & ~15u, c.r[v0]);
        st128((reg(c, a2) + 16u) & ~15u, c.r[v0]);
        ld128((reg(c, s2) + 32u) & ~15u, c.r[v0]);
        st128((reg(c, a2) + 32u) & ~15u, c.r[v0]);
        ld128((reg(c, s2) + 48u) & ~15u, c.r[v0]);
        c.budget -= 12;
        st128((reg(c, a2) + 48u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x002A76C8u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 336u), 0u);
        st32((sp0 + 348u), reg(c, v0));
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
        ld128((sp0 + 320u) & ~15u, c.r[v0]);
        c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
        st32((sp0 + 340u), 0u);
        li(c, a2, sp0 + 336u);
        st32((sp0 + 344u), 0u);
        c.budget -= 11;
        st128((sp0 + 336u) & ~15u, c.r[v0]); CALL(0x0021F580u, 0x002A76F4u);
        c.budget -= 2;
    } else {
        c.r[v1].d[0] = ld16((reg(c, s1) + 1078u));
        c.r[v0].d[0] = c.r[v1].sd[0] < 29ll ? 1ull : 0ull;
        c.budget -= 4;
        if (c.r[v0].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A7518u | kUnwind; return true; }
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
        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a1, ld32((reg(c, gp) - 28968u)));
            c.r[v0].sd[0] = sx(0x3F800000u);
            li(c, v1, ld32((reg(c, s1) + 80u)));
            li(c, s2, ld32((reg(c, a1) + combate::camara)));
            st32((sp0 + 380u), reg(c, v0));
            st32((sp0 + 368u), 0u);
            st32((sp0 + 372u), 0u);
            st32((sp0 + 376u), 0u);
            ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
            st128((sp0 + 368u) & ~15u, c.r[v0]);
            li(c, s1, ld32((reg(c, a1) + combate::banco_sonidos)));
            c.budget -= 13;
            li(c, a0, sp0 + 160u); CALL(0x00322CE0u, 0x002A7558u);
            ld128((reg(c, s2)) & ~15u, c.r[v0]);
            li(c, a2, sp0 + 160u);
            li(c, a0, sp0 + 224u);
            li(c, a1, sp0 + 368u);
            st128((reg(c, a2)) & ~15u, c.r[v0]);
            ld128((reg(c, s2) + 16u) & ~15u, c.r[v0]);
            st128((reg(c, a2) + 16u) & ~15u, c.r[v0]);
            ld128((reg(c, s2) + 32u) & ~15u, c.r[v0]);
            st128((reg(c, a2) + 32u) & ~15u, c.r[v0]);
            ld128((reg(c, s2) + 48u) & ~15u, c.r[v0]);
            c.budget -= 12;
            st128((reg(c, a2) + 48u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x002A7588u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 240u), 0u);
            st32((sp0 + 252u), reg(c, v0));
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            ld128((sp0 + 224u) & ~15u, c.r[v0]);
            c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
            st32((sp0 + 244u), 0u);
            li(c, a2, sp0 + 240u);
            st32((sp0 + 248u), 0u);
            c.budget -= 11;
            st128((sp0 + 240u) & ~15u, c.r[v0]); CALL(0x0021F580u, 0x002A75B4u);
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 48u));
            ld128((sp0 + 32u) & ~15u, c.r[s2]);
            ld128((sp0 + 16u) & ~15u, c.r[s1]);
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 5;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 400u);  c.pc = to; return true; }
        }
        li(c, a1, ld32((reg(c, gp) - 28968u)));
        c.r[v0].sd[0] = sx(0x3F800000u);
        li(c, v1, ld32((reg(c, s1) + 80u)));
        li(c, s2, ld32((reg(c, a1) + combate::camara)));
        st32((sp0 + 364u), reg(c, v0));
        st32((sp0 + 352u), 0u);
        st32((sp0 + 356u), 0u);
        st32((sp0 + 360u), 0u);
        ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
        st128((sp0 + 352u) & ~15u, c.r[v0]);
        li(c, s1, ld32((reg(c, a1) + combate::banco_sonidos)));
        c.budget -= 13;
        li(c, a0, sp0 + 64u); CALL(0x00322CE0u, 0x002A75F0u);
        ld128((reg(c, s2)) & ~15u, c.r[v0]);
        li(c, a2, sp0 + 64u);
        li(c, a0, sp0 + 128u);
        li(c, a1, sp0 + 352u);
        st128((reg(c, a2)) & ~15u, c.r[v0]);
        ld128((reg(c, s2) + 16u) & ~15u, c.r[v0]);
        st128((reg(c, a2) + 16u) & ~15u, c.r[v0]);
        ld128((reg(c, s2) + 32u) & ~15u, c.r[v0]);
        st128((reg(c, a2) + 32u) & ~15u, c.r[v0]);
        ld128((reg(c, s2) + 48u) & ~15u, c.r[v0]);
        c.budget -= 12;
        st128((reg(c, a2) + 48u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x002A7620u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 144u), 0u);
        st32((sp0 + 156u), reg(c, v0));
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
        ld128((sp0 + 128u) & ~15u, c.r[v0]);
        c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
        st32((sp0 + 148u), 0u);
        li(c, a2, sp0 + 144u);
        st32((sp0 + 152u), 0u);
        c.budget -= 11;
        st128((sp0 + 144u) & ~15u, c.r[v0]); CALL(0x0021F600u, 0x002A764Cu);
        c.budget -= 2;
    }
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.budget -= 1;
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 400u);  c.pc = to; return true; }
}

// FUN_002A77B0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 156540, 28CF10, 28D080, 28D350, 28D970, 28D9D0, 2B0B40, 322CE0, 322D30; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_002A77B0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 176u); sp0 = reg(c, sp);
    st64((sp0 + 96u), c.r[ra].d[0]);
    st128((sp0 + 80u) & ~15u, c.r[s1]);
    st128((sp0 + 64u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0] + 0ull;
    c.budget -= 7;
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull; CALL(0x002B0B40u, 0x002A77CCu);
    c.r[v1].d[0] = ld16((reg(c, s1) + 60u));
    li(c, a0, reg(c, s0) + 192u);
    c.r[v0].d[0] = ld16((reg(c, s0) + 92u));
    li(c, v1, reg(c, v1) << 16);
    c.r[v0].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
    c.budget -= 7;
    st32((reg(c, s0) + 7120u), reg(c, v0)); CALL(0x0028D9D0u, 0x002A77E8u);
    c.budget -= 2;
    li(c, a0, reg(c, s0) + 192u); CALL(0x0028D970u, 0x002A77F0u);
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    li(c, a0, reg(c, s0) + 192u);
    c.budget -= 4;
    li(c, a1, reg(c, v0) + 1164u); CALL(0x0028D080u, 0x002A7800u);
    c.r[v1].d[0] = ld16((reg(c, s0) + 1078u));
    c.r[v0].d[0] = c.r[v1].sd[0] < 29ll ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull + 0ull;
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002A7828u | kUnwind; return true; }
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
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        li(c, a0, reg(c, s0) + 192u);
        c.budget -= 4;
        li(c, a1, reg(c, v0) + 1164u); CALL(0x0028CF10u, 0x002A7844u);
    }
    c.budget -= 2;
    li(c, a0, reg(c, s0) + 192u); CALL(0x00156540u, 0x002A784Cu);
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
        c.f[19] = c.f[13]; CALL(0x00322D30u, 0x002A7924u);
        li(c, v0, 0u + 1u);
        c.budget -= 3;
        st8((reg(c, gp) - 29164u), static_cast<std::uint8_t>(reg(c, v0)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002A7858u | kUnwind; return true; }
    }
    c.budget -= 2;
    li(c, a0, sp0 + 112u); CALL(0x00322CE0u, 0x002A7860u);
    c.r[v0].sd[0] = sx(0x00410000u);
    li(c, a1, sp0 + 112u);
    li(c, v0, reg(c, v0) - 30736u);
    li(c, a0, reg(c, s0) + 192u);
    ld128((reg(c, v0)) & ~15u, c.r[t0]);
    ld128((reg(c, v0) + 16u) & ~15u, c.r[a3]);
    ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a1)) & ~15u, c.r[t0]);
    st128((reg(c, a1) + 16u) & ~15u, c.r[a3]);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((reg(c, a1) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, a1) + 48u) & ~15u, c.r[v0]);
    li(c, t9, ld32((reg(c, s0) + 468u)));
    li(c, t9, ld32((reg(c, t9) + 144u)));
    c.budget -= 16;
    c.r[a2].d[0] = 0ull + 0ull; VCALL(0x002A78A0u);
    c.f[1] = ld32((reg(c, s0) + 16872u));
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 6;
    { const bool t = !(c.fcr31 & kFpuCondition); li(c, a1, 0u + 1u);
        if (!t) {
            c.r[a1].d[0] = 0ull + 0ull;
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    li(c, a0, reg(c, s0) + 192u); CALL(0x0028D350u, 0x002A78C4u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 96u));
    ld128((sp0 + 80u) & ~15u, c.r[s1]);
    ld128((sp0 + 64u) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 176u);  c.pc = to; return true; }
}

// FUN_002A80B0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 11D2A0, 145500, 297CB0, 297D00, 2A2490, 2A3B50, 2B49A0, 322CE0, 3BC850, 3BC870; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_002A80B0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    c.budget -= 7;
    li(c, a0, reg(c, s0) + 16224u); CALL(0x002B49A0u, 0x002A80CCu);
    c.f[12] = ld32((reg(c, gp) - 30604u));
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
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x002A82D8u);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002A8108u | kUnwind; return true; }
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
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x002A8300u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A8108u | kUnwind; return true; }
        }
    }
    li(c, t9, ld32((reg(c, s0) + 16828u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s0) + 16824u); VCALL(0x002A8118u);
    c.budget -= 2;
    li(c, a0, ld32((reg(c, s0) + 80u))); CALL(0x00322CE0u, 0x002A8120u);
    c.r[v0].d[0] = 0ull + 0ull;
    c.r[v1].sd[0] = sx(0x3F800000u);
    st16((reg(c, s0) + 108u), static_cast<std::uint16_t>(reg(c, v0)));
    li(c, a0, 0u + 20u);
    st32((sp0 + 64u), 0u);
    st16((reg(c, s0) + 110u), static_cast<std::uint16_t>(reg(c, v0)));
    st32((sp0 + 76u), reg(c, v1));
    st32((sp0 + 68u), 0u);
    st32((sp0 + 72u), 0u);
    ld128((sp0 + 64u) & ~15u, c.r[v0]);
    st128((reg(c, s0) + 16848u) & ~15u, c.r[v0]);
    c.f[0] = ld32((reg(c, gp) - 30608u));
    c.budget -= 14;
    st32((reg(c, s0) + 16860u), c.f[0]); CALL(0x00100590u, 0x002A8158u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x003BC850u, 0x002A8168u);
        }
    }
    st32((reg(c, s0) + 16624u), reg(c, s1));
    li(c, a0, ld32((reg(c, s0) + 16624u)));
    c.budget -= 4;
    c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x003BC870u, 0x002A8178u);
    c.r[v0].sd[0] = sx(0x00470000u);
    li(c, v1, 0u + 1u);
    c.f[0] = ld32((reg(c, v0) - 3048u));
    st8((reg(c, s0) + 17072u), static_cast<std::uint8_t>(reg(c, v1)));
    st8((reg(c, s0) + 17073u), static_cast<std::uint8_t>(reg(c, v1)));
    li(c, a0, reg(c, s0) + 17088u);
    st32((reg(c, s0) + 17076u), c.f[0]);
    st8((reg(c, s0) + 17080u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 17081u), static_cast<std::uint8_t>(reg(c, v1)));
    c.budget -= 11;
    st8((reg(c, s0) + 17082u), static_cast<std::uint8_t>(0u)); CALL(0x00145500u, 0x002A81A4u);
    st8((reg(c, s0) + 17104u), static_cast<std::uint8_t>(0u));
    li(c, a0, reg(c, s0) + 17108u);
    c.budget -= 4;
    st8((reg(c, s0) + 17105u), static_cast<std::uint8_t>(0u)); CALL(0x002A3B50u, 0x002A81B4u);
    c.budget -= 2;
    li(c, a0, reg(c, s0) + 17120u); CALL(0x00297D00u, 0x002A81BCu);
    li(c, a0, reg(c, s0) + 17216u);
    c.budget -= 3;
    st32((reg(c, s0) + 17200u), 0u); CALL(0x002A2490u, 0x002A81C8u);
    c.budget -= 2;
    li(c, a0, reg(c, s0) + 17376u); CALL(0x00297CB0u, 0x002A81D0u);
    c.r[v1].sd[0] = sx(0x00470000u);
    st32((reg(c, s0) + 17360u), 0u);
    c.f[1] = ld32((reg(c, v1) + 176u));
    c.r[a3].d[0] = 0ull | 65535ull;
    st32((reg(c, s0) + 17280u), 0u);
    li(c, a2, 0u + 1u);
    st16((reg(c, s0) + 17428u), static_cast<std::uint16_t>(reg(c, a3)));
    li(c, a0, 0u - 1u);
    st16((reg(c, s0) + 17430u), static_cast<std::uint16_t>(0u));
    st8((reg(c, s0) + 17432u), static_cast<std::uint8_t>(reg(c, a2)));
    st32((reg(c, s0) + 17436u), 0u);
    c.r[v1].sd[0] = sx(0x00470000u);
    st32((reg(c, s0) + 17440u), 0u);
    c.f[0] = ld32((reg(c, v1) + 184u));
    st32((sp0 + 48u), 0u);
    st32((reg(c, s0) + 17444u), c.f[1]);
    st32((sp0 + 52u), 0u);
    st32((sp0 + 56u), 0u);
    c.r[v1].sd[0] = sx(0x3C230000u);
    st32((reg(c, s0) + 17448u), c.f[0]);
    c.r[a1].d[0] = c.r[v1].d[0] | 55050ull;
    st8((reg(c, s0) + 17452u), static_cast<std::uint8_t>(reg(c, a2)));
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((reg(c, s0) + 17456u), reg(c, a1));
    st32((reg(c, s0) + 17460u), 0u);
    st32((reg(c, s0) + 17464u), 0u);
    st32((reg(c, s0) + 17468u), 0u);
    st16((reg(c, s0) + 17472u), static_cast<std::uint16_t>(reg(c, a3)));
    st16((reg(c, s0) + 17476u), static_cast<std::uint16_t>(reg(c, a0)));
    st32((reg(c, s0) + 17480u), 0u);
    st8((reg(c, s0) + 17488u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 17489u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s0) + 16872u), 0u);
    st32((reg(c, s0) + 16876u), 0u);
    st32((reg(c, s0) + 16880u), 0u);
    st16((reg(c, s0) + 16888u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s0) + 16904u), static_cast<std::uint16_t>(0u));
    st32((reg(c, s0) + 16908u), 0u);
    st16((reg(c, s0) + 17630u), static_cast<std::uint16_t>(0u));
    st32((reg(c, s0) + 17632u), 0u);
    st8((reg(c, s0) + 17638u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s0) + 16892u), 0u);
    st32((reg(c, s0) + 16896u), 0u);
    st32((reg(c, s0) + 16900u), 0u);
    st32((reg(c, s0) + 17680u), 0u);
    st32((reg(c, s0) + 17684u), 0u);
    st8((reg(c, s0) + 17688u), static_cast<std::uint8_t>(0u));
    st16((reg(c, s0) + 16838u), static_cast<std::uint16_t>(0u));
    st32((sp0 + 60u), reg(c, v1));
    st32((reg(c, s0) + 17748u), 0u);
    st32((reg(c, s0) + 17752u), 0u);
    st8((reg(c, s0) + 17756u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 17757u), static_cast<std::uint8_t>(0u));
    st16((reg(c, s0) + 17758u), static_cast<std::uint16_t>(0u));
    st8((reg(c, s0) + 16608u), static_cast<std::uint8_t>(reg(c, a2)));
    ld128((sp0 + 48u) & ~15u, c.r[v1]);
    st8((reg(c, s0) + 16609u), static_cast<std::uint8_t>(0u));
    st128((reg(c, s0) + 17792u) & ~15u, c.r[v1]);
    st32((reg(c, s0) + 17812u), 0u);
    c.budget -= 61;
    st32((reg(c, s0) + 16992u), 0u);
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
}

// FUN_002A8C00: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1020B0, 13EF40, 1474F0, 28DA90, 28F8A0, 29E7B0, 2A93F0, 2A9420, 2A94C0, 2B0A90, 2B0C50, 2B4BD0, 322CE0, 329AF0, 329B50, 329C10. Evidencia: traduccion. Confianza: baja.
bool fighter_construct_002A8C00(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 272u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    c.r[s1].d[0] = c.r[a1].d[0] + 0ull;
    c.r[v0].d[0] = c.r[s1].d[0] << 48;
    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
    c.budget -= 10;
    { const bool t = c.r[v0].d[0] != 0ull; st128((sp0) & ~15u, c.r[s0]);
        if (t) {
            li(c, a0, reg(c, s2) + 17824u);
            li(c, v0, reg(c, s2) + 17888u);
            st32((reg(c, s2) + luchador::puntero_nodo), reg(c, a0));
            st32((reg(c, s2) + 1072u), reg(c, a0));
            c.budget -= 6;
            st32((reg(c, s2) + 448u), reg(c, v0)); CALL(0x00322CE0u, 0x002A9274u);
            c.budget -= 2;
            li(c, a0, reg(c, s2) + 17888u); CALL(0x0013EF40u, 0x002A927Cu);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002A8C2Cu | kUnwind; return true; }
        } else {
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.budget -= 1;
        }
    }
    c.r[a1].d[0] = 0ull + 0ull;
    c.budget -= 3;
    c.r[a2].d[0] = 0ull + 0ull; CALL(0x002B0C50u, 0x002A8C38u);
    li(c, a0, reg(c, s2) + 192u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull + 0ull; CALL(0x0028DA90u, 0x002A8C44u);
    c.budget -= 2;
    li(c, a0, reg(c, s2) + 15104u); CALL(0x0028F8A0u, 0x002A8C4Cu);
    c.budget -= 2;
    li(c, a0, reg(c, s2) + luchador::estado); CALL(0x002B4BD0u, 0x002A8C54u);
    c.r[v0].sd[0] = sx(0x004D0000u);
    c.r[v1].sd[0] = sx(0x004D0000u);
    li(c, v0, reg(c, v0) - 19520u);
    c.r[t3].sd[0] = sx(0x004D0000u);
    st32((reg(c, s2) + luchador::tabla_virtual), reg(c, v0));
    li(c, v1, reg(c, v1) - 19496u);
    c.r[v0].sd[0] = sx(0x004D0000u);
    c.r[t1].sd[0] = sx(0x004D0000u);
    li(c, v0, reg(c, v0) - 19404u);
    st32((reg(c, s2) + 76u), reg(c, v1));
    st32((reg(c, s2) + 468u), reg(c, v0));
    c.r[t0].sd[0] = sx(0x004D0000u);
    li(c, t2, ld32((reg(c, s2) + 448u)));
    li(c, t3, reg(c, t3) - 19108u);
    c.r[a3].sd[0] = sx(0x004D0000u);
    c.r[v0].sd[0] = sx(0x3E990000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 39322ull;
    li(c, s0, reg(c, s2) + 16640u);
    li(c, t1, reg(c, t1) - 19332u);
    li(c, t0, reg(c, t0) - 19300u);
    li(c, a3, reg(c, a3) - 19156u);
    li(c, a2, reg(c, s2) + 17888u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    st32((reg(c, t2) + 16u), reg(c, t3));
    li(c, a1, sp0 + 96u);
    st32((reg(c, s2) + 624u), reg(c, t1));
    st32((reg(c, s2) + 952u), reg(c, t0));
    st32((reg(c, s2) + 16216u), reg(c, a3));
    li(c, a3, ld32((reg(c, s2) + 448u)));
    li(c, a2, reg(c, a2) - reg(c, a3));
    st32((reg(c, a3) + 20u), reg(c, a2));
    st8((reg(c, s2) + 16608u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s2) + 16609u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s2) + 16612u), 0u);
    st32((reg(c, s2) + 16616u), 0u);
    st32((reg(c, s2) + luchador::control), 0u);
    st32((reg(c, s2) + 16624u), 0u);
    st32((reg(c, s2) + 16628u), 0u);
    st32((reg(c, s2) + 16632u), 0u);
    st32((sp0 + 108u), reg(c, v0));
    st32((sp0 + 96u), reg(c, v1));
    st32((sp0 + 100u), reg(c, v1));
    c.budget -= 45;
    st32((sp0 + 104u), reg(c, v1)); CALL(0x00329C10u, 0x002A8D08u);
    c.r[v0].sd[0] = sx(0x004C0000u);
    c.r[a1].sd[0] = sx(0x002B0000u);
    li(c, v0, reg(c, v0) - 10288u);
    c.r[a2].sd[0] = sx(0x001A0000u);
    li(c, a0, reg(c, s2) + 16688u);
    st32((reg(c, s0) + 32u), reg(c, v0));
    li(c, a1, reg(c, a1) - 27408u);
    li(c, a2, reg(c, a2) - 31040u);
    li(c, a3, 0u + 64u);
    c.budget -= 11;
    li(c, t0, 0u + 2u); CALL(0x001020B0u, 0x002A8D34u);
    st16((reg(c, s2) + luchador::estado_accion), static_cast<std::uint16_t>(0u));
    c.r[v1].sd[0] = sx(0x004C0000u);
    st16((reg(c, s2) + luchador::accion), static_cast<std::uint16_t>(0u));
    li(c, v1, reg(c, v1) - 26720u);
    st16((reg(c, s2) + luchador::variante), static_cast<std::uint16_t>(0u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((reg(c, s2) + 16828u), reg(c, v1));
    li(c, a0, reg(c, s2) + 17088u);
    st32((reg(c, s2) + 16824u), 0u);
    st32((reg(c, s2) + luchador::vel_x), 0u);
    st32((reg(c, s2) + luchador::vel_y), 0u);
    st32((reg(c, s2) + luchador::vel_z), 0u);
    st32((reg(c, s2) + 16860u), reg(c, v0));
    st32((reg(c, s2) + 17004u), 0u);
    st32((reg(c, s2) + 17024u), 0u);
    st32((reg(c, s2) + 17028u), 0u);
    st32((reg(c, s2) + 17032u), 0u);
    c.budget -= 19;
    st32((reg(c, s2) + 17036u), reg(c, v0)); CALL(0x001474F0u, 0x002A8D80u);
    c.budget -= 2;
    li(c, a0, reg(c, s2) + luchador::choque_escenario); CALL(0x002A94C0u, 0x002A8D88u);
    c.budget -= 2;
    li(c, a0, reg(c, s2) + 17216u); CALL(0x002A9420u, 0x002A8D90u);
    c.budget -= 2;
    li(c, a0, reg(c, s2) + 17376u); CALL(0x002A93F0u, 0x002A8D98u);
    st32((reg(c, s2) + 17648u), 0u);
    li(c, v0, reg(c, s2) + 17648u);
    li(c, a2, reg(c, v0) + 16u);
    st32((reg(c, s2) + 17652u), 0u);
    st32((reg(c, s2) + 17656u), 0u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((reg(c, s2) + 17660u), reg(c, v0));
    li(c, v0, reg(c, s2) + 17680u);
    c.r[at].d[0] = c.r[a2].d[0] < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 11;
    if (c.r[at].d[0] != 0ull) {
        li(c, a1, reg(c, s2) + 17664u);
        li(c, a0, reg(c, s2) + 17552u);
        li(c, v0, reg(c, v0) - reg(c, a1));
        li(c, v1, reg(c, v0) + 15u);
        c.budget -= 6;
        { const bool t = c.r[v1].sd[0] >= 0; li(c, v0, static_cast<std::uint32_t>(sx(reg(c, v1)) >> 4));
            if (!t) {
                li(c, v0, reg(c, v1) + 15u);
                li(c, v0, static_cast<std::uint32_t>(sx(reg(c, v0)) >> 4));
                c.budget -= 2;
            }
        }
        li(c, v0, reg(c, v0) + 1u);
        c.r[at].d[0] = c.r[v0].sd[0] < 9ll ? 1ull : 0ull;
        c.budget -= 4;
        if (c.r[at].d[0] == 0ull) {
            li(c, v0, reg(c, s2) + 17680u);
            c.r[at].d[0] = c.r[v0].d[0] < c.r[a1].d[0] ? 1ull : 0ull;
            c.budget -= 4;
            if (c.r[at].d[0] == 0ull) {
                c.r[v1].sd[0] = sx(0x3F800000u);
                c.budget -= 1;
                { bool again;
                do {
                    st32((reg(c, a2)), 0u);
                    st32((reg(c, a2) + 4u), 0u);
                    st32((reg(c, a2) + 8u), 0u);
                    st32((reg(c, a2) + 12u), reg(c, v1));
                    st32((reg(c, a2) + 16u), 0u);
                    st32((reg(c, a2) + 20u), 0u);
                    st32((reg(c, a2) + 24u), 0u);
                    st32((reg(c, a2) + 28u), reg(c, v1));
                    st32((reg(c, a2) + 32u), 0u);
                    st32((reg(c, a2) + 36u), 0u);
                    st32((reg(c, a2) + 40u), 0u);
                    st32((reg(c, a2) + 44u), reg(c, v1));
                    st32((reg(c, a2) + 48u), 0u);
                    st32((reg(c, a2) + 52u), 0u);
                    st32((reg(c, a2) + 56u), 0u);
                    st32((reg(c, a2) + 60u), reg(c, v1));
                    st32((reg(c, a2) + 64u), 0u);
                    st32((reg(c, a2) + 68u), 0u);
                    st32((reg(c, a2) + 72u), 0u);
                    st32((reg(c, a2) + 76u), reg(c, v1));
                    st32((reg(c, a2) + 80u), 0u);
                    st32((reg(c, a2) + 84u), 0u);
                    st32((reg(c, a2) + 88u), 0u);
                    st32((reg(c, a2) + 92u), reg(c, v1));
                    st32((reg(c, a2) + 96u), 0u);
                    st32((reg(c, a2) + 100u), 0u);
                    st32((reg(c, a2) + 104u), 0u);
                    st32((reg(c, a2) + 108u), reg(c, v1));
                    st32((reg(c, a2) + 112u), 0u);
                    st32((reg(c, a2) + 116u), 0u);
                    st32((reg(c, a2) + 120u), 0u);
                    st32((reg(c, a2) + 124u), reg(c, v1));
                    li(c, a2, reg(c, a2) + 128u);
                    c.r[v0].d[0] = c.r[a2].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
                    c.budget -= 36;
                    again = c.r[v0].d[0] != 0ull;
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A8E08u | kUnwind; return true; } }
                } while (again); }
            }
        }
        li(c, a0, reg(c, s2) + 17680u);
        c.r[at].d[0] = c.r[a2].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
        c.budget -= 4;
        if (c.r[at].d[0] != 0ull) {
            c.r[v1].sd[0] = sx(0x3F800000u);
            c.budget -= 1;
            { bool again;
            do {
                st32((reg(c, a2)), 0u);
                st32((reg(c, a2) + 4u), 0u);
                st32((reg(c, a2) + 8u), 0u);
                st32((reg(c, a2) + 12u), reg(c, v1));
                li(c, a2, reg(c, a2) + 16u);
                c.r[v0].d[0] = c.r[a2].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
                c.budget -= 8;
                again = c.r[v0].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A8EACu | kUnwind; return true; } }
            } while (again); }
            c.budget -= 1;
        }
    }
    li(c, v0, reg(c, s2) + 17712u);
    st32((reg(c, s2) + 17712u), 0u);
    li(c, a2, reg(c, v0) + 16u);
    st32((reg(c, s2) + 17716u), 0u);
    li(c, v0, reg(c, s2) + luchador::bba_personaje);
    st32((reg(c, s2) + 17720u), 0u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.r[at].d[0] = c.r[a2].d[0] < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 10;
    { const bool t = c.r[at].d[0] == 0ull; st32((reg(c, s2) + 17724u), reg(c, v1));
        if (!t) {
            li(c, a1, reg(c, s2) + 17728u);
            li(c, a0, reg(c, s2) + 17616u);
            li(c, v0, reg(c, v0) - reg(c, a1));
            li(c, v1, reg(c, v0) + 15u);
            c.budget -= 6;
            { const bool t = c.r[v1].sd[0] >= 0; li(c, v0, static_cast<std::uint32_t>(sx(reg(c, v1)) >> 4));
                if (!t) {
                    li(c, v0, reg(c, v1) + 15u);
                    li(c, v0, static_cast<std::uint32_t>(sx(reg(c, v0)) >> 4));
                    c.budget -= 2;
                }
            }
            li(c, v0, reg(c, v0) + 1u);
            c.r[at].d[0] = c.r[v0].sd[0] < 9ll ? 1ull : 0ull;
            c.budget -= 4;
            if (c.r[at].d[0] == 0ull) {
                li(c, v0, reg(c, s2) + luchador::bba_personaje);
                c.r[at].d[0] = c.r[v0].d[0] < c.r[a1].d[0] ? 1ull : 0ull;
                c.budget -= 4;
                if (c.r[at].d[0] == 0ull) {
                    c.r[v1].sd[0] = sx(0x3F800000u);
                    c.budget -= 1;
                    { bool again;
                    do {
                        st32((reg(c, a2)), 0u);
                        st32((reg(c, a2) + 4u), 0u);
                        st32((reg(c, a2) + 8u), 0u);
                        st32((reg(c, a2) + 12u), reg(c, v1));
                        st32((reg(c, a2) + 16u), 0u);
                        st32((reg(c, a2) + 20u), 0u);
                        st32((reg(c, a2) + 24u), 0u);
                        st32((reg(c, a2) + 28u), reg(c, v1));
                        st32((reg(c, a2) + 32u), 0u);
                        st32((reg(c, a2) + 36u), 0u);
                        st32((reg(c, a2) + 40u), 0u);
                        st32((reg(c, a2) + 44u), reg(c, v1));
                        st32((reg(c, a2) + 48u), 0u);
                        st32((reg(c, a2) + 52u), 0u);
                        st32((reg(c, a2) + 56u), 0u);
                        st32((reg(c, a2) + 60u), reg(c, v1));
                        st32((reg(c, a2) + 64u), 0u);
                        st32((reg(c, a2) + 68u), 0u);
                        st32((reg(c, a2) + 72u), 0u);
                        st32((reg(c, a2) + 76u), reg(c, v1));
                        st32((reg(c, a2) + 80u), 0u);
                        st32((reg(c, a2) + 84u), 0u);
                        st32((reg(c, a2) + 88u), 0u);
                        st32((reg(c, a2) + 92u), reg(c, v1));
                        st32((reg(c, a2) + 96u), 0u);
                        st32((reg(c, a2) + 100u), 0u);
                        st32((reg(c, a2) + 104u), 0u);
                        st32((reg(c, a2) + 108u), reg(c, v1));
                        st32((reg(c, a2) + 112u), 0u);
                        st32((reg(c, a2) + 116u), 0u);
                        st32((reg(c, a2) + 120u), 0u);
                        st32((reg(c, a2) + 124u), reg(c, v1));
                        li(c, a2, reg(c, a2) + 128u);
                        c.r[v0].d[0] = c.r[a2].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
                        c.budget -= 36;
                        again = c.r[v0].d[0] != 0ull;
                        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A8F3Cu | kUnwind; return true; } }
                    } while (again); }
                    c.budget -= 1;
                }
            }
            li(c, a0, reg(c, s2) + luchador::bba_personaje);
            c.r[at].d[0] = c.r[a2].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
            c.budget -= 4;
            if (c.r[at].d[0] != 0ull) {
                c.r[v1].sd[0] = sx(0x3F800000u);
                c.budget -= 1;
                { bool again;
                do {
                    st32((reg(c, a2)), 0u);
                    st32((reg(c, a2) + 4u), 0u);
                    st32((reg(c, a2) + 8u), 0u);
                    st32((reg(c, a2) + 12u), reg(c, v1));
                    li(c, a2, reg(c, a2) + 16u);
                    c.r[v0].d[0] = c.r[a2].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
                    c.budget -= 8;
                    again = c.r[v0].d[0] != 0ull;
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A8FE4u | kUnwind; return true; } }
                } while (again); }
                c.budget -= 1;
            }
        }
    }
    li(c, v0, 0u - 1u);
    st16((reg(c, s2) + luchador::bba_personaje), static_cast<std::uint16_t>(reg(c, v0)));
    c.r[a3].sd[0] = sx(0x3F800000u);
    st8((reg(c, s2) + 17760u), static_cast<std::uint8_t>(0u));
    c.r[v0].sd[0] = sx(0x3F420000u);
    st8((reg(c, s2) + 17761u), static_cast<std::uint8_t>(0u));
    c.r[v1].d[0] = c.r[v0].d[0] | 36700ull;
    st8((reg(c, s2) + 17762u), static_cast<std::uint8_t>(0u));
    c.r[v0].sd[0] = sx(0x3ECC0000u);
    st8((reg(c, s2) + 17763u), static_cast<std::uint8_t>(0u));
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    st8((reg(c, s2) + 17764u), static_cast<std::uint8_t>(0u));
    li(c, a0, sp0 + 192u);
    st8((reg(c, s2) + 17765u), static_cast<std::uint8_t>(0u));
    li(c, a1, sp0 + 80u);
    st32((reg(c, s2) + 17776u), 0u);
    li(c, a2, sp0 + 256u);
    st32((reg(c, s2) + 17780u), 0u);
    st32((reg(c, s2) + 17784u), 0u);
    st32((reg(c, s2) + 17788u), reg(c, a3));
    st32((reg(c, s2) + 17792u), 0u);
    st32((reg(c, s2) + 17796u), 0u);
    st32((reg(c, s2) + 17800u), 0u);
    st32((reg(c, s2) + 17804u), reg(c, a3));
    st32((sp0 + 268u), reg(c, a3));
    st32((sp0 + 260u), reg(c, v1));
    st32((sp0 + 264u), reg(c, v1));
    st32((sp0 + 80u), reg(c, v0));
    st32((sp0 + 84u), reg(c, v0));
    st32((sp0 + 88u), reg(c, v0));
    st32((sp0 + 256u), 0u);
    c.budget -= 33;
    st32((sp0 + 92u), 0u); CALL(0x00329B50u, 0x002A908Cu);
    ld128((sp0 + 192u) & ~15u, c.r[v0]);
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, a0, sp0 + 224u);
    li(c, v1, reg(c, v1) - 10320u);
    st32((reg(c, a0)), reg(c, v1));
    st128((reg(c, s2) + 16688u) & ~15u, c.r[v0]);
    li(c, v0, ld32((sp0 + 208u)));
    st32((reg(c, s2) + 16704u), reg(c, v0));
    c.f[2] = ld32((sp0 + 212u));
    c.f[1] = ld32((sp0 + 216u));
    c.f[0] = ld32((sp0 + 220u));
    st32((reg(c, s2) + 16708u), c.f[2]);
    st32((reg(c, s2) + 16712u), c.f[1]);
    st32((reg(c, s2) + 16716u), c.f[0]);
    ld128((sp0 + 240u) & ~15u, c.r[v0]);
    c.budget -= 17;
    st128((reg(c, s2) + 16736u) & ~15u, c.r[v0]);
    st32((reg(c, a0)), reg(c, v1));
    c.r[a1].d[0] = 0ull + 0ull;
    c.budget -= 4;
    li(c, a0, sp0 + 192u); CALL(0x00329AF0u, 0x002A9294u);
    c.budget -= 2;
    c.r[v0].sd[0] = sx(0xC1200000u);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x002A90D0u | kUnwind; return true; }
    li(c, a0, sp0 + 112u);
    st32((sp0 + 180u), reg(c, v0));
    li(c, a1, sp0 + 64u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    li(c, a2, sp0 + 176u);
    st32((sp0 + 188u), reg(c, v0));
    st32((sp0 + 64u), reg(c, v0));
    st32((sp0 + 68u), reg(c, v0));
    st32((sp0 + 72u), reg(c, v0));
    st32((sp0 + 176u), 0u);
    st32((sp0 + 184u), 0u);
    c.budget -= 13;
    st32((sp0 + 76u), 0u); CALL(0x00329B50u, 0x002A9104u);
    ld128((sp0 + 112u) & ~15u, c.r[v0]);
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, a0, sp0 + 144u);
    li(c, v1, reg(c, v1) - 10320u);
    st32((reg(c, a0)), reg(c, v1));
    st128((reg(c, s2) + 16752u) & ~15u, c.r[v0]);
    li(c, v0, ld32((sp0 + 128u)));
    st32((reg(c, s2) + 16768u), reg(c, v0));
    c.f[2] = ld32((sp0 + 132u));
    c.f[1] = ld32((sp0 + 136u));
    c.f[0] = ld32((sp0 + 140u));
    st32((reg(c, s2) + 16772u), c.f[2]);
    st32((reg(c, s2) + 16776u), c.f[1]);
    st32((reg(c, s2) + 16780u), c.f[0]);
    ld128((sp0 + 160u) & ~15u, c.r[v0]);
    c.budget -= 17;
    st128((reg(c, s2) + 16800u) & ~15u, c.r[v0]);
    st32((reg(c, a0)), reg(c, v1));
    c.r[a1].d[0] = 0ull + 0ull;
    c.budget -= 4;
    li(c, a0, sp0 + 112u); CALL(0x00329AF0u, 0x002A92ACu);
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x002A9148u | kUnwind; return true; }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002B0A90u, 0x002A9150u);
    st16((reg(c, s2) + 16916u), static_cast<std::uint16_t>(0u));
    li(c, a0, 0u + 1u);
    st8((reg(c, s2) + 16918u), static_cast<std::uint8_t>(0u));
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((reg(c, s2) + 16920u), 0u);
    c.r[v0].d[0] = 0ull + 0ull;
    st8((reg(c, s2) + 16924u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s2) + 16925u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s2) + 16926u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s2) + 16927u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s2) + 16928u), static_cast<std::uint8_t>(reg(c, a0)));
    st32((reg(c, s2) + 16932u), reg(c, v1));
    st32((reg(c, s2) + 16936u), reg(c, v1));
    c.budget -= 13;
    { bool again;
    do {
        c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
        li(c, v1, reg(c, v0) + 1u);
        li(c, a0, reg(c, s2) + reg(c, a0));
        c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
        st8((reg(c, a0) + 16940u), static_cast<std::uint8_t>(0u));
        li(c, v1, reg(c, s2) + reg(c, v1));
        st8((reg(c, v1) + 16940u), static_cast<std::uint8_t>(0u));
        li(c, v1, reg(c, v0) + 2u);
        c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
        li(c, v1, reg(c, v0) + 3u);
        li(c, a0, reg(c, s2) + reg(c, a0));
        c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
        st8((reg(c, a0) + 16940u), static_cast<std::uint8_t>(0u));
        li(c, v1, reg(c, s2) + reg(c, v1));
        st8((reg(c, v1) + 16940u), static_cast<std::uint8_t>(0u));
        li(c, v1, reg(c, v0) + 4u);
        c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
        li(c, v1, reg(c, v0) + 5u);
        li(c, a0, reg(c, s2) + reg(c, a0));
        c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
        st8((reg(c, a0) + 16940u), static_cast<std::uint8_t>(0u));
        li(c, v1, reg(c, s2) + reg(c, v1));
        st8((reg(c, v1) + 16940u), static_cast<std::uint8_t>(0u));
        li(c, v1, reg(c, v0) + 6u);
        c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
        li(c, v0, reg(c, v0) + 7u);
        li(c, v1, reg(c, s2) + reg(c, v1));
        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
        st8((reg(c, v1) + 16940u), static_cast<std::uint8_t>(0u));
        c.r[v1].d[0] = c.r[v0].sd[0] < 14ll ? 1ull : 0ull;
        c.budget -= 32;
        again = c.r[v1].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002A9184u | kUnwind; return true; } }
    } while (again); }
    li(c, a0, reg(c, s2) + 16955u);
    c.budget -= 3;
    st8((reg(c, s2) + 16954u), static_cast<std::uint8_t>(0u)); CALL(0x0029E7B0u, 0x002A9210u);
    li(c, a1, 0u + 1u);
    li(c, a0, 0u - 1u);
    st16((reg(c, s2) + 16958u), static_cast<std::uint16_t>(reg(c, a1)));
    c.r[v1].sd[0] = sx(0x3F800000u);
    st8((reg(c, s2) + 16960u), static_cast<std::uint8_t>(0u));
    c.r[v0].d[0] = c.r[s2].d[0] + 0ull;
    st8((reg(c, s2) + 16961u), static_cast<std::uint8_t>(reg(c, a1)));
    st16((reg(c, s2) + luchador::bba_variante), static_cast<std::uint16_t>(reg(c, a0)));
    st16((reg(c, s2) + 16964u), static_cast<std::uint16_t>(reg(c, a1)));
    st8((reg(c, s2) + 16966u), static_cast<std::uint8_t>(reg(c, a1)));
    st32((reg(c, s2) + 16968u), reg(c, v1));
    st8((reg(c, s2) + 16972u), static_cast<std::uint8_t>(0u));
    st32((reg(c, s2) + 16976u), 0u);
    st32((reg(c, s2) + 16980u), 0u);
    st8((reg(c, s2) + 16984u), static_cast<std::uint8_t>(reg(c, a1)));
    st8((reg(c, s2) + 16985u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s2) + 16986u), static_cast<std::uint8_t>(0u));
    c.budget -= 19;
    st8((reg(c, s2) + 16987u), static_cast<std::uint8_t>(0u));
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 272u);  c.pc = to; return true; }
}

// FUN_002AFD80: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CF48, 145DE0, 145F00, 146250, 1464B0, 323B10, 323DD0, 323E30, 323F00; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_002AFD80(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 816u); sp0 = reg(c, sp);
    st64((sp0 + 176u), c.r[ra].d[0]);
    st128((sp0 + 160u) & ~15u, c.r[s8]);
    st128((sp0 + 144u) & ~15u, c.r[s7]);
    st128((sp0 + 128u) & ~15u, c.r[s6]);
    st128((sp0 + 112u) & ~15u, c.r[s5]);
    c.r[s6].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 96u) & ~15u, c.r[s4]);
    st128((sp0 + 80u) & ~15u, c.r[s3]);
    st128((sp0 + 64u) & ~15u, c.r[s2]);
    st128((sp0 + 48u) & ~15u, c.r[s1]);
    st128((sp0 + 32u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = 0ull + 0ull;
    st32((sp0 + 20u), c.f[25]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 16u), c.f[24]);
    st32((sp0 + 12u), c.f[23]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    c.f[25] = ld32((reg(c, a0) + 160u));
    li(c, a2, ld32((reg(c, a0) + luchador::puntero_nodo)));
    c.f[24] = ld32((reg(c, a1) + 160u));
    li(c, v1, ld32((reg(c, a1) + luchador::puntero_nodo)));
    c.r[v0].d[0] = ld8((reg(c, a0) + 166u));
    li(c, s3, reg(c, a2) + 48u);
    c.f[23] = fp::ee::add(c.fcr31, c.f[25], c.f[24]);
    c.budget -= 29;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s2, reg(c, v1) + 48u);
        if (t) {
            c.budget -= 2;
            li(c, a0, reg(c, s0) + luchador::delta_x); CALL(0x00323E30u, 0x002AFF2Cu);
            c.r[v0].sd[0] = sx(0x3E800000u);
            c.f[1] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 6;
            { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002AFDF4u | kUnwind; return true; } goto L_002AFDF4; } }
            c.budget -= 2;
            c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002AFDF4u | kUnwind; return true; }
        }
    }
L_002AFDF4:;
    li(c, v0, sp0 + 736u);
    ld128((reg(c, s3)) & ~15u, c.r[a0]);
    st32((reg(c, v0)), 0u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[v1].d[0] = ld8((reg(c, s6) + 166u));
    st32((sp0 + 748u), reg(c, v0));
    li(c, v0, sp0 + 752u);
    st32((sp0 + 740u), 0u);
    st8((reg(c, v0)), static_cast<std::uint8_t>(reg(c, s1)));
    st32((sp0 + 744u), 0u);
    li(c, v0, sp0 + 736u);
    st32((sp0 + 720u), reg(c, s3));
    c.r[s1].d[0] = 0ull + 0ull;
    c.budget -= 15;
    { const bool t = c.r[v1].d[0] == 0ull; st128((reg(c, v0)) & ~15u, c.r[a0]);
        if (!t) {
            c.budget -= 2;
            li(c, a0, reg(c, s6) + luchador::delta_x); CALL(0x00323E30u, 0x002AFE38u);
            c.r[v0].sd[0] = sx(0x3E800000u);
            c.f[1] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 6;
            if (!(!(c.fcr31 & kFpuCondition))) {
                c.r[s1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                c.budget -= 1;
            }
        }
    }
    ld128((reg(c, s2)) & ~15u, c.r[v0]);
    c.r[a1].sd[0] = sx(0x3F800000u);
    li(c, a2, sp0 + 784u);
    li(c, a0, sp0 + 708u);
    st32((reg(c, a2)), 0u);
    li(c, v1, sp0 + 692u);
    st32((sp0 + 788u), 0u);
    st32((sp0 + 792u), 0u);
    st32((sp0 + 796u), reg(c, a1));
    st128((reg(c, a2)) & ~15u, c.r[v0]);
    st32((sp0 + 704u), 0u);
    st32((reg(c, a0)), 0u);
    st32((sp0 + 712u), 0u);
    st32((sp0 + 716u), reg(c, a1));
    ld128((reg(c, s3)) & ~15u, c.r[v0]);
    st8((sp0 + 800u), static_cast<std::uint8_t>(reg(c, s1)));
    st32((sp0 + 768u), reg(c, s2));
    st128((sp0 + 704u) & ~15u, c.r[v0]);
    st32((sp0 + 700u), reg(c, a1));
    st32((sp0 + 688u), 0u);
    st32((reg(c, v1)), 0u);
    st32((sp0 + 696u), 0u);
    ld128((reg(c, s2)) & ~15u, c.r[v0]);
    st128((sp0 + 688u) & ~15u, c.r[v0]);
    c.f[0] = ld32((reg(c, s2) + 4u));
    st32((reg(c, a0)), c.f[0]);
    c.f[0] = ld32((reg(c, s3) + 4u));
    st32((reg(c, v1)), c.f[0]);
    c.f[1] = ld32((reg(c, s3) + 4u));
    c.f[0] = ld32((reg(c, s2) + 4u));
    c.budget -= 32;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]); CALL(0x0011CF48u, 0x002AFED4u);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[23]));
    c.budget -= 3;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        st8((reg(c, s0) + 100u), static_cast<std::uint8_t>(0u));
    } else {
        c.r[v1].d[0] = ld16((reg(c, s0) + 84u));
        c.budget -= 3;
        if (c.r[v1].d[0] == 0ull) {
            c.budget -= 2;
            c.r[v1].d[0] = c.r[s0].d[0] + 0ull;
        } else {
            c.r[v1].d[0] = 0ull + 0ull;
            c.budget -= 1;
        }
        c.budget -= 2;
        if (c.r[v1].d[0] != 0ull) {
            li(c, a0, ld32((reg(c, v1) + 448u)));
            li(c, t9, ld32((reg(c, a0) + 16u)));
            li(c, t9, ld32((reg(c, t9) + 32u)));
            c.budget -= 5;
            VCALL(0x002AFF14u);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                { const bool t = 0ull == 0ull; st8((reg(c, s0) + 100u), static_cast<std::uint8_t>(0u));  if (t) { goto L_002B09B8; } }
            }
        }
        c.r[v1].d[0] = ld16((reg(c, s6) + 84u));
        c.budget -= 3;
        if (c.r[v1].d[0] == 0ull) {
            c.budget -= 2;
            c.r[v1].d[0] = c.r[s6].d[0] + 0ull;
        } else {
            c.r[v1].d[0] = 0ull + 0ull;
            c.budget -= 1;
        }
        c.budget -= 2;
        if (c.r[v1].d[0] != 0ull) {
            li(c, a0, ld32((reg(c, v1) + 448u)));
            li(c, t9, ld32((reg(c, a0) + 16u)));
            li(c, t9, ld32((reg(c, t9) + 32u)));
            c.budget -= 5;
            VCALL(0x002AFF88u);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                { const bool t = 0ull == 0ull; st8((reg(c, s0) + 100u), static_cast<std::uint8_t>(0u));  if (t) { goto L_002B09B8; } }
            }
        }
        c.r[a2].d[0] = ld16((reg(c, s0) + 164u));
        li(c, a1, 0u + 2u);
        c.r[a3].d[0] = ld16((reg(c, s6) + 164u));
        c.budget -= 5;
        { const bool t = c.r[a2].d[0] == c.r[a1].d[0]; li(c, t0, 0u - 1u);
            if (!t) {
                li(c, a0, 0u + 1u);
                c.budget -= 3;
                if (c.r[a2].d[0] != c.r[a0].d[0]) {
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; li(c, a0, ld32((reg(c, s6) + 88u)));  if (t) { goto L_002B0024; } }
                }
                c.r[v1].d[0] = c.r[a3].d[0] & 65535ull;
                c.budget -= 3;
                if (c.r[v1].d[0] != c.r[a1].d[0]) {
                    c.budget -= 2;
                    if (c.r[v1].d[0] != c.r[a0].d[0]) {
                        c.budget -= 2;
                    } else {
                        c.budget -= 2;
                        c.r[t0].d[0] = 0ull + 0ull;
                    }
                } else {
                    c.r[t0].d[0] = c.r[a0].d[0] << 48;
                    c.budget -= 3;
                    c.r[t0].d[0] = static_cast<std::uint64_t>(c.r[t0].sd[0] >> 48);
                }
            } else {
                c.r[a0].d[0] = c.r[a3].d[0] & 65535ull;
                c.budget -= 3;
                if (c.r[a0].d[0] != c.r[a1].d[0]) {
                    li(c, v1, 0u + 1u);
                    c.budget -= 1;
                    c.budget -= 2;
                    if (c.r[a0].d[0] != c.r[v1].d[0]) {
                        c.budget -= 2;
                    } else {
                        c.r[t0].d[0] = c.r[a1].d[0] << 48;
                        c.budget -= 3;
                        c.r[t0].d[0] = static_cast<std::uint64_t>(c.r[t0].sd[0] >> 48);
                    }
                } else {
                    li(c, t0, 0u + 3u);
                    c.budget -= 1;
                }
            }
        }
        li(c, a0, ld32((reg(c, s6) + 88u)));
        c.budget -= 1;
L_002B0024:;
        li(c, v1, ld32((reg(c, s0) + 88u)));
        c.budget -= 1;
        c.r[a1].d[0] = ld16((reg(c, a0) + 60u));
        c.budget -= 1;
        c.r[a0].d[0] = ld16((reg(c, v1) + 60u));
        c.budget -= 1;
        c.budget -= 2;
        { const bool t = c.r[a0].d[0] == c.r[a1].d[0]; c.r[s8].d[0] = 0ull + 0ull;  if (t) { goto L_002B07BC; } }
        li(c, v1, 0u + 1u);
        c.budget -= 3;
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            c.budget -= 2;
            { const bool t = c.r[a1].d[0] == 0ull;  if (t) { goto L_002B0798; } }
        }
        c.budget -= 2;
        { const bool t = c.r[a2].d[0] == 0ull;  if (t) { goto L_002B08D4; } }
        c.r[v1].d[0] = c.r[a3].d[0] & 65535ull;
        c.budget -= 1;
        c.budget -= 2;
        { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_002B08D4; } }
        c.r[s1].d[0] = c.r[t0].d[0] << 48;
        li(c, v0, 0u + 2u);
        c.r[s1].d[0] = static_cast<std::uint64_t>(c.r[s1].sd[0] >> 48);
        c.r[s4].d[0] = 0ull + 0ull;
        c.budget -= 6;
        { const bool t = c.r[s1].d[0] == c.r[v0].d[0]; c.r[s5].d[0] = 0ull + 0ull;
            if (!t) {
                li(c, v1, 0u + 1u);
                c.budget -= 3;
                if (c.r[s1].d[0] != c.r[v1].d[0]) {
                    li(c, v0, 0u + 3u);
                    c.budget -= 3;
                    if (c.r[s1].d[0] != c.r[v0].d[0]) {
                        c.budget -= 2;
                        if (c.r[s1].d[0] != 0ull) {
                            c.budget -= 2;
                            { const bool t = 0ull == 0ull; c.f[5] = ld32((reg(c, s3) + 8u));  if (t) { goto L_002B00BC; } }
                        }
                        c.r[s4].d[0] = c.r[v1].d[0] & 255ull;
                        c.budget -= 3;
                        c.r[s5].d[0] = c.r[s4].d[0] + 0ull;
                    }
                } else {
                    c.budget -= 2;
                    c.r[s4].d[0] = c.r[v1].d[0] & 255ull;
                }
            } else {
                c.r[s5].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                c.budget -= 1;
            }
        }
        c.f[5] = ld32((reg(c, s3) + 8u));
        c.budget -= 1;
L_002B00BC:;
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[4] = ld32((reg(c, s2) + 8u));
        st32((sp0 + 460u), reg(c, v0));
        c.f[3] = ld32((reg(c, s3) + 4u));
        li(c, a0, sp0 + 256u);
        c.f[2] = ld32((reg(c, s2) + 4u));
        c.f[1] = ld32((reg(c, s3)));
        c.f[0] = ld32((reg(c, s2)));
        c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
        st32((sp0 + 268u), reg(c, v0));
        st32((sp0 + 256u), 0u);
        st32((sp0 + 260u), 0u);
        st32((sp0 + 264u), 0u);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32((sp0 + 456u), c.f[4]);
        st32((sp0 + 452u), c.f[2]);
        st32((sp0 + 448u), c.f[0]);
        ld128((sp0 + 448u) & ~15u, c.r[v0]);
        c.budget -= 21;
        st128((sp0 + 256u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x002B0110u);
        ld128((sp0 + 256u) & ~15u, c.r[v0]);
        c.r[v1].sd[0] = sx(0x3F800000u);
        st32((sp0 + 672u), 0u);
        li(c, a0, sp0 + 240u);
        st32((sp0 + 676u), 0u);
        st32((sp0 + 680u), 0u);
        st32((sp0 + 684u), reg(c, v1));
        st32((sp0 + 444u), reg(c, v1));
        st128((sp0 + 672u) & ~15u, c.r[v0]);
        c.f[5] = ld32((reg(c, s2) + 8u));
        c.f[4] = ld32((reg(c, s3) + 8u));
        c.f[3] = ld32((reg(c, s2) + 4u));
        c.f[2] = ld32((reg(c, s3) + 4u));
        c.f[1] = ld32((reg(c, s2)));
        c.f[0] = ld32((reg(c, s3)));
        c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
        st32((sp0 + 252u), reg(c, v1));
        st32((sp0 + 240u), 0u);
        st32((sp0 + 244u), 0u);
        st32((sp0 + 248u), 0u);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32((sp0 + 440u), c.f[4]);
        st32((sp0 + 436u), c.f[2]);
        st32((sp0 + 432u), c.f[0]);
        ld128((sp0 + 432u) & ~15u, c.r[v0]);
        c.budget -= 28;
        st128((sp0 + 240u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x002B0180u);
        c.r[v0].sd[0] = sx(0x3DCC0000u);
        ld128((sp0 + 240u) & ~15u, c.r[a0]);
        c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;
        c.f[0] = reg(c, v1);
        li(c, v0, 0u + 2u);
        c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[25]);
        st128((sp0 + 656u) & ~15u, c.r[a0]);
        c.budget -= 9;
        { const bool t = c.r[s1].d[0] == c.r[v0].d[0]; c.f[13] = fp::ee::add(c.fcr31, c.f[0], c.f[24]);
            if (!t) {
                li(c, v0, 0u + 1u);
                c.budget -= 3;
                if (c.r[s1].d[0] != c.r[v0].d[0]) {
                    li(c, v0, 0u + 3u);
                    c.budget -= 3;
                    if (c.r[s1].d[0] != c.r[v0].d[0]) {
                        c.budget -= 2;
                        if (c.r[s1].d[0] != 0ull) {
                            c.budget -= 2;
                            { const bool t = 0ull == 0ull; ld128((reg(c, s6) + luchador::pos_x) & ~15u, c.r[v0]);  if (t) { goto L_002B0230; } }
                        }
                        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                        c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
                        li(c, a2, sp0 + 672u);
                        c.budget -= 5;
                        li(c, a3, sp0 + 656u); CALL(0x00145F00u, 0x002B01E0u);
                        c.budget -= 2;
                    } else {
                        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                        c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
                        li(c, a2, sp0 + 672u);
                        c.budget -= 5;
                        li(c, a3, sp0 + 656u); CALL(0x00145F00u, 0x002B01FCu);
                        c.budget -= 2;
                    }
                } else {
                    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                    li(c, a1, sp0 + 704u);
                    c.budget -= 4;
                    li(c, a2, sp0 + 656u); CALL(0x00145DE0u, 0x002B0214u);
                    c.budget -= 2;
                }
            } else {
                c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                li(c, a1, sp0 + 688u);
                c.budget -= 4;
                li(c, a2, sp0 + 672u); CALL(0x00145DE0u, 0x002B022Cu);
            }
        }
        ld128((reg(c, s6) + luchador::pos_x) & ~15u, c.r[v0]);
        c.budget -= 1;
L_002B0230:;
        c.r[a2].sd[0] = sx(0x3F800000u);
        ld128((reg(c, s0) + luchador::pos_x) & ~15u, c.r[a0]);
        li(c, a1, sp0 + 580u);
        c.f[1] = ld32((reg(c, gp) - 30344u));
        st32((sp0 + 592u), 0u);
        c.f[0] = ld32((reg(c, gp) - 30340u));
        st32((sp0 + 600u), 0u);
        st32((sp0 + 604u), reg(c, a2));
        li(c, v1, sp0 + 564u);
        st32((sp0 + 608u), 0u);
        li(c, s7, sp0 + 616u);
        st128((sp0 + 592u) & ~15u, c.r[v0]);
        c.f[7] = ld32((reg(c, gp) - 30336u));
        st32((sp0 + 616u), 0u);
        li(c, v0, sp0 + 612u);
        st32((sp0 + 620u), reg(c, a2));
        c.f[3] = ld32((sp0 + 592u));
        st128((sp0 + 608u) & ~15u, c.r[a0]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32((sp0 + 576u), 0u);
        st32((reg(c, a1)), 0u);
        st32((sp0 + 584u), 0u);
        st32((reg(c, v0)), c.f[1]);
        st32((sp0 + 588u), reg(c, a2));
        ld128((reg(c, s0) + luchador::delta_x) & ~15u, c.r[a0]);
        li(c, v0, sp0 + 596u);
        st32((reg(c, v0)), c.f[0]);
        li(c, v0, sp0 + 600u);
        c.f[4] = ld32((sp0 + 608u));
        c.f[0] = ld32((reg(c, v0)));
        c.f[1] = ld32((reg(c, s7)));
        st128((sp0 + 576u) & ~15u, c.r[a0]);
        c.f[6] = ld32((reg(c, gp) - 30332u));
        st32((sp0 + 560u), 0u);
        c.facc = fp::ee::mul(c.fcr31, c.f[2], c.f[2]);
        st32((reg(c, v1)), 0u);
        c.f[5] = ld32((sp0 + 576u));
        c.f[3] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
        st32((sp0 + 568u), 0u);
        st32((sp0 + 572u), reg(c, a2));
        ld128((reg(c, s6) + luchador::delta_x) & ~15u, c.r[v0]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st128((sp0 + 560u) & ~15u, c.r[v0]);
        c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[3]);
        c.f[4] = ld32((sp0 + 560u));
        st32((sp0 + 556u), reg(c, a2));
        st32((reg(c, a1)), c.f[7]);
        st32((sp0 + 540u), reg(c, a2));
        st32((sp0 + 544u), c.f[3]);
        st32((reg(c, v1)), c.f[6]);
        st32((sp0 + 548u), c.f[2]);
        c.f[3] = ld32((sp0 + 580u));
        c.f[2] = ld32((sp0 + 564u));
        c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
        c.f[21] = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[0]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
        st32((sp0 + 552u), c.f[0]);
        c.facc = fp::ee::mul(c.fcr31, c.f[2], c.f[2]);
        c.f[1] = ld32((sp0 + 584u));
        c.f[0] = ld32((sp0 + 568u));
        c.f[8] = 0u;
        c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[4]);
        st32((sp0 + 528u), c.f[4]);
        st32((sp0 + 532u), c.f[2]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        c.f[20] = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[0]);
        fpu_compare(c, fp::key(c.f[20]) == fp::key(c.f[8]));
        c.budget -= 69;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((sp0 + 536u), c.f[0]);
            if (!t) {
                li(c, a0, sp0 + 544u);
                c.budget -= 3;
                li(c, a1, sp0 + 528u); CALL(0x00323DD0u, 0x002B0350u);
                c.f[2] = 0u;
                c.f[1] = c.f[0] ^ fp::kSign;
                c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[21]);
                c.f[3] = fp::ee::msub(c.fcr31, c.facc, c.f[23], c.f[23]);
                c.facc = fp::ee::mul(c.fcr31, c.f[0], c.f[0]);
                c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[20], c.f[3]);
                c.f[0] = fp::ee::sqrt(c.fcr31, c.f[0]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                c.f[22] = fp::ee::div(c.fcr31, c.f[0], c.f[20]);
                fpu_compare(c, fp::key(c.f[2]) <= fp::key(c.f[22]));
                c.budget -= 14;
                if (!(!(c.fcr31 & kFpuCondition))) {
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    c.f[0] = reg(c, v0);
                    fpu_compare(c, fp::key(c.f[22]) <= fp::key(c.f[0]));
                    c.budget -= 6;
                    if (!(!(c.fcr31 & kFpuCondition))) {
                        c.f[21] = ld32((reg(c, s3) + 4u));
                        li(c, a0, sp0 + 384u);
                        c.f[20] = ld32((reg(c, s2) + 4u));
                        li(c, a1, sp0 + 576u);
                        c.budget -= 6;
                        c.f[12] = c.f[22]; CALL(0x00323B10u, 0x002B03B8u);
                        li(c, v0, sp0 + 612u);
                        st32((sp0 + 400u), 0u);
                        c.f[3] = ld32((reg(c, v0)));
                        st32((sp0 + 404u), 0u);
                        st32((sp0 + 408u), 0u);
                        c.f[1] = ld32((reg(c, s7)));
                        c.f[5] = ld32((sp0 + 608u));
                        li(c, a0, sp0 + 336u);
                        li(c, a1, sp0 + 560u);
                        c.f[12] = c.f[22];
                        c.r[v0].sd[0] = sx(0x3F800000u);
                        st32((sp0 + 412u), reg(c, v0));
                        st32((sp0 + 428u), reg(c, v0));
                        ld128((sp0 + 384u) & ~15u, c.r[v0]);
                        st128((sp0 + 400u) & ~15u, c.r[v0]);
                        c.f[4] = ld32((sp0 + 400u));
                        c.f[2] = ld32((sp0 + 404u));
                        c.f[0] = ld32((sp0 + 408u));
                        c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
                        c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
                        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                        st32((sp0 + 416u), c.f[4]);
                        st32((sp0 + 420u), c.f[2]);
                        st32((sp0 + 424u), c.f[0]);
                        ld128((sp0 + 416u) & ~15u, c.r[v0]);
                        c.budget -= 27;
                        st128((reg(c, s3)) & ~15u, c.r[v0]); CALL(0x00323B10u, 0x002B0424u);
                        li(c, v0, sp0 + 596u);
                        c.r[v1].sd[0] = sx(0x3F800000u);
                        c.f[3] = ld32((reg(c, v0)));
                        st32((sp0 + 352u), 0u);
                        st32((sp0 + 356u), 0u);
                        c.f[5] = ld32((sp0 + 592u));
                        st32((sp0 + 360u), 0u);
                        li(c, a0, sp0 + 224u);
                        st32((sp0 + 364u), reg(c, v1));
                        st32((sp0 + 380u), reg(c, v1));
                        li(c, v0, sp0 + 600u);
                        c.f[1] = ld32((reg(c, v0)));
                        ld128((sp0 + 336u) & ~15u, c.r[v0]);
                        st128((sp0 + 352u) & ~15u, c.r[v0]);
                        c.f[4] = ld32((sp0 + 352u));
                        c.f[2] = ld32((sp0 + 356u));
                        c.f[0] = ld32((sp0 + 360u));
                        c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
                        c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
                        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                        st32((sp0 + 368u), c.f[4]);
                        st32((sp0 + 372u), c.f[2]);
                        st32((sp0 + 376u), c.f[0]);
                        ld128((sp0 + 368u) & ~15u, c.r[v0]);
                        st128((reg(c, s2)) & ~15u, c.r[v0]);
                        c.f[5] = ld32((reg(c, s3) + 8u));
                        c.f[4] = ld32((reg(c, s2) + 8u));
                        c.f[3] = ld32((reg(c, s3) + 4u));
                        c.f[2] = ld32((reg(c, s2) + 4u));
                        c.f[1] = ld32((reg(c, s3)));
                        c.f[0] = ld32((reg(c, s2)));
                        c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
                        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                        st32((sp0 + 236u), reg(c, v1));
                        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                        st32((sp0 + 232u), c.f[4]);
                        st32((sp0 + 228u), c.f[2]);
                        c.budget -= 39;
                        st32((sp0 + 224u), c.f[0]); CALL(0x00323E30u, 0x002B04C0u);
                        c.r[v0].sd[0] = sx(0x3C230000u);
                        c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
                        c.f[1] = 0u;
                        c.f[2] = reg(c, v0);
                        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[23]);
                        c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[23]);
                        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
                        c.budget -= 9;
                        if (!(!(c.fcr31 & kFpuCondition))) {
                            c.budget -= 2;
                            if (c.r[s4].d[0] != 0ull) {
                                c.r[v0].sd[0] = sx(0x3F800000u);
                                c.r[v1].sd[0] = sx(0x3F000000u);
                                c.f[0] = reg(c, v0);
                                li(c, a0, sp0 + 320u);
                                c.f[1] = reg(c, v1);
                                li(c, a1, sp0 + 576u);
                                c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[22]);
                                c.budget -= 9;
                                c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(0x00323B10u, 0x002B0904u);
                                ld128((sp0 + 320u) & ~15u, c.r[a0]);
                                c.r[v0].sd[0] = sx(0x3F800000u);
                                st32((sp0 + 524u), reg(c, v0));
                                c.f[0] = ld32((reg(c, s3)));
                                st32((sp0 + 512u), 0u);
                                li(c, v1, sp0 + 516u);
                                st32((sp0 + 516u), 0u);
                                li(c, v0, sp0 + 520u);
                                st32((sp0 + 520u), 0u);
                                st128((sp0 + 512u) & ~15u, c.r[a0]);
                                c.f[3] = ld32((sp0 + 512u));
                                c.f[2] = ld32((reg(c, v1)));
                                c.f[1] = ld32((reg(c, v0)));
                                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[3]);
                                st32((reg(c, s3)), c.f[0]);
                                c.f[0] = ld32((reg(c, s3) + 4u));
                                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
                                st32((reg(c, s3) + 4u), c.f[0]);
                                c.f[0] = ld32((reg(c, s3) + 8u));
                                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                                st32((reg(c, s3) + 8u), c.f[0]);
                                c.f[0] = ld32((reg(c, s2)));
                                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[3]);
                                st32((reg(c, s2)), c.f[0]);
                                c.f[0] = ld32((reg(c, s2) + 4u));
                                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
                                st32((reg(c, s2) + 4u), c.f[0]);
                                c.f[0] = ld32((reg(c, s2) + 8u));
                                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                                c.budget -= 31;
                                st32((reg(c, s2) + 8u), c.f[0]);
                                if (c.budget < 0 && preempt(c)) { c.pc = 0x002B04ECu | kUnwind; return true; }
                            }
                            c.budget -= 2;
                            if (c.r[s5].d[0] != 0ull) {
                                c.r[v0].sd[0] = sx(0x3F800000u);
                                c.r[v1].sd[0] = sx(0x3F000000u);
                                c.f[0] = reg(c, v0);
                                li(c, a0, sp0 + 304u);
                                c.f[1] = reg(c, v1);
                                li(c, a1, sp0 + 560u);
                                c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[22]);
                                c.budget -= 9;
                                c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(0x00323B10u, 0x002B0518u);
                                ld128((sp0 + 304u) & ~15u, c.r[a0]);
                                c.r[v0].sd[0] = sx(0x3F800000u);
                                st32((sp0 + 508u), reg(c, v0));
                                c.f[0] = ld32((reg(c, s3)));
                                st32((sp0 + 496u), 0u);
                                li(c, v1, sp0 + 500u);
                                st32((sp0 + 500u), 0u);
                                li(c, v0, sp0 + 504u);
                                st32((sp0 + 504u), 0u);
                                st128((sp0 + 496u) & ~15u, c.r[a0]);
                                c.f[3] = ld32((sp0 + 496u));
                                c.f[2] = ld32((reg(c, v1)));
                                c.f[1] = ld32((reg(c, v0)));
                                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[3]);
                                st32((reg(c, s3)), c.f[0]);
                                c.f[0] = ld32((reg(c, s3) + 4u));
                                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
                                st32((reg(c, s3) + 4u), c.f[0]);
                                c.f[0] = ld32((reg(c, s3) + 8u));
                                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                                st32((reg(c, s3) + 8u), c.f[0]);
                                c.f[0] = ld32((reg(c, s2)));
                                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[3]);
                                st32((reg(c, s2)), c.f[0]);
                                c.f[0] = ld32((reg(c, s2) + 4u));
                                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
                                st32((reg(c, s2) + 4u), c.f[0]);
                                c.f[0] = ld32((reg(c, s2) + 8u));
                                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                                st32((reg(c, s2) + 8u), c.f[0]);
                                c.budget -= 30;
                            }
                        }
                        st32((reg(c, s3) + 4u), c.f[21]);
                        c.r[s8].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                        st32((reg(c, s2) + 4u), c.f[20]);
                        c.budget -= 3;
                    }
                }
            }
        }
        c.f[5] = ld32((reg(c, s3) + 8u));
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[4] = ld32((reg(c, s2) + 8u));
        st32((sp0 + 300u), reg(c, v0));
        c.f[3] = ld32((reg(c, s3) + 4u));
        li(c, a0, sp0 + 208u);
        c.f[2] = ld32((reg(c, s2) + 4u));
        c.r[s7].d[0] = 0ull + 0ull;
        c.f[1] = ld32((reg(c, s3)));
        c.r[s5].d[0] = 0ull + 0ull;
        c.f[0] = ld32((reg(c, s2)));
        c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
        st32((sp0 + 220u), reg(c, v0));
        st32((sp0 + 208u), 0u);
        st32((sp0 + 212u), 0u);
        st32((sp0 + 216u), 0u);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32((sp0 + 296u), c.f[4]);
        st32((sp0 + 292u), c.f[2]);
        st32((sp0 + 288u), c.f[0]);
        ld128((sp0 + 288u) & ~15u, c.r[v0]);
        c.budget -= 24;
        st128((sp0 + 208u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x002B05FCu);
        ld128((sp0 + 208u) & ~15u, c.r[v0]);
        c.r[v1].sd[0] = sx(0x3F800000u);
        st32((sp0 + 480u), 0u);
        li(c, a0, sp0 + 192u);
        st32((sp0 + 484u), 0u);
        st32((sp0 + 488u), 0u);
        st32((sp0 + 492u), reg(c, v1));
        st32((sp0 + 284u), reg(c, v1));
        st128((sp0 + 480u) & ~15u, c.r[v0]);
        c.f[5] = ld32((reg(c, s2) + 8u));
        c.f[4] = ld32((reg(c, s3) + 8u));
        c.f[3] = ld32((reg(c, s2) + 4u));
        c.f[2] = ld32((reg(c, s3) + 4u));
        c.f[1] = ld32((reg(c, s2)));
        c.f[0] = ld32((reg(c, s3)));
        c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
        st32((sp0 + 204u), reg(c, v1));
        st32((sp0 + 192u), 0u);
        st32((sp0 + 196u), 0u);
        st32((sp0 + 200u), 0u);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32((sp0 + 280u), c.f[4]);
        st32((sp0 + 276u), c.f[2]);
        st32((sp0 + 272u), c.f[0]);
        ld128((sp0 + 272u) & ~15u, c.r[v0]);
        c.budget -= 28;
        st128((sp0 + 192u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x002B066Cu);
        ld128((sp0 + 192u) & ~15u, c.r[v1]);
        c.r[s4].d[0] = 0ull + 0ull;
        st128((sp0 + 464u) & ~15u, c.r[v1]);
        c.budget -= 3;
        { bool again;
        do {
            li(c, v1, 0u + 2u);
            c.budget -= 3;
            if (c.r[s1].d[0] != c.r[v1].d[0]) {
                li(c, v1, 0u + 1u);
                c.budget -= 3;
                if (c.r[s1].d[0] != c.r[v1].d[0]) {
                    li(c, v1, 0u + 3u);
                    c.budget -= 3;
                    if (c.r[s1].d[0] != c.r[v1].d[0]) {
                        c.budget -= 2;
                        if (c.r[s1].d[0] != 0ull) {
                            c.budget -= 2;
                            { const bool t = 0ull == 0ull;  if (t) { goto L_002B0740; } }
                        }
                        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                        c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
                        li(c, a2, sp0 + 480u);
                        c.f[12] = c.f[25];
                        li(c, a3, sp0 + 464u);
                        c.budget -= 7;
                        c.f[13] = c.f[24]; CALL(0x00145F00u, 0x002B06CCu);
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[s5].d[0] = c.r[v0].d[0] & 255ull;  if (t) { goto L_002B0740; } }
                    }
                    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
                    li(c, a2, sp0 + 480u);
                    c.f[12] = c.f[25];
                    li(c, a3, sp0 + 464u);
                    c.budget -= 7;
                    c.f[13] = c.f[24]; CALL(0x00145F00u, 0x002B06F4u);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; c.r[s5].d[0] = c.r[v0].d[0] & 255ull;  if (t) { goto L_002B0740; } }
                }
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                li(c, a1, sp0 + 704u);
                li(c, a2, sp0 + 464u);
                c.f[12] = c.f[25];
                c.budget -= 6;
                c.f[13] = c.f[24]; CALL(0x00145DE0u, 0x002B0718u);
                c.budget -= 2;
                c.r[s5].d[0] = c.r[v0].d[0] & 255ull;
            } else {
                c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                li(c, a1, sp0 + 688u);
                li(c, a2, sp0 + 480u);
                c.f[12] = c.f[25];
                c.budget -= 6;
                c.f[13] = c.f[24]; CALL(0x00145DE0u, 0x002B0738u);
                c.r[s5].d[0] = c.r[v0].d[0] & 255ull;
                c.budget -= 2;
            }
L_002B0740:;
            c.budget -= 2;
            if (c.r[s5].d[0] != 0ull) {
                c.r[s7].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                c.budget -= 2;
            }
            c.r[v1].d[0] = c.r[s4].d[0] & 65535ull;
            li(c, a0, reg(c, s4) + 1u);
            c.r[at].d[0] = c.r[v1].sd[0] < 17ll ? 1ull : 0ull;
            c.budget -= 5;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s4].d[0] = c.r[a0].d[0] & 65535ull;  if (t) { goto L_002B0980; } }
            c.budget -= 2;
            again = c.r[s5].d[0] != 0ull;
            if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002B0678u | kUnwind; return true; } }
        } while (again); }
        c.budget -= 2;
        { const bool t = 0ull == 0ull;  if (t) { goto L_002B0980; } }
L_002B0778:;
        c.budget -= 2;
        if (c.r[s8].d[0] != 0ull) {
            li(c, v1, 0u + 1u);
            st8((reg(c, s0) + 100u), static_cast<std::uint8_t>(reg(c, v1)));
            c.budget -= 4;
            st8((reg(c, s6) + 100u), static_cast<std::uint8_t>(reg(c, v1)));
        } else {
            st8((reg(c, s0) + 100u), static_cast<std::uint8_t>(0u));
            st8((reg(c, s6) + 100u), static_cast<std::uint8_t>(0u));
            c.budget -= 2;
        }
L_002B0798:;
        li(c, v1, sp0 + 752u);
        c.r[v1].d[0] = ld8((reg(c, v1)));
        c.budget -= 4;
        if (c.r[v1].d[0] != 0ull) {
            li(c, v1, sp0 + 736u);
            ld128((reg(c, v1)) & ~15u, c.r[a0]);
            li(c, v1, ld32((sp0 + 720u)));
            c.budget -= 5;
            st128((reg(c, v1)) & ~15u, c.r[a0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002B07A8u | kUnwind; return true; }
        }
        c.r[v1].d[0] = ld8((sp0 + 800u));
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            li(c, v1, sp0 + 768u);
            ld128((reg(c, v1) + 16u) & ~15u, c.r[a0]);
            li(c, v1, ld32((reg(c, v1))));
            c.budget -= 5;
            st128((reg(c, v1)) & ~15u, c.r[a0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002B07B4u | kUnwind; return true; }
        }
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[ra].d[0] = ld64((sp0 + 176u));  if (t) { goto L_002B09BC; } }
L_002B07BC:;
        c.r[a0].d[0] = c.r[t0].d[0] << 48;
        li(c, v1, 0u + 2u);
        c.r[a0].d[0] = static_cast<std::uint64_t>(c.r[a0].sd[0] >> 48);
        c.budget -= 5;
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            li(c, v1, 0u + 1u);
            c.budget -= 3;
            if (c.r[a0].d[0] != c.r[v1].d[0]) {
                li(c, v1, 0u + 3u);
                c.budget -= 3;
                if (c.r[a0].d[0] != c.r[v1].d[0]) {
                    c.budget -= 2;
                    if (c.r[a0].d[0] != 0ull) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; li(c, v1, sp0 + 752u);  if (t) { goto L_002B086C; } }
                    }
                    c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                    li(c, a1, sp0 + 688u);
                    c.f[12] = c.f[25];
                    c.budget -= 5;
                    c.f[13] = c.f[24]; CALL(0x001464B0u, 0x002B080Cu);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; c.r[v1].d[0] = c.r[v0].d[0] & 255ull;  if (t) { goto L_002B088C; } }
                }
                c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                li(c, a1, sp0 + 688u);
                c.f[12] = c.f[25];
                c.budget -= 5;
                c.f[13] = c.f[24]; CALL(0x001464B0u, 0x002B0828u);
                c.budget -= 2;
                { const bool t = 0ull == 0ull; c.r[v1].d[0] = c.r[v0].d[0] & 255ull;  if (t) { goto L_002B088C; } }
            }
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            li(c, a1, sp0 + 704u);
            c.f[12] = c.f[25];
            c.budget -= 5;
            c.f[13] = c.f[24]; CALL(0x00146250u, 0x002B0844u);
            c.budget -= 2;
            { const bool t = 0ull == 0ull; c.r[v1].d[0] = c.r[v0].d[0] & 255ull;  if (t) { goto L_002B088C; } }
        }
        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
        li(c, a1, sp0 + 688u);
        c.f[12] = c.f[25];
        c.budget -= 5;
        c.f[13] = c.f[24]; CALL(0x00146250u, 0x002B0860u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v1].d[0] = c.r[v0].d[0] & 255ull;  if (t) { goto L_002B088C; } }
L_002B086C:;
        c.r[v1].d[0] = ld8((reg(c, v1)));
        c.budget -= 3;
        { const bool t = c.r[v1].d[0] != 0ull; st8((reg(c, s0) + 100u), static_cast<std::uint8_t>(0u));
            if (t) {
                li(c, v1, sp0 + 736u);
                ld128((reg(c, v1)) & ~15u, c.r[a0]);
                li(c, v1, ld32((sp0 + 720u)));
                c.budget -= 5;
                st128((reg(c, v1)) & ~15u, c.r[a0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x002B0878u | kUnwind; return true; }
            }
        }
        c.r[v1].d[0] = ld8((sp0 + 800u));
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            li(c, v1, sp0 + 768u);
            ld128((reg(c, v1) + 16u) & ~15u, c.r[a0]);
            li(c, v1, ld32((reg(c, v1))));
            c.budget -= 5;
            st128((reg(c, v1)) & ~15u, c.r[a0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x002B0884u | kUnwind; return true; }
        }
        c.budget -= 2;
        { const bool t = 0ull == 0ull;  if (t) { goto L_002B09B8; } }
L_002B088C:;
        c.budget -= 2;
        if (c.r[v1].d[0] != 0ull) {
            li(c, v1, 0u + 1u);
            st8((reg(c, s0) + 100u), static_cast<std::uint8_t>(reg(c, v1)));
            c.budget -= 4;
            { const bool t = 0ull == 0ull; st8((reg(c, s6) + 100u), static_cast<std::uint8_t>(reg(c, v1)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002B0798u | kUnwind; return true; } goto L_002B0798; } }
        }
        c.budget -= 2;
        { const bool t = 0ull == 0ull; st8((reg(c, s0) + 100u), static_cast<std::uint8_t>(0u));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002B0798u | kUnwind; return true; } goto L_002B0798; } }
L_002B08D4:;
        st8((reg(c, s0) + 100u), static_cast<std::uint8_t>(0u));
        c.budget -= 3;
        { const bool t = 0ull == 0ull; st8((reg(c, s6) + 100u), static_cast<std::uint8_t>(0u));  if (t) { goto L_002B09B8; } }
L_002B0980:;
        c.budget -= 2;
        { const bool t = c.r[s7].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002B0778u | kUnwind; return true; } goto L_002B0778; } }
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[s8].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002B0778u | kUnwind; return true; } goto L_002B0778; } }
    }
L_002B09B8:;
    c.r[ra].d[0] = ld64((sp0 + 176u));
    c.budget -= 1;
L_002B09BC:;
    c.f[25] = ld32((sp0 + 20u));
    ld128((sp0 + 160u) & ~15u, c.r[s8]);
    c.f[24] = ld32((sp0 + 16u));
    ld128((sp0 + 144u) & ~15u, c.r[s7]);
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 128u) & ~15u, c.r[s6]);
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 112u) & ~15u, c.r[s5]);
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 96u) & ~15u, c.r[s4]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 80u) & ~15u, c.r[s3]);
    ld128((sp0 + 64u) & ~15u, c.r[s2]);
    ld128((sp0 + 48u) & ~15u, c.r[s1]);
    ld128((sp0 + 32u) & ~15u, c.r[s0]);
    c.budget -= 17;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 816u);  c.pc = to; return true; }
}

// FUN_002B0A00: copia el Vec4 (+0) y el float (+16) del resultado de FUN_003C38B0(a1) a +144 y +160 del objeto a0.
// Evidencia: traduccion. Confianza: baja.
bool object_copy_result_to_144_160(Cpu &c, std::uint32_t depth) {
    enter(c, 32, 16);
    save(c, s0, 0);
    move(c, s0, a0);
    c.budget -= 6;
    move(c, a0, a1);
    CALL(0x003C38B0u, 0x002B0A18u);
    ld128(reg(c, v0) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 144u) & ~15u, c.r[v1]);
    c.f[0] = ld32(reg(c, v0) + 16u);
    st32(reg(c, s0) + 160u, c.f[0]);
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 8;
    return leave(c, 32);
}

// FUN_002B4BD0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 2B49A0. Evidencia: traduccion. Confianza: baja.
bool vec_func_002B4BD0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x00470000u);
    c.r[v0].d[0] = ld16((reg(c, v0) - 2048u));
    c.r[v1].sd[0] = sx(0x3F800000u);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    st32((reg(c, a0)), 0u);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    st32((reg(c, a0) + 4u), reg(c, v1));
    st32((reg(c, a0) + 8u), reg(c, v1));
    st32((sp0 + 32u), 0u);
    st32((sp0 + 36u), 0u);
    st32((sp0 + 40u), 0u);
    st32((sp0 + 44u), reg(c, v1));
    c.budget -= 16;
    { const bool t = c.r[v0].sd[0] < 0; st32((reg(c, a0) + 12u), reg(c, v1));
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
    st32((reg(c, s0) + 16u), c.f[0]);
    c.r[v0].sd[0] = sx(0x004C0000u);
    st16((reg(c, s0) + 20u), static_cast<std::uint16_t>(0u));
    c.r[a3].sd[0] = sx(0x3F800000u);
    st16((reg(c, s0) + 22u), static_cast<std::uint16_t>(0u));
    li(c, a1, 0u + 1u);
    st16((reg(c, s0) + 24u), static_cast<std::uint16_t>(0u));
    c.r[v1].sd[0] = sx(0x42C80000u);
    st32((reg(c, s0) + 32u), 0u);
    li(c, v0, reg(c, v0) + 14000u);
    st32((reg(c, s0) + 36u), 0u);
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    st32((reg(c, s0) + 40u), 0u);
    ld128((sp0 + 32u) & ~15u, c.r[a2]);
    st32((reg(c, s0) + 44u), reg(c, a3));
    st128((reg(c, s0) + 32u) & ~15u, c.r[a2]);
    st32((reg(c, s0) + 48u), reg(c, a3));
    st32((reg(c, s0) + 52u), 0u);
    st16((reg(c, s0) + 56u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s0) + 58u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s0) + 68u), static_cast<std::uint16_t>(0u));
    st8((reg(c, s0) + 70u), static_cast<std::uint8_t>(0u));
    st8((reg(c, s0) + 71u), static_cast<std::uint8_t>(reg(c, a1)));
    st32((reg(c, s0) + 88u), reg(c, v1));
    st16((reg(c, s0) + 298u), static_cast<std::uint16_t>(0u));
    st32((reg(c, s0) + 312u), reg(c, v0));
    c.budget -= 28;
    st8((reg(c, s0) + 308u), static_cast<std::uint8_t>(0u)); CALL(0x002B49A0u, 0x002B4CA8u);
    c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 48u);  c.pc = to; return true; }
}

// FUN_002B4D00: inicializa el objeto a0: (0, 1, ?, 1) en +0.., float en +16 (u16 de 0x470000 - 2048 convertido a float),
// ceros y un (0, 0, 0, 1) en +32, +48 = 1.0, bytes sueltos y +71 = 1. Evidencia: traduccion. Confianza: baja.
bool fighter_status_reset_attack_002B4D00(Cpu &c, std::uint32_t) {
    li(c, sp, reg(c, sp) - 16u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.r[v1].d[0] = ld16(reg(c, v1) - 2048u);
    li(c, a1, 0x3F800000u);
    st32(reg(c, a0), 0u);
    st32(reg(c, a0) + 4u, reg(c, a1));
    c.budget -= 8;
    st32(reg(c, a0) + 12u, reg(c, a1));
    if (c.r[v1].sd[0] < 0) {
        li(c, a1, reg(c, v1) >> 1);
        c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
        c.r[a1].d[0] = c.r[a1].d[0] | c.r[v1].d[0];
        c.f[0] = reg(c, a1);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        c.budget -= 7;
    } else {
        c.f[0] = reg(c, v1);
        c.budget -= 3;
        c.f[0] = fp::cvt_s_w(c.f[0]);
    }
    const std::uint32_t t = reg(c, sp);
    li(c, a2, 0x3F800000u);
    st32(t, 0u);
    st32(t + 4u, 0u);
    st32(reg(c, a0) + 16u, c.f[0]);
    st32(t + 8u, 0u);
    li(c, v1, 1u);
    st32(t + 12u, reg(c, a2));
    ld128(t & ~15u, c.r[a1]);
    st16(reg(c, a0) + 20u, 0);
    st16(reg(c, a0) + 22u, 0);
    st16(reg(c, a0) + 24u, 0);
    st128((reg(c, a0) + 32u) & ~15u, c.r[a1]);
    st32(reg(c, a0) + 48u, reg(c, a2));
    st32(reg(c, a0) + 52u, 0u);
    st16(reg(c, a0) + 56u, 0);
    st16(reg(c, a0) + 58u, 0);
    st16(reg(c, a0) + 60u, 0);
    st32(reg(c, a0) + 64u, 0u);
    st16(reg(c, a0) + 68u, 0);
    st8(reg(c, a0) + 70u, 0);
    st8(reg(c, a0) + 71u, static_cast<std::uint8_t>(reg(c, v1)));
    c.budget -= 23;
    const std::uint32_t back = reg(c, ra);
    li(c, sp, reg(c, sp) + 16u);
    c.pc = back;
    return true;
}

// FUN_002B4DB0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1063A0, 137CA0, 137DB0, 13F7F0, 155710, 3189D0, 3225F0, 322CE0, 3239D0, 323B10, 323C90, 323CF0, 323DD0, 323E30, 323F00. Evidencia: traduccion. Confianza: baja.
bool vec_func_002B4DB0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 1568u); sp0 = reg(c, sp);
    st64((sp0 + 160u), c.r[ra].d[0]);
    st128((sp0 + 144u) & ~15u, c.r[s8]);
    st128((sp0 + 128u) & ~15u, c.r[s7]);
    c.r[s8].d[0] = c.r[t3].d[0] + 0ull;
    st128((sp0 + 112u) & ~15u, c.r[s6]);
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    c.r[s5].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a3].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[t0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 4u), c.f[21]);
    c.r[s0].d[0] = c.r[t1].d[0] + 0ull;
    st32((sp0), c.f[20]);
    li(c, a0, sp0 + 1504u);
    c.budget -= 23;
    c.f[20] = c.f[12]; CALL(0x00322CE0u, 0x002B4E0Cu);
    ld128((reg(c, s5)) & ~15u, c.r[v0]);
    li(c, v1, sp0 + 1504u);
    li(c, a0, sp0 + 1440u);
    st128((reg(c, v1)) & ~15u, c.r[v0]);
    ld128((reg(c, s5) + 16u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 16u) & ~15u, c.r[v0]);
    ld128((reg(c, s5) + 32u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 32u) & ~15u, c.r[v0]);
    ld128((reg(c, s5) + 48u) & ~15u, c.r[v0]);
    c.budget -= 11;
    st128((reg(c, v1) + 48u) & ~15u, c.r[v0]); CALL(0x00322CE0u, 0x002B4E38u);
    ld128((reg(c, s4)) & ~15u, c.r[v0]);
    li(c, v1, sp0 + 1440u);
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
    c.r[a1].d[0] = 0ull + 0ull;
    st128((reg(c, v1)) & ~15u, c.r[v0]);
    ld128((reg(c, s4) + 16u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 16u) & ~15u, c.r[v0]);
    ld128((reg(c, s4) + 32u) & ~15u, c.r[v0]);
    st128((reg(c, v1) + 32u) & ~15u, c.r[v0]);
    ld128((reg(c, s4) + 48u) & ~15u, c.r[v0]);
    c.budget -= 12;
    st128((reg(c, v1) + 48u) & ~15u, c.r[v0]); CALL(0x0013F7F0u, 0x002B4E68u);
    ld128((reg(c, s2) + 112u) & ~15u, c.r[v0]);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.r[s7].d[0] = c.r[s1].d[0] & 65535ull;
    st32((sp0 + 1056u), 0u);
    st32((sp0 + 1060u), 0u);
    c.f[5] = ld32((reg(c, s0) + 4u));
    st32((sp0 + 1064u), 0u);
    c.f[8] = ld32((reg(c, s0) + 8u));
    st32((sp0 + 1068u), reg(c, v1));
    c.f[0] = ld32((reg(c, s0)));
    st32((sp0 + 1072u), 0u);
    c.r[at].d[0] = 0ll < c.r[s7].sd[0] ? 1ull : 0ull;
    st128((sp0 + 1056u) & ~15u, c.r[v0]);
    li(c, s1, reg(c, s3) + 112u);
    ld128((reg(c, s3) + 112u) & ~15u, c.r[v0]);
    c.f[3] = ld32((sp0 + 1060u));
    st32((sp0 + 1076u), 0u);
    c.f[6] = ld32((sp0 + 1064u));
    st32((sp0 + 1080u), 0u);
    c.f[1] = ld32((sp0 + 1056u));
    st32((sp0 + 1084u), reg(c, v1));
    c.r[s2].d[0] = 0ull + 0ull;
    st128((sp0 + 1072u) & ~15u, c.r[v0]);
    c.f[4] = ld32((sp0 + 1076u));
    li(c, v0, sp0 + 1428u);
    c.f[7] = ld32((sp0 + 1080u));
    st32((sp0 + 1436u), reg(c, v1));
    c.f[2] = ld32((sp0 + 1072u));
    c.f[3] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
    c.f[6] = fp::ee::sub(c.fcr31, c.f[7], c.f[6]);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
    c.f[3] = fp::ee::add(c.fcr31, c.f[5], c.f[3]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    st32((reg(c, v0)), c.f[3]);
    c.f[6] = fp::ee::add(c.fcr31, c.f[8], c.f[6]);
    li(c, v0, sp0 + 1432u);
    st32((sp0 + 1424u), c.f[0]);
    c.budget -= 39;
    { const bool t = c.r[at].d[0] == 0ull; st32((reg(c, v0)), c.f[6]);
        if (!t) {
            { bool again;
            do {
                li(c, v0, sp0 + 1428u);
                c.r[v1].sd[0] = sx(0x3F800000u);
                c.f[3] = ld32((reg(c, v0)));
                st32((sp0 + 1408u), 0u);
                c.f[5] = ld32((sp0 + 1424u));
                li(c, a0, sp0 + 544u);
                li(c, v0, sp0 + 1412u);
                st32((reg(c, v0)), 0u);
                li(c, v0, sp0 + 1432u);
                c.f[1] = ld32((reg(c, v0)));
                li(c, v0, sp0 + 1416u);
                st32((reg(c, v0)), 0u);
                li(c, v0, sp0 + 1420u);
                st32((reg(c, v0)), reg(c, v1));
                ld128((reg(c, s1)) & ~15u, c.r[v0]);
                st128((sp0 + 1408u) & ~15u, c.r[v0]);
                li(c, v0, sp0 + 556u);
                st32((reg(c, v0)), reg(c, v1));
                c.f[4] = ld32((sp0 + 1408u));
                li(c, v0, sp0 + 1412u);
                c.f[2] = ld32((reg(c, v0)));
                li(c, v0, sp0 + 1416u);
                c.f[0] = ld32((reg(c, v0)));
                c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                c.f[3] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
                li(c, v0, sp0 + 548u);
                st32((reg(c, v0)), c.f[2]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                li(c, v0, sp0 + 552u);
                st32((sp0 + 544u), c.f[3]);
                c.budget -= 32;
                st32((reg(c, v0)), c.f[0]); CALL(0x00323E30u, 0x002B4F84u);
                fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[20]));
                c.budget -= 3;
                { const bool t = (c.fcr31 & kFpuCondition) != 0; li(c, v0, 0u + 1u);
                    if (!t) {
                        c.r[v0].d[0] = 0ull + 0ull;
                        c.budget -= 1;
                    }
                }
                c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
                c.budget -= 3;
                if (c.r[v0].d[0] == 0ull) {
                    c.budget -= 2;
                    c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x003189D0u, 0x002B4FA8u);
                    c.r[v0].d[0] = c.r[s2].d[0] << 48;
                    c.budget -= 3;
                    c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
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
                    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1568u);  c.pc = to; return true; }
                }
                c.budget -= 2;
                li(c, a0, sp0 + 480u); CALL(0x00322CE0u, 0x002B4FBCu);
                ld128((reg(c, s4) + 64u) & ~15u, c.r[v0]);
                li(c, a0, sp0 + 480u);
                st128((reg(c, a0)) & ~15u, c.r[v0]);
                ld128((reg(c, s4) + 80u) & ~15u, c.r[v0]);
                st128((reg(c, a0) + 16u) & ~15u, c.r[v0]);
                ld128((reg(c, s4) + 96u) & ~15u, c.r[v0]);
                st128((reg(c, a0) + 32u) & ~15u, c.r[v0]);
                ld128((reg(c, s4) + 112u) & ~15u, c.r[v0]);
                c.budget -= 10;
                st128((reg(c, a0) + 48u) & ~15u, c.r[v0]); CALL(0x003225F0u, 0x002B4FE4u);
                c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                c.budget -= 3;
                li(c, a0, sp0 + 1344u); CALL(0x00322CE0u, 0x002B4FF0u);
                ld128((reg(c, s0)) & ~15u, c.r[v0]);
                li(c, a2, sp0 + 1344u);
                c.r[v1].sd[0] = sx(0x3F800000u);
                li(c, a0, sp0 + 1040u);
                li(c, a1, sp0 + 1024u);
                st128((reg(c, a2)) & ~15u, c.r[v0]);
                ld128((reg(c, s0) + 16u) & ~15u, c.r[v0]);
                st128((reg(c, a2) + 16u) & ~15u, c.r[v0]);
                ld128((reg(c, s0) + 32u) & ~15u, c.r[v0]);
                st128((reg(c, a2) + 32u) & ~15u, c.r[v0]);
                ld128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
                st128((reg(c, a2) + 48u) & ~15u, c.r[v0]);
                li(c, v0, sp0 + 1036u);
                st32((sp0 + 1024u), 0u);
                st32((reg(c, v0)), reg(c, v1));
                li(c, v0, sp0 + 1028u);
                st32((reg(c, v0)), 0u);
                li(c, v0, sp0 + 1032u);
                st32((reg(c, v0)), 0u);
                ld128((reg(c, s4) + 112u) & ~15u, c.r[v0]);
                c.budget -= 22;
                st128((sp0 + 1024u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x002B5048u);
                c.r[v1].sd[0] = sx(0x3F800000u);
                li(c, v0, sp0 + 1004u);
                st32((reg(c, v0)), reg(c, v1));
                li(c, a0, sp0 + 1008u);
                li(c, v0, sp0 + 996u);
                ld128((sp0 + 1040u) & ~15u, c.r[v1]);
                st32((reg(c, v0)), 0u);
                li(c, a1, sp0 + 992u);
                li(c, v0, sp0 + 1000u);
                st32((sp0 + 992u), 0u);
                st32((reg(c, v0)), 0u);
                li(c, a2, sp0 + 1344u);
                ld128((reg(c, s3) + 112u) & ~15u, c.r[v0]);
                li(c, s6, reg(c, s3) + 112u);
                st128((sp0 + 1328u) & ~15u, c.r[v1]);
                c.budget -= 17;
                st128((sp0 + 992u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x002B508Cu);
                ld128((sp0 + 1008u) & ~15u, c.r[v0]);
                li(c, a0, sp0 + 976u);
                li(c, a1, sp0 + 1424u);
                li(c, a2, sp0 + 1344u);
                c.budget -= 6;
                st128((sp0 + 1312u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x002B50A4u);
                li(c, v0, sp0 + 1316u);
                c.r[v1].sd[0] = sx(0x3F800000u);
                c.f[3] = ld32((reg(c, v0)));
                st32((sp0 + 464u), 0u);
                c.f[5] = ld32((sp0 + 1312u));
                li(c, a0, sp0 + 464u);
                c.f[4] = ld32((sp0 + 1328u));
                li(c, v0, sp0 + 468u);
                st32((reg(c, v0)), 0u);
                li(c, v0, sp0 + 1332u);
                c.f[2] = ld32((reg(c, v0)));
                li(c, v0, sp0 + 472u);
                st32((reg(c, v0)), 0u);
                c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                li(c, v0, sp0 + 1320u);
                c.f[1] = ld32((reg(c, v0)));
                c.f[3] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
                st32((sp0 + 960u), c.f[3]);
                li(c, v0, sp0 + 1336u);
                c.f[0] = ld32((reg(c, v0)));
                li(c, v0, sp0 + 972u);
                st32((reg(c, v0)), reg(c, v1));
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                li(c, v0, sp0 + 476u);
                st32((reg(c, v0)), reg(c, v1));
                ld128((sp0 + 976u) & ~15u, c.r[v0]);
                st128((sp0 + 1296u) & ~15u, c.r[v0]);
                li(c, v0, sp0 + 964u);
                st32((reg(c, v0)), c.f[2]);
                li(c, v0, sp0 + 968u);
                st32((reg(c, v0)), c.f[0]);
                ld128((sp0 + 960u) & ~15u, c.r[v0]);
                c.budget -= 34;
                st128((sp0 + 464u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x002B512Cu);
                li(c, v0, sp0 + 1300u);
                c.r[v1].sd[0] = sx(0x3F800000u);
                c.f[3] = ld32((reg(c, v0)));
                st32((sp0 + 1280u), 0u);
                c.f[4] = ld32((sp0 + 1296u));
                st32((sp0 + 448u), 0u);
                li(c, a0, sp0 + 448u);
                li(c, v0, sp0 + 1284u);
                st32((reg(c, v0)), 0u);
                li(c, v0, sp0 + 1332u);
                c.f[2] = ld32((reg(c, v0)));
                li(c, v0, sp0 + 1288u);
                st32((reg(c, v0)), 0u);
                c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                li(c, v0, sp0 + 1304u);
                c.f[1] = ld32((reg(c, v0)));
                c.f[3] = ld32((sp0 + 1328u));
                li(c, v0, sp0 + 1336u);
                c.f[0] = ld32((reg(c, v0)));
                li(c, v0, sp0 + 452u);
                st32((reg(c, v0)), 0u);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                li(c, v0, sp0 + 1292u);
                st32((reg(c, v0)), reg(c, v1));
                li(c, v0, sp0 + 956u);
                st32((reg(c, v0)), reg(c, v1));
                c.f[1] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
                li(c, v0, sp0 + 460u);
                st32((reg(c, v0)), reg(c, v1));
                li(c, v0, sp0 + 456u);
                ld128((sp0 + 464u) & ~15u, c.r[v1]);
                st32((reg(c, v0)), 0u);
                st32((sp0 + 944u), c.f[1]);
                li(c, v0, sp0 + 948u);
                st32((reg(c, v0)), c.f[2]);
                li(c, v0, sp0 + 952u);
                st32((reg(c, v0)), c.f[0]);
                ld128((sp0 + 944u) & ~15u, c.r[v0]);
                st128((sp0 + 1280u) & ~15u, c.r[v1]);
                c.budget -= 41;
                st128((sp0 + 448u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x002B51D0u);
                c.r[v1].sd[0] = sx(0x3F800000u);
                li(c, v0, sp0 + 1276u);
                st32((reg(c, v0)), reg(c, v1));
                li(c, a0, sp0 + 1280u);
                li(c, v0, sp0 + 1268u);
                st32((sp0 + 1264u), 0u);
                st32((reg(c, v0)), 0u);
                li(c, a1, sp0 + 1264u);
                li(c, v0, sp0 + 1272u);
                st32((reg(c, v0)), 0u);
                ld128((sp0 + 448u) & ~15u, c.r[v0]);
                c.budget -= 13;
                st128((sp0 + 1264u) & ~15u, c.r[v0]); CALL(0x00323DD0u, 0x002B5204u);
                c.f[21] = c.f[0];
                li(c, a0, sp0 + 320u);
                li(c, a1, sp0 + 1280u);
                c.budget -= 5;
                li(c, a2, sp0 + 1264u); CALL(0x00323CF0u, 0x002B5218u);
                li(c, v0, sp0 + 916u);
                c.r[v1].sd[0] = sx(0x3F800000u);
                st32((reg(c, v0)), 0u);
                c.f[12] = c.f[21];
                li(c, v0, sp0 + 924u);
                st32((sp0 + 912u), 0u);
                st32((reg(c, v0)), reg(c, v1));
                li(c, a0, sp0 + 928u);
                li(c, v0, sp0 + 920u);
                li(c, a1, sp0 + 912u);
                st32((reg(c, v0)), 0u);
                ld128((sp0 + 320u) & ~15u, c.r[v0]);
                c.budget -= 14;
                st128((sp0 + 912u) & ~15u, c.r[v0]); CALL(0x00323B10u, 0x002B5250u);
                c.r[v1].sd[0] = sx(0x3F800000u);
                li(c, v0, sp0 + 1260u);
                st32((reg(c, v0)), reg(c, v1));
                li(c, a0, sp0 + 880u);
                li(c, v0, sp0 + 1252u);
                li(c, a2, ld32((sp0 + 1568u)));
                st32((reg(c, v0)), 0u);
                li(c, a1, sp0 + 1248u);
                li(c, v0, sp0 + 1256u);
                st32((sp0 + 1248u), 0u);
                st32((reg(c, v0)), 0u);
                ld128((sp0 + 928u) & ~15u, c.r[v0]);
                c.budget -= 14;
                st128((sp0 + 1248u) & ~15u, c.r[v0]); CALL(0x00323C90u, 0x002B5288u);
                ld128((sp0 + 880u) & ~15u, c.r[v0]);
                li(c, a0, sp0 + 240u);
                c.budget -= 4;
                st128((sp0 + 1248u) & ~15u, c.r[v0]); CALL(0x00137DB0u, 0x002B5298u);
                li(c, a0, sp0 + 240u);
                c.budget -= 3;
                li(c, a1, sp0 + 1248u); CALL(0x00155710u, 0x002B52A4u);
                c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
                c.budget -= 3;
                li(c, a0, sp0 + 816u); CALL(0x00137CA0u, 0x002B52B0u);
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s4].d[0] + 0ull; CALL(0x003189D0u, 0x002B52B8u);
                c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
                c.budget -= 4;
                li(c, a2, sp0 + 816u); CALL(0x001063A0u, 0x002B52C8u);
                c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
                c.budget -= 3;
                c.r[a1].d[0] = 0ull + 0ull; CALL(0x0013F7F0u, 0x002B52D4u);
                c.budget -= 2;
                li(c, a0, sp0 + 384u); CALL(0x00322CE0u, 0x002B52DCu);
                ld128((reg(c, s5) + 64u) & ~15u, c.r[v0]);
                li(c, a0, sp0 + 384u);
                st128((reg(c, a0)) & ~15u, c.r[v0]);
                ld128((reg(c, s5) + 80u) & ~15u, c.r[v0]);
                st128((reg(c, a0) + 16u) & ~15u, c.r[v0]);
                ld128((reg(c, s5) + 96u) & ~15u, c.r[v0]);
                st128((reg(c, a0) + 32u) & ~15u, c.r[v0]);
                ld128((reg(c, s5) + 112u) & ~15u, c.r[v0]);
                c.budget -= 10;
                st128((reg(c, a0) + 48u) & ~15u, c.r[v0]); CALL(0x003225F0u, 0x002B5304u);
                c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                c.budget -= 3;
                li(c, a0, sp0 + 1184u); CALL(0x00322CE0u, 0x002B5310u);
                ld128((reg(c, s0)) & ~15u, c.r[v0]);
                li(c, a2, sp0 + 1184u);
                c.r[v1].sd[0] = sx(0x3F800000u);
                li(c, a0, sp0 + 800u);
                li(c, a1, sp0 + 784u);
                st128((reg(c, a2)) & ~15u, c.r[v0]);
                ld128((reg(c, s0) + 16u) & ~15u, c.r[v0]);
                st128((reg(c, a2) + 16u) & ~15u, c.r[v0]);
                ld128((reg(c, s0) + 32u) & ~15u, c.r[v0]);
                st128((reg(c, a2) + 32u) & ~15u, c.r[v0]);
                ld128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
                st128((reg(c, a2) + 48u) & ~15u, c.r[v0]);
                li(c, v0, sp0 + 796u);
                st32((sp0 + 784u), 0u);
                st32((reg(c, v0)), reg(c, v1));
                li(c, v0, sp0 + 788u);
                st32((reg(c, v0)), 0u);
                li(c, v0, sp0 + 792u);
                st32((reg(c, v0)), 0u);
                ld128((reg(c, s5) + 112u) & ~15u, c.r[v0]);
                c.budget -= 22;
                st128((sp0 + 784u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x002B5368u);
                c.r[v1].sd[0] = sx(0x3F800000u);
                li(c, v0, sp0 + 764u);
                st32((reg(c, v0)), reg(c, v1));
                li(c, a0, sp0 + 768u);
                li(c, v0, sp0 + 756u);
                ld128((sp0 + 800u) & ~15u, c.r[v1]);
                st32((reg(c, v0)), 0u);
                li(c, a1, sp0 + 752u);
                li(c, v0, sp0 + 760u);
                st32((sp0 + 752u), 0u);
                st32((reg(c, v0)), 0u);
                li(c, a2, sp0 + 1184u);
                ld128((reg(c, s6)) & ~15u, c.r[v0]);
                st128((sp0 + 1168u) & ~15u, c.r[v1]);
                c.budget -= 16;
                st128((sp0 + 752u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x002B53A8u);
                ld128((sp0 + 768u) & ~15u, c.r[v0]);
                li(c, a0, sp0 + 736u);
                li(c, a1, sp0 + 1424u);
                li(c, a2, sp0 + 1184u);
                c.budget -= 6;
                st128((sp0 + 1152u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x002B53C0u);
                li(c, v0, sp0 + 1156u);
                c.r[v1].sd[0] = sx(0x3F800000u);
                c.f[3] = ld32((reg(c, v0)));
                st32((sp0 + 368u), 0u);
                c.f[5] = ld32((sp0 + 1152u));
                li(c, a0, sp0 + 368u);
                c.f[4] = ld32((sp0 + 1168u));
                li(c, v0, sp0 + 372u);
                st32((reg(c, v0)), 0u);
                li(c, v0, sp0 + 1172u);
                c.f[2] = ld32((reg(c, v0)));
                li(c, v0, sp0 + 376u);
                st32((reg(c, v0)), 0u);
                c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                li(c, v0, sp0 + 1160u);
                c.f[1] = ld32((reg(c, v0)));
                c.f[3] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
                st32((sp0 + 720u), c.f[3]);
                li(c, v0, sp0 + 1176u);
                c.f[0] = ld32((reg(c, v0)));
                li(c, v0, sp0 + 732u);
                st32((reg(c, v0)), reg(c, v1));
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                li(c, v0, sp0 + 380u);
                st32((reg(c, v0)), reg(c, v1));
                ld128((sp0 + 736u) & ~15u, c.r[v0]);
                st128((sp0 + 1136u) & ~15u, c.r[v0]);
                li(c, v0, sp0 + 724u);
                st32((reg(c, v0)), c.f[2]);
                li(c, v0, sp0 + 728u);
                st32((reg(c, v0)), c.f[0]);
                ld128((sp0 + 720u) & ~15u, c.r[v0]);
                c.budget -= 34;
                st128((sp0 + 368u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x002B5448u);
                li(c, v0, sp0 + 1140u);
                c.r[v1].sd[0] = sx(0x3F800000u);
                c.f[3] = ld32((reg(c, v0)));
                st32((sp0 + 1120u), 0u);
                c.f[4] = ld32((sp0 + 1136u));
                st32((sp0 + 352u), 0u);
                li(c, a0, sp0 + 352u);
                li(c, v0, sp0 + 1124u);
                st32((reg(c, v0)), 0u);
                li(c, v0, sp0 + 1172u);
                c.f[2] = ld32((reg(c, v0)));
                li(c, v0, sp0 + 1128u);
                st32((reg(c, v0)), 0u);
                c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                li(c, v0, sp0 + 1144u);
                c.f[1] = ld32((reg(c, v0)));
                c.f[3] = ld32((sp0 + 1168u));
                li(c, v0, sp0 + 1176u);
                c.f[0] = ld32((reg(c, v0)));
                li(c, v0, sp0 + 356u);
                st32((reg(c, v0)), 0u);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                li(c, v0, sp0 + 1132u);
                st32((reg(c, v0)), reg(c, v1));
                li(c, v0, sp0 + 716u);
                st32((reg(c, v0)), reg(c, v1));
                c.f[1] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
                li(c, v0, sp0 + 364u);
                st32((reg(c, v0)), reg(c, v1));
                li(c, v0, sp0 + 360u);
                ld128((sp0 + 368u) & ~15u, c.r[v1]);
                st32((reg(c, v0)), 0u);
                st32((sp0 + 704u), c.f[1]);
                li(c, v0, sp0 + 708u);
                st32((reg(c, v0)), c.f[2]);
                li(c, v0, sp0 + 712u);
                st32((reg(c, v0)), c.f[0]);
                ld128((sp0 + 704u) & ~15u, c.r[v0]);
                st128((sp0 + 1120u) & ~15u, c.r[v1]);
                c.budget -= 41;
                st128((sp0 + 352u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x002B54ECu);
                c.r[v1].sd[0] = sx(0x3F800000u);
                li(c, v0, sp0 + 1116u);
                st32((reg(c, v0)), reg(c, v1));
                li(c, a0, sp0 + 1120u);
                li(c, v0, sp0 + 1108u);
                st32((sp0 + 1104u), 0u);
                st32((reg(c, v0)), 0u);
                li(c, a1, sp0 + 1104u);
                li(c, v0, sp0 + 1112u);
                st32((reg(c, v0)), 0u);
                ld128((sp0 + 352u) & ~15u, c.r[v0]);
                c.budget -= 13;
                st128((sp0 + 1104u) & ~15u, c.r[v0]); CALL(0x00323DD0u, 0x002B5520u);
                c.f[21] = c.f[0];
                li(c, a0, sp0 + 304u);
                li(c, a1, sp0 + 1120u);
                c.budget -= 5;
                li(c, a2, sp0 + 1104u); CALL(0x00323CF0u, 0x002B5534u);
                li(c, v0, sp0 + 676u);
                c.r[v1].sd[0] = sx(0x3F800000u);
                st32((reg(c, v0)), 0u);
                c.f[12] = c.f[21];
                li(c, v0, sp0 + 684u);
                st32((sp0 + 672u), 0u);
                st32((reg(c, v0)), reg(c, v1));
                li(c, a0, sp0 + 688u);
                li(c, v0, sp0 + 680u);
                li(c, a1, sp0 + 672u);
                st32((reg(c, v0)), 0u);
                ld128((sp0 + 304u) & ~15u, c.r[v0]);
                c.budget -= 14;
                st128((sp0 + 672u) & ~15u, c.r[v0]); CALL(0x00323B10u, 0x002B556Cu);
                c.r[v1].sd[0] = sx(0x3F800000u);
                li(c, v0, sp0 + 1100u);
                st32((reg(c, v0)), reg(c, v1));
                li(c, a0, sp0 + 640u);
                li(c, v0, sp0 + 1092u);
                st32((sp0 + 1088u), 0u);
                st32((reg(c, v0)), 0u);
                li(c, a1, sp0 + 1088u);
                li(c, v0, sp0 + 1096u);
                c.r[a2].d[0] = c.r[s8].d[0] + 0ull;
                st32((reg(c, v0)), 0u);
                ld128((sp0 + 688u) & ~15u, c.r[v0]);
                c.budget -= 14;
                st128((sp0 + 1088u) & ~15u, c.r[v0]); CALL(0x00323C90u, 0x002B55A4u);
                ld128((sp0 + 640u) & ~15u, c.r[v0]);
                li(c, a0, sp0 + 176u);
                c.budget -= 4;
                st128((sp0 + 1088u) & ~15u, c.r[v0]); CALL(0x00137DB0u, 0x002B55B4u);
                li(c, a0, sp0 + 176u);
                c.budget -= 3;
                li(c, a1, sp0 + 1088u); CALL(0x00155710u, 0x002B55C0u);
                c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
                c.budget -= 3;
                li(c, a0, sp0 + 576u); CALL(0x00137CA0u, 0x002B55CCu);
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x003189D0u, 0x002B55D4u);
                c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
                c.r[a1].d[0] = c.r[s5].d[0] + 0ull;
                c.budget -= 4;
                li(c, a2, sp0 + 576u); CALL(0x001063A0u, 0x002B55E4u);
                c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
                c.budget -= 3;
                c.r[a1].d[0] = 0ull + 0ull; CALL(0x0013F7F0u, 0x002B55F0u);
                li(c, v0, reg(c, s2) + 1u);
                c.r[s2].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[v0].d[0] = c.r[s2].sd[0] < c.r[s7].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002B4F04u | kUnwind; return true; } }
            } while (again); }
            c.budget -= 1;
        }
    }
    ld128((reg(c, s1)) & ~15u, c.r[v0]);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 560u), 0u);
    st32((sp0 + 564u), 0u);
    c.f[5] = ld32((sp0 + 1424u));
    st32((sp0 + 568u), 0u);
    c.f[3] = ld32((sp0 + 1428u));
    st32((sp0 + 572u), reg(c, v1));
    c.f[1] = ld32((sp0 + 1432u));
    li(c, a0, sp0 + 336u);
    li(c, s0, 0u - 1u);
    st128((sp0 + 560u) & ~15u, c.r[v0]);
    c.f[4] = ld32((sp0 + 560u));
    st32((sp0 + 348u), reg(c, v1));
    c.f[2] = ld32((sp0 + 564u));
    c.f[0] = ld32((sp0 + 568u));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 336u), c.f[4]);
    st32((sp0 + 340u), c.f[2]);
    c.budget -= 23;
    st32((sp0 + 344u), c.f[0]); CALL(0x00323E30u, 0x002B5664u);
    c.r[v0].sd[0] = sx(0x40000000u);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
    c.budget -= 6;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x003189D0u, 0x002B5694u);
        ld128((sp0 + 1504u) & ~15u, c.r[v0]);
        c.r[a0].d[0] = c.r[s4].d[0] + 0ull;
        st128((reg(c, s5)) & ~15u, c.r[v0]);
        ld128((sp0 + 1520u) & ~15u, c.r[v0]);
        st128((reg(c, s5) + 16u) & ~15u, c.r[v0]);
        ld128((sp0 + 1536u) & ~15u, c.r[v0]);
        st128((reg(c, s5) + 32u) & ~15u, c.r[v0]);
        ld128((sp0 + 1552u) & ~15u, c.r[v0]);
        c.budget -= 10;
        st128((reg(c, s5) + 48u) & ~15u, c.r[v0]); CALL(0x003189D0u, 0x002B56BCu);
        ld128((sp0 + 1440u) & ~15u, c.r[v0]);
        li(c, s0, 0u - 2u);
        st128((reg(c, s4)) & ~15u, c.r[v0]);
        ld128((sp0 + 1456u) & ~15u, c.r[v0]);
        st128((reg(c, s4) + 16u) & ~15u, c.r[v0]);
        ld128((sp0 + 1472u) & ~15u, c.r[v0]);
        st128((reg(c, s4) + 32u) & ~15u, c.r[v0]);
        ld128((sp0 + 1488u) & ~15u, c.r[v0]);
        c.budget -= 10;
        st128((reg(c, s4) + 48u) & ~15u, c.r[v0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002B567Cu | kUnwind; return true; }
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x003189D0u, 0x002B5684u);
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s0].d[0] + 0ull;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1568u);  c.pc = to; return true; }
}

// FUN_003C38B0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_003C38B0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 1072u); sp0 = reg(c, sp);
    st128((sp0 + 128u) & ~15u, c.r[s8]);
    st128((sp0 + 112u) & ~15u, c.r[s7]);
    st128((sp0 + 96u) & ~15u, c.r[s6]);
    st128((sp0 + 80u) & ~15u, c.r[s5]);
    st128((sp0 + 64u) & ~15u, c.r[s4]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[v0].sd[0] = static_cast<std::int8_t>(ld8((reg(c, gp) - 28452u)));
    c.budget -= 13;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v1].d[0] = c.r[a0].d[0] & 65535ull;
        c.r[v0].sd[0] = sx(0x00490000u);
        li(c, v0, reg(c, v0) - 8912u);
        li(c, v1, reg(c, v1) << 5);
        c.budget -= 6;
        li(c, v0, reg(c, v0) + reg(c, v1));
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1072u);  c.pc = to; return true; }
    }
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s1].sd[0] = sx(0x3F800000u);
    st32((reg(c, v0) - 8912u), 0u);
    c.r[v1].sd[0] = sx(0x3F000000u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s4].sd[0] = sx(0x40600000u);
    st32((reg(c, v0) - 8908u), 0u);
    c.r[s2].sd[0] = sx(0x40400000u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8904u), 0u);
    c.r[t7].sd[0] = sx(0x00490000u);
    c.r[v0].sd[0] = sx(0x00490000u);
    st32((reg(c, s5) - 8416u), reg(c, s2));
    st32((reg(c, v0) - 8900u), reg(c, s1));
    c.r[s5].sd[0] = sx(0x00490000u);
    c.r[v0].sd[0] = sx(0x00490000u);
    st32((reg(c, s5) - 8400u), 0u);
    st32((reg(c, v0) - 8896u), reg(c, s4));
    c.r[s5].sd[0] = sx(0x00490000u);
    c.r[v0].sd[0] = sx(0x00490000u);
    st32((reg(c, s5) - 8396u), 0u);
    st32((reg(c, v0) - 8880u), 0u);
    c.r[s5].sd[0] = sx(0x00490000u);
    c.r[v0].sd[0] = sx(0x00490000u);
    st32((reg(c, s5) - 8392u), 0u);
    st32((reg(c, v0) - 8876u), 0u);
    c.r[s5].sd[0] = sx(0x00490000u);
    c.r[v0].sd[0] = sx(0x00490000u);
    st32((reg(c, s5) - 8388u), reg(c, s1));
    st32((reg(c, v0) - 8872u), 0u);
    c.r[s5].sd[0] = sx(0x00490000u);
    c.r[v0].sd[0] = sx(0x00490000u);
    st128((sp0 + 448u) & ~15u, c.r[s5]);
    st32((reg(c, v0) - 8868u), reg(c, s1));
    c.r[s5].sd[0] = sx(0x00490000u);
    c.r[v0].sd[0] = sx(0x00490000u);
    st32((sp0 + 1008u), reg(c, s1));
    st32((reg(c, v0) - 8864u), reg(c, s4));
    c.r[t6].sd[0] = sx(0x00490000u);
    c.r[v0].sd[0] = sx(0x00490000u);
    st32((sp0 + 1012u), 0u);
    st32((reg(c, v0) - 8848u), 0u);
    c.r[t1].sd[0] = sx(0x00490000u);
    c.r[v0].sd[0] = sx(0x00490000u);
    st32((sp0 + 1016u), 0u);
    st32((reg(c, v0) - 8844u), 0u);
    c.r[t5].sd[0] = sx(0x00490000u);
    c.r[v0].sd[0] = sx(0x00490000u);
    st32((sp0 + 1020u), reg(c, s1));
    st32((reg(c, v0) - 8840u), 0u);
    c.r[t0].sd[0] = sx(0x00490000u);
    c.r[v0].sd[0] = sx(0x00490000u);
    st32((sp0 + 992u), 0u);
    st32((reg(c, v0) - 8836u), reg(c, s1));
    c.r[a3].sd[0] = sx(0x00490000u);
    c.r[v0].sd[0] = sx(0x00490000u);
    st32((sp0 + 996u), 0u);
    st32((reg(c, v0) - 8832u), reg(c, s4));
    c.r[t4].sd[0] = sx(0x00490000u);
    c.r[v0].sd[0] = sx(0x00490000u);
    st32((sp0 + 1000u), 0u);
    st32((reg(c, v0) - 8816u), 0u);
    c.r[s0].sd[0] = sx(0x00490000u);
    c.r[v0].sd[0] = sx(0x00490000u);
    st32((sp0 + 1004u), reg(c, s1));
    st32((reg(c, v0) - 8812u), 0u);
    c.r[t3].sd[0] = sx(0x00490000u);
    c.r[v0].sd[0] = sx(0x00490000u);
    st32((sp0 + 912u), 0u);
    st32((reg(c, v0) - 8808u), 0u);
    c.r[a2].sd[0] = sx(0x00490000u);
    c.r[v0].sd[0] = sx(0x00490000u);
    st32((sp0 + 916u), 0u);
    st32((reg(c, v0) - 8804u), reg(c, s1));
    c.r[t2].sd[0] = sx(0x00490000u);
    c.r[v0].sd[0] = sx(0x40530000u);
    st32((sp0 + 920u), 0u);
    c.r[s3].d[0] = c.r[v0].d[0] | 13107ull;
    st32((sp0 + 924u), reg(c, s1));
    st32((reg(c, s5) - 8384u), reg(c, s3));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8800u), reg(c, s3));
    st32((reg(c, s5) - 8368u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8784u), 0u);
    st32((reg(c, s5) - 8364u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8780u), 0u);
    st32((reg(c, s5) - 8360u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8776u), 0u);
    st32((reg(c, s5) - 8356u), reg(c, s1));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8772u), reg(c, s1));
    st128((sp0 + 432u) & ~15u, c.r[s5]);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8768u), reg(c, s3));
    st32((reg(c, s5) - 8352u), reg(c, s2));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8752u), 0u);
    st32((reg(c, s5) - 8336u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8748u), 0u);
    st32((reg(c, s5) - 8332u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8744u), 0u);
    st32((reg(c, s5) - 8328u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8740u), reg(c, s1));
    st32((reg(c, s5) - 8324u), reg(c, s1));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8736u), reg(c, s4));
    st128((sp0 + 416u) & ~15u, c.r[s5]);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8720u), 0u);
    st32((reg(c, s5) - 8320u), reg(c, s4));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8716u), 0u);
    st32((reg(c, s5) - 8304u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8712u), 0u);
    st32((reg(c, s5) - 8300u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8708u), reg(c, s1));
    st32((reg(c, s5) - 8296u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8704u), reg(c, s3));
    st32((reg(c, s5) - 8292u), reg(c, s1));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8688u), 0u);
    st128((sp0 + 400u) & ~15u, c.r[s5]);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8684u), 0u);
    st32((reg(c, s5) - 8288u), reg(c, s4));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8680u), 0u);
    st32((reg(c, s5) - 8272u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8676u), reg(c, s1));
    st32((reg(c, s5) - 8268u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8672u), reg(c, s4));
    st32((reg(c, s5) - 8264u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8656u), 0u);
    st32((reg(c, s5) - 8260u), reg(c, s1));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8652u), 0u);
    st128((sp0 + 384u) & ~15u, c.r[s5]);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8648u), 0u);
    st32((reg(c, s5) - 8256u), reg(c, s2));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8644u), reg(c, s1));
    st32((reg(c, s5) - 8240u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8640u), reg(c, s4));
    st32((reg(c, s5) - 8236u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8624u), 0u);
    st32((reg(c, s5) - 8232u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8620u), 0u);
    st32((reg(c, s5) - 8228u), reg(c, s1));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8616u), 0u);
    st128((sp0 + 368u) & ~15u, c.r[s5]);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8612u), reg(c, s1));
    st32((reg(c, s5) - 8224u), reg(c, s4));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8608u), reg(c, s2));
    st32((reg(c, s5) - 8208u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8592u), 0u);
    st32((reg(c, s5) - 8204u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8588u), 0u);
    st32((reg(c, s5) - 8200u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8584u), 0u);
    st32((reg(c, s5) - 8196u), reg(c, s1));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8580u), reg(c, s1));
    st128((sp0 + 352u) & ~15u, c.r[s5]);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8576u), reg(c, s2));
    st32((reg(c, s5) - 8192u), reg(c, s4));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8560u), 0u);
    st32((reg(c, s5) - 8176u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8556u), 0u);
    st32((reg(c, s5) - 8172u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8552u), 0u);
    st32((reg(c, s5) - 8168u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8548u), reg(c, s1));
    st32((reg(c, s5) - 8164u), reg(c, s1));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8544u), reg(c, s4));
    st128((sp0 + 336u) & ~15u, c.r[s5]);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8528u), 0u);
    st32((reg(c, s5) - 8160u), reg(c, s4));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8524u), 0u);
    st32((reg(c, s5) - 8144u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8520u), 0u);
    st32((reg(c, s5) - 8140u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8516u), reg(c, s1));
    st32((reg(c, s5) - 8136u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8512u), reg(c, s2));
    st32((reg(c, s5) - 8132u), reg(c, s1));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8496u), 0u);
    st128((sp0 + 320u) & ~15u, c.r[s5]);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8492u), 0u);
    st32((reg(c, s5) - 8128u), reg(c, s4));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8488u), 0u);
    st32((reg(c, s5) - 8112u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8484u), reg(c, s1));
    st32((reg(c, s5) - 8108u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8480u), reg(c, s3));
    st32((reg(c, s5) - 8104u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8464u), 0u);
    st32((reg(c, s5) - 8100u), reg(c, s1));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8460u), 0u);
    st128((sp0 + 304u) & ~15u, c.r[s5]);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8456u), 0u);
    st32((reg(c, s5) - 8096u), reg(c, s4));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8452u), reg(c, s1));
    st32((reg(c, s5) - 8080u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8448u), reg(c, s3));
    st32((reg(c, s5) - 8076u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8432u), 0u);
    st32((reg(c, s5) - 8072u), 0u);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8428u), 0u);
    st32((reg(c, s5) - 8068u), reg(c, s1));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8424u), 0u);
    st128((sp0 + 288u) & ~15u, c.r[s5]);
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s5].sd[0] = sx(0x00490000u);
    st32((reg(c, v0) - 8420u), reg(c, s1));
    st32((reg(c, s5) - 8064u), reg(c, s4));
    c.r[v0].sd[0] = sx(0x00490000u);
    c.r[s4].sd[0] = sx(0x00490000u);
    st32((sp0 + 1068u), reg(c, s1));
    st32((reg(c, s4) - 8048u), 0u);
    c.r[a1].sd[0] = sx(0x00490000u);
    c.r[s4].sd[0] = sx(0x00490000u);
    st32((sp0 + 1052u), reg(c, s1));
    st32((reg(c, s4) - 8044u), 0u);
    c.r[s7].sd[0] = sx(0x00490000u);
    c.r[s4].sd[0] = sx(0x00490000u);
    st32((sp0 + 1036u), reg(c, s1));
    st32((reg(c, s4) - 8040u), 0u);
    c.r[s8].sd[0] = sx(0x00490000u);
    c.r[s4].sd[0] = sx(0x00490000u);
    st32((sp0 + 976u), 0u);
    st32((reg(c, s4) - 8036u), reg(c, s1));
    c.r[t9].sd[0] = sx(0x00490000u);
    c.r[s4].sd[0] = sx(0x00490000u);
    st32((sp0 + 980u), 0u);
    st32((reg(c, s4) - 8032u), reg(c, s3));
    c.r[t8].sd[0] = sx(0x00490000u);
    c.r[s4].sd[0] = sx(0x00490000u);
    st32((sp0 + 984u), reg(c, s1));
    st32((reg(c, s4) - 8016u), 0u);
    c.r[s4].sd[0] = sx(0x00490000u);
    st32((sp0 + 988u), reg(c, s1));
    st32((reg(c, s4) - 8012u), 0u);
    c.r[s4].sd[0] = sx(0x00490000u);
    st32((sp0 + 972u), reg(c, s1));
    st32((reg(c, s4) - 8008u), 0u);
    c.r[s4].sd[0] = sx(0x00490000u);
    st32((sp0 + 956u), reg(c, s1));
    st32((reg(c, s4) - 8004u), reg(c, s1));
    c.r[s4].sd[0] = sx(0x00490000u);
    st32((sp0 + 940u), reg(c, s1));
    st128((sp0 + 272u) & ~15u, c.r[s4]);
    c.r[s4].sd[0] = sx(0x00490000u);
    st32((sp0 + 896u), 0u);
    st32((reg(c, s4) - 8000u), reg(c, s3));
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 900u), 0u);
    st32((reg(c, s3) - 7984u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 904u), 0u);
    st32((reg(c, s3) - 7980u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 908u), reg(c, s1));
    st32((reg(c, s3) - 7976u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 892u), reg(c, s1));
    st32((reg(c, s3) - 7972u), reg(c, s1));
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 876u), reg(c, s1));
    st32((reg(c, s3) - 7968u), reg(c, s2));
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 860u), reg(c, s1));
    st32((reg(c, s3) - 7952u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 844u), reg(c, s1));
    st32((reg(c, s3) - 7948u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 816u), 0u);
    st32((reg(c, s3) - 7944u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 820u), 0u);
    st32((reg(c, s3) - 7940u), reg(c, s1));
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 824u), 0u);
    st128((sp0 + 256u) & ~15u, c.r[s3]);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 828u), reg(c, s1));
    st32((reg(c, s3) - 7936u), reg(c, s2));
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 812u), reg(c, s1));
    st32((reg(c, s3) - 7920u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 796u), reg(c, s1));
    st32((reg(c, s3) - 7916u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 780u), reg(c, s1));
    st32((reg(c, s3) - 7912u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 760u), reg(c, s1));
    st32((reg(c, s3) - 7908u), reg(c, s1));
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 764u), reg(c, s1));
    st128((sp0 + 240u) & ~15u, c.r[s3]);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 748u), reg(c, s1));
    st32((reg(c, s3) - 7904u), reg(c, s2));
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 732u), reg(c, s1));
    st32((reg(c, s3) - 7888u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 716u), reg(c, s1));
    st32((reg(c, s3) - 7884u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 700u), reg(c, s1));
    st32((reg(c, s3) - 7880u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 680u), reg(c, s1));
    st32((reg(c, s3) - 7876u), reg(c, s1));
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 684u), reg(c, s1));
    st128((sp0 + 224u) & ~15u, c.r[s3]);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 668u), reg(c, s1));
    st32((reg(c, s3) - 7872u), reg(c, s2));
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 652u), reg(c, s1));
    st32((reg(c, s3) - 7856u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 624u), reg(c, s1));
    st32((reg(c, s3) - 7852u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 636u), reg(c, s1));
    st32((reg(c, s3) - 7848u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 620u), reg(c, s1));
    st32((reg(c, s3) - 7844u), reg(c, s1));
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 604u), reg(c, s1));
    st128((sp0 + 208u) & ~15u, c.r[s3]);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 588u), reg(c, s1));
    st32((reg(c, s3) - 7840u), reg(c, s2));
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 572u), reg(c, s1));
    c.budget -= 449;
    st32((reg(c, s3) - 7824u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 556u), reg(c, s1));
    st32((reg(c, s3) - 7820u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 540u), reg(c, s1));
    st32((reg(c, s3) - 7816u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 524u), reg(c, s1));
    st32((reg(c, s3) - 7812u), reg(c, s1));
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 508u), reg(c, s1));
    st128((sp0 + 192u) & ~15u, c.r[s3]);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 492u), reg(c, s1));
    st32((reg(c, s3) - 7808u), reg(c, s2));
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 476u), reg(c, s1));
    st32((reg(c, s3) - 7792u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 880u), 0u);
    st32((reg(c, s3) - 7788u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 884u), 0u);
    st32((reg(c, s3) - 7784u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 888u), 0u);
    st32((reg(c, s3) - 7780u), reg(c, s1));
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 800u), 0u);
    st128((sp0 + 176u) & ~15u, c.r[s3]);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 804u), 0u);
    st32((reg(c, s3) - 7776u), reg(c, s2));
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 808u), 0u);
    st32((reg(c, s3) - 7760u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 784u), 0u);
    st32((reg(c, s3) - 7756u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 788u), 0u);
    st32((reg(c, s3) - 7752u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 792u), 0u);
    st32((reg(c, s3) - 7748u), reg(c, s1));
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 768u), 0u);
    st128((sp0 + 160u) & ~15u, c.r[s3]);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 772u), 0u);
    st32((reg(c, s3) - 7744u), reg(c, s2));
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 776u), 0u);
    st32((reg(c, s3) - 7728u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 960u), 0u);
    st32((reg(c, s3) - 7724u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 964u), 0u);
    st32((reg(c, s3) - 7720u), 0u);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 968u), 0u);
    st32((reg(c, s3) - 7716u), reg(c, s1));
    c.r[s3].sd[0] = sx(0x00490000u);
    ld128((sp0 + 976u) & ~15u, c.r[s1]);
    st128((sp0 + 144u) & ~15u, c.r[s3]);
    c.r[s3].sd[0] = sx(0x00490000u);
    st32((sp0 + 752u), 0u);
    st32((reg(c, s3) - 7712u), reg(c, s2));
    ld128((sp0 + 1008u) & ~15u, c.r[s3]);
    li(c, s2, 0u + 1u);
    st8((reg(c, gp) - 28452u), static_cast<std::uint8_t>(reg(c, s2)));
    ld128((sp0 + 992u) & ~15u, c.r[s2]);
    st128((reg(c, t5) - 8752u) & ~15u, c.r[s1]);
    ld128((sp0 + 880u) & ~15u, c.r[t5]);
    st32((sp0 + 756u), 0u);
    st128((reg(c, t7) - 8816u) & ~15u, c.r[s3]);
    ld128((sp0 + 912u) & ~15u, c.r[t7]);
    st128((reg(c, t6) - 8784u) & ~15u, c.r[s2]);
    ld128((sp0 + 896u) & ~15u, c.r[t6]);
    st128((reg(c, a3) - 8560u) & ~15u, c.r[t5]);
    ld128((sp0 + 960u) & ~15u, c.r[s2]);
    ld128((sp0 + 784u) & ~15u, c.r[a3]);
    st128((reg(c, t1) - 8624u) & ~15u, c.r[t7]);
    ld128((sp0 + 816u) & ~15u, c.r[t1]);
    st128((reg(c, t0) - 8592u) & ~15u, c.r[t6]);
    ld128((sp0 + 800u) & ~15u, c.r[t0]);
    st32((sp0 + 1056u), 0u);
    st32((sp0 + 1060u), 0u);
    st32((sp0 + 1064u), reg(c, v1));
    st128((reg(c, v0) - 8432u) & ~15u, c.r[t1]);
    ld128((sp0 + 448u) & ~15u, c.r[v0]);
    st32((sp0 + 952u), reg(c, v1));
    ld128((sp0 + 1056u) & ~15u, c.r[s6]);
    c.r[v1].sd[0] = sx(0x00490000u);
    ld128((sp0 + 768u) & ~15u, c.r[t1]);
    st32((sp0 + 944u), 0u);
    st32((sp0 + 948u), 0u);
    st128((reg(c, v0) - 8400u) & ~15u, c.r[t0]);
    ld128((sp0 + 432u) & ~15u, c.r[v0]);
    ld128((sp0 + 944u) & ~15u, c.r[s1]);
    ld128((sp0 + 752u) & ~15u, c.r[t0]);
    st32((sp0 + 864u), 0u);
    st32((sp0 + 868u), 0u);
    st32((sp0 + 872u), 0u);
    st128((reg(c, v0) - 8368u) & ~15u, c.r[a3]);
    ld128((sp0 + 416u) & ~15u, c.r[v0]);
    st128((reg(c, t4) - 8720u) & ~15u, c.r[s2]);
    ld128((sp0 + 864u) & ~15u, c.r[t4]);
    st32((sp0 + 736u), 0u);
    st32((sp0 + 740u), 0u);
    st32((sp0 + 744u), 0u);
    st128((reg(c, v0) - 8336u) & ~15u, c.r[t1]);
    ld128((sp0 + 400u) & ~15u, c.r[v0]);
    ld128((sp0 + 736u) & ~15u, c.r[a3]);
    st32((sp0 + 928u), 0u);
    st32((sp0 + 932u), 0u);
    st32((sp0 + 936u), 0u);
    st128((reg(c, s0) - 8912u) & ~15u, c.r[s6]);
    st128((reg(c, v0) - 8304u) & ~15u, c.r[t0]);
    ld128((sp0 + 384u) & ~15u, c.r[v0]);
    ld128((sp0 + 928u) & ~15u, c.r[s0]);
    st32((sp0 + 848u), 0u);
    st32((sp0 + 852u), 0u);
    st32((sp0 + 856u), 0u);
    st128((reg(c, t3) - 8688u) & ~15u, c.r[s1]);
    st128((reg(c, v0) - 8272u) & ~15u, c.r[a3]);
    ld128((sp0 + 848u) & ~15u, c.r[t3]);
    st32((sp0 + 720u), 0u);
    st32((sp0 + 724u), 0u);
    st32((sp0 + 728u), 0u);
    st128((reg(c, a2) - 8528u) & ~15u, c.r[t4]);
    ld128((sp0 + 720u) & ~15u, c.r[a2]);
    ld128((sp0 + 368u) & ~15u, c.r[v0]);
    st32((sp0 + 832u), 0u);
    st32((sp0 + 836u), 0u);
    st32((sp0 + 840u), 0u);
    st128((reg(c, t2) - 8656u) & ~15u, c.r[s0]);
    ld128((sp0 + 832u) & ~15u, c.r[t2]);
    st128((reg(c, v0) - 8240u) & ~15u, c.r[a2]);
    st32((sp0 + 704u), 0u);
    st32((sp0 + 708u), 0u);
    st32((sp0 + 712u), 0u);
    st128((reg(c, a1) - 8496u) & ~15u, c.r[t3]);
    ld128((sp0 + 704u) & ~15u, c.r[a1]);
    ld128((sp0 + 352u) & ~15u, c.r[v0]);
    st32((sp0 + 688u), 0u);
    st32((sp0 + 692u), 0u);
    st32((sp0 + 696u), 0u);
    st128((reg(c, v1) - 8464u) & ~15u, c.r[t2]);
    ld128((sp0 + 688u) & ~15u, c.r[v1]);
    st128((reg(c, v0) - 8208u) & ~15u, c.r[a1]);
    ld128((sp0 + 336u) & ~15u, c.r[v0]);
    st32((sp0 + 672u), 0u);
    st32((sp0 + 676u), 0u);
    ld128((sp0 + 672u) & ~15u, c.r[t1]);
    st32((sp0 + 656u), 0u);
    st32((sp0 + 660u), 0u);
    st128((reg(c, v0) - 8176u) & ~15u, c.r[v1]);
    ld128((sp0 + 320u) & ~15u, c.r[v0]);
    st32((sp0 + 664u), 0u);
    ld128((sp0 + 656u) & ~15u, c.r[t0]);
    st32((sp0 + 640u), 0u);
    st32((sp0 + 644u), 0u);
    st32((sp0 + 648u), 0u);
    st128((reg(c, v0) - 8144u) & ~15u, c.r[t1]);
    ld128((sp0 + 304u) & ~15u, c.r[v0]);
    ld128((sp0 + 640u) & ~15u, c.r[a3]);
    st32((sp0 + 608u), 0u);
    st32((sp0 + 612u), 0u);
    st32((sp0 + 616u), 0u);
    ld128((sp0 + 608u) & ~15u, c.r[a1]);
    st128((reg(c, v0) - 8112u) & ~15u, c.r[t0]);
    ld128((sp0 + 288u) & ~15u, c.r[v0]);
    st32((sp0 + 576u), 0u);
    st32((sp0 + 580u), 0u);
    st32((sp0 + 584u), 0u);
    ld128((sp0 + 576u) & ~15u, c.r[t1]);
    st32((sp0 + 560u), 0u);
    st128((reg(c, v0) - 8080u) & ~15u, c.r[a3]);
    ld128((sp0 + 272u) & ~15u, c.r[v0]);
    st32((sp0 + 564u), 0u);
    st32((sp0 + 568u), 0u);
    ld128((sp0 + 560u) & ~15u, c.r[t0]);
    st32((sp0 + 628u), 0u);
    st32((sp0 + 632u), 0u);
    st128((reg(c, v0) - 8016u) & ~15u, c.r[a1]);
    ld128((sp0 + 256u) & ~15u, c.r[v0]);
    ld128((sp0 + 624u) & ~15u, c.r[a2]);
    st32((sp0 + 544u), 0u);
    st32((sp0 + 548u), 0u);
    st32((sp0 + 552u), 0u);
    ld128((sp0 + 544u) & ~15u, c.r[a3]);
    st128((reg(c, v0) - 7952u) & ~15u, c.r[t1]);
    ld128((sp0 + 240u) & ~15u, c.r[v0]);
    st32((sp0 + 528u), 0u);
    st32((sp0 + 532u), 0u);
    st32((sp0 + 536u), 0u);
    st128((reg(c, s7) - 8048u) & ~15u, c.r[a2]);
    ld128((sp0 + 528u) & ~15u, c.r[a2]);
    st128((reg(c, v0) - 7920u) & ~15u, c.r[t0]);
    ld128((sp0 + 224u) & ~15u, c.r[v0]);
    st32((sp0 + 592u), 0u);
    st32((sp0 + 596u), 0u);
    st32((sp0 + 600u), 0u);
    ld128((sp0 + 592u) & ~15u, c.r[v1]);
    st32((sp0 + 512u), 0u);
    st128((reg(c, v0) - 7888u) & ~15u, c.r[a3]);
    ld128((sp0 + 208u) & ~15u, c.r[v0]);
    st32((sp0 + 516u), 0u);
    st32((sp0 + 520u), 0u);
    ld128((sp0 + 512u) & ~15u, c.r[a1]);
    st32((sp0 + 496u), 0u);
    st32((sp0 + 500u), 0u);
    st128((reg(c, v0) - 7856u) & ~15u, c.r[a2]);
    ld128((sp0 + 192u) & ~15u, c.r[v0]);
    st32((sp0 + 504u), 0u);
    st128((reg(c, s8) - 7984u) & ~15u, c.r[v1]);
    ld128((sp0 + 496u) & ~15u, c.r[v1]);
    st32((sp0 + 480u), 0u);
    st32((sp0 + 484u), 0u);
    st128((reg(c, v0) - 7824u) & ~15u, c.r[a1]);
    ld128((sp0 + 176u) & ~15u, c.r[v0]);
    st32((sp0 + 488u), 0u);
    ld128((sp0 + 480u) & ~15u, c.r[a1]);
    st32((sp0 + 1040u), 0u);
    st32((sp0 + 1044u), 0u);
    st32((sp0 + 1048u), 0u);
    st128((reg(c, v0) - 7792u) & ~15u, c.r[v1]);
    ld128((sp0 + 160u) & ~15u, c.r[v0]);
    ld128((sp0 + 1040u) & ~15u, c.r[s5]);
    st32((sp0 + 1024u), 0u);
    st32((sp0 + 1028u), 0u);
    st32((sp0 + 1032u), 0u);
    ld128((sp0 + 1024u) & ~15u, c.r[s4]);
    st128((reg(c, v0) - 7760u) & ~15u, c.r[a1]);
    st32((sp0 + 464u), 0u);
    st32((sp0 + 468u), 0u);
    st32((sp0 + 472u), 0u);
    ld128((sp0 + 464u) & ~15u, c.r[v1]);
    ld128((sp0 + 144u) & ~15u, c.r[v0]);
    st128((reg(c, t9) - 8880u) & ~15u, c.r[s5]);
    st128((reg(c, t8) - 8848u) & ~15u, c.r[s4]);
    c.budget -= 246;
    st128((reg(c, v0) - 7728u) & ~15u, c.r[v1]);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x003C38E4u | kUnwind; return true; }
    c.r[v1].d[0] = c.r[a0].d[0] & 65535ull;
    c.r[v0].sd[0] = sx(0x00490000u);
    li(c, v0, reg(c, v0) - 8912u);
    li(c, v1, reg(c, v1) << 5);
    c.budget -= 6;
    li(c, v0, reg(c, v0) + reg(c, v1));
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1072u);  c.pc = to; return true; }
}
