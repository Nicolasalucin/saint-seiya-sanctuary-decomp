// Modulo graphics_vu: funciones a mano. Lo incluye overrides_manual.cpp; rango de direcciones y evidencia en config/modules.csv.

// FUN_0013D810: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CF70, 319730, 322CE0, 3239D0, 323B10, 323F00. Evidencia: traduccion. Confianza: baja.
bool skin_vertex_normal_with_two_matrices_0013D810(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 432u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(f32(4096.0f));
    st64(sp0 + 80u, c.r[ra].d[0]);
    c.f[3] = reg(c, v0);
    st128(align16(sp0 + 64u), c.r[s3]);
    st128(align16(sp0 + 48u), c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 32u), c.r[s1]);
    c.r[s2].d[0] = c.r[a2].d[0];
    st128(align16(sp0 + 16u), c.r[s0]);
    c.r[v1].d[0] = c.r[s2].d[0] & 65535ull;
    st32(sp0 + 4u, c.f[21]);
    li(c, a2, reg(c, v1) << 3);
    st32(sp0, c.f[20]);
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a1, ld32(reg(c, a1) + 16u));
    c.r[s1].d[0] = c.r[a3].d[0];
    li(c, a0, sp0 + 396u);
    c.r[s0].d[0] = c.r[t0].d[0];
    c.f[0] = reg(c, v0);
    li(c, v1, sp0 + 380u);
    c.f[21] = c.f[12];
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[21]));
    li(c, a1, reg(c, a1) + reg(c, a2));
    c.r[a2].sd[0] = i16(ld16(reg(c, a1) + 2u));
    c.f[20] = c.f[13];
    c.r[a3].sd[0] = i16(ld16(reg(c, a1) + 4u));
    c.f[1] = reg(c, a2);
    c.r[a1].sd[0] = i16(ld16(reg(c, a1)));
    c.f[2] = reg(c, a3);
    c.f[1] = fp::cvt_s_w(c.f[1]);
    st32(reg(c, a0), reg(c, v0));
    c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[3]);
    st32(sp0 + 388u, c.f[1]);
    c.f[1] = reg(c, a1);
    c.f[2] = fp::cvt_s_w(c.f[2]);
    c.f[1] = fp::cvt_s_w(c.f[1]);
    c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[3]);
    c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[3]);
    st32(sp0 + 392u, c.f[2]);
    st32(sp0 + 384u, c.f[1]);
    ld128(align16(sp0 + 384u), c.r[v0]);
    c.budget -= 44;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st128(align16(sp0 + 368u), c.r[v0]);  if (t) { goto L_0013DB60; } }
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[20]));
    c.budget -= 3;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0013DB60; } }
    c.budget -= 2;
    li(c, a0, sp0 + 304u); CALL(fn::mat4_set_identity_00322CE0, 0x0013D8D4u);
    ld128(align16(reg(c, s1)), c.r[a2]);
    li(c, a3, sp0 + 304u);
    ld128(align16(reg(c, s1) + 16u), c.r[a1]);
    li(c, a0, sp0 + 240u);
    ld128(align16(reg(c, s1) + 32u), c.r[v1]);
    ld128(align16(reg(c, s1) + 48u), c.r[v0]);
    st128(align16(reg(c, a3)), c.r[a2]);
    st128(align16(reg(c, a3) + 16u), c.r[a1]);
    st128(align16(reg(c, a3) + 32u), c.r[v1]);
    c.budget -= 11;
    st128(align16(reg(c, a3) + 48u), c.r[v0]); CALL(fn::mat4_set_identity_00322CE0, 0x0013D900u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 160u, 0u);
    st32(sp0 + 164u, 0u);
    li(c, t3, sp0 + 240u);
    ld128(align16(reg(c, s0) + 48u), c.r[a3]);
    li(c, a0, sp0 + 128u);
    ld128(align16(reg(c, s0)), c.r[t2]);
    li(c, a1, sp0 + 384u);
    ld128(align16(reg(c, s0) + 16u), c.r[t1]);
    li(c, a2, sp0 + 304u);
    ld128(align16(reg(c, s0) + 32u), c.r[t0]);
    st32(sp0 + 168u, 0u);
    st32(sp0 + 172u, reg(c, v0));
    ld128(align16(sp0 + 160u), c.r[v1]);
    st32(sp0 + 156u, reg(c, v0));
    st32(sp0 + 144u, 0u);
    st32(sp0 + 148u, 0u);
    st32(sp0 + 152u, 0u);
    ld128(align16(sp0 + 144u), c.r[v0]);
    st128(align16(reg(c, t3) + 48u), c.r[a3]);
    st128(align16(reg(c, t3)), c.r[t2]);
    st128(align16(reg(c, t3) + 16u), c.r[t1]);
    st128(align16(reg(c, t3) + 32u), c.r[t0]);
    st128(align16(sp0 + 352u), c.r[v1]);
    c.budget -= 26;
    st128(align16(sp0 + 288u), c.r[v0]); CALL(fn::vec4_transform_mat4_003239D0, 0x0013D968u);
    ld128(align16(sp0 + 128u), c.r[v0]);
    li(c, a0, sp0 + 112u);
    li(c, a1, sp0 + 368u);
    li(c, a2, sp0 + 240u);
    c.budget -= 6;
    st128(align16(sp0 + 384u), c.r[v0]); CALL(fn::vec4_transform_mat4_003239D0, 0x0013D980u);
    ld128(align16(sp0 + 112u), c.r[v0]);
    li(c, a0, sp0 + 384u);
    c.budget -= 4;
    st128(align16(sp0 + 368u), c.r[v0]); CALL(fn::vec3_normalize_00323F00, 0x0013D990u);
    c.budget -= 2;
    li(c, a0, sp0 + 368u); CALL(fn::vec3_normalize_00323F00, 0x0013D998u);
    c.f[12] = c.f[21];
    li(c, a0, sp0 + 208u);
    c.budget -= 4;
    li(c, a1, sp0 + 384u); CALL(fn::vec4_scale_00323B10, 0x0013D9A8u);
    ld128(align16(sp0 + 208u), c.r[v0]);
    c.f[12] = c.f[20];
    li(c, a0, sp0 + 176u);
    li(c, a1, sp0 + 368u);
    c.budget -= 6;
    st128(align16(sp0 + 384u), c.r[v0]); CALL(fn::vec4_scale_00323B10, 0x0013D9C0u);
    ld128(align16(sp0 + 176u), c.r[v0]);
    st128(align16(sp0 + 368u), c.r[v0]);
    c.budget -= 2;
L_0013D9C8:;
    li(c, v1, sp0 + 408u);
    c.budget -= 3;
    { const bool t = c.r[v1].d[0] == 0ull; li(c, v0, 8u);
        if (!t) {
            { bool again;
            do {
                st8(reg(c, v1), u8(0u));
                li(c, v0, reg(c, v0) - 1u);
                li(c, v1, reg(c, v1) + 1u);
                c.budget -= 7;
                again = c.r[v0].d[0] != 0ull;
                if (again) { YIELD_AT(0x0013D9D4u); }
            } while (again); }
        }
    }
    c.f[0] = ld32(sp0 + 384u);
    c.r[v0].sd[0] = sx(f32(4096.0f));
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(fn::libm_floorf_0011CF70, 0x0013DA04u);
    c.f[1] = fp::cvt_w_s(c.f[0]);
    c.r[v0].sd[0] = sx(f32(4096.0f));
    c.f[0] = ld32(sp0 + 388u);
    li(c, v1, c.f[1]);
    c.f[1] = reg(c, v0);
    st16(sp0 + 408u, u16(reg(c, v1)));
    c.budget -= 8;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(fn::libm_floorf_0011CF70, 0x0013DA24u);
    c.f[1] = fp::cvt_w_s(c.f[0]);
    c.r[v0].sd[0] = sx(f32(4096.0f));
    c.f[0] = ld32(sp0 + 392u);
    li(c, v1, c.f[1]);
    c.f[1] = reg(c, v0);
    st16(sp0 + 410u, u16(reg(c, v1)));
    c.budget -= 8;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(fn::libm_floorf_0011CF70, 0x0013DA44u);
    c.f[1] = fp::cvt_w_s(c.f[0]);
    c.r[v0].sd[0] = sx(f32(4096.0f));
    c.f[0] = ld32(sp0 + 396u);
    li(c, v1, c.f[1]);
    c.f[1] = reg(c, v0);
    st16(sp0 + 412u, u16(reg(c, v1)));
    c.budget -= 8;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(fn::libm_floorf_0011CF70, 0x0013DA64u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    c.r[s0].d[0] = c.r[s2].d[0] & 65535ull;
    c.r[a0].d[0] = c.r[s3].d[0];
    c.r[a1].d[0] = c.r[s0].d[0];
    li(c, v0, c.f[0]);
    st16(sp0 + 414u, u16(reg(c, v0)));
    c.r[v0].d[0] = ld64(sp0 + 408u);
    c.budget -= 10;
    st64(sp0 + 424u, c.r[v0].d[0]); CALL(fn::mesh_get_bank_pointer_at_12_00319730, 0x0013DA8Cu);
    c.r[a1].d[0] = ld64(sp0 + 424u);
    li(c, a0, sp0 + 400u);
    li(c, v1, 8u);
    c.budget -= 5;
    { const bool t = c.r[a0].d[0] == 0ull; st64(reg(c, v0), c.r[a1].d[0]);
        if (!t) {
            { bool again;
            do {
                st8(reg(c, a0), u8(0u));
                li(c, v1, reg(c, v1) - 1u);
                li(c, a0, reg(c, a0) + 1u);
                c.budget -= 7;
                again = c.r[v1].d[0] != 0ull;
                if (again) { YIELD_AT(0x0013DAA0u); }
            } while (again); }
        }
    }
    c.f[0] = ld32(sp0 + 368u);
    c.r[v0].sd[0] = sx(f32(4096.0f));
    c.f[1] = reg(c, v0);
    c.budget -= 5;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(fn::libm_floorf_0011CF70, 0x0013DAD0u);
    c.f[1] = fp::cvt_w_s(c.f[0]);
    c.r[v0].sd[0] = sx(f32(4096.0f));
    c.f[0] = ld32(sp0 + 372u);
    li(c, v1, c.f[1]);
    c.f[1] = reg(c, v0);
    st16(sp0 + 400u, u16(reg(c, v1)));
    c.budget -= 8;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(fn::libm_floorf_0011CF70, 0x0013DAF0u);
    c.f[1] = fp::cvt_w_s(c.f[0]);
    c.r[v0].sd[0] = sx(f32(4096.0f));
    c.f[0] = ld32(sp0 + 376u);
    li(c, v1, c.f[1]);
    c.f[1] = reg(c, v0);
    st16(sp0 + 402u, u16(reg(c, v1)));
    c.budget -= 8;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(fn::libm_floorf_0011CF70, 0x0013DB10u);
    c.f[1] = fp::cvt_w_s(c.f[0]);
    c.r[v0].sd[0] = sx(f32(4096.0f));
    c.f[0] = ld32(sp0 + 380u);
    li(c, v1, c.f[1]);
    c.f[1] = reg(c, v0);
    st16(sp0 + 404u, u16(reg(c, v1)));
    c.budget -= 8;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(fn::libm_floorf_0011CF70, 0x0013DB30u);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    c.r[a0].d[0] = c.r[s3].d[0];
    c.r[a1].d[0] = c.r[s0].d[0];
    li(c, v0, c.f[0]);
    st16(sp0 + 406u, u16(reg(c, v0)));
    c.r[v0].d[0] = ld64(sp0 + 400u);
    c.budget -= 9;
    st64(sp0 + 416u, c.r[v0].d[0]); CALL(fn::mesh_get_bank_pointer_at_12_00319730, 0x0013DB54u);
    c.r[v1].d[0] = ld64(sp0 + 416u);
    c.budget -= 3;
    st64(reg(c, v0) + 8u, c.r[v1].d[0]);
    c.r[ra].d[0] = ld64(sp0 + 80u);
    c.f[21] = ld32(sp0 + 4u);
    ld128(align16(sp0 + 64u), c.r[s3]);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 9;
    RETURN_FRAME(432);
L_0013DB60:;
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 96u, 0u);
    st32(sp0 + 108u, reg(c, v0));
    c.f[1] = ld32(reg(c, gp) - 32700u);
    st32(sp0 + 100u, 0u);
    c.f[0] = ld32(reg(c, gp) - 32696u);
    st32(sp0 + 104u, 0u);
    ld128(align16(sp0 + 96u), c.r[v0]);
    st32(reg(c, a0), c.f[1]);
    st128(align16(sp0 + 368u), c.r[v0]);
    c.budget -= 12;
    { const bool t = 0ull == 0ull; st32(reg(c, v1), c.f[0]);  if (t) { YIELD_AT(0x0013D9C8u); goto L_0013D9C8; } }
}

// FUN_0013DBC0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 319760, 3239D0, 323B10. Evidencia: traduccion. Confianza: baja.
bool skin_vertex_position_with_two_matrices_0013DBC0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 240u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    li(c, v1, sp0 + 220u);
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 16u), c.r[s0]);
    c.r[s1].d[0] = c.r[a2].d[0];
    st32(sp0 + 4u, c.f[21]);
    c.r[v0].d[0] = c.r[s1].d[0] & 65535ull;
    st32(sp0, c.f[20]);
    li(c, a2, reg(c, v0) << 4);
    li(c, a1, ld32(reg(c, a1) + 12u));
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[1] = reg(c, v0);
    li(c, a0, sp0 + 236u);
    c.f[21] = c.f[12];
    c.r[s0].d[0] = c.r[t0].d[0];
    c.f[0] = ld32(reg(c, gp) - 32712u);
    fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[21]));
    li(c, v0, reg(c, a1) + reg(c, a2));
    ld128(align16(reg(c, v0)), c.r[v0]);
    c.f[20] = c.f[13];
    st32(sp0 + 224u, 0u);
    st32(sp0 + 228u, 0u);
    st32(sp0 + 232u, 0u);
    st128(align16(sp0 + 224u), c.r[v0]);
    st32(reg(c, a0), c.f[0]);
    ld128(align16(sp0 + 224u), c.r[v0]);
    c.budget -= 31;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st128(align16(sp0 + 208u), c.r[v0]);
        if (!t) {
            fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[20]));
            c.budget -= 3;
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.r[a2].d[0] = c.r[a3].d[0];
                li(c, a0, sp0 + 112u);
                c.budget -= 4;
                li(c, a1, sp0 + 224u); CALL(fn::vec4_transform_mat4_003239D0, 0x0013DC58u);
                ld128(align16(sp0 + 112u), c.r[v0]);
                c.r[a2].d[0] = c.r[s0].d[0];
                li(c, a0, sp0 + 96u);
                li(c, a1, sp0 + 208u);
                c.budget -= 6;
                st128(align16(sp0 + 224u), c.r[v0]); CALL(fn::vec4_transform_mat4_003239D0, 0x0013DC70u);
                ld128(align16(sp0 + 96u), c.r[v0]);
                c.f[12] = c.f[21];
                li(c, a0, sp0 + 160u);
                li(c, a1, sp0 + 224u);
                c.budget -= 6;
                st128(align16(sp0 + 208u), c.r[v0]); CALL(fn::vec4_scale_00323B10, 0x0013DC88u);
                ld128(align16(sp0 + 160u), c.r[v0]);
                c.f[12] = c.f[20];
                li(c, a0, sp0 + 128u);
                li(c, a1, sp0 + 208u);
                c.budget -= 6;
                st128(align16(sp0 + 224u), c.r[v0]); CALL(fn::vec4_scale_00323B10, 0x0013DCA0u);
                ld128(align16(sp0 + 128u), c.r[v0]);
                st128(align16(sp0 + 208u), c.r[v0]);
                c.budget -= 2;
                c.r[s0].d[0] = c.r[s1].d[0] & 65535ull;
                c.r[a0].d[0] = c.r[s2].d[0];
                c.budget -= 4;
                c.r[a1].d[0] = c.r[s0].d[0]; CALL(fn::sprite_strip_get_quadword_row_pointer_00319760, 0x0013DCB8u);
                ld128(align16(sp0 + 224u), c.r[v1]);
                c.r[a0].d[0] = c.r[s2].d[0];
                c.r[a1].d[0] = c.r[s0].d[0];
                c.budget -= 5;
                st128(align16(reg(c, v0)), c.r[v1]); CALL(fn::sprite_strip_get_quadword_row_pointer_00319760, 0x0013DCCCu);
                ld128(align16(sp0 + 208u), c.r[v1]);
                c.budget -= 3;
                st128(align16(reg(c, v0) + 16u), c.r[v1]);
                c.r[ra].d[0] = ld64(sp0 + 64u);
                c.f[21] = ld32(sp0 + 4u);
                ld128(align16(sp0 + 48u), c.r[s2]);
                c.f[20] = ld32(sp0);
                ld128(align16(sp0 + 32u), c.r[s1]);
                ld128(align16(sp0 + 16u), c.r[s0]);
                c.budget -= 8;
                RETURN_FRAME(240);
            }
        }
    }
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 80u, 0u);
    st32(sp0 + 92u, reg(c, v0));
    c.f[1] = ld32(reg(c, gp) - 32708u);
    st32(sp0 + 84u, 0u);
    c.f[0] = ld32(reg(c, gp) - 32704u);
    st32(sp0 + 88u, 0u);
    ld128(align16(sp0 + 80u), c.r[v0]);
    st32(reg(c, a0), c.f[1]);
    st128(align16(sp0 + 208u), c.r[v0]);
    c.budget -= 12;
    st32(reg(c, v1), c.f[0]);
    YIELD_AT(0x0013DCA8u);
    c.r[s0].d[0] = c.r[s1].d[0] & 65535ull;
    c.r[a0].d[0] = c.r[s2].d[0];
    c.budget -= 4;
    c.r[a1].d[0] = c.r[s0].d[0]; CALL(fn::sprite_strip_get_quadword_row_pointer_00319760, 0x0013DCB8u);
    ld128(align16(sp0 + 224u), c.r[v1]);
    c.r[a0].d[0] = c.r[s2].d[0];
    c.r[a1].d[0] = c.r[s0].d[0];
    c.budget -= 5;
    st128(align16(reg(c, v0)), c.r[v1]); CALL(fn::sprite_strip_get_quadword_row_pointer_00319760, 0x0013DCCCu);
    ld128(align16(sp0 + 208u), c.r[v1]);
    c.budget -= 3;
    st128(align16(reg(c, v0) + 16u), c.r[v1]);
    c.r[ra].d[0] = ld64(sp0 + 64u);
    c.f[21] = ld32(sp0 + 4u);
    ld128(align16(sp0 + 48u), c.r[s2]);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 8;
    RETURN_FRAME(240);
}

// FUN_0013DD30: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 13D810, 13DBC0, 13E620, 13E740, 13E860, 3196B0, 3196D0, 319700, 319730, 319760, 32CE00. Evidencia: traduccion. Confianza: baja.
bool gfx_model_draw_parts_to_packet_0013DD30(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    c.r[s8].d[0] = c.r[a2].d[0];
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    c.r[s6].d[0] = c.r[a3].d[0];
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.budget -= 16;
    st128(align16(sp0), c.r[s0]); CALL(fn::get_object_20_if_type_code_known_0013E860, 0x0013DD70u);
    c.r[v1].d[0] = ld16(reg(c, s4) + 2u);
    c.r[s3].d[0] = c.r[v0].d[0];
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s2].d[0] = 0ull;  if (t) { goto L_0013DDA0; } }
    li(c, a0, ld32(reg(c, s5)));
    c.budget -= 1;
L_0013DD88:;
    c.r[v1].sd[0] = sx(0x00010000u);
    c.r[v1].d[0] = c.r[a0].d[0] & c.r[v1].d[0];
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_0013E068; } }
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
    RETURN_FRAME(224);
L_0013DDA0:;
    c.r[s0].d[0] = c.r[s2].d[0] & 65535ull;
    c.r[a0].d[0] = c.r[s3].d[0];
    c.budget -= 4;
    c.r[a1].d[0] = c.r[s0].d[0]; CALL(fn::get_entry_pointer_stride_8_003196B0, 0x0013DDB0u);
    li(c, v1, ld32(reg(c, s5)));
    c.r[s1].d[0] = c.r[v0].d[0];
    c.r[v0].sd[0] = sx(0x00100000u);
    c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
    c.budget -= 6;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0013DEF8; } }
    c.r[a0].d[0] = c.r[s4].d[0];
    c.r[a1].d[0] = c.r[s2].d[0];
    li(c, a2, sp0 + 222u);
    li(c, a3, sp0 + 220u);
    li(c, t0, sp0 + 218u);
    li(c, t1, sp0 + 216u);
    li(c, t2, sp0 + 212u);
    c.budget -= 9;
    li(c, t3, sp0 + 208u); CALL(fn::read_index_and_weight_pair_0013E620, 0x0013DDECu);
    c.r[v1].d[0] = ld16(sp0 + 222u);
    c.f[12] = ld32(sp0 + 212u);
    c.r[v0].d[0] = ld16(sp0 + 220u);
    c.f[13] = ld32(sp0 + 208u);
    c.r[a0].d[0] = c.r[s3].d[0];
    c.r[a1].d[0] = c.r[s4].d[0];
    c.r[a2].d[0] = c.r[s2].d[0];
    li(c, v1, reg(c, v1) << 6);
    li(c, v0, reg(c, v0) << 6);
    li(c, a3, reg(c, s6) + reg(c, v1));
    c.budget -= 12;
    li(c, t0, reg(c, s6) + reg(c, v0)); CALL(fn::skin_vertex_position_with_two_matrices_0013DBC0, 0x0013DE1Cu);
    li(c, v1, ld32(reg(c, s5)));
    c.r[v1].d[0] = c.r[v1].d[0] & 256ull;
    c.budget -= 4;
    if (c.r[v1].d[0] != 0ull) {
        c.r[v1].d[0] = ld16(sp0 + 222u);
        c.r[v0].d[0] = ld16(sp0 + 220u);
        c.f[12] = ld32(sp0 + 212u);
        c.f[13] = ld32(sp0 + 208u);
        c.r[a0].d[0] = c.r[s3].d[0];
        c.r[a1].d[0] = c.r[s4].d[0];
        c.r[a2].d[0] = c.r[s2].d[0];
        li(c, v1, reg(c, v1) << 6);
        li(c, v0, reg(c, v0) << 6);
        li(c, a3, reg(c, s6) + reg(c, v1));
        c.budget -= 12;
        li(c, t0, reg(c, s6) + reg(c, v0)); CALL(fn::skin_vertex_normal_with_two_matrices_0013D810, 0x0013DFD8u);
        c.budget -= 2;
        YIELD_AT(0x0013DE30u);
    } else {
        c.budget -= 1;
    }
    c.r[v1].d[0] = ld16(sp0 + 218u);
    c.r[a0].sd[0] = i16(ld16(reg(c, s1) + 6u));
    li(c, v1, reg(c, v1) << 2);
    c.r[a0].d[0] = c.r[a0].d[0] & 32768ull;
    c.r[v1].d[0] = c.r[v1].d[0] & 32767ull;
    c.r[v1].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
    st16(reg(c, s1) + 6u, u16(reg(c, v1)));
    c.r[v1].d[0] = ld16(sp0 + 216u);
    c.r[a0].sd[0] = i16(ld16(reg(c, s1) + 4u));
    li(c, v1, reg(c, v1) << 2);
    c.r[a0].d[0] = c.r[a0].d[0] & 32768ull;
    c.r[v1].d[0] = c.r[v1].d[0] & 32767ull;
    c.r[v1].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
    st16(reg(c, s1) + 4u, u16(reg(c, v1)));
    c.budget -= 14;
L_0013DE68:;
    li(c, v1, ld32(reg(c, s5)));
    c.r[v1].d[0] = c.r[v1].d[0] & 4096ull;
    c.budget -= 4;
    if (c.r[v1].d[0] != 0ull) {
        c.r[v0].d[0] = c.r[s2].d[0] & 65535ull;
        li(c, v1, reg(c, v0) << 2);
        c.r[a0].d[0] = c.r[s3].d[0];
        li(c, v0, ld32(reg(c, s4) + 20u));
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, s7, ld32(reg(c, v0)));
        c.budget -= 8;
        c.r[a1].d[0] = c.r[s0].d[0]; CALL(fn::sprite_strip_get_color_row_pointer_003196D0, 0x0013E000u);
        c.r[v1].d[0] = c.r[s7].d[0] << 32;
        c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
        c.budget -= 4;
        st32(reg(c, v0), reg(c, v1));
        YIELD_AT(0x0013DE78u);
    }
    li(c, v1, ld32(reg(c, s5)));
    c.r[v1].d[0] = c.r[v1].d[0] & 16ull;
    c.budget -= 4;
    if (c.r[v1].d[0] != 0ull) {
        c.r[v0].d[0] = c.r[s2].d[0] & 65535ull;
        li(c, v1, reg(c, v0) << 3);
        c.r[a0].d[0] = c.r[s3].d[0];
        li(c, v0, ld32(reg(c, s4) + 24u));
        c.r[a1].d[0] = c.r[s0].d[0];
        li(c, v0, reg(c, v0) + reg(c, v1));
        c.f[0] = ld32(reg(c, v0));
        c.f[1] = ld32(reg(c, v0) + 4u);
        st32(sp0 + 184u, c.f[0]);
        li(c, v0, sp0 + 188u);
        c.budget -= 12;
        st32(reg(c, v0), c.f[1]); CALL(fn::sprite_strip_get_uv_row_pointer_00319700, 0x0013E040u);
        c.r[v1].d[0] = ld64(sp0 + 184u);
        c.budget -= 3;
        st64(reg(c, v0), c.r[v1].d[0]);
        YIELD_AT(0x0013DE88u);
    }
    li(c, a0, ld32(reg(c, s4) + 12u));
    c.r[v1].d[0] = c.r[s2].d[0] & 65535ull;
    li(c, a1, reg(c, v1) << 4);
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.f[0] = reg(c, v1);
    li(c, v1, reg(c, a0) + reg(c, a1));
    c.f[1] = ld32(reg(c, v1) + 12u);
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
    c.budget -= 10;
    if ((c.fcr31 & kFpuCondition) == 0) {
        li(c, a0, ld32(reg(c, s5)));
        c.r[v1].sd[0] = sx(0x00100000u);
        c.r[v1].d[0] = c.r[a0].d[0] & c.r[v1].d[0];
        c.budget -= 5;
        if (c.r[v1].d[0] == 0ull) {
            c.r[a1].d[0] = c.r[s0].d[0];
            c.budget -= 3;
            c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::sprite_strip_get_quadword_row_pointer_00319760, 0x0013E05Cu);
            c.r[v1].sd[0] = sx(f32(1.0f));
            c.budget -= 3;
            st32(reg(c, v0) + 12u, reg(c, v1));
            YIELD_AT(0x0013DEC8u);
        } else {
            c.budget -= 1;
        }
        c.r[v1].sd[0] = i16(ld16(reg(c, s1) + 6u));
        c.r[v1].d[0] = c.r[v1].d[0] & 32767ull;
        c.r[v1].d[0] = c.r[v1].d[0] | 32768ull;
        st16(reg(c, s1) + 6u, u16(reg(c, v1)));
        c.budget -= 4;
    }
    li(c, v1, reg(c, s2) + 1u);
    c.r[s2].d[0] = c.r[v1].d[0] & 65535ull;
    c.r[v1].d[0] = ld16(reg(c, s4) + 2u);
    c.r[v1].d[0] = c.r[s2].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { YIELD_AT(0x0013DDA0u); goto L_0013DDA0; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, a0, ld32(reg(c, s5)));  if (t) { YIELD_AT(0x0013DD88u); goto L_0013DD88; } }
L_0013DEF8:;
    li(c, v0, ld32(reg(c, s4) + 12u));
    c.r[s7].d[0] = c.r[s0].d[0];
    li(c, v1, reg(c, s7) << 4);
    c.r[a0].d[0] = c.r[s3].d[0];
    c.r[a1].d[0] = c.r[s0].d[0];
    li(c, v0, reg(c, v0) + reg(c, v1));
    ld128(align16(reg(c, v0)), c.r[v0]);
    c.budget -= 9;
    st128(align16(sp0 + 160u), c.r[v0]); CALL(fn::sprite_strip_get_quadword_row_pointer_00319760, 0x0013DF1Cu);
    ld128(align16(sp0 + 160u), c.r[v1]);
    st128(align16(reg(c, v0)), c.r[v1]);
    li(c, v1, ld32(reg(c, s5)));
    c.r[v1].d[0] = c.r[v1].d[0] & 256ull;
    c.budget -= 6;
    if (c.r[v1].d[0] != 0ull) {
        li(c, v0, ld32(reg(c, s4) + 16u));
        li(c, v1, reg(c, s7) << 3);
        c.r[a0].d[0] = c.r[s3].d[0];
        c.r[a1].d[0] = c.r[s0].d[0];
        li(c, v0, reg(c, v0) + reg(c, v1));
        c.r[v0].d[0] = ld64(reg(c, v0));
        c.budget -= 8;
        st64(sp0 + 192u, c.r[v0].d[0]); CALL(fn::mesh_get_bank_pointer_at_12_00319730, 0x0013DF98u);
        c.r[v1].d[0] = ld64(sp0 + 192u);
        c.budget -= 3;
        st64(reg(c, v0), c.r[v1].d[0]);
        YIELD_AT(0x0013DF38u);
    } else {
        c.budget -= 1;
    }
    li(c, a0, ld32(reg(c, s5)));
    c.r[v1].sd[0] = sx(0x00010000u);
    c.r[v1].d[0] = c.r[a0].d[0] & c.r[v1].d[0];
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] == 0ull;  if (t) { YIELD_AT(0x0013DE68u); goto L_0013DE68; } }
    li(c, a0, ld32(reg(c, s4) + 28u));
    li(c, a1, reg(c, s7) << 2);
    c.r[v1].sd[0] = i16(ld16(reg(c, s1) + 6u));
    li(c, a0, reg(c, a0) + reg(c, a1));
    c.r[a0].d[0] = ld8(reg(c, a0));
    c.r[v1].d[0] = c.r[v1].d[0] & 32768ull;
    li(c, a0, reg(c, a0) << 2);
    c.r[a0].d[0] = c.r[a0].d[0] & 32767ull;
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    c.budget -= 11;
    { const bool t = 0ull == 0ull; st16(reg(c, s1) + 6u, u16(reg(c, v1)));  if (t) { YIELD_AT(0x0013DE68u); goto L_0013DE68; } }
L_0013E068:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::get_field_20_if_version_known_0013E740, 0x0013E070u);
    c.r[s3].d[0] = c.r[v0].d[0];
    c.r[s2].d[0] = 0ull;
    c.budget -= 2;
    for (;;) {
        c.r[s1].d[0] = c.r[s2].d[0] & 65535ull;
        li(c, v1, 255u);
        li(c, a0, reg(c, s4) + reg(c, s1));
        c.r[s0].d[0] = ld8(reg(c, a0) + 36u);
        c.budget -= 6;
        if (c.r[s0].d[0] != c.r[v1].d[0]) {
            li(c, v0, reg(c, s0) << 4);
            c.r[a0].d[0] = c.r[s3].d[0];
            li(c, v0, reg(c, v0) + reg(c, s0));
            li(c, v0, reg(c, v0) << 4);
            li(c, v0, reg(c, s8) + reg(c, v0));
            c.budget -= 7;
            li(c, a1, reg(c, v0) + 64u); CALL(fn::model_append_to_list_max_12_0032CE00, 0x0013E0ACu);
            li(c, v1, reg(c, s2) + 1u);
            li(c, a0, reg(c, s5) + reg(c, s1));
            c.r[s2].d[0] = c.r[v1].d[0] & 65535ull;
            c.r[v1].d[0] = c.r[s2].sd[0] < 12ll ? 1ull : 0ull;
            c.budget -= 6;
            { const bool t = c.r[v1].d[0] != 0ull; st8(reg(c, a0) + 8u, u8(reg(c, s0))); if (t) { YIELD_AT(0x0013E078u); continue; } }
            c.budget -= 2;
            YIELD_AT(0x0013DD98u);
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
            RETURN_FRAME(224);
        }
        break;
    }
    c.r[ra].d[0] = ld64(sp0 + 144u);
    c.budget -= 1;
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
    RETURN_FRAME(224);
}

// FUN_0013E100: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 32A000, 32A400, 32A750, 32AB90, 32AF40, 32B2D0, 32B770, 32BB80, 32BF70, 32C430, 32C840, 32D320, 32D500, 32D660, 32DEE0, 32E040, 32E240; 17 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool gfx_model_construct_render_program_objects_0013E100(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x20110000u);
    st64(sp0 + 64u, c.r[ra].d[0]);
    c.r[v1].d[0] = c.r[v1].d[0] | 257ull;
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a2].d[0];
    c.budget -= 12;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0]; c.r[s0].d[0] = c.r[a3].d[0];
        if (!t) {
            c.r[v1].sd[0] = sx(0x20010000u);
            c.r[v1].d[0] = c.r[v1].d[0] | 257ull;
            c.budget -= 4;
            if (c.r[a1].d[0] != c.r[v1].d[0]) {
                c.r[v1].sd[0] = sx(0x10000000u);
                c.r[v1].d[0] = c.r[v1].d[0] | 1ull;
                c.budget -= 4;
                if (c.r[a1].d[0] != c.r[v1].d[0]) {
                    c.r[v1].sd[0] = sx(0x01110000u);
                    c.r[v1].d[0] = c.r[v1].d[0] | 257ull;
                    c.budget -= 4;
                    if (c.r[a1].d[0] != c.r[v1].d[0]) {
                        c.r[v1].sd[0] = sx(0x01010000u);
                        c.r[v1].d[0] = c.r[v1].d[0] | 257ull;
                        c.budget -= 4;
                        if (c.r[a1].d[0] != c.r[v1].d[0]) {
                            c.r[a2].sd[0] = sx(0x00110000u);
                            c.r[v1].d[0] = c.r[a2].d[0] | 273ull;
                            c.budget -= 4;
                            if (c.r[a1].d[0] != c.r[v1].d[0]) {
                                c.r[a0].sd[0] = sx(0x00010000u);
                                c.r[v1].d[0] = c.r[a0].d[0] | 273ull;
                                c.budget -= 4;
                                if (c.r[a1].d[0] != c.r[v1].d[0]) {
                                    c.r[v1].d[0] = c.r[a2].d[0] | 4113ull;
                                    c.budget -= 3;
                                    if (c.r[a1].d[0] != c.r[v1].d[0]) {
                                        c.r[v1].d[0] = c.r[a0].d[0] | 4113ull;
                                        c.budget -= 3;
                                        if (c.r[a1].d[0] != c.r[v1].d[0]) {
                                            li(c, v1, 4113u);
                                            c.budget -= 3;
                                            if (c.r[a1].d[0] != c.r[v1].d[0]) {
                                                li(c, v1, 273u);
                                                c.budget -= 3;
                                                if (c.r[a1].d[0] != c.r[v1].d[0]) {
                                                    c.r[v1].d[0] = c.r[a2].d[0] | 4097ull;
                                                    c.budget -= 3;
                                                    if (c.r[a1].d[0] != c.r[v1].d[0]) {
                                                        c.r[v1].d[0] = c.r[a0].d[0] | 4097ull;
                                                        c.budget -= 3;
                                                        if (c.r[a1].d[0] != c.r[v1].d[0]) {
                                                            li(c, v1, 4097u);
                                                            c.budget -= 3;
                                                            if (c.r[a1].d[0] != c.r[v1].d[0]) {
                                                                c.r[v1].d[0] = c.r[a2].d[0] | 1ull;
                                                                c.budget -= 3;
                                                                if (c.r[a1].d[0] != c.r[v1].d[0]) {
                                                                    c.r[v1].d[0] = c.r[a0].d[0] | 1ull;
                                                                    c.budget -= 3;
                                                                    if (c.r[a1].d[0] != c.r[v1].d[0]) {
                                                                        li(c, v1, 1u);
                                                                        c.budget -= 3;
                                                                        if (c.r[a1].d[0] != c.r[v1].d[0]) {
                                                                            c.budget -= 2;
                                                                            c.r[ra].d[0] = ld64(sp0 + 64u);
                                                                            ld128(align16(sp0 + 48u), c.r[s3]);
                                                                            ld128(align16(sp0 + 32u), c.r[s2]);
                                                                            ld128(align16(sp0 + 16u), c.r[s1]);
                                                                            ld128(align16(sp0), c.r[s0]);
                                                                            c.budget -= 6;
                                                                            RETURN_FRAME(80);
                                                                        }
                                                                        c.budget -= 2;
                                                                        li(c, a0, 160u); CALL(fn::operator_new_00100590, 0x0013E218u);
                                                                        c.budget -= 2;
                                                                        { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
                                                                            if (!t) {
                                                                                c.r[a1].d[0] = c.r[s1].d[0];
                                                                                c.budget -= 3;
                                                                                c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::construct_0032A400, 0x0013E22Cu);
                                                                            }
                                                                        }
                                                                        st32(reg(c, s2) + 20u, reg(c, s3));
                                                                        li(c, a0, ld32(reg(c, s2) + 20u));
                                                                        li(c, t9, ld32(reg(c, a0)));
                                                                        li(c, t9, ld32(reg(c, t9) + 12u));
                                                                        c.budget -= 6;
                                                                        c.r[a1].d[0] = c.r[s0].d[0]; VCALL(0x0013E244u);
                                                                        c.budget -= 2;
                                                                    } else {
                                                                        c.budget -= 2;
                                                                        li(c, a0, 224u); CALL(fn::operator_new_00100590, 0x0013E254u);
                                                                        c.budget -= 2;
                                                                        { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
                                                                            if (!t) {
                                                                                c.r[a1].d[0] = c.r[s1].d[0];
                                                                                c.budget -= 3;
                                                                                c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::construct_0032A750, 0x0013E268u);
                                                                            }
                                                                        }
                                                                        st32(reg(c, s2) + 20u, reg(c, s3));
                                                                        li(c, a0, ld32(reg(c, s2) + 20u));
                                                                        li(c, t9, ld32(reg(c, a0)));
                                                                        li(c, t9, ld32(reg(c, t9) + 12u));
                                                                        c.budget -= 6;
                                                                        c.r[a1].d[0] = c.r[s0].d[0]; VCALL(0x0013E280u);
                                                                        c.budget -= 2;
                                                                    }
                                                                } else {
                                                                    c.budget -= 2;
                                                                    li(c, a0, 224u); CALL(fn::operator_new_00100590, 0x0013E290u);
                                                                    c.budget -= 2;
                                                                    { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
                                                                        if (!t) {
                                                                            c.r[a1].d[0] = c.r[s1].d[0];
                                                                            c.budget -= 3;
                                                                            c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::construct_0032A000, 0x0013E2A4u);
                                                                        }
                                                                    }
                                                                    st32(reg(c, s2) + 20u, reg(c, s3));
                                                                    li(c, a0, ld32(reg(c, s2) + 20u));
                                                                    li(c, t9, ld32(reg(c, a0)));
                                                                    li(c, t9, ld32(reg(c, t9) + 12u));
                                                                    c.budget -= 6;
                                                                    c.r[a1].d[0] = c.r[s0].d[0]; VCALL(0x0013E2BCu);
                                                                    c.budget -= 2;
                                                                }
                                                            } else {
                                                                c.budget -= 2;
                                                                li(c, a0, 160u); CALL(fn::operator_new_00100590, 0x0013E2CCu);
                                                                c.budget -= 2;
                                                                { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
                                                                    if (!t) {
                                                                        c.r[a1].d[0] = c.r[s1].d[0];
                                                                        c.budget -= 3;
                                                                        c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::construct_0032AB90, 0x0013E2E0u);
                                                                    }
                                                                }
                                                                st32(reg(c, s2) + 20u, reg(c, s3));
                                                                li(c, a0, ld32(reg(c, s2) + 20u));
                                                                li(c, t9, ld32(reg(c, a0)));
                                                                li(c, t9, ld32(reg(c, t9) + 12u));
                                                                c.budget -= 6;
                                                                c.r[a1].d[0] = c.r[s0].d[0]; VCALL(0x0013E2F8u);
                                                                c.budget -= 2;
                                                            }
                                                        } else {
                                                            c.budget -= 2;
                                                            li(c, a0, 224u); CALL(fn::operator_new_00100590, 0x0013E308u);
                                                            c.budget -= 2;
                                                            { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
                                                                if (!t) {
                                                                    c.r[a1].d[0] = c.r[s1].d[0];
                                                                    c.budget -= 3;
                                                                    c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::construct_0032AF40, 0x0013E31Cu);
                                                                }
                                                            }
                                                            st32(reg(c, s2) + 20u, reg(c, s3));
                                                            li(c, a0, ld32(reg(c, s2) + 20u));
                                                            li(c, t9, ld32(reg(c, a0)));
                                                            li(c, t9, ld32(reg(c, t9) + 12u));
                                                            c.budget -= 6;
                                                            c.r[a1].d[0] = c.r[s0].d[0]; VCALL(0x0013E334u);
                                                            c.budget -= 2;
                                                        }
                                                    } else {
                                                        c.budget -= 2;
                                                        li(c, a0, 224u); CALL(fn::operator_new_00100590, 0x0013E344u);
                                                        c.budget -= 2;
                                                        { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
                                                            if (!t) {
                                                                c.r[a1].d[0] = c.r[s1].d[0];
                                                                c.budget -= 3;
                                                                c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::construct_0032B2D0, 0x0013E358u);
                                                            }
                                                        }
                                                        st32(reg(c, s2) + 20u, reg(c, s3));
                                                        li(c, a0, ld32(reg(c, s2) + 20u));
                                                        li(c, t9, ld32(reg(c, a0)));
                                                        li(c, t9, ld32(reg(c, t9) + 12u));
                                                        c.budget -= 6;
                                                        c.r[a1].d[0] = c.r[s0].d[0]; VCALL(0x0013E370u);
                                                        c.budget -= 2;
                                                    }
                                                } else {
                                                    c.budget -= 2;
                                                    li(c, a0, 160u); CALL(fn::operator_new_00100590, 0x0013E380u);
                                                    c.budget -= 2;
                                                    { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
                                                        if (!t) {
                                                            c.r[a1].d[0] = c.r[s1].d[0];
                                                            c.budget -= 3;
                                                            c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::construct_0032C430, 0x0013E394u);
                                                        }
                                                    }
                                                    st32(reg(c, s2) + 20u, reg(c, s3));
                                                    li(c, a0, ld32(reg(c, s2) + 20u));
                                                    li(c, t9, ld32(reg(c, a0)));
                                                    li(c, t9, ld32(reg(c, t9) + 12u));
                                                    c.budget -= 6;
                                                    c.r[a1].d[0] = c.r[s0].d[0]; VCALL(0x0013E3ACu);
                                                    c.budget -= 2;
                                                }
                                            } else {
                                                c.budget -= 2;
                                                li(c, a0, 160u); CALL(fn::operator_new_00100590, 0x0013E3BCu);
                                                c.budget -= 2;
                                                { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
                                                    if (!t) {
                                                        c.r[a1].d[0] = c.r[s1].d[0];
                                                        c.budget -= 3;
                                                        c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::construct_0032B770, 0x0013E3D0u);
                                                    }
                                                }
                                                st32(reg(c, s2) + 20u, reg(c, s3));
                                                li(c, a0, ld32(reg(c, s2) + 20u));
                                                li(c, t9, ld32(reg(c, a0)));
                                                li(c, t9, ld32(reg(c, t9) + 12u));
                                                c.budget -= 6;
                                                c.r[a1].d[0] = c.r[s0].d[0]; VCALL(0x0013E3E8u);
                                                c.budget -= 2;
                                            }
                                        } else {
                                            c.budget -= 2;
                                            li(c, a0, 224u); CALL(fn::operator_new_00100590, 0x0013E3F8u);
                                            c.budget -= 2;
                                            { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
                                                if (!t) {
                                                    c.r[a1].d[0] = c.r[s1].d[0];
                                                    c.budget -= 3;
                                                    c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::construct_0032BB80, 0x0013E40Cu);
                                                }
                                            }
                                            st32(reg(c, s2) + 20u, reg(c, s3));
                                            li(c, a0, ld32(reg(c, s2) + 20u));
                                            li(c, t9, ld32(reg(c, a0)));
                                            li(c, t9, ld32(reg(c, t9) + 12u));
                                            c.budget -= 6;
                                            c.r[a1].d[0] = c.r[s0].d[0]; VCALL(0x0013E424u);
                                            c.budget -= 2;
                                        }
                                    } else {
                                        c.budget -= 2;
                                        li(c, a0, 224u); CALL(fn::operator_new_00100590, 0x0013E434u);
                                        c.budget -= 2;
                                        { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
                                            if (!t) {
                                                c.r[a1].d[0] = c.r[s1].d[0];
                                                c.budget -= 3;
                                                c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::construct_0032BF70, 0x0013E448u);
                                            }
                                        }
                                        st32(reg(c, s2) + 20u, reg(c, s3));
                                        li(c, a0, ld32(reg(c, s2) + 20u));
                                        li(c, t9, ld32(reg(c, a0)));
                                        li(c, t9, ld32(reg(c, t9) + 12u));
                                        c.budget -= 6;
                                        c.r[a1].d[0] = c.r[s0].d[0]; VCALL(0x0013E460u);
                                        c.budget -= 2;
                                    }
                                } else {
                                    c.budget -= 2;
                                    li(c, a0, 224u); CALL(fn::operator_new_00100590, 0x0013E470u);
                                    c.budget -= 2;
                                    { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
                                        if (!t) {
                                            c.r[a1].d[0] = c.r[s1].d[0];
                                            c.budget -= 3;
                                            c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::construct_0032C840, 0x0013E484u);
                                        }
                                    }
                                    st32(reg(c, s2) + 20u, reg(c, s3));
                                    li(c, a0, ld32(reg(c, s2) + 20u));
                                    li(c, t9, ld32(reg(c, a0)));
                                    li(c, t9, ld32(reg(c, t9) + 12u));
                                    c.budget -= 6;
                                    c.r[a1].d[0] = c.r[s0].d[0]; VCALL(0x0013E49Cu);
                                    c.budget -= 2;
                                }
                            } else {
                                c.budget -= 2;
                                li(c, a0, 224u); CALL(fn::operator_new_00100590, 0x0013E4ACu);
                                c.budget -= 2;
                                { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
                                    if (!t) {
                                        c.r[a1].d[0] = c.r[s1].d[0];
                                        c.budget -= 3;
                                        c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::construct_0032E240, 0x0013E4C0u);
                                    }
                                }
                                st32(reg(c, s2) + 20u, reg(c, s3));
                                li(c, a0, ld32(reg(c, s2) + 20u));
                                li(c, t9, ld32(reg(c, a0)));
                                li(c, t9, ld32(reg(c, t9) + 12u));
                                c.budget -= 6;
                                c.r[a1].d[0] = c.r[s0].d[0]; VCALL(0x0013E4D8u);
                                c.budget -= 2;
                            }
                        } else {
                            c.budget -= 2;
                            li(c, a0, 224u); CALL(fn::operator_new_00100590, 0x0013E4E8u);
                            c.budget -= 2;
                            { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
                                if (!t) {
                                    c.r[a1].d[0] = c.r[s1].d[0];
                                    c.budget -= 3;
                                    c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::construct_0032D500, 0x0013E4FCu);
                                }
                            }
                            st32(reg(c, s2) + 20u, reg(c, s3));
                            li(c, a0, ld32(reg(c, s2) + 20u));
                            li(c, t9, ld32(reg(c, a0)));
                            li(c, t9, ld32(reg(c, t9) + 12u));
                            c.budget -= 6;
                            c.r[a1].d[0] = c.r[s0].d[0]; VCALL(0x0013E514u);
                            c.budget -= 2;
                        }
                    } else {
                        c.budget -= 2;
                        li(c, a0, 224u); CALL(fn::operator_new_00100590, 0x0013E524u);
                        c.budget -= 2;
                        { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
                            if (!t) {
                                c.r[a1].d[0] = c.r[s1].d[0];
                                c.budget -= 3;
                                c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::construct_0032D660, 0x0013E538u);
                            }
                        }
                        st32(reg(c, s2) + 20u, reg(c, s3));
                        li(c, a0, ld32(reg(c, s2) + 20u));
                        li(c, t9, ld32(reg(c, a0)));
                        li(c, t9, ld32(reg(c, t9) + 12u));
                        c.budget -= 6;
                        c.r[a1].d[0] = c.r[s0].d[0]; VCALL(0x0013E550u);
                        c.budget -= 2;
                    }
                } else {
                    c.budget -= 2;
                    li(c, a0, 160u); CALL(fn::operator_new_00100590, 0x0013E560u);
                    c.budget -= 2;
                    { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
                        if (!t) {
                            c.r[a1].d[0] = c.r[s1].d[0];
                            c.budget -= 3;
                            c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::gfx_render_program_construct_with_count_0032D320, 0x0013E574u);
                        }
                    }
                    st32(reg(c, s2) + 20u, reg(c, s3));
                    li(c, a0, ld32(reg(c, s2) + 20u));
                    li(c, t9, ld32(reg(c, a0)));
                    li(c, t9, ld32(reg(c, t9) + 12u));
                    c.budget -= 6;
                    c.r[a1].d[0] = c.r[s0].d[0]; VCALL(0x0013E58Cu);
                    c.budget -= 2;
                }
            } else {
                c.budget -= 2;
                li(c, a0, 224u); CALL(fn::operator_new_00100590, 0x0013E59Cu);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
                    if (!t) {
                        c.r[a1].d[0] = c.r[s1].d[0];
                        c.budget -= 3;
                        c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::construct_0032DEE0, 0x0013E5B0u);
                    }
                }
                st32(reg(c, s2) + 20u, reg(c, s3));
                li(c, a0, ld32(reg(c, s2) + 20u));
                li(c, t9, ld32(reg(c, a0)));
                li(c, t9, ld32(reg(c, t9) + 12u));
                c.budget -= 6;
                c.r[a1].d[0] = c.r[s0].d[0]; VCALL(0x0013E5C8u);
                c.budget -= 2;
            }
        } else {
            c.budget -= 2;
            li(c, a0, 224u); CALL(fn::operator_new_00100590, 0x0013E5D8u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
                if (!t) {
                    c.r[a1].d[0] = c.r[s1].d[0];
                    c.budget -= 3;
                    c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::construct_0032E040, 0x0013E5ECu);
                }
            }
            st32(reg(c, s2) + 20u, reg(c, s3));
            li(c, a0, ld32(reg(c, s2) + 20u));
            li(c, t9, ld32(reg(c, a0)));
            li(c, t9, ld32(reg(c, t9) + 12u));
            c.budget -= 6;
            c.r[a1].d[0] = c.r[s0].d[0]; VCALL(0x0013E604u);
        }
    }
    c.r[ra].d[0] = ld64(sp0 + 64u);
    c.budget -= 1;
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(80);
}

// FUN_0013E860: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool get_object_20_if_type_code_known_0013E860(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    li(c, v1, ld32(reg(c, a0)));
    c.r[a1].sd[0] = sx(0x20110000u);
    c.r[a1].d[0] = c.r[a1].d[0] | 257ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] == c.r[a1].d[0]; c.r[v0].d[0] = 0ull;
        if (!t) {
            c.r[a1].sd[0] = sx(0x20010000u);
            c.r[a1].d[0] = c.r[a1].d[0] | 257ull;
            c.budget -= 4;
            if (c.r[v1].d[0] != c.r[a1].d[0]) {
                c.r[a1].sd[0] = sx(0x10000000u);
                c.r[a1].d[0] = c.r[a1].d[0] | 1ull;
                c.budget -= 4;
                if (c.r[v1].d[0] != c.r[a1].d[0]) {
                    c.r[a1].sd[0] = sx(0x01110000u);
                    c.r[a1].d[0] = c.r[a1].d[0] | 257ull;
                    c.budget -= 4;
                    if (c.r[v1].d[0] != c.r[a1].d[0]) {
                        c.r[a1].sd[0] = sx(0x01010000u);
                        c.r[a1].d[0] = c.r[a1].d[0] | 257ull;
                        c.budget -= 4;
                        if (c.r[v1].d[0] != c.r[a1].d[0]) {
                            c.r[a3].sd[0] = sx(0x00110000u);
                            c.r[a1].d[0] = c.r[a3].d[0] | 273ull;
                            c.budget -= 4;
                            if (c.r[v1].d[0] != c.r[a1].d[0]) {
                                c.r[a1].d[0] = c.r[a3].d[0] | 4113ull;
                                c.budget -= 3;
                                if (c.r[v1].d[0] != c.r[a1].d[0]) {
                                    c.r[a2].sd[0] = sx(0x00010000u);
                                    c.r[a1].d[0] = c.r[a2].d[0] | 4113ull;
                                    c.budget -= 4;
                                    if (c.r[v1].d[0] != c.r[a1].d[0]) {
                                        c.r[a1].d[0] = c.r[a2].d[0] | 273ull;
                                        c.budget -= 3;
                                        if (c.r[v1].d[0] != c.r[a1].d[0]) {
                                            li(c, a1, 4113u);
                                            c.budget -= 3;
                                            if (c.r[v1].d[0] != c.r[a1].d[0]) {
                                                li(c, a1, 273u);
                                                c.budget -= 3;
                                                if (c.r[v1].d[0] != c.r[a1].d[0]) {
                                                    c.r[a1].d[0] = c.r[a3].d[0] | 4097ull;
                                                    c.budget -= 3;
                                                    if (c.r[v1].d[0] != c.r[a1].d[0]) {
                                                        c.r[a1].d[0] = c.r[a2].d[0] | 4097ull;
                                                        c.budget -= 3;
                                                        if (c.r[v1].d[0] != c.r[a1].d[0]) {
                                                            li(c, a1, 4097u);
                                                            c.budget -= 3;
                                                            if (c.r[v1].d[0] != c.r[a1].d[0]) {
                                                                c.r[a1].d[0] = c.r[a3].d[0] | 1ull;
                                                                c.budget -= 3;
                                                                if (c.r[v1].d[0] != c.r[a1].d[0]) {
                                                                    c.r[a1].d[0] = c.r[a2].d[0] | 1ull;
                                                                    c.budget -= 3;
                                                                    if (c.r[v1].d[0] != c.r[a1].d[0]) {
                                                                        li(c, a1, 1u);
                                                                        c.budget -= 3;
                                                                        if (c.r[v1].d[0] != c.r[a1].d[0]) {
                                                                            c.budget -= 2;
                                                                        } else {
                                                                            c.budget -= 2;
                                                                            li(c, v0, ld32(reg(c, a0) + 20u));
                                                                        }
                                                                    } else {
                                                                        c.budget -= 2;
                                                                        li(c, v0, ld32(reg(c, a0) + 20u));
                                                                    }
                                                                } else {
                                                                    c.budget -= 2;
                                                                    li(c, v0, ld32(reg(c, a0) + 20u));
                                                                }
                                                            } else {
                                                                c.budget -= 2;
                                                                li(c, v0, ld32(reg(c, a0) + 20u));
                                                            }
                                                        } else {
                                                            c.budget -= 2;
                                                            li(c, v0, ld32(reg(c, a0) + 20u));
                                                        }
                                                    } else {
                                                        c.budget -= 2;
                                                        li(c, v0, ld32(reg(c, a0) + 20u));
                                                    }
                                                } else {
                                                    c.budget -= 2;
                                                    li(c, v0, ld32(reg(c, a0) + 20u));
                                                }
                                            } else {
                                                c.budget -= 2;
                                                li(c, v0, ld32(reg(c, a0) + 20u));
                                            }
                                        } else {
                                            c.budget -= 2;
                                            li(c, v0, ld32(reg(c, a0) + 20u));
                                        }
                                    } else {
                                        c.budget -= 2;
                                        li(c, v0, ld32(reg(c, a0) + 20u));
                                    }
                                } else {
                                    c.budget -= 2;
                                    li(c, v0, ld32(reg(c, a0) + 20u));
                                }
                            } else {
                                c.budget -= 2;
                                li(c, v0, ld32(reg(c, a0) + 20u));
                            }
                        } else {
                            c.budget -= 2;
                            li(c, v0, ld32(reg(c, a0) + 20u));
                        }
                    } else {
                        c.budget -= 2;
                        li(c, v0, ld32(reg(c, a0) + 20u));
                    }
                } else {
                    c.budget -= 2;
                    li(c, v0, ld32(reg(c, a0) + 20u));
                }
            } else {
                c.budget -= 2;
                li(c, v0, ld32(reg(c, a0) + 20u));
            }
        } else {
            li(c, v0, ld32(reg(c, a0) + 20u));
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    { const std::uint32_t to = reg(c, ra);  c.pc = to; return true; }
}

// FUN_0013EAD0: arma un campo de banderas (12 | 16 si (*a0 & 0x11000010) | 64 si a2 != 0) y llama a gfx_model_construct_render_program_objects_0013E100(a0, a1, u16 de
// a1 + 2, banderas), gfx_model_draw_parts_to_packet_0013DD30(a0, a1, a3, t0) y get_object_20_if_type_code_known_0013E860(a0), y despues a un metodo virtual del resultado con
// a1 = u16 de a1 + 2. Evidencia: traduccion. Confianza: baja.
bool object_dispatch_with_flags(Cpu &c, std::uint32_t depth) {
    enter(c, 80, 64);
    c.r[v0].sd[0] = i32(0x11000000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 16ull;
    save(c, s3, 48);
    move(c, s3, a0);
    save(c, s2, 32);
    move(c, s2, a1);
    save(c, s1, 16);
    move(c, s1, a3);
    save(c, s0, 0);
    li(c, a1, ld32(reg(c, a0)));
    move(c, s0, t0);
    c.r[v0].d[0] = c.r[a1].d[0] & c.r[v0].d[0];
    c.budget -= 16;
    li(c, a3, 12u);
    if (c.r[v0].d[0] != 0ull) {
        c.r[a3].d[0] = c.r[a3].d[0] | 16ull;
        c.budget -= 1;
    }
    c.budget -= 2;
    if (c.r[a2].d[0] != 0ull) {
        c.r[a3].d[0] = c.r[a3].d[0] | 64ull;
        c.budget -= 1;
    }
    c.r[a2].d[0] = ld16(reg(c, s2) + 2u);
    c.budget -= 3;
    move(c, a0, s3);
    CALL(fn::gfx_model_construct_render_program_objects_0013E100, 0x0013EB2Cu);
    move(c, a2, s1);
    move(c, a3, s0);
    move(c, a0, s3);
    c.budget -= 5;
    move(c, a1, s2);
    CALL(fn::gfx_model_draw_parts_to_packet_0013DD30, 0x0013EB40u);
    c.budget -= 2;
    move(c, a0, s3);
    CALL(fn::get_object_20_if_type_code_known_0013E860, 0x0013EB48u);
    li(c, t9, ld32(reg(c, v0)));
    c.r[a1].d[0] = ld16(reg(c, s2) + 2u);
    li(c, t9, ld32(reg(c, t9) + 28u));
    c.budget -= 5;
    move(c, a0, v0);
    if (!jalv(c, 0x0013EB5Cu, depth)) return true;
    restore_ra(c, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 7;
    return leave(c, 80);
}

// FUN_0013F7F0: toma el puntero p = *(a0+160). Si p != 0 usa el bloque de 64 bytes en p + 64. Si p == 0 hace antes la inicializacion
// unica (set_matrix_from_sixteen_floats_00322D30 con 8 palabras de la pila y byte gp-29164, como object_init_once_and_store), llama mat4_set_identity_00322CE0(sp+128) y
// copia a sp+128 el bloque global de 64 bytes en 0x410000 - 30736 (su contenido no se leyo) y usa ese. En ambos casos llama
// mat4_set_identity_00322CE0(sp+192), copia en sp+192 los 64 bytes elegidos y llama a la funcion indirecta *(*(a0+144)+16) con (a0, sp+192, a1).
// Evidencia: traduccion. Confianza: baja.
bool object_apply_mat4_via_virtual(Cpu &c, std::uint32_t depth) {
    enter(c, 256, 112);
    save(c, s2, 96);
    save(c, s1, 80);
    move(c, s2, a0);
    save(c, s0, 64);
    const std::uint32_t t = reg(c, sp);
    li(c, v0, ld32(reg(c, a0) + 160u));
    c.budget -= 9;
    const bool has_ptr = c.r[v0].d[0] != 0ull;
    move(c, s1, a1);
    if (has_ptr) {
        li(c, s0, reg(c, v0) + 64u);
        c.budget -= 1;
    } else {
        c.r[v0].sd[0] = i8(ld8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada));
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            st32(t, 0u);
            c.f[13] = 0u;
            li(c, v0, f32(1.0f));
            st32(t + 8u, 0u);
            st32(t + 16u, reg(c, v0));
            c.f[12] = reg(c, v0);
            st32(t + 24u, 0u);
            li(c, a0, 0x00410000u);
            st32(t + 32u, 0u);
            li(c, a0, reg(c, a0) - 30736u);  // dato matriz_identidad_cacheada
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
            CALL(fn::set_matrix_from_sixteen_floats_00322D30, 0x0013F8BCu);
            li(c, v0, 1u);
            st8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada, u8(reg(c, v0)));
            c.budget -= 2;
        }
        c.budget -= 2;
        li(c, a0, t + 128u);
        CALL(fn::mat4_set_identity_00322CE0, 0x0013F8CCu);
        li(c, v0, 0x00410000u);
        li(c, s0, t + 128u);
        li(c, v0, reg(c, v0) - 30736u);  // dato matriz_identidad_cacheada
        ld128(align16(reg(c, v0)), c.r[a1]);
        ld128(align16(reg(c, v0) + 16u), c.r[a0]);
        ld128(align16(reg(c, v0) + 32u), c.r[v1]);
        st128(align16(reg(c, s0)), c.r[a1]);
        st128(align16(reg(c, s0) + 16u), c.r[a0]);
        ld128(align16(reg(c, v0) + 48u), c.r[v0]);
        st128(align16(reg(c, s0) + 32u), c.r[v1]);
        c.budget -= 12;
        st128(align16(reg(c, s0) + 48u), c.r[v0]);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0013F818u | kUnwind;
            return true;
        }
    }
    c.budget -= 2;
    li(c, a0, t + 192u);
    CALL(fn::mat4_set_identity_00322CE0, 0x0013F820u);
    ld128(align16(reg(c, s0)), c.r[v0]);
    li(c, a1, t + 192u);
    move(c, a2, s1);
    st128(align16(reg(c, a1)), c.r[v0]);
    ld128(align16(reg(c, s0) + 16u), c.r[v0]);
    st128(align16(reg(c, a1) + 16u), c.r[v0]);
    ld128(align16(reg(c, s0) + 32u), c.r[v0]);
    st128(align16(reg(c, a1) + 32u), c.r[v0]);
    ld128(align16(reg(c, s0) + 48u), c.r[v0]);
    st128(align16(reg(c, a1) + 48u), c.r[v0]);
    li(c, t9, ld32(reg(c, s2) + 144u));
    li(c, t9, ld32(reg(c, t9) + 16u));
    c.budget -= 14;
    move(c, a0, s2);
    if (!jalv(c, 0x0013F858u, depth)) return true;
    c.budget -= 2;
    restore_ra(c, 112);
    restore(c, s2, 96);
    restore(c, s1, 80);
    restore(c, s0, 64);
    c.budget -= 5;
    return leave(c, 256);
}

// FUN_0013F910: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 13F9F0, 322CE0, 322D30. Evidencia: traduccion. Confianza: baja.
bool node_compute_inverse_matrix_208_through_parents_0013F910(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 176u); sp0 = reg(c, sp);
    st64(sp0 + 96u, c.r[ra].d[0]);
    st128(align16(sp0 + 80u), c.r[s1]);
    st128(align16(sp0 + 64u), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    c.r[v0].sd[0] = i8(ld8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada));
    c.budget -= 8;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[a1].d[0];
        if (t) {
            st32(sp0, 0u);
            c.f[13] = 0u;
            c.r[v0].sd[0] = sx(f32(1.0f));
            st32(sp0 + 8u, 0u);
            st32(sp0 + 16u, reg(c, v0));
            c.f[12] = reg(c, v0);
            st32(sp0 + 24u, 0u);
            c.r[a0].sd[0] = sx(0x00410000u);
            st32(sp0 + 32u, 0u);
            li(c, a0, reg(c, a0) - 30736u);
            st32(sp0 + 40u, 0u);
            c.f[14] = c.f[13];
            st32(sp0 + 48u, 0u);
            c.f[15] = c.f[13];
            c.f[16] = c.f[13];
            st32(sp0 + 56u, reg(c, v0));
            c.f[17] = c.f[12];
            c.f[18] = c.f[13];
            c.budget -= 20;
            c.f[19] = c.f[13]; CALL(fn::set_matrix_from_sixteen_floats_00322D30, 0x0013F9C8u);
            li(c, v0, 1u);
            c.budget -= 3;
            st8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada, u8(reg(c, v0)));
            YIELD_AT(0x0013F930u);
        }
    }
    c.budget -= 2;
    li(c, a0, sp0 + 112u); CALL(fn::mat4_set_identity_00322CE0, 0x0013F938u);
    c.r[v0].sd[0] = sx(0x00410000u);
    li(c, a2, sp0 + 112u);
    li(c, v0, reg(c, v0) - 30736u);
    c.r[a0].d[0] = c.r[s1].d[0];
    ld128(align16(reg(c, v0)), c.r[t0]);
    c.r[a1].d[0] = c.r[s0].d[0];
    ld128(align16(reg(c, v0) + 16u), c.r[a3]);
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, a2)), c.r[t0]);
    st128(align16(reg(c, a2) + 16u), c.r[a3]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, a2) + 32u), c.r[v1]);
    c.budget -= 14;
    st128(align16(reg(c, a2) + 48u), c.r[v0]); CALL(fn::node_accumulate_inverse_matrix_208_up_parents_0013F9F0, 0x0013F970u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 96u);
    ld128(align16(sp0 + 80u), c.r[s1]);
    ld128(align16(sp0 + 64u), c.r[s0]);
    c.budget -= 4;
    RETURN_FRAME(176);
}

// FUN_0013F9F0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 13F9F0, 3225F0, 322740, 322CE0. Evidencia: traduccion. Confianza: baja.
bool node_accumulate_inverse_matrix_208_up_parents_0013F9F0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 400u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0];
    c.r[s1].d[0] = c.r[a2].d[0];
    li(c, a0, sp0 + 80u);
    c.budget -= 11;
    st128(align16(sp0), c.r[s0]); CALL(fn::mat4_set_identity_00322CE0, 0x0013FA1Cu);
    ld128(align16(reg(c, s2) + 208u), c.r[a2]);
    li(c, a0, sp0 + 80u);
    ld128(align16(reg(c, s2) + 224u), c.r[a1]);
    ld128(align16(reg(c, s2) + 240u), c.r[v1]);
    ld128(align16(reg(c, s2) + 256u), c.r[v0]);
    st128(align16(reg(c, a0)), c.r[a2]);
    st128(align16(reg(c, a0) + 16u), c.r[a1]);
    st128(align16(reg(c, a0) + 32u), c.r[v1]);
    c.budget -= 10;
    st128(align16(reg(c, a0) + 48u), c.r[v0]); CALL(fn::mat4_invert_rigid_003225F0, 0x0013FA44u);
    c.r[s0].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 272u); CALL(fn::mat4_set_identity_00322CE0, 0x0013FA50u);
    ld128(align16(reg(c, s0)), c.r[v0]);
    li(c, a1, sp0 + 272u);
    c.r[a2].d[0] = c.r[s1].d[0];
    li(c, a0, sp0 + 144u);
    st128(align16(reg(c, a1)), c.r[v0]);
    ld128(align16(reg(c, s0) + matriz_rigida::fila_segunda), c.r[v0]);
    st128(align16(reg(c, a1) + 16u), c.r[v0]);
    ld128(align16(reg(c, s0) + matriz_rigida::fila_tercera), c.r[v0]);
    st128(align16(reg(c, a1) + 32u), c.r[v0]);
    ld128(align16(reg(c, s0) + matriz_rigida::fila_traslacion), c.r[v0]);
    c.budget -= 12;
    st128(align16(reg(c, a1) + 48u), c.r[v0]); CALL(fn::mat4_multiply_00322740, 0x0013FA80u);
    c.budget -= 2;
    li(c, a0, sp0 + 336u); CALL(fn::mat4_set_identity_00322CE0, 0x0013FA88u);
    li(c, v0, sp0 + 144u);
    li(c, a1, ld32(reg(c, s2) + 160u));
    ld128(align16(reg(c, v0)), c.r[a2]);
    li(c, s0, sp0 + 336u);
    ld128(align16(reg(c, v0) + 16u), c.r[a0]);
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, s0)), c.r[a2]);
    st128(align16(reg(c, s0) + 16u), c.r[a0]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, s0) + 32u), c.r[v1]);
    c.budget -= 12;
    { const bool t = c.r[a1].d[0] != 0ull; st128(align16(reg(c, s0) + 48u), c.r[v0]);
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s3].d[0];
        } else {
            c.r[a2].d[0] = c.r[s0].d[0];
            c.budget -= 3;
            li(c, a0, sp0 + 208u); CALL(fn::node_accumulate_inverse_matrix_208_up_parents_0013F9F0, 0x0013FACCu);
            li(c, s0, sp0 + 208u);
            c.r[a0].d[0] = c.r[s3].d[0];
            c.budget -= 2;
        }
    }
    c.budget -= 2;
    CALL(fn::mat4_set_identity_00322CE0, 0x0013FADCu);
    ld128(align16(reg(c, s0)), c.r[v1]);
    st128(align16(reg(c, s3)), c.r[v1]);
    ld128(align16(reg(c, s0) + 16u), c.r[v1]);
    st128(align16(reg(c, s3) + matriz_de_nodo::eje_y), c.r[v1]);
    ld128(align16(reg(c, s0) + 32u), c.r[v1]);
    st128(align16(reg(c, s3) + matriz_de_nodo::eje_z), c.r[v1]);
    ld128(align16(reg(c, s0) + 48u), c.r[v1]);
    st128(align16(reg(c, s3) + matriz_de_nodo::traslacion), c.r[v1]);
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 15;
    RETURN_FRAME(400);
}

// FUN_0013FB20: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 13FC00, 322CE0, 322D30. Evidencia: traduccion. Confianza: baja.
bool node_compute_inverse_matrix_through_parents_0013FB20(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 176u); sp0 = reg(c, sp);
    st64(sp0 + 96u, c.r[ra].d[0]);
    st128(align16(sp0 + 80u), c.r[s1]);
    st128(align16(sp0 + 64u), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    c.r[v0].sd[0] = i8(ld8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada));
    c.budget -= 8;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[a1].d[0];
        if (t) {
            st32(sp0, 0u);
            c.f[13] = 0u;
            c.r[v0].sd[0] = sx(f32(1.0f));
            st32(sp0 + 8u, 0u);
            st32(sp0 + 16u, reg(c, v0));
            c.f[12] = reg(c, v0);
            st32(sp0 + 24u, 0u);
            c.r[a0].sd[0] = sx(0x00410000u);
            st32(sp0 + 32u, 0u);
            li(c, a0, reg(c, a0) - 30736u);
            st32(sp0 + 40u, 0u);
            c.f[14] = c.f[13];
            st32(sp0 + 48u, 0u);
            c.f[15] = c.f[13];
            c.f[16] = c.f[13];
            st32(sp0 + 56u, reg(c, v0));
            c.f[17] = c.f[12];
            c.f[18] = c.f[13];
            c.budget -= 20;
            c.f[19] = c.f[13]; CALL(fn::set_matrix_from_sixteen_floats_00322D30, 0x0013FBD8u);
            li(c, v0, 1u);
            c.budget -= 3;
            st8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada, u8(reg(c, v0)));
            YIELD_AT(0x0013FB40u);
        }
    }
    c.budget -= 2;
    li(c, a0, sp0 + 112u); CALL(fn::mat4_set_identity_00322CE0, 0x0013FB48u);
    c.r[v0].sd[0] = sx(0x00410000u);
    li(c, a2, sp0 + 112u);
    li(c, v0, reg(c, v0) - 30736u);
    c.r[a0].d[0] = c.r[s1].d[0];
    ld128(align16(reg(c, v0)), c.r[t0]);
    c.r[a1].d[0] = c.r[s0].d[0];
    ld128(align16(reg(c, v0) + 16u), c.r[a3]);
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, a2)), c.r[t0]);
    st128(align16(reg(c, a2) + 16u), c.r[a3]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, a2) + 32u), c.r[v1]);
    c.budget -= 14;
    st128(align16(reg(c, a2) + 48u), c.r[v0]); CALL(fn::node_accumulate_inverse_matrix_up_parents_0013FC00, 0x0013FB80u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 96u);
    ld128(align16(sp0 + 80u), c.r[s1]);
    ld128(align16(sp0 + 64u), c.r[s0]);
    c.budget -= 4;
    RETURN_FRAME(176);
}

// FUN_0013FC00: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 13FC00, 3225F0, 322740, 322CE0. Evidencia: traduccion. Confianza: baja.
bool node_accumulate_inverse_matrix_up_parents_0013FC00(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 400u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0];
    c.r[s1].d[0] = c.r[a2].d[0];
    li(c, a0, sp0 + 80u);
    c.budget -= 11;
    st128(align16(sp0), c.r[s0]); CALL(fn::mat4_set_identity_00322CE0, 0x0013FC2Cu);
    ld128(align16(reg(c, s2)), c.r[a2]);
    li(c, a0, sp0 + 80u);
    ld128(align16(reg(c, s2) + 16u), c.r[a1]);
    ld128(align16(reg(c, s2) + 32u), c.r[v1]);
    ld128(align16(reg(c, s2) + 48u), c.r[v0]);
    st128(align16(reg(c, a0)), c.r[a2]);
    st128(align16(reg(c, a0) + 16u), c.r[a1]);
    st128(align16(reg(c, a0) + 32u), c.r[v1]);
    c.budget -= 10;
    st128(align16(reg(c, a0) + 48u), c.r[v0]); CALL(fn::mat4_invert_rigid_003225F0, 0x0013FC54u);
    c.r[s0].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 272u); CALL(fn::mat4_set_identity_00322CE0, 0x0013FC60u);
    ld128(align16(reg(c, s0)), c.r[v0]);
    li(c, a1, sp0 + 272u);
    c.r[a2].d[0] = c.r[s1].d[0];
    li(c, a0, sp0 + 144u);
    st128(align16(reg(c, a1)), c.r[v0]);
    ld128(align16(reg(c, s0) + matriz_rigida::fila_segunda), c.r[v0]);
    st128(align16(reg(c, a1) + 16u), c.r[v0]);
    ld128(align16(reg(c, s0) + matriz_rigida::fila_tercera), c.r[v0]);
    st128(align16(reg(c, a1) + 32u), c.r[v0]);
    ld128(align16(reg(c, s0) + matriz_rigida::fila_traslacion), c.r[v0]);
    c.budget -= 12;
    st128(align16(reg(c, a1) + 48u), c.r[v0]); CALL(fn::mat4_multiply_00322740, 0x0013FC90u);
    c.budget -= 2;
    li(c, a0, sp0 + 336u); CALL(fn::mat4_set_identity_00322CE0, 0x0013FC98u);
    li(c, v0, sp0 + 144u);
    li(c, a1, ld32(reg(c, s2) + 160u));
    ld128(align16(reg(c, v0)), c.r[a2]);
    li(c, s0, sp0 + 336u);
    ld128(align16(reg(c, v0) + 16u), c.r[a0]);
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, s0)), c.r[a2]);
    st128(align16(reg(c, s0) + 16u), c.r[a0]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, s0) + 32u), c.r[v1]);
    c.budget -= 12;
    { const bool t = c.r[a1].d[0] != 0ull; st128(align16(reg(c, s0) + 48u), c.r[v0]);
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s3].d[0];
        } else {
            c.r[a2].d[0] = c.r[s0].d[0];
            c.budget -= 3;
            li(c, a0, sp0 + 208u); CALL(fn::node_accumulate_inverse_matrix_up_parents_0013FC00, 0x0013FCDCu);
            li(c, s0, sp0 + 208u);
            c.r[a0].d[0] = c.r[s3].d[0];
            c.budget -= 2;
        }
    }
    c.budget -= 2;
    CALL(fn::mat4_set_identity_00322CE0, 0x0013FCECu);
    ld128(align16(reg(c, s0)), c.r[v1]);
    st128(align16(reg(c, s3)), c.r[v1]);
    ld128(align16(reg(c, s0) + 16u), c.r[v1]);
    st128(align16(reg(c, s3) + matriz_de_nodo::eje_y), c.r[v1]);
    ld128(align16(reg(c, s0) + 32u), c.r[v1]);
    st128(align16(reg(c, s3) + matriz_de_nodo::eje_z), c.r[v1]);
    ld128(align16(reg(c, s0) + 48u), c.r[v1]);
    st128(align16(reg(c, s3) + matriz_de_nodo::traslacion), c.r[v1]);
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 15;
    RETURN_FRAME(400);
}

// ---- bloque 17 ---------------------------------------------------------------------------------------------------------

// FUN_0013FD30: inicializacion unica (set_matrix_from_sixteen_floats_00322D30 con 8 palabras de la pila y byte gp-29164, como object_init_once_and_store); despues arma
// con mat4_set_identity_00322CE0 una Mat4 en sp+176, la sobrescribe con 64 bytes del bloque global en 0x410000 - 30736 (su contenido no se leyo), lee los floats +0, +20 y +40 de esa Mat4
// (diagonal), llama node_tree_mark_dirty_bit_recursive_003189D0(a0), arma otra Mat4 en sp+112 (dos veces mat4_set_identity_00322CE0),
// escribe esa diagonal y llama multiply_matrices_with_interrupts_off_001063A0(a0, a0, sp+112). Evidencia: traduccion. Confianza: baja.
bool object_set_diagonal_scale(Cpu &c, std::uint32_t depth) {
    enter(c, 240, 96);
    save(c, s0, 80);
    const std::uint32_t t = reg(c, sp);
    st32(t + 72u, c.f[22]);
    st32(t + 68u, c.f[21]);
    st32(t + 64u, c.f[20]);
    c.r[v0].sd[0] = i8(ld8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada));
    c.budget -= 9;
    const bool inited = c.r[v0].d[0] != 0ull;
    move(c, s0, a0);
    if (!inited) {
        st32(t, 0u);
        c.f[13] = 0u;
        li(c, v0, f32(1.0f));
        st32(t + 8u, 0u);
        st32(t + 16u, reg(c, v0));
        c.f[12] = reg(c, v0);
        st32(t + 24u, 0u);
        li(c, a0, 0x00410000u);
        st32(t + 32u, 0u);
        li(c, a0, reg(c, a0) - 30736u);  // dato matriz_identidad_cacheada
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
        CALL(fn::set_matrix_from_sixteen_floats_00322D30, 0x0013FE20u);
        li(c, v0, 1u);
        c.budget -= 3;
        st8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada, u8(reg(c, v0)));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0013FD54u | kUnwind;
            return true;
        }
    }
    c.budget -= 2;
    li(c, a0, t + 176u);
    CALL(fn::mat4_set_identity_00322CE0, 0x0013FD5Cu);
    li(c, v0, 0x00410000u);
    li(c, a3, t + 176u);
    li(c, v0, reg(c, v0) - 30736u);  // dato matriz_identidad_cacheada
    move(c, a0, s0);
    ld128(align16(reg(c, v0)), c.r[a2]);
    ld128(align16(reg(c, v0) + 16u), c.r[a1]);
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, a3)), c.r[a2]);
    st128(align16(reg(c, a3) + 16u), c.r[a1]);
    c.f[20] = ld32(t + 176u);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    c.f[21] = ld32(t + 196u);
    st128(align16(reg(c, a3) + 32u), c.r[v1]);
    c.f[22] = ld32(t + 216u);
    c.budget -= 16;
    st128(align16(reg(c, a3) + 48u), c.r[v0]);
    CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0013FD9Cu);
    c.budget -= 2;
    li(c, a0, t + 112u);
    CALL(fn::mat4_set_identity_00322CE0, 0x0013FDA4u);
    c.budget -= 2;
    li(c, a0, t + 112u);
    CALL(fn::mat4_set_identity_00322CE0, 0x0013FDACu);
    move(c, a0, s0);
    move(c, a1, s0);
    li(c, a2, t + 112u);
    st32(t + 112u, c.f[20]);
    st32(t + 132u, c.f[21]);
    c.budget -= 7;
    st32(t + 152u, c.f[22]);
    CALL(fn::multiply_matrices_with_interrupts_off_001063A0, 0x0013FDC8u);
    c.budget -= 2;
    restore_ra(c, 96);
    c.f[22] = ld32(t + 72u);
    restore(c, s0, 80);
    c.f[21] = ld32(t + 68u);
    c.f[20] = ld32(t + 64u);
    c.budget -= 6;
    return leave(c, 240);
}

// FUN_0013FE50: copia el Vec4 de +256 del objeto a0 a +48 pasando por la pila, y entre medias llama a node_tree_mark_dirty_bit_recursive_003189D0(a0).
// Evidencia: traduccion de 0x13FE50 (node_tree_mark_dirty_bit_recursive_003189D0 no esta leida). Confianza: baja.
bool object_copy_vec4_256_to_48(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 48u);
    st64(reg(c, sp) + 16u, c.r[ra].d[0]);
    save(c, s0, 0);
    move(c, s0, a0);
    ld128(align16(reg(c, s0) + 256u), c.r[v0]);
    c.budget -= 7;
    st128(align16(reg(c, sp) + 32u), c.r[v0]);
    CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0013FE6Cu);
    ld128(align16(reg(c, sp) + 32u), c.r[v1]);
    st128(align16(reg(c, s0) + 48u), c.r[v1]);
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 6;
    return leave(c, 48);
}

// object_copy_mat4_208_to_0_then_call_0013FF00 y FUN_00160DC0: copian cuatro Vec4 (una Mat4) y llaman a node_tree_mark_dirty_bit_recursive_003189D0(a0). La primera copia +208..+256 del
// objeto a +0..+48 (del mismo objeto); la segunda copia *a1 (Mat4) a +0..+48 de a0. Confianza: baja.
bool object_copy_mat4_208_to_0_then_call(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 16u);
    st64(reg(c, sp), c.r[ra].d[0]);
    for (unsigned i = 0; i < 3; ++i) {
        ld128((reg(c, a0) + 208u + 16u * i) & ~15u, c.r[v0]);
        st128((reg(c, a0) + 16u * i) & ~15u, c.r[v0]);
    }
    ld128(align16(reg(c, a0) + 256u), c.r[v0]);
    c.budget -= 11;
    st128(align16(reg(c, a0) + 48u), c.r[v0]);
    CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0013FF2Cu);
    restore_ra(c, 0);
    c.budget -= 3;
    return leave(c, 16);
}

// FUN_00148FD0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CE70, 11CF70, 11D110, 327A70, 3527C0; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool sprite_rotate_vertices_sin_cos_00148FD0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 240u); sp0 = reg(c, sp);
    st64(sp0 + 176u, c.r[ra].d[0]);
    st128(align16(sp0 + 160u), c.r[s8]);
    st128(align16(sp0 + 144u), c.r[s7]);
    st128(align16(sp0 + 128u), c.r[s6]);
    st128(align16(sp0 + 112u), c.r[s5]);
    st128(align16(sp0 + 96u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 80u), c.r[s3]);
    st128(align16(sp0 + 64u), c.r[s2]);
    st128(align16(sp0 + 48u), c.r[s1]);
    st128(align16(sp0 + 32u), c.r[s0]);
    st32(sp0 + 20u, c.f[25]);
    st32(sp0 + 16u, c.f[24]);
    st32(sp0 + 12u, c.f[23]);
    st32(sp0 + 8u, c.f[22]);
    st32(sp0 + 4u, c.f[21]);
    st32(sp0, c.f[20]);
    li(c, v1, ld32(reg(c, a0) + 180u));
    c.r[v0].d[0] = ld16(reg(c, a0) + 168u);
    li(c, s3, ld32(reg(c, v1) + 44u));
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 24;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s4].d[0] = 0ull;
        if (!t) {
            c.r[s2].d[0] = 0ull;
            li(c, s1, sp0 + 228u);
            li(c, s0, sp0 + 232u);
            li(c, s6, sp0 + 236u);
            li(c, s7, sp0 + 212u);
            li(c, s8, sp0 + 216u);
            c.budget -= 6;
            { bool again;
            do {
                c.budget -= 2;
                CALL(fn::is_global_mode_not_two_003527C0, 0x00149050u);
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    c.f[12] = ld32(reg(c, s5) + sprite_rotado::angulo);
                    c.f[0] = 0u;
                    c.f[21] = ld32(reg(c, s5) + sprite_rotado::centro_y);
                    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[12]));
                    c.budget -= 6;
                    { const bool t = !(c.fcr31 & kFpuCondition); c.f[24] = ld32(reg(c, s5) + sprite_rotado::centro_z);
                        if (t) {
                            c.budget -= 2;
                            CALL(fn::libm_sinf_0011D110, 0x00149270u);
                            c.f[12] = ld32(reg(c, s5) + sprite_rotado::angulo);
                            c.budget -= 3;
                            c.f[20] = c.f[0]; CALL(fn::libm_cosf_0011CE70, 0x0014927Cu);
                            li(c, a0, ld32(reg(c, s5) + sprite_rotado::arreglo_puntos_base));
                            c.r[v1].d[0] = c.r[s4].d[0] & 65535ull;
                            li(c, v0, reg(c, v1) << 3);
                            li(c, v0, reg(c, a0) + reg(c, v0));
                            c.f[22] = ld32(reg(c, v0) + 4u);
                            c.f[1] = ld32(reg(c, v0));
                            c.facc = fp::ee::mul(c.fcr31, c.f[0], c.f[22]);
                            c.budget -= 9;
                            { const bool t = 0ull == 0ull; c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[20], c.f[1]);  if (t) { YIELD_AT(0x00149088u); goto L_00149088; } }
                        }
                    }
                    li(c, a0, ld32(reg(c, s5) + sprite_rotado::arreglo_puntos_base));
                    c.r[v1].d[0] = c.r[s4].d[0] & 65535ull;
                    li(c, v0, reg(c, v1) << 3);
                    li(c, v0, reg(c, a0) + reg(c, v0));
                    c.f[22] = ld32(reg(c, v0) + 4u);
                    c.f[2] = c.f[22];
                    c.budget -= 6;
L_00149088:;
                    c.f[12] = ld32(reg(c, s5) + sprite_rotado::angulo);
                    c.f[1] = ld32(reg(c, s5) + 176u);
                    c.f[23] = ld32(reg(c, s5) + sprite_rotado::centro_x);
                    c.f[0] = 0u;
                    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[21]);
                    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[12]));
                    c.budget -= 9;
                    { const bool t = !(c.fcr31 & kFpuCondition); c.f[25] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[1]);
                        if (t) {
                            li(c, v0, reg(c, v1) << 3);
                            li(c, v0, reg(c, a0) + reg(c, v0));
                            c.budget -= 4;
                            c.f[21] = ld32(reg(c, v0)); CALL(fn::libm_sinf_0011D110, 0x001492B0u);
                            c.f[12] = ld32(reg(c, s5) + sprite_rotado::angulo);
                            c.budget -= 3;
                            c.f[20] = c.f[0]; CALL(fn::libm_cosf_0011CE70, 0x001492BCu);
                            c.facc = fp::ee::mul(c.fcr31, c.f[21], c.f[0]);
                            c.budget -= 1;
                            c.budget -= 2;
                            { const bool t = 0ull == 0ull; c.f[2] = fp::ee::msub(c.fcr31, c.facc, c.f[22], c.f[20]);  if (t) { YIELD_AT(0x001490B0u); goto L_001490B0; } }
                        }
                    }
                    c.f[2] = ld32(reg(c, v0));
                    c.budget -= 1;
L_001490B0:;
                    st32(reg(c, s6), 0u);
                    c.f[1] = ld32(reg(c, s5) + 176u);
                    c.f[0] = 0u;
                    st32(reg(c, s1), c.f[25]);
                    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[23]);
                    st32(reg(c, s0), c.f[24]);
                    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[1]);
                    st32(sp0 + 224u, c.f[0]);
                    ld128(align16(sp0 + 224u), c.r[v0]);
                    c.budget -= 11;
                    { const bool t = 0ull == 0ull; st128(align16(reg(c, s3)), c.r[v0]);  if (t) { goto L_00149178; } }
                }
                c.f[12] = ld32(reg(c, s5) + sprite_rotado::angulo);
                c.f[0] = 0u;
                c.f[22] = ld32(reg(c, s5) + sprite_rotado::centro_y);
                fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[12]));
                c.budget -= 6;
                { const bool t = !(c.fcr31 & kFpuCondition); c.f[20] = ld32(reg(c, s5) + sprite_rotado::centro_z);
                    if (t) {
                        c.budget -= 2;
                        CALL(fn::libm_sinf_0011D110, 0x001492D0u);
                        c.f[12] = ld32(reg(c, s5) + sprite_rotado::angulo);
                        c.budget -= 3;
                        c.f[21] = c.f[0]; CALL(fn::libm_cosf_0011CE70, 0x001492DCu);
                        li(c, a0, ld32(reg(c, s5) + sprite_rotado::arreglo_puntos_base));
                        c.r[v1].d[0] = c.r[s4].d[0] & 65535ull;
                        li(c, v0, reg(c, v1) << 3);
                        li(c, a1, reg(c, a0) + reg(c, v0));
                        c.f[23] = ld32(reg(c, a1) + 4u);
                        c.f[1] = ld32(reg(c, a1));
                        c.facc = fp::ee::mul(c.fcr31, c.f[0], c.f[23]);
                        c.budget -= 9;
                        { const bool t = 0ull == 0ull; c.f[3] = fp::ee::madd(c.fcr31, c.facc, c.f[21], c.f[1]);  if (t) { YIELD_AT(0x00149110u); goto L_00149110; } }
                    }
                }
                li(c, a0, ld32(reg(c, s5) + sprite_rotado::arreglo_puntos_base));
                c.r[v1].d[0] = c.r[s4].d[0] & 65535ull;
                li(c, v0, reg(c, v1) << 3);
                li(c, a1, reg(c, a0) + reg(c, v0));
                c.f[23] = ld32(reg(c, a1) + 4u);
                c.f[3] = c.f[23];
                c.budget -= 6;
L_00149110:;
                c.r[v0].sd[0] = sx(0x3F920000u);
                c.f[2] = ld32(reg(c, s5) + 176u);
                c.r[v0].d[0] = c.r[v0].d[0] | 18725ull;  // = 1.1428572f
                c.f[1] = 0u;
                c.f[12] = ld32(reg(c, s5) + sprite_rotado::angulo);
                c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[22]);
                c.f[0] = reg(c, v0);
                c.f[24] = ld32(reg(c, s5) + sprite_rotado::centro_x);
                c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[2]);
                fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[12]));
                c.budget -= 12;
                { const bool t = !(c.fcr31 & kFpuCondition); c.f[25] = fp::ee::mul(c.fcr31, c.f[0], c.f[2]);
                    if (t) {
                        li(c, v0, reg(c, v1) << 3);
                        li(c, v0, reg(c, a0) + reg(c, v0));
                        c.budget -= 4;
                        c.f[22] = ld32(reg(c, v0)); CALL(fn::libm_sinf_0011D110, 0x00149310u);
                        c.f[12] = ld32(reg(c, s5) + sprite_rotado::angulo);
                        c.budget -= 3;
                        c.f[21] = c.f[0]; CALL(fn::libm_cosf_0011CE70, 0x0014931Cu);
                        c.facc = fp::ee::mul(c.fcr31, c.f[22], c.f[0]);
                        c.budget -= 3;
                        { const bool t = 0ull == 0ull; c.f[2] = fp::ee::msub(c.fcr31, c.facc, c.f[23], c.f[21]);  if (t) { YIELD_AT(0x00149148u); goto L_00149148; } }
                    }
                }
                c.f[2] = ld32(reg(c, a1));
                c.budget -= 2;
L_00149148:;
                li(c, v0, sp0 + 220u);
                c.f[1] = ld32(reg(c, s5) + 176u);
                st32(reg(c, v0), 0u);
                c.f[0] = 0u;
                st32(reg(c, s7), c.f[25]);
                c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[24]);
                st32(reg(c, s8), c.f[20]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[1]);
                st32(sp0 + 208u, c.f[0]);
                ld128(align16(sp0 + 208u), c.r[v0]);
                st128(align16(reg(c, s3)), c.r[v0]);
                c.budget -= 12;
L_00149178:;
                li(c, v1, ld32(reg(c, s5) + 164u));
                c.r[v0].sd[0] = sx(f32(2.0f));
                li(c, s4, reg(c, s4) + 1u);
                c.f[0] = reg(c, v0);
                li(c, v0, reg(c, v1) + reg(c, s2));
                c.f[4] = ld32(reg(c, v0) + 12u);
                li(c, s2, reg(c, s2) + 16u);
                c.f[1] = ld32(reg(c, v0));
                c.f[3] = ld32(reg(c, v0) + 8u);
                c.f[2] = ld32(reg(c, v0) + 4u);
                c.f[0] = fp::ee::div(c.fcr31, c.f[4], c.f[0]);
                li(c, v0, sp0 + 196u);
                st32(reg(c, v0), c.f[2]);
                li(c, v0, sp0 + 200u);
                st32(reg(c, v0), c.f[3]);
                li(c, v0, sp0 + 204u);
                st32(sp0 + 192u, c.f[1]);
                st32(reg(c, v0), c.f[0]);
                ld128(align16(sp0 + 192u), c.r[v0]);
                st128(align16(reg(c, s3) + 16u), c.r[v0]);
                c.r[v0].d[0] = ld16(reg(c, s5) + sprite_rotado::cantidad_vertices);
                c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 24;
                again = c.r[v0].d[0] != 0ull; li(c, s3, reg(c, s3) + 32u);
                if (again) { YIELD_AT(0x00149048u); }
            } while (again); }
        }
    }
    li(c, v1, ld32(reg(c, s5) + 164u));
    c.r[v0].sd[0] = sx(f32(128.0f));
    c.f[0] = reg(c, v0);
    c.f[1] = ld32(reg(c, v1) + 12u);
    c.budget -= 6;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]); CALL(fn::libm_floorf_0011CF70, 0x001491F0u);
    c.r[v0].sd[0] = sx(0x4F000000u);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 6;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.budget -= 4;
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        c.r[v0].sd[0] = sx(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        c.budget -= 7;
    }
    c.r[a1].d[0] = c.r[v1].d[0] & 255ull;
    li(c, a0, reg(c, s5) + sprite_rotado::sprite_base);
    c.r[a2].d[0] = 0ull;
    c.budget -= 5;
    c.r[a3].d[0] = c.r[a1].d[0]; CALL(fn::sprite_set_gs_texa_at_64_00327A70, 0x00149248u);
    li(c, a1, ld32(reg(c, s5) + 156u));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a0, ld32(reg(c, s5) + sprite_rotado::sprite_ligado));
        li(c, t9, ld32(reg(c, a0) + 8u));
        li(c, t9, ld32(reg(c, t9) + 52u));
        c.budget -= 5;
        VCALL(0x0014933Cu);
        c.budget -= 2;
        st32(reg(c, s5) + 156u, 0u);
        YIELD_AT(0x00149254u);
    }
    li(c, a1, ld32(reg(c, s5) + 152u));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a0, ld32(reg(c, s5) + sprite_rotado::sprite_ligado));
        li(c, t9, ld32(reg(c, a0) + 8u));
        li(c, t9, ld32(reg(c, t9) + 48u));
        c.budget -= 5;
        VCALL(0x00149358u);
        c.budget -= 2;
        st32(reg(c, s5) + 152u, 0u);
        YIELD_AT(0x00149260u);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 176u);
    c.f[25] = ld32(sp0 + 20u);
    ld128(align16(sp0 + 160u), c.r[s8]);
    c.f[24] = ld32(sp0 + 16u);
    ld128(align16(sp0 + 144u), c.r[s7]);
    c.f[23] = ld32(sp0 + 12u);
    ld128(align16(sp0 + 128u), c.r[s6]);
    c.f[22] = ld32(sp0 + 8u);
    ld128(align16(sp0 + 112u), c.r[s5]);
    c.f[21] = ld32(sp0 + 4u);
    ld128(align16(sp0 + 96u), c.r[s4]);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 80u), c.r[s3]);
    ld128(align16(sp0 + 64u), c.r[s2]);
    ld128(align16(sp0 + 48u), c.r[s1]);
    ld128(align16(sp0 + 32u), c.r[s0]);
    c.budget -= 17;
    RETURN_FRAME(240);
}

// FUN_00149420: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 31D0A0, 327AA0, 327AB0. Evidencia: traduccion. Confianza: baja.
bool sprite_slot_table_construct_vertex_buffers_00149420(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    st16(reg(c, a0) + 168u, u16(reg(c, a1)));
    c.r[s0].d[0] = c.r[a0].d[0];
    c.budget -= 10;
    li(c, a0, 52u); CALL(fn::operator_new_00100590, 0x00149448u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (!t) {
            c.r[a1].d[0] = ld16(reg(c, s0) + tabla_ranuras_sprite::cantidad_ranuras);
            c.r[a0].d[0] = c.r[s1].d[0];
            c.budget -= 4;
            li(c, a2, 1u); CALL(fn::packet_buffers_construct_and_clear_0031D0A0, 0x00149460u);
        }
    }
    st32(reg(c, s0) + tabla_ranuras_sprite::buferes_paquetes, reg(c, s1));
    c.r[v0].d[0] = ld16(reg(c, s0) + tabla_ranuras_sprite::cantidad_ranuras);
    c.budget -= 4;
    li(c, a0, reg(c, v0) << 3); CALL(fn::operator_new_array_00100480, 0x00149470u);
    st32(reg(c, s0) + tabla_ranuras_sprite::bufer_primero, reg(c, v0));
    c.r[s2].d[0] = 0ull;
    c.r[s1].d[0] = ld16(reg(c, s0) + tabla_ranuras_sprite::cantidad_ranuras);
    li(c, v0, reg(c, s1) << 4);
    c.budget -= 6;
    li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x00149488u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[t0].d[0] = c.r[s1].d[0];
            li(c, s2, 1u);
            c.r[a0].d[0] = c.r[s3].d[0];
            li(c, a1, reg(c, a1) - 29760u);
            c.r[a2].d[0] = 0ull;
            c.budget -= 8;
            li(c, a3, 16u); CALL(fn::construct_new_array_001022A0, 0x00149514u);
            c.budget -= 2;
            c.r[s3].d[0] = c.r[v0].d[0];
            YIELD_AT(0x00149490u);
        }
    }
    st32(reg(c, s0) + tabla_ranuras_sprite::colores_ranuras, reg(c, s3));
    c.r[v0].d[0] = ld16(reg(c, s0) + tabla_ranuras_sprite::cantidad_ranuras);
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[at].d[0] == 0ull; c.r[t1].d[0] = 0ull;
        if (!t) {
            c.r[t0].d[0] = 0ull;
            li(c, a3, sp0 + 84u);
            li(c, a2, sp0 + 88u);
            li(c, a1, sp0 + 92u);
            c.r[a0].sd[0] = sx(f32(1.0f));
            c.budget -= 5;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s0) + tabla_ranuras_sprite::colores_ranuras));
                li(c, t1, reg(c, t1) + 1u);
                st32(sp0 + 80u, reg(c, a0));
                st32(reg(c, a3), reg(c, a0));
                st32(reg(c, a2), reg(c, a0));
                st32(reg(c, a1), reg(c, a0));
                ld128(align16(sp0 + 80u), c.r[v1]);
                li(c, v0, reg(c, v0) + reg(c, t0));
                st128(align16(reg(c, v0)), c.r[v1]);
                c.r[v0].d[0] = ld16(reg(c, s0) + tabla_ranuras_sprite::cantidad_ranuras);
                c.r[v0].d[0] = c.r[t1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 13;
                again = c.r[v0].d[0] != 0ull; li(c, t0, reg(c, t0) + 16u);
                if (again) { YIELD_AT(0x001494B8u); }
            } while (again); }
            c.budget -= 2;
            st8(reg(c, s0) + 24u, u8(0u));
        } else {
            st8(reg(c, s0) + 24u, u8(0u));
            c.budget -= 1;
        }
    }
    li(c, v0, 64u);
    st32(reg(c, s0) + 152u, reg(c, v0));
    li(c, a2, 1u);
    st32(reg(c, s0) + 156u, 0u);
    li(c, a0, reg(c, s0) + tabla_ranuras_sprite::sprite_base);
    c.r[a1].d[0] = 0ull;
    c.r[a3].d[0] = 0ull;
    c.r[t0].d[0] = c.r[a2].d[0];
    c.r[t1].d[0] = 0ull;
    c.budget -= 11;
    st8(reg(c, s0) + 148u, u8(0u)); CALL(fn::set_gs_alpha_blend_fields_00327AB0, 0x0014954Cu);
    li(c, a0, reg(c, s0) + tabla_ranuras_sprite::sprite_base);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull; CALL(fn::sprite_set_doubleword_at_80_00327AA0, 0x00149558u);
    st32(reg(c, s0) + 172u, 0u);
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 8;
    RETURN_FRAME(96);
}

// FUN_00149B10: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CE70, 11CF70, 11D110, 327A70, 3527C0; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool sprite_build_rotated_textured_vertices_00149B10(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 256u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(f32(1.0f));
    st64(sp0 + 176u, c.r[ra].d[0]);
    st128(align16(sp0 + 160u), c.r[s8]);
    st128(align16(sp0 + 144u), c.r[s7]);
    st128(align16(sp0 + 128u), c.r[s6]);
    st128(align16(sp0 + 112u), c.r[s5]);
    st128(align16(sp0 + 96u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 80u), c.r[s3]);
    st128(align16(sp0 + 64u), c.r[s2]);
    st128(align16(sp0 + 48u), c.r[s1]);
    st128(align16(sp0 + 32u), c.r[s0]);
    st32(sp0 + 28u, c.f[27]);
    st32(sp0 + 24u, c.f[26]);
    st32(sp0 + 20u, c.f[25]);
    st32(sp0 + 16u, c.f[24]);
    st32(sp0 + 12u, c.f[23]);
    st32(sp0 + 8u, c.f[22]);
    st32(sp0 + 4u, c.f[21]);
    st32(sp0, c.f[20]);
    li(c, v0, ld32(reg(c, a0) + 184u));
    c.f[24] = reg(c, v1);
    c.budget -= 25;
    { const bool t = c.r[v0].d[0] == 0ull; c.f[23] = c.f[24];
        if (!t) {
            li(c, v1, ld32(reg(c, v0) + 16u));
            li(c, v0, ld32(reg(c, s5) + sprite_vertices_girados::empaquetador_vertices));
            st32(reg(c, v0) + empaquetador_cuadpalabras::textura, reg(c, v1));
            li(c, a0, ld32(reg(c, s5) + 184u));
            c.r[v1].d[0] = ld16(reg(c, a0) + 52u);
            c.r[at].d[0] = c.r[v1].sd[0] < 3ll ? 1ull : 0ull;
            c.budget -= 8;
            { const bool t = c.r[at].d[0] != 0ull; c.r[a1].d[0] = 2ull;
                if (!t) {
                    { bool again;
                    do {
                        li(c, v0, reg(c, a1) << 1);
                        c.r[a1].d[0] = c.r[v0].d[0] & 65535ull;
                        c.r[at].d[0] = c.r[a1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                        c.budget -= 7;
                        again = c.r[at].d[0] != 0ull;
                        if (again) { YIELD_AT(0x00149B94u); }
                    } while (again); }
                }
            }
            c.budget -= 2;
            if (c.r[a1].sd[0] >= 0) {
                c.f[0] = reg(c, a1);
                c.budget -= 3;
                c.f[24] = fp::cvt_s_w(c.f[0]);
            } else {
                li(c, v1, reg(c, a1) >> 1);
                c.r[v0].d[0] = c.r[a1].d[0] & 1ull;
                c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                c.f[0] = reg(c, v1);
                c.f[24] = fp::cvt_s_w(c.f[0]);
                c.f[24] = fp::ee::add(c.fcr31, c.f[24], c.f[24]);
                c.budget -= 7;
            }
            c.r[v1].d[0] = ld16(reg(c, a0) + 54u);
            c.r[at].d[0] = c.r[v1].sd[0] < 3ll ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[at].d[0] != 0ull; c.r[v0].d[0] = 2ull;
                if (!t) {
                    { bool again;
                    do {
                        li(c, v0, reg(c, v0) << 1);
                        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
                        c.r[at].d[0] = c.r[v0].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                        c.budget -= 7;
                        again = c.r[at].d[0] != 0ull;
                        if (again) { YIELD_AT(0x00149BF0u); }
                    } while (again); }
                    c.budget -= 1;
                }
            }
            c.budget -= 2;
            if (c.r[v0].sd[0] >= 0) {
                c.f[0] = reg(c, v0);
                c.budget -= 3;
                c.f[23] = fp::cvt_s_w(c.f[0]);
            } else {
                li(c, v1, reg(c, v0) >> 1);
                c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                c.f[0] = reg(c, v1);
                c.f[23] = fp::cvt_s_w(c.f[0]);
                c.f[23] = fp::ee::add(c.fcr31, c.f[23], c.f[23]);
                c.budget -= 7;
            }
        }
    }
    li(c, v1, ld32(reg(c, s5) + sprite_vertices_girados::empaquetador_vertices));
    c.r[v0].d[0] = ld16(reg(c, s5) + sprite_vertices_girados::cantidad_vertices);
    li(c, s3, ld32(reg(c, v1) + 48u));
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s4].d[0] = 0ull;
        if (!t) {
            c.r[s2].d[0] = 0ull;
            li(c, s0, sp0 + 244u);
            li(c, s6, sp0 + 248u);
            li(c, s7, sp0 + 252u);
            li(c, s8, sp0 + 228u);
            c.budget -= 5;
            { bool again;
            do {
                c.budget -= 2;
                CALL(fn::is_global_mode_not_two_003527C0, 0x00149C74u);
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    c.f[12] = ld32(reg(c, s5) + sprite_vertices_girados::angulo_giro);
                    c.f[0] = 0u;
                    c.f[22] = ld32(reg(c, s5) + sprite_vertices_girados::posicion_y);
                    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[12]));
                    c.budget -= 6;
                    { const bool t = !(c.fcr31 & kFpuCondition); c.f[20] = ld32(reg(c, s5) + sprite_vertices_girados::posicion_z);
                        if (t) {
                            c.budget -= 2;
                            CALL(fn::libm_sinf_0011D110, 0x00149EE8u);
                            c.f[12] = ld32(reg(c, s5) + sprite_vertices_girados::angulo_giro);
                            c.budget -= 3;
                            c.f[21] = c.f[0]; CALL(fn::libm_cosf_0011CE70, 0x00149EF4u);
                            li(c, v1, ld32(reg(c, s5) + sprite_vertices_girados::puntero_vertices_base));
                            c.r[s1].d[0] = c.r[s4].d[0] & 65535ull;
                            li(c, v0, reg(c, s1) << 3);
                            li(c, v0, reg(c, v1) + reg(c, v0));
                            c.f[25] = ld32(reg(c, v0) + 4u);
                            c.f[1] = ld32(reg(c, v0));
                            c.facc = fp::ee::mul(c.fcr31, c.f[0], c.f[25]);
                            c.budget -= 9;
                            { const bool t = 0ull == 0ull; c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[21], c.f[1]);  if (t) { YIELD_AT(0x00149CB0u); goto L_00149CB0; } }
                        }
                    }
                    li(c, v1, ld32(reg(c, s5) + sprite_vertices_girados::puntero_vertices_base));
                    c.r[s1].d[0] = c.r[s4].d[0] & 65535ull;
                    li(c, v0, reg(c, s1) << 3);
                    li(c, v0, reg(c, v1) + reg(c, v0));
                    c.f[25] = ld32(reg(c, v0) + 4u);
                    c.f[2] = c.f[25];
                    c.budget -= 7;
L_00149CB0:;
                    c.f[12] = ld32(reg(c, s5) + sprite_vertices_girados::angulo_giro);
                    c.f[1] = ld32(reg(c, s5) + 176u);
                    c.f[26] = ld32(reg(c, s5) + sprite_vertices_girados::posicion_x);
                    c.f[0] = 0u;
                    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[22]);
                    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[12]));
                    c.budget -= 9;
                    { const bool t = !(c.fcr31 & kFpuCondition); c.f[27] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[1]);
                        if (t) {
                            li(c, v0, reg(c, s1) << 3);
                            li(c, v0, reg(c, v1) + reg(c, v0));
                            c.budget -= 4;
                            c.f[22] = ld32(reg(c, v0)); CALL(fn::libm_sinf_0011D110, 0x00149F28u);
                            c.f[12] = ld32(reg(c, s5) + sprite_vertices_girados::angulo_giro);
                            c.budget -= 3;
                            c.f[21] = c.f[0]; CALL(fn::libm_cosf_0011CE70, 0x00149F34u);
                            c.facc = fp::ee::mul(c.fcr31, c.f[22], c.f[0]);
                            c.budget -= 3;
                            { const bool t = 0ull == 0ull; c.f[2] = fp::ee::msub(c.fcr31, c.facc, c.f[25], c.f[21]);  if (t) { YIELD_AT(0x00149CD8u); goto L_00149CD8; } }
                        }
                    }
                    c.f[2] = ld32(reg(c, v0));
                    c.budget -= 1;
L_00149CD8:;
                    st32(reg(c, s7), 0u);
                    c.f[1] = ld32(reg(c, s5) + 176u);
                    c.f[0] = 0u;
                    st32(reg(c, s0), c.f[27]);
                    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[26]);
                    st32(reg(c, s6), c.f[20]);
                    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[1]);
                    st32(sp0 + 240u, c.f[0]);
                    ld128(align16(sp0 + 240u), c.r[v0]);
                    c.budget -= 11;
                    { const bool t = 0ull == 0ull; st128(align16(reg(c, s3)), c.r[v0]);  if (t) { goto L_00149DA0; } }
                }
                c.f[12] = ld32(reg(c, s5) + sprite_vertices_girados::angulo_giro);
                c.f[0] = 0u;
                c.f[25] = ld32(reg(c, s5) + sprite_vertices_girados::posicion_y);
                fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[12]));
                c.budget -= 6;
                { const bool t = !(c.fcr31 & kFpuCondition); c.f[22] = ld32(reg(c, s5) + sprite_vertices_girados::posicion_z);
                    if (t) {
                        c.budget -= 2;
                        CALL(fn::libm_sinf_0011D110, 0x00149F48u);
                        c.f[12] = ld32(reg(c, s5) + sprite_vertices_girados::angulo_giro);
                        c.budget -= 3;
                        c.f[21] = c.f[0]; CALL(fn::libm_cosf_0011CE70, 0x00149F54u);
                        li(c, v1, ld32(reg(c, s5) + sprite_vertices_girados::puntero_vertices_base));
                        c.r[s1].d[0] = c.r[s4].d[0] & 65535ull;
                        li(c, v0, reg(c, s1) << 3);
                        li(c, a0, reg(c, v1) + reg(c, v0));
                        c.f[20] = ld32(reg(c, a0) + 4u);
                        c.f[1] = ld32(reg(c, a0));
                        c.facc = fp::ee::mul(c.fcr31, c.f[0], c.f[20]);
                        c.budget -= 9;
                        { const bool t = 0ull == 0ull; c.f[3] = fp::ee::madd(c.fcr31, c.facc, c.f[21], c.f[1]);  if (t) { YIELD_AT(0x00149D38u); goto L_00149D38; } }
                    }
                }
                li(c, v1, ld32(reg(c, s5) + sprite_vertices_girados::puntero_vertices_base));
                c.r[s1].d[0] = c.r[s4].d[0] & 65535ull;
                li(c, v0, reg(c, s1) << 3);
                li(c, a0, reg(c, v1) + reg(c, v0));
                c.f[20] = ld32(reg(c, a0) + 4u);
                c.f[3] = c.f[20];
                c.budget -= 6;
L_00149D38:;
                c.r[v0].sd[0] = sx(0x3F920000u);
                c.f[2] = ld32(reg(c, s5) + 176u);
                c.r[v0].d[0] = c.r[v0].d[0] | 18725ull;  // = 1.1428572f
                c.f[1] = 0u;
                c.f[12] = ld32(reg(c, s5) + sprite_vertices_girados::angulo_giro);
                c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[25]);
                c.f[0] = reg(c, v0);
                c.f[21] = ld32(reg(c, s5) + sprite_vertices_girados::posicion_x);
                c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[2]);
                fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[12]));
                c.budget -= 12;
                { const bool t = !(c.fcr31 & kFpuCondition); c.f[27] = fp::ee::mul(c.fcr31, c.f[0], c.f[2]);
                    if (t) {
                        li(c, v0, reg(c, s1) << 3);
                        li(c, v0, reg(c, v1) + reg(c, v0));
                        c.budget -= 4;
                        c.f[26] = ld32(reg(c, v0)); CALL(fn::libm_sinf_0011D110, 0x00149F88u);
                        c.f[12] = ld32(reg(c, s5) + sprite_vertices_girados::angulo_giro);
                        c.budget -= 3;
                        c.f[25] = c.f[0]; CALL(fn::libm_cosf_0011CE70, 0x00149F94u);
                        c.facc = fp::ee::mul(c.fcr31, c.f[26], c.f[0]);
                        c.budget -= 3;
                        { const bool t = 0ull == 0ull; c.f[2] = fp::ee::msub(c.fcr31, c.facc, c.f[20], c.f[25]);  if (t) { YIELD_AT(0x00149D70u); goto L_00149D70; } }
                    }
                }
                c.f[2] = ld32(reg(c, a0));
                c.budget -= 2;
L_00149D70:;
                li(c, v0, sp0 + 236u);
                c.f[1] = ld32(reg(c, s5) + 176u);
                st32(reg(c, v0), 0u);
                c.f[0] = 0u;
                li(c, v0, sp0 + 232u);
                st32(reg(c, s8), c.f[27]);
                c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[21]);
                st32(reg(c, v0), c.f[22]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[1]);
                st32(sp0 + 224u, c.f[0]);
                ld128(align16(sp0 + 224u), c.r[v0]);
                st128(align16(reg(c, s3)), c.r[v0]);
                c.budget -= 12;
L_00149DA0:;
                c.r[v0].sd[0] = sx(f32(2.0f));
                c.f[2] = reg(c, v0);
                li(c, a1, ld32(reg(c, s5) + 164u));
                c.r[v1].sd[0] = sx(f32(1.0f));
                li(c, a0, reg(c, s1) << 3);
                li(c, v0, sp0 + 200u);
                li(c, s4, reg(c, s4) + 1u);
                st32(reg(c, v0), reg(c, v1));
                li(c, v0, sp0 + 204u);
                st32(reg(c, v0), reg(c, v1));
                li(c, v0, reg(c, a1) + reg(c, s2));
                c.f[0] = ld32(reg(c, v0) + 12u);
                li(c, s2, reg(c, s2) + 16u);
                c.f[4] = ld32(reg(c, v0) + 8u);
                c.f[3] = ld32(reg(c, v0) + 4u);
                c.f[1] = ld32(reg(c, v0));
                c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[2]);
                li(c, v0, sp0 + 220u);
                st32(reg(c, v0), c.f[0]);
                c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[2]);
                li(c, v0, sp0 + 212u);
                c.f[1] = fp::ee::div(c.fcr31, c.f[3], c.f[2]);
                st32(sp0 + 208u, c.f[0]);
                st32(reg(c, v0), c.f[1]);
                c.f[0] = fp::ee::div(c.fcr31, c.f[4], c.f[2]);
                li(c, v0, sp0 + 216u);
                st32(reg(c, v0), c.f[0]);
                ld128(align16(sp0 + 208u), c.r[v0]);
                st128(align16(reg(c, s3) + 16u), c.r[v0]);
                li(c, v0, ld32(reg(c, s5) + 188u));
                li(c, v0, reg(c, v0) + reg(c, a0));
                c.f[1] = ld32(reg(c, v0) + 4u);
                c.f[0] = ld32(reg(c, v0));
                c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[23]);
                li(c, v0, sp0 + 196u);
                c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[24]);
                st32(reg(c, v0), c.f[1]);
                st32(sp0 + 192u, c.f[0]);
                ld128(align16(sp0 + 192u), c.r[v0]);
                st128(align16(reg(c, s3) + 32u), c.r[v0]);
                c.r[v0].d[0] = ld16(reg(c, s5) + sprite_vertices_girados::cantidad_vertices);
                c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 44;
                again = c.r[v0].d[0] != 0ull; li(c, s3, reg(c, s3) + 48u);
                if (again) { YIELD_AT(0x00149C6Cu); }
            } while (again); }
        }
    }
    li(c, v1, ld32(reg(c, s5) + 164u));
    c.r[v0].sd[0] = sx(f32(128.0f));
    c.f[0] = reg(c, v0);
    c.f[1] = ld32(reg(c, v1) + 12u);
    c.budget -= 6;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]); CALL(fn::libm_floorf_0011CF70, 0x00149E68u);
    c.r[v0].sd[0] = sx(0x4F000000u);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 6;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.budget -= 4;
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    } else {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        c.r[v0].sd[0] = sx(0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        c.budget -= 7;
    }
    c.r[a1].d[0] = c.r[v1].d[0] & 255ull;
    li(c, a0, reg(c, s5) + 48u);
    c.r[a2].d[0] = 0ull;
    c.budget -= 5;
    c.r[a3].d[0] = c.r[a1].d[0]; CALL(fn::sprite_set_gs_texa_at_64_00327A70, 0x00149EC0u);
    li(c, a1, ld32(reg(c, s5) + 156u));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a0, ld32(reg(c, s5) + sprite_vertices_girados::empaquetador_vertices));
        li(c, t9, ld32(reg(c, a0) + empaquetador_cuadpalabras::tabla_virtual));
        li(c, t9, ld32(reg(c, t9) + 52u));
        c.budget -= 5;
        VCALL(0x00149FB4u);
        c.budget -= 2;
        st32(reg(c, s5) + 156u, 0u);
        YIELD_AT(0x00149ECCu);
    }
    li(c, a1, ld32(reg(c, s5) + 152u));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a0, ld32(reg(c, s5) + sprite_vertices_girados::empaquetador_vertices));
        li(c, t9, ld32(reg(c, a0) + empaquetador_cuadpalabras::tabla_virtual));
        li(c, t9, ld32(reg(c, t9) + 48u));
        c.budget -= 5;
        VCALL(0x00149FD0u);
        c.budget -= 2;
        st32(reg(c, s5) + 152u, 0u);
        YIELD_AT(0x00149ED8u);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 176u);
    c.f[27] = ld32(sp0 + 28u);
    ld128(align16(sp0 + 160u), c.r[s8]);
    c.f[26] = ld32(sp0 + 24u);
    ld128(align16(sp0 + 144u), c.r[s7]);
    c.f[25] = ld32(sp0 + 20u);
    ld128(align16(sp0 + 128u), c.r[s6]);
    c.f[24] = ld32(sp0 + 16u);
    ld128(align16(sp0 + 112u), c.r[s5]);
    c.f[23] = ld32(sp0 + 12u);
    ld128(align16(sp0 + 96u), c.r[s4]);
    c.f[22] = ld32(sp0 + 8u);
    ld128(align16(sp0 + 80u), c.r[s3]);
    c.f[21] = ld32(sp0 + 4u);
    ld128(align16(sp0 + 64u), c.r[s2]);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 48u), c.r[s1]);
    ld128(align16(sp0 + 32u), c.r[s0]);
    c.budget -= 19;
    RETURN_FRAME(256);
}

// ---- bloque 32 ---------------------------------------------------------------------------------------------------------

// FUN_0014A0B0: guarda a1 como u16 en a0+168 (n); r = operator_new_00100590(56); si r != 0 llama sprite_batch_construct_from_count_0031CB20(r, 0, n, 1); guarda r en a0+180;
// llama operator_new_array_00100480(n*8) y guarda el resultado en a0+160; p = operator_new_array_00100480(n*16+16); si p != 0 llama construct_new_array_001022A0(p, 0x150000-29760, 0, 16, n)
// y toma su resultado como p; guarda p en a0+164 y, si n > 0, escribe n Vec4 (1.0, 1.0, 1.0, 1.0) consecutivos desde p; guarda
// operator_new_array_00100480(n*8) en a0+188; pone u8(a0+24)=0, *(a0+152)=64, *(a0+156)=0, u8(a0+148)=0, llama set_gs_alpha_blend_fields_00327AB0(a0+48, 0, 1, 0, 1, 0) y
// sprite_set_doubleword_at_80_00327AA0(a0+48, 0); finalmente *(a0+172) = 0. Evidencia: traduccion. Confianza: baja.
bool object_init_arrays_from_count(Cpu &c, std::uint32_t depth) {
    enter(c, 96, 64);
    save(c, s3, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    st16(reg(c, a0) + 168u, u16(reg(c, a1)));
    move(c, s0, a0);
    c.budget -= 10;
    li(c, a0, 56u);
    CALL(fn::operator_new_00100590, 0x0014A0D8u);
    c.budget -= 2;
    move(c, s1, v0);
    if (c.r[v0].d[0] != 0ull) {
        c.r[a2].d[0] = ld16(reg(c, s0) + 168u);
        move(c, a0, s1);
        li(c, a1, 0u);
        c.budget -= 5;
        li(c, a3, 1u);
        CALL(fn::sprite_batch_construct_from_count_0031CB20, 0x0014A0F4u);
    }
    st32(reg(c, s0) + 180u, reg(c, s1));
    c.r[v0].d[0] = ld16(reg(c, s0) + 168u);
    c.budget -= 4;
    li(c, a0, reg(c, v0) << 3);
    CALL(fn::operator_new_array_00100480, 0x0014A104u);
    st32(reg(c, s0) + 160u, reg(c, v0));
    li(c, s2, 0u);
    c.r[s1].d[0] = ld16(reg(c, s0) + 168u);
    li(c, v0, reg(c, s1) << 4);
    c.budget -= 6;
    li(c, a0, reg(c, v0) + 16u);
    CALL(fn::operator_new_array_00100480, 0x0014A11Cu);
    c.budget -= 2;
    move(c, s3, v0);
    if (c.r[v0].d[0] != 0ull) {
        // 0x14A188
        c.r[a1].sd[0] = i32(0x00150000u);
        move(c, t0, s1);
        li(c, s2, 1u);
        move(c, a0, s3);
        li(c, a1, reg(c, a1) - 29760u);
        li(c, a2, 0u);
        c.budget -= 8;
        li(c, a3, 16u);
        CALL(fn::construct_new_array_001022A0, 0x0014A1A8u);
        c.budget -= 2;
        move(c, s3, v0);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0014A124u | kUnwind;
            return true;
        }
    }
    // 0x14A124
    st32(reg(c, s0) + 164u, reg(c, s3));
    c.r[v1].d[0] = ld16(reg(c, s0) + 168u);
    c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    li(c, t1, 0u);
    if (c.r[at].d[0] == 0ull) {
        c.r[v0].d[0] = c.r[v1].d[0] & 65535ull;
        c.budget -= 1;
    } else {
        li(c, t0, 0u);
        li(c, a3, t + 84u);
        li(c, a2, t + 88u);
        li(c, a1, t + 92u);
        c.r[a0].sd[0] = i32(f32(1.0f));
        c.budget -= 5;
        for (;;) {
            li(c, v0, ld32(reg(c, s0) + 164u));
            li(c, t1, reg(c, t1) + 1u);
            st32(t + 80u, c.r[a0].w[0]);
            st32(reg(c, a3), c.r[a0].w[0]);
            st32(reg(c, a2), c.r[a0].w[0]);
            st32(reg(c, a1), c.r[a0].w[0]);
            ld128(align16(t + 80u), c.r[v1]);
            li(c, v0, reg(c, v0) + reg(c, t0));
            st128(align16(reg(c, v0)), c.r[v1]);
            c.r[v1].d[0] = ld16(reg(c, s0) + 168u);
            c.r[v0].d[0] = c.r[t1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
            c.budget -= 13;
            li(c, t0, reg(c, t0) + 16u);
            if (c.r[v0].d[0] != 0ull) {
                if (c.budget < 0 && preempt(c)) {
                    c.pc = 0x0014A14Cu | kUnwind;
                    return true;
                }
                continue;
            }
            break;
        }
        c.budget -= 2;
        c.r[v0].d[0] = c.r[v1].d[0] & 65535ull;
    }
    // 0x14A1B4
    c.budget -= 2;
    li(c, a0, reg(c, v0) << 3);
    CALL(fn::operator_new_array_00100480, 0x0014A1BCu);
    st32(reg(c, s0) + 188u, reg(c, v0));
    li(c, a2, 1u);
    li(c, v0, 64u);
    st8(reg(c, s0) + 24u, 0u);
    st32(reg(c, s0) + 152u, reg(c, v0));
    li(c, a0, reg(c, s0) + 48u);
    st32(reg(c, s0) + 156u, 0u);
    li(c, a1, 0u);
    li(c, a3, 0u);
    move(c, t0, a2);
    li(c, t1, 0u);
    c.budget -= 13;
    st8(reg(c, s0) + 148u, 0u);
    CALL(fn::set_gs_alpha_blend_fields_00327AB0, 0x0014A1F0u);
    li(c, a0, reg(c, s0) + 48u);
    c.budget -= 3;
    li(c, a1, 0u);
    CALL(fn::sprite_set_doubleword_at_80_00327AA0, 0x0014A1FCu);
    st32(reg(c, s0) + 172u, 0u);
    restore_ra(c, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 8;
    return leave(c, 96);
}

// FUN_0014C5C0: si el float de +40 del objeto a0 es distinto del tercer float de *a1, pone el byte +24 en 1; copia *a1 a +32.
// Evidencia: traduccion. Confianza: baja.
bool sprite_set_position_0014C5C0(Cpu &c, std::uint32_t) {
    c.f[1] = ld32(reg(c, a0) + 40u);
    c.f[0] = ld32(reg(c, a1) + 8u);
    fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
    c.budget -= 5;
    if (!(c.fcr31 & kFpuCondition)) {
        li(c, v1, 1u);
        st8(reg(c, a0) + 24u, u8(reg(c, v1)));
        c.budget -= 2;
    }
    ld128(align16(reg(c, a1)), c.r[v1]);
    c.budget -= 3;
    const std::uint32_t back = reg(c, ra);
    st128(align16(reg(c, a0) + 32u), c.r[v1]);
    c.pc = back;
    return true;
}

// *out = Vec4 en +Off del objeto al que apunta el campo +Field de a1 (FUN_0014DA00: Field 4, Off 224; FUN_00159EF0: 8, 192).
// En vec4_get_from_child_224_0014DA00 el campo se carga en a1 y el origen se escribe antes; en vec4_get_from_child_192_00159EF0 se carga en v1.
bool vec4_get_from_child_224(Cpu &c, std::uint32_t) {
    li(c, a1, ld32(reg(c, a1) + 4u));
    li(c, v1, f32(1.0f));
    st32(reg(c, a0), 0u);
    st32(reg(c, a0) + 4u, 0u);
    st32(reg(c, a0) + 8u, 0u);
    st32(reg(c, a0) + 12u, reg(c, v1));
    ld128(align16(reg(c, a1) + 224u), c.r[v1]);
    c.budget -= 9;
    const std::uint32_t back = reg(c, ra);
    st128(align16(reg(c, a0)), c.r[v1]);
    c.pc = back;
    return true;
}

// FUN_0014DA30: *(*(a0 + 4) + 224) = *a1 (pasa por a1).
bool set_child_vec4_224_0014DA30(Cpu &c, std::uint32_t) {
    ld128(align16(reg(c, a1)), c.r[a1]);
    li(c, v1, ld32(reg(c, a0) + 4u));
    c.budget -= 4;
    const std::uint32_t back = reg(c, ra);
    st128(align16(reg(c, v1) + 224u), c.r[a1]);
    c.pc = back;
    return true;
}

// FUN_0014DD60: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1363C0, 137CA0, 137D00, 137DB0, 144DA0, 1450F0, 145500, 145530, 14E190, 322740, 322CE0, 3239D0, 323DD0, 323F00, 32E370. Evidencia: traduccion. Confianza: baja.
bool model_orient_node_to_face_camera_0014DD60(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 1248u); sp0 = reg(c, sp);
    st64(sp0 + 32u, c.r[ra].d[0]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    c.r[s0].d[0] = c.r[a2].d[0];
    c.r[a2].d[0] = c.r[a1].d[0];
    li(c, a1, ld32(reg(c, s1) + modelo_apuntado_a_objetivo::nodo_enlazado));
    c.budget -= 10;
    li(c, a0, sp0 + 1024u); CALL(fn::mat4_multiply_00322740, 0x0014DD88u);
    c.budget -= 2;
    li(c, a0, sp0 + 1184u); CALL(fn::mat4_set_identity_00322CE0, 0x0014DD90u);
    li(c, v0, sp0 + 1024u);
    li(c, a3, sp0 + 1184u);
    ld128(align16(reg(c, v0)), c.r[a2]);
    li(c, a0, sp0 + 1120u);
    ld128(align16(reg(c, v0) + 16u), c.r[a1]);
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, a3)), c.r[a2]);
    st128(align16(reg(c, a3) + 16u), c.r[a1]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, a3) + 32u), c.r[v1]);
    c.budget -= 12;
    st128(align16(reg(c, a3) + 48u), c.r[v0]); CALL(fn::mat4_set_identity_00322CE0, 0x0014DDC0u);
    li(c, v0, ld32(reg(c, gp) - gp_::puntero_camara));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        CALL(fn::get_game_001363C0, 0x0014E16Cu);
        c.budget -= 2;
        CALL(fn::call_0014e190_001363c0_0014E190, 0x0014E174u);
        c.budget -= 2;
        ld128(align16(reg(c, v0) + camara::ojo), c.r[v0]);
        YIELD_AT(0x0014DDD0u);
    } else {
        ld128(align16(reg(c, v0) + camara::ojo), c.r[v0]);
        c.budget -= 1;
    }
    c.r[v1].sd[0] = sx(f32(1.0f));
    st32(sp0 + 960u, 0u);
    li(c, a0, sp0 + 400u);
    st32(sp0 + 964u, 0u);
    st32(sp0 + 968u, 0u);
    st32(sp0 + 972u, reg(c, v1));
    st32(sp0 + 976u, 0u);
    st128(align16(sp0 + 960u), c.r[v0]);
    ld128(align16(sp0 + 1232u), c.r[v0]);
    c.f[4] = ld32(sp0 + 960u);
    st32(sp0 + 980u, 0u);
    c.f[2] = ld32(sp0 + 964u);
    st32(sp0 + 984u, 0u);
    c.f[0] = ld32(sp0 + 968u);
    st32(sp0 + 988u, reg(c, v1));
    st32(sp0 + 1004u, reg(c, v1));
    st32(sp0 + 412u, reg(c, v1));
    st128(align16(sp0 + 976u), c.r[v0]);
    c.f[5] = ld32(sp0 + 976u);
    st32(sp0 + 400u, 0u);
    c.f[3] = ld32(sp0 + 980u);
    st32(sp0 + 404u, 0u);
    c.f[1] = ld32(sp0 + 984u);
    st32(sp0 + 408u, 0u);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 992u, c.f[4]);
    st32(sp0 + 996u, c.f[2]);
    st32(sp0 + 1000u, c.f[0]);
    ld128(align16(sp0 + 992u), c.r[v0]);
    c.budget -= 33;
    st128(align16(sp0 + 400u), c.r[v0]); CALL(fn::vec3_normalize_00323F00, 0x0014DE54u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 1104u, 0u);
    st32(sp0 + 1116u, reg(c, v0));
    li(c, a0, sp0 + 112u);
    ld128(align16(sp0 + 400u), c.r[v0]);
    li(c, a1, sp0 + 1184u);
    st32(sp0 + 1108u, 0u);
    st32(sp0 + 1112u, 0u);
    c.budget -= 10;
    st128(align16(sp0 + 1104u), c.r[v0]); CALL(fn::mat4_copy_00137CA0, 0x0014DE7Cu);
    c.budget -= 2;
    li(c, a0, sp0 + 112u); CALL(fn::get_address_at_offset_48_00145530, 0x0014DE84u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::vec4_set_origin_00145500, 0x0014DE8Cu);
    li(c, a0, sp0 + 848u);
    c.budget -= 3;
    li(c, a1, sp0 + 112u); CALL(fn::mat4_copy_00137CA0, 0x0014DE98u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a0, sp0 + 928u);
    st32(sp0 + 920u, reg(c, v0));
    li(c, a1, sp0 + 912u);
    st32(sp0 + 924u, reg(c, v0));
    li(c, a2, sp0 + 848u);
    st32(sp0 + 912u, 0u);
    c.budget -= 9;
    st32(sp0 + 916u, 0u); CALL(fn::vec4_transform_mat4_003239D0, 0x0014DEBCu);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 384u, 0u);
    st32(sp0 + 396u, reg(c, v0));
    li(c, a0, sp0 + 384u);
    ld128(align16(sp0 + 928u), c.r[v0]);
    st32(sp0 + 388u, 0u);
    st32(sp0 + 392u, 0u);
    c.budget -= 9;
    st128(align16(sp0 + 384u), c.r[v0]); CALL(fn::vec3_normalize_00323F00, 0x0014DEE0u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 1088u, 0u);
    st32(sp0 + 1100u, reg(c, v0));
    li(c, a0, sp0 + 1088u);
    ld128(align16(sp0 + 384u), c.r[v0]);
    li(c, a1, sp0 + 1104u);
    st32(sp0 + 1092u, 0u);
    st32(sp0 + 1096u, 0u);
    c.budget -= 10;
    st128(align16(sp0 + 1088u), c.r[v0]); CALL(fn::vec3_dot_00323DD0, 0x0014DF08u);
    c.f[1] = 0u;
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
    c.budget -= 5;
    if (!(!(c.fcr31 & kFpuCondition))) {
        ld128(align16(sp0 + 1088u), c.r[v1]);
        c.r[a0].sd[0] = sx(f32(1.0f));
        li(c, t0, sp0 + 180u);
        li(c, a3, sp0 + 184u);
        c.r[v0].sd[0] = sx(f32(-1.0f));
        st32(sp0 + 188u, reg(c, a0));
        st32(sp0 + 636u, reg(c, a0));
        st32(sp0 + 176u, c.f[1]);
        st32(reg(c, t0), c.f[1]);
        li(c, a0, sp0 + 640u);
        st32(reg(c, a3), c.f[1]);
        li(c, a1, sp0 + 624u);
        st128(align16(sp0 + 176u), c.r[v1]);
        st32(sp0 + 624u, c.f[1]);
        st32(sp0 + 628u, c.f[1]);
        li(c, a2, sp0 + 1104u);
        st32(sp0 + 632u, c.f[1]);
        c.f[2] = ld32(sp0 + 176u);
        c.f[1] = ld32(reg(c, t0));
        c.f[3] = reg(c, v0);
        c.f[0] = ld32(reg(c, a3));
        c.f[2] = fp::ee::mul(c.fcr31, c.f[2], c.f[3]);
        c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[3]);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[3]);
        st32(sp0 + 176u, c.f[2]);
        st32(reg(c, t0), c.f[1]);
        st32(reg(c, a3), c.f[0]);
        ld128(align16(sp0 + 176u), c.r[v0]);
        c.budget -= 30;
        st128(align16(sp0 + 624u), c.r[v0]); CALL(fn::op_vec3_pair_to_rotation_quaternion_00144DA0, 0x0014DF94u);
        li(c, a0, sp0 + 656u);
        c.budget -= 3;
        li(c, a1, sp0 + 640u); CALL(fn::mat4_from_quaternion_001450F0, 0x0014DFA0u);
        c.budget -= 2;
        li(c, a0, sp0 + 48u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x0014DFA8u);
        li(c, a0, sp0 + 48u);
        c.budget -= 3;
        li(c, a1, reg(c, gp) - 32644u); CALL(fn::mat4_pre_rotate_a_00137D00, 0x0014DFB4u);
        c.r[a1].d[0] = c.r[v0].d[0];
        c.budget -= 3;
        li(c, a0, sp0 + 720u); CALL(fn::mat4_copy_00137CA0, 0x0014DFC0u);
        li(c, a0, sp0 + 320u);
        li(c, a1, sp0 + 720u);
        c.budget -= 4;
        li(c, a2, sp0 + 656u); CALL(fn::mat4_multiply_00322740, 0x0014DFD0u);
        c.budget -= 2;
        li(c, a0, sp0 + 784u); CALL(fn::mat4_set_identity_00322CE0, 0x0014DFD8u);
        li(c, v0, sp0 + 320u);
        li(c, a2, sp0 + 784u);
        ld128(align16(reg(c, v0)), c.r[a1]);
        ld128(align16(reg(c, v0) + 16u), c.r[a0]);
        ld128(align16(reg(c, v0) + 32u), c.r[v1]);
        st128(align16(reg(c, a2)), c.r[a1]);
        st128(align16(reg(c, a2) + 16u), c.r[a0]);
        ld128(align16(reg(c, v0) + 48u), c.r[v0]);
        st128(align16(reg(c, a2) + 32u), c.r[v1]);
        ld128(align16(sp0 + 784u), c.r[a1]);
        ld128(align16(sp0 + 800u), c.r[a0]);
        ld128(align16(sp0 + 816u), c.r[v1]);
        st128(align16(reg(c, a2) + 48u), c.r[v0]);
        ld128(align16(sp0 + 832u), c.r[v0]);
        st128(align16(sp0 + 1120u), c.r[a1]);
        st128(align16(sp0 + 1136u), c.r[a0]);
        st128(align16(sp0 + 1152u), c.r[v1]);
        c.budget -= 19;
        st128(align16(sp0 + 1168u), c.r[v0]);
    } else {
        li(c, a0, sp0 + 544u);
        li(c, a1, sp0 + 1088u);
        c.budget -= 4;
        li(c, a2, sp0 + 1104u); CALL(fn::op_vec3_pair_to_rotation_quaternion_00144DA0, 0x0014E034u);
        li(c, a0, sp0 + 560u);
        c.budget -= 3;
        li(c, a1, sp0 + 544u); CALL(fn::mat4_from_quaternion_001450F0, 0x0014E040u);
        ld128(align16(sp0 + 560u), c.r[a1]);
        ld128(align16(sp0 + 576u), c.r[a0]);
        ld128(align16(sp0 + 592u), c.r[v1]);
        ld128(align16(sp0 + 608u), c.r[v0]);
        st128(align16(sp0 + 1120u), c.r[a1]);
        st128(align16(sp0 + 1136u), c.r[a0]);
        st128(align16(sp0 + 1152u), c.r[v1]);
        st128(align16(sp0 + 1168u), c.r[v0]);
        c.budget -= 8;
    }
    li(c, a0, sp0 + 256u);
    li(c, a1, reg(c, s1) + modelo_apuntado_a_objetivo::matriz_local);
    c.budget -= 4;
    li(c, a2, sp0 + 1120u); CALL(fn::mat4_multiply_00322740, 0x0014E070u);
    c.budget -= 2;
    li(c, a0, sp0 + 416u); CALL(fn::mat4_set_identity_00322CE0, 0x0014E078u);
    li(c, v0, sp0 + 256u);
    li(c, a1, sp0 + 416u);
    ld128(align16(reg(c, v0)), c.r[t0]);
    li(c, a0, sp0 + 192u);
    ld128(align16(reg(c, v0) + 16u), c.r[a3]);
    li(c, a2, sp0 + 1184u);
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, a1)), c.r[t0]);
    st128(align16(reg(c, a1) + 16u), c.r[a3]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, a1) + 32u), c.r[v1]);
    c.budget -= 13;
    st128(align16(reg(c, a1) + 48u), c.r[v0]); CALL(fn::mat4_multiply_00322740, 0x0014E0ACu);
    c.budget -= 2;
    li(c, a0, sp0 + 480u); CALL(fn::mat4_set_identity_00322CE0, 0x0014E0B4u);
    li(c, a0, sp0 + 192u);
    li(c, t1, sp0 + 480u);
    ld128(align16(reg(c, a0)), c.r[t0]);
    li(c, v1, 0u - 2u);
    ld128(align16(reg(c, a0) + 16u), c.r[a3]);
    li(c, v0, 0u - 3u);
    ld128(align16(reg(c, a0) + 32u), c.r[a1]);
    c.r[a2].d[0] = c.r[s0].d[0];
    st128(align16(reg(c, t1)), c.r[t0]);
    st128(align16(reg(c, t1) + 16u), c.r[a3]);
    ld128(align16(reg(c, a0) + 48u), c.r[a0]);
    st128(align16(reg(c, t1) + 32u), c.r[a1]);
    st128(align16(reg(c, t1) + 48u), c.r[a0]);
    li(c, a1, ld32(reg(c, s1) + modelo_apuntado_a_objetivo::nodo_enlazado));
    ld128(align16(sp0 + 480u), c.r[a0]);
    st128(align16(reg(c, a1) + 64u), c.r[a0]);
    ld128(align16(sp0 + 496u), c.r[a0]);
    st128(align16(reg(c, a1) + 80u), c.r[a0]);
    ld128(align16(sp0 + 512u), c.r[a0]);
    st128(align16(reg(c, a1) + 96u), c.r[a0]);
    ld128(align16(sp0 + 528u), c.r[a0]);
    st128(align16(reg(c, a1) + 112u), c.r[a0]);
    li(c, a1, ld32(reg(c, s1) + modelo_apuntado_a_objetivo::nodo_enlazado));
    ld128(align16(reg(c, a1) + 64u), c.r[a0]);
    st128(align16(reg(c, a1) + 240u), c.r[a0]);
    ld128(align16(reg(c, a1) + 80u), c.r[a0]);
    st128(align16(reg(c, a1) + 256u), c.r[a0]);
    ld128(align16(reg(c, a1) + 96u), c.r[a0]);
    st128(align16(reg(c, a1) + 272u), c.r[a0]);
    ld128(align16(reg(c, a1) + 112u), c.r[a0]);
    st128(align16(reg(c, a1) + 288u), c.r[a0]);
    li(c, a1, ld32(reg(c, s1) + modelo_apuntado_a_objetivo::nodo_enlazado));
    li(c, a0, ld32(reg(c, a1) + 140u));
    c.r[v1].d[0] = c.r[a0].d[0] & c.r[v1].d[0];
    st32(reg(c, a1) + 140u, reg(c, v1));
    li(c, a0, ld32(reg(c, s1) + modelo_apuntado_a_objetivo::nodo_enlazado));
    li(c, v1, ld32(reg(c, a0) + 140u));
    c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
    st32(reg(c, a0) + 140u, reg(c, v0));
    li(c, a0, ld32(reg(c, s1) + modelo_apuntado_a_objetivo::nodo_enlazado));
    c.budget -= 42;
    li(c, a1, reg(c, a0) + 64u); CALL(fn::object_flush_flags_and_call_children_b_0032E370, 0x0014E15Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 32u);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 4;
    RETURN_FRAME(1248);
}

// FUN_0014E220: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1510E0, 3189D0, 322CE0. Evidencia: traduccion. Confianza: baja.
bool model_clone_parts_with_identity_matrix_0014E220(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    st64(sp0 + 32u, c.r[ra].d[0]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    c.r[s0].d[0] = c.r[a1].d[0];
    c.budget -= 8;
    li(c, a0, reg(c, s1) + modelo_apuntado_a_objetivo::matriz_local); CALL(fn::mat4_set_identity_00322CE0, 0x0014E240u);
    li(c, v1, ld32(reg(c, s0) + 4u));
    li(c, a0, ld32(reg(c, s1) + modelo_apuntado_a_objetivo::nodo_enlazado));
    ld128(align16(reg(c, v1)), c.r[v0]);
    st128(align16(reg(c, a0)), c.r[v0]);
    ld128(align16(reg(c, v1) + 16u), c.r[v0]);
    st128(align16(reg(c, a0) + 16u), c.r[v0]);
    ld128(align16(reg(c, v1) + 32u), c.r[v0]);
    st128(align16(reg(c, a0) + 32u), c.r[v0]);
    ld128(align16(reg(c, v1) + 48u), c.r[v0]);
    c.budget -= 11;
    st128(align16(reg(c, a0) + 48u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0014E26Cu);
    li(c, a0, ld32(reg(c, s1)));
    li(c, a1, ld32(reg(c, s0)));
    c.budget -= 4;
    c.r[a2].d[0] = 0ull; CALL(fn::model_parts_clone_from_source_001510E0, 0x0014E27Cu);
    c.r[ra].d[0] = ld64(sp0 + 32u);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 5;
    RETURN_FRAME(48);
}

// FUN_0014E4A0: copia la Mat4 del objeto +4 de a1 a la del objeto +4 de a0 y llama a node_tree_mark_dirty_bit_recursive_003189D0(esa) y despues a
// model_parts_clone_from_source_001510E0(*a0, *a1, 0). Confianza: baja.
bool object_copy_child_mat4_and_update(Cpu &c, std::uint32_t depth) {
    enter(c, 48, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    move(c, s1, a0);
    li(c, v1, ld32(reg(c, a1) + 4u));
    move(c, s0, a1);
    li(c, a0, ld32(reg(c, a0) + 4u));
    for (unsigned i = 0; i < 3; ++i) {
        ld128((reg(c, v1) + 16u * i) & ~15u, c.r[v0]);
        st128((reg(c, a0) + 16u * i) & ~15u, c.r[v0]);
    }
    ld128(align16(reg(c, v1) + 48u), c.r[v0]);
    c.budget -= 17;
    st128(align16(reg(c, a0) + 48u), c.r[v0]);
    CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0014E4E4u);
    li(c, a0, ld32(reg(c, s1)));
    li(c, a1, ld32(reg(c, s0)));
    c.budget -= 4;
    li(c, a2, 0u);
    CALL(fn::model_parts_clone_from_source_001510E0, 0x0014E4F4u);
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 48);
}

// ---- despacho -----------------------------------------------------------------------------------------------------

// false si la direccion no es de este archivo (overrides.cpp sigue con las demas).
// FUN_0014EC90: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool copy_vec4_to_object_offset_512_0014EC90(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    ld128(align16(reg(c, a1)), c.r[v1]);
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); st128(align16(reg(c, a0) + modelo_movimiento_estado::vector_guardado), c.r[v1]);  c.pc = to; return true; }
}

// ---- bloque 72 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// FUN_0014EEA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137D00, 137DB0, 3239D0. Evidencia: traduccion. Confianza: baja.
bool rebase_point_to_node_and_rotate_about_pivot_0014EEA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 336u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(f32(1.0f));
    st64(sp0 + 64u, c.r[ra].d[0]);
    c.f[4] = ld32(reg(c, a3) + 8u);
    st128(align16(sp0 + 48u), c.r[s3]);
    c.f[2] = ld32(reg(c, a3) + 4u);
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    c.f[0] = ld32(reg(c, a3));
    st128(align16(sp0), c.r[s0]);
    li(c, s1, sp0 + 328u);
    ld128(align16(reg(c, a2)), c.r[v0]);
    li(c, s0, sp0 + 324u);
    st32(sp0 + 332u, reg(c, v1));
    c.r[s2].d[0] = c.r[a3].d[0];
    st32(sp0 + 316u, reg(c, v1));
    li(c, a0, sp0 + 80u);
    st32(sp0 + 284u, reg(c, v1));
    st32(sp0 + 300u, reg(c, v1));
    st32(sp0 + 268u, reg(c, v1));
    ld128(align16(reg(c, a1) + 336u), c.r[v1]);
    st32(sp0 + 320u, 0u);
    st32(sp0 + 324u, 0u);
    st32(sp0 + 328u, 0u);
    st128(align16(sp0 + 320u), c.r[v0]);
    li(c, v0, ld32(reg(c, a1) + 868u));
    c.f[3] = ld32(reg(c, s1));
    st32(sp0 + 304u, 0u);
    c.f[9] = ld32(reg(c, s0));
    st32(sp0 + 308u, 0u);
    c.f[7] = ld32(sp0 + 320u);
    st32(sp0 + 312u, 0u);
    st128(align16(sp0 + 304u), c.r[v1]);
    c.f[1] = ld32(sp0 + 312u);
    st32(sp0 + 272u, 0u);
    c.f[8] = ld32(sp0 + 308u);
    ld128(align16(reg(c, v0) + 384u), c.r[v0]);
    c.f[6] = ld32(sp0 + 304u);
    st32(sp0 + 276u, 0u);
    st32(sp0 + 280u, 0u);
    c.f[10] = fp::ee::sub(c.fcr31, c.f[3], c.f[1]);
    st128(align16(sp0 + 272u), c.r[v0]);
    c.f[1] = ld32(sp0 + 280u);
    c.f[5] = ld32(sp0 + 272u);
    c.f[6] = fp::ee::sub(c.fcr31, c.f[7], c.f[6]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[10]);
    c.f[5] = fp::ee::add(c.fcr31, c.f[5], c.f[6]);
    c.f[3] = ld32(sp0 + 276u);
    c.f[8] = fp::ee::sub(c.fcr31, c.f[9], c.f[8]);
    st32(sp0 + 288u, c.f[5]);
    c.f[3] = fp::ee::add(c.fcr31, c.f[3], c.f[8]);
    st32(sp0 + 292u, c.f[3]);
    st32(sp0 + 296u, c.f[1]);
    ld128(align16(sp0 + 288u), c.r[v0]);
    st128(align16(sp0 + 320u), c.r[v0]);
    c.f[5] = ld32(reg(c, s1));
    c.f[1] = ld32(sp0 + 320u);
    c.f[3] = ld32(reg(c, s0));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 264u, c.f[4]);
    st32(sp0 + 260u, c.f[2]);
    st32(sp0 + 256u, c.f[0]);
    ld128(align16(sp0 + 256u), c.r[v0]);
    c.budget -= 68;
    st128(align16(sp0 + 320u), c.r[v0]); CALL(fn::mat4_set_identity_cached_00137DB0, 0x0014EFB0u);
    li(c, a0, sp0 + 80u);
    c.budget -= 3;
    li(c, a1, reg(c, gp) - 32640u); CALL(fn::mat4_pre_rotate_a_00137D00, 0x0014EFBCu);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 160u); CALL(fn::mat4_copy_00137CA0, 0x0014EFC8u);
    li(c, a0, sp0 + 224u);
    li(c, a1, sp0 + 320u);
    c.budget -= 4;
    li(c, a2, sp0 + 160u); CALL(fn::vec4_transform_mat4_003239D0, 0x0014EFD8u);
    ld128(align16(sp0 + 224u), c.r[v1]);
    c.r[a0].sd[0] = sx(f32(1.0f));
    c.f[4] = ld32(reg(c, s2) + 8u);
    st32(sp0 + 156u, reg(c, a0));
    c.f[2] = ld32(reg(c, s2) + 4u);
    c.f[0] = ld32(reg(c, s2));
    st128(align16(sp0 + 320u), c.r[v1]);
    c.f[5] = ld32(reg(c, s1));
    c.f[1] = ld32(sp0 + 320u);
    c.f[3] = ld32(reg(c, s0));
    c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 152u, c.f[4]);
    st32(sp0 + 148u, c.f[2]);
    st32(sp0 + 144u, c.f[0]);
    ld128(align16(sp0 + 144u), c.r[v1]);
    st128(align16(sp0 + 320u), c.r[v1]);
    st32(reg(c, s3), 0u);
    st32(reg(c, s3) + 4u, 0u);
    st32(reg(c, s3) + 8u, 0u);
    st32(reg(c, s3) + 12u, reg(c, a0));
    ld128(align16(sp0 + 320u), c.r[v1]);
    st128(align16(reg(c, s3)), c.r[v1]);
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    c.budget -= 26;
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 5;
    RETURN_FRAME(336);
}

// FUN_0014F130: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1063A0, 13FD30, 13FE50, 13FE90, 13FF00, 1450F0, 1521C0, 152E40, 317E20, 317F70, 3185A0, 318610, 3189D0, 3219E0, 322CE0. Evidencia: traduccion. Confianza: baja.
bool model_instance_update_motion_matrices_0014F130(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 496u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    li(c, v0, ld32(reg(c, a0) + 732u));
    c.r[v0].d[0] = ld16(reg(c, v0) + 16u);
    c.budget -= 17;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = 0ull;
        if (t) {
            li(c, a0, reg(c, s5) + modelo_acoplado_base::control_movimiento);
            c.budget -= 3;
            c.r[a1].d[0] = 0ull; CALL(fn::motion_advance_half_step_clear_tracks_001521C0, 0x0014F378u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { YIELD_AT(0x0014F174u); goto L_0014F174; } }
            c.budget -= 2;
            c.r[s3].d[0] = 1ull;
            YIELD_AT(0x0014F174u);
        }
    }
L_0014F174:;
    c.r[v0].d[0] = ld16(reg(c, s5) + modelo_acoplado_base::cantidad_nodos);
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;  if (t) { goto L_0014F268; } }
    li(c, s8, sp0 + 436u);
    li(c, s7, sp0 + 468u);
    c.budget -= 2;
L_0014F18C:;
    li(c, v0, ld32(reg(c, s5) + 732u));
    c.r[a2].d[0] = c.r[s2].d[0] & 65535ull;
    li(c, a1, reg(c, a2) << 4);
    li(c, v1, ld32(reg(c, s5) + modelo_acoplado_base::lista_nodos));
    li(c, a0, reg(c, a1) + reg(c, a2));
    li(c, a0, reg(c, a0) << 4);
    c.r[v0].d[0] = ld16(reg(c, v0) + 16u);
    c.budget -= 9;
    { const bool t = c.r[v0].d[0] == 0ull; li(c, s1, reg(c, v1) + reg(c, a0));
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::object_copy_mat4_208_to_0_then_call_0013FF00, 0x0014F584u);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x0014F250u); goto L_0014F250; } }
        }
    }
    li(c, v1, ld32(reg(c, s5) + modelo_acoplado_base::datos_movimiento));
    c.r[v0].d[0] = ld16(reg(c, v1) + 56u);
    c.r[at].d[0] = c.r[a2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_0014F250; } }
    li(c, v0, ld32(reg(c, v1) + 52u));
    li(c, s0, reg(c, v0) + reg(c, a1));
    li(c, v0, ld32(reg(c, s0)));
    c.budget -= 5;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, v0, ld32(reg(c, v0) + 8u));
    } else {
        c.r[v0].d[0] = 0ull;
        c.budget -= 1;
    }
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, sp0 + 416u);
        li(c, a1, reg(c, s5) + modelo_acoplado_base::control_movimiento);
        c.budget -= 4;
        c.r[a2].d[0] = c.r[s2].d[0]; CALL(fn::object_call_chain_over_indexed_entries_00317E20, 0x0014F398u);
        c.r[v1].sd[0] = sx(f32(1.0f));
        li(c, v0, sp0 + 444u);
        st32(reg(c, v0), reg(c, v1));
        li(c, a0, sp0 + 224u);
        li(c, v0, sp0 + 440u);
        st32(sp0 + 432u, 0u);
        st32(reg(c, v0), 0u);
        li(c, a1, sp0 + 432u);
        ld128(align16(sp0 + 416u), c.r[v0]);
        st32(reg(c, s8), 0u);
        c.budget -= 12;
        st128(align16(sp0 + 432u), c.r[v0]); CALL(fn::mat4_from_quaternion_001450F0, 0x0014F3C8u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0014F3D0u);
        c.f[0] = ld32(sp0 + 224u);
        li(c, v0, sp0 + 240u);
        st32(reg(c, s1), c.f[0]);
        c.f[0] = ld32(reg(c, v0));
        st32(reg(c, s1) + 16u, c.f[0]);
        li(c, v0, sp0 + 256u);
        c.f[0] = ld32(reg(c, v0));
        st32(reg(c, s1) + 32u, c.f[0]);
        li(c, v0, sp0 + 228u);
        c.f[0] = ld32(reg(c, v0));
        st32(reg(c, s1) + 4u, c.f[0]);
        li(c, v0, sp0 + 244u);
        c.f[0] = ld32(reg(c, v0));
        st32(reg(c, s1) + 20u, c.f[0]);
        li(c, v0, sp0 + 260u);
        c.f[0] = ld32(reg(c, v0));
        st32(reg(c, s1) + 36u, c.f[0]);
        li(c, v0, sp0 + 232u);
        c.f[0] = ld32(reg(c, v0));
        st32(reg(c, s1) + 8u, c.f[0]);
        li(c, v0, sp0 + 248u);
        c.f[0] = ld32(reg(c, v0));
        st32(reg(c, s1) + 24u, c.f[0]);
        li(c, v0, sp0 + 264u);
        c.f[0] = ld32(reg(c, v0));
        c.budget -= 27;
        st32(reg(c, s1) + 40u, c.f[0]);
        YIELD_AT(0x0014F1F8u);
    } else {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::math3d_copy_3x3_from_offset_208_0013FE90, 0x0014F1F8u);
    }
    li(c, v0, ld32(reg(c, s0) + 4u));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, v0, ld32(reg(c, v0) + 8u));
    } else {
        c.r[v0].d[0] = 0ull;
        c.budget -= 1;
    }
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0014F43C; } }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::object_copy_vec4_256_to_48_0013FE50, 0x0014F224u);
L_0014F224:;
    li(c, v0, ld32(reg(c, s0) + 8u));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, v0, ld32(reg(c, v0) + 8u));
    } else {
        c.r[v0].d[0] = 0ull;
        c.budget -= 1;
    }
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        li(c, s0, ld32(reg(c, s5) + modelo_acoplado_base::datos_movimiento));
        li(c, a0, ld32(reg(c, s0)));
        c.budget -= 4;
        c.r[a1].d[0] = c.r[s2].d[0] & 65535ull; CALL(fn::get_array_entry_wrapping_negative_index_003219E0, 0x0014F50Cu);
        c.f[12] = ld32(reg(c, s0) + 28u);
        c.r[a1].d[0] = c.r[v0].d[0];
        c.budget -= 4;
        li(c, a0, sp0 + 336u); CALL(fn::vec4_from_object_8_or_ones_003185A0, 0x0014F51Cu);
        ld128(align16(sp0 + 336u), c.r[v0]);
        c.r[a0].d[0] = c.r[s1].d[0];
        c.budget -= 4;
        st128(align16(sp0 + 352u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0014F52Cu);
        c.budget -= 2;
        li(c, a0, sp0 + 160u); CALL(fn::mat4_set_identity_00322CE0, 0x0014F534u);
        c.budget -= 2;
        li(c, a0, sp0 + 160u); CALL(fn::mat4_set_identity_00322CE0, 0x0014F53Cu);
        li(c, v0, sp0 + 356u);
        c.r[a0].d[0] = c.r[s1].d[0];
        c.f[1] = ld32(reg(c, v0));
        c.r[a1].d[0] = c.r[s1].d[0];
        c.f[2] = ld32(sp0 + 352u);
        li(c, a2, sp0 + 160u);
        li(c, v0, sp0 + 360u);
        c.f[0] = ld32(reg(c, v0));
        st32(sp0 + 160u, c.f[2]);
        li(c, v0, sp0 + 180u);
        st32(reg(c, v0), c.f[1]);
        li(c, v0, sp0 + 200u);
        c.budget -= 14;
        st32(reg(c, v0), c.f[0]); CALL(fn::multiply_matrices_with_interrupts_off_001063A0, 0x0014F574u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld16(reg(c, s5) + modelo_acoplado_base::cantidad_nodos);  if (t) { YIELD_AT(0x0014F254u); goto L_0014F254; } }
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::object_set_diagonal_scale_0013FD30, 0x0014F250u);
L_0014F250:;
    c.r[v0].d[0] = ld16(reg(c, s5) + modelo_acoplado_base::cantidad_nodos);
    c.budget -= 1;
L_0014F254:;
    li(c, v1, reg(c, s2) + 1u);
    c.r[s2].d[0] = c.r[v1].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { YIELD_AT(0x0014F18Cu); goto L_0014F18C; } }
L_0014F268:;
    li(c, v0, ld32(reg(c, s5) + 732u));
    c.r[v0].d[0] = ld16(reg(c, v0) + 16u);
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        if (c.r[s4].d[0] != 0ull) {
            c.r[v1].d[0] = ld16(reg(c, s5) + modelo_acoplado_base::indice_parte_principal);
            c.r[v0].d[0] = 0ull | 65535ull;
            c.budget -= 4;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                li(c, v0, reg(c, v1) << 4);
                st32(sp0 + 448u, 0u);
                li(c, v0, reg(c, v0) + reg(c, v1));
                st32(sp0 + 452u, 0u);
                li(c, v1, ld32(reg(c, s5) + modelo_acoplado_base::lista_nodos));
                li(c, a0, reg(c, v0) << 4);
                c.r[v0].sd[0] = sx(f32(1.0f));
                st32(sp0 + 456u, 0u);
                st32(sp0 + 460u, reg(c, v0));
                c.f[5] = ld32(reg(c, s5) + modelo_acoplado_base::posicion_previa_z);
                st32(sp0 + 316u, reg(c, v0));
                c.f[3] = ld32(reg(c, s5) + modelo_acoplado_base::posicion_previa_y);
                c.f[1] = ld32(reg(c, s5) + modelo_acoplado_base::posicion_previa_x);
                li(c, v0, reg(c, v1) + reg(c, a0));
                ld128(align16(reg(c, v0) + 48u), c.r[v0]);
                st128(align16(sp0 + 448u), c.r[v0]);
                c.f[4] = ld32(sp0 + 456u);
                ld128(align16(sp0 + 448u), c.r[v0]);
                c.f[2] = ld32(sp0 + 452u);
                c.f[0] = ld32(sp0 + 448u);
                c.f[4] = fp::ee::sub(c.fcr31, c.f[4], c.f[5]);
                c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                st32(sp0 + 312u, c.f[4]);
                st32(sp0 + 308u, c.f[2]);
                st32(sp0 + 304u, c.f[0]);
                ld128(align16(sp0 + 304u), c.r[v1]);
                st128(align16(reg(c, s4)), c.r[v1]);
                c.budget -= 30;
                { const bool t = c.r[s3].d[0] == 0ull; st128(align16(reg(c, s5) + modelo_acoplado_base::posicion_previa_x), c.r[v0]);
                    if (!t) {
                        li(c, a1, ld32(reg(c, s5) + modelo_acoplado_base::datos_movimiento));
                        c.r[v0].d[0] = ld8(reg(c, a1) + 42u);
                        c.budget -= 4;
                        if (c.r[v0].d[0] != 0ull) {
                            c.r[v1].d[0] = ld16(reg(c, s5) + modelo_acoplado_base::indice_parte_principal);
                            li(c, a0, sp0 + 288u);
                            li(c, v0, ld32(reg(c, a1) + 52u));
                            c.r[a2].d[0] = 0ull;
                            li(c, v1, reg(c, v1) << 4);
                            c.budget -= 7;
                            li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::vec4_get_last_of_array_00152E40, 0x0014F334u);
                            c.f[1] = ld32(reg(c, s4));
                            c.f[0] = ld32(sp0 + 288u);
                            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                            st32(reg(c, s4), c.f[0]);
                            c.f[1] = ld32(reg(c, s4) + 4u);
                            c.f[0] = ld32(sp0 + 292u);
                            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                            st32(reg(c, s4) + 4u, c.f[0]);
                            c.f[1] = ld32(reg(c, s4) + 8u);
                            c.f[0] = ld32(sp0 + 296u);
                            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                            st32(reg(c, s4) + 8u, c.f[0]);
                            c.budget -= 12;
                        }
                    }
                }
            }
        }
    }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s3].d[0];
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
    RETURN_FRAME(496);
L_0014F43C:;
    li(c, s6, ld32(reg(c, s5) + modelo_acoplado_base::datos_movimiento));
    li(c, a0, ld32(reg(c, s6)));
    c.budget -= 4;
    c.r[a1].d[0] = c.r[s2].d[0] & 65535ull; CALL(fn::get_array_entry_wrapping_negative_index_003219E0, 0x0014F44Cu);
    c.f[12] = ld32(reg(c, s6) + 28u);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 4;
    li(c, a0, sp0 + 400u); CALL(fn::vec4_from_object_4_or_origin_00318610, 0x0014F45Cu);
    c.r[v0].sd[0] = sx(f32(1.0f));
    ld128(align16(sp0 + 400u), c.r[v1]);
    c.f[12] = reg(c, v0);
    c.r[v0].d[0] = ld8(reg(c, s5) + 872u);
    c.budget -= 6;
    { const bool t = c.r[v0].d[0] == 0ull; st128(align16(sp0 + 480u), c.r[v1]);
        if (!t) {
            li(c, a0, sp0 + 384u);
            li(c, a1, reg(c, s5) + modelo_acoplado_base::control_movimiento);
            c.budget -= 4;
            c.r[a2].d[0] = c.r[s2].d[0]; CALL(fn::node_accumulate_weighted_vec4_average_00317F70, 0x0014F484u);
            li(c, v0, sp0 + 488u);
            c.r[v1].sd[0] = sx(f32(1.0f));
            c.f[1] = ld32(reg(c, v0));
            st32(sp0 + 464u, 0u);
            c.f[0] = ld32(sp0 + 480u);
            st32(reg(c, s7), 0u);
            c.r[a0].d[0] = c.r[s1].d[0];
            li(c, v0, sp0 + 472u);
            st32(reg(c, v0), 0u);
            st32(sp0 + 368u, c.f[0]);
            li(c, v0, sp0 + 476u);
            st32(reg(c, v0), reg(c, v1));
            li(c, v0, sp0 + 380u);
            st32(reg(c, v0), reg(c, v1));
            li(c, v0, sp0 + 376u);
            st32(reg(c, v0), c.f[1]);
            ld128(align16(sp0 + 384u), c.r[v0]);
            st128(align16(sp0 + 464u), c.r[v0]);
            c.f[0] = ld32(reg(c, s7));
            li(c, v0, sp0 + 372u);
            c.budget -= 22;
            st32(reg(c, v0), c.f[0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0014F4DCu);
            ld128(align16(sp0 + 368u), c.r[v0]);
            c.budget -= 3;
            { const bool t = 0ull == 0ull; st128(align16(reg(c, s1) + 48u), c.r[v0]);  if (t) { YIELD_AT(0x0014F224u); goto L_0014F224; } }
        }
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0014F4F0u);
    ld128(align16(sp0 + 480u), c.r[v0]);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st128(align16(reg(c, s1) + 48u), c.r[v0]);  if (t) { YIELD_AT(0x0014F224u); goto L_0014F224; } }
}

// FUN_0014F930: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 13FB20, 14FE00, 150870, 152760, 322CE0. Evidencia: traduccion. Confianza: baja.
bool model_instance_bind_motion_and_parts_0014F930(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 3328u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a2].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    c.budget -= 15;
    st128(align16(sp0), c.r[s0]); CALL(fn::model_instance_allocate_node_array_0014FE00, 0x0014F96Cu);
    c.r[a1].d[0] = ld16(reg(c, s5) + modelo_nodos_base::cantidad_nodos);
    li(c, a2, ld32(reg(c, s5) + modelo_nodos_base::lista_nodos));
    c.budget -= 4;
    li(c, a0, reg(c, s5) + modelo_nodos_base::control_movimiento); CALL(fn::motion_bind_blocks_and_clear_tracks_00152760, 0x0014F97Cu);
    li(c, s1, sp0 + 256u);
    li(c, s0, sp0 + 3328u);
    c.budget -= 2;
    { bool again;
    do {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::mat4_set_identity_00322CE0, 0x0014F98Cu);
        li(c, s1, reg(c, s1) + 64u);
        c.r[v0].d[0] = c.r[s1].d[0] < c.r[s0].d[0] ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull;
        if (again) { YIELD_AT(0x0014F984u); }
    } while (again); }
    c.r[v0].d[0] = ld16(reg(c, s5) + modelo_nodos_base::cantidad_nodos);
    c.r[at].d[0] = c.r[v0].sd[0] < 48ll ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[at].d[0] != 0ull) {
        c.budget -= 2;
        c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
    } else {
        li(c, v0, 48u);
        c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
        c.budget -= 2;
    }
    c.r[at].d[0] = 0ll < c.r[s1].sd[0] ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
        if (!t) {
            li(c, s6, sp0 + 208u);
            li(c, s7, sp0 + 224u);
            li(c, s8, sp0 + 240u);
            c.budget -= 3;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s5) + modelo_nodos_base::lista_nodos));
                c.r[s0].d[0] = c.r[s2].d[0] & 65535ull;
                li(c, v1, reg(c, s0) << 4);
                li(c, a0, sp0 + 192u);
                li(c, v1, reg(c, v1) + reg(c, s0));
                li(c, v1, reg(c, v1) << 4);
                c.budget -= 8;
                li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::node_compute_inverse_matrix_through_parents_0013FB20, 0x0014F9F8u);
                ld128(align16(sp0 + 192u), c.r[t0]);
                li(c, v0, reg(c, s0) << 6);
                ld128(align16(reg(c, s6)), c.r[a1]);
                li(c, a3, reg(c, v0) + sp0);
                ld128(align16(reg(c, s7)), c.r[a0]);
                li(c, v0, reg(c, s2) + 1u);
                ld128(align16(reg(c, s8)), c.r[v1]);
                c.r[s2].d[0] = c.r[v0].d[0] & 65535ull;
                li(c, a2, reg(c, a3) + 256u);
                c.r[v0].d[0] = c.r[s2].sd[0] < c.r[s1].sd[0] ? 1ull : 0ull;
                st128(align16(reg(c, a3) + 256u), c.r[t0]);
                st128(align16(reg(c, a2) + 16u), c.r[a1]);
                st128(align16(reg(c, a2) + 32u), c.r[a0]);
                c.budget -= 15;
                again = c.r[v0].d[0] != 0ull; st128(align16(reg(c, a2) + 48u), c.r[v1]);
                if (again) { YIELD_AT(0x0014F9D8u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    li(c, a3, ld32(reg(c, s5) + modelo_nodos_base::lista_nodos));
    c.r[a1].d[0] = c.r[s4].d[0];
    c.r[a2].d[0] = c.r[s3].d[0];
    c.r[a0].d[0] = c.r[s5].d[0];
    c.budget -= 6;
    li(c, t0, sp0 + 256u); CALL(fn::model_instance_build_parts_and_materials_00150870, 0x0014FA50u);
    c.r[v1].d[0] = 0ull | 65535ull;
    st32(sp0 + 160u, 0u);
    st16(reg(c, s5) + modelo_nodos_base::indice_parte_principal, u16(reg(c, v1)));
    c.r[v1].sd[0] = sx(f32(1.0f));
    st32(sp0 + 164u, 0u);
    st32(sp0 + 168u, 0u);
    st32(sp0 + 172u, reg(c, v1));
    ld128(align16(sp0 + 160u), c.r[a0]);
    st32(sp0 + 176u, reg(c, v1));
    st32(sp0 + 180u, reg(c, v1));
    st32(sp0 + 184u, reg(c, v1));
    st32(sp0 + 188u, reg(c, v1));
    ld128(align16(sp0 + 176u), c.r[v1]);
    st128(align16(reg(c, s5) + 848u), c.r[a0]);
    st128(align16(reg(c, s5) + modelo_nodos_base::vector_guardado), c.r[v1]);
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
    c.budget -= 27;
    RETURN_FRAME(3328);
}

// FUN_0014FAC0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 1022A0, 13FF00, 13FF70, 13FFC0, 1510E0, 152760, 2B7520, 3189D0, 322CE0, 322D30, 327B00; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool model_instance_clone_nodes_and_parts_0014FAC0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 320u); sp0 = reg(c, sp);
    st64(sp0 + 160u, c.r[ra].d[0]);
    st128(align16(sp0 + 144u), c.r[s5]);
    st128(align16(sp0 + 128u), c.r[s4]);
    st128(align16(sp0 + 112u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 96u), c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 80u), c.r[s1]);
    st128(align16(sp0 + 64u), c.r[s0]);
    c.r[s1].d[0] = 0ull;
    st32(reg(c, a0) + modelo_nodos_base::lista_nodos, 0u);
    c.r[v0].d[0] = ld16(reg(c, a1) + 866u);
    st16(reg(c, a0) + modelo_nodos_base::cantidad_nodos, u16(reg(c, v0)));
    c.r[s0].d[0] = ld16(reg(c, a0) + modelo_nodos_base::cantidad_nodos);
    li(c, v0, reg(c, s0) << 4);
    li(c, v0, reg(c, v0) + reg(c, s0));
    li(c, v0, reg(c, v0) << 4);
    c.budget -= 20;
    li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x0014FB10u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[a1].sd[0] = sx(0x00140000u);
            c.r[a2].sd[0] = sx(0x00140000u);
            c.r[t0].d[0] = c.r[s0].d[0];
            li(c, s1, 1u);
            c.r[a0].d[0] = c.r[s2].d[0];
            li(c, a1, reg(c, a1) + 96u);
            li(c, a2, reg(c, a2) - 16u);
            c.budget -= 9;
            li(c, a3, 272u); CALL(fn::construct_new_array_001022A0, 0x0014FC64u);
            c.budget -= 2;
            c.r[s2].d[0] = c.r[v0].d[0];
            YIELD_AT(0x0014FB18u);
        }
    }
    st32(reg(c, s4) + modelo_nodos_base::lista_nodos, reg(c, s2));
    c.r[v1].d[0] = ld16(reg(c, s4) + modelo_nodos_base::cantidad_nodos);
    c.r[v0].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = 0ull;
        if (t) {
            { bool again;
            do {
                li(c, v1, ld32(reg(c, s4) + modelo_nodos_base::lista_nodos));
                c.r[a1].d[0] = c.r[s2].d[0] & 65535ull;
                li(c, v0, ld32(reg(c, s3) + 868u));
                li(c, a0, reg(c, a1) << 4);
                li(c, a0, reg(c, a0) + reg(c, a1));
                li(c, s0, reg(c, a0) << 4);
                li(c, s1, reg(c, v1) + reg(c, s0));
                li(c, v1, reg(c, v0) + reg(c, s0));
                c.r[a0].d[0] = c.r[s1].d[0];
                ld128(align16(reg(c, v1) + 208u), c.r[v0]);
                st128(align16(reg(c, s1) + 208u), c.r[v0]);
                ld128(align16(reg(c, v1) + 224u), c.r[v0]);
                st128(align16(reg(c, s1) + 224u), c.r[v0]);
                ld128(align16(reg(c, v1) + 240u), c.r[v0]);
                st128(align16(reg(c, s1) + 240u), c.r[v0]);
                ld128(align16(reg(c, v1) + 256u), c.r[v0]);
                st128(align16(reg(c, s1) + 256u), c.r[v0]);
                li(c, v0, ld32(reg(c, s3) + 868u));
                li(c, v0, reg(c, v0) + reg(c, s0));
                c.budget -= 21;
                li(c, a1, reg(c, v0) + 166u); CALL(fn::copy_name_0013FF70, 0x0014FCC0u);
                li(c, v1, ld32(reg(c, s3) + 868u));
                c.r[v0].d[0] = 0ull | 65535ull;
                li(c, v1, reg(c, v1) + reg(c, s0));
                c.r[v1].d[0] = ld16(reg(c, v1) + 164u);
                c.budget -= 6;
                { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; st16(reg(c, s1) + 164u, u16(reg(c, v1)));
                    if (t) {
                        c.r[a1].d[0] = c.r[s1].d[0];
                        c.budget -= 3;
                        li(c, a0, reg(c, s4) + modelo_nodos_base::nodo_raiz); CALL(fn::link_then_call_3189d0_002B7520, 0x0014FD24u);
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x0014FCF8u); goto L_0014FCF8; } }
                    }
                }
                li(c, v0, reg(c, v1) << 4);
                c.r[a0].d[0] = c.r[s1].d[0];
                li(c, v1, reg(c, v0) + reg(c, v1));
                li(c, v0, ld32(reg(c, s4) + modelo_nodos_base::lista_nodos));
                li(c, v1, reg(c, v1) << 4);
                c.budget -= 7;
                li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::store_160_then_call_2b7520_0013FFC0, 0x0014FCF4u);
                c.budget -= 1;
L_0014FCF8:;
                c.r[v1].d[0] = ld16(reg(c, s4) + modelo_nodos_base::cantidad_nodos);
                li(c, v0, reg(c, s2) + 1u);
                c.r[s2].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                c.budget -= 6;
                again = c.r[v0].d[0] != 0ull;
                if (again) { YIELD_AT(0x0014FC6Cu); }
            } while (again); }
            c.budget -= 2;
            c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
            YIELD_AT(0x0014FB30u);
        } else {
            c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;  if (t) { goto L_0014FBD8; } }
    c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[at].d[0] == 0ull; li(c, s5, sp0 + 256u);  if (t) { goto L_0014FBD8; } }
L_0014FB44:;
    li(c, v0, ld32(reg(c, s4) + modelo_nodos_base::lista_nodos));
    c.r[a0].d[0] = c.r[s2].d[0] & 65535ull;
    li(c, v1, reg(c, a0) << 4);
    li(c, v1, reg(c, v1) + reg(c, a0));
    li(c, v1, reg(c, v1) << 4);
    li(c, s1, reg(c, v0) + reg(c, v1));
    li(c, v0, ld32(reg(c, s1) + 160u));
    c.budget -= 9;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0014FD30; } }
    li(c, s0, reg(c, v0) + 64u);
    c.budget -= 2;
L_0014FB70:;
    c.budget -= 2;
    li(c, a0, sp0 + 256u); CALL(fn::mat4_set_identity_00322CE0, 0x0014FB78u);
    ld128(align16(reg(c, s0)), c.r[v0]);
    c.r[a0].d[0] = c.r[s1].d[0];
    st128(align16(reg(c, s5)), c.r[v0]);
    ld128(align16(reg(c, s0) + 16u), c.r[v0]);
    st128(align16(reg(c, s5) + 16u), c.r[v0]);
    ld128(align16(reg(c, s0) + 32u), c.r[v0]);
    st128(align16(reg(c, s5) + 32u), c.r[v0]);
    ld128(align16(reg(c, s0) + 48u), c.r[v0]);
    c.budget -= 10;
    st128(align16(reg(c, s5) + 48u), c.r[v0]); CALL(fn::object_copy_mat4_208_to_0_then_call_0013FF00, 0x0014FBA0u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0014FBA8u);
    li(c, t9, ld32(reg(c, s1) + 144u));
    c.r[a0].d[0] = c.r[s1].d[0];
    li(c, a1, sp0 + 256u);
    li(c, t9, ld32(reg(c, t9) + 16u));
    c.budget -= 6;
    c.r[a2].d[0] = 0ull; VCALL(0x0014FBC0u);
    c.r[v0].d[0] = ld16(reg(c, s4) + modelo_nodos_base::cantidad_nodos);
    li(c, v1, reg(c, s2) + 1u);
    c.r[s2].d[0] = c.r[v1].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { YIELD_AT(0x0014FB44u); goto L_0014FB44; } }
L_0014FBD8:;
    c.r[v0].d[0] = ld8(reg(c, s3) + 872u);
    st8(reg(c, s4) + 872u, u8(reg(c, v0)));
    c.r[a1].d[0] = ld16(reg(c, s4) + modelo_nodos_base::cantidad_nodos);
    li(c, a2, ld32(reg(c, s4) + modelo_nodos_base::lista_nodos));
    c.budget -= 6;
    li(c, a0, reg(c, s4) + modelo_nodos_base::control_movimiento); CALL(fn::motion_bind_blocks_and_clear_tracks_00152760, 0x0014FBF0u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.r[v1].d[0] = ld16(reg(c, s3) + 864u);
    st32(sp0 + 176u, 0u);
    li(c, a0, reg(c, s4) + 608u);
    st32(sp0 + 188u, reg(c, v0));
    li(c, a1, reg(c, s3) + 608u);
    st32(sp0 + 180u, 0u);
    st32(sp0 + 184u, 0u);
    ld128(align16(sp0 + 176u), c.r[v0]);
    st16(reg(c, s4) + modelo_nodos_base::indice_parte_principal, u16(reg(c, v1)));
    c.budget -= 12;
    st128(align16(reg(c, s4) + 848u), c.r[v0]); CALL(fn::copy_five_quadwords_at_offset_16_00327B00, 0x0014FC20u);
    ld128(align16(reg(c, s3) + 512u), c.r[v0]);
    c.r[a1].d[0] = c.r[s3].d[0];
    st128(align16(reg(c, s4) + modelo_nodos_base::vector_guardado), c.r[v0]);
    li(c, a2, ld32(reg(c, s4) + modelo_nodos_base::lista_nodos));
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s4].d[0]; CALL(fn::model_parts_clone_from_source_001510E0, 0x0014FC38u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 160u);
    ld128(align16(sp0 + 144u), c.r[s5]);
    ld128(align16(sp0 + 128u), c.r[s4]);
    ld128(align16(sp0 + 112u), c.r[s3]);
    ld128(align16(sp0 + 96u), c.r[s2]);
    ld128(align16(sp0 + 80u), c.r[s1]);
    ld128(align16(sp0 + 64u), c.r[s0]);
    c.budget -= 9;
    RETURN_FRAME(320);
L_0014FD30:;
    c.r[v0].sd[0] = i8(ld8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        st32(sp0, 0u);
        c.r[v0].sd[0] = sx(f32(1.0f));
        st32(sp0 + 8u, 0u);
        st32(sp0 + 16u, reg(c, v0));
        c.f[13] = 0u;
        st32(sp0 + 24u, 0u);
        c.f[12] = reg(c, v0);
        st32(sp0 + 32u, 0u);
        c.r[a0].sd[0] = sx(0x00410000u);
        st32(sp0 + 40u, 0u);
        li(c, a0, reg(c, a0) - 30736u);
        st32(sp0 + 48u, 0u);
        c.f[14] = c.f[13];
        c.f[15] = c.f[13];
        st32(sp0 + 56u, reg(c, v0));
        c.f[16] = c.f[13];
        c.f[17] = c.f[12];
        c.f[18] = c.f[13];
        c.budget -= 20;
        c.f[19] = c.f[13]; CALL(fn::set_matrix_from_sixteen_floats_00322D30, 0x0014FDC8u);
        li(c, v0, 1u);
        c.budget -= 3;
        st8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada, u8(reg(c, v0)));
        YIELD_AT(0x0014FD40u);
    } else {
        c.budget -= 1;
    }
    c.budget -= 2;
    li(c, a0, sp0 + 192u); CALL(fn::mat4_set_identity_00322CE0, 0x0014FD48u);
    c.r[v0].sd[0] = sx(0x00410000u);
    li(c, s0, sp0 + 192u);
    li(c, v0, reg(c, v0) - 30736u);
    ld128(align16(reg(c, v0)), c.r[a1]);
    ld128(align16(reg(c, v0) + 16u), c.r[a0]);
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, s0)), c.r[a1]);
    st128(align16(reg(c, s0) + 16u), c.r[a0]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, s0) + 32u), c.r[v1]);
    c.budget -= 12;
    { const bool t = 0ull == 0ull; st128(align16(reg(c, s0) + 48u), c.r[v0]);  if (t) { YIELD_AT(0x0014FB70u); goto L_0014FB70; } }
}

// FUN_0014FE00: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 1022A0, 13D090, 13FF00, 13FF70, 13FFC0, 2B7520, 3189D0, 322CE0, 322D30; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool model_instance_allocate_node_array_0014FE00(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 288u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s4]);
    st128(align16(sp0 + 112u), c.r[s3]);
    c.r[s4].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 96u), c.r[s2]);
    st128(align16(sp0 + 80u), c.r[s1]);
    st128(align16(sp0 + 64u), c.r[s0]);
    c.r[s0].d[0] = c.r[a0].d[0];
    c.budget -= 11;
    c.r[a0].d[0] = c.r[s4].d[0]; CALL(fn::model_get_node_array_at_8_0013D090, 0x0014FE2Cu);
    c.r[v1].d[0] = ld16(reg(c, v0));
    st16(reg(c, s0) + modelo_nodos_base::cantidad_nodos, u16(reg(c, v1)));
    c.r[v1].d[0] = ld16(reg(c, s0) + modelo_nodos_base::cantidad_nodos);
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_0014FE4C; } }
L_0014FE40:;
    li(c, v1, 1u);
    c.budget -= 1;
    c.budget -= 2;
    st8(reg(c, s0) + 872u, u8(reg(c, v1)));
    c.r[ra].d[0] = ld64(sp0 + 144u);
    ld128(align16(sp0 + 128u), c.r[s4]);
    ld128(align16(sp0 + 112u), c.r[s3]);
    ld128(align16(sp0 + 96u), c.r[s2]);
    ld128(align16(sp0 + 80u), c.r[s1]);
    ld128(align16(sp0 + 64u), c.r[s0]);
    c.budget -= 8;
    RETURN_FRAME(288);
L_0014FE4C:;
    c.r[s2].d[0] = c.r[v1].d[0] & 65535ull;
    c.r[s1].d[0] = 0ull;
    li(c, v0, reg(c, s2) << 4);
    li(c, v0, reg(c, v0) + reg(c, s2));
    li(c, v0, reg(c, v0) << 4);
    c.budget -= 7;
    li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x0014FE68u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
        if (!t) {
            c.r[a1].sd[0] = sx(0x00140000u);
            c.r[a2].sd[0] = sx(0x00140000u);
            c.r[t0].d[0] = c.r[s2].d[0];
            li(c, s1, 1u);
            c.r[a0].d[0] = c.r[s3].d[0];
            li(c, a1, reg(c, a1) + 96u);
            li(c, a2, reg(c, a2) - 16u);
            c.budget -= 9;
            li(c, a3, 272u); CALL(fn::construct_new_array_001022A0, 0x0014FE94u);
            c.r[s3].d[0] = c.r[v0].d[0];
            c.budget -= 1;
        }
    }
    c.r[a0].d[0] = c.r[s4].d[0];
    c.budget -= 3;
    st32(reg(c, s0) + modelo_nodos_base::lista_nodos, reg(c, s3)); CALL(fn::model_get_node_array_at_8_0013D090, 0x0014FEA4u);
    c.r[a0].d[0] = ld16(reg(c, s0) + modelo_nodos_base::cantidad_nodos);
    li(c, s4, ld32(reg(c, v0) + 4u));
    c.r[v1].d[0] = 0ll < c.r[a0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s3].d[0] = 0ull;  if (t) { goto L_0014FF68; } }
    c.r[at].d[0] = 0ll < c.r[a0].sd[0] ? 1ull : 0ull;
    c.budget -= 1;
L_0014FEBC:;
    c.budget -= 2;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s4].d[0] = 0ull;  if (t) { YIELD_AT(0x0014FE40u); goto L_0014FE40; } }
    c.r[at].d[0] = 0ll < c.r[a0].sd[0] ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[at].d[0] == 0ull; li(c, s1, sp0 + 224u);  if (t) { YIELD_AT(0x0014FE40u); goto L_0014FE40; } }
L_0014FED0:;
    li(c, v0, ld32(reg(c, s0) + modelo_nodos_base::lista_nodos));
    c.r[a0].d[0] = c.r[s4].d[0] & 65535ull;
    li(c, v1, reg(c, a0) << 4);
    li(c, v1, reg(c, v1) + reg(c, a0));
    li(c, v1, reg(c, v1) << 4);
    li(c, s3, reg(c, v0) + reg(c, v1));
    li(c, v0, ld32(reg(c, s3) + 160u));
    c.budget -= 9;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00150010; } }
    li(c, s2, reg(c, v0) + 64u);
    c.budget -= 1;
L_0014FEF8:;
    c.budget -= 2;
    li(c, a0, sp0 + 224u); CALL(fn::mat4_set_identity_00322CE0, 0x0014FF00u);
    ld128(align16(reg(c, s2)), c.r[v0]);
    c.r[a0].d[0] = c.r[s3].d[0];
    st128(align16(reg(c, s1)), c.r[v0]);
    ld128(align16(reg(c, s2) + 16u), c.r[v0]);
    st128(align16(reg(c, s1) + 16u), c.r[v0]);
    ld128(align16(reg(c, s2) + 32u), c.r[v0]);
    st128(align16(reg(c, s1) + 32u), c.r[v0]);
    ld128(align16(reg(c, s2) + 48u), c.r[v0]);
    c.budget -= 10;
    st128(align16(reg(c, s1) + 48u), c.r[v0]); CALL(fn::object_copy_mat4_208_to_0_then_call_0013FF00, 0x0014FF28u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0014FF30u);
    li(c, t9, ld32(reg(c, s3) + 144u));
    c.r[a0].d[0] = c.r[s3].d[0];
    li(c, a1, sp0 + 224u);
    li(c, t9, ld32(reg(c, t9) + 16u));
    c.budget -= 6;
    c.r[a2].d[0] = 0ull; VCALL(0x0014FF48u);
    c.r[v1].d[0] = ld16(reg(c, s0) + modelo_nodos_base::cantidad_nodos);
    li(c, a0, reg(c, s4) + 1u);
    c.r[s4].d[0] = c.r[a0].d[0] & 65535ull;
    c.r[v1].d[0] = c.r[s4].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { YIELD_AT(0x0014FED0u); goto L_0014FED0; } }
    c.budget -= 2;
    li(c, v1, 1u);
    YIELD_AT(0x0014FE44u);
    c.budget -= 2;
    st8(reg(c, s0) + 872u, u8(reg(c, v1)));
    c.r[ra].d[0] = ld64(sp0 + 144u);
    ld128(align16(sp0 + 128u), c.r[s4]);
    ld128(align16(sp0 + 112u), c.r[s3]);
    ld128(align16(sp0 + 96u), c.r[s2]);
    ld128(align16(sp0 + 80u), c.r[s1]);
    ld128(align16(sp0 + 64u), c.r[s0]);
    c.budget -= 8;
    RETURN_FRAME(288);
L_0014FF68:;
    li(c, v1, ld32(reg(c, s0) + modelo_nodos_base::lista_nodos));
    c.r[a1].d[0] = c.r[s3].d[0] & 65535ull;
    ld128(align16(reg(c, s4)), c.r[v0]);
    li(c, a0, reg(c, a1) << 4);
    li(c, a0, reg(c, a0) + reg(c, a1));
    li(c, a0, reg(c, a0) << 4);
    li(c, a1, reg(c, s4) + 70u);
    li(c, s2, reg(c, v1) + reg(c, a0));
    st128(align16(reg(c, s2) + 208u), c.r[v0]);
    c.r[a0].d[0] = c.r[s2].d[0];
    ld128(align16(reg(c, s4) + 16u), c.r[v0]);
    st128(align16(reg(c, s2) + 224u), c.r[v0]);
    ld128(align16(reg(c, s4) + 32u), c.r[v0]);
    st128(align16(reg(c, s2) + 240u), c.r[v0]);
    ld128(align16(reg(c, s4) + 48u), c.r[v0]);
    c.budget -= 17;
    st128(align16(reg(c, s2) + 256u), c.r[v0]); CALL(fn::copy_name_0013FF70, 0x0014FFACu);
    c.r[s1].d[0] = ld16(reg(c, s4) + 64u);
    c.r[v0].d[0] = 0ull | 65535ull;
    c.budget -= 4;
    { const bool t = c.r[s1].d[0] == c.r[v0].d[0];  if (t) { goto L_0014FFFC; } }
    li(c, v0, ld32(reg(c, s0) + modelo_nodos_base::lista_nodos));
    li(c, v1, reg(c, s1) << 4);
    li(c, v1, reg(c, v1) + reg(c, s1));
    c.r[a0].d[0] = c.r[s2].d[0];
    li(c, v1, reg(c, v1) << 4);
    c.budget -= 7;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::store_160_then_call_2b7520_0013FFC0, 0x0014FFD8u);
L_0014FFD8:;
    st16(reg(c, s2) + 164u, u16(reg(c, s1)));
    c.r[a0].d[0] = ld16(reg(c, s0) + modelo_nodos_base::cantidad_nodos);
    li(c, v1, reg(c, s3) + 1u);
    c.r[s3].d[0] = c.r[v1].d[0] & 65535ull;
    c.r[v1].d[0] = c.r[s3].sd[0] < c.r[a0].sd[0] ? 1ull : 0ull;
    c.budget -= 7;
    { const bool t = c.r[v1].d[0] != 0ull; li(c, s4, reg(c, s4) + 112u);  if (t) { YIELD_AT(0x0014FF68u); goto L_0014FF68; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[at].d[0] = 0ll < c.r[a0].sd[0] ? 1ull : 0ull;  if (t) { YIELD_AT(0x0014FEBCu); goto L_0014FEBC; } }
L_0014FFFC:;
    li(c, a0, reg(c, s0) + modelo_nodos_base::nodo_raiz);
    c.budget -= 1;
    c.budget -= 2;
    c.r[a1].d[0] = c.r[s2].d[0]; CALL(fn::link_then_call_3189d0_002B7520, 0x00150008u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x0014FFD8u); goto L_0014FFD8; } }
L_00150010:;
    c.r[v0].sd[0] = i8(ld8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada));
    c.budget -= 1;
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        st32(sp0, 0u);
        c.r[v0].sd[0] = sx(f32(1.0f));
        st32(sp0 + 8u, 0u);
        st32(sp0 + 16u, reg(c, v0));
        c.f[13] = 0u;
        st32(sp0 + 24u, 0u);
        c.f[12] = reg(c, v0);
        st32(sp0 + 32u, 0u);
        c.r[a0].sd[0] = sx(0x00410000u);
        st32(sp0 + 40u, 0u);
        li(c, a0, reg(c, a0) - 30736u);
        st32(sp0 + 48u, 0u);
        c.f[14] = c.f[13];
        c.f[15] = c.f[13];
        st32(sp0 + 56u, reg(c, v0));
        c.budget -= 15;
        c.f[16] = c.f[13];
        c.f[17] = c.f[12];
        c.f[18] = c.f[13];
        c.budget -= 5;
        c.f[19] = c.f[13]; CALL(fn::set_matrix_from_sixteen_floats_00322D30, 0x001500A8u);
        li(c, v0, 1u);
        c.budget -= 3;
        st8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada, u8(reg(c, v0)));
        YIELD_AT(0x00150020u);
    } else {
        c.budget -= 1;
    }
    c.budget -= 2;
    li(c, a0, sp0 + 160u); CALL(fn::mat4_set_identity_00322CE0, 0x00150028u);
    c.r[v0].sd[0] = sx(0x00410000u);
    li(c, s2, sp0 + 160u);
    c.budget -= 2;
    li(c, v0, reg(c, v0) - 30736u);
    ld128(align16(reg(c, v0)), c.r[a1]);
    ld128(align16(reg(c, v0) + 16u), c.r[a0]);
    c.budget -= 3;
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, s2)), c.r[a1]);
    st128(align16(reg(c, s2) + 16u), c.r[a0]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, s2) + 32u), c.r[v1]);
    c.budget -= 7;
    { const bool t = 0ull == 0ull; st128(align16(reg(c, s2) + 48u), c.r[v0]);  if (t) { YIELD_AT(0x0014FEF8u); goto L_0014FEF8; } }
}

// ---- bloque 85 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// FUN_00150870: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 13D090, 13D460, 13EA90, 13EAD0, 13EB80, 13EB90, 13EE30, 1518F0, 319220, 319500, 327B90, 327F40, 329320. Evidencia: traduccion. Confianza: baja.
bool model_instance_build_parts_and_materials_00150870(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 416u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a2].d[0];
    li(c, a0, ld32(reg(c, a0) + modelo_partes_base::puntero_base_virtual));
    c.r[s0].d[0] = c.r[a1].d[0];
    st32(sp0 + 380u, reg(c, a3));
    c.budget -= 18;
    st32(sp0 + 376u, reg(c, t0)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x001508B8u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::model_get_node_array_at_8_0013D090, 0x001508C0u);
    c.r[s6].d[0] = ld16(reg(c, v0) + 2u);
    c.r[s0].d[0] = c.r[v0].d[0];
    st8(sp0 + 352u, u8(0u));
    st16(sp0 + 336u, u16(0u));
    c.r[v0].sd[0] = sx(f32(1.0f));
    st8(reg(c, s2) + 266u, u8(0u));
    c.budget -= 8;
    { const bool t = c.r[s1].d[0] == 0ull; st32(reg(c, s2) + modelo_partes_base::opacidad, reg(c, v0));
        if (!t) {
            c.r[v0].d[0] = c.r[s6].d[0] & 65535ull;
            li(c, v0, reg(c, v0) + 1u);
            c.budget -= 4;
            st16(reg(c, s2) + modelo_partes_base::cantidad_partes, u16(reg(c, v0)));
        } else {
            st16(reg(c, s2) + modelo_partes_base::cantidad_partes, u16(reg(c, s6)));
            c.budget -= 1;
        }
    }
    c.r[v0].d[0] = ld16(reg(c, s2) + modelo_partes_base::cantidad_partes);
    c.budget -= 3;
    li(c, a0, reg(c, v0) << 2); CALL(fn::operator_new_array_00100480, 0x00150900u);
    st32(reg(c, s2) + modelo_partes_base::lista_partes, reg(c, v0));
    c.r[a0].d[0] = ld16(reg(c, s2) + modelo_partes_base::cantidad_partes);
    c.r[at].d[0] = 0ll < c.r[a0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[at].d[0] == 0ull; c.r[a2].d[0] = 0ull;
        if (!t) {
            { bool again;
            do {
                li(c, a0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
                c.r[v1].d[0] = c.r[a2].d[0] & 65535ull;
                li(c, a1, reg(c, v1) << 2);
                li(c, v1, reg(c, a2) + 1u);
                c.r[a2].d[0] = c.r[v1].d[0] & 65535ull;
                li(c, v1, reg(c, a0) + reg(c, a1));
                st32(reg(c, v1), 0u);
                c.r[a0].d[0] = ld16(reg(c, s2) + modelo_partes_base::cantidad_partes);
                c.r[v1].d[0] = c.r[a2].sd[0] < c.r[a0].sd[0] ? 1ull : 0ull;
                c.budget -= 11;
                again = c.r[v1].d[0] != 0ull;
                if (again) { YIELD_AT(0x00150914u); }
            } while (again); }
        }
    }
    c.budget -= 2;
    if (c.r[s1].d[0] != 0ull) {
        c.r[v1].d[0] = ld16(reg(c, s0) + 2u);
        li(c, s7, reg(c, a0) - 1u);
        c.r[a3].d[0] = 0ull;
        c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
        c.budget -= 6;
        { const bool t = c.r[at].d[0] == 0ull; c.r[a2].d[0] = 0ull;
            if (!t) {
                li(c, a1, ld32(reg(c, s0) + 8u));
                c.budget -= 1;
                { bool again;
                do {
                    c.r[a0].d[0] = c.r[a2].d[0] & 65535ull;
                    li(c, v1, reg(c, a0) << 1);
                    li(c, v1, reg(c, v1) + reg(c, a0));
                    li(c, v1, reg(c, v1) << 4);
                    li(c, v1, reg(c, a1) + reg(c, v1));
                    c.r[v1].d[0] = ld16(reg(c, v1) + 8u);
                    c.r[v1].d[0] = c.r[v1].d[0] & 8ull;
                    c.budget -= 9;
                    if (c.r[v1].d[0] != 0ull) {
                        li(c, v1, reg(c, a3) + 1u);
                        c.r[a3].d[0] = c.r[v1].d[0] & 65535ull;
                        c.budget -= 2;
                    }
                    li(c, v1, reg(c, a2) + 1u);
                    c.r[a2].d[0] = c.r[v1].d[0] & 65535ull;
                    c.r[v1].d[0] = ld16(reg(c, s0) + 2u);
                    c.r[v1].d[0] = c.r[a2].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                    c.budget -= 6;
                    again = c.r[v1].d[0] != 0ull;
                    if (again) { YIELD_AT(0x00150964u); }
                } while (again); }
            }
        }
        c.r[s4].d[0] = c.r[a3].d[0] & 65535ull;
        c.budget -= 3;
        if (c.r[s4].d[0] != 0ull) {
            c.budget -= 2;
            li(c, a0, 288u); CALL(fn::operator_new_00100590, 0x001509BCu);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s5].d[0] = c.r[v0].d[0];
                if (t) {
                    c.r[a0].d[0] = c.r[s5].d[0];
                    c.budget -= 3;
                    c.r[a1].d[0] = 0ull; CALL(fn::construct_00319500, 0x00150F9Cu);
                    c.r[v1].sd[0] = sx(0x004C0000u);
                    c.r[v0].d[0] = 0ull | 65535ull;
                    li(c, v1, reg(c, v1) - 23296u);
                    li(c, a0, reg(c, s5) + 64u);
                    st32(reg(c, s5), reg(c, v1));
                    st16(reg(c, s5) + 48u, u16(0u));
                    st16(reg(c, s5) + 50u, u16(reg(c, v0)));
                    st16(reg(c, s5) + 52u, u16(0u));
                    c.budget -= 10;
                    st32(reg(c, s5) + 56u, 0u); CALL(fn::construct_00329320, 0x00150FC4u);
                    li(c, a0, reg(c, s5) + 144u);
                    c.budget -= 3;
                    st32(reg(c, s5) + 128u, 0u); CALL(fn::object_init_constants_00327B90, 0x00150FD0u);
                    c.budget -= 2;
                    li(c, a0, reg(c, s5) + 240u); CALL(fn::object_init_constants_00327F40, 0x00150FD8u);
                    c.budget -= 2;
                    li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
                    YIELD_AT(0x001509C8u);
                } else {
                    li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
                    c.budget -= 1;
                }
            }
            li(c, v1, reg(c, s7) << 2);
            c.r[s7].d[0] = 0ull;
            li(c, v0, reg(c, v0) + reg(c, v1));
            st32(reg(c, v0), reg(c, s5));
            li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
            li(c, v0, reg(c, v0) + reg(c, v1));
            li(c, s5, ld32(reg(c, v0)));
            st16(reg(c, s5) + 52u, u16(reg(c, s4)));
            c.r[s4].d[0] = ld16(reg(c, s5) + 52u);
            li(c, v0, reg(c, s4) << 3);
            li(c, v0, reg(c, v0) - reg(c, s4));
            li(c, v0, reg(c, v0) << 2);
            c.budget -= 14;
            li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x00150A00u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = c.r[v0].d[0];
                if (t) {
                    c.r[a1].sd[0] = sx(0x00140000u);
                    c.r[a2].sd[0] = sx(0x00140000u);
                    c.r[t0].d[0] = c.r[s4].d[0];
                    li(c, s7, 1u);
                    c.r[a0].d[0] = c.r[s3].d[0];
                    li(c, a1, reg(c, a1) - 4976u);
                    li(c, a2, reg(c, a2) - 4816u);
                    c.budget -= 9;
                    li(c, a3, 28u); CALL(fn::construct_new_array_001022A0, 0x00151004u);
                    c.budget -= 2;
                    c.r[s3].d[0] = c.r[v0].d[0];
                    YIELD_AT(0x00150A08u);
                }
            }
            c.r[a1].sd[0] = sx(f32(1.0f));
            st32(reg(c, s5) + 56u, reg(c, s3));
            st32(sp0 + 400u, reg(c, a1));
            c.r[v1].d[0] = 0ull | 65535ull;
            st32(sp0 + 404u, reg(c, a1));
            li(c, a0, reg(c, s5) + 64u);
            st32(sp0 + 408u, reg(c, a1));
            st32(sp0 + 412u, reg(c, a1));
            ld128(align16(sp0 + 400u), c.r[a1]);
            st16(reg(c, s5) + 50u, u16(reg(c, v1)));
            st16(reg(c, s5) + 48u, u16(0u));
            li(c, v1, 1u);
            st128(align16(reg(c, s5) + 64u), c.r[a1]);
            st32(reg(c, s5) + 80u, 0u);
            st32(reg(c, s5) + 32u, reg(c, a0));
            st8(reg(c, s2) + 266u, u8(reg(c, v1)));
            c.budget -= 16;
        }
    }
    c.r[v1].d[0] = c.r[s6].d[0] & 65535ull;
    st16(sp0 + 320u, u16(0u));
    c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[at].d[0] == 0ull; st128(align16(sp0 + 224u), c.r[v1]);  if (t) { goto L_00150EEC; } }
    st32(sp0 + 240u, 0u);
    c.budget -= 1;
L_00150A60:;
    c.r[v0].d[0] = ld16(sp0 + 320u);
    li(c, a0, 288u);
    c.r[s4].d[0] = c.r[v0].d[0];
    li(c, v0, ld32(reg(c, s0) + 8u));
    li(c, v1, reg(c, s4) << 1);
    li(c, v1, reg(c, v1) + reg(c, s4));
    li(c, v1, reg(c, v1) << 4);
    li(c, s6, reg(c, v0) + reg(c, v1));
    c.r[a1].d[0] = ld16(reg(c, s6) + 8u);
    c.r[s5].d[0] = ld16(reg(c, s6) + 4u);
    c.r[v0].d[0] = c.r[a1].d[0] & 16ull;
    c.r[v1].d[0] = c.r[a1].d[0] & 7ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.r[s8].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
    st128(align16(sp0 + 208u), c.r[v0]);
    c.r[v1].d[0] = c.r[a1].d[0] & 8ull;
    c.r[v0].d[0] = c.r[a1].d[0] & 32ull;
    c.r[s7].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 21;
    st128(align16(sp0 + 192u), c.r[v0]); CALL(fn::operator_new_00100590, 0x00150AB4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[a0].d[0] = c.r[s3].d[0];
            c.budget -= 3;
            c.r[a1].d[0] = 0ull; CALL(fn::construct_00319500, 0x00151018u);
            c.r[v1].sd[0] = sx(0x004C0000u);
            c.r[v0].d[0] = 0ull | 65535ull;
            li(c, v1, reg(c, v1) - 23296u);
            li(c, a0, reg(c, s3) + 64u);
            st32(reg(c, s3), reg(c, v1));
            st16(reg(c, s3) + 48u, u16(0u));
            st16(reg(c, s3) + 50u, u16(reg(c, v0)));
            st16(reg(c, s3) + 52u, u16(0u));
            c.budget -= 10;
            st32(reg(c, s3) + 56u, 0u); CALL(fn::construct_00329320, 0x00151040u);
            li(c, a0, reg(c, s3) + 144u);
            c.budget -= 3;
            st32(reg(c, s3) + 128u, 0u); CALL(fn::object_init_constants_00327B90, 0x0015104Cu);
            c.budget -= 2;
            li(c, a0, reg(c, s3) + 240u); CALL(fn::object_init_constants_00327F40, 0x00151054u);
            c.budget -= 2;
            li(c, v1, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
            YIELD_AT(0x00150AC0u);
        } else {
            li(c, v1, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
            c.budget -= 1;
        }
    }
    li(c, s4, reg(c, s4) << 2);
    li(c, v0, 1u);
    st8(sp0 + 288u, u8(0u));
    li(c, v1, reg(c, v1) + reg(c, s4));
    st32(reg(c, v1), reg(c, s3));
    li(c, v1, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
    li(c, v1, reg(c, v1) + reg(c, s4));
    li(c, s3, ld32(reg(c, v1)));
    st16(reg(c, s3) + 52u, u16(reg(c, v0)));
    c.r[v0].d[0] = ld16(reg(c, s3) + 52u);
    st128(align16(sp0 + 176u), c.r[v0]);
    li(c, v1, reg(c, v0) << 3);
    li(c, v0, reg(c, v1) - reg(c, v0));
    li(c, v0, reg(c, v0) << 2);
    c.budget -= 16;
    li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x00150B00u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; st32(sp0 + 316u, reg(c, v0));
        if (t) {
            ld128(align16(sp0 + 176u), c.r[t0]);
            li(c, v0, 1u);
            li(c, a0, ld32(sp0 + 316u));
            c.r[a1].sd[0] = sx(0x00140000u);
            c.r[a2].sd[0] = sx(0x00140000u);
            st8(sp0 + 288u, u8(reg(c, v0)));
            li(c, a1, reg(c, a1) - 4976u);
            li(c, a2, reg(c, a2) - 4816u);
            c.budget -= 10;
            li(c, a3, 28u); CALL(fn::construct_new_array_001022A0, 0x00151084u);
            c.budget -= 2;
            st32(sp0 + 316u, reg(c, v0));
            YIELD_AT(0x00150B08u);
        }
    }
    li(c, v0, ld32(sp0 + 316u));
    c.r[a0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 384u, reg(c, a0));
    li(c, v1, reg(c, s3) + 64u);
    st32(reg(c, s3) + 56u, reg(c, v0));
    c.r[v0].d[0] = 0ull | 65535ull;
    st16(reg(c, s3) + 50u, u16(reg(c, v0)));
    li(c, v0, sp0 + 388u);
    st16(reg(c, s3) + 48u, u16(0u));
    st32(reg(c, v0), reg(c, a0));
    li(c, v0, sp0 + 392u);
    st32(reg(c, v0), reg(c, a0));
    li(c, v0, sp0 + 396u);
    st32(reg(c, v0), reg(c, a0));
    ld128(align16(sp0 + 384u), c.r[v0]);
    st128(align16(reg(c, s3) + 64u), c.r[v0]);
    st32(reg(c, s3) + 80u, 0u);
    c.budget -= 19;
    { const bool t = c.r[s7].d[0] == 0ull; st32(reg(c, s3) + 32u, reg(c, v1));
        if (!t) {
            li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
            c.r[a2].d[0] = 0ull;
            li(c, v0, reg(c, v0) + reg(c, s4));
            li(c, v0, ld32(reg(c, v0)));
            c.r[a1].d[0] = ld16(reg(c, v0) + 52u);
            c.r[at].d[0] = 0ll < c.r[a1].sd[0] ? 1ull : 0ull;
            c.budget -= 8;
            { const bool t = c.r[at].d[0] == 0ull; st32(sp0 + 272u, reg(c, v0));
                if (!t) {
                    li(c, a0, ld32(reg(c, v0) + 56u));
                    c.budget -= 1;
                    { bool again;
                    do {
                        c.r[v1].d[0] = c.r[a2].d[0] & 65535ull;
                        li(c, v0, reg(c, v1) << 3);
                        li(c, v0, reg(c, v0) - reg(c, v1));
                        li(c, v0, reg(c, v0) << 2);
                        li(c, s3, reg(c, a0) + reg(c, v0));
                        li(c, v0, ld32(reg(c, s3) + 20u));
                        c.budget -= 8;
                        if (c.r[v0].d[0] == 0ull) {
                            c.r[a0].d[0] = c.r[s3].d[0];
                            c.r[a1].d[0] = c.r[s6].d[0];
                            c.budget -= 4;
                            c.r[a2].d[0] = 0ull; CALL(fn::gfx_material_build_flags_from_descriptor_0013EB90, 0x00150BA8u);
                            li(c, a3, ld32(sp0 + 380u));
                            c.r[a0].d[0] = c.r[s3].d[0];
                            li(c, t0, ld32(sp0 + 376u));
                            c.r[a1].d[0] = c.r[s6].d[0];
                            c.budget -= 6;
                            li(c, a2, 1u); CALL(fn::object_dispatch_with_flags_0013EAD0, 0x00150BC0u);
                            li(c, a1, ld32(sp0 + 272u));
                            c.budget -= 3;
                            c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::find_then_3193a0_0013EA90, 0x00150BCCu);
                            c.budget -= 2;
                            { const bool t = 0ull == 0ull;  if (t) { goto L_00150C88; } }
                        }
                        li(c, v0, reg(c, a2) + 1u);
                        c.r[a2].d[0] = c.r[v0].d[0] & 65535ull;
                        c.r[v0].d[0] = c.r[a2].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
                        c.budget -= 5;
                        again = c.r[v0].d[0] != 0ull;
                        if (again) { YIELD_AT(0x00150B78u); }
                    } while (again); }
                    c.budget -= 2;
                }
            }
        } else {
            li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
            c.r[a2].d[0] = 0ull;
            li(c, v0, reg(c, v0) + reg(c, s4));
            li(c, v0, ld32(reg(c, v0)));
            c.r[a1].d[0] = ld16(reg(c, v0) + 52u);
            c.r[at].d[0] = 0ll < c.r[a1].sd[0] ? 1ull : 0ull;
            c.budget -= 8;
            { const bool t = c.r[at].d[0] == 0ull; st32(sp0 + 256u, reg(c, v0));
                if (!t) {
                    li(c, a0, ld32(reg(c, v0) + 56u));
                    c.budget -= 1;
                    for (;;) {
                        c.r[v1].d[0] = c.r[a2].d[0] & 65535ull;
                        li(c, v0, reg(c, v1) << 3);
                        li(c, v0, reg(c, v0) - reg(c, v1));
                        li(c, v0, reg(c, v0) << 2);
                        li(c, s3, reg(c, a0) + reg(c, v0));
                        li(c, v0, ld32(reg(c, s3) + 20u));
                        c.budget -= 8;
                        if (c.r[v0].d[0] == 0ull) {
                            c.r[a0].d[0] = c.r[s3].d[0];
                            c.r[a1].d[0] = c.r[s6].d[0];
                            c.budget -= 4;
                            c.r[a2].d[0] = 0ull; CALL(fn::gfx_material_build_flags_from_descriptor_0013EB90, 0x00150C44u);
                            li(c, a3, ld32(sp0 + 380u));
                            c.r[a0].d[0] = c.r[s3].d[0];
                            li(c, t0, ld32(sp0 + 376u));
                            c.r[a1].d[0] = c.r[s6].d[0];
                            c.budget -= 6;
                            c.r[a2].d[0] = c.r[s8].d[0]; CALL(fn::object_dispatch_with_flags_0013EAD0, 0x00150C5Cu);
                            li(c, a1, ld32(sp0 + 256u));
                            c.budget -= 3;
                            c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::find_then_3193a0_0013EA90, 0x00150C68u);
                            c.budget -= 2;
                        } else {
                            li(c, v0, reg(c, a2) + 1u);
                            c.r[a2].d[0] = c.r[v0].d[0] & 65535ull;
                            c.r[v0].d[0] = c.r[a2].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
                            c.budget -= 5;
                            if (c.r[v0].d[0] != 0ull) { YIELD_AT(0x00150C14u); continue; }
                            c.budget -= 1;
                        }
                        break;
                    }
                }
            }
        }
    }
L_00150C88:;
    li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
    li(c, v0, reg(c, v0) + reg(c, s4));
    li(c, v0, ld32(reg(c, v0)));
    c.budget -= 5;
    { const bool t = c.r[s1].d[0] == 0ull; st16(reg(c, v0) + 50u, u16(reg(c, s5)));
        if (!t) {
            c.budget -= 2;
            if (c.r[s7].d[0] != 0ull) {
                li(c, a3, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
                c.r[v0].sd[0] = sx(0x01000000u);
                c.r[v1].d[0] = c.r[v0].d[0] | 257ull;
                c.r[a0].d[0] = ld16(reg(c, s2) + modelo_partes_base::cantidad_partes);
                c.r[a1].sd[0] = sx(0x00110000u);
                li(c, v0, reg(c, a3) + reg(c, s4));
                li(c, a2, ld32(reg(c, v0)));
                li(c, v0, reg(c, a0) << 2);
                li(c, v0, reg(c, a3) + reg(c, v0));
                li(c, a0, ld32(reg(c, v0) - 4u));
                li(c, v0, ld32(reg(c, a2) + 56u));
                li(c, a0, ld32(reg(c, a0) + 56u));
                li(c, a2, ld32(reg(c, v0)));
                st128(align16(sp0 + 160u), c.r[v0]);
                li(c, v0, ld32(sp0 + 240u));
                li(c, s3, reg(c, a0) + reg(c, v0));
                c.r[v0].d[0] = c.r[a2].d[0] & c.r[a1].d[0];
                c.r[a0].d[0] = c.r[s3].d[0];
                c.r[s5].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
                c.budget -= 21;
                c.r[a1].d[0] = c.r[s5].d[0]; CALL(fn::set_word_at_0_0013EB80, 0x00150CF8u);
                ld128(align16(sp0 + 160u), c.r[a1]);
                c.r[a3].d[0] = c.r[s5].d[0];
                li(c, a2, ld32(sp0 + 380u));
                c.budget -= 5;
                c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::model_build_vertex_streams_from_flags_0013D460, 0x00150D0Cu);
                c.r[v1].d[0] = ld16(reg(c, s2) + modelo_partes_base::cantidad_partes);
                li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
                li(c, v1, reg(c, v1) << 2);
                li(c, v0, reg(c, v0) + reg(c, v1));
                li(c, a1, ld32(reg(c, v0) - 4u));
                c.budget -= 7;
                c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::find_then_3193a0_0013EA90, 0x00150D28u);
                li(c, v0, ld32(sp0 + 240u));
                li(c, v0, reg(c, v0) + 28u);
                st32(sp0 + 240u, reg(c, v0));
                c.budget -= 3;
            }
        }
    }
    c.budget -= 2;
    if (c.r[s7].d[0] != 0ull) {
        c.budget -= 2;
        if (c.r[s8].d[0] == 0ull) {
            li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
            li(c, v1, 32u);
            li(c, v0, reg(c, v0) + reg(c, s4));
            li(c, v0, ld32(reg(c, v0)));
            c.budget -= 6;
            { const bool t = 0ull == 0ull; st16(reg(c, v0) + 48u, u16(reg(c, v1)));  if (t) { goto L_00150E18; } }
        }
    }
    c.r[v0].d[0] = ld16(reg(c, s6) + 8u);
    li(c, v1, 4u);
    c.r[v0].d[0] = c.r[v0].d[0] & 7ull;
    c.budget -= 5;
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        li(c, v1, 2u);
        c.budget -= 3;
        if (c.r[v0].d[0] != c.r[v1].d[0]) {
            li(c, v1, 1u);
            c.budget -= 3;
            if (c.r[v0].d[0] != c.r[v1].d[0]) {
                li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
                li(c, v0, reg(c, v0) + reg(c, s4));
                li(c, v0, ld32(reg(c, v0)));
                c.budget -= 5;
                st16(reg(c, v0) + 48u, u16(0u));
            } else {
                li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
                li(c, v0, reg(c, v0) + reg(c, s4));
                li(c, v0, ld32(reg(c, v0)));
                c.budget -= 5;
                st16(reg(c, v0) + 48u, u16(reg(c, v1)));
            }
        } else {
            li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
            li(c, v0, reg(c, v0) + reg(c, s4));
            li(c, v0, ld32(reg(c, v0)));
            c.budget -= 5;
            st16(reg(c, v0) + 48u, u16(reg(c, v1)));
        }
    } else {
        li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
        li(c, v0, reg(c, v0) + reg(c, s4));
        li(c, v0, ld32(reg(c, v0)));
        st16(reg(c, v0) + 48u, u16(reg(c, v1)));
        c.budget -= 4;
    }
    c.budget -= 2;
    if (c.r[s7].d[0] != 0ull) {
        c.budget -= 2;
        if (c.r[s8].d[0] != 0ull) {
            c.r[v0].d[0] = 1ull;
            st8(sp0 + 352u, u8(reg(c, v0)));
            li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
            li(c, v0, reg(c, v0) + reg(c, s4));
            li(c, v0, ld32(reg(c, v0)));
            c.r[v0].d[0] = ld16(reg(c, v0) + 48u);
            c.r[v0].d[0] = c.r[v0].d[0] & 39ull;
            st16(sp0 + 336u, u16(reg(c, v0)));
            c.r[v0].d[0] = ld16(sp0 + 336u);
            c.budget -= 11;
            if (c.r[v0].d[0] == 0ull) {
                c.r[v0].d[0] = 4ull;
                st16(sp0 + 336u, u16(reg(c, v0)));
                c.budget -= 2;
            }
        }
    }
L_00150E18:;
    ld128(align16(sp0 + 208u), c.r[v0]);
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
        li(c, v0, reg(c, v0) + reg(c, s4));
        li(c, v1, ld32(reg(c, v0)));
        c.r[v0].d[0] = ld16(reg(c, v1) + 48u);
        c.r[v0].d[0] = c.r[v0].d[0] | 16ull;
        c.budget -= 7;
        st16(reg(c, v1) + 48u, u16(reg(c, v0)));
    } else {
        li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
        li(c, v0, reg(c, v0) + reg(c, s4));
        li(c, v1, ld32(reg(c, v0)));
        c.r[v0].d[0] = ld16(reg(c, v1) + 48u);
        c.r[v0].d[0] = c.r[v0].d[0] & 65519ull;
        st16(reg(c, v1) + 48u, u16(reg(c, v0)));
        c.budget -= 6;
    }
    c.budget -= 2;
    { const bool t = c.r[s8].d[0] != 0ull;  if (t) { goto L_0015108C; } }
    c.budget -= 2;
    { const bool t = c.r[s7].d[0] != 0ull;  if (t) { goto L_0015108C; } }
    li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
    li(c, v0, reg(c, v0) + reg(c, s4));
    li(c, v1, ld32(reg(c, v0)));
    c.r[v0].d[0] = ld16(reg(c, v1) + 48u);
    c.r[v0].d[0] = c.r[v0].d[0] | 64ull;
    st16(reg(c, v1) + 48u, u16(reg(c, v0)));
    c.budget -= 6;
L_00150E80:;
    ld128(align16(sp0 + 192u), c.r[v0]);
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
        li(c, v0, reg(c, v0) + reg(c, s4));
        li(c, a0, ld32(reg(c, v0)));
        c.budget -= 5;
        c.r[a1].d[0] = 0ull; CALL(fn::child_list_set_value_call_method32_00319220, 0x00150EA0u);
        c.budget -= 2;
        li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
    } else {
        li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
        li(c, v0, reg(c, v0) + reg(c, s4));
        li(c, a0, ld32(reg(c, v0)));
        c.budget -= 5;
        c.r[a1].d[0] = 0ull | 32770ull; CALL(fn::child_list_set_value_call_method32_00319220, 0x00150EBCu);
        li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
        c.budget -= 1;
    }
    li(c, v0, reg(c, v0) + reg(c, s4));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, v0))); CALL(fn::model_part_set_blend_and_materials_001518F0, 0x00150ECCu);
    c.r[v1].d[0] = ld16(sp0 + 320u);
    li(c, v1, reg(c, v1) + 1u);
    st16(sp0 + 320u, u16(reg(c, v1)));
    c.r[a0].d[0] = ld16(sp0 + 320u);
    ld128(align16(sp0 + 224u), c.r[v1]);
    c.r[v1].d[0] = c.r[a0].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 8;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { YIELD_AT(0x00150A60u); goto L_00150A60; } }
L_00150EEC:;
    c.r[v1].d[0] = ld8(reg(c, s2) + 266u);
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.r[ra].d[0] = ld64(sp0 + 144u);
        c.budget -= 1;
        ld128(align16(sp0 + 128u), c.r[s8]);
        ld128(align16(sp0 + 112u), c.r[s7]);
        ld128(align16(sp0 + 96u), c.r[s6]);
        ld128(align16(sp0 + 80u), c.r[s5]);
        ld128(align16(sp0 + 64u), c.r[s4]);
        c.budget -= 5;
        ld128(align16(sp0 + 48u), c.r[s3]);
        ld128(align16(sp0 + 32u), c.r[s2]);
        ld128(align16(sp0 + 16u), c.r[s1]);
        ld128(align16(sp0), c.r[s0]);
        c.budget -= 6;
        RETURN_FRAME(416);
    }
    c.r[v1].d[0] = ld16(reg(c, s2) + modelo_partes_base::cantidad_partes);
    li(c, a0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
    li(c, v1, reg(c, v1) - 1u);
    c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
    li(c, v1, reg(c, v1) << 2);
    li(c, a0, reg(c, a0) + reg(c, v1));
    li(c, a0, ld32(reg(c, a0)));
    c.budget -= 9;
    if (c.r[a0].d[0] == 0ull) {
        c.r[ra].d[0] = ld64(sp0 + 144u);
        c.budget -= 1;
        ld128(align16(sp0 + 128u), c.r[s8]);
        ld128(align16(sp0 + 112u), c.r[s7]);
        ld128(align16(sp0 + 96u), c.r[s6]);
        ld128(align16(sp0 + 80u), c.r[s5]);
        ld128(align16(sp0 + 64u), c.r[s4]);
        c.budget -= 5;
        ld128(align16(sp0 + 48u), c.r[s3]);
        ld128(align16(sp0 + 32u), c.r[s2]);
        ld128(align16(sp0 + 16u), c.r[s1]);
        ld128(align16(sp0), c.r[s0]);
        c.budget -= 6;
        RETURN_FRAME(416);
    }
    c.r[v0].d[0] = ld16(reg(c, a0) + 48u);
    c.r[v0].d[0] = c.r[v0].d[0] & 65496ull;
    st16(reg(c, a0) + 48u, u16(reg(c, v0)));
    c.r[v0].d[0] = ld8(sp0 + 352u);
    c.budget -= 6;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = ld16(sp0 + 336u);
        c.r[a0].d[0] = c.r[v0].d[0];
        li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
        c.r[a0].d[0] = c.r[a0].d[0] | 128ull;
        c.r[a1].d[0] = c.r[a0].d[0] & 65535ull;
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a0, ld32(reg(c, v0)));
        c.r[v0].d[0] = ld16(reg(c, a0) + 48u);
        c.r[v0].d[0] = c.r[v0].d[0] | c.r[a1].d[0];
        c.budget -= 11;
        st16(reg(c, a0) + 48u, u16(reg(c, v0)));
    } else {
        li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a0, ld32(reg(c, v0)));
        c.r[v0].d[0] = ld16(reg(c, a0) + 48u);
        c.r[v0].d[0] = c.r[v0].d[0] | 388ull;
        st16(reg(c, a0) + 48u, u16(reg(c, v0)));
        c.budget -= 6;
    }
    li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.budget -= 4;
    li(c, a0, ld32(reg(c, v0))); CALL(fn::model_part_set_blend_and_materials_001518F0, 0x00150F88u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 144u);
    ld128(align16(sp0 + 128u), c.r[s8]);
    ld128(align16(sp0 + 112u), c.r[s7]);
    ld128(align16(sp0 + 96u), c.r[s6]);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    c.budget -= 5;
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(416);
L_0015108C:;
    li(c, v0, ld32(reg(c, s2) + modelo_partes_base::lista_partes));
    li(c, v0, reg(c, v0) + reg(c, s4));
    li(c, v1, ld32(reg(c, v0)));
    c.r[v0].d[0] = ld16(reg(c, v1) + 48u);
    c.r[v0].d[0] = c.r[v0].d[0] & 65471ull;
    c.budget -= 7;
    { const bool t = 0ull == 0ull; st16(reg(c, v1) + 48u, u16(reg(c, v0)));  if (t) { YIELD_AT(0x00150E80u); goto L_00150E80; } }
}

// ---- bloque 56 ---------------------------------------------------------------------------------------------------------

// object_copy_with_array_and_children_00151DC0(a0, a1, a2): *(a0+52) = u16(a1+52) = n; p = operator_new_array_00100480(28*n + 16) (si p != 0 llama construct_new_array_001022A0(p, 0x140000-4976, 0x140000-4816, 28, n)
// y toma su resultado como p); *(a0+56) = p; copia de *a1 a *a0: u16 +50, u16 +48 (antes en 0), 16 bytes de +16 y +64, u32 +80, +96, +100, floats +104 y +108,
// u32 +128 (si *(a0+128) != 0, *(a0+96) = *(*(a0+128)+16)); *(a0+32) = a0+64. Para i = 0..n-1 (si n > 0 con signo): call_0013d7f0_0013d460_0013D7F0(*(a0+56)+28i, *(a1+56)+28i, a2)
// y find_then_3193a0_0013EA90(*(a0+56)+28i, a0). Luego copy_two_vec4_at_offset_16_00327EB0(a0+240, a1+240), (*(*(a0+248)+12))(a0+240), copy_five_quadwords_at_offset_16_00327B00(a0+144, a1+144) y (*(*(a0+152)+12))(a0+144).
// Sin valor de retorno propio. Evidencia: traduccion. Confianza: baja.
bool object_copy_with_array_and_children(Cpu &c, std::uint32_t depth) {
    enter(c, 112, 96);
    save(c, s5, 80);
    save(c, s4, 64);
    save(c, s3, 48);
    li(c, s4, 0u);
    save(c, s2, 32);
    save(c, s1, 16);
    move(c, s2, a0);
    save(c, s0, 0);
    move(c, s1, a1);
    c.r[v0].d[0] = ld16(reg(c, a1) + 52u);
    move(c, s0, a2);
    st16(reg(c, a0) + 52u, u16(reg(c, v0)));
    c.r[s3].d[0] = ld16(reg(c, a0) + 52u);
    li(c, v0, reg(c, s3) << 3);
    li(c, v0, reg(c, v0) - reg(c, s3));
    li(c, v0, reg(c, v0) << 2);
    c.budget -= 20;
    li(c, a0, reg(c, v0) + 16u);
    CALL(fn::operator_new_array_00100480, 0x00151E10u);
    c.budget -= 2;
    move(c, s5, v0);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a1, 0x00140000u);
        li(c, a2, 0x00140000u);
        move(c, t0, s3);
        li(c, s4, 1u);
        move(c, a0, s5);
        li(c, a1, reg(c, a1) - 4976u);
        li(c, a2, reg(c, a2) - 4816u);
        c.budget -= 9;
        li(c, a3, 28u);
        CALL(fn::construct_new_array_001022A0, 0x00151F18u);
        c.budget -= 2;
        move(c, s5, v0);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x00151E18u | kUnwind;
            return true;
        }
    }
    // 0x151E18
    st32(reg(c, s2) + 56u, reg(c, s5));
    c.r[v0].d[0] = ld16(reg(c, s1) + 50u);
    st16(reg(c, s2) + 50u, u16(reg(c, v0)));
    st16(reg(c, s2) + 48u, u16(0u));
    c.r[v0].d[0] = ld16(reg(c, s1) + 48u);
    st16(reg(c, s2) + 48u, u16(reg(c, v0)));
    ld128(align16(reg(c, s1) + 16u), c.r[v0]);
    st128(align16(reg(c, s2) + 16u), c.r[v0]);
    ld128(align16(reg(c, s1) + 64u), c.r[v0]);
    st128(align16(reg(c, s2) + 64u), c.r[v0]);
    li(c, v0, ld32(reg(c, s1) + 80u));
    st32(reg(c, s2) + 80u, reg(c, v0));
    li(c, v0, ld32(reg(c, s1) + 96u));
    st32(reg(c, s2) + 96u, reg(c, v0));
    li(c, v0, ld32(reg(c, s1) + 100u));
    st32(reg(c, s2) + 100u, reg(c, v0));
    c.f[1] = ld32(reg(c, s1) + 104u);
    c.f[0] = ld32(reg(c, s1) + 108u);
    st32(reg(c, s2) + 104u, c.f[1]);
    st32(reg(c, s2) + 108u, c.f[0]);
    li(c, v0, ld32(reg(c, s1) + 128u));
    st32(reg(c, s2) + 128u, reg(c, v0));
    li(c, v0, ld32(reg(c, s2) + 128u));
    c.budget -= 25;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, ld32(reg(c, v0) + 16u));
        st32(reg(c, s2) + 96u, reg(c, v0));
        c.budget -= 2;
    }
    li(c, v0, reg(c, s2) + 64u);
    st32(reg(c, s2) + 32u, reg(c, v0));
    c.r[v0].d[0] = ld16(reg(c, s2) + 52u);
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    li(c, s4, 0u);
    if (c.r[at].d[0] == 0ull) {
        li(c, a0, reg(c, s2) + 240u);
        c.budget -= 1;
    } else {
        for (;;) {
            li(c, v1, ld32(reg(c, s2) + 56u));
            c.r[a1].d[0] = c.r[s4].d[0] & 65535ull;
            li(c, v0, ld32(reg(c, s1) + 56u));
            li(c, a0, reg(c, a1) << 3);
            li(c, a0, reg(c, a0) - reg(c, a1));
            move(c, a2, s0);
            li(c, s3, reg(c, a0) << 2);
            li(c, a0, reg(c, v1) + reg(c, s3));
            c.budget -= 10;
            li(c, a1, reg(c, v0) + reg(c, s3));
            CALL(fn::call_0013d7f0_0013d460_0013D7F0, 0x00151EC4u);
            li(c, v0, ld32(reg(c, s2) + 56u));
            move(c, a1, s2);
            c.budget -= 4;
            li(c, a0, reg(c, v0) + reg(c, s3));
            CALL(fn::find_then_3193a0_0013EA90, 0x00151ED4u);
            c.r[v0].d[0] = ld16(reg(c, s2) + 52u);
            li(c, v1, reg(c, s4) + 1u);
            c.r[s4].d[0] = c.r[v1].d[0] & 65535ull;
            c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 6;
            if (c.r[v0].d[0] != 0ull) {
                if (c.budget < 0 && preempt(c)) {
                    c.pc = 0x00151E9Cu | kUnwind;
                    return true;
                }
                continue;
            }
            break;
        }
        c.budget -= 2;
        li(c, a0, reg(c, s2) + 240u);
    }
    // 0x151F24
    c.budget -= 2;
    li(c, a1, reg(c, s1) + 240u);
    CALL(fn::copy_two_vec4_at_offset_16_00327EB0, 0x00151F2Cu);
    li(c, t9, ld32(reg(c, s2) + 248u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s2) + 240u);
    if (!jalv(c, 0x00151F3Cu, depth)) return true;
    li(c, a1, reg(c, s1) + 144u);
    c.budget -= 3;
    li(c, a0, reg(c, s2) + 144u);
    CALL(fn::copy_five_quadwords_at_offset_16_00327B00, 0x00151F48u);
    li(c, t9, ld32(reg(c, s2) + 152u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s2) + 144u);
    if (!jalv(c, 0x00151F58u, depth)) return true;
    restore_ra(c, 96);
    restore(c, s5, 80);
    restore(c, s4, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 9;
    return leave(c, 112);
}

// FUN_00151F80: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 1022A0. Evidencia: traduccion. Confianza: baja.
bool model_part_allocate_array_from_source_00151F80(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = 0ull;
    st128(align16(sp0), c.r[s0]);
    st16(reg(c, a0) + 52u, u16(reg(c, a1)));
    c.r[s0].d[0] = c.r[a0].d[0];
    c.r[s1].d[0] = ld16(reg(c, a0) + 52u);
    li(c, v0, reg(c, s1) << 3);
    li(c, v0, reg(c, v0) - reg(c, s1));
    li(c, v0, reg(c, v0) << 2);
    c.budget -= 15;
    li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x00151FBCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[a1].sd[0] = sx(0x00140000u);
            c.r[a2].sd[0] = sx(0x00140000u);
            c.r[t0].d[0] = c.r[s1].d[0];
            li(c, s2, 1u);
            c.r[a0].d[0] = c.r[s3].d[0];
            li(c, a1, reg(c, a1) - 4976u);
            li(c, a2, reg(c, a2) - 4816u);
            c.budget -= 9;
            li(c, a3, 28u); CALL(fn::construct_new_array_001022A0, 0x00152024u);
            c.budget -= 2;
            c.r[s3].d[0] = c.r[v0].d[0];
            YIELD_AT(0x00151FC4u);
        }
    }
    c.r[a0].sd[0] = sx(f32(1.0f));
    st32(reg(c, s0) + 56u, reg(c, s3));
    st32(sp0 + 80u, reg(c, a0));
    c.r[v1].d[0] = 0ull | 65535ull;
    st32(sp0 + 84u, reg(c, a0));
    st32(sp0 + 88u, reg(c, a0));
    st32(sp0 + 92u, reg(c, a0));
    ld128(align16(sp0 + 80u), c.r[a0]);
    st16(reg(c, s0) + 50u, u16(reg(c, v1)));
    st16(reg(c, s0) + 48u, u16(0u));
    li(c, v1, reg(c, s0) + 64u);
    st128(align16(reg(c, s0) + 64u), c.r[a0]);
    st32(reg(c, s0) + 80u, 0u);
    c.budget -= 15;
    st32(reg(c, s0) + 32u, reg(c, v1));
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 7;
    RETURN_FRAME(96);
}

// FUN_00152E40: *a0 = (0, 0, 0, 1) y despues *a0 = *(puntero + 16 * (a2 + cantidad - 1)), con puntero = **(a1 + 4) y
// cantidad = *(*(a1 + 4) + 8); si el puntero es 0 lee de la direccion 0. ("ultimo de un arreglo" es interpretacion.) Confianza: baja.
bool vec4_get_last_of_array(Cpu &c, std::uint32_t) {
    li(c, a1, ld32(reg(c, a1) + 4u));
    li(c, v1, ld32(reg(c, a1) + 8u));
    li(c, a1, ld32(reg(c, a1)));
    li(c, v1, reg(c, v1) - 1u);
    c.budget -= 6;
    const bool empty = c.r[a1].d[0] == 0ull;
    li(c, v1, reg(c, a2) + reg(c, v1));
    if (empty) {
        c.r[a1].d[0] = 0;
        c.budget -= 1;
    } else {
        li(c, v1, reg(c, v1) << 4);
        c.budget -= 3;
        li(c, a1, reg(c, a1) + reg(c, v1));
    }
    st32(reg(c, a0), 0u);
    li(c, v1, f32(1.0f));
    st32(reg(c, a0) + 4u, 0u);
    st32(reg(c, a0) + 8u, 0u);
    st32(reg(c, a0) + 12u, reg(c, v1));
    ld128(align16(reg(c, a1)), c.r[v1]);
    c.budget -= 8;
    const std::uint32_t back = reg(c, ra);
    st128(align16(reg(c, a0)), c.r[v1]);
    c.pc = back;
    return true;
}

// FUN_00153C50: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 147510. Evidencia: traduccion. Confianza: baja.
bool construct_box_frame_from_three_points_00153C50(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 32u); sp0 = reg(c, sp);
    c.r[t0].sd[0] = sx(f32(1.0f));
    st64(sp0 + 16u, c.r[ra].d[0]);
    st128(align16(sp0), c.r[s0]);
    st32(reg(c, a0), 0u);
    c.r[s0].d[0] = c.r[a0].d[0];
    st32(reg(c, a0) + 4u, 0u);
    li(c, v1, reg(c, s0) + marco_caja_sprite::normal);
    st32(reg(c, a0) + 8u, 0u);
    st32(reg(c, a0) + 12u, reg(c, t0));
    li(c, a0, reg(c, s0) + 16u);
    c.r[at].d[0] = c.r[a0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
    c.budget -= 14;
    if (c.r[at].d[0] != 0ull) {
        c.r[at].d[0] = c.r[a0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
        c.budget -= 3;
        if (c.r[at].d[0] != 0ull) {
            { bool again;
            do {
                st32(reg(c, a0), 0u);
                st32(reg(c, a0) + 4u, 0u);
                st32(reg(c, a0) + 8u, 0u);
                st32(reg(c, a0) + 12u, reg(c, t0));
                li(c, a0, reg(c, a0) + 16u);
                c.r[v0].d[0] = c.r[a0].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                c.budget -= 8;
                again = c.r[v0].d[0] != 0ull;
                if (again) { YIELD_AT(0x00153C94u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    ld128(align16(reg(c, a2)), c.r[v1]);
    st32(reg(c, s0) + marco_caja_sprite::normal, 0u);
    c.r[a0].d[0] = c.r[s0].d[0];
    ld128(align16(reg(c, a1)), c.r[a1]);
    st32(reg(c, s0) + marco_caja_sprite::normal + 4u, 0u);
    ld128(align16(reg(c, a3)), c.r[v0]);
    st32(reg(c, s0) + marco_caja_sprite::normal + 8u, 0u);
    c.r[a2].sd[0] = sx(f32(1.0f));
    st32(reg(c, s0) + marco_caja_sprite::normal + 12u, reg(c, a2));
    st128(align16(reg(c, s0)), c.r[a1]);
    st128(align16(reg(c, s0) + 16u), c.r[v1]);
    c.budget -= 13;
    st128(align16(reg(c, s0) + marco_caja_sprite::vertice_tercero), c.r[v0]); CALL(fn::math_build_box_frame_from_cross_00147510, 0x00153CECu);
    c.r[v0].d[0] = c.r[s0].d[0];
    c.r[ra].d[0] = ld64(sp0 + 16u);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 5;
    RETURN_FRAME(32);
}

bool vec4_get_from_child_192(Cpu &c, std::uint32_t) {
    li(c, v1, ld32(reg(c, a1) + 8u));
    ld128(align16(reg(c, v1) + 192u), c.r[v1]);
    li(c, a1, f32(1.0f));
    st32(reg(c, a0), 0u);
    st32(reg(c, a0) + 4u, 0u);
    st32(reg(c, a0) + 8u, 0u);
    st32(reg(c, a0) + 12u, reg(c, a1));
    c.budget -= 9;
    const std::uint32_t back = reg(c, ra);
    st128(align16(reg(c, a0)), c.r[v1]);
    c.pc = back;
    return true;
}

// FUN_00159F20: *(*(a0 + 8) + 192) = *a1 y llama al metodo +36 de la tabla del objeto +8 (a0 = ese objeto).
// Evidencia: traduccion. Confianza: baja.
bool child_set_vec4_192_and_notify(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 32u);
    ld128(align16(reg(c, a1)), c.r[v1]);
    st64(reg(c, sp), c.r[ra].d[0]);
    li(c, v0, ld32(reg(c, a0) + 8u));
    st128(align16(reg(c, v0) + 192u), c.r[v1]);
    li(c, a0, ld32(reg(c, a0) + 8u));
    li(c, t9, ld32(reg(c, a0) + 8u));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 10;
    VCALL(0x00159F48u);
    restore_ra(c, 0);
    c.budget -= 3;
    return leave(c, 32);
}

// ---- bloque 31 ---------------------------------------------------------------------------------------------------------

// FUN_0015A3D0: si (int16)u16(a0+74) != 0 llama sprite_fade_tick_and_repeat_count_0015A110. Con v = *(*a0+256): si u8(v+8) != 0 termina. Si no, si u8(a0+76) != 0:
// calcula con vec4_transform_mat4_003239D0(sp+64, sp+96, a2) una Vec4 a partir de *(a0+4)+112; compara el float en sp+104 con 0.0 (si es menor
// lo reemplaza por el float de gp-32564), llama sprite_set_depth_0014C5F0(*(a0+8)) con f12 = ese float y *(*(*(a0+8)+8)+36)(*(a0+8)). Luego llama
// *(*(a0+24)+16)(a0+16, a1) y, si 0 < (int16)u16(a0+72), ejecuta *(*(*(a0+8)+8)+16)(*(a0+8), a1) con un contador i desde 0, y repite mientras i+1 < (int16)u16(a0+72) (ese limite se relee en cada vuelta; el cuerpo corre al menos una vez).
// Evidencia: traduccion. Confianza: baja.
bool object_dispatch_by_flag_and_repeat(Cpu &c, std::uint32_t depth) {
    enter(c, 112, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    move(c, s2, a0);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a1);
    c.r[v1].sd[0] = i16(ld16(reg(c, a0) + 74u));
    c.budget -= 10;
    move(c, s0, a2);
    auto epilogue = [&]() {
        restore(c, s2, 32);
        restore(c, s1, 16);
        restore(c, s0, 0);
        c.budget -= 5;
        return leave(c, 112);
    };
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        CALL(fn::sprite_fade_tick_and_repeat_count_0015A110, 0x0015A44Cu);
        c.budget -= 2;
        li(c, v1, ld32(reg(c, s2)));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0015A3FCu | kUnwind;
            return true;
        }
    } else {
        li(c, v1, ld32(reg(c, s2)));
        c.budget -= 1;
    }
    li(c, v1, ld32(reg(c, v1) + 256u));
    c.r[v1].d[0] = ld8(reg(c, v1) + 8u);
    c.budget -= 4;
    if (c.r[v1].d[0] != 0ull) {
        restore_ra(c, 48);
        c.budget -= 1;
        return epilogue();
    }
    c.r[v0].d[0] = ld8(reg(c, s2) + 76u);
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, ld32(reg(c, s2) + 4u));
        move(c, a2, s0);
        li(c, s0, t + 104u);
        li(c, v0, f32(1.0f));
        li(c, a0, t + 64u);
        li(c, a1, t + 96u);
        st32(t + 108u, reg(c, v0));
        st32(t + 96u, 0u);
        st32(t + 100u, 0u);
        st32(reg(c, s0), 0u);
        ld128(align16(reg(c, v1) + 112u), c.r[v0]);
        c.budget -= 13;
        st128(align16(t + 96u), c.r[v0]);
        CALL(fn::vec4_transform_mat4_003239D0, 0x0015A488u);
        ld128(align16(t + 64u), c.r[v1]);
        move(c, v0, s0);
        c.f[1] = 0u;
        st128(align16(t + 96u), c.r[v1]);
        c.f[0] = ld32(reg(c, v0));
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 8;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.f[0] = ld32(reg(c, gp) - 32564u);
            c.budget -= 3;
            st32(reg(c, s0), c.f[0]);
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x0015A4A8u | kUnwind;
                return true;
            }
        }
        li(c, a0, ld32(reg(c, s2) + 8u));
        c.budget -= 3;
        c.f[12] = ld32(reg(c, v0));
        CALL(fn::sprite_set_depth_0014C5F0, 0x0015A4B4u);
        li(c, a0, ld32(reg(c, s2) + 8u));
        li(c, t9, ld32(reg(c, a0) + 8u));
        li(c, t9, ld32(reg(c, t9) + 36u));
        c.budget -= 5;
        if (!jalv(c, 0x0015A4C8u, depth)) return true;
        c.budget -= 2;
        li(c, t9, ld32(reg(c, s2) + 24u));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0015A41Cu | kUnwind;
            return true;
        }
    } else {
        li(c, t9, ld32(reg(c, s2) + 24u));
        c.budget -= 1;
    }
    li(c, a0, reg(c, s2) + 16u);
    li(c, t9, ld32(reg(c, t9) + 16u));
    c.budget -= 4;
    move(c, a1, s1);
    if (!jalv(c, 0x0015A42Cu, depth)) return true;
    c.r[v1].sd[0] = i16(ld16(reg(c, s2) + 72u));
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    li(c, s0, 0u);
    if (c.r[v1].d[0] != 0ull) {
        for (;;) {
            li(c, a0, ld32(reg(c, s2) + 8u));
            li(c, t9, ld32(reg(c, a0) + 8u));
            li(c, t9, ld32(reg(c, t9) + 16u));
            c.budget -= 5;
            move(c, a1, s1);
            if (!jalv(c, 0x0015A4F0u, depth)) return true;
            c.r[v1].sd[0] = i16(ld16(reg(c, s2) + 72u));
            li(c, s0, reg(c, s0) + 1u);
            c.r[v1].d[0] = c.r[s0].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
            c.budget -= 5;
            if (c.r[v1].d[0] != 0ull) {
                if (c.budget < 0 && preempt(c)) {
                    c.pc = 0x0015A4DCu | kUnwind;
                    return true;
                }
                continue;
            }
            c.budget -= 2;
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x0015A43Cu | kUnwind;
                return true;
            }
            break;
        }
    }
    c.budget -= 2;
    restore_ra(c, 48);
    return epilogue();
}

// FUN_00188330: toma el objeto *a0, copia floats (+368 a +96, +372 a +100), guarda las diferencias (+376 - +368 en +304,
// +380 - +372 en +308), copia el Vec4 +48 a +320 y llama a metodos virtuales del objeto +72 (+36 con a0 = obj + 64, y si
// task_finish_state_after_2_frames_0013EE30(*(obj + 76)) no devuelve 1, +112 con a1 = a1). Evidencia: traduccion. Confianza: baja.
bool object_update_float_diffs_and_notify(Cpu &c, std::uint32_t depth) {
    enter(c, 48, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    move(c, s1, a1);
    li(c, s0, ld32(reg(c, a0)));
    c.f[0] = ld32(reg(c, s0) + 368u);
    st32(reg(c, s0) + 96u, c.f[0]);
    c.f[0] = ld32(reg(c, s0) + 372u);
    st32(reg(c, s0) + 100u, c.f[0]);
    c.f[1] = ld32(reg(c, s0) + 376u);
    c.f[0] = ld32(reg(c, s0) + 368u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, s0) + 304u, c.f[0]);
    c.f[1] = ld32(reg(c, s0) + 380u);
    c.f[0] = ld32(reg(c, s0) + 372u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, s0) + 308u, c.f[0]);
    ld128(align16(reg(c, s0) + 48u), c.r[v0]);
    st128(align16(reg(c, s0) + 320u), c.r[v0]);
    li(c, t9, ld32(reg(c, s0) + 72u));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 24;
    li(c, a0, reg(c, s0) + 64u);
    if (!jalv(c, 0x00188390u, depth)) return true;
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s0) + 76u));
    CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x00188398u);
    li(c, v1, 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        li(c, t9, ld32(reg(c, s0) + 72u));
        move(c, a1, s1);
        li(c, t9, ld32(reg(c, t9) + 112u));
        c.budget -= 5;
        li(c, a0, reg(c, s0) + 64u);
        if (!jalv(c, 0x001883C0u, depth)) return true;
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x001883A4u | kUnwind;
            return true;
        }
    }
    c.budget -= 2;
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 4;
    return leave(c, 48);
}

// FUN_00188430: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool init_record_from_vec4_offset_320_00188430(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    li(c, v1, ld32(reg(c, a1)));
    ld128(align16(reg(c, v1) + 320u), c.r[v1]);
    c.r[a1].sd[0] = sx(f32(1.0f));
    st32(reg(c, a0), 0u);
    st32(reg(c, a0) + 4u, 0u);
    st32(reg(c, a0) + 8u, 0u);
    st32(reg(c, a0) + 12u, reg(c, a1));
    c.budget -= 9;
    { const std::uint32_t to = reg(c, ra); st128(align16(reg(c, a0)), c.r[v1]);  c.pc = to; return true; }
}

// FUN_00188460: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool store_vec4_320_call_method_36_00188460(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 32u); sp0 = reg(c, sp);
    ld128(align16(reg(c, a1)), c.r[v1]);
    st64(sp0, c.r[ra].d[0]);
    li(c, v0, ld32(reg(c, a0)));
    st128(align16(reg(c, v0) + 320u), c.r[v1]);
    li(c, v0, ld32(reg(c, a0)));
    li(c, t9, ld32(reg(c, v0) + 72u));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 10;
    li(c, a0, reg(c, v0) + 64u); VCALL(0x00188488u);
    c.r[ra].d[0] = ld64(sp0);
    c.budget -= 3;
    RETURN_FRAME(32);
}

// ---- bloque 70 ---------------------------------------------------------------------------------------------------------

// screen_fade_update_00188AC0(a0, f12): x = (0.0 + a0[0]) + a0[1] * f12 (FPU, madd); *(a0) = x. Si x < 1.0 (comparacion `<`): para i = 0..3, con u = *(a0+32+4i) y v = *(a0+16+4i):
// f12 = (0.0 + u) + x * (v - u) (madd) y llama set_float_at_0_0015F040, set_float_at_4_0015F030, set_float_at_8_0015F020 o set_float_at_12_0015F010 con a0+48 segun i = 0, 1, 2 o 3. Si no (x >= 1.0): *(a0) = 1.0 (el f0 inicial) y copia
// 16 bytes de a0+16 a a0+48. En ambos casos despues: *(a0+96) = *(a0+368), *(a0+100) = *(a0+372), *(a0+304) = *(a0+376) - *(a0+368), *(a0+308) = *(a0+380) - *(a0+372),
// copia 16 bytes de a0+48 a a0+320 y llama (*(*(a0+72)+36))(a0+64). Sin valor de retorno propio. Evidencia: traduccion. Confianza: baja.
bool screen_fade_update_00188AC0(Cpu &c, std::uint32_t depth) {
    enter(c, 48, 32);
    li(c, v0, f32(1.0f));
    c.f[1] = 0u;
    save(c, s1, 16);
    c.f[0] = reg(c, v0);
    save(c, s0, 0);
    move(c, s1, a0);
    c.f[2] = ld32(reg(c, a0));
    c.f[3] = ld32(reg(c, a0) + 4u);
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[12]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 15;
    st32(reg(c, a0), c.f[1]);
    if ((c.fcr31 & kFpuCondition) != 0) {
        li(c, s0, 0u);
        c.budget -= 1;
        // Selecciona ld32(s1 + off[i]) para i = 0..3 con los budgets de la cadena de comparaciones.
        auto sel = [&](int fd, std::uint32_t o0, std::uint32_t o1, std::uint32_t o2, std::uint32_t o3) {
            const std::uint64_t i = c.r[s0].d[0];
            li(c, v0, 3u);
            c.budget -= 4;
            if (i == 3ull) {
                c.f[fd] = ld32(reg(c, s1) + o3);
                c.budget -= 2;
                return;
            }
            li(c, v0, 2u);
            c.budget -= 3;
            if (i == 2ull) {
                c.budget -= 2;
                c.f[fd] = ld32(reg(c, s1) + o2);
                return;
            }
            li(c, v0, 1u);
            c.budget -= 3;
            if (i == 1ull) {
                c.budget -= 2;
                c.f[fd] = ld32(reg(c, s1) + o1);
                return;
            }
            c.budget -= 2;
            if (i == 0ull) {
                c.budget -= 2;
                c.f[fd] = ld32(reg(c, s1) + o0);
                return;
            }
            c.budget -= 2;
        };
        for (;;) {
            // 0x188B00
            c.f[3] = 0u;
            sel(3, 32u, 36u, 40u, 44u);
            c.f[0] = 0u;
            sel(0, 16u, 20u, 24u, 28u);
            li(c, v0, 3u);
            c.f[1] = fp::ee::sub(c.fcr31, c.f[0], c.f[3]);
            c.f[0] = 0u;
            c.f[2] = ld32(reg(c, s1));
            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[3]);
            c.budget -= 7;
            c.f[12] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[1]);
            const std::uint64_t i = c.r[s0].d[0];
            if (i == 3ull) {
                c.budget -= 2;
                li(c, a0, reg(c, s1) + fundido_pantalla::color_actual);
                CALL(fn::set_float_at_12_0015F010, 0x00188C30u);
            } else {
                li(c, v0, 2u);
                c.budget -= 3;
                if (i == 2ull) {
                    c.budget -= 2;
                    li(c, a0, reg(c, s1) + fundido_pantalla::color_actual);
                    CALL(fn::set_float_at_8_0015F020, 0x00188C20u);
                    c.budget -= 2;
                } else {
                    li(c, v0, 1u);
                    c.budget -= 3;
                    if (i == 1ull) {
                        c.budget -= 2;
                        li(c, a0, reg(c, s1) + fundido_pantalla::color_actual);
                        CALL(fn::set_float_at_4_0015F030, 0x00188C10u);
                        c.budget -= 2;
                    } else {
                        c.budget -= 2;
                        if (i == 0ull) {
                            c.budget -= 2;
                            li(c, a0, reg(c, s1) + fundido_pantalla::color_actual);
                            CALL(fn::set_float_at_0_0015F040, 0x00188C00u);
                            c.budget -= 2;
                        } else {
                            c.budget -= 2;
                        }
                    }
                }
            }
            // 0x188C30
            li(c, s0, reg(c, s0) + 1u);
            c.r[v0].d[0] = c.r[s0].sd[0] < 4ll ? 1ull : 0ull;
            c.budget -= 4;
            if (c.r[v0].d[0] != 0ull) {
                if (c.budget < 0 && preempt(c)) {
                    c.pc = 0x00188B00u | kUnwind;
                    return true;
                }
                continue;
            }
            break;
        }
    } else {
        // 0x188C90
        st32(reg(c, s1), c.f[0]);
        ld128(align16(reg(c, s1) + fundido_pantalla::color_destino), c.r[v0]);
        c.budget -= 4;
        st128(align16(reg(c, s1) + fundido_pantalla::color_actual), c.r[v0]);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x00188C40u | kUnwind;
            return true;
        }
    }
    // 0x188C40
    c.f[0] = ld32(reg(c, s1) + fundido_pantalla::rect_izquierda);
    st32(reg(c, s1) + fundido_pantalla::sprite_x, c.f[0]);
    c.f[0] = ld32(reg(c, s1) + fundido_pantalla::rect_arriba);
    st32(reg(c, s1) + fundido_pantalla::sprite_y, c.f[0]);
    c.f[1] = ld32(reg(c, s1) + fundido_pantalla::rect_derecha);
    c.f[0] = ld32(reg(c, s1) + fundido_pantalla::rect_izquierda);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, s1) + fundido_pantalla::sprite_ancho, c.f[0]);
    c.f[1] = ld32(reg(c, s1) + fundido_pantalla::rect_abajo);
    c.f[0] = ld32(reg(c, s1) + fundido_pantalla::rect_arriba);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, s1) + fundido_pantalla::sprite_alto, c.f[0]);
    ld128(align16(reg(c, s1) + fundido_pantalla::color_actual), c.r[v0]);
    st128(align16(reg(c, s1) + fundido_pantalla::color_sprite), c.r[v0]);
    li(c, t9, ld32(reg(c, s1) + fundido_pantalla::tabla_virtual_sprite));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 18;
    li(c, a0, reg(c, s1) + fundido_pantalla::sprite_fundido);
    if (!jalv(c, 0x00188C88u, depth)) return true;
    c.budget -= 2;
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 4;
    return leave(c, 48);
}

// FUN_00188CB0: como object_update_rect_and_notify pero antes reinicia filas del objeto a0 (+0 = 0, +4 = f12, +16 = (1,1,1,1),
// +32 y +48 = (1, 1, 1, 0)) y despues llama al metodo virtual +8 del objeto +388 con a1 = a1. Evidencia: traduccion. Confianza: baja.
bool object_reset_rows_update_float_diffs_and_notify(Cpu &c, std::uint32_t depth) {
    enter(c, 80, 32);
    li(c, v0, f32(1.0f));
    save(c, s1, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a0);
    ld128(align16(reg(c, s1) + 48u), c.r[v1]);
    move(c, s0, a1);
    st32(t + 76u, 0u);
    st32(t + 64u, reg(c, v0));
    st32(t + 68u, reg(c, v0));
    st32(t + 72u, reg(c, v0));
    st32(t + 48u, reg(c, v0));
    st128(align16(reg(c, s1) + 32u), c.r[v1]);
    ld128(align16(t + 64u), c.r[v1]);
    st32(reg(c, a0), 0u);
    st32(t + 52u, reg(c, v0));
    st32(t + 56u, reg(c, v0));
    st32(t + 60u, reg(c, v0));
    ld128(align16(t + 48u), c.r[v0]);
    st128(align16(reg(c, s1) + 48u), c.r[v1]);
    st128(align16(reg(c, s1) + 32u), c.r[v1]);
    st32(reg(c, a0), 0u);
    st128(align16(reg(c, s1) + 16u), c.r[v0]);
    st32(reg(c, a0) + 4u, c.f[12]);
    c.f[0] = ld32(reg(c, a0) + 368u);
    st32(reg(c, a0) + 96u, c.f[0]);
    c.f[0] = ld32(reg(c, a0) + 372u);
    st32(reg(c, a0) + 100u, c.f[0]);
    c.f[1] = ld32(reg(c, a0) + 376u);
    c.f[0] = ld32(reg(c, a0) + 368u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, a0) + 304u, c.f[0]);
    c.f[1] = ld32(reg(c, a0) + 380u);
    c.f[0] = ld32(reg(c, a0) + 372u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, a0) + 308u, c.f[0]);
    ld128(align16(reg(c, s1) + 48u), c.r[v0]);
    st128(align16(reg(c, s1) + 320u), c.r[v0]);
    li(c, t9, ld32(reg(c, s1) + 72u));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 43;
    li(c, a0, reg(c, s1) + 64u);
    if (!jalv(c, 0x00188D5Cu, depth)) return true;
    li(c, t9, ld32(reg(c, s1) + 388u));
    move(c, a1, s0);
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 5;
    move(c, a0, s1);
    if (!jalv(c, 0x00188D70u, depth)) return true;
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 80);
}

// FUN_00188D90: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 13EE30; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool window_box_reset_position_and_draw_00188D90(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    st64(sp0 + 32u, c.r[ra].d[0]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    c.f[0] = ld32(reg(c, a0) + caja_ventana::origen_x);
    c.r[s0].d[0] = c.r[a1].d[0];
    st32(reg(c, a0) + caja_ventana::posicion_x, c.f[0]);
    c.f[0] = ld32(reg(c, a0) + caja_ventana::origen_y);
    st32(reg(c, a0) + caja_ventana::posicion_y, c.f[0]);
    c.f[1] = ld32(reg(c, a0) + caja_ventana::destino_x);
    c.f[0] = ld32(reg(c, a0) + caja_ventana::origen_x);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, a0) + caja_ventana::diferencia_x, c.f[0]);
    c.f[1] = ld32(reg(c, a0) + caja_ventana::destino_y);
    c.f[0] = ld32(reg(c, a0) + caja_ventana::origen_y);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, a0) + caja_ventana::diferencia_y, c.f[0]);
    ld128(align16(reg(c, s1) + caja_ventana::color_actual_r), c.r[v0]);
    st128(align16(reg(c, s1) + caja_ventana::color_rectangulo), c.r[v0]);
    li(c, t9, ld32(reg(c, s1) + caja_ventana::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 24;
    li(c, a0, reg(c, s1) + caja_ventana::rectangulo_hijo); VCALL(0x00188DF0u);
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s1) + caja_ventana::tarea_asociada)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x00188DF8u);
    li(c, v1, 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] != c.r[v1].d[0]) {
        li(c, t9, ld32(reg(c, s1) + caja_ventana::tabla_virtual));
        c.r[a1].d[0] = c.r[s0].d[0];
        li(c, t9, ld32(reg(c, t9) + 112u));
        c.budget -= 5;
        li(c, a0, reg(c, s1) + caja_ventana::rectangulo_hijo); VCALL(0x00188E20u);
        c.budget -= 2;
        YIELD_AT(0x00188E04u);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 32u);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 4;
    RETURN_FRAME(48);
}

// Cola comun de object_reset_rows_update_float_diffs_b_00188E40 y screen_fade_start_00188F20 (igual que la de object_reset_rows_update_float_diffs_and_notify): +4 = f12, copia y
// diferencias de floats, Vec4 +48 a +320, metodo virtual +36 del objeto +72 y metodo +8 del objeto +388 con a1 = s0.
static bool update_float_diffs_tail(Cpu &c, std::uint32_t depth, std::uint32_t back1, std::uint32_t back2) {
    st32(reg(c, a0) + 4u, c.f[12]);
    c.f[0] = ld32(reg(c, a0) + 368u);
    st32(reg(c, a0) + 96u, c.f[0]);
    c.f[0] = ld32(reg(c, a0) + 372u);
    st32(reg(c, a0) + 100u, c.f[0]);
    c.f[1] = ld32(reg(c, a0) + 376u);
    c.f[0] = ld32(reg(c, a0) + 368u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, a0) + 304u, c.f[0]);
    c.f[1] = ld32(reg(c, a0) + 380u);
    c.f[0] = ld32(reg(c, a0) + 372u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, a0) + 308u, c.f[0]);
    ld128(align16(reg(c, s1) + 48u), c.r[v0]);
    st128(align16(reg(c, s1) + 320u), c.r[v0]);
    li(c, t9, ld32(reg(c, s1) + 72u));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 43;
    li(c, a0, reg(c, s1) + 64u);
    if (!jalv(c, back1, depth)) return true;
    li(c, t9, ld32(reg(c, s1) + 388u));
    move(c, a1, s0);
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 5;
    move(c, a0, s1);
    if (!jalv(c, back2, depth)) return true;
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 80);
}

// FUN_00188E40: igual que object_reset_rows_update_float_diffs_and_notify_00188CB0 con +32 y +48 en (1, 1, 1, 1) y +16 en (1, 1, 1, 0). Evidencia: traduccion. Confianza: baja.
bool object_reset_rows_update_float_diffs_b(Cpu &c, std::uint32_t depth) {
    enter(c, 80, 32);
    li(c, v0, f32(1.0f));
    save(c, s1, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a0);
    ld128(align16(reg(c, s1) + 48u), c.r[v1]);
    move(c, s0, a1);
    st32(t + 64u, reg(c, v0));
    st32(t + 68u, reg(c, v0));
    st32(t + 72u, reg(c, v0));
    st32(t + 76u, reg(c, v0));
    st32(t + 60u, 0u);
    st128(align16(reg(c, s1) + 32u), c.r[v1]);
    ld128(align16(t + 64u), c.r[v1]);
    st32(reg(c, a0), 0u);
    st32(t + 48u, reg(c, v0));
    st32(t + 52u, reg(c, v0));
    st32(t + 56u, reg(c, v0));
    ld128(align16(t + 48u), c.r[v0]);
    st128(align16(reg(c, s1) + 48u), c.r[v1]);
    st128(align16(reg(c, s1) + 32u), c.r[v1]);
    st32(reg(c, a0), 0u);
    st128(align16(reg(c, s1) + 16u), c.r[v0]);
    return update_float_diffs_tail(c, depth, 0x00188EECu, 0x00188F00u);
}

// FUN_00188F20: igual con +32 en el Vec4 +48 original, +48 y +32 en (0, 0, 0, 1) y +16 en (0, 0, 0, 0). Confianza: baja.
bool screen_fade_start_00188F20(Cpu &c, std::uint32_t depth) {
    enter(c, 80, 32);
    li(c, v0, f32(1.0f));
    save(c, s1, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a0);
    move(c, s0, a1);
    st32(t + 64u, 0u);
    ld128(align16(reg(c, s1) + fundido_pantalla_inicio::color_actual), c.r[a1]);
    st32(t + 68u, 0u);
    st32(t + 72u, 0u);
    st32(t + 76u, 0u);
    ld128(align16(t + 64u), c.r[v1]);
    st32(t + 60u, reg(c, v0));
    st128(align16(reg(c, s1) + fundido_pantalla_inicio::color_origen), c.r[a1]);
    st32(reg(c, a0), 0u);
    st32(t + 48u, 0u);
    st32(t + 52u, 0u);
    st32(t + 56u, 0u);
    st128(align16(reg(c, s1) + fundido_pantalla_inicio::color_actual), c.r[v1]);
    st128(align16(reg(c, s1) + fundido_pantalla_inicio::color_origen), c.r[v1]);
    ld128(align16(t + 48u), c.r[v0]);
    st32(reg(c, a0), 0u);
    st128(align16(reg(c, s1) + fundido_pantalla_inicio::color_destino), c.r[v0]);
    return update_float_diffs_tail(c, depth, 0x00188FCCu, 0x00188FE0u);
}

// FUN_00189000: deja el objeto a0 con +0 = 0, +4 = f12 (resto de la fila 0 en 0), +16 = 0, +32 y +48 = (0, 0, 0, 1) y llama al
// metodo +8 de la tabla del objeto +388 (el +32 recibe antes la fila +48, pero se pisa). Confianza: baja.
bool object_reset_rows_and_notify(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 48u);
    const std::uint32_t t = reg(c, sp);
    li(c, v0, f32(1.0f));
    st64(t, c.r[ra].d[0]);
    ld128(align16(reg(c, a0) + 48u), c.r[a2]);
    st32(t + 32u, 0u);
    st32(t + 36u, 0u);
    st32(t + 44u, reg(c, v0));
    st32(t + 40u, 0u);
    ld128(align16(t + 32u), c.r[v1]);
    st128(align16(reg(c, a0) + 32u), c.r[a2]);
    st32(reg(c, a0), 0u);
    st32(t + 16u, 0u);
    st32(t + 20u, 0u);
    st32(t + 24u, 0u);
    st32(t + 28u, 0u);
    st128(align16(reg(c, a0) + 48u), c.r[v1]);
    st128(align16(reg(c, a0) + 32u), c.r[v1]);
    ld128(align16(t + 16u), c.r[v0]);
    st32(reg(c, a0), 0u);
    st128(align16(reg(c, a0) + 16u), c.r[v0]);
    st32(reg(c, a0) + 4u, c.f[12]);
    li(c, t9, ld32(reg(c, a0) + 388u));
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 25;
    VCALL(0x00189064u);
    restore_ra(c, 0);
    c.budget -= 3;
    return leave(c, 48);
}

// FUN_00189070: inicializa el objeto a0: +0 y +4 = 0.05f (0x3D4CCCCD), Vec4 (0, 0, 0, 1) en +16 y +48, cuatro floats (+368..+380)
// desde enteros del bloque *(gp-28672) (+48, +52 y sus sumas con +56 y +60). Si el byte +384 es 0 llama a un puntero a funcion (+20)
// del objeto de +72 y lo pone a 1. Despues llama sprite_set_depth_0014C5F0(a0+64) con f12 = 0x4B7FFFFA, copia +368/+372 a +96/+100, guarda
// diferencias en +304/+308, copia el Vec4 de +48 a +320 y llama a la funcion en +36 del mismo objeto. Evidencia: traduccion (cvt_s_w).
// Confianza: baja.
bool object_init_rect_from_global(Cpu &c, std::uint32_t depth) {
    enter(c, 48, 16);
    c.r[v0].sd[0] = i32(0x3D4C0000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.05f
    li(c, v0, f32(1.0f));
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    st32(t + 32u, 0u);
    move(c, s0, a0);
    st32(t + 36u, 0u);
    st32(t + 40u, 0u);
    st32(t + 44u, reg(c, v0));
    ld128(align16(t + 32u), c.r[v0]);
    st32(reg(c, a0) + 4u, reg(c, v1));
    st32(reg(c, a0), reg(c, v1));
    st128(align16(reg(c, s0) + 48u), c.r[v0]);
    st128(align16(reg(c, s0) + 16u), c.r[v0]);
    li(c, a1, ld32(reg(c, gp) - gp_::puntero_contexto_grafico));
    c.f[0] = ld32(reg(c, a1) + 48u);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    st32(reg(c, a0) + 368u, c.f[0]);
    c.f[0] = ld32(reg(c, a1) + 52u);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    st32(reg(c, a0) + 372u, c.f[0]);
    li(c, v1, ld32(reg(c, a1) + 48u));
    li(c, v0, ld32(reg(c, a1) + 56u));
    li(c, v0, reg(c, v1) + reg(c, v0));
    c.f[0] = reg(c, v0);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    st32(reg(c, a0) + 376u, c.f[0]);
    li(c, v1, ld32(reg(c, a1) + 52u));
    li(c, v0, ld32(reg(c, a1) + 60u));
    li(c, v0, reg(c, v1) + reg(c, v0));
    c.f[0] = reg(c, v0);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    st32(reg(c, a0) + 380u, c.f[0]);
    c.r[v0].d[0] = ld8(reg(c, a0) + 384u);
    c.budget -= 40;
    if (c.r[v0].d[0] == 0ull) {
        li(c, t9, ld32(reg(c, s0) + 72u));
        li(c, t9, ld32(reg(c, t9) + 20u));
        c.budget -= 4;
        li(c, a0, reg(c, s0) + 64u);
        if (!jalv(c, 0x00189184u, depth)) return true;
        li(c, v0, 1u);
        c.budget -= 3;
        st8(reg(c, s0) + 384u, u8(reg(c, v0)));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x00189110u | kUnwind;
            return true;
        }
    }
    c.r[v0].sd[0] = i32(0x4B7F0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 65530ull;  // = 16777210.0f
    c.f[12] = reg(c, v0);
    c.budget -= 5;
    li(c, a0, reg(c, s0) + 64u);
    CALL(fn::sprite_set_depth_0014C5F0, 0x00189124u);
    c.f[0] = ld32(reg(c, s0) + 368u);
    st32(reg(c, s0) + 96u, c.f[0]);
    c.f[0] = ld32(reg(c, s0) + 372u);
    st32(reg(c, s0) + 100u, c.f[0]);
    c.f[1] = ld32(reg(c, s0) + 376u);
    c.f[0] = ld32(reg(c, s0) + 368u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, s0) + 304u, c.f[0]);
    c.f[1] = ld32(reg(c, s0) + 380u);
    c.f[0] = ld32(reg(c, s0) + 372u);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, s0) + 308u, c.f[0]);
    ld128(align16(reg(c, s0) + 48u), c.r[v0]);
    st128(align16(reg(c, s0) + 320u), c.r[v0]);
    li(c, t9, ld32(reg(c, s0) + 72u));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 18;
    li(c, a0, reg(c, s0) + 64u);
    if (!jalv(c, 0x0018916Cu, depth)) return true;
    c.budget -= 2;
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 3;
    return leave(c, 48);
}

// FUN_00220080: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 1022A0, 2202F0, 327AB0, 327DF0, 327E20, 327E60; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool merged_model_init_parts_and_gs_state_00220080(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 176u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    c.budget -= 5;
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a2].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    li(c, v0, reg(c, s3) << 7);
    st128(align16(sp0), c.r[s0]);
    c.r[s2].d[0] = c.r[a3].d[0];
    st32(reg(c, a0) + objeto_base_desmontable::cantidad_partes, reg(c, s3));
    c.r[s0].d[0] = 0ull;
    c.budget -= 15;
    li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x002200D0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[a1].sd[0] = sx(0x00220000u);
            c.r[a2].sd[0] = sx(0x00220000u);
            li(c, s0, 1u);
            c.r[a0].d[0] = c.r[s1].d[0];
            li(c, a1, reg(c, a1) + 576u);
            li(c, a2, reg(c, a2));
            li(c, a3, 128u);
            c.budget -= 9;
            c.r[t0].d[0] = c.r[s3].d[0]; CALL(fn::construct_new_array_001022A0, 0x00220188u);
            c.budget -= 2;
            c.r[s1].d[0] = c.r[v0].d[0];
            YIELD_AT(0x002200D8u);
        }
    }
    st32(reg(c, s5) + objeto_base_desmontable::partes, reg(c, s1));
    c.r[at].d[0] = 0ll < c.r[s3].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s1].d[0] = 0ull;
        if (!t) {
            c.r[s0].d[0] = 0ull;
            li(c, s6, sp0 + 164u);
            li(c, s7, sp0 + 168u);
            li(c, s8, sp0 + 172u);
            c.budget -= 4;
            { bool again;
            do {
                li(c, a0, ld32(reg(c, s5) + objeto_base_desmontable::partes));
                c.r[v1].sd[0] = sx(f32(1.0f));
                c.r[v0].sd[0] = sx(f32(0.25f));
                st32(sp0 + 160u, reg(c, v1));
                st32(reg(c, s8), reg(c, v0));
                li(c, a3, 1u);
                st32(reg(c, s6), reg(c, v1));
                c.r[a1].d[0] = c.r[s4].d[0];
                st32(reg(c, s7), reg(c, v1));
                c.r[a2].d[0] = c.r[s2].d[0];
                ld128(align16(sp0 + 160u), c.r[v1]);
                li(c, a0, reg(c, a0) + reg(c, s0));
                st8(reg(c, a0) + 56u, u8(reg(c, a3)));
                li(c, v0, reg(c, a0) + 64u);
                st16(reg(c, a0) + 48u, u16(0u));
                st128(align16(reg(c, a0) + 64u), c.r[v1]);
                st32(reg(c, a0) + 60u, 0u);
                st32(reg(c, a0) + 80u, 0u);
                st32(reg(c, a0) + 96u, 0u);
                c.budget -= 21;
                st32(reg(c, a0) + 32u, reg(c, v0)); CALL(fn::model_merged_part_build_materials_002202F0, 0x0022014Cu);
                li(c, s1, reg(c, s1) + 1u);
                c.r[v0].d[0] = c.r[s1].sd[0] < c.r[s3].sd[0] ? 1ull : 0ull;
                c.budget -= 4;
                again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 128u);
                if (again) { YIELD_AT(0x002200F8u); }
            } while (again); }
            c.budget -= 2;
            li(c, a2, 1u);
        } else {
            li(c, a2, 1u);
            c.budget -= 1;
        }
    }
    li(c, a0, reg(c, s5) + objeto_base_desmontable::objeto_mezcla_alfa);
    c.r[a1].d[0] = 0ull;
    c.r[a3].d[0] = 0ull;
    c.r[t0].d[0] = c.r[a2].d[0];
    c.budget -= 6;
    c.r[t1].d[0] = 0ull; CALL(fn::set_gs_alpha_blend_fields_00327AB0, 0x002201ACu);
    li(c, t9, ld32(reg(c, s5) + objeto_base_desmontable::tabla_virtual_mezcla));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s5) + objeto_base_desmontable::objeto_mezcla_alfa); VCALL(0x002201BCu);
    li(c, a0, reg(c, s5) + objeto_base_desmontable::paquete_prueba_pixel);
    li(c, a1, 1u);
    li(c, a2, 5u);
    li(c, a3, 120u);
    c.budget -= 6;
    li(c, t0, 3u); CALL(fn::set_gs_alpha_test_fields_00327E60, 0x002201D4u);
    li(c, a0, reg(c, s5) + objeto_base_desmontable::paquete_prueba_pixel);
    c.r[a1].d[0] = 0ull;
    c.budget -= 4;
    c.r[a2].d[0] = 0ull; CALL(fn::set_gs_destination_alpha_test_00327E20, 0x002201E4u);
    li(c, a0, reg(c, s5) + objeto_base_desmontable::paquete_prueba_pixel);
    li(c, a1, 1u);
    c.budget -= 4;
    li(c, a2, 2u); CALL(fn::set_gs_depth_test_method_00327DF0, 0x002201F4u);
    li(c, t9, ld32(reg(c, s5) + objeto_base_desmontable::tabla_virtual_profundidad));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 4;
    li(c, a0, reg(c, s5) + objeto_base_desmontable::paquete_prueba_pixel); VCALL(0x00220204u);
    st32(reg(c, s5) + 608u, 0u);
    st32(reg(c, s5) + objeto_base_desmontable::paso_espera, 0u);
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
    c.budget -= 14;
    RETURN_FRAME(176);
}

// FUN_002202F0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 1022A0, 13D460, 13E860, 13EB80, 319220, 3193A0; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool model_merged_part_build_materials_002202F0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 192u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[v1].d[0] = ld16(reg(c, a1) + 264u);
    st8(sp0 + 187u, u8(reg(c, a2)));
    st32(sp0 + 188u, reg(c, a1));
    c.r[a2].d[0] = 0ull;
    c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    st128(align16(sp0 + 160u), c.r[v1]);
    c.budget -= 20;
    { const bool t = c.r[at].d[0] == 0ull; st16(reg(c, a0) + 48u, u16(0u));
        if (!t) {
            c.r[a1].d[0] = 0ull;
            c.budget -= 1;
            { bool again;
            do {
                li(c, v1, ld32(sp0 + 188u));
                li(c, v1, ld32(reg(c, v1) + 272u));
                li(c, v1, reg(c, v1) + reg(c, a1));
                li(c, a0, ld32(reg(c, v1)));
                c.budget -= 6;
                if (c.r[a0].d[0] != 0ull) {
                    c.r[v1].d[0] = ld16(reg(c, a0) + 48u);
                    c.r[v1].d[0] = c.r[v1].d[0] & 39ull;
                    c.budget -= 4;
                    if (c.r[v1].d[0] != 0ull) {
                        c.r[v1].d[0] = ld8(sp0 + 187u);
                        c.budget -= 3;
                        { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_00220388; } }
                    }
                    c.r[v1].d[0] = ld16(reg(c, a0) + 52u);
                    c.r[a0].d[0] = ld16(reg(c, s5) + modelo_partes_unidas::cantidad_materiales);
                    li(c, v1, reg(c, a0) + reg(c, v1));
                    st16(reg(c, s5) + modelo_partes_unidas::cantidad_materiales, u16(reg(c, v1)));
                    c.budget -= 4;
                }
L_00220388:;
                ld128(align16(sp0 + 160u), c.r[v1]);
                li(c, a2, reg(c, a2) + 1u);
                c.r[v1].d[0] = c.r[a2].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull; li(c, a1, reg(c, a1) + 4u);
                if (again) { YIELD_AT(0x00220344u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    c.r[s1].d[0] = ld16(reg(c, s5) + modelo_partes_unidas::cantidad_materiales);
    c.budget -= 3;
    if (c.r[s1].d[0] != 0ull) {
        li(c, v0, reg(c, s1) << 3);
        c.r[s2].d[0] = 0ull;
        li(c, v0, reg(c, v0) - reg(c, s1));
        li(c, v0, reg(c, v0) << 2);
        c.budget -= 6;
        li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x002203C4u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
            if (t) {
                c.r[a1].sd[0] = sx(0x00140000u);
                c.r[a2].sd[0] = sx(0x00140000u);
                c.r[t0].d[0] = c.r[s1].d[0];
                li(c, s2, 1u);
                c.r[a0].d[0] = c.r[s0].d[0];
                li(c, a1, reg(c, a1) - 4976u);
                li(c, a2, reg(c, a2) - 4816u);
                c.budget -= 9;
                li(c, a3, 28u); CALL(fn::construct_new_array_001022A0, 0x002204DCu);
                c.budget -= 2;
                c.r[s0].d[0] = c.r[v0].d[0];
                YIELD_AT(0x002203CCu);
            }
        }
        ld128(align16(sp0 + 160u), c.r[v0]);
        c.r[s7].d[0] = 0ull;
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 5;
        { const bool t = c.r[at].d[0] == 0ull; st32(reg(c, s5) + modelo_partes_unidas::arreglo_materiales, reg(c, s0));
            if (!t) {
                c.r[s8].d[0] = 0ull;
                c.r[s2].d[0] = 0ull;
                c.budget -= 2;
                { bool again;
                do {
                    li(c, v0, ld32(sp0 + 188u));
                    li(c, v0, ld32(reg(c, v0) + 272u));
                    li(c, v0, reg(c, v0) + reg(c, s8));
                    li(c, s0, ld32(reg(c, v0)));
                    c.budget -= 6;
                    if (c.r[s0].d[0] != 0ull) {
                        c.r[v0].d[0] = ld16(reg(c, s0) + 48u);
                        c.r[v0].d[0] = c.r[v0].d[0] & 39ull;
                        c.budget -= 4;
                        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_002204E4; } }
L_00220410:;
                        c.r[v0].d[0] = ld16(reg(c, s0) + 52u);
                        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
                        c.budget -= 4;
                        { const bool t = c.r[at].d[0] == 0ull; c.r[s4].d[0] = 0ull;  if (t) { goto L_002204F0; } }
                        c.r[s1].d[0] = 0ull;
                        c.budget -= 2;
                        { bool again;
                        do {
                            li(c, a0, ld32(reg(c, s0) + 56u));
                            li(c, v1, ld32(reg(c, s5) + modelo_partes_unidas::arreglo_materiales));
                            c.r[v0].sd[0] = sx(0x10000000u);
                            c.r[a1].d[0] = c.r[v0].d[0] | 1ull;
                            li(c, s6, reg(c, a0) + reg(c, s1));
                            li(c, s3, reg(c, v1) + reg(c, s2));
                            c.budget -= 8;
                            c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::set_word_at_0_0013EB80, 0x00220448u);
                            c.r[v0].sd[0] = sx(0x10000000u);
                            c.r[a1].d[0] = c.r[s6].d[0];
                            c.r[a0].d[0] = c.r[s3].d[0];
                            c.r[a2].d[0] = 0ull;
                            c.budget -= 6;
                            c.r[a3].d[0] = c.r[v0].d[0] | 1ull; CALL(fn::model_build_vertex_streams_from_flags_0013D460, 0x00220460u);
                            c.budget -= 2;
                            c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::get_object_20_if_type_code_known_0013E860, 0x00220468u);
                            li(c, t9, ld32(reg(c, v0)));
                            c.r[a0].d[0] = c.r[v0].d[0];
                            li(c, t9, ld32(reg(c, t9) + 16u));
                            c.budget -= 5;
                            li(c, a1, 128u); VCALL(0x0022047Cu);
                            c.budget -= 2;
                            c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::get_object_20_if_type_code_known_0013E860, 0x00220484u);
                            li(c, t9, ld32(reg(c, v0)));
                            c.r[a0].d[0] = c.r[v0].d[0];
                            li(c, t9, ld32(reg(c, t9) + 12u));
                            c.budget -= 5;
                            li(c, a1, 64u); VCALL(0x00220498u);
                            c.r[v0].d[0] = ld16(reg(c, s0) + 52u);
                            li(c, s4, reg(c, s4) + 1u);
                            li(c, s2, reg(c, s2) + 28u);
                            c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                            c.budget -= 6;
                            again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 28u);
                            if (again) { YIELD_AT(0x00220428u); }
                        } while (again); }
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { goto L_002204F0; } }
L_002204E4:;
                        c.r[v0].d[0] = ld8(sp0 + 187u);
                        c.budget -= 3;
                        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { YIELD_AT(0x00220410u); goto L_00220410; } }
                    }
L_002204F0:;
                    ld128(align16(sp0 + 160u), c.r[v0]);
                    li(c, s7, reg(c, s7) + 1u);
                    c.r[v0].d[0] = c.r[s7].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    again = c.r[v0].d[0] != 0ull; li(c, s8, reg(c, s8) + 4u);
                    if (again) { YIELD_AT(0x002203E8u); }
                } while (again); }
                c.budget -= 1;
            }
        }
        c.r[v0].d[0] = ld16(reg(c, s5) + modelo_partes_unidas::cantidad_materiales);
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 4;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s0].d[0] = 0ull;
            if (!t) {
                c.r[s1].d[0] = 0ull;
                c.budget -= 1;
                { bool again;
                do {
                    li(c, v0, ld32(reg(c, s5) + modelo_partes_unidas::arreglo_materiales));
                    c.budget -= 3;
                    li(c, a0, reg(c, v0) + reg(c, s1)); CALL(fn::get_object_20_if_type_code_known_0013E860, 0x00220528u);
                    c.r[a1].d[0] = c.r[v0].d[0];
                    c.budget -= 3;
                    c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::child_list_attach_node_to_parent_003193A0, 0x00220534u);
                    c.r[v0].d[0] = ld16(reg(c, s5) + modelo_partes_unidas::cantidad_materiales);
                    li(c, s0, reg(c, s0) + 1u);
                    c.r[v0].d[0] = c.r[s0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 28u);
                    if (again) { YIELD_AT(0x0022051Cu); }
                } while (again); }
            }
        }
        c.r[a0].d[0] = c.r[s5].d[0];
        c.budget -= 3;
        c.r[a1].d[0] = 0ull | 32770ull; CALL(fn::child_list_set_value_call_method32_00319220, 0x00220554u);
    }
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
    RETURN_FRAME(192);
}

// FUN_00220630: si el byte +8 del objeto en +256 es 0: copia 4 Vec4 de +352.. del objeto en +880 a +528.. del objeto a0 y
// llama a model_draw_parts_if_not_hidden_0014F5C0(a0). Confianza: baja.
bool object_copy_four_vec4s_and_update(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 16u);
    st64(reg(c, sp), c.r[ra].d[0]);
    li(c, v1, ld32(reg(c, a0) + 256u));
    c.r[v1].d[0] = ld8(reg(c, v1) + 8u);
    c.budget -= 6;
    if (c.r[v1].d[0] == 0ull) {
        li(c, v1, ld32(reg(c, a0) + 880u));
        for (unsigned i = 0; i < 3; ++i) {
            ld128((reg(c, v1) + 352u + 16u * i) & ~15u, c.r[v0]);
            st128((reg(c, a0) + 528u + 16u * i) & ~15u, c.r[v0]);
        }
        ld128(align16(reg(c, v1) + 400u), c.r[v0]);
        c.budget -= 10;
        st128(align16(reg(c, a0) + 576u), c.r[v0]);
        CALL(fn::model_draw_parts_if_not_hidden_0014F5C0, 0x00220670u);
    }
    restore_ra(c, 0);
    c.budget -= 3;
    return leave(c, 16);
}

// FUN_00220B40: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 13FB20, 220680, 322CE0. Evidencia: traduccion. Confianza: baja.
bool model_construct_single_part_with_identity_00220B40(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 3312u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a2].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    li(c, s1, sp0 + 240u);
    st32(reg(c, a0) + modelo_de_partes::puntero_fuente, reg(c, s3));
    li(c, s0, sp0 + 3312u);
    li(c, s2, ld32(reg(c, a2) + 868u));
    c.budget -= 18;
    { bool again;
    do {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::mat4_set_identity_00322CE0, 0x00220B90u);
        li(c, s1, reg(c, s1) + 64u);
        c.r[v0].d[0] = c.r[s1].d[0] < c.r[s0].d[0] ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull;
        if (again) { YIELD_AT(0x00220B88u); }
    } while (again); }
    c.r[v0].d[0] = ld16(reg(c, s3) + 866u);
    c.r[at].d[0] = c.r[v0].sd[0] < 48ll ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[at].d[0] != 0ull) {
        c.budget -= 2;
        c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
    } else {
        li(c, v0, 48u);
        c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
        c.budget -= 2;
    }
    c.r[at].d[0] = 0ll < c.r[s1].sd[0] ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s3].d[0] = 0ull;
        if (!t) {
            li(c, s6, sp0 + 192u);
            li(c, s7, sp0 + 208u);
            li(c, s8, sp0 + 224u);
            c.budget -= 3;
            { bool again;
            do {
                c.r[s0].d[0] = c.r[s3].d[0] & 65535ull;
                li(c, a0, sp0 + 176u);
                li(c, v0, reg(c, s0) << 4);
                li(c, v0, reg(c, v0) + reg(c, s0));
                li(c, v0, reg(c, v0) << 4);
                c.budget -= 7;
                li(c, a1, reg(c, s2) + reg(c, v0)); CALL(fn::node_compute_inverse_matrix_through_parents_0013FB20, 0x00220BF8u);
                ld128(align16(sp0 + 176u), c.r[t0]);
                li(c, v0, reg(c, s0) << 6);
                ld128(align16(reg(c, s6)), c.r[a1]);
                li(c, a3, reg(c, v0) + sp0);
                ld128(align16(reg(c, s7)), c.r[a0]);
                li(c, v0, reg(c, s3) + 1u);
                ld128(align16(reg(c, s8)), c.r[v1]);
                c.r[s3].d[0] = c.r[v0].d[0] & 65535ull;
                li(c, a2, reg(c, a3) + 240u);
                c.r[v0].d[0] = c.r[s3].sd[0] < c.r[s1].sd[0] ? 1ull : 0ull;
                st128(align16(reg(c, a3) + 240u), c.r[t0]);
                st128(align16(reg(c, a2) + 16u), c.r[a1]);
                st128(align16(reg(c, a2) + 32u), c.r[a0]);
                c.budget -= 15;
                again = c.r[v0].d[0] != 0ull; st128(align16(reg(c, a2) + 48u), c.r[v1]);
                if (again) { YIELD_AT(0x00220BDCu); }
            } while (again); }
            c.budget -= 1;
        }
    }
    c.r[a1].d[0] = c.r[s4].d[0];
    c.r[a2].d[0] = c.r[s2].d[0];
    c.r[a0].d[0] = c.r[s5].d[0];
    c.budget -= 5;
    li(c, a3, sp0 + 240u); CALL(fn::model_create_single_part_from_source_00220680, 0x00220C4Cu);
    c.r[v1].sd[0] = sx(f32(1.0f));
    st32(sp0 + 160u, 0u);
    st32(sp0 + 172u, reg(c, v1));
    st32(sp0 + 164u, 0u);
    st32(sp0 + 168u, 0u);
    ld128(align16(sp0 + 160u), c.r[v1]);
    st128(align16(reg(c, s5) + 512u), c.r[v1]);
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
    c.budget -= 19;
    RETURN_FRAME(3312);
}

// FUN_00220CA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 220860. Evidencia: traduccion. Confianza: baja.
bool model_construct_merged_from_parts_00220CA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    st64(sp0 + 16u, c.r[ra].d[0]);
    st128(align16(sp0), c.r[s0]);
    st32(reg(c, a0) + modelo_de_partes::puntero_fuente, reg(c, a1));
    li(c, a2, ld32(reg(c, a1) + 868u));
    c.budget -= 7;
    c.r[s0].d[0] = c.r[a0].d[0]; CALL(fn::model_create_merged_part_from_parts_00220860, 0x00220CBCu);
    c.r[v1].sd[0] = sx(f32(1.0f));
    st32(sp0 + 32u, 0u);
    st32(sp0 + 44u, reg(c, v1));
    st32(sp0 + 36u, 0u);
    st32(sp0 + 40u, 0u);
    ld128(align16(sp0 + 32u), c.r[v1]);
    st128(align16(reg(c, s0) + 512u), c.r[v1]);
    c.r[ra].d[0] = ld64(sp0 + 16u);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 11;
    RETURN_FRAME(48);
}

// FUN_00315650: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 2F1180, 3205E0, 321590, 322DF0. Evidencia: traduccion. Confianza: baja.
bool movie_get_frame_or_queue_request_00315650(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x12000000u);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[v0].d[0] = ld64(reg(c, v0) + 4096u);
    c.r[v0].d[0] = c.r[v0].d[0] & 8192ull;
    c.budget -= 12;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[a1].d[0];  if (t) { goto L_00315770; } }
L_00315680:;
    li(c, s0, ld32(reg(c, gp) - 28952u));
    c.budget -= 3;
    { const bool t = c.r[s0].d[0] == 0ull; c.r[v0].d[0] = 0ull;
        if (!t) {
            li(c, a0, ld32(reg(c, s3) + cola_cuadros_pelicula::fuente_cuadros));
            li(c, v0, ld32(reg(c, a0)));
            li(c, v0, ld32(reg(c, v0) + 32u));
            c.budget -= 5;
            { const std::uint32_t tt = reg(c, v0); if (!jal(c, tt, 0x003156A0u, depth)) return true; }
            li(c, v1, 4u);
            c.budget -= 3;
            { const bool t = c.r[v0].d[0] == c.r[v1].d[0]; li(c, v1, 3u);
                if (!t) {
                    c.budget -= 2;
                    if (c.r[v0].d[0] != c.r[v1].d[0]) {
                        li(c, v1, 2u);
                        c.budget -= 3;
                        { const bool t = c.r[v0].d[0] == c.r[v1].d[0]; li(c, v1, 1u);
                            if (!t) {
                                c.budget -= 2;
                                if (c.r[v0].d[0] != c.r[v1].d[0]) {
                                    c.budget -= 2;
                                    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00315764; } }
                                    c.budget -= 2;
                                    { const bool t = 0ull == 0ull;  if (t) { goto L_00315764; } }
                                }
                            }
                        }
                        li(c, v0, ld32(reg(c, s3) + cola_cuadros_pelicula::cuadros_leidos));
                        li(c, v1, ld32(reg(c, s3) + cola_cuadros_pelicula::cuadros_encolados));
                        li(c, v0, reg(c, v0) + 1u);
                        c.r[at].d[0] = c.r[v0].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                        c.budget -= 6;
                        { const bool t = c.r[at].d[0] != 0ull; li(c, a0, 20u);
                            if (!t) {
                                c.budget -= 2;
                                CALL(fn::locked_320b20_003205E0, 0x003156F8u);
                                c.budget -= 2;
                                { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0];
                                    if (!t) {
                                        c.budget -= 2;
                                        { const bool t = c.r[s0].d[0] == 0ull; c.r[s1].d[0] = c.r[s0].d[0];
                                            if (!t) {
                                                li(c, s1, reg(c, s0) + 156u);
                                                c.budget -= 1;
                                            }
                                        }
                                        c.budget -= 2;
                                        c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::set_class_table_pointer_at_0_00322DF0, 0x00315714u);
                                        c.r[v0].sd[0] = sx(0x004C0000u);
                                        c.r[a0].sd[0] = sx(0x004D0000u);
                                        li(c, v0, reg(c, v0) - 10416u);
                                        li(c, a0, reg(c, a0) - 14944u);
                                        st32(reg(c, s2), reg(c, v0));
                                        li(c, v1, 32u);
                                        st32(reg(c, s2) + 4u, 0u);
                                        c.r[v0].sd[0] = sx(0x004D0000u);
                                        st32(reg(c, s2), reg(c, a0));
                                        li(c, v0, reg(c, v0) - 16912u);
                                        st32(reg(c, s2) + 8u, reg(c, s1));
                                        st32(reg(c, s2) + 12u, reg(c, v1));
                                        st32(reg(c, s2) + 16u, reg(c, s3));
                                        st32(reg(c, s2), reg(c, v0));
                                        li(c, v0, ld32(reg(c, s3) + cola_cuadros_pelicula::cuadros_encolados));
                                        li(c, v0, reg(c, v0) + 1u);
                                        st32(reg(c, s3) + cola_cuadros_pelicula::cuadros_encolados, reg(c, v0));
                                        c.budget -= 17;
                                    }
                                }
                                c.r[a0].d[0] = c.r[s0].d[0];
                                c.budget -= 3;
                                c.r[a1].d[0] = c.r[s2].d[0]; CALL(fn::scheduler_enqueue_node_and_wake_thread_00321590, 0x00315764u);
                            }
                        }
                    }
                }
            }
L_00315764:;
            c.r[v0].d[0] = 0ull;
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(80);
L_00315770:;
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s3) + cola_cuadros_pelicula::fuente_cuadros)); CALL(fn::mwPlyGetCurFrm_002F1180, 0x00315778u);
    li(c, v0, ld32(reg(c, s0)));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull; li(c, v0, 1u);  if (t) { YIELD_AT(0x00315680u); goto L_00315680; } }
    c.r[ra].d[0] = ld64(sp0 + 64u);
    c.budget -= 1;
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(80);
}

bool packet_build_80(Cpu &c, std::uint32_t depth) {
    enter(c, 48, 32);
    li(c, a2, 16u);
    c.r[a3].d[0] = 0;
    save(c, s1, 16);
    c.r[t0].sd[0] = i32(0x10000000u);
    save(c, s0, 0);
    move(c, s1, a0);
    move(c, s0, a1);
    li(c, a1, 0x00480000u);
    move(c, a0, s0);
    c.budget -= 13;
    li(c, a1, reg(c, a1) - 28688u);
    CALL(fn::packet_append_dma_reference_tag_003255F0, 0x003163B4u);
    li(c, v1, 0x01000000u);
    li(c, v0, 0x6C050000u);
    move(c, a0, s0);
    li(c, a1, 80u);
    c.r[a2].d[0] = c.r[v1].d[0] | 257ull;
    c.budget -= 7;
    c.r[a3].d[0] = c.r[v0].d[0] | 83ull;
    CALL(fn::packet_write_header_003256D0, 0x003163D0u);
    move(c, a0, s0);
    move(c, a1, s1);
    c.budget -= 4;
    li(c, a2, 1u);
    CALL(fn::packet_append_quads_00325720, 0x003163E0u);
    li(c, a1, ld32(reg(c, s1) + 16u));
    c.budget -= 3;
    if (c.r[a1].d[0] == 0ull) {
        li(c, a1, 0x00480000u);
        li(c, a1, reg(c, a1) - 28656u);
        move(c, a0, s0);
        c.budget -= 3;
    } else {
        c.budget -= 2;
        move(c, a0, s0);
    }
    c.budget -= 2;
    li(c, a2, 4u);
    CALL(fn::packet_append_quads_00325720, 0x00316408u);
    li(c, a1, 0x00480000u);
    move(c, a0, s0);
    li(c, a1, reg(c, a1) - 28672u);
    li(c, a2, 16u);
    c.r[a3].d[0] = 0;
    c.budget -= 7;
    c.r[t0].d[0] = 0;
    CALL(fn::packet_append_dma_reference_tag_003255F0, 0x00316424u);
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 48);
}

// packet_build_96_00316460 y FUN_00316380: arman un trozo de paquete en el objeto a1 con packet_append_dma_reference_tag_003255F0 (antes y despues, con a2 = 16),
// packet_append_block / packet_write_header / packet_append_quads y datos de a0. Las constantes (0x6C060000, 0x01000101,
// 0x00480000 - 28720...) se copian tal cual. Evidencia: traduccion. Confianza: baja (sin significado de las constantes;
// packet_append_dma_reference_tag_003255F0 no esta leida).
bool packet_build_96(Cpu &c, std::uint32_t depth) {
    enter(c, 48, 32);
    li(c, a2, 16u);
    c.r[a3].d[0] = 0;
    save(c, s1, 16);
    c.r[t0].sd[0] = i32(0x11000000u);
    save(c, s0, 0);
    move(c, s1, a0);
    move(c, s0, a1);
    li(c, a1, 0x00480000u);
    move(c, a0, s0);
    c.budget -= 13;
    li(c, a1, reg(c, a1) - 28720u);
    CALL(fn::packet_append_dma_reference_tag_003255F0, 0x00316494u);
    li(c, v0, 0x01000000u);
    move(c, a1, s1);
    c.r[a3].d[0] = c.r[v0].d[0] | 257ull;
    move(c, a0, s0);
    li(c, v0, 0x6C060000u);
    li(c, a2, 96u);
    c.budget -= 8;
    c.r[t0].d[0] = c.r[v0].d[0] | 33ull;
    CALL(fn::packet_append_block_00325650, 0x003164B4u);
    li(c, a1, 0x00480000u);
    move(c, a0, s0);
    li(c, a1, reg(c, a1) - 28704u);
    li(c, a2, 16u);
    c.r[a3].d[0] = 0;
    c.budget -= 7;
    c.r[t0].d[0] = 0;
    CALL(fn::packet_append_dma_reference_tag_003255F0, 0x003164D0u);
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 48);
}

// packet_append_block_208_00316540 y FUN_00316640: agregan al paquete de a1 un bloque de `bytes` bytes que viene de a0: primero llaman a
// packet_append_dma_reference_tag_003255F0(a1, 0, 0, 0, t0 = 0x10000000) y despues a packet_append_block(a1, a0, bytes, 0x01000101, tag).
// Evidencia: traduccion; packet_append_dma_reference_tag_003255F0 no esta leida. Confianza: baja (sin nombre ni significado de las constantes).
bool packet_append_fixed(Cpu &c, std::uint32_t depth, std::uint32_t back1, std::uint32_t back2, std::uint32_t bytes, std::uint32_t tag_high, std::uint32_t tag_low) {
    enter(c, 48, 32);
    c.r[a2].d[0] = 0;
    c.r[a3].d[0] = 0;
    save(c, s1, 16);
    c.r[t0].sd[0] = i32(0x10000000u);
    save(c, s0, 0);
    move(c, s1, a0);
    move(c, s0, a1);
    move(c, a0, s0);
    c.budget -= 12;
    c.r[a1].d[0] = 0;
    CALL(fn::packet_append_dma_reference_tag_003255F0, back1);
    li(c, v0, 0x01000000u);
    move(c, a0, s0);
    c.r[a3].d[0] = c.r[v0].d[0] | 257ull;
    move(c, a1, s1);
    li(c, v0, tag_high);
    li(c, a2, bytes);
    c.budget -= 8;
    c.r[t0].d[0] = c.r[v0].d[0] | tag_low;
    CALL(fn::packet_append_block_00325650, back2);
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 48);
}

bool packet_append_block_208(Cpu &c, std::uint32_t depth) { return packet_append_fixed(c, depth, 0x00316570u, 0x00316590u, 208, 0x6C0D0000u, 20); }

bool packet_append_block_16(Cpu &c, std::uint32_t depth) { return packet_append_fixed(c, depth, 0x00316670u, 0x00316690u, 16, 0x6C010000u, 19); }

// FUN_003166C0: como packet_build_96 pero agrega 304 bytes con la etiqueta 0x6C130000 (a0 = datos, a1 = objeto).
// Evidencia: traduccion de 0x3166C0. Confianza: baja.
bool packet_build_304(Cpu &c, std::uint32_t depth) {
    enter(c, 48, 32);
    li(c, a2, 16u);
    c.r[a3].d[0] = 0;
    save(c, s1, 16);
    c.r[t0].sd[0] = i32(0x11000000u);
    save(c, s0, 0);
    move(c, s1, a0);
    move(c, s0, a1);
    li(c, a1, 0x00480000u);
    move(c, a0, s0);
    c.budget -= 13;
    li(c, a1, reg(c, a1) - 28752u);
    CALL(fn::packet_append_dma_reference_tag_003255F0, 0x003166F4u);
    li(c, v0, 0x01000000u);
    move(c, a1, s1);
    move(c, a0, s0);
    li(c, a2, 304u);
    c.r[a3].d[0] = c.r[v0].d[0] | 257ull;
    c.budget -= 7;
    c.r[t0].sd[0] = i32(0x6C130000u);
    CALL(fn::packet_append_block_00325650, 0x00316710u);
    li(c, a1, 0x00480000u);
    move(c, a0, s0);
    li(c, a1, reg(c, a1) - 28736u);
    li(c, a2, 16u);
    c.r[a3].d[0] = 0;
    c.budget -= 7;
    c.r[t0].d[0] = 0;
    CALL(fn::packet_append_dma_reference_tag_003255F0, 0x0031672Cu);
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 48);
}

// ---- bloque 19 ---------------------------------------------------------------------------------------------------------

// FUN_003167C0: (la "ultima vista" parte del global *(0x480000 - 29456)) recorre una lista enlazada desde a0 (siguiente = *(nodo+68) - 64, o 0) si *(a0+76) != 0; para cada nodo, si
// *(nodo+88) == 0 y *(nodo+76) != la ultima vista llama packet_append_dma_reference_tag_003255F0(a1, 0, 0, 0, 0x11000000); si *(nodo+88) != 0 o *(nodo+76) coincide con la ultima vista y *(nodo+84) cambio llama
// packet_append_vu_microprogram_tag_00325580(a1, *(nodo+84), .., *(nodo+76)); despues llama dos metodos virtuales (+52 y +36) con (nodo, a1). Evidencia: traduccion.
// Confianza: baja.
bool list_walk_nodes_and_call_two_functions(Cpu &c, std::uint32_t depth) {
    enter(c, 80, 64);
    save(c, s3, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    li(c, v1, ld32(reg(c, a0) + 76u));
    c.budget -= 9;
    const bool empty = c.r[v1].d[0] == 0ull;
    move(c, s0, a1);
    if (!empty) {
        c.r[v1].sd[0] = i32(0x00480000u);
        c.r[s2].d[0] = 0;
        li(c, s3, ld32(reg(c, v1) - 29456u));  // dato color_cero_por_defecto
        c.budget -= 5;
        const bool null_head = c.r[a0].d[0] == 0ull;
        move(c, s1, a0);
        if (!null_head) {
            for (;;) {
                li(c, a2, ld32(reg(c, s1) + 88u));
                c.budget -= 3;
                bool skip_update = false;
                bool do_check = true;
                if (c.r[a2].d[0] != 0ull) {
                    do_check = false;
                }
                if (do_check) {
                    li(c, v0, ld32(reg(c, s1) + 76u));
                    c.budget -= 3;
                    move(c, a0, s0);
                    if (c.r[s3].d[0] == c.r[v0].d[0]) {
                        do_check = false;
                    }
                }
                if (do_check) {
                    li(c, a1, 0u);
                    li(c, a2, 0u);
                    li(c, a3, 0u);
                    c.budget -= 5;
                    c.r[t0].sd[0] = i32(0x11000000u);
                    CALL(fn::packet_append_dma_reference_tag_003255F0, 0x00316824u);
                    c.budget -= 2;
                    li(c, s3, ld32(reg(c, s1) + 76u));
                    skip_update = true;
                }
                if (!skip_update) {
                    li(c, a1, ld32(reg(c, s1) + 84u));
                    c.budget -= 3;
                    if (c.r[s2].d[0] != c.r[a1].d[0]) {
                        li(c, a3, ld32(reg(c, s1) + 76u));
                        c.budget -= 3;
                        move(c, a0, s0);
                        CALL(fn::packet_append_vu_microprogram_tag_00325580, 0x00316848u);
                        li(c, s2, ld32(reg(c, s1) + 84u));
                        c.budget -= 2;
                    }
                }
                li(c, t9, ld32(reg(c, s1)));
                move(c, a0, s1);
                li(c, t9, ld32(reg(c, t9) + 52u));
                c.budget -= 5;
                move(c, a1, s0);
                if (!jalv(c, 0x00316864u, depth)) return true;
                li(c, t9, ld32(reg(c, s1)));
                move(c, a0, s1);
                li(c, t9, ld32(reg(c, t9) + 36u));
                c.budget -= 5;
                move(c, a1, s0);
                if (!jalv(c, 0x00316878u, depth)) return true;
                li(c, s1, ld32(reg(c, s1) + 68u));
                c.budget -= 3;
                if (c.r[s1].d[0] != 0ull) {
                    li(c, s1, reg(c, s1) - 64u);
                    c.budget -= 1;
                }
                c.budget -= 2;
                if (c.r[s1].d[0] != 0ull) {
                    if (c.budget < 0 && preempt(c)) {
                        c.pc = 0x003167F8u | kUnwind;
                        return true;
                    }
                    continue;
                }
                break;
            }
        }
    }
    restore_ra(c, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 7;
    return leave(c, 80);
}

// FUN_00316A50: llama a un metodo virtual del objeto +64 y copia dos Vec4 al objeto +48, arma una matriz y transforma un
// vector, y llama a otro metodo virtual. Evidencia: traduccion de 0x316A50. Confianza: baja (sin significado).
bool object_apply_transform_and_notify(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 128u);
    st64(reg(c, sp) + 16u, c.r[ra].d[0]);
    save(c, s0, 0);
    li(c, t9, ld32(reg(c, a0) + 64u));
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 7;
    move(c, s0, a0);
    if (!jalv(c, 0x00316A6Cu, depth)) return true;
    ld128(align16(reg(c, s0)), c.r[v1]);
    li(c, a0, reg(c, sp) + 32u);
    li(c, v0, ld32(reg(c, s0) + 48u));
    st128(align16(reg(c, v0) + 128u), c.r[v1]);
    ld128(align16(reg(c, s0) + 16u), c.r[v1]);
    li(c, v0, ld32(reg(c, s0) + 48u));
    c.budget -= 8;
    st128(align16(reg(c, v0) + 144u), c.r[v1]);
    CALL(fn::mat4_set_identity_00322CE0, 0x00316A8Cu);
    li(c, v0, f32(1.0f));
    li(c, a0, reg(c, sp) + 32u);
    st32(reg(c, sp) + 104u, reg(c, v0));
    li(c, a1, reg(c, s0) + 16u);
    st32(reg(c, sp) + 108u, reg(c, v0));
    st32(reg(c, sp) + 96u, 0u);
    c.budget -= 8;
    st32(reg(c, sp) + 100u, 0u);
    CALL(fn::mat4_build_from_angles_a_003229D0, 0x00316AACu);
    move(c, a2, v0);
    li(c, a0, reg(c, sp) + 112u);
    c.budget -= 4;
    li(c, a1, reg(c, sp) + 96u);
    CALL(fn::vec4_transform_mat4_003239D0, 0x00316ABCu);
    ld128(align16(reg(c, sp) + 112u), c.r[v1]);
    li(c, v0, ld32(reg(c, s0) + 48u));
    st128(align16(reg(c, v0) + 160u), c.r[v1]);
    li(c, a0, ld32(reg(c, s0) + 48u));
    li(c, t9, ld32(reg(c, a0) + 176u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 8;
    if (!jalv(c, 0x00316ADCu, depth)) return true;
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 4;
    return leave(c, 128);
}

// ---- bloque 67 ---------------------------------------------------------------------------------------------------------

// object_build_three_vec4s_and_store_floats_00316AF0(a0): si u8(a0+52) == 0, termina. Si no: sp+224 = (0, -1.0, 0, 1.0) y sp+220 = 1.0; vec4_subtract_00323B80(sp+208, a0+32, a0); vec3_normalize_00323F00(sp+208); vec3_cross_00323CF0(sp+192, sp+208, sp+224);
// vec3_normalize_00323F00(sp+192); vec3_cross_00323CF0(sp+176, sp+208, sp+192); vec3_normalize_00323F00(sp+176); y vec3_dot_00323DD0(sp+208, a0) -> f20 = -r1, vec3_dot_00323DD0(sp+176, a0) -> f21 = -r2, vec3_dot_00323DD0(sp+192, a0) -> f0 = -r3
// (cada uno con el bit de signo invertido); sp+48 = (-r3, -r2, -r1, 1.0). Copia 16 bytes de sp+208 a sp+144 (con +12 = 0) y a sp+64, de sp+176 a sp+128 (con +12 = 0) y a sp+80, y de sp+192
// a sp+112 (con sp+124 = 0) y a sp+96, y 16 bytes de sp+48 a sp+160. Si el float de sp+96 y el de sp+100 son iguales a 0.0: *(a0+16) = forward_to_atan2f_0011D288(f12 = *(sp+80), f13 = *(sp+64)), *(a0+24) = 0 y
// *(a0+20) = (el float 0x40490FDB * -*(sp+104)) / 2.0. Si no: f20 = forward_to_atan2f_0011D288(f12 = *(sp+100), f13 = *(sp+96)); *(a0+16) = forward_to_atan2f_0011D288(f12 = *(sp+88), f13 = *(sp+72));
// *(a0+20) = forward_to_atan2f_0011D288(f12 = -*(sp+104), f13 = (f20 == 0.0 ? *(sp+96) : -*(sp+96))) y *(a0+24) = f20. Sin valor de retorno propio. Evidencia: traduccion. Confianza: baja.
bool object_build_three_vec4s_and_store_floats(Cpu &c, std::uint32_t depth) {
    enter(c, 240, 32);
    save(c, s0, 16);
    const std::uint32_t t = reg(c, sp);
    st32(t + 4u, c.f[21]);
    st32(t, c.f[20]);
    c.r[v1].d[0] = ld8(reg(c, a0) + 52u);
    c.budget -= 8;
    move(c, s0, a0);
    auto tail = [&]() -> bool {
        c.f[21] = ld32(t + 4u);
        restore(c, s0, 16);
        c.f[20] = ld32(t);
        c.budget -= 5;
        return leave(c, 240);
    };
    if (c.r[v1].d[0] == 0ull) {
        restore_ra(c, 32);
        c.budget -= 1;
        return tail();
    }
    li(c, v0, f32(-1.0f));
    li(c, a0, t + 208u);
    st32(t + 228u, reg(c, v0));
    li(c, a1, reg(c, s0) + 32u);
    li(c, v0, f32(1.0f));
    move(c, a2, s0);
    st32(t + 236u, reg(c, v0));
    st32(t + 224u, 0u);
    c.budget -= 10;
    st32(t + 232u, 0u);
    CALL(fn::vec4_subtract_00323B80, 0x00316B38u);
    li(c, v0, f32(1.0f));
    li(c, a0, t + 208u);
    c.budget -= 4;
    st32(t + 220u, reg(c, v0));
    CALL(fn::vec3_normalize_00323F00, 0x00316B48u);
    li(c, a0, t + 192u);
    li(c, a1, t + 208u);
    c.budget -= 4;
    li(c, a2, t + 224u);
    CALL(fn::vec3_cross_00323CF0, 0x00316B58u);
    c.budget -= 2;
    li(c, a0, t + 192u);
    CALL(fn::vec3_normalize_00323F00, 0x00316B60u);
    li(c, a0, t + 176u);
    li(c, a1, t + 208u);
    c.budget -= 4;
    li(c, a2, t + 192u);
    CALL(fn::vec3_cross_00323CF0, 0x00316B70u);
    c.budget -= 2;
    li(c, a0, t + 176u);
    CALL(fn::vec3_normalize_00323F00, 0x00316B78u);
    li(c, a0, t + 208u);
    c.budget -= 3;
    move(c, a1, s0);
    CALL(fn::vec3_dot_00323DD0, 0x00316B84u);
    c.f[20] = c.f[0] ^ fp::kSign;
    li(c, a0, t + 176u);
    c.budget -= 4;
    move(c, a1, s0);
    CALL(fn::vec3_dot_00323DD0, 0x00316B94u);
    c.f[21] = c.f[0] ^ fp::kSign;
    li(c, a0, t + 192u);
    c.budget -= 4;
    move(c, a1, s0);
    CALL(fn::vec3_dot_00323DD0, 0x00316BA4u);
    c.f[0] = c.f[0] ^ fp::kSign;
    li(c, v0, f32(1.0f));
    st32(t + 52u, c.f[21]);
    st32(t + 60u, reg(c, v0));
    st32(t + 48u, c.f[0]);
    ld128(align16(t + 208u), c.r[v1]);
    st32(t + 56u, c.f[20]);
    li(c, a0, t + 144u);
    ld128(align16(t + 48u), c.r[v0]);
    li(c, a2, t + 128u);
    ld128(align16(t + 192u), c.r[a3]);
    c.f[1] = 0u;
    ld128(align16(t + 176u), c.r[a1]);
    st128(align16(reg(c, a0)), c.r[v1]);
    st32(reg(c, a0) + 12u, 0u);
    st128(align16(t + 160u), c.r[v0]);
    ld128(align16(reg(c, a0)), c.r[v0]);
    st128(align16(t + 112u), c.r[a3]);
    st32(t + 124u, 0u);
    st128(align16(reg(c, a2)), c.r[a1]);
    st32(reg(c, a2) + 12u, 0u);
    ld128(align16(reg(c, a2)), c.r[v1]);
    ld128(align16(t + 112u), c.r[a0]);
    st128(align16(t + 64u), c.r[v0]);
    st128(align16(t + 96u), c.r[a0]);
    c.f[13] = ld32(t + 96u);
    fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[13]));
    c.budget -= 29;
    st128(align16(t + 80u), c.r[v1]);
    bool both_zero = false;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.f[0] = ld32(t + 100u);
        fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
        c.budget -= 4;
        both_zero = (c.fcr31 & kFpuCondition) != 0;
    }
    if (both_zero) {
        c.f[13] = ld32(t + 64u);
        c.budget -= 3;
        c.f[12] = ld32(t + 80u);
        CALL(fn::forward_to_atan2f_0011D288, 0x00316C34u);
        c.f[1] = ld32(t + 104u);
        li(c, v1, 0x40490000u);
        c.r[a0].d[0] = c.r[v1].d[0] | 4059ull;  // = 3.1415927f
        st32(reg(c, s0) + 24u, 0u);
        c.f[2] = reg(c, a0);
        li(c, v1, f32(2.0f));
        st32(reg(c, s0) + 16u, c.f[0]);
        c.f[0] = reg(c, v1);
        c.f[1] = c.f[1] ^ fp::kSign;
        c.f[1] = fp::ee::mul(c.fcr31, c.f[2], c.f[1]);
        c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        st32(reg(c, s0) + 20u, c.f[0]);
        c.budget -= 13;
    } else {
        c.budget -= 2;
        c.f[12] = ld32(t + 100u);
        CALL(fn::forward_to_atan2f_0011D288, 0x00316C78u);
        c.f[12] = ld32(t + 88u);
        c.f[13] = ld32(t + 72u);
        c.budget -= 4;
        c.f[20] = c.f[0];
        CALL(fn::forward_to_atan2f_0011D288, 0x00316C88u);
        c.f[1] = ld32(t + 104u);
        st32(reg(c, s0) + 16u, c.f[0]);
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[20]));
        c.budget -= 7;
        c.f[12] = c.f[1] ^ fp::kSign;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.f[0] = ld32(t + 96u);
            c.f[13] = c.f[0] ^ fp::kSign;
            c.budget -= 2;
        } else {
            c.budget -= 2;
            c.f[13] = ld32(t + 96u);
        }
        c.budget -= 2;
        CALL(fn::forward_to_atan2f_0011D288, 0x00316CBCu);
        st32(reg(c, s0) + 20u, c.f[0]);
        c.budget -= 3;
        st32(reg(c, s0) + 24u, c.f[20]);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x00316C68u | kUnwind;
            return true;
        }
    }
    // 0x316C68
    c.budget -= 2;
    restore_ra(c, 32);
    return tail();
}

// FUN_003179A0: reparte 12 de los Vec4 de los primeros 176 bytes del objeto a0 en otras posiciones del mismo objeto
// (+0..+80 y +96..+160 van a +256.. y +288..+528), suma 256 a a0 y sigue en packet_build_304_003166C0.
// Evidencia: traduccion de 0x3179A0. Confianza: baja.
bool object_spread_vec4s_then_build_304(Cpu &c, std::uint32_t depth) {
    const std::uint32_t o = reg(c, a0);
    ld128(align16(o + 32u), c.r[a3]);
    ld128(align16(o + 48u), c.r[a2]);
    ld128(align16(o + 64u), c.r[v1]);
    ld128(align16(o + 80u), c.r[v0]);
    ld128(o & ~15u, c.r[t1]);
    ld128(align16(o + 16u), c.r[t0]);
    st128(align16(o + 288u), c.r[a3]);
    st128(align16(o + 304u), c.r[a2]);
    st128(align16(o + 384u), c.r[v1]);
    st128(align16(o + 400u), c.r[v0]);
    ld128(align16(o + 96u), c.r[a3]);
    ld128(align16(o + 112u), c.r[a2]);
    ld128(align16(o + 128u), c.r[v1]);
    ld128(align16(o + 160u), c.r[v0]);
    st128(align16(o + 256u), c.r[t1]);
    st128(align16(o + 272u), c.r[t0]);
    st128(align16(o + 416u), c.r[a3]);
    st128(align16(o + 432u), c.r[a2]);
    st128(align16(o + 512u), c.r[v1]);
    st128(align16(o + 528u), c.r[v0]);
    c.budget -= 22;
    li(c, a0, o + 256u);
    if (c.budget < 0 && preempt(c)) {
        c.pc = 0x003166C0u | kUnwind;
        return true;
    }
    return tail(c, fn::packet_build_304_003166C0, depth);
}

// FUN_00317A00: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 317BC0, 31A480, 322740. Evidencia: traduccion. Confianza: baja.
bool camera_build_view_screen_matrices_00317A00(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 320u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(f32(0.5f));
    st64(sp0 + 112u, c.r[ra].d[0]);
    c.f[0] = reg(c, v0);
    st128(align16(sp0 + 96u), c.r[s2]);
    st128(align16(sp0 + 80u), c.r[s1]);
    st128(align16(sp0 + 64u), c.r[s0]);
    st32(sp0 + 60u, c.f[27]);
    c.r[s0].d[0] = c.r[a0].d[0];
    st32(sp0 + 56u, c.f[26]);
    st32(sp0 + 52u, c.f[25]);
    st32(sp0 + 48u, c.f[24]);
    st32(sp0 + 44u, c.f[23]);
    st32(sp0 + 40u, c.f[22]);
    st32(sp0 + 36u, c.f[21]);
    st32(sp0 + 32u, c.f[20]);
    c.f[1] = ld32(reg(c, a0) + 248u);
    c.f[25] = c.f[14];
    fpu_compare(c, fp::key(c.f[25]) < fp::key(c.f[0]));
    c.f[0] = ld32(reg(c, a0) + 252u);
    c.f[20] = c.f[19];
    c.f[1] = fp::cvt_s_w(c.f[1]);
    c.f[26] = c.f[13];
    c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[26]);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    c.f[1] = fp::cvt_w_s(c.f[1]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[25]);
    c.f[27] = c.f[12];
    c.f[24] = c.f[15];
    c.f[23] = c.f[16];
    c.f[22] = c.f[17];
    c.f[21] = c.f[18];
    st32(reg(c, a0) + 556u, c.f[20]);
    li(c, s1, c.f[1]);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, s2, c.f[0]);
    c.budget -= 39;
    if (!(!(c.fcr31 & kFpuCondition))) {
        li(c, s2, u32(sx(reg(c, s2)) >> 1));
        c.budget -= 1;
    }
    c.f[1] = reg(c, s1);
    li(c, a0, sp0 + 256u);
    c.f[0] = reg(c, s2);
    c.f[13] = fp::cvt_s_w(c.f[1]);
    c.f[16] = ld32(sp0 + 320u);
    c.f[14] = fp::cvt_s_w(c.f[0]);
    c.f[12] = c.f[27];
    c.budget -= 10;
    c.f[15] = c.f[20]; CALL(fn::mat4_from_six_floats_0031A480, 0x00317AC8u);
    c.f[0] = reg(c, s2);
    ld128(align16(sp0 + 256u), c.r[a2]);
    ld128(align16(sp0 + 272u), c.r[a1]);
    c.f[1] = reg(c, s1);
    c.f[16] = fp::cvt_s_w(c.f[0]);
    ld128(align16(sp0 + 288u), c.r[v1]);
    ld128(align16(sp0 + 304u), c.r[v0]);
    li(c, a0, sp0 + 192u);
    st128(align16(reg(c, s0) + camara_con_matrices::matriz_proyeccion), c.r[a2]);
    st128(align16(reg(c, s0) + camara_con_matrices::matriz_proyeccion + 16u), c.r[a1]);
    c.f[0] = ld32(sp0 + 320u);
    st128(align16(reg(c, s0) + camara_con_matrices::matriz_proyeccion + 32u), c.r[v1]);
    c.f[15] = fp::cvt_s_w(c.f[1]);
    st128(align16(reg(c, s0) + camara_con_matrices::matriz_proyeccion + 48u), c.r[v0]);
    st32(sp0, c.f[21]);
    st32(sp0 + 8u, c.f[20]);
    c.f[12] = c.f[27];
    c.f[13] = c.f[26];
    c.f[14] = c.f[25];
    c.f[17] = c.f[24];
    c.f[18] = c.f[23];
    c.f[19] = c.f[22];
    c.budget -= 25;
    st32(sp0 + 16u, c.f[0]); CALL(fn::mat4_from_eight_floats_00317BC0, 0x00317B2Cu);
    ld128(align16(sp0 + 192u), c.r[t0]);
    li(c, a0, sp0 + 128u);
    ld128(align16(sp0 + 208u), c.r[a3]);
    li(c, a1, reg(c, s0) + camara_con_matrices::matriz_proyeccion);
    ld128(align16(sp0 + 224u), c.r[v1]);
    li(c, a2, reg(c, s0) + camara_con_matrices::matriz_pantalla);
    ld128(align16(sp0 + 240u), c.r[v0]);
    st128(align16(reg(c, s0) + camara_con_matrices::matriz_pantalla), c.r[t0]);
    st128(align16(reg(c, s0) + camara_con_matrices::matriz_pantalla + 16u), c.r[a3]);
    st128(align16(reg(c, s0) + camara_con_matrices::matriz_pantalla + 32u), c.r[v1]);
    c.budget -= 12;
    st128(align16(reg(c, s0) + camara_con_matrices::matriz_pantalla + 48u), c.r[v0]); CALL(fn::mat4_multiply_00322740, 0x00317B5Cu);
    ld128(align16(sp0 + 128u), c.r[a2]);
    ld128(align16(sp0 + 144u), c.r[a1]);
    ld128(align16(sp0 + 160u), c.r[a0]);
    ld128(align16(sp0 + 176u), c.r[v1]);
    st128(align16(reg(c, s0) + camara_con_matrices::matriz_combinada), c.r[a2]);
    st128(align16(reg(c, s0) + camara_con_matrices::matriz_combinada + 16u), c.r[a1]);
    st128(align16(reg(c, s0) + camara_con_matrices::matriz_combinada + 32u), c.r[a0]);
    st128(align16(reg(c, s0) + camara_con_matrices::matriz_combinada + 48u), c.r[v1]);
    c.r[ra].d[0] = ld64(sp0 + 112u);
    c.f[27] = ld32(sp0 + 60u);
    ld128(align16(sp0 + 96u), c.r[s2]);
    c.f[26] = ld32(sp0 + 56u);
    ld128(align16(sp0 + 80u), c.r[s1]);
    c.f[25] = ld32(sp0 + 52u);
    ld128(align16(sp0 + 64u), c.r[s0]);
    c.f[24] = ld32(sp0 + 48u);
    c.f[23] = ld32(sp0 + 44u);
    c.f[22] = ld32(sp0 + 40u);
    c.f[21] = ld32(sp0 + 36u);
    c.f[20] = ld32(sp0 + 32u);
    c.budget -= 22;
    RETURN_FRAME(320);
}

// FUN_00317BC0: arma en a0 (cuatro Vec4) una matriz a partir de f12..f19 (ocho floats) con productos y cocientes; deja una
// identidad en la pila antes. Conserva f20..f27. Evidencia: traduccion (FPU del EE con fcr31). Confianza: media en la cuenta,
// baja en el significado (parece una proyeccion perspectiva, es hipotesis).
bool mat4_from_eight_floats(Cpu &c, std::uint32_t depth) {
    enter(c, 128, 48);
    save(c, s0, 32);
    const std::uint32_t t = reg(c, sp);
    st32(t + 28u, c.f[27]);
    move(c, s0, a0);
    st32(t + 24u, c.f[26]);
    li(c, a0, t + 64u);
    st32(t + 20u, c.f[25]);
    st32(t + 16u, c.f[24]);
    st32(t + 12u, c.f[23]);
    st32(t + 8u, c.f[22]);
    st32(t + 4u, c.f[21]);
    st32(t, c.f[20]);
    c.f[23] = c.f[12];
    c.f[27] = c.f[13];
    c.f[22] = c.f[14];
    c.f[26] = c.f[15];
    c.f[21] = c.f[16];
    c.f[25] = c.f[17];
    c.f[24] = c.f[18];
    c.budget -= 22;
    c.f[20] = c.f[19];
    CALL(fn::mat4_set_identity_00322CE0, 0x00317C18u);
    c.f[2] = ld32(t + 136u);
    li(c, a1, t + 112u);
    li(c, v1, f32(1.0f));
    li(c, a3, t + 80u);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[23], c.f[27]);
    c.r[a0].sd[0] = i32(f32(2.0f));
    st32(reg(c, a1) + 12u, reg(c, v1));
    li(c, a2, t + 96u);
    c.f[1] = fp::ee::mul(c.fcr31, c.f[2], c.f[26]);
    c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[23]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[2]);
    st32(t + 64u, c.f[0]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[2], c.f[21]);
    ld128(align16(t + 64u), c.r[v1]);
    c.f[1] = fp::ee::div(c.fcr31, c.f[0], c.f[23]);
    st128(align16(reg(c, s0)), c.r[v1]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[23], c.f[22]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[2]);
    st32(reg(c, a3) + 4u, c.f[0]);
    c.f[3] = ld32(t + 128u);
    ld128(align16(reg(c, a3)), c.r[v1]);
    c.f[2] = reg(c, a0);
    st32(reg(c, a1), c.f[25]);
    st32(reg(c, a1) + 4u, c.f[24]);
    c.f[0] = c.f[3] ^ fp::kSign;
    st128(align16(reg(c, s0) + 16u), c.r[v1]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[3], c.f[20]);
    c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[2]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[2]);
    st32(reg(c, a2) + 8u, c.f[1]);
    st32(reg(c, a1) + 8u, c.f[0]);
    ld128(align16(reg(c, a2)), c.r[a0]);
    ld128(align16(reg(c, a1)), c.r[v1]);
    st128(align16(reg(c, s0) + 32u), c.r[a0]);
    st128(align16(reg(c, s0) + 48u), c.r[v1]);
    restore_ra(c, 48);
    c.f[27] = ld32(t + 28u);
    restore(c, s0, 32);
    c.f[26] = ld32(t + 24u);
    c.f[25] = ld32(t + 20u);
    c.f[24] = ld32(t + 16u);
    c.f[23] = ld32(t + 12u);
    c.f[22] = ld32(t + 8u);
    c.f[21] = ld32(t + 4u);
    c.f[20] = ld32(t);
    c.budget -= 50;
    return leave(c, 128);
}

// ---- bloque 37 ---------------------------------------------------------------------------------------------------------

// FUN_00317E20: con r0 = get_array_entry_wrapping_negative_index_003219E0(*(a1+28), 0), r1 = get_array_entry_wrapping_negative_index_003219E0(*r0, a2 & 0xFFFF) y vec4_from_object_or_origin_00318680(sp+144, r1) (f12 = *(r0+28)), toma
// f21 = *(r0+32) y n = *(*(a1+28)+16). Si n >= 2, para i = 1..n-1 (si n < 2 no hay vuelta):
// r = get_array_entry_wrapping_negative_index_003219E0(*(a1+28), i), s = get_array_entry_wrapping_negative_index_003219E0(*r, a2 & 0xFFFF), vec4_from_object_or_origin_00318680(sp+128, s) (f12 = *(r+28)), f20 = *(r+32), f1 = f21 + f20; si
// f1 > 0.0 llama object_normalize_pair_and_chain_003232C0(sp+112, sp+144, sp+128) con f12 = f20 / f1 y copia sp+112 a sp+144; f21 = f20. En ambos casos termina poniendo (0, 0, 0, 1.0) en la direccion a0 y luego los 16 bytes de sp+144 (sin valor de retorno propio: v0 queda como lo deje el codigo).
// Evidencia: traduccion. Confianza: baja.
bool object_call_chain_over_indexed_entries(Cpu &c, std::uint32_t depth) {
    enter(c, 160, 96);
    save(c, s4, 80);
    save(c, s3, 64);
    move(c, s3, a0);
    save(c, s2, 48);
    li(c, a0, ld32(reg(c, a1) + 28u));
    move(c, s2, a1);
    save(c, s1, 32);
    save(c, s0, 16);
    const std::uint32_t t = reg(c, sp);
    st32(t + 4u, c.f[21]);
    move(c, s0, a2);
    st32(t, c.f[20]);
    c.budget -= 15;
    li(c, a1, 0u);
    CALL(fn::get_array_entry_wrapping_negative_index_003219E0, 0x00317E5Cu);
    li(c, a0, ld32(reg(c, v0)));
    c.r[s0].d[0] = c.r[s0].d[0] & 65535ull;
    move(c, s1, v0);
    c.budget -= 5;
    move(c, a1, s0);
    CALL(fn::get_array_entry_wrapping_negative_index_003219E0, 0x00317E70u);
    c.f[12] = ld32(reg(c, s1) + 28u);
    li(c, a0, t + 144u);
    c.budget -= 4;
    move(c, a1, v0);
    CALL(fn::vec4_from_object_or_origin_00318680, 0x00317E80u);
    li(c, v1, ld32(reg(c, s2) + 28u));
    c.f[21] = ld32(reg(c, s1) + 32u);
    li(c, v1, ld32(reg(c, v1) + 16u));
    c.r[at].d[0] = c.r[v1].sd[0] < 2ll ? 1ull : 0ull;
    c.budget -= 6;
    li(c, s1, 1u);
    if (c.r[at].d[0] != 0ull) {
        li(c, v1, f32(1.0f));
        c.budget -= 1;
    } else {
        for (;;) {
            li(c, a0, ld32(reg(c, s2) + 28u));
            c.budget -= 3;
            move(c, a1, s1);
            CALL(fn::get_array_entry_wrapping_negative_index_003219E0, 0x00317EC4u);
            li(c, a0, ld32(reg(c, v0)));
            move(c, s4, v0);
            c.budget -= 4;
            move(c, a1, s0);
            CALL(fn::get_array_entry_wrapping_negative_index_003219E0, 0x00317ED4u);
            c.f[12] = ld32(reg(c, s4) + 28u);
            li(c, a0, t + 128u);
            c.budget -= 4;
            move(c, a1, v0);
            CALL(fn::vec4_from_object_or_origin_00318680, 0x00317EE4u);
            c.f[20] = ld32(reg(c, s4) + 32u);
            c.f[0] = 0u;
            c.f[1] = fp::ee::add(c.fcr31, c.f[21], c.f[20]);
            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
            c.budget -= 6;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.budget -= 1;
            } else {
                c.f[12] = fp::ee::div(c.fcr31, c.f[20], c.f[1]);
                li(c, a0, t + 112u);
                li(c, a1, t + 144u);
                c.budget -= 7;
                li(c, a2, t + 128u);
                CALL(fn::object_normalize_pair_and_chain_003232C0, 0x00317F3Cu);
                ld128(align16(t + 112u), c.r[v1]);
                c.budget -= 3;
                st128(align16(t + 144u), c.r[v1]);
                if (c.budget < 0 && preempt(c)) {
                    c.pc = 0x00317F00u | kUnwind;
                    return true;
                }
            }
            // 0x317F00
            li(c, v1, ld32(reg(c, s2) + 28u));
            li(c, s1, reg(c, s1) + 1u);
            li(c, v1, ld32(reg(c, v1) + 16u));
            c.r[v1].d[0] = c.r[s1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
            c.budget -= 6;
            c.f[21] = c.f[20];
            if (c.r[v1].d[0] != 0ull) {
                if (c.budget < 0 && preempt(c)) {
                    c.pc = 0x00317EB8u | kUnwind;
                    return true;
                }
                continue;
            }
            c.budget -= 2;
            li(c, v1, f32(1.0f));
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x00317E9Cu | kUnwind;
                return true;
            }
            break;
        }
    }
    // 0x317E9C
    st32(reg(c, s3), 0u);
    st32(reg(c, s3) + 12u, reg(c, v1));
    st32(reg(c, s3) + 4u, 0u);
    st32(reg(c, s3) + 8u, 0u);
    ld128(align16(t + 144u), c.r[v1]);
    c.budget -= 7;
    st128(align16(reg(c, s3)), c.r[v1]);
    restore_ra(c, 96);
    restore(c, s4, 80);
    c.f[21] = ld32(t + 4u);
    restore(c, s3, 64);
    c.f[20] = ld32(t);
    restore(c, s2, 48);
    restore(c, s1, 32);
    restore(c, s0, 16);
    c.budget -= 10;
    return leave(c, 160);
}

// FUN_00317F70: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 318610, 3219E0, 323A50, 323B10, 323BE0. Evidencia: traduccion. Confianza: baja.
bool node_accumulate_weighted_vec4_average_00317F70(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 176u); sp0 = reg(c, sp);
    li(c, v1, ld32(reg(c, a1) + 28u));
    st64(sp0 + 96u, c.r[ra].d[0]);
    st128(align16(sp0 + 80u), c.r[s4]);
    st128(align16(sp0 + 64u), c.r[s3]);
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 16u), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    st32(sp0 + 4u, c.f[21]);
    st32(sp0, c.f[20]);
    st32(sp0 + 160u, 0u);
    c.f[21] = c.f[12];
    st32(sp0 + 164u, 0u);
    st32(sp0 + 168u, 0u);
    st32(sp0 + 172u, 0u);
    li(c, v1, ld32(reg(c, v1) + 16u));
    c.budget -= 20;
    { const bool t = c.r[v1].sd[0] > 0; li(c, s0, reg(c, v1) - 1u);
        if (t) {
            c.r[s3].d[0] = c.r[a2].d[0] & 65535ull;
            c.budget -= 1;
            { bool again;
            do {
                li(c, a0, ld32(reg(c, s1) + 28u));
                c.budget -= 3;
                c.r[a1].d[0] = c.r[s0].d[0]; CALL(fn::get_array_entry_wrapping_negative_index_003219E0, 0x00317FDCu);
                c.f[20] = ld32(reg(c, v0) + 32u);
                c.f[0] = 0u;
                fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[0]));
                c.budget -= 6;
                { const bool t = !(c.fcr31 & kFpuCondition); c.r[s4].d[0] = c.r[v0].d[0];
                    if (t) {
                        li(c, a0, ld32(reg(c, s4)));
                        c.budget -= 3;
                        c.r[a1].d[0] = c.r[s3].d[0]; CALL(fn::get_array_entry_wrapping_negative_index_003219E0, 0x00318018u);
                        c.f[12] = ld32(reg(c, s4) + 28u);
                        c.r[a1].d[0] = c.r[v0].d[0];
                        c.budget -= 4;
                        li(c, a0, sp0 + 112u); CALL(fn::vec4_from_object_4_or_origin_00318610, 0x00318028u);
                        c.f[12] = c.f[20];
                        li(c, a0, sp0 + 128u);
                        c.budget -= 4;
                        li(c, a1, sp0 + 112u); CALL(fn::vec4_scale_00323B10, 0x00318038u);
                        li(c, a0, sp0 + 144u);
                        li(c, a1, sp0 + 128u);
                        c.budget -= 4;
                        c.f[12] = c.f[21]; CALL(fn::vec4_divide_copy_00323A50, 0x00318048u);
                        li(c, a0, sp0 + 160u);
                        c.budget -= 3;
                        li(c, a1, sp0 + 144u); CALL(fn::vec4_add_in_place_00323BE0, 0x00318054u);
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x00317FF8u); goto L_00317FF8; } }
                    }
                }
                c.budget -= 1;
L_00317FF8:;
                c.r[v1].d[0] = c.r[s0].d[0];
                c.budget -= 3;
                again = c.r[v1].sd[0] > 0; li(c, s0, reg(c, s0) - 1u);
                if (again) { YIELD_AT(0x00317FD0u); }
            } while (again); }
            c.budget -= 2;
            ld128(align16(sp0 + 160u), c.r[v1]);
            YIELD_AT(0x00317FC4u);
        } else {
            ld128(align16(sp0 + 160u), c.r[v1]);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    st128(align16(reg(c, s2)), c.r[v1]);
    c.r[ra].d[0] = ld64(sp0 + 96u);
    ld128(align16(sp0 + 80u), c.r[s4]);
    c.f[21] = ld32(sp0 + 4u);
    ld128(align16(sp0 + 64u), c.r[s3]);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 10;
    RETURN_FRAME(176);
}

// ---- bloque 39 ---------------------------------------------------------------------------------------------------------

// FUN_00318450: con x = *a1 (f20 = f12 de entrada): si x != 0 llama *(*(x+16)+12)(sp+144) y toma el Vec4 devuelto; si no usa (0, 0, 0, 1.0) de sp+128.
// quaternion_to_mat4_00323440(sp+272, sp+192) con ese Vec4 copiado a sp+192 (antes escribe (0, 0, 0, 1.0) alli). Con y = *(a1+4): si y != 0 llama
// *(*(y+16)+16)(sp+80) con f12 = f20, si no usa (0, 0, 0, 1.0); copia a sp+320 y mat4_set_identity_00322CE0(sp+208). Con z = *(a1+8): igual con sp+112 o
// (1.0, 1.0, 1.0, 1.0); math_matrix_set_diagonal_from_vec3_003227F0(sp+208, sp+160) y mat4_multiply_00322740(a0, sp+208, sp+272). Evidencia: traduccion. Confianza: baja.
bool object_combine_three_slot_vec4s(Cpu &c, std::uint32_t depth) {
    enter(c, 336, 48);
    save(c, s1, 32);
    save(c, s0, 16);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a0);
    move(c, s0, a1);
    li(c, a1, ld32(reg(c, a1)));
    st32(t, c.f[20]);
    c.budget -= 10;
    c.f[20] = c.f[12];
    if (c.r[a1].d[0] == 0ull) {
        li(c, v0, f32(1.0f));
        st32(t + 128u, 0u);
        st32(t + 140u, reg(c, v0));
        li(c, v1, t + 128u);
        st32(t + 132u, 0u);
        c.budget -= 7;
        st32(t + 136u, 0u);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0031848Cu | kUnwind;
            return true;
        }
    } else {
        li(c, t9, ld32(reg(c, a1) + 16u));
        li(c, t9, ld32(reg(c, t9) + 12u));
        c.budget -= 4;
        li(c, a0, t + 144u);
        if (!jalv(c, 0x00318488u, depth)) return true;
        li(c, v1, t + 144u);
        c.budget -= 1;
    }
    // 0x31848C
    li(c, v0, f32(1.0f));
    st32(t + 192u, 0u);
    st32(t + 204u, reg(c, v0));
    li(c, a0, t + 272u);
    st32(t + 196u, 0u);
    li(c, a1, t + 192u);
    st32(t + 200u, 0u);
    ld128(align16(reg(c, v1)), c.r[v0]);
    c.budget -= 10;
    st128(align16(t + 192u), c.r[v0]);
    CALL(fn::quaternion_to_mat4_00323440, 0x003184B4u);
    li(c, a1, ld32(reg(c, s0) + 4u));
    c.budget -= 3;
    li(c, v0, f32(1.0f));
    if (c.r[a1].d[0] == 0ull) {
        st32(t + 64u, 0u);
        st32(t + 76u, reg(c, v0));
        li(c, v0, t + 64u);
        st32(t + 68u, 0u);
        c.budget -= 6;
        st32(t + 72u, 0u);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x003184D8u | kUnwind;
            return true;
        }
    } else {
        li(c, t9, ld32(reg(c, a1) + 16u));
        li(c, a0, t + 80u);
        li(c, t9, ld32(reg(c, t9) + 16u));
        c.budget -= 5;
        c.f[12] = c.f[20];
        if (!jalv(c, 0x003184D4u, depth)) return true;
        li(c, v0, t + 80u);
        c.budget -= 1;
    }
    // 0x3184D8
    ld128(align16(reg(c, v0)), c.r[v0]);
    li(c, a0, t + 208u);
    c.budget -= 4;
    st128(align16(t + 320u), c.r[v0]);
    CALL(fn::mat4_set_identity_00322CE0, 0x003184E8u);
    li(c, a1, ld32(reg(c, s0) + 8u));
    c.budget -= 3;
    li(c, v0, f32(1.0f));
    if (c.r[a1].d[0] == 0ull) {
        li(c, v1, t + 96u);
        st32(t + 96u, reg(c, v0));
        st32(t + 100u, reg(c, v0));
        st32(t + 104u, reg(c, v0));
        c.budget -= 6;
        st32(t + 108u, reg(c, v0));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0031850Cu | kUnwind;
            return true;
        }
    } else {
        li(c, t9, ld32(reg(c, a1) + 16u));
        c.f[12] = c.f[20];
        li(c, t9, ld32(reg(c, t9) + 16u));
        c.budget -= 5;
        li(c, a0, t + 112u);
        if (!jalv(c, 0x00318508u, depth)) return true;
        li(c, v1, t + 112u);
        c.budget -= 1;
    }
    // 0x31850C
    ld128(align16(reg(c, v1)), c.r[v0]);
    li(c, a0, t + 208u);
    li(c, a1, t + 160u);
    c.budget -= 5;
    st128(align16(t + 160u), c.r[v0]);
    CALL(fn::math_matrix_set_diagonal_from_vec3_003227F0, 0x00318520u);
    move(c, a0, s1);
    li(c, a1, t + 208u);
    c.budget -= 4;
    li(c, a2, t + 272u);
    CALL(fn::mat4_multiply_00322740, 0x00318530u);
    c.budget -= 2;
    restore_ra(c, 48);
    c.f[20] = ld32(t);
    restore(c, s1, 32);
    restore(c, s0, 16);
    c.budget -= 5;
    return leave(c, 336);
}

bool vec4_from_object_8_or_ones(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 64u);
    li(c, a1, ld32(reg(c, a1) + 8u));
    st64(reg(c, sp) + 16u, c.r[ra].d[0]);
    save(c, s0, 0);
    c.budget -= 6;
    move(c, s0, a0);
    if (c.r[a1].d[0] != 0ull) {
        li(c, t9, ld32(reg(c, a1) + 16u));
        li(c, t9, ld32(reg(c, t9) + 16u));
        c.budget -= 4;
        li(c, a0, reg(c, sp) + 48u);
        if (!jalv(c, 0x003185C8u, depth)) return true;
        li(c, a0, reg(c, sp) + 48u);
        c.budget -= 1;
    } else {
        li(c, v1, f32(1.0f));
        li(c, a0, reg(c, sp) + 32u);
        st32(reg(c, sp) + 32u, reg(c, v1));
        st32(reg(c, sp) + 36u, reg(c, v1));
        st32(reg(c, sp) + 40u, reg(c, v1));
        c.budget -= 7;
        st32(reg(c, sp) + 44u, reg(c, v1));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x003185CCu | kUnwind;
            return true;
        }
    }
    ld128(align16(reg(c, a0)), c.r[v1]);
    c.budget -= 3;
    st128(align16(reg(c, s0)), c.r[v1]);
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 4;
    return leave(c, 64);
}

// vec4_from_object_4_or_origin_00318610 y FUN_003185A0: *out = Vec4 que devuelve un metodo virtual de un objeto al que apunta un campo de a1
// (+4 con el metodo +16 de su tabla en la primera; +8 con el metodo +16 en la segunda), o un Vec4 por defecto si el campo es
// nulo ((0,0,0,1) y (1,1,1,1)). Evidencia: traduccion. Confianza: baja (que devuelva un Vec4 sale de que se copian 16
// bytes desde el buffer que se le pasa; no se sabe cual metodo es).
bool vec4_from_object_4_or_origin(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 64u);
    li(c, a1, ld32(reg(c, a1) + 4u));
    st64(reg(c, sp) + 16u, c.r[ra].d[0]);
    save(c, s0, 0);
    c.budget -= 6;
    move(c, s0, a0);
    if (c.r[a1].d[0] != 0ull) {
        li(c, t9, ld32(reg(c, a1) + 16u));
        li(c, t9, ld32(reg(c, t9) + 16u));
        c.budget -= 4;
        li(c, a0, reg(c, sp) + 48u);
        if (!jalv(c, 0x00318638u, depth)) return true;
        li(c, v1, reg(c, sp) + 48u);
        c.budget -= 1;
    } else {
        li(c, v1, f32(1.0f));
        st32(reg(c, sp) + 32u, 0u);
        st32(reg(c, sp) + 44u, reg(c, v1));
        li(c, v1, reg(c, sp) + 32u);
        st32(reg(c, sp) + 36u, 0u);
        c.budget -= 7;
        st32(reg(c, sp) + 40u, 0u);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0031863Cu | kUnwind;
            return true;
        }
    }
    ld128(align16(reg(c, v1)), c.r[v1]);
    c.budget -= 3;
    st128(align16(reg(c, s0)), c.r[v1]);
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 4;
    return leave(c, 64);
}

// FUN_00318680: *out = Vec4 que da el metodo +12 de la tabla del objeto al que apunta *a1 (el metodo recibe sp+48), o
// (0, 0, 0, 1) si *a1 es nulo (a0 = out, a1 = puntero a puntero).
// Evidencia: traduccion de 0x318680. Confianza: baja.
bool vec4_from_object_or_origin(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 64u);
    li(c, a1, ld32(reg(c, a1)));
    st64(reg(c, sp) + 16u, c.r[ra].d[0]);
    save(c, s0, 0);
    c.budget -= 6;
    move(c, s0, a0);
    if (c.r[a1].d[0] != 0ull) {
        li(c, t9, ld32(reg(c, a1) + 16u));
        li(c, t9, ld32(reg(c, t9) + 12u));
        c.budget -= 4;
        li(c, a0, reg(c, sp) + 48u);
        if (!jalv(c, 0x003186A8u, depth)) return true;
        li(c, a0, reg(c, sp) + 48u);
        c.budget -= 1;
    } else {
        li(c, v1, f32(1.0f));
        st32(reg(c, sp) + 32u, 0u);
        st32(reg(c, sp) + 44u, reg(c, v1));
        li(c, a0, reg(c, sp) + 32u);
        st32(reg(c, sp) + 36u, 0u);
        c.budget -= 7;
        st32(reg(c, sp) + 40u, 0u);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x003186ACu | kUnwind;
            return true;
        }
    }
    li(c, v1, f32(1.0f));
    st32(reg(c, s0), 0u);
    st32(reg(c, s0) + 12u, reg(c, v1));
    st32(reg(c, s0) + 4u, 0u);
    st32(reg(c, s0) + 8u, 0u);
    ld128(align16(reg(c, a0)), c.r[v1]);
    c.budget -= 8;
    st128(align16(reg(c, s0)), c.r[v1]);
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 4;
    return leave(c, 64);
}

// ---- bloque 15 ---------------------------------------------------------------------------------------------------------

// FUN_003188A0: si la mascara 0x2 de *(a0+140) esta puesta, multiplica con mat4_multiply_00322740(sp+64, a0, a1) una Mat4, la copia a a0+64
// y borra esa mascara (&= ~2). Despues recorre los elementos 0..n-1 (n = *(*(*(a0+132))+16)) del objeto de +132 llamando a
// get_array_entry_wrapping_negative_index_003219E0(*(+132), i) y a un metodo virtual (+16 del vtable de +144) con (resultado, a0+64, a2). Evidencia: traduccion.
// Confianza: baja.
bool object_apply_mat4_and_notify_children(Cpu &c, std::uint32_t depth) {
    enter(c, 128, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a0);
    li(c, v1, ld32(reg(c, a0) + 140u));
    c.r[v1].d[0] = c.r[v1].d[0] & 2ull;
    c.budget -= 10;
    const bool has_flag = c.r[v1].d[0] != 0ull;
    move(c, s0, a2);
    if (has_flag) {
        move(c, a2, a1);
        li(c, a0, t + 64u);
        c.budget -= 4;
        move(c, a1, s1);
        CALL(fn::mat4_multiply_00322740, 0x00318930u);
        li(c, a0, ld32(reg(c, s1) + 140u));
        li(c, v1, 0u - 3u);
        ld128(align16(t + 64u), c.r[t0]);
        ld128(align16(t + 80u), c.r[a3]);
        ld128(align16(t + 96u), c.r[a2]);
        ld128(align16(t + 112u), c.r[a1]);
        c.r[v1].d[0] = c.r[a0].d[0] & c.r[v1].d[0];
        st128(align16(reg(c, s1) + 64u), c.r[t0]);
        st128(align16(reg(c, s1) + 80u), c.r[a3]);
        st128(align16(reg(c, s1) + 96u), c.r[a2]);
        st128(align16(reg(c, s1) + 112u), c.r[a1]);
        c.budget -= 13;
        st32(reg(c, s1) + 140u, reg(c, v1));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x003188C8u | kUnwind;
            return true;
        }
    }
    li(c, v1, ld32(reg(c, s1) + 132u));
    c.budget -= 3;
    bool run = c.r[v1].d[0] != 0ull;
    if (run) {
        li(c, v1, ld32(reg(c, v1)));
        li(c, v1, ld32(reg(c, v1) + 16u));
        c.budget -= 4;
        run = !(c.r[v1].sd[0] <= 0);
        li(c, s2, reg(c, v1) - 1u);
    }
    while (run) {
        li(c, v0, ld32(reg(c, s1) + 132u));
        li(c, a0, ld32(reg(c, v0)));
        c.budget -= 4;
        move(c, a1, s2);
        CALL(fn::get_array_entry_wrapping_negative_index_003219E0, 0x003188F4u);
        li(c, t9, ld32(reg(c, v0) + 144u));
        move(c, a0, v0);
        li(c, a1, reg(c, s1) + 64u);
        li(c, t9, ld32(reg(c, t9) + 16u));
        c.budget -= 6;
        move(c, a2, s0);
        if (!jalv(c, 0x0031890Cu, depth)) return true;
        move(c, v1, s2);
        c.budget -= 3;
        const bool again = c.r[v1].sd[0] > 0;
        li(c, s2, reg(c, s2) - 1u);
        if (again) {
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x003188E4u | kUnwind;
                return true;
            }
            continue;
        }
        break;
    }
    c.budget -= 2;
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 128);
}

// FUN_00318DC0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 3219E0, 3226E0, 322740, 3227F0, 3229D0, 322CE0, 323440; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool node_compose_world_matrix_from_rotation_00318DC0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 256u); sp0 = reg(c, sp);
    st64(sp0 + 48u, c.r[ra].d[0]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    li(c, v1, ld32(reg(c, a0) + nodo_transformacion::banderas));
    c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
    c.budget -= 11;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s0].d[0] = c.r[a2].d[0];  if (t) { goto L_00318E58; } }
L_00318DEC:;
    li(c, v1, ld32(reg(c, s2) + nodo_transformacion::banderas));
    c.r[v1].d[0] = c.r[v1].d[0] & 2ull;
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[a2].d[0] = c.r[s1].d[0];
        if (t) {
            li(c, a0, sp0 + 192u);
            c.budget -= 3;
            c.r[a1].d[0] = c.r[s2].d[0]; CALL(fn::mat4_multiply_00322740, 0x00318EE0u);
            li(c, a0, ld32(reg(c, s2) + nodo_transformacion::banderas));
            li(c, v1, 0u - 3u);
            ld128(align16(sp0 + 192u), c.r[t0]);
            ld128(align16(sp0 + 208u), c.r[a3]);
            ld128(align16(sp0 + 224u), c.r[a2]);
            ld128(align16(sp0 + 240u), c.r[a1]);
            c.r[v1].d[0] = c.r[a0].d[0] & c.r[v1].d[0];
            st128(align16(reg(c, s2) + nodo_transformacion::matriz_mundo), c.r[t0]);
            st128(align16(reg(c, s2) + nodo_transformacion::matriz_mundo + 16u), c.r[a3]);
            st128(align16(reg(c, s2) + nodo_transformacion::matriz_mundo + 32u), c.r[a2]);
            st128(align16(reg(c, s2) + nodo_transformacion::matriz_mundo + 48u), c.r[a1]);
            c.budget -= 13;
            st32(reg(c, s2) + nodo_transformacion::banderas, reg(c, v1));
            YIELD_AT(0x00318DFCu);
        }
    }
    li(c, v1, ld32(reg(c, s2) + nodo_transformacion::lista_hijos));
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        li(c, v1, ld32(reg(c, v1)));
        li(c, v1, ld32(reg(c, v1) + 16u));
        c.budget -= 4;
        { const bool t = c.r[v1].sd[0] <= 0; li(c, s1, reg(c, v1) - 1u);
            if (!t) {
                { bool again;
                do {
                    li(c, v0, ld32(reg(c, s2) + nodo_transformacion::lista_hijos));
                    li(c, a0, ld32(reg(c, v0)));
                    c.budget -= 4;
                    c.r[a1].d[0] = c.r[s1].d[0]; CALL(fn::get_array_entry_wrapping_negative_index_003219E0, 0x00318E28u);
                    li(c, t9, ld32(reg(c, v0) + 144u));
                    c.r[a0].d[0] = c.r[v0].d[0];
                    li(c, a1, reg(c, s2) + nodo_transformacion::matriz_mundo);
                    li(c, t9, ld32(reg(c, t9) + 16u));
                    c.budget -= 6;
                    c.r[a2].d[0] = c.r[s0].d[0]; VCALL(0x00318E40u);
                    c.r[v1].d[0] = c.r[s1].d[0];
                    c.budget -= 3;
                    again = c.r[v1].sd[0] > 0; li(c, s1, reg(c, s1) - 1u);
                    if (again) { YIELD_AT(0x00318E18u); }
                } while (again); }
                c.budget -= 1;
            }
        }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 48u);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 5;
    RETURN_FRAME(256);
L_00318E58:;
    c.budget -= 2;
    CALL(fn::mat4_set_identity_00322CE0, 0x00318E60u);
    c.r[a0].d[0] = c.r[s2].d[0];
    c.budget -= 3;
    li(c, a1, reg(c, s2) + nodo_transformacion::escala); CALL(fn::math_matrix_set_diagonal_from_vec3_003227F0, 0x00318E6Cu);
    li(c, v0, ld32(reg(c, s2) + nodo_transformacion::banderas));
    c.r[v0].d[0] = c.r[v0].d[0] & 4ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] == 0ull; li(c, a0, sp0 + 64u);
        if (!t) {
            li(c, a0, sp0 + 128u);
            c.budget -= 3;
            li(c, a1, reg(c, s2) + nodo_transformacion::rotacion); CALL(fn::quaternion_to_mat4_00323440, 0x00318E88u);
            ld128(align16(reg(c, s2) + nodo_transformacion::posicion), c.r[v1]);
            li(c, v0, sp0 + 128u);
            c.budget -= 4;
            st128(align16(reg(c, v0) + 48u), c.r[v1]);
        } else {
            c.budget -= 2;
            CALL(fn::mat4_set_identity_00322CE0, 0x00318EA0u);
            li(c, a0, sp0 + 64u);
            c.budget -= 3;
            li(c, a1, reg(c, s2) + nodo_transformacion::rotacion); CALL(fn::mat4_build_from_angles_a_003229D0, 0x00318EACu);
            ld128(align16(reg(c, s2) + nodo_transformacion::posicion), c.r[v1]);
            st128(align16(reg(c, v0) + matriz_desde_angulos::fila_traslacion), c.r[v1]);
            c.budget -= 2;
        }
    }
    c.r[a0].d[0] = c.r[s2].d[0];
    c.budget -= 3;
    c.r[a1].d[0] = c.r[v0].d[0]; CALL(fn::mat4_multiply_in_place_003226E0, 0x00318EC0u);
    li(c, a0, ld32(reg(c, s2) + nodo_transformacion::banderas));
    li(c, v1, 0u - 2u);
    c.r[v1].d[0] = c.r[a0].d[0] & c.r[v1].d[0];
    c.budget -= 5;
    { const bool t = 0ull == 0ull; st32(reg(c, s2) + nodo_transformacion::banderas, reg(c, v1));  if (t) { YIELD_AT(0x00318DECu); goto L_00318DEC; } }
}

// FUN_00318F30: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 3226E0, 3227F0, 3229D0, 322CE0, 323440. Evidencia: traduccion. Confianza: baja.
bool node_build_rotation_matrix_quat_angles_00318F30(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    st64(sp0 + 16u, c.r[ra].d[0]);
    st128(align16(sp0), c.r[s0]);
    c.budget -= 5;
    c.r[s0].d[0] = c.r[a0].d[0]; CALL(fn::mat4_set_identity_00322CE0, 0x00318F44u);
    c.r[a0].d[0] = c.r[s0].d[0];
    c.budget -= 3;
    li(c, a1, reg(c, s0) + matriz_de_nodo::escala); CALL(fn::math_matrix_set_diagonal_from_vec3_003227F0, 0x00318F50u);
    li(c, v0, ld32(reg(c, s0) + matriz_de_nodo::banderas));
    c.r[v0].d[0] = c.r[v0].d[0] & 4ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] == 0ull; li(c, a0, sp0 + 32u);
        if (!t) {
            li(c, a0, sp0 + 96u);
            c.budget -= 3;
            li(c, a1, reg(c, s0) + matriz_de_nodo::rotacion_quat_o_angulos); CALL(fn::quaternion_to_mat4_00323440, 0x00318F6Cu);
            ld128(align16(reg(c, s0) + matriz_de_nodo::posicion), c.r[v1]);
            li(c, v0, sp0 + 96u);
            c.budget -= 4;
            st128(align16(reg(c, v0) + 48u), c.r[v1]);
        } else {
            c.budget -= 2;
            CALL(fn::mat4_set_identity_00322CE0, 0x00318F84u);
            li(c, a0, sp0 + 32u);
            c.budget -= 3;
            li(c, a1, reg(c, s0) + matriz_de_nodo::rotacion_quat_o_angulos); CALL(fn::mat4_build_from_angles_a_003229D0, 0x00318F90u);
            ld128(align16(reg(c, s0) + matriz_de_nodo::posicion), c.r[v1]);
            st128(align16(reg(c, v0) + matriz_desde_angulos::fila_traslacion), c.r[v1]);
            c.budget -= 2;
        }
    }
    c.r[a0].d[0] = c.r[s0].d[0];
    c.budget -= 3;
    c.r[a1].d[0] = c.r[v0].d[0]; CALL(fn::mat4_multiply_in_place_003226E0, 0x00318FA4u);
    c.r[ra].d[0] = ld64(sp0 + 16u);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 4;
    RETURN_FRAME(160);
}

// FUN_0031A050: tres pasos segun las mascaras de *(a0+140): 0x1 -> node_build_rotation_matrix_quat_angles_00318F30(a0) y borra esa mascara; 0x2 -> mat4_multiply_00322740(sp+64, a0,
// a2=a1), copia 64 bytes de sp+64 a a0+64 y borra esa mascara; 0x40 -> call_each_reverse_0031C270(*(a0+236)), si no: guarda a2 en +236. Despues recorre los
// elementos n-1..0 (n = *(*(*(a0+132))+16)) llamando get_array_entry_wrapping_negative_index_003219E0(*(*(a0+132)), i) y una funcion indirecta *(*(r+144)+16) con (r, a0+64,
// *(a0+236)). Evidencia: traduccion. Confianza: baja.
bool object_flush_flags_and_notify_children(Cpu &c, std::uint32_t depth) {
    enter(c, 128, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    move(c, s2, a0);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a1);
    li(c, v1, ld32(reg(c, a0) + 140u));
    c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
    c.budget -= 11;
    const bool f1 = c.r[v1].d[0] != 0ull;
    move(c, s0, a2);
    if (f1) {
        c.budget -= 2;
        CALL(fn::node_build_rotation_matrix_quat_angles_00318F30, 0x0031A100u);
        li(c, a0, ld32(reg(c, s2) + 140u));
        li(c, v1, 0u - 2u);
        c.r[v1].d[0] = c.r[a0].d[0] & c.r[v1].d[0];
        c.budget -= 5;
        st32(reg(c, s2) + 140u, reg(c, v1));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0031A07Cu | kUnwind;
            return true;
        }
    }
    li(c, v1, ld32(reg(c, s2) + 140u));
    c.r[v1].d[0] = c.r[v1].d[0] & 2ull;
    c.budget -= 4;
    const bool f2 = c.r[v1].d[0] != 0ull;
    move(c, a2, s1);
    if (f2) {
        li(c, a0, t + 64u);
        c.budget -= 3;
        move(c, a1, s2);
        CALL(fn::mat4_multiply_00322740, 0x0031A120u);
        li(c, a0, ld32(reg(c, s2) + 140u));
        li(c, v1, 0u - 3u);
        ld128(align16(t + 64u), c.r[t0]);
        ld128(align16(t + 80u), c.r[a3]);
        ld128(align16(t + 96u), c.r[a2]);
        ld128(align16(t + 112u), c.r[a1]);
        c.r[v1].d[0] = c.r[a0].d[0] & c.r[v1].d[0];
        st128(align16(reg(c, s2) + 64u), c.r[t0]);
        st128(align16(reg(c, s2) + 80u), c.r[a3]);
        st128(align16(reg(c, s2) + 96u), c.r[a2]);
        st128(align16(reg(c, s2) + 112u), c.r[a1]);
        c.budget -= 13;
        st32(reg(c, s2) + 140u, reg(c, v1));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0031A08Cu | kUnwind;
            return true;
        }
    }
    li(c, v1, ld32(reg(c, s2) + 140u));
    c.r[v1].d[0] = c.r[v1].d[0] & 64ull;
    c.budget -= 4;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, ld32(reg(c, s2) + 236u));
        CALL(fn::call_each_reverse_0031C270, 0x0031A15Cu);
        c.budget -= 2;
        li(c, v1, ld32(reg(c, s2) + 132u));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0031A0A4u | kUnwind;
            return true;
        }
    } else {
        st32(reg(c, s2) + 236u, reg(c, s0));
        li(c, v1, ld32(reg(c, s2) + 132u));
        c.budget -= 2;
    }
    c.budget -= 2;
    bool run = c.r[v1].d[0] != 0ull;
    if (run) {
        li(c, v1, ld32(reg(c, v1)));
        li(c, v1, ld32(reg(c, v1) + 16u));
        c.budget -= 4;
        run = !(c.r[v1].sd[0] <= 0);
        li(c, s0, reg(c, v1) - 1u);
    }
    while (run) {
        li(c, v0, ld32(reg(c, s2) + 132u));
        li(c, a0, ld32(reg(c, v0)));
        c.budget -= 4;
        move(c, a1, s0);
        CALL(fn::get_array_entry_wrapping_negative_index_003219E0, 0x0031A0CCu);
        li(c, t9, ld32(reg(c, v0) + 144u));
        move(c, a0, v0);
        li(c, a2, ld32(reg(c, s2) + 236u));
        li(c, t9, ld32(reg(c, t9) + 16u));
        c.budget -= 6;
        li(c, a1, reg(c, s2) + 64u);
        if (!jalv(c, 0x0031A0E4u, depth)) return true;
        move(c, v1, s0);
        c.budget -= 3;
        const bool again = c.r[v1].sd[0] > 0;
        li(c, s0, reg(c, s0) - 1u);
        if (again) {
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x0031A0BCu | kUnwind;
                return true;
            }
            continue;
        }
        break;
    }
    c.budget -= 2;
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 128);
}

// FUN_0031C930: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool giftag_set_primitive_type_bits_0031C930(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    li(c, v1, 0u - 8u);
    li(c, t1, ld32(reg(c, a0) + empaquetador_cuadpalabras::paquete_actual));
    mmi::pcpyld(c.r[t0], c.r[zero], c.r[v1]);
    c.r[a2].sd[0] = sx(0xFC000000u);
    c.r[v1].d[0] = 0ull | 65535ull;
    c.r[a2].d[0] = c.r[a2].d[0] | 32767ull;
    c.r[v1].d[0] = c.r[v1].d[0] << 16;
    c.r[a2].d[0] = c.r[a2].d[0] << 32;
    c.r[v1].d[0] = c.r[v1].d[0] | 65535ull;
    c.r[a3].d[0] = c.r[v1].d[0] | c.r[a2].d[0];
    c.r[a1].d[0] = c.r[a1].d[0] << 32;
    c.r[v1].d[0] = ld64(reg(c, t1));
    c.r[a1].d[0] = u64(c.r[a1].sd[0] >> 32);
    c.r[a2].d[0] = c.r[v1].d[0] << 6;
    c.r[a2].d[0] = c.r[a2].d[0] >> 53;
    c.r[v1].d[0] = c.r[v1].d[0] & c.r[a3].d[0];
    c.r[a2].d[0] = c.r[a2].d[0] & c.r[t0].d[0];
    c.r[a2].d[0] = c.r[a2].d[0] & 2047ull;
    c.r[a2].d[0] = c.r[a2].d[0] << 47;
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a2].d[0];
    st64(reg(c, t1), c.r[v1].d[0]);
    li(c, a2, ld32(reg(c, a0) + empaquetador_cuadpalabras::paquete_actual));
    c.r[a0].d[0] = ld64(reg(c, a2));
    c.r[v1].d[0] = c.r[a0].d[0] & c.r[a3].d[0];
    c.r[a0].d[0] = c.r[a0].d[0] << 6;
    c.r[a0].d[0] = c.r[a0].d[0] >> 53;
    c.r[a0].d[0] = c.r[a0].d[0] | c.r[a1].d[0];
    c.r[a0].d[0] = c.r[a0].d[0] & 2047ull;
    c.r[a0].d[0] = c.r[a0].d[0] << 47;
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    c.budget -= 32;
    { const std::uint32_t to = reg(c, ra); st64(reg(c, a2), c.r[v1].d[0]);  c.pc = to; return true; }
}

// FUN_0031D0A0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 1022A0, 124DC0, 321FE0, 323FA0. Evidencia: traduccion. Confianza: baja.
bool packet_buffers_construct_and_clear_0031D0A0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    st64(sp0 + 48u, c.r[ra].d[0]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    c.budget -= 9;
    c.r[s0].d[0] = c.r[a2].d[0]; CALL(fn::construct_with_table_and_count_four_00323FA0, 0x0031D0C4u);
    c.r[v0].sd[0] = sx(0x004D0000u);
    c.r[v1].sd[0] = sx(0x004D0000u);
    li(c, v0, reg(c, v0) - 15712u);
    li(c, v1, reg(c, v1) - 15692u);
    st32(reg(c, s2) + lote_sprites::tabla_virtual, reg(c, v0));
    li(c, a0, reg(c, s2) + lote_sprites::buffer_alineado);
    c.r[v0].d[0] = c.r[s1].d[0] & 65535ull;
    st32(reg(c, s2) + 12u, reg(c, v1));
    li(c, v0, reg(c, v0) << 4);
    li(c, a2, 128u);
    li(c, v0, reg(c, v0) - 1u);
    li(c, v0, reg(c, v0) >> 4);
    li(c, v0, reg(c, v0) + 1u);
    c.r[v0].d[0] = c.r[v0].d[0] << 32;
    c.r[v0].d[0] = c.r[v0].d[0] >> 32;
    li(c, v0, reg(c, v0) << 4);
    c.budget -= 18;
    li(c, a1, reg(c, v0) + 48u); CALL(fn::aligned_buffer_construct_and_alloc_00321FE0, 0x0031D10Cu);
    li(c, a0, ld32(reg(c, s2) + 20u));
    c.r[a1].d[0] = 0ull;
    li(c, a2, ld32(reg(c, s2) + 24u));
    st16(reg(c, s2) + lote_sprites::cantidad_vertices, u16(reg(c, s1)));
    st8(reg(c, s2) + lote_sprites::con_arreglo_propio, u8(reg(c, s0)));
    st32(reg(c, s2) + lote_sprites::puntero_escritura, reg(c, a0));
    c.budget -= 8;
    st32(reg(c, s2) + 40u, reg(c, a2)); CALL(fn::libc_memset_00124DC0, 0x0031D12Cu);
    c.r[v1].sd[0] = sx(0x10000000u);
    li(c, a3, ld32(reg(c, s2) + lote_sprites::puntero_escritura));
    li(c, v0, 1u);
    c.r[v1].d[0] = c.r[v1].d[0] << 32;
    c.r[t0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    li(c, a2, 14u);
    c.r[v0].sd[0] = sx(0x24000000u);
    li(c, a1, 12u);
    c.r[v1].d[0] = c.r[v0].d[0] << 32;
    c.r[v0].d[0] = 0ull | 32768ull;
    c.r[a0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    st64(reg(c, a3), c.r[t0].d[0]);
    li(c, v0, ld32(reg(c, s2) + lote_sprites::puntero_escritura));
    li(c, v1, 81u);
    st64(reg(c, v0) + 8u, c.r[a2].d[0]);
    li(c, v0, ld32(reg(c, s2) + lote_sprites::puntero_escritura));
    st64(reg(c, v0) + 16u, c.r[a1].d[0]);
    li(c, v0, ld32(reg(c, s2) + lote_sprites::puntero_escritura));
    st64(reg(c, v0) + 24u, 0ull);
    c.r[a1].d[0] = ld16(reg(c, s2) + lote_sprites::cantidad_vertices);
    li(c, v0, ld32(reg(c, s2) + lote_sprites::puntero_escritura));
    c.r[a0].d[0] = c.r[a1].d[0] | c.r[a0].d[0];
    st64(reg(c, v0) + 32u, c.r[a0].d[0]);
    li(c, v0, ld32(reg(c, s2) + lote_sprites::puntero_escritura));
    st64(reg(c, v0) + 40u, c.r[v1].d[0]);
    c.r[v0].d[0] = ld8(reg(c, s2) + lote_sprites::con_arreglo_propio);
    c.budget -= 28;
    if (c.r[v0].d[0] != 0ull) {
        c.r[s0].d[0] = ld16(reg(c, s2) + lote_sprites::cantidad_vertices);
        li(c, v0, reg(c, s0) << 5);
        c.budget -= 4;
        li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x0031D1B4u);
        c.r[a1].sd[0] = sx(0x00320000u);
        c.r[t0].d[0] = c.r[s0].d[0];
        c.r[a0].d[0] = c.r[v0].d[0];
        li(c, a1, reg(c, a1) - 11760u);
        c.r[a2].d[0] = 0ull;
        c.budget -= 7;
        li(c, a3, 32u); CALL(fn::construct_new_array_001022A0, 0x0031D1D0u);
        st32(reg(c, s2) + lote_sprites::arreglo_vertices, reg(c, v0));
        c.r[a0].d[0] = c.r[v0].d[0];
        c.r[v0].d[0] = ld16(reg(c, s2) + lote_sprites::cantidad_vertices);
        c.r[a1].d[0] = 0ull;
        c.budget -= 6;
        li(c, a2, reg(c, v0) << 5); CALL(fn::libc_memset_00124DC0, 0x0031D1E8u);
        c.budget -= 2;
        YIELD_AT(0x0031D19Cu);
    }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s2].d[0];
    c.r[ra].d[0] = ld64(sp0 + 48u);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(64);
}

// FUN_0031D280: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 3226E0, 322740, 3227F0, 3229D0, 322CE0, 325650; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool rotated_sprite_build_vertices_append_packet_0031D280(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 464u); sp0 = reg(c, sp);
    st64(sp0 + 96u, c.r[ra].d[0]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    li(c, a0, ld32(reg(c, a0) + cartel_orientado::objeto_asociado));
    c.budget -= 12;
    { const bool t = c.r[a0].d[0] == 0ull; c.r[s3].d[0] = c.r[a1].d[0];
        if (!t) {
            li(c, t9, ld32(reg(c, a0) + 20u));
            li(c, t9, ld32(reg(c, t9) + 32u));
            c.budget -= 4;
            VCALL(0x0031D2C0u);
        }
    }
    li(c, a2, ld32(reg(c, s4) + 172u));
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a1, ld32(reg(c, s4) + 168u));
    li(c, s0, sp0 + 448u);
    li(c, a3, ld32(reg(c, s4) + cartel_orientado::bits_punto_fijo));
    li(c, s2, sp0 + 416u);
    li(c, v1, ld32(reg(c, s4) + 164u));
    li(c, s1, sp0 + 432u);
    st32(sp0 + 348u, reg(c, v0));
    li(c, a0, sp0 + 128u);
    st32(sp0 + 364u, reg(c, v0));
    li(c, a2, u32(sx(reg(c, a2)) >> 1));
    st32(sp0 + 380u, reg(c, v0));
    li(c, a1, u32(sx(reg(c, a1)) >> 1));
    st32(sp0 + 396u, reg(c, v0));
    li(c, a2, reg(c, a2) << (reg(c, a3) & 31u));
    li(c, a1, reg(c, a1) << (reg(c, a3) & 31u));
    st32(sp0 + 124u, reg(c, v0));
    c.f[1] = reg(c, a2);
    c.f[0] = reg(c, a1);
    li(c, v0, ld32(reg(c, s4) + 160u));
    c.f[3] = fp::cvt_s_w(c.f[1]);
    li(c, v1, reg(c, v1) << (reg(c, a3) & 31u));
    st32(sp0 + 344u, 0u);
    st32(sp0 + 360u, 0u);
    st32(sp0 + 376u, 0u);
    st32(sp0 + 392u, 0u);
    li(c, v0, reg(c, v0) << (reg(c, a3) & 31u));
    st32(sp0 + 120u, 0u);
    c.f[2] = fp::cvt_s_w(c.f[0]);
    c.f[1] = reg(c, v1);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::cvt_s_w(c.f[1]);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    st32(sp0 + 116u, c.f[1]);
    c.f[1] = c.f[2] ^ fp::kSign;
    st32(sp0 + 112u, c.f[0]);
    c.f[0] = c.f[3] ^ fp::kSign;
    st32(sp0 + 340u, c.f[3]);
    st32(sp0 + 336u, c.f[2]);
    ld128(align16(sp0 + 336u), c.r[v0]);
    st32(sp0 + 356u, c.f[3]);
    st32(sp0 + 368u, c.f[2]);
    st32(sp0 + 372u, c.f[0]);
    ld128(align16(sp0 + 368u), c.r[v1]);
    st32(sp0 + 352u, c.f[1]);
    st32(sp0 + 384u, c.f[1]);
    st32(sp0 + 388u, c.f[0]);
    st128(align16(reg(c, s0)), c.r[v0]);
    ld128(align16(sp0 + 384u), c.r[a1]);
    ld128(align16(sp0 + 352u), c.r[v0]);
    st128(align16(reg(c, s2)), c.r[v1]);
    st128(align16(sp0 + 400u), c.r[a1]);
    c.budget -= 56;
    st128(align16(reg(c, s1)), c.r[v0]); CALL(fn::mat4_set_identity_00322CE0, 0x0031D3A0u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a0, sp0 + 208u);
    st32(sp0 + 204u, reg(c, v0));
    c.f[0] = ld32(reg(c, s4) + 192u);
    ld128(align16(sp0 + 112u), c.r[v0]);
    st32(sp0 + 192u, 0u);
    st32(sp0 + 196u, 0u);
    st32(sp0 + 200u, c.f[0]);
    c.budget -= 10;
    st128(align16(sp0 + 176u), c.r[v0]); CALL(fn::mat4_set_identity_00322CE0, 0x0031D3C8u);
    li(c, a0, sp0 + 208u);
    c.budget -= 3;
    li(c, a1, sp0 + 192u); CALL(fn::mat4_build_from_angles_a_003229D0, 0x0031D3D4u);
    c.r[s5].d[0] = c.r[v0].d[0];
    li(c, a0, sp0 + 128u);
    c.budget -= 4;
    li(c, a1, reg(c, s4) + cartel_orientado::escala); CALL(fn::math_matrix_set_diagonal_from_vec3_003227F0, 0x0031D3E4u);
    c.r[a1].d[0] = c.r[s5].d[0];
    c.r[a2].d[0] = c.r[v0].d[0];
    c.budget -= 4;
    li(c, a0, sp0 + 272u); CALL(fn::mat4_multiply_00322740, 0x0031D3F4u);
    li(c, a0, sp0 + 400u);
    c.budget -= 3;
    li(c, a1, sp0 + 272u); CALL(fn::mat4_multiply_in_place_003226E0, 0x0031D400u);
    c.f[3] = ld32(reg(c, s3) + 288u);
    li(c, v0, 0u - 1u);
    c.r[v1].d[0] = c.r[v0].d[0] << 32;
    c.r[t1].d[0] = ld64(reg(c, s4) + cartel_orientado::vertice_cuarto);
    c.r[v0].d[0] = 0ull | 65535ull;
    c.r[t5].sd[0] = sx(0xFFFF0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    c.r[a2].d[0] = ld64(reg(c, s4) + cartel_orientado::vertice_primero);
    c.r[v1].sd[0] = sx(0x50000000u);
    c.r[t3].d[0] = ld64(reg(c, s4) + cartel_orientado::vertice_segundo);
    c.r[t0].d[0] = c.r[v1].d[0] | 9ull;
    c.r[t2].d[0] = ld64(reg(c, s4) + cartel_orientado::vertice_tercero);
    c.f[2] = ld32(sp0 + 400u);
    c.r[a0].d[0] = c.r[s3].d[0];
    c.f[3] = fp::cvt_s_w(c.f[3]);
    c.r[v1].d[0] = c.r[t1].d[0] & c.r[t5].d[0];
    li(c, a1, reg(c, s4) + cartel_orientado::cabecera_paquete);
    c.r[a3].sd[0] = sx(0x13000000u);
    c.r[t4].d[0] = c.r[a2].d[0] & c.r[t5].d[0];
    c.r[t3].d[0] = c.r[t3].d[0] & c.r[t5].d[0];
    li(c, a2, 144u);
    c.r[t2].d[0] = c.r[t2].d[0] & c.r[t5].d[0];
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[2] = fp::cvt_w_s(c.f[2]);
    li(c, t1, c.f[2]);
    c.f[0] = ld32(reg(c, s3) + 292u);
    c.f[1] = ld32(sp0 + 404u);
    c.r[t1].d[0] = c.r[t1].d[0] << 32;
    c.r[t1].d[0] = u64(c.r[t1].sd[0] >> 32);
    c.r[t1].d[0] = c.r[t1].d[0] & 65535ull;
    c.r[t1].d[0] = c.r[t4].d[0] | c.r[t1].d[0];
    c.r[t1].d[0] = c.r[t1].d[0] & c.r[v0].d[0];
    c.f[2] = fp::cvt_s_w(c.f[0]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, t4, c.f[0]);
    c.f[1] = ld32(reg(c, s2));
    c.f[0] = ld32(reg(c, s2) + 4u);
    c.r[t4].d[0] = c.r[t4].d[0] << 32;
    c.r[t4].d[0] = u64(c.r[t4].sd[0] >> 32);
    c.r[t4].d[0] = c.r[t4].d[0] & 65535ull;
    c.r[t4].d[0] = c.r[t4].d[0] << 16;
    c.r[t1].d[0] = c.r[t1].d[0] | c.r[t4].d[0];
    c.f[1] = fp::ee::add(c.fcr31, c.f[3], c.f[1]);
    st64(reg(c, s4) + cartel_orientado::vertice_primero, c.r[t1].d[0]);
    c.f[1] = fp::cvt_w_s(c.f[1]);
    li(c, t1, c.f[1]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
    c.r[t1].d[0] = c.r[t1].d[0] << 32;
    c.r[t1].d[0] = u64(c.r[t1].sd[0] >> 32);
    c.r[t1].d[0] = c.r[t1].d[0] & 65535ull;
    c.f[1] = ld32(reg(c, s1));
    c.r[t1].d[0] = c.r[t3].d[0] | c.r[t1].d[0];
    c.f[0] = fp::cvt_w_s(c.f[0]);
    c.r[t1].d[0] = c.r[t1].d[0] & c.r[v0].d[0];
    li(c, t3, c.f[0]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[3], c.f[1]);
    c.r[t3].d[0] = c.r[t3].d[0] << 32;
    c.r[t3].d[0] = u64(c.r[t3].sd[0] >> 32);
    c.r[t3].d[0] = c.r[t3].d[0] & 65535ull;
    c.f[0] = ld32(reg(c, s1) + 4u);
    c.r[t3].d[0] = c.r[t3].d[0] << 16;
    c.r[t1].d[0] = c.r[t1].d[0] | c.r[t3].d[0];
    c.f[1] = fp::cvt_w_s(c.f[1]);
    st64(reg(c, s4) + cartel_orientado::vertice_segundo, c.r[t1].d[0]);
    li(c, t1, c.f[1]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
    c.r[t1].d[0] = c.r[t1].d[0] << 32;
    c.r[t1].d[0] = u64(c.r[t1].sd[0] >> 32);
    c.r[t1].d[0] = c.r[t1].d[0] & 65535ull;
    c.f[1] = ld32(reg(c, s0));
    c.r[t1].d[0] = c.r[t2].d[0] | c.r[t1].d[0];
    c.f[0] = fp::cvt_w_s(c.f[0]);
    c.r[t1].d[0] = c.r[t1].d[0] & c.r[v0].d[0];
    li(c, t2, c.f[0]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[3], c.f[1]);
    c.r[t2].d[0] = c.r[t2].d[0] << 32;
    c.r[t2].d[0] = u64(c.r[t2].sd[0] >> 32);
    c.r[t2].d[0] = c.r[t2].d[0] & 65535ull;
    c.f[0] = ld32(reg(c, s0) + 4u);
    c.r[t2].d[0] = c.r[t2].d[0] << 16;
    c.r[t1].d[0] = c.r[t1].d[0] | c.r[t2].d[0];
    c.f[1] = fp::cvt_w_s(c.f[1]);
    st64(reg(c, s4) + cartel_orientado::vertice_tercero, c.r[t1].d[0]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
    li(c, t1, c.f[1]);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    c.r[t1].d[0] = c.r[t1].d[0] << 32;
    c.r[t1].d[0] = u64(c.r[t1].sd[0] >> 32);
    c.r[t1].d[0] = c.r[t1].d[0] & 65535ull;
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[t1].d[0];
    c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
    li(c, v1, c.f[0]);
    c.r[v1].d[0] = c.r[v1].d[0] << 32;
    c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
    c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
    c.r[v1].d[0] = c.r[v1].d[0] << 16;
    c.r[v0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    c.budget -= 101;
    st64(reg(c, s4) + cartel_orientado::vertice_cuarto, c.r[v0].d[0]); CALL(fn::packet_append_block_00325650, 0x0031D594u);
    c.r[ra].d[0] = ld64(sp0 + 96u);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 9;
    RETURN_FRAME(464);
}

// FUN_0031D6A0: pone a1 en la mitad alta de cuatro u64 del objeto a0 (+152, +128, +104 y +80; la baja se conserva).
// Igual que object_set_words_84_and_108 pero con cuatro palabras. Evidencia: traduccion. Confianza: baja.
bool object_set_four_high_words(Cpu &c, std::uint32_t) {
    c.r[3].d[0] = c.r[5].d[0] << 32;
    c.r[10].d[0] = ld64(reg(c, a0) + 152u);
    c.r[3].d[0] = c.r[3].d[0] >> 32;
    li(c, a3, 0u - 1u);
    c.r[9].d[0] = c.r[3].d[0] << 32;
    c.r[6].d[0] = ld64(reg(c, a0) + 128u);
    c.r[3].d[0] = 0ull | 65535ull;
    c.r[5].d[0] = ld64(reg(c, a0) + 104u);
    c.r[3].d[0] = c.r[3].d[0] << 16;
    c.r[3].d[0] = c.r[3].d[0] | 65535ull;
    mmi::pcpyld(c.r[8], c.r[7], c.r[3]);
    c.r[7].d[0] = c.r[10].d[0] & c.r[8].d[0];
    c.r[3].d[0] = ld64(reg(c, a0) + 80u);
    c.r[7].d[0] = c.r[7].d[0] | c.r[9].d[0];
    c.r[6].d[0] = c.r[6].d[0] & c.r[8].d[0];
    st64(reg(c, a0) + 152u, c.r[7].d[0]);
    c.r[5].d[0] = c.r[5].d[0] & c.r[8].d[0];
    c.r[7].d[0] = c.r[7].d[0] >> 32;
    c.r[7].d[0] = c.r[7].d[0] << 32;
    c.r[7].d[0] = c.r[7].d[0] >> 32;
    c.r[7].d[0] = c.r[7].d[0] << 32;
    c.r[3].d[0] = c.r[3].d[0] & c.r[8].d[0];
    c.r[6].d[0] = c.r[6].d[0] | c.r[7].d[0];
    st64(reg(c, a0) + 128u, c.r[6].d[0]);
    c.r[6].d[0] = c.r[6].d[0] >> 32;
    c.r[6].d[0] = c.r[6].d[0] << 32;
    c.r[6].d[0] = c.r[6].d[0] >> 32;
    c.r[6].d[0] = c.r[6].d[0] << 32;
    c.r[5].d[0] = c.r[5].d[0] | c.r[6].d[0];
    st64(reg(c, a0) + 104u, c.r[5].d[0]);
    c.r[5].d[0] = c.r[5].d[0] >> 32;
    c.r[5].d[0] = c.r[5].d[0] << 32;
    c.r[5].d[0] = c.r[5].d[0] >> 32;
    c.r[5].d[0] = c.r[5].d[0] << 32;
    c.r[3].d[0] = c.r[3].d[0] | c.r[5].d[0];
    c.budget -= 37;
    const std::uint32_t back = reg(c, ra);
    st64(reg(c, a0) + 80u, c.r[3].d[0]);
    c.pc = back;
    return true;
}

// FUN_0031D830: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool sprite_quad_set_color_offset_176_0031D830(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    ld128(align16(reg(c, a1)), c.r[a1]);
    c.r[v1].sd[0] = sx(f32(1.0f));
    st128(align16(reg(c, a0) + 176u), c.r[a1]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); st32(reg(c, a0) + 188u, reg(c, v1));  c.pc = to; return true; }
}

// FUN_0031D8D0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323FA0. Evidencia: traduccion. Confianza: baja.
bool textured_quad_sprite_construct_with_gs_packet_0031D8D0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
    st64(sp0 + 96u, c.r[ra].d[0]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a3].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[t1].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a2].d[0];
    c.budget -= 15;
    c.r[s0].d[0] = c.r[t0].d[0]; CALL(fn::construct_with_table_and_count_four_00323FA0, 0x0031D90Cu);
    c.r[v1].sd[0] = sx(0x004D0000u);
    c.r[v0].d[0] = c.r[s4].d[0] << 32;
    li(c, v1, reg(c, v1) - 15648u);
    c.r[v0].d[0] = c.r[v0].d[0] >> 32;
    st32(reg(c, s3) + cartel_orientado::tabla_virtual, reg(c, v1));
    c.r[a1].d[0] = c.r[v0].d[0] << 32;
    c.r[v1].sd[0] = sx(0x004D0000u);
    c.r[a2].sd[0] = sx(f32(1.0f));
    li(c, v1, reg(c, v1) - 15628u);
    ld128(align16(reg(c, s1)), c.r[v0]);
    st32(reg(c, s3) + 12u, reg(c, v1));
    li(c, t4, 0u - 256u);
    c.r[v1].sd[0] = sx(0x108A0000u);
    li(c, t5, ld32(reg(c, s3) + 72u));
    c.r[v1].d[0] = c.r[v1].d[0] | 16384ull;
    st32(reg(c, s3) + cartel_orientado::escala, 0u);
    c.r[a0].d[0] = c.r[v1].d[0] << 32;
    st32(reg(c, s3) + cartel_orientado::escala + 4u, 0u);
    li(c, v1, 1u);
    st32(reg(c, s3) + cartel_orientado::escala + 8u, 0u);
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    st128(align16(reg(c, s3) + cartel_orientado::escala), c.r[v0]);
    st64(reg(c, s3) + cartel_orientado::cabecera_paquete, c.r[v1].d[0]);
    c.r[v0].d[0] = 0ull | 32772ull;
    li(c, v1, 14u);
    st32(reg(c, s3) + 76u, reg(c, a2));
    st64(reg(c, s3) + 24u, c.r[v1].d[0]);
    li(c, a0, 0u - 1u);
    li(c, v1, 5u);
    st32(reg(c, s3) + cartel_orientado::escala + 12u, reg(c, a2));
    st64(reg(c, s3) + 32u, c.r[v1].d[0]);
    c.r[t4].d[0] = c.r[t5].d[0] & c.r[t4].d[0];
    li(c, v1, 8u);
    c.r[t6].d[0] = ld8(reg(c, s0));
    st64(reg(c, s3) + 40u, c.r[v1].d[0]);
    c.r[v1].sd[0] = sx(0x34000000u);
    c.r[t3].d[0] = ld8(reg(c, s0) + 1u);
    c.r[v1].d[0] = c.r[v1].d[0] << 32;
    c.r[t1].d[0] = ld64(reg(c, s2) + 8u);
    c.r[v0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    st32(reg(c, s3) + 168u, 0u);
    st64(reg(c, s3) + 48u, c.r[v0].d[0]);
    c.r[v1].d[0] = c.r[a0].d[0] << 32;
    li(c, v0, 1299u);
    c.r[t5].d[0] = c.r[t4].d[0] | c.r[t6].d[0];
    st64(reg(c, s3) + 56u, c.r[v0].d[0]);
    c.r[v0].sd[0] = sx(0xFFFF0000u);
    st32(reg(c, s3) + 172u, 0u);
    c.r[a2].d[0] = c.r[v0].d[0] | 255ull;
    st64(reg(c, s3) + 168u, c.r[t1].d[0]);
    c.r[v0].sd[0] = sx(0xFF000000u);
    c.r[t1].d[0] = ld8(reg(c, s0) + 3u);
    c.r[t2].d[0] = c.r[v0].d[0] | 65535ull;
    li(c, t4, reg(c, t3) << 8);
    c.r[v0].sd[0] = sx(0x00FF0000u);
    c.r[a2].d[0] = c.r[t5].d[0] & c.r[a2].d[0];
    c.r[v0].d[0] = c.r[v0].d[0] | 65535ull;
    c.r[t7].d[0] = ld64(reg(c, s2));
    c.r[t0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    st32(reg(c, s3) + 160u, 0u);
    c.r[v0].d[0] = 0ull | 65535ull;
    c.r[v1].d[0] = ld8(reg(c, s0) + 2u);
    c.r[v0].d[0] = c.r[v0].d[0] << 16;
    st32(reg(c, s3) + 164u, 0u);
    c.r[v0].d[0] = c.r[v0].d[0] | 65535ull;
    li(c, t1, reg(c, t1) << 24);
    mmi::pcpyld(c.r[a3], c.r[a0], c.r[v0]);
    st32(reg(c, s3) + cartel_orientado::objeto_asociado, reg(c, s5));
    c.r[a0].d[0] = ld64(reg(c, s3) + cartel_orientado::vertice_cuarto);
    c.r[v0].d[0] = c.r[s3].d[0];
    st64(reg(c, s3) + 64u, 0ull);
    li(c, t3, reg(c, v1) << 16);
    st64(reg(c, s3) + 88u, 0ull);
    c.r[v1].d[0] = c.r[a2].d[0] | c.r[t4].d[0];
    st64(reg(c, s3) + 112u, 0ull);
    c.r[t2].d[0] = c.r[v1].d[0] & c.r[t2].d[0];
    c.r[a2].d[0] = ld64(reg(c, s3) + cartel_orientado::vertice_tercero);
    c.r[v1].d[0] = ld64(reg(c, s3) + cartel_orientado::vertice_segundo);
    c.r[t2].d[0] = c.r[t2].d[0] | c.r[t3].d[0];
    c.r[a0].d[0] = c.r[a0].d[0] & c.r[a3].d[0];
    c.r[t0].d[0] = c.r[t2].d[0] & c.r[t0].d[0];
    c.r[a1].d[0] = c.r[a0].d[0] | c.r[a1].d[0];
    c.r[t0].d[0] = c.r[t0].d[0] | c.r[t1].d[0];
    c.r[a0].d[0] = c.r[a1].d[0] >> 32;
    st64(reg(c, s3) + cartel_orientado::vertice_cuarto, c.r[a1].d[0]);
    c.r[a0].d[0] = c.r[a0].d[0] << 32;
    st32(reg(c, s3) + 72u, reg(c, t0));
    c.r[a0].d[0] = c.r[a0].d[0] >> 32;
    st64(reg(c, s3) + 136u, 0ull);
    c.r[a1].d[0] = c.r[a0].d[0] << 32;
    c.r[v1].d[0] = c.r[v1].d[0] & c.r[a3].d[0];
    c.r[a0].d[0] = c.r[a2].d[0] & c.r[a3].d[0];
    st32(reg(c, s3) + 192u, 0u);
    c.r[a0].d[0] = c.r[a0].d[0] | c.r[a1].d[0];
    c.r[a2].d[0] = ld64(reg(c, s3) + 72u);
    st64(reg(c, s3) + cartel_orientado::vertice_tercero, c.r[a0].d[0]);
    c.r[a0].d[0] = c.r[a0].d[0] >> 32;
    c.r[a1].d[0] = ld64(reg(c, s3) + cartel_orientado::vertice_primero);
    c.r[a0].d[0] = c.r[a0].d[0] << 32;
    st64(reg(c, s3) + 160u, c.r[t7].d[0]);
    c.r[a0].d[0] = c.r[a0].d[0] >> 32;
    c.r[a0].d[0] = c.r[a0].d[0] << 32;
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    st64(reg(c, s3) + 96u, c.r[a2].d[0]);
    st64(reg(c, s3) + cartel_orientado::vertice_segundo, c.r[v1].d[0]);
    c.r[v1].d[0] = c.r[v1].d[0] >> 32;
    st64(reg(c, s3) + 120u, c.r[a2].d[0]);
    c.r[v1].d[0] = c.r[v1].d[0] << 32;
    st64(reg(c, s3) + 144u, c.r[a2].d[0]);
    c.r[v1].d[0] = c.r[v1].d[0] >> 32;
    c.r[a0].d[0] = c.r[v1].d[0] << 32;
    c.r[v1].d[0] = c.r[a1].d[0] & c.r[a3].d[0];
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    st64(reg(c, s3) + cartel_orientado::vertice_primero, c.r[v1].d[0]);
    c.r[ra].d[0] = ld64(sp0 + 96u);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 123;
    RETURN_FRAME(112);
}

// FUN_0031DD10: pone la palabra de 32 bits a1 en la mitad alta de las dos palabras de 64 bits que estan en +80 y +104 del
// objeto a0 (la mitad baja se conserva). La mascara 0xFFFFFFFF sale de armar -1 y mezclarlo con pcpyld.
// Evidencia: traduccion de 0x31DD10. Confianza: media en lo que escribe (+84 y +108), baja en que son.
bool object_set_words_impl(Cpu &c, std::uint32_t hi_offset, std::uint32_t lo_offset) {
    c.r[v1].d[0] = c.r[a1].d[0] << 32;
    c.r[t0].d[0] = ld64(reg(c, a0) + hi_offset);
    c.r[v1].d[0] = c.r[v1].d[0] >> 32;
    li(c, a2, 0u - 1u);
    c.r[a3].d[0] = c.r[v1].d[0] << 32;
    c.r[v1].d[0] = 0ull | 65535ull;
    c.r[a1].d[0] = c.r[v1].d[0] << 16;
    c.r[a1].d[0] = c.r[a1].d[0] | 65535ull;
    c.r[v1].d[0] = ld64(reg(c, a0) + lo_offset);
    mmi::pcpyld(c.r[a2], c.r[a2], c.r[a1]);
    c.r[a1].d[0] = c.r[t0].d[0] & c.r[a2].d[0];
    c.r[a1].d[0] = c.r[a1].d[0] | c.r[a3].d[0];
    st64(reg(c, a0) + hi_offset, c.r[a1].d[0]);
    c.r[a1].d[0] = c.r[a1].d[0] >> 32;
    c.r[a1].d[0] = c.r[a1].d[0] << 32;
    c.r[v1].d[0] = c.r[v1].d[0] & c.r[a2].d[0];
    c.r[a1].d[0] = c.r[a1].d[0] >> 32;
    c.r[a1].d[0] = c.r[a1].d[0] << 32;
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a1].d[0];
    c.budget -= 21;
    const std::uint32_t back = reg(c, ra);
    st64(reg(c, a0) + lo_offset, c.r[v1].d[0]);
    c.pc = back;
    return true;
}

bool object_set_words_84_and_108(Cpu &c, std::uint32_t) { return object_set_words_impl(c, 104, 80); }

// FUN_0031E1C0: lo mismo en +56 y +40 (palabras +60 y +44).
bool object_set_words_44_and_60(Cpu &c, std::uint32_t) { return object_set_words_impl(c, 56, 40); }

// FUN_0031DEB0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323FA0. Evidencia: traduccion. Confianza: baja.
bool sprite_build_draw_packet_template_0031DEB0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64(sp0 + 80u, c.r[ra].d[0]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a2].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[t0].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    c.budget -= 13;
    c.r[s0].d[0] = c.r[a3].d[0]; CALL(fn::construct_with_table_and_count_four_00323FA0, 0x0031DEE4u);
    c.r[v0].d[0] = c.r[s3].d[0] << 32;
    c.r[t1].d[0] = ld8(reg(c, s0) + 2u);
    c.r[v0].d[0] = c.r[v0].d[0] >> 32;
    c.r[a1].d[0] = ld64(reg(c, s1));
    c.r[v1].d[0] = c.r[v0].d[0] << 32;
    li(c, t5, ld32(reg(c, s2) + 96u));
    c.r[v0].sd[0] = sx(0x004D0000u);
    c.r[a3].d[0] = ld64(reg(c, s1) + 8u);
    li(c, v0, reg(c, v0) - 15584u);
    c.r[t6].d[0] = ld8(reg(c, s0));
    st32(reg(c, s2) + sprite_desplazable::tabla_virtual, reg(c, v0));
    li(c, a2, 0u - 1u);
    c.r[v0].sd[0] = sx(0x004D0000u);
    st32(reg(c, s2) + sprite_desplazable::x_inicial, 0u);
    li(c, v0, reg(c, v0) - 15564u);
    st32(reg(c, s2) + sprite_desplazable::y_inicial, 0u);
    st32(reg(c, s2) + sprite_desplazable::tabla_virtual_secundaria, reg(c, v0));
    li(c, t4, 0u - 256u);
    c.r[v0].sd[0] = sx(0x108B0000u);
    c.r[t3].d[0] = ld8(reg(c, s0) + 1u);
    c.r[v0].d[0] = c.r[v0].d[0] | 16384ull;
    st64(reg(c, s2) + sprite_desplazable::x_inicial, c.r[a1].d[0]);
    c.r[a0].d[0] = c.r[v0].d[0] << 32;
    st32(reg(c, s2) + sprite_desplazable::ancho, 0u);
    li(c, v0, 1u);
    st32(reg(c, s2) + sprite_desplazable::alto, 0u);
    c.r[v0].d[0] = c.r[v0].d[0] | c.r[a0].d[0];
    st64(reg(c, s2) + sprite_desplazable::ancho, c.r[a3].d[0]);
    st64(reg(c, s2) + sprite_desplazable::cabecera_paquete, c.r[v0].d[0]);
    li(c, t1, reg(c, t1) << 16);
    li(c, v0, 14u);
    c.r[a3].d[0] = ld8(reg(c, s0) + 3u);
    st64(reg(c, s2) + 24u, c.r[v0].d[0]);
    li(c, v0, 5u);
    st32(reg(c, s2) + 112u, reg(c, s4));
    st64(reg(c, s2) + 32u, c.r[v0].d[0]);
    li(c, v0, 8u);
    st64(reg(c, s2) + 64u, 0ull);
    st64(reg(c, s2) + 40u, c.r[v0].d[0]);
    c.r[v0].sd[0] = sx(0x34000000u);
    li(c, a3, reg(c, a3) << 24);
    c.r[a0].d[0] = c.r[v0].d[0] << 32;
    st64(reg(c, s2) + 88u, 0ull);
    c.r[v0].d[0] = 0ull | 32770ull;
    c.r[a0].d[0] = c.r[v0].d[0] | c.r[a0].d[0];
    li(c, v0, 1299u);
    st64(reg(c, s2) + 48u, c.r[a0].d[0]);
    st64(reg(c, s2) + 56u, c.r[v0].d[0]);
    c.r[a0].d[0] = c.r[a2].d[0] << 32;
    c.r[v0].sd[0] = sx(0xFFFF0000u);
    c.r[t2].d[0] = c.r[v0].d[0] | 255ull;
    c.r[v0].sd[0] = sx(0xFF000000u);
    c.r[t0].d[0] = c.r[v0].d[0] | 65535ull;
    c.r[v0].sd[0] = sx(0x00FF0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 65535ull;
    c.r[a1].d[0] = c.r[v0].d[0] | c.r[a0].d[0];
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.r[a0].d[0] = c.r[t5].d[0] & c.r[t4].d[0];
    st32(reg(c, s2) + 100u, reg(c, v0));
    c.r[v0].d[0] = c.r[a0].d[0] | c.r[t6].d[0];
    li(c, a0, reg(c, t3) << 8);
    c.r[v0].d[0] = c.r[v0].d[0] & c.r[t2].d[0];
    c.r[v0].d[0] = c.r[v0].d[0] | c.r[a0].d[0];
    c.r[a0].d[0] = ld64(reg(c, s2) + sprite_desplazable::vertice_segundo);
    c.r[t0].d[0] = c.r[v0].d[0] & c.r[t0].d[0];
    c.r[v0].d[0] = 0ull | 65535ull;
    c.r[t0].d[0] = c.r[t0].d[0] | c.r[t1].d[0];
    c.r[v0].d[0] = c.r[v0].d[0] << 16;
    c.r[a1].d[0] = c.r[t0].d[0] & c.r[a1].d[0];
    c.r[v0].d[0] = c.r[v0].d[0] | 65535ull;
    c.r[a1].d[0] = c.r[a1].d[0] | c.r[a3].d[0];
    mmi::pcpyld(c.r[a2], c.r[a2], c.r[v0]);
    st32(reg(c, s2) + 96u, reg(c, a1));
    c.r[a1].d[0] = ld64(reg(c, s2) + sprite_desplazable::vertice_primero);
    c.r[v0].d[0] = c.r[a0].d[0] & c.r[a2].d[0];
    c.r[v1].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    st64(reg(c, s2) + sprite_desplazable::vertice_segundo, c.r[v1].d[0]);
    c.r[v0].d[0] = c.r[s2].d[0];
    c.r[v1].d[0] = c.r[v1].d[0] >> 32;
    c.r[v1].d[0] = c.r[v1].d[0] << 32;
    c.r[v1].d[0] = c.r[v1].d[0] >> 32;
    c.r[a0].d[0] = c.r[v1].d[0] << 32;
    c.r[v1].d[0] = c.r[a1].d[0] & c.r[a2].d[0];
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    st64(reg(c, s2) + sprite_desplazable::vertice_primero, c.r[v1].d[0]);
    c.r[ra].d[0] = ld64(sp0 + 80u);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 93;
    RETURN_FRAME(96);
}

// FUN_0031E310: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323FA0. Evidencia: traduccion. Confianza: baja.
bool sprite_quad_build_packet_template_512_0031E310(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a3].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    c.budget -= 11;
    c.r[s0].d[0] = c.r[a2].d[0]; CALL(fn::construct_with_table_and_count_four_00323FA0, 0x0031E33Cu);
    c.r[v0].d[0] = c.r[s3].d[0] << 32;
    c.r[t1].d[0] = ld8(reg(c, s0) + 2u);
    c.r[v0].d[0] = c.r[v0].d[0] >> 32;
    c.r[v1].d[0] = 0ull | 32769ull;
    c.r[a0].d[0] = c.r[v0].d[0] << 32;
    li(c, t5, ld32(reg(c, s2) + 48u));
    c.r[v0].sd[0] = sx(0x004D0000u);
    c.r[t6].d[0] = ld8(reg(c, s0));
    li(c, v0, reg(c, v0) - 15520u);
    st32(reg(c, s2) + 72u, 0u);
    st32(reg(c, s2) + grupo_sprites_2::tabla_virtual, reg(c, v0));
    li(c, a2, 0u - 1u);
    c.r[v0].sd[0] = sx(0x004D0000u);
    st32(reg(c, s2) + 76u, 0u);
    li(c, v0, reg(c, v0) - 15500u);
    c.r[a3].d[0] = ld64(reg(c, s1));
    st32(reg(c, s2) + grupo_sprites_2::tabla_virtual_secundaria, reg(c, v0));
    li(c, t4, 0u - 256u);
    c.r[v0].sd[0] = sx(f32(512.0f));
    c.r[t3].d[0] = ld8(reg(c, s0) + 1u);
    c.r[a1].d[0] = c.r[v0].d[0] << 32;
    st32(reg(c, s2) + 64u, 0u);
    li(c, v0, 20816u);
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a1].d[0];
    st64(reg(c, s2) + 24u, c.r[v0].d[0]);
    li(c, t1, reg(c, t1) << 16);
    li(c, v0, 6u);
    c.r[a1].d[0] = ld64(reg(c, s1) + 8u);
    st64(reg(c, s2) + 32u, c.r[v0].d[0]);
    c.r[v0].sd[0] = sx(0xFFFF0000u);
    st64(reg(c, s2) + grupo_sprites_2::bloque_paquete, c.r[v1].d[0]);
    c.r[t2].d[0] = c.r[v0].d[0] | 255ull;
    st32(reg(c, s2) + 68u, 0u);
    c.r[v0].sd[0] = sx(0xFF000000u);
    st64(reg(c, s2) + 64u, c.r[a3].d[0]);
    c.r[t0].d[0] = c.r[v0].d[0] | 65535ull;
    c.r[a3].d[0] = ld8(reg(c, s0) + 3u);
    c.r[v0].sd[0] = sx(0x00FF0000u);
    c.r[v1].d[0] = c.r[a2].d[0] << 32;
    st64(reg(c, s2) + 72u, c.r[a1].d[0]);
    c.r[v0].d[0] = c.r[v0].d[0] | 65535ull;
    c.r[a1].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    c.r[v1].d[0] = c.r[t5].d[0] & c.r[t4].d[0];
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[t6].d[0];
    st32(reg(c, s2) + 52u, reg(c, v0));
    c.r[v0].d[0] = c.r[v1].d[0] & c.r[t2].d[0];
    li(c, a3, reg(c, a3) << 24);
    li(c, v1, reg(c, t3) << 8);
    c.r[v0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    c.r[v0].d[0] = c.r[v0].d[0] & c.r[t0].d[0];
    c.r[v1].d[0] = ld64(reg(c, s2) + 56u);
    c.r[v0].d[0] = c.r[v0].d[0] | c.r[t1].d[0];
    c.r[a1].d[0] = c.r[v0].d[0] & c.r[a1].d[0];
    c.r[v0].d[0] = 0ull | 65535ull;
    c.r[a1].d[0] = c.r[a1].d[0] | c.r[a3].d[0];
    c.r[v0].d[0] = c.r[v0].d[0] << 16;
    st32(reg(c, s2) + 48u, reg(c, a1));
    c.r[v0].d[0] = c.r[v0].d[0] | 65535ull;
    c.r[a1].d[0] = ld64(reg(c, s2) + 40u);
    mmi::pcpyld(c.r[a2], c.r[a2], c.r[v0]);
    c.r[v1].d[0] = c.r[v1].d[0] & c.r[a2].d[0];
    c.r[v0].d[0] = c.r[s2].d[0];
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    st64(reg(c, s2) + 56u, c.r[v1].d[0]);
    c.r[v1].d[0] = c.r[v1].d[0] >> 32;
    c.r[v1].d[0] = c.r[v1].d[0] << 32;
    c.r[v1].d[0] = c.r[v1].d[0] >> 32;
    c.r[a0].d[0] = c.r[v1].d[0] << 32;
    c.r[v1].d[0] = c.r[a1].d[0] & c.r[a2].d[0];
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    st64(reg(c, s2) + 40u, c.r[v1].d[0]);
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 79;
    RETURN_FRAME(80);
}

// FUN_0031E480: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool timer_read_for_load_budget_0031E480(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    li(c, v0, ld32(reg(c, gp) - gp_::puntero_contexto_grafico));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v1].d[0] = ld16(reg(c, v0) + 376u);
        c.r[v0].sd[0] = sx(0x10000000u);
        li(c, v0, ld32(reg(c, v0)));
        li(c, v0, reg(c, v0) - reg(c, v1));
        c.budget -= 6;
        c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
#ifndef call
        li(c, v0, ps2::pace::worked(reg(c, v0)));  // MOD-HOOK: la espera de un equipo que hace menos imagenes no le quita tiempo a la carga (F-0308)
#endif
    } else {
        c.r[v0].d[0] = 0ull;
        c.budget -= 1;
    }
    c.budget -= 2;
    { const std::uint32_t to = reg(c, ra);  c.pc = to; return true; }
}

// FUN_0031E630: si *(a0+372) != 0 llama object_flush_commands_003246D0(*(gp-28648)) y lo borra; llama list_remove_and_destroy_finished_nodes_00320E20 con dos direcciones del bloque
// que empieza en 0x520000 (+30696, +30704) y view_list_draw_items_if_has_viewer_003170A0(a0, 0), guarda en +378 la resta (u16 de +376 respecto a la lectura de
// 0x10000000: inferencia, registro de hardware) y pide un bloque de 20 bytes a locked_320b20_003205E0. Si lo obtiene, lo inicializa con
// set_class_table_pointer_at_0_00322DF0 y cuatro campos (vtable 0x4D0000 - 15280, a0 + 260, 48, 0) y lo guarda en +368. Evidencia: traduccion.
// Confianza: baja.
bool object_reset_and_alloc_with_four_fields(Cpu &c, std::uint32_t depth) {
    enter(c, 64, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    li(c, a1, ld32(reg(c, a0) + 372u));
    c.budget -= 8;
    const bool has_child = c.r[a1].d[0] != 0ull;
    move(c, s2, a0);
    if (has_child) {
        c.budget -= 2;
        li(c, a0, ld32(reg(c, gp) - gp_::puntero_gestor_de_pantalla));
        CALL(fn::object_flush_commands_003246D0, 0x0031E658u);
        st32(reg(c, s2) + 372u, 0u);
        c.budget -= 1;
    }
    c.r[a0].sd[0] = i32(0x00520000u);
    c.budget -= 3;
    li(c, a0, reg(c, a0) + 30696u);  // dato cache_adx
    CALL(fn::list_remove_and_destroy_finished_nodes_00320E20, 0x0031E668u);
    move(c, a0, s2);
    c.budget -= 3;
    li(c, a1, 0u);
    CALL(fn::view_list_draw_items_if_has_viewer_003170A0, 0x0031E674u);
    c.r[a0].sd[0] = i32(0x00520000u);
    c.budget -= 3;
    li(c, a0, reg(c, a0) + 30704u);
    CALL(fn::list_remove_and_destroy_finished_nodes_00320E20, 0x0031E680u);
    c.r[v0].sd[0] = i32(0x10000000u);
    c.r[v1].d[0] = ld16(reg(c, s2) + 376u);
    li(c, v0, ld32(reg(c, v0)));
    li(c, a0, 20u);
    li(c, v0, reg(c, v0) - reg(c, v1));
    c.budget -= 7;
    st16(reg(c, s2) + 378u, u16(reg(c, v0)));
    CALL(fn::locked_320b20_003205E0, 0x0031E69Cu);
    c.budget -= 2;
    const bool none = c.r[v0].d[0] == 0ull;
    move(c, s1, v0);
    if (!none) {
        c.budget -= 2;
        const bool zero = c.r[s2].d[0] == 0ull;
        move(c, s0, s2);
        if (!zero) {
            li(c, s0, reg(c, s2) + 260u);
            c.budget -= 1;
        }
        c.budget -= 2;
        move(c, a0, s1);
        CALL(fn::set_class_table_pointer_at_0_00322DF0, 0x0031E6B8u);
        c.r[v1].sd[0] = i32(0x004C0000u);
        c.r[a1].sd[0] = i32(0x004D0000u);
        li(c, v1, reg(c, v1) - 10416u);  // dato tv_nodo_lista_por_clave
        li(c, a1, reg(c, a1) - 14944u);  // dato tv_nodo_lista_base
        st32(reg(c, s1), reg(c, v1));
        li(c, a0, 48u);
        st32(reg(c, s1) + 4u, 0u);
        c.r[v1].sd[0] = i32(0x004D0000u);
        st32(reg(c, s1), reg(c, a1));
        li(c, v1, reg(c, v1) - 15280u);
        st32(reg(c, s1) + 8u, reg(c, s0));
        st32(reg(c, s1) + 12u, reg(c, a0));
        st32(reg(c, s1) + 16u, 0u);
        st32(reg(c, s1), reg(c, v1));
        c.budget -= 14;
    }
    st32(reg(c, s2) + 368u, reg(c, s1));
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 7;
    return leave(c, 64);
}

// FUN_0031E840: si el contador de +368 del objeto a0 no es 0 y gs_wait_dma_and_vif_paths_idle_00104CE0(1, 0) & 31 es 0: guarda en +376 el COUNT del
// temporizador 0 (0x10000000), llama a swap_buffers_of_member_44_003170F0(a0) y scheduler_enqueue_node_and_wake_thread_00321590(a0 + 112, +368), y pone +372 y +368. Devuelve 0.
// Evidencia: traduccion. Confianza: baja.
bool frame_swap_if_paths_idle_0031E840(Cpu &c, std::uint32_t depth) {
    enter(c, 32, 16);
    li(c, a1, 0u);
    save(c, s0, 0);
    move(c, s0, a0);
    c.budget -= 7;
    li(c, a0, 1u);
    CALL(fn::gs_wait_dma_and_vif_paths_idle_00104CE0, 0x0031E85Cu);
    li(c, v1, ld32(reg(c, s0) + control_cambio_cuadro::peticion_pendiente));
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.r[v0].d[0] = c.r[v0].d[0] & 31ull;
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.r[v0].sd[0] = i32(0x10000000u);
            move(c, a0, s0);
            li(c, v0, ld32(reg(c, v0)));
            c.budget -= 5;
            st16(reg(c, s0) + 376u, u16(reg(c, v0)));
            CALL(fn::swap_buffers_of_member_44_003170F0, 0x0031E888u);
            li(c, a1, ld32(reg(c, s0) + control_cambio_cuadro::peticion_pendiente));
            li(c, a0, reg(c, s0) + control_cambio_cuadro::cola_peticiones);
            c.budget -= 4;
            st32(reg(c, s0) + 372u, reg(c, v0));
            CALL(fn::scheduler_enqueue_node_and_wake_thread_00321590, 0x0031E898u);
            st32(reg(c, s0) + control_cambio_cuadro::peticion_pendiente, 0u);
            c.budget -= 1;
        }
    }
    restore_ra(c, 16);
    c.r[v0].d[0] = 0;
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 32);
}

// FUN_0031E9A0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 274390, 2743C0, 317280, 31EF50, 3200A0, 321840, 3250B0. Evidencia: traduccion. Confianza: baja.
bool system_init_display_and_stream_manager_0031E9A0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a2].d[0];
    st128(align16(sp0), c.r[s0]);
    li(c, v0, ld32(reg(c, gp) - gp_::puntero_contexto_grafico));
    c.budget -= 11;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[a3].d[0];
        if (!t) {
            c.budget -= 2;
            li(c, v0, ld32(reg(c, gp) - gp_::puntero_contexto_grafico));
            c.r[ra].d[0] = ld64(sp0 + 64u);
            ld128(align16(sp0 + 48u), c.r[s3]);
            ld128(align16(sp0 + 32u), c.r[s2]);
            ld128(align16(sp0 + 16u), c.r[s1]);
            ld128(align16(sp0), c.r[s0]);
            c.budget -= 7;
            RETURN_FRAME(80);
        }
    }
    c.budget -= 2;
    CALL(fn::call_chain_002743C0, 0x0031E9DCu);
    c.budget -= 2;
    CALL(fn::display_clear_vram_003250B0, 0x0031E9E4u);
    c.budget -= 2;
    li(c, a0, 384u); CALL(fn::operator_new_00100590, 0x0031E9ECu);
    c.r[s0].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    { const bool t = c.r[s0].d[0] == 0ull; c.r[a1].d[0] = c.r[s3].d[0];
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_00317280, 0x0031EA00u);
            c.r[a2].d[0] = c.r[s2].d[0] & 65535ull;
            c.r[a3].d[0] = c.r[s1].d[0];
            li(c, a0, reg(c, s0) + menu_con_visor::flujo_base);
            c.budget -= 5;
            c.r[a1].d[0] = 0ull; CALL(fn::stream_base_construct_with_pool_00321840, 0x0031EA14u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 17288u);
            li(c, v0, reg(c, v0) - 15312u);
            st32(reg(c, s0) + menu_con_visor::tabla_virtual_incrustada_a, reg(c, v1));
            li(c, a0, reg(c, s0) + menu_con_visor::configuracion_pantalla);
            c.budget -= 8;
            st32(reg(c, s0) + menu_con_visor::tabla_virtual_incrustada_b, reg(c, v0)); CALL(fn::construct_default_display_config_0031EF50, 0x0031EA34u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            li(c, v0, reg(c, v0) - 15456u);
            li(c, v1, reg(c, v1) - 15432u);
            st32(reg(c, s0) + menu_con_visor::tabla_virtual, reg(c, v0));
            c.r[a0].d[0] = c.r[s0].d[0];
            c.r[v0].sd[0] = sx(0x004D0000u);
            st32(reg(c, s0) + menu_con_visor::flujo_base, reg(c, v1));
            li(c, v0, reg(c, v0) - 15416u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            st32(reg(c, s0) + 196u, reg(c, v0));
            li(c, v1, reg(c, v1) - 15400u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            st32(reg(c, s0) + 200u, reg(c, v1));
            li(c, v0, reg(c, v0) - 15376u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            st32(reg(c, s0) + menu_con_visor::tabla_virtual_incrustada_a, reg(c, v0));
            li(c, v1, reg(c, v1) - 15364u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            st32(reg(c, s0) + menu_con_visor::tabla_virtual_incrustada_b, reg(c, v1));
            li(c, v0, reg(c, v0) - 15348u);
            st32(reg(c, s0) + menu_con_visor::configuracion_pantalla, reg(c, v0));
            c.budget -= 24;
            { const bool t = c.r[s0].d[0] == 0ull; st32(reg(c, s0) + 368u, 0u);
                if (!t) {
                    li(c, a0, reg(c, s0) + menu_con_visor::flujo_base);
                    c.budget -= 1;
                }
            }
            c.budget -= 2;
            CALL(fn::stream_manager_create_singleton_once_003200A0, 0x0031EAA0u);
        }
    }
    c.budget -= 2;
    st32(reg(c, gp) - gp_::puntero_contexto_grafico, reg(c, s0)); CALL(fn::call_two_00274390, 0x0031EAA8u);
    li(c, v1, 131u);
    c.r[v0].sd[0] = sx(0x10000000u);
    st32(reg(c, v0) + 16u, reg(c, v1));
    c.budget -= 5;
    st32(reg(c, v0), 0u);
    YIELD_AT(0x0031E9CCu);
    c.budget -= 2;
    li(c, v0, ld32(reg(c, gp) - gp_::puntero_contexto_grafico));
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 7;
    RETURN_FRAME(80);
}

// FUN_0031F1B0: igual que interrupts_unlock pero sobre el contador global en gp - 28664.
// Evidencia: traduccion de 0x31F1B0. Confianza: media.
bool interrupts_unlock_global(Cpu &c, std::uint32_t) {
    li(c, a0, ld32(reg(c, gp) - gp_::candado_global_interrupciones));
    li(c, v1, 1u);
    c.budget -= 4;
    li(c, a1, reg(c, gp) - gp_::candado_global_interrupciones);
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
        st32(reg(c, a1), 0u);
        c.budget -= 4;
        set_interrupts(c, true);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0031F1D8u | kUnwind;
            return true;
        }
        c.budget -= 2;
    } else {
        li(c, v1, ld32(reg(c, a1)));
        c.r[at].d[0] = c.r[v1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 4;
        if (c.r[at].d[0] == 0ull) {
            li(c, v1, reg(c, v1) - 1u);
            st32(reg(c, a1), reg(c, v1));
            c.budget -= 2;
            c.budget -= 2;
        }
    }
    c.budget -= 2;
    c.pc = reg(c, ra);
    return true;
}

// FUN_0031F240: pone a 0 el byte +4 del objeto a0 y habilita las interrupciones. Evidencia: traduccion. Confianza: media.
bool object_clear_flag_4_and_enable_interrupts_0031F240(Cpu &c, std::uint32_t) {
    st8(reg(c, a0) + 4u, 0);
    c.budget -= 4;
    const std::uint32_t back = reg(c, ra);
    set_interrupts(c, true);
    c.pc = back;
    return true;
}

// FUN_0031F260: contador de bloqueos de interrupciones en *a0: si vale 1 lo pone en 0 y vuelve a habilitar las interrupciones
// (ei); si vale 0 o menos no hace nada; si vale 2 o mas le resta 1.
// Evidencia: traduccion de 0x31F260 (llama a set_interrupts). Confianza: media.
bool interrupts_unlock(Cpu &c, std::uint32_t) {
    li(c, a1, ld32(reg(c, a0)));
    li(c, v1, 1u);
    c.budget -= 4;
    if (c.r[a1].d[0] == c.r[v1].d[0]) {
        st32(reg(c, a0), 0u);
        c.budget -= 4;
        set_interrupts(c, true);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0031F288u | kUnwind;
            return true;
        }
        c.budget -= 2;
    } else {
        c.r[at].d[0] = c.r[a1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 3;
        if (c.r[at].d[0] == 0ull) {
            li(c, v1, ld32(reg(c, a0)));
            li(c, v1, reg(c, v1) - 1u);
            st32(reg(c, a0), reg(c, v1));
            c.budget -= 3;
            c.budget -= 2;
        }
    }
    c.budget -= 2;
    c.pc = reg(c, ra);
    return true;
}

// FUN_0031F7F0: llama a set_byte_at_4_to_one_0031F250(gp - 28664), crea un objeto con locked_320b20_003205E0(20) y, si existe, lo inicializa (set_class_table_pointer_at_0_00322DF0
// y cinco palabras de +0..+16 con direcciones del ejecutable); llama a scheduler_enqueue_node_and_wake_thread_00321590(*(gp - 28656), obj), escribe 3 en 0x12001000
// (registro de hardware, inferencia) y llama a object_clear_flag_4_and_enable_interrupts_0031F240(gp - 28664). Devuelve 0. Evidencia: traduccion. Confianza: baja.
bool frame_clear_gs_signal_and_finish_0031F7F0(Cpu &c, std::uint32_t depth) {
    enter(c, 48, 32);
    li(c, a0, reg(c, gp) - gp_::candado_global_interrupciones);
    save(c, s1, 16);
    c.budget -= 6;
    save(c, s0, 0);
    CALL(fn::set_byte_at_4_to_one_0031F250, 0x0031F808u);
    c.budget -= 2;
    li(c, a0, 20u);
    CALL(fn::locked_320b20_003205E0, 0x0031F810u);
    c.budget -= 2;
    const bool created = c.r[v0].d[0] != 0ull;
    move(c, s1, v0);
    if (created) {
        li(c, s0, ld32(reg(c, gp) - gp_::puntero_lista_global_nodos));
        c.budget -= 3;
        move(c, a0, s1);
        if (c.r[s0].d[0] != 0ull) {
            li(c, s0, reg(c, s0) + 152u);
            c.budget -= 1;
        }
        c.budget -= 2;
        CALL(fn::set_class_table_pointer_at_0_00322DF0, 0x0031F830u);
        li(c, v0, 0x004C0000u);
        li(c, a0, 0x004D0000u);
        li(c, v0, reg(c, v0) - 10416u);  // dato tv_nodo_lista_por_clave
        li(c, a0, reg(c, a0) - 14944u);  // dato tv_nodo_lista_base
        st32(reg(c, s1), reg(c, v0));
        li(c, v1, 32u);
        st32(reg(c, s1) + 4u, 0u);
        li(c, v0, 0x004D0000u);
        st32(reg(c, s1), reg(c, a0));
        li(c, v0, reg(c, v0) - 15056u);
        st32(reg(c, s1) + 8u, reg(c, s0));
        st32(reg(c, s1) + 12u, reg(c, v1));
        st32(reg(c, s1) + 16u, 0u);
        st32(reg(c, s1), reg(c, v0));
        c.budget -= 14;
    }
    li(c, a0, ld32(reg(c, gp) - gp_::puntero_lista_global_nodos));
    c.budget -= 3;
    move(c, a1, s1);
    CALL(fn::scheduler_enqueue_node_and_wake_thread_00321590, 0x0031F874u);
    li(c, v1, 3u);
    c.r[v0].sd[0] = i32(0x12000000u);
    st64(reg(c, v0) + 4096u, c.r[v1].d[0]);
    c.budget -= 5;
    li(c, a0, reg(c, gp) - gp_::candado_global_interrupciones);
    CALL(fn::object_clear_flag_4_and_enable_interrupts_0031F240, 0x0031F888u);
    restore_ra(c, 32);
    li(c, v0, 0u);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 6;
    return leave(c, 48);
}

// FUN_003225F0: invierte *m (Mat4) en sitio suponiendo rotacion + traslacion: traspone el bloque 3x3 y deja la traslacion
// (fila 3) en -(R x t), con la columna de cada fila sacada con tres productos de xyz (mul4 + sumas) en VU0.
// Evidencia: traduccion de 0x3225F0. Confianza: media (el nombre sale de la forma; no se probo con una matriz conocida).
bool mat4_invert_rigid(Cpu &c, std::uint32_t depth) {
    using namespace fp::ee;
    auto &f = c.f;
    enter(c, 48, 32);
    save(c, s0, 16);
    st32(reg(c, sp) + 8u, f[22]);
    move(c, s0, a0);
    st32(reg(c, sp) + 4u, f[21]);
    c.budget -= 8;
    save_float(c, 0);
    CALL(kVuEnter, 0x00322610u);
    const Mat4 m{reg(c, s0)};
    for (unsigned i = 0; i < 4; ++i) m.row(i).load_into(c, vf::kMatRow0 + i);
    // vf8, vf9, vf10 = productos de las filas 0, 1, 2 por la traslacion (fila 3), sumados en x
    const auto dot_with_translation = [&]<bool kLast>(unsigned row, unsigned d) {
        vu::mul4<0>(c.vu0, vf::kXYZ, d, vf::kMatRow0 + row, vf::kMatRow3);
        vu::addbc4<0>(c.vu0, vf::kX, d, d, c.vu0.vf[d].w[1]);
        vu::addbc4<kLast>(c.vu0, vf::kX, d, d, c.vu0.vf[d].w[2]);
    };
    dot_with_translation.template operator()<false>(0, 8);
    dot_with_translation.template operator()<false>(1, 9);
    dot_with_translation.template operator()<true>(2, 10);
    c.r[v0] = c.vu0.vf[8];
    f[22] = c.r[v0].w[0];
    c.r[v0] = c.vu0.vf[9];
    f[21] = c.r[v0].w[0];
    c.r[v0] = c.vu0.vf[10];
    f[20] = c.r[v0].w[0];
    c.budget -= 21;
    CALL(kVuLeave, 0x00322664u);
    li(c, v1, f32(-1.0f));  // -1.0f
    move(c, v0, s0);
    f[2] = c.r[v1].w[0];
    f[5] = ld32(reg(c, s0) + 4u);
    f[0] = mul(c.fcr31, f[2], f[22]);
    st32(reg(c, s0) + 48u, f[0]);
    f[1] = mul(c.fcr31, f[2], f[21]);
    f[0] = mul(c.fcr31, f[2], f[20]);
    f[4] = ld32(reg(c, s0) + 16u);
    st32(reg(c, s0) + 52u, f[1]);
    st32(reg(c, s0) + 56u, f[0]);
    f[3] = ld32(reg(c, s0) + 8u);
    f[2] = ld32(reg(c, s0) + 32u);
    f[1] = ld32(reg(c, s0) + 36u);
    f[0] = ld32(reg(c, s0) + 24u);
    // traspuesta del 3x3: (0,1) <-> (1,0), (0,2) <-> (2,0), (1,2) <-> (2,1)
    st32(reg(c, s0) + 4u, f[4]);
    st32(reg(c, s0) + 16u, f[5]);
    st32(reg(c, s0) + 8u, f[2]);
    st32(reg(c, s0) + 32u, f[3]);
    st32(reg(c, s0) + 36u, f[0]);
    st32(reg(c, s0) + 24u, f[1]);
    restore_ra(c, 32);
    f[22] = ld32(reg(c, sp) + 8u);
    restore(c, s0, 16);
    f[21] = ld32(reg(c, sp) + 4u);
    restore_float(c, 0);
    c.budget -= 28;
    return leave(c, 48);
}

// FUN_003246D0: si el contador *(*(a0 + 68) + 16) es > 0, repite esa cantidad de veces: get_array_entry_wrapping_negative_index_003219E0(*(a0 + 76), 0),
// packet_buffer_flush_and_swap_002B7710 sobre el resultado, command_buffer_append_tag_with_vif_flusha_003254B0(a0, resultado, 0) si da algo y pointer_array_find_and_remove_00321AA0(*(a0 + 76), objeto). Despues llama
// a packet_write_three_headers(a0), a packet_buffer_flush_and_swap_002B7710 y syscall_flush_cpu_cache_0010F6E0(0), dma_channel_start_chain_transfer_00105F60(*(a0 + 104), resultado) y guarda en +108 el
// u16 de 0x10000000 (COUNT del temporizador 0, inferencia). Evidencia: traduccion. Confianza: baja.
bool object_flush_commands(Cpu &c, std::uint32_t depth) {
    enter(c, 64, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    li(c, v0, ld32(reg(c, a0) + 68u));
    li(c, v0, ld32(reg(c, v0) + 16u));
    c.budget -= 9;
    move(c, s0, a0);
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        const bool positive = c.r[v0].sd[0] > 0;
        li(c, s2, reg(c, v0) - 1u);
        if (positive) {
            for (;;) {
                li(c, a0, ld32(reg(c, s0) + 76u));
                c.budget -= 3;
                li(c, a1, 0u);
                CALL(fn::get_array_entry_wrapping_negative_index_003219E0, 0x00324708u);
                move(c, s1, v0);
                c.budget -= 3;
                move(c, a0, s1);
                CALL(fn::packet_buffer_flush_and_swap_002B7710, 0x00324714u);
                c.budget -= 2;
                move(c, a1, v0);
                if (c.r[v0].d[0] != 0ull) {
                    move(c, a0, s0);
                    c.budget -= 3;
                    li(c, a2, 0u);
                    CALL(fn::command_buffer_append_tag_with_vif_flusha_003254B0, 0x00324728u);
                }
                li(c, a0, ld32(reg(c, s0) + 76u));
                c.budget -= 3;
                move(c, a1, s1);
                CALL(fn::pointer_array_find_and_remove_00321AA0, 0x00324734u);
                move(c, v0, s2);
                c.budget -= 3;
                const bool again = c.r[v0].sd[0] > 0;
                li(c, s2, reg(c, s2) - 1u);
                if (!again) break;
                if (c.budget < 0 && preempt(c)) {
                    c.pc = 0x003246FCu | kUnwind;
                    return true;
                }
            }
        }
    }
    c.budget -= 2;
    move(c, a0, s0);
    CALL(fn::packet_write_three_headers_003253A0, 0x00324748u);
    c.budget -= 2;
    move(c, a0, s0);
    CALL(fn::packet_buffer_flush_and_swap_002B7710, 0x00324750u);
    move(c, s1, v0);
    c.budget -= 3;
    li(c, a0, 0u);
    CALL(fn::syscall_flush_cpu_cache_0010F6E0, 0x0032475Cu);
    li(c, a0, ld32(reg(c, s0) + 104u));
    c.budget -= 3;
    move(c, a1, s1);
    CALL(fn::dma_channel_start_chain_transfer_00105F60, 0x00324768u);
    c.r[v1].sd[0] = i32(0x10000000u);
    li(c, v1, ld32(reg(c, v1)));
    st16(reg(c, s0) + 108u, u16(reg(c, v1)));
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 9;
    return leave(c, 64);
}

// FUN_00324790: guarda en el u16 de +110 del objeto a0 la diferencia entre el contador 0x10000000 y el u16 de +108; v0 = 0.
// 0x10000000 es el registro COUNT del temporizador 0 de la PS2 (hardware, ps2-hardware); que se use como "tiempo transcurrido
// desde +108" es inferencia. Evidencia: traduccion de 0x324790. Confianza: media (hardware), baja (uso).
bool object_store_timer0_elapsed_00324790(Cpu &c, std::uint32_t) {
    c.r[v1].sd[0] = i32(0x10000000u);
    c.r[a1].d[0] = ld16(reg(c, a0) + 108u);
    li(c, v1, ld32(reg(c, v1)));
    c.r[v0].d[0] = 0;
    li(c, v1, reg(c, v1) - reg(c, a1));
    c.budget -= 7;
    const std::uint32_t back = reg(c, ra);
    st16(reg(c, a0) + 110u, u16(reg(c, v1)));
    c.pc = back;
    return true;
}

// FUN_00324A80: elige una de dos entradas (+336 o +96 del bloque que empieza en 0x527860 segun *(*(gp - 28648) + 40)), lee el registro
// 0x12001000 (inferencia: registro de hardware), arma un valor de 16 bits y llama a draw_env_set_xy_offset_centered_00105A30, maybe_cache_sync_range_interrupts_off_0010FD58 y display_env_apply_gs_registers_00104970.
// Evidencia: traduccion. Confianza: baja.
bool display_swap_buffers_00324A80(Cpu &c, std::uint32_t depth) {
    enter(c, 48, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    c.r[s1].sd[0] = i32(0x00520000u);
    li(c, v0, ld32(reg(c, gp) - gp_::puntero_gestor_de_pantalla));
    li(c, s1, reg(c, s1) + 30816u);
    li(c, v1, ld32(reg(c, v0) + 40u));
    li(c, v0, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v0, reg(c, v0) << 3);
    c.budget -= 13;
    const bool zero = c.r[v1].d[0] == 0ull;
    li(c, s0, reg(c, s1) + reg(c, v0));
    if (zero) {
        li(c, a0, reg(c, s1) + 96u);
        c.budget -= 1;
    } else {
        c.budget -= 2;
        li(c, a0, reg(c, s1) + 336u);
    }
    c.r[v0].sd[0] = i32(0x12000000u);
    li(c, v1, ld32(reg(c, s0) + 8u));
    c.r[v0].d[0] = ld64(reg(c, v0) + 4096u);
    li(c, a1, 2048u);
    move(c, a2, a1);
    c.r[v1].d[0] = c.r[v1].d[0] << 62;
    c.r[v0].d[0] = c.r[v0].d[0] >> 13;
    c.r[v1].d[0] = c.r[v1].d[0] >> 63;
    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
    c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
    c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
    c.r[a3].d[0] = c.r[v0].d[0] << 48;
    c.budget -= 14;
    c.r[a3].d[0] = u64(c.r[a3].sd[0] >> 48);
    CALL(fn::draw_env_set_xy_offset_centered_00105A30, 0x00324AF8u);
    move(c, a0, s1);
    c.budget -= 3;
    li(c, a1, reg(c, s1) + 560u);
    CALL(fn::maybe_cache_sync_range_interrupts_off_0010FD58, 0x00324B04u);
    c.budget -= 2;
    move(c, a0, s0);
    CALL(fn::display_env_apply_gs_registers_00104970, 0x00324B0Cu);
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 48);
}

// FUN_00324BD0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1045F8, 104AF8, 325260, 3258F0. Evidencia: traduccion. Confianza: baja.
bool display_construct_00324BD0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64(sp0 + 80u, c.r[ra].d[0]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    li(c, a1, 4096u);
    c.budget -= 11;
    st128(align16(sp0), c.r[s0]); CALL(fn::construct_00325260, 0x00324BFCu);
    li(c, a0, ld32(reg(c, s3) + 8u));
    c.r[v0].sd[0] = sx(0x004D0000u);
    li(c, v0, reg(c, v0) - 14480u);
    li(c, a1, ld32(reg(c, s3) + 12u));
    st32(reg(c, s4) + 52u, reg(c, v0));
    li(c, v1, 4096u);
    li(c, a2, ld32(reg(c, s3) + 32u));
    li(c, a3, ld32(reg(c, s3) + 36u));
    li(c, v0, reg(c, v1) - reg(c, a0));
    li(c, v0, u32(sx(reg(c, v0)) >> 1));
    st32(reg(c, gp) - 28640u, reg(c, v0));
    li(c, v0, reg(c, v1) - reg(c, a1));
    li(c, v0, u32(sx(reg(c, v0)) >> 1));
    c.budget -= 15;
    st32(reg(c, gp) - 28636u, reg(c, v0)); CALL(fn::global_triple_buffers_create_once_003258F0, 0x00324C38u);
    c.r[s2].sd[0] = sx(0x00520000u);
    c.r[s1].d[0] = 0ull;
    li(c, s2, reg(c, s2) + 30816u);
    c.r[s0].d[0] = c.r[s2].d[0];
    c.budget -= 4;
    { bool again;
    do {
        c.r[a1].sd[0] = i16(ld16(reg(c, s3) + 32u));
        c.r[a2].sd[0] = i16(ld16(reg(c, s3) + 8u));
        c.r[a3].sd[0] = i16(ld16(reg(c, s3) + 12u));
        c.r[t0].sd[0] = i16(ld16(reg(c, s3) + 40u));
        c.r[t1].sd[0] = i16(ld16(reg(c, s3) + 44u));
        c.budget -= 7;
        c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::display_env_init_gs_register_values_001045F8, 0x00324C64u);
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 40u);
        if (again) { YIELD_AT(0x00324C48u); }
    } while (again); }
    c.r[a1].sd[0] = i16(ld16(reg(c, s3) + 32u));
    li(c, a0, reg(c, s2) + 96u);
    c.r[a2].sd[0] = i16(ld16(reg(c, s3) + 8u));
    c.r[a3].sd[0] = i16(ld16(reg(c, s3) + 12u));
    c.r[t1].sd[0] = i16(ld16(reg(c, s3) + 36u));
    c.budget -= 7;
    li(c, t0, 2u); CALL(fn::display_build_gs_frame_zbuf_registers_00104AF8, 0x00324C90u);
    c.r[a1].sd[0] = i16(ld16(reg(c, s3) + 32u));
    c.r[s0].d[0] = c.r[v0].d[0];
    c.r[a2].sd[0] = i16(ld16(reg(c, s3) + 8u));
    li(c, a0, reg(c, s2) + 336u);
    c.r[a3].sd[0] = i16(ld16(reg(c, s3) + 12u));
    c.r[t1].sd[0] = i16(ld16(reg(c, s3) + 36u));
    c.budget -= 8;
    li(c, t0, 2u); CALL(fn::display_build_gs_frame_zbuf_registers_00104AF8, 0x00324CB0u);
    c.r[v1].sd[0] = sx(0x10000000u);
    c.r[a2].d[0] = c.r[s0].d[0] << 32;
    c.r[a0].d[0] = c.r[v1].d[0] << 32;
    c.r[v0].d[0] = c.r[v0].d[0] << 32;
    c.r[v1].d[0] = 0ull | 32768ull;
    c.r[a2].d[0] = u64(c.r[a2].sd[0] >> 32);
    c.r[a1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    li(c, t0, ld32(reg(c, gp) - gp_::puntero_buferes_triples_pantalla));
    c.r[v1].d[0] = c.r[a2].d[0] | c.r[a1].d[0];
    li(c, a0, 14u);
    st64(reg(c, s2) + 80u, c.r[v1].d[0]);
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
    c.r[v1].sd[0] = sx(0x00050000u);
    c.r[v0].d[0] = c.r[v0].d[0] | c.r[a1].d[0];
    c.r[v1].d[0] = c.r[v1].d[0] | 6155ull;
    st64(reg(c, s2) + 320u, c.r[v0].d[0]);
    st64(reg(c, s2) + 88u, c.r[a0].d[0]);
    li(c, t2, 0u - 512u);
    st64(reg(c, s2) + 328u, c.r[a0].d[0]);
    c.r[v0].d[0] = c.r[s4].d[0];
    li(c, a2, ld32(reg(c, s2) + 56u));
    st64(reg(c, s2) + 208u, c.r[v1].d[0]);
    st64(reg(c, s2) + 448u, c.r[v1].d[0]);
    li(c, t5, ld32(reg(c, t0)));
    li(c, t4, ld32(reg(c, t0) + 4u));
    c.r[v1].d[0] = ld64(reg(c, s2) + 96u);
    li(c, t3, ld32(reg(c, t0) + 8u));
    c.r[t1].d[0] = c.r[a2].d[0] & c.r[t2].d[0];
    c.r[a1].d[0] = ld64(reg(c, s2) + 336u);
    li(c, a3, ld32(reg(c, s2) + 16u));
    c.r[a0].d[0] = ld64(reg(c, s2) + 352u);
    li(c, t5, ld32(reg(c, t5) + 48u));
    li(c, t4, ld32(reg(c, t4) + 48u));
    c.r[t0].d[0] = c.r[v1].d[0] & c.r[t2].d[0];
    c.r[a2].d[0] = c.r[a1].d[0] & c.r[t2].d[0];
    c.r[v1].d[0] = ld64(reg(c, s2) + 112u);
    li(c, a1, ld32(reg(c, t3) + 48u));
    c.r[a3].d[0] = c.r[a3].d[0] & c.r[t2].d[0];
    c.r[a0].d[0] = c.r[a0].d[0] & c.r[t2].d[0];
    li(c, t5, ld32(reg(c, t5) + 12u));
    c.r[v1].d[0] = c.r[v1].d[0] & c.r[t2].d[0];
    c.budget -= 41;
    li(c, t3, ld32(reg(c, t4) + 12u));
    li(c, t2, ld32(reg(c, a1) + 12u));
    li(c, t4, u32(sx(reg(c, t5)) >> 11));
    li(c, t3, u32(sx(reg(c, t3)) >> 11));
    c.r[a1].d[0] = c.r[t4].d[0] & 511ull;
    li(c, t2, u32(sx(reg(c, t2)) >> 11));
    c.r[a1].d[0] = c.r[a3].d[0] | c.r[a1].d[0];
    st32(reg(c, s2) + 16u, reg(c, a1));
    c.r[a1].d[0] = c.r[t4].d[0] << 32;
    c.r[a1].d[0] = u64(c.r[a1].sd[0] >> 32);
    c.r[a3].d[0] = c.r[a1].d[0] & 511ull;
    c.r[a1].d[0] = c.r[t2].d[0] << 32;
    c.r[a2].d[0] = c.r[a2].d[0] | c.r[a3].d[0];
    c.r[a1].d[0] = u64(c.r[a1].sd[0] >> 32);
    st64(reg(c, s2) + 336u, c.r[a2].d[0]);
    c.r[a1].d[0] = c.r[a1].d[0] & 511ull;
    c.r[a0].d[0] = c.r[a0].d[0] | c.r[a1].d[0];
    st64(reg(c, s2) + 352u, c.r[a0].d[0]);
    c.r[a0].d[0] = c.r[a0].d[0] & 511ull;
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    st64(reg(c, s2) + 112u, c.r[v1].d[0]);
    c.r[a0].d[0] = c.r[t3].d[0] & 511ull;
    c.r[v1].d[0] = c.r[t3].d[0] << 32;
    c.r[a0].d[0] = c.r[t1].d[0] | c.r[a0].d[0];
    c.r[v1].d[0] = u64(c.r[v1].sd[0] >> 32);
    st32(reg(c, s2) + 56u, reg(c, a0));
    c.r[v1].d[0] = c.r[v1].d[0] & 511ull;
    c.r[v1].d[0] = c.r[t0].d[0] | c.r[v1].d[0];
    st64(reg(c, s2) + 96u, c.r[v1].d[0]);
    c.r[ra].d[0] = ld64(sp0 + 80u);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 37;
    RETURN_FRAME(96);
}

// FUN_003250B0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100380, 100480, 1044E0, 104CE0, 104FF8, 1051E0, 105C58, 1079E8, 10F6E0. Evidencia: traduccion. Confianza: baja.
bool display_clear_vram_003250B0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    st64(sp0 + 48u, c.r[ra].d[0]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.budget -= 6;
    st128(align16(sp0), c.r[s0]); CALL(fn::graphics_reset_vif1_vu1_gif_path_001044E0, 0x003250C8u);
    c.budget -= 2;
    li(c, a0, 1u); CALL(fn::dma_controller_reset_all_channels_00105C58, 0x003250D0u);
    c.budget -= 2;
    CALL(fn::graphics_reset_vif0_vu0_path_001079E8, 0x003250D8u);
    c.budget -= 2;
    c.r[a0].sd[0] = sx(0x00040000u); CALL(fn::operator_new_array_00100480, 0x003250E0u);
    c.r[s2].d[0] = c.r[v0].d[0];
    c.r[a0].d[0] = 0ull;
    c.r[v1].d[0] = c.r[s2].d[0];
    c.budget -= 3;
    { bool again;
    do {
        st128(align16(reg(c, v1)), c.r[zero]);
        li(c, a0, reg(c, a0) + 8u);
        st128(align16(reg(c, v1) + 16u), c.r[zero]);
        c.r[v0].d[0] = c.r[a0].sd[0] < 16384ll ? 1ull : 0ull;
        st128(align16(reg(c, v1) + 32u), c.r[zero]);
        st128(align16(reg(c, v1) + 48u), c.r[zero]);
        st128(align16(reg(c, v1) + 64u), c.r[zero]);
        st128(align16(reg(c, v1) + 80u), c.r[zero]);
        st128(align16(reg(c, v1) + 96u), c.r[zero]);
        st128(align16(reg(c, v1) + 112u), c.r[zero]);
        c.budget -= 12;
        again = c.r[v0].d[0] != 0ull; li(c, v1, reg(c, v1) + 128u);
        if (again) { YIELD_AT(0x003250ECu); }
    } while (again); }
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = 0ull;
    c.budget -= 2;
    { bool again;
    do {
        c.budget -= 2;
        { const bool t = c.r[s0].sd[0] >= 0; li(c, v0, u32(sx(reg(c, s0)) >> 6));
            if (!t) {
                li(c, v0, reg(c, s0) + 63u);
                li(c, v0, u32(sx(reg(c, v0)) >> 6));
                c.budget -= 2;
            }
        }
        c.r[a1].d[0] = c.r[v0].d[0] << 48;
        li(c, a0, sp0 + 64u);
        c.r[a1].d[0] = u64(c.r[a1].sd[0] >> 48);
        li(c, a2, 1u);
        c.r[a3].d[0] = 0ull;
        c.r[t0].d[0] = 0ull;
        c.r[t1].d[0] = 0ull;
        li(c, t2, 64u);
        c.budget -= 10;
        li(c, t3, 1024u); CALL(fn::maybe_gs_load_image_packet_build_00104FF8, 0x0032515Cu);
        c.budget -= 2;
        c.r[a0].d[0] = 0ull; CALL(fn::syscall_flush_cpu_cache_0010F6E0, 0x00325164u);
        li(c, a0, sp0 + 64u);
        c.budget -= 3;
        c.r[a1].d[0] = c.r[s2].d[0]; CALL(fn::gif_dma_wait_and_send_six_qwords_001051E0, 0x00325170u);
        c.r[a0].d[0] = 0ull;
        c.budget -= 3;
        c.r[a1].d[0] = 0ull; CALL(fn::gs_wait_dma_and_vif_paths_idle_00104CE0, 0x0032517Cu);
        c.r[v0].sd[0] = sx(0x00010000u);
        li(c, s1, reg(c, s1) + 1u);
        li(c, s0, reg(c, s0) + reg(c, v0));
        c.r[v0].d[0] = c.r[s1].sd[0] < 16ll ? 1ull : 0ull;
        c.budget -= 6;
        again = c.r[v0].d[0] != 0ull; c.r[a0].d[0] = c.r[s2].d[0];
        if (again) { YIELD_AT(0x00325124u); }
    } while (again); }
    c.budget -= 2;
    CALL(fn::operator_delete_array_00100380, 0x0032519Cu);
    c.r[ra].d[0] = ld64(sp0 + 48u);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(160);
}

// FUN_003253A0: escribe tres cabeceras de 16 bytes seguidas en el puntero de +32 del objeto a0 (0x70000002 / 0x13000000 |
// (0x50000002 << 32), 0x10000000 << 32 | 0x8001 / 14, 0 / 97) y lo avanza 48. Constantes tal cual; el significado se
// ignora. Evidencia: traduccion de 0x3253A0. Confianza: baja.
bool packet_write_three_headers(Cpu &c, std::uint32_t) {
    constexpr std::uint32_t kWritePtr = 32;
    li(c, t1, ld32(reg(c, a0) + kWritePtr));
    c.r[v1].sd[0] = i32(0x70000000u);
    c.r[t2].d[0] = c.r[v1].d[0] | 2ull;
    c.r[a2].sd[0] = i32(0x13000000u);
    c.r[v1].sd[0] = i32(0x50000000u);
    c.r[a1].d[0] = c.r[v1].d[0] | 2ull;
    c.r[a3].d[0] = c.r[a1].d[0] << 32;
    c.r[v1].sd[0] = i32(0x10000000u);
    c.r[t0].d[0] = c.r[a2].d[0] | c.r[a3].d[0];
    c.r[a1].d[0] = c.r[v1].d[0] << 32;
    st64(reg(c, t1), c.r[t2].d[0]);
    c.r[v1].d[0] = 0ull | 32769ull;
    li(c, a3, ld32(reg(c, a0) + kWritePtr));
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a1].d[0];
    li(c, a2, 14u);
    li(c, a1, 97u);
    st64(reg(c, a3) + 8u, c.r[t0].d[0]);
    li(c, t0, ld32(reg(c, a0) + kWritePtr));
    li(c, a3, reg(c, t0) + 16u);
    st32(reg(c, a0) + kWritePtr, reg(c, a3));
    st64(reg(c, t0) + 16u, c.r[v1].d[0]);
    li(c, v1, ld32(reg(c, a0) + kWritePtr));
    st64(reg(c, v1) + 8u, c.r[a2].d[0]);
    li(c, a2, ld32(reg(c, a0) + kWritePtr));
    li(c, v1, reg(c, a2) + 16u);
    st32(reg(c, a0) + kWritePtr, reg(c, v1));
    st64(reg(c, a2) + 16u, 0ull);
    li(c, v1, ld32(reg(c, a0) + kWritePtr));
    st64(reg(c, v1) + 8u, c.r[a1].d[0]);
    li(c, v1, ld32(reg(c, a0) + kWritePtr));
    li(c, v1, reg(c, v1) + 16u);
    c.budget -= 33;
    const std::uint32_t back = reg(c, ra);
    st32(reg(c, a0) + kWritePtr, reg(c, v1));
    c.pc = back;
    return true;
}

// FUN_00325430: variante de packet_append_block con otra cabecera: primera mitad = ((a1 & 0xFFFFFFFF) << 32) | 0x60000000
// | (bytes / 16), segunda = 0x13000000; despues copia bytes / 16 quadwords (a0 = objeto, a1 = src, a2 = bytes).
// Evidencia: traduccion de 0x325430. Confianza: baja (el significado de la cabecera es hipotesis).
bool packet_append_block_ref(Cpu &c, std::uint32_t) {
    constexpr std::uint32_t kWritePtr = 32;
    li(c, t0, u32(i32(reg(c, a2)) >> 4));
    c.r[v1].sd[0] = i32(0x60000000u);
    c.r[a2].d[0] = c.r[a1].d[0] << 32;
    li(c, t1, reg(c, t0) - 1u);
    c.r[a2].d[0] = c.r[a2].d[0] >> 32;
    c.r[a3].d[0] = c.r[a2].d[0] << 32;
    c.r[a3].d[0] = c.r[a3].d[0] | c.r[v1].d[0];
    c.r[a2].d[0] = c.r[t0].d[0] << 32;
    li(c, v1, ld32(reg(c, a0) + kWritePtr));
    c.r[a2].d[0] = u64(c.r[a2].sd[0] >> 32);
    c.r[a3].d[0] = c.r[a2].d[0] | c.r[a3].d[0];
    c.r[a2].sd[0] = i32(0x13000000u);
    st64(reg(c, v1), c.r[a3].d[0]);
    li(c, v1, ld32(reg(c, a0) + kWritePtr));
    st64(reg(c, v1) + 8u, c.r[a2].d[0]);
    li(c, v1, ld32(reg(c, a0) + kWritePtr));
    li(c, v1, reg(c, v1) + 16u);
    c.budget -= 19;
    const bool nothing = c.r[t0].sd[0] <= 0;
    st32(reg(c, a0) + kWritePtr, reg(c, v1));
    if (!nothing) {
        for (;;) {
            li(c, a3, ld32(reg(c, a0) + kWritePtr));
            c.r[v1].d[0] = c.r[t1].d[0];
            ld128(align16(reg(c, a1)), c.r[t0]);
            li(c, t1, reg(c, t1) - 1u);
            li(c, a2, reg(c, a3) + 16u);
            st32(reg(c, a0) + kWritePtr, reg(c, a2));
            li(c, a1, reg(c, a1) + 16u);
            c.budget -= 9;
            const bool more = c.r[v1].sd[0] > 0;
            st128(align16(reg(c, a3)), c.r[t0]);
            if (!more) break;
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x0032547Cu | kUnwind;
                return true;
            }
        }
    }
    c.budget -= 2;
    c.pc = reg(c, ra);
    return true;
}

#if defined(__arm__) || defined(SS_J2_PROBAR)
// Las vueltas de los dos bucles de abajo que no son la ultima ni gastan el presupuesto, todas de una vez: la ultima corre en el bucle y deja los
// registros como siempre. `left` = la cuenta que baja.
void append_all_but_last(Cpu &c, Reg left) {
    if (c.r[left].sd[0] <= 0 || c.budget < 9) return;
    const std::uint32_t done = ps2::append_quads(reg(c, a0) + 32u, reg(c, a1), std::min(reg(c, left), u32(c.budget) / 9u));
    if (!done) return;
    li(c, a1, reg(c, a1) + done * 16u);
    li(c, left, reg(c, left) - done);
    c.budget -= i32(done * 9u);
}

#endif

// FUN_00325650: escribe una cabecera de paquete de 16 bytes y copia los datos que la siguen
// (a0 = objeto, a1 = src, a2 = bytes, a3 y t0 = dos palabras de 32 bits que van en la segunda mitad de la cabecera).
// Cabecera: primera mitad = (bytes / 16) | 0x10000000, segunda = (t0 << 32) | a3. Despues copia bytes / 16 quadwords.
// Evidencia: traduccion de 0x325650. Confianza: baja en el significado (que sea la etiqueta de un paquete DMA es
// hipotesis por el formato; lo que escribe esta comprobado por el comparador).
bool packet_append_block(Cpu &c, std::uint32_t) {
    constexpr std::uint32_t kWritePtr = 32;
    li(c, t1, u32(i32(reg(c, a2)) >> 4));
    c.r[v1].d[0] = c.r[a3].d[0] << 32;
    c.r[a2].d[0] = c.r[t0].d[0] << 32;
    c.r[a3].d[0] = c.r[t1].d[0] << 32;
    c.r[a2].d[0] = c.r[a2].d[0] >> 32;
    c.r[v1].d[0] = c.r[v1].d[0] >> 32;
    c.r[a2].d[0] = c.r[a2].d[0] << 32;
    c.r[a3].d[0] = u64(c.r[a3].sd[0] >> 32);
    c.r[a2].d[0] = c.r[a2].d[0] | c.r[v1].d[0];
    li(c, t2, reg(c, t1) - 1u);
    c.r[v1].sd[0] = i32(0x10000000u);
    c.r[a3].d[0] = c.r[a3].d[0] | c.r[v1].d[0];
    li(c, v1, ld32(reg(c, a0) + kWritePtr));
    st64(reg(c, v1), c.r[a3].d[0]);
    li(c, v1, ld32(reg(c, a0) + kWritePtr));
    st64(reg(c, v1) + 8u, c.r[a2].d[0]);
    li(c, v1, ld32(reg(c, a0) + kWritePtr));
    li(c, v1, reg(c, v1) + 16u);
    c.budget -= 20;
    const bool nothing = c.r[t1].sd[0] <= 0;
    st32(reg(c, a0) + kWritePtr, reg(c, v1));
    if (!nothing) {
#if defined(__arm__) || defined(SS_J2_PROBAR)
        append_all_but_last(c, t2);
#endif
        for (;;) {
            li(c, a3, ld32(reg(c, a0) + kWritePtr));
            c.r[v1].d[0] = c.r[t2].d[0];
            ld128(align16(reg(c, a1)), c.r[t0]);
            li(c, t2, reg(c, t2) - 1u);
            li(c, a2, reg(c, a3) + 16u);
            st32(reg(c, a0) + kWritePtr, reg(c, a2));
            li(c, a1, reg(c, a1) + 16u);
            c.budget -= 9;
            const bool more = c.r[v1].sd[0] > 0;
            st128(align16(reg(c, a3)), c.r[t0]);
            if (!more) break;
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x003256A0u | kUnwind;
                return true;
            }
        }
        c.budget -= 1;
    }
    c.budget -= 2;
    c.pc = reg(c, ra);
    return true;
}

// ---- copia de datos a un paquete de DMA --------------------------------------------------------------------------

// FUN_00325720: copia `count` quadwords desde src al final del buffer y avanza el puntero que vive en +32 del objeto
// (a0 = objeto, a1 = src, a2 = cantidad de quadwords; si es <= 0 no hace nada).
// Evidencia: traduccion de 0x325720. Confianza: media (que +32 sea "puntero de escritura" sale de que lo lee y lo avanza 16).
bool packet_append_quads(Cpu &c, std::uint32_t) {
    constexpr std::uint32_t kWritePtr = 32;
    c.r[v1].d[0] = c.r[a2].d[0];
    c.budget -= 3;
    const bool empty = c.r[v1].sd[0] <= 0;
    li(c, a2, c.r[v1].w[0] - 1u);
    if (!empty) {
#if defined(__arm__) || defined(SS_J2_PROBAR)
        append_all_but_last(c, a2);
#endif
        for (;;) {
            li(c, t0, ld32(reg(c, a0) + kWritePtr));
            c.r[v1].d[0] = c.r[a2].d[0];
            ld128(align16(reg(c, a1)), c.r[t1]);
            li(c, a2, reg(c, a2) - 1u);
            li(c, a3, reg(c, t0) + 16u);
            st32(reg(c, a0) + kWritePtr, reg(c, a3));
            li(c, a1, reg(c, a1) + 16u);
            c.budget -= 9;
            const bool more = c.r[v1].sd[0] > 0;
            st128(align16(reg(c, t0)), c.r[t1]);
            if (!more) break;
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x0032572Cu | kUnwind;
                return true;
            }
        }
    }
    c.budget -= 2;
    c.pc = reg(c, ra);
    return true;
}

// FUN_003256D0: como packet_append_block_00325650 pero solo la cabecera (a0 = objeto, a1 = bytes, a2 = a3 -> primera palabra, a3 y a2 se
// combinan igual): escribe 16 bytes en el puntero de +32 y lo avanza 16. Sin copia de datos.
// Cabecera: primera mitad = (bytes / 16) | 0x10000000, segunda = (a3 << 32) | a2 (bajas de 32 bits).
// Evidencia: traduccion de 0x3256D0. Confianza: baja en el significado, como packet_append_block_00325650.
bool packet_write_header(Cpu &c, std::uint32_t) {
    constexpr std::uint32_t kWritePtr = 32;
    li(c, v1, u32(i32(reg(c, a1)) >> 4));
    c.r[t0].d[0] = c.r[v1].d[0] << 32;
    c.r[v1].d[0] = c.r[a3].d[0] << 32;
    c.r[t0].d[0] = u64(c.r[t0].sd[0] >> 32);
    c.r[v1].d[0] = c.r[v1].d[0] >> 32;
    c.r[a1].d[0] = c.r[v1].d[0] << 32;
    c.r[v1].d[0] = c.r[a2].d[0] << 32;
    c.r[v1].d[0] = c.r[v1].d[0] >> 32;
    c.r[a1].d[0] = c.r[a1].d[0] | c.r[v1].d[0];
    c.r[v1].sd[0] = i32(0x10000000u);
    c.r[a2].d[0] = c.r[t0].d[0] | c.r[v1].d[0];
    li(c, v1, ld32(reg(c, a0) + kWritePtr));
    st64(reg(c, v1), c.r[a2].d[0]);
    li(c, v1, ld32(reg(c, a0) + kWritePtr));
    st64(reg(c, v1) + 8u, c.r[a1].d[0]);
    li(c, v1, ld32(reg(c, a0) + kWritePtr));
    li(c, v1, reg(c, v1) + 16u);
    c.budget -= 19;
    const std::uint32_t back = reg(c, ra);
    st32(reg(c, a0) + kWritePtr, reg(c, v1));
    c.pc = back;
    return true;
}

// FUN_003276D0: igual que object_init_constants_327B90 con otras constantes (+8 direccion 0x4CC840...; +80, +104, +112 en 0).
bool object_init_constants_3276D0(Cpu &c, std::uint32_t depth) {
    enter(c, 32, 16);
    save(c, s0, 0);
    c.budget -= 5;
    move(c, s0, a0);
    CALL(fn::construct_with_table_and_count_four_00323FA0, 0x003276E4u);
    li(c, v0, 0x004D0000u);
    st32(reg(c, s0) + envio_datos_por_trozos::datos_origen, 0u);
    li(c, v0, reg(c, v0) - 14272u);  // dato tv_envio_datos_por_trozos
    st64(reg(c, s0) + 80u, 0ull);
    st32(reg(c, s0) + envio_datos_por_trozos::tabla_virtual, reg(c, v0));
    c.r[v0].sd[0] = i32(0x10000000u);
    st64(reg(c, s0) + 104u, 0ull);
    c.r[v1].d[0] = c.r[v0].d[0] << 32;
    li(c, v0, 4u);
    c.r[v0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    li(c, v1, 14u);
    st64(reg(c, s0) + envio_datos_por_trozos::cabecera_paquete, c.r[v0].d[0]);
    li(c, v0, 80u);
    st64(reg(c, s0) + 24u, c.r[v1].d[0]);
    li(c, v1, 81u);
    st64(reg(c, s0) + envio_datos_por_trozos::registro_bitbltbuf, c.r[v0].d[0]);
    li(c, v0, 82u);
    st64(reg(c, s0) + envio_datos_por_trozos::registro_trxpos, c.r[v1].d[0]);
    li(c, v1, 83u);
    st64(reg(c, s0) + envio_datos_por_trozos::registro_trxreg, c.r[v0].d[0]);
    c.r[v0].sd[0] = i32(0x08000000u);
    st64(reg(c, s0) + envio_datos_por_trozos::registro_trxdir, c.r[v1].d[0]);
    c.r[a0].d[0] = c.r[v0].d[0] << 32;
    c.r[v1].d[0] = 0ull | 32768ull;
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    move(c, v0, s0);
    st64(reg(c, s0) + envio_datos_por_trozos::etiqueta_gif, c.r[v1].d[0]);
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 31;
    return leave(c, 32);
}

// FUN_00327810: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323FA0. Evidencia: traduccion. Confianza: baja.
bool gs_fog_color_packet_construct_00327810(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a2].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a3].d[0];
    c.budget -= 11;
    c.r[s0].d[0] = c.r[a0].d[0]; CALL(fn::construct_with_table_and_count_four_00323FA0, 0x0032783Cu);
    c.r[v0].d[0] = c.r[s2].d[0] << 32;
    c.r[a0].d[0] = c.r[s3].d[0] << 32;
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
    c.r[a0].d[0] = u64(c.r[a0].sd[0] >> 32);
    c.r[v1].d[0] = c.r[v0].d[0] << 8;
    c.r[v0].d[0] = c.r[s1].d[0] << 32;
    c.r[v1].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
    c.r[v0].d[0] = c.r[v0].d[0] << 16;
    c.r[v0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    c.r[v1].sd[0] = sx(0x004D0000u);
    st64(reg(c, s0) + paquete_color_sprite::dato_registro, c.r[v0].d[0]);
    li(c, v1, reg(c, v1) - 14240u);
    li(c, v0, 14u);
    st32(reg(c, s0) + paquete_color_sprite::tabla_virtual, reg(c, v1));
    c.r[v1].sd[0] = sx(0x10000000u);
    st64(reg(c, s0) + paquete_color_sprite::registros_gif, c.r[v0].d[0]);
    c.r[a0].d[0] = c.r[v1].d[0] << 32;
    li(c, v0, 61u);
    c.r[v1].d[0] = 0ull | 32769ull;
    st64(reg(c, s0) + paquete_color_sprite::direccion_registro, c.r[v0].d[0]);
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    c.r[v0].d[0] = c.r[s0].d[0];
    st64(reg(c, s0) + paquete_color_sprite::etiqueta_gif, c.r[v1].d[0]);
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 31;
    RETURN_FRAME(80);
}

// FUN_00327980: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323FA0. Evidencia: traduccion. Confianza: baja.
bool gs_frame_register_packet_construct_00327980(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64(sp0 + 80u, c.r[ra].d[0]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a2].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a3].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    c.budget -= 13;
    c.r[s0].d[0] = c.r[t0].d[0]; CALL(fn::construct_with_table_and_count_four_00323FA0, 0x003279B4u);
    c.r[v0].d[0] = c.r[s3].d[0] << 32;
    c.r[a0].d[0] = c.r[s4].d[0] << 32;
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
    c.r[a0].d[0] = u64(c.r[a0].sd[0] >> 32);
    c.r[v1].d[0] = c.r[v0].d[0] << 16;
    c.r[v0].d[0] = c.r[s2].d[0] << 32;
    c.r[v1].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
    c.r[a0].sd[0] = sx(0x004D0000u);
    c.r[v0].d[0] = c.r[v0].d[0] << 24;
    li(c, a0, reg(c, a0) - 14208u);
    c.r[v1].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    st32(reg(c, s1) + superficie_vram::tabla_virtual, reg(c, a0));
    c.r[v0].d[0] = c.r[s0].d[0] << 32;
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
    c.r[v0].d[0] = c.r[v0].d[0] << 32;
    c.r[v0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    st64(reg(c, s1) + superficie_vram::dato_registro, c.r[v0].d[0]);
    c.r[v0].sd[0] = sx(0x10000000u);
    c.r[v1].d[0] = c.r[v0].d[0] << 32;
    c.r[v0].d[0] = 0ull | 32769ull;
    c.r[v1].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    li(c, v0, 14u);
    st64(reg(c, s1) + superficie_vram::etiqueta_gif, c.r[v1].d[0]);
    li(c, v1, 76u);
    st64(reg(c, s1) + superficie_vram::registros_gif, c.r[v0].d[0]);
    st64(reg(c, s1) + superficie_vram::direccion_registro, c.r[v1].d[0]);
    c.r[v0].d[0] = c.r[s1].d[0];
    c.r[ra].d[0] = ld64(sp0 + 80u);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 36;
    RETURN_FRAME(96);
}

// copy_five_quadwords_at_offset_16_00327B00 (Count = 5) y copy_two_vec4_at_offset_16_00327EB0 (Count = 2): copian Count Vec4 de *(a1 + 16) a *(a0 + 16) (el primero queda fuera)
// y devuelven a0. Confianza: media.
template <std::uint64_t Count>
bool vec4_array_copy_after_first(Cpu &c, std::uint32_t) {
    li(c, a3, reg(c, a1) + 16u);
    li(c, a2, reg(c, a0) + 16u);
    c.r[a1].d[0] = 0;
    c.budget -= 3;
    for (;;) {
        ld128(align16(reg(c, a3)), c.r[v1]);
        li(c, a1, reg(c, a1) + 1u);
        c.r[v0].d[0] = c.r[a1].d[0] < Count ? 1ull : 0ull;
        st128(align16(reg(c, a2)), c.r[v1]);
        li(c, a3, reg(c, a3) + 16u);
        c.budget -= 7;
        li(c, a2, reg(c, a2) + 16u);
        if (c.r[v0].d[0] == 0ull) break;
        if (c.budget < 0 && preempt(c)) {
            c.pc = (Count == 5 ? 0x00327B0Cu : 0x00327EBCu) | kUnwind;
            return true;
        }
    }
    c.budget -= 2;
    move(c, v0, a0);
    c.pc = reg(c, ra);
    return true;
}

// ---- bloque 8 ----------------------------------------------------------------------------------------------------------

// FUN_00327B90: llama a construct_with_table_and_count_four_00323FA0(a0) y rellena palabras de 64 bits del objeto a0 con constantes (+8 direccion 0x4CC8A0...,
// +16, +24, +32, +40, +48 = 0, +56, +64, +72, +80 = 0, +88). Significado desconocido; devuelve a0. Confianza: baja.
bool object_init_constants_327B90(Cpu &c, std::uint32_t depth) {
    enter(c, 32, 16);
    save(c, s0, 0);
    c.budget -= 5;
    move(c, s0, a0);
    CALL(fn::construct_with_table_and_count_four_00323FA0, 0x00327BA4u);
    li(c, v0, 0x004D0000u);
    c.r[v1].d[0] = 0ull | 32772ull;
    li(c, v0, reg(c, v0) - 14176u);
    st64(reg(c, s0) + 48u, 0ull);
    st32(reg(c, s0) + paquete_grafico_constantes_a::tabla_virtual, reg(c, v0));
    c.r[v0].sd[0] = i32(0x10000000u);
    st64(reg(c, s0) + 80u, 0ull);
    c.r[a0].d[0] = c.r[v0].d[0] << 32;
    li(c, v0, 14u);
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    st64(reg(c, s0) + 24u, c.r[v0].d[0]);
    li(c, a0, 128u);
    li(c, v0, 66u);
    st64(reg(c, s0) + 16u, c.r[v1].d[0]);
    st64(reg(c, s0) + 40u, c.r[v0].d[0]);
    c.r[v1].d[0] = c.r[a0].d[0] << 32;
    li(c, v0, 73u);
    c.r[v1].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
    st64(reg(c, s0) + 56u, c.r[v0].d[0]);
    li(c, v0, 59u);
    st64(reg(c, s0) + 64u, c.r[v1].d[0]);
    st64(reg(c, s0) + 72u, c.r[v0].d[0]);
    li(c, v0, 74u);
    st64(reg(c, s0) + 88u, c.r[v0].d[0]);
    li(c, v0, 68u);
    st64(reg(c, s0) + 32u, c.r[v0].d[0]);
    move(c, v0, s0);
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 31;
    return leave(c, 32);
}

// FUN_00327D50: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323FA0. Evidencia: traduccion. Confianza: baja.
bool gs_vram_local_copy_packet_construct_00327D50(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 32u); sp0 = reg(c, sp);
    st64(sp0 + 16u, c.r[ra].d[0]);
    st128(align16(sp0), c.r[s0]);
    c.budget -= 5;
    c.r[s0].d[0] = c.r[a0].d[0]; CALL(fn::construct_with_table_and_count_four_00323FA0, 0x00327D64u);
    c.r[v0].sd[0] = sx(0x10000000u);
    c.r[v1].sd[0] = sx(0x004D0000u);
    c.r[a0].d[0] = c.r[v0].d[0] << 32;
    li(c, v1, reg(c, v1) - 14144u);
    li(c, v0, 14u);
    st32(reg(c, s0) + paquete_grafico_doble::tabla_virtual, reg(c, v1));
    st64(reg(c, s0) + 24u, c.r[v0].d[0]);
    c.r[v1].d[0] = 0ull | 32772ull;
    li(c, v0, 80u);
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    st64(reg(c, s0) + 40u, c.r[v0].d[0]);
    li(c, v0, 81u);
    st64(reg(c, s0) + 16u, c.r[v1].d[0]);
    st64(reg(c, s0) + 56u, c.r[v0].d[0]);
    li(c, v0, 82u);
    st64(reg(c, s0) + 72u, c.r[v0].d[0]);
    li(c, v0, 83u);
    st64(reg(c, s0) + 88u, c.r[v0].d[0]);
    li(c, v0, 2u);
    st64(reg(c, s0) + 80u, c.r[v0].d[0]);
    c.r[v0].d[0] = c.r[s0].d[0];
    c.r[ra].d[0] = ld64(sp0 + 16u);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 25;
    RETURN_FRAME(32);
}

// FUN_00327F40: llama a construct_with_table_and_count_four_00323FA0(a0) y rellena cinco palabras de 64 bits del objeto a0 (+8 direccion 0x4CC8E0,
// +16, +24, +32, +40). Constantes tal cual; significado desconocido. Devuelve a0. Confianza: baja.
bool object_init_constants_327F40(Cpu &c, std::uint32_t depth) {
    enter(c, 32, 16);
    save(c, s0, 0);
    c.budget -= 5;
    move(c, s0, a0);
    CALL(fn::construct_with_table_and_count_four_00323FA0, 0x00327F54u);
    c.r[v0].sd[0] = i32(0x10000000u);
    li(c, v1, 0x004D0000u);
    c.r[a0].d[0] = c.r[v0].d[0] << 32;
    li(c, v1, reg(c, v1) - 14112u);
    li(c, v0, 14u);
    st32(reg(c, s0) + paquete_registro_fijo::tabla_virtual, reg(c, v1));
    st64(reg(c, s0) + paquete_registro_fijo::registros_gif, c.r[v0].d[0]);
    c.r[v1].d[0] = 0ull | 32769ull;
    li(c, v0, 71u);
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    st64(reg(c, s0) + paquete_registro_fijo::direccion_registro, c.r[v0].d[0]);
    st64(reg(c, s0) + paquete_registro_fijo::etiqueta_gif, c.r[v1].d[0]);
    c.r[v0].sd[0] = i32(0x00050000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 4107ull;
    st64(reg(c, s0) + paquete_registro_fijo::dato_registro, c.r[v1].d[0]);
    move(c, v0, s0);
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 20;
    return leave(c, 32);
}

// FUN_00328070: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323FA0. Evidencia: traduccion. Confianza: baja.
bool construct_gs_scissor_rect_packet_00328070(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64(sp0 + 80u, c.r[ra].d[0]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a2].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a3].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    c.budget -= 13;
    c.r[s0].d[0] = c.r[t0].d[0]; CALL(fn::construct_with_table_and_count_four_00323FA0, 0x003280A4u);
    c.r[v0].d[0] = c.r[s3].d[0] << 32;
    c.r[a0].d[0] = c.r[s4].d[0] << 32;
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
    c.r[a0].d[0] = u64(c.r[a0].sd[0] >> 32);
    c.r[v1].d[0] = c.r[v0].d[0] << 16;
    c.r[v0].d[0] = c.r[s2].d[0] << 32;
    c.r[v1].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
    c.r[a0].sd[0] = sx(0x004D0000u);
    c.r[v0].d[0] = c.r[v0].d[0] << 32;
    li(c, a0, reg(c, a0) - 14080u);
    c.r[v1].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    st32(reg(c, s1) + paquete_capa_pantalla::tabla_virtual, reg(c, a0));
    c.r[v0].d[0] = c.r[s0].d[0] << 32;
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
    c.r[v0].d[0] = c.r[v0].d[0] << 48;
    c.r[v0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    st64(reg(c, s1) + paquete_capa_pantalla::dato_registro, c.r[v0].d[0]);
    c.r[v0].sd[0] = sx(0x10000000u);
    c.r[v1].d[0] = c.r[v0].d[0] << 32;
    c.r[v0].d[0] = 0ull | 32769ull;
    c.r[v1].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    li(c, v0, 14u);
    st64(reg(c, s1) + paquete_capa_pantalla::etiqueta_gif, c.r[v1].d[0]);
    li(c, v1, 64u);
    st64(reg(c, s1) + paquete_capa_pantalla::registros_gif, c.r[v0].d[0]);
    st64(reg(c, s1) + paquete_capa_pantalla::direccion_registro, c.r[v1].d[0]);
    c.r[v0].d[0] = c.r[s1].d[0];
    c.r[ra].d[0] = ld64(sp0 + 80u);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 36;
    RETURN_FRAME(96);
}

// FUN_00328460: llama a construct_with_table_and_count_four_00323FA0(a0) y rellena palabras de 64 bits del objeto a0 con constantes (+8 direccion 0x4CC920,
// +16, +24, +32 = 0, +40, +48, +56, +64, +72). Significado desconocido. Devuelve a0. Confianza: baja.
bool object_init_constants_328460(Cpu &c, std::uint32_t depth) {
    enter(c, 32, 16);
    save(c, s0, 0);
    c.budget -= 5;
    move(c, s0, a0);
    CALL(fn::construct_with_table_and_count_four_00323FA0, 0x00328474u);
    li(c, v0, 0x004D0000u);
    st64(reg(c, s0) + 32u, 0ull);
    li(c, v0, reg(c, v0) - 14048u);
    st32(reg(c, s0) + paquete_grafico_constantes_b::tabla_virtual, reg(c, v0));
    c.r[v0].sd[0] = i32(0x10000000u);
    c.r[v1].d[0] = c.r[v0].d[0] << 32;
    c.r[v0].d[0] = 0ull | 32771ull;
    c.r[v1].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    li(c, v0, 14u);
    st64(reg(c, s0) + 16u, c.r[v1].d[0]);
    st64(reg(c, s0) + 24u, c.r[v0].d[0]);
    li(c, v1, 20u);
    li(c, v0, 6u);
    st64(reg(c, s0) + 40u, c.r[v1].d[0]);
    st64(reg(c, s0) + 56u, c.r[v0].d[0]);
    li(c, v1, 8u);
    li(c, v0, 4u);
    st64(reg(c, s0) + 72u, c.r[v1].d[0]);
    c.r[v0].d[0] = c.r[v0].d[0] << 32;
    st64(reg(c, s0) + 48u, c.r[v0].d[0]);
    li(c, v0, 5u);
    st64(reg(c, s0) + 64u, c.r[v0].d[0]);
    move(c, v0, s0);
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 27;
    return leave(c, 32);
}

// FUN_00328650: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323FA0. Evidencia: traduccion. Confianza: baja.
bool gs_zbuffer_register_packet_construct_00328650(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a2].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a3].d[0];
    c.budget -= 11;
    c.r[s0].d[0] = c.r[a0].d[0]; CALL(fn::construct_with_table_and_count_four_00323FA0, 0x0032867Cu);
    c.r[v0].d[0] = c.r[s2].d[0] << 32;
    c.r[a0].d[0] = c.r[s3].d[0] << 32;
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
    c.r[a0].d[0] = u64(c.r[a0].sd[0] >> 32);
    c.r[v1].d[0] = c.r[v0].d[0] << 24;
    c.r[v0].d[0] = c.r[s1].d[0] << 32;
    c.r[v1].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
    c.r[v0].d[0] = c.r[v0].d[0] << 32;
    c.r[v0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
    c.r[v1].sd[0] = sx(0x004D0000u);
    st64(reg(c, s0) + 32u, c.r[v0].d[0]);
    li(c, v1, reg(c, v1) - 13984u);
    li(c, v0, 14u);
    st32(reg(c, s0) + buffer_vram_con_formato::tabla_virtual, reg(c, v1));
    c.r[v1].sd[0] = sx(0x10000000u);
    st64(reg(c, s0) + 24u, c.r[v0].d[0]);
    c.r[a0].d[0] = c.r[v1].d[0] << 32;
    li(c, v0, 78u);
    c.r[v1].d[0] = 0ull | 32769ull;
    st64(reg(c, s0) + 40u, c.r[v0].d[0]);
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    c.r[v0].d[0] = c.r[s0].d[0];
    st64(reg(c, s0) + 16u, c.r[v1].d[0]);
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 31;
    RETURN_FRAME(80);
}

// FUN_00328B60: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323FA0. Evidencia: traduccion. Confianza: baja.
bool gs_prmodecont_packet_construct_00328B60(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    st64(sp0 + 32u, c.r[ra].d[0]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    c.budget -= 7;
    c.r[s0].d[0] = c.r[a0].d[0]; CALL(fn::construct_with_table_and_count_four_00323FA0, 0x00328B7Cu);
    c.r[v0].d[0] = c.r[s1].d[0] << 32;
    c.r[v1].sd[0] = sx(0x004D0000u);
    c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
    li(c, v1, reg(c, v1) - 13888u);
    st32(reg(c, s0) + paquete_grafico_global::tabla_virtual, reg(c, v1));
    st64(reg(c, s0) + paquete_grafico_global::dato_registro, c.r[v0].d[0]);
    c.r[v1].sd[0] = sx(0x10000000u);
    li(c, v0, 14u);
    c.r[a0].d[0] = c.r[v1].d[0] << 32;
    st64(reg(c, s0) + paquete_grafico_global::registros_gif, c.r[v0].d[0]);
    c.r[v1].d[0] = 0ull | 32769ull;
    li(c, v0, 26u);
    c.r[v1].d[0] = c.r[v1].d[0] | c.r[a0].d[0];
    st64(reg(c, s0) + paquete_grafico_global::direccion_registro, c.r[v0].d[0]);
    st64(reg(c, s0) + paquete_grafico_global::etiqueta_gif, c.r[v1].d[0]);
    c.r[v0].d[0] = c.r[s0].d[0];
    c.r[ra].d[0] = ld64(sp0 + 32u);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 21;
    RETURN_FRAME(48);
}

// ---- bloque 76 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// FUN_00328BD0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 323B10, 323B80, 323BE0. Evidencia: traduccion. Confianza: baja.
bool op_vec4_keyframe_track_sample_at_time_00328BD0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    li(c, v1, ld32(reg(c, a1) + 4u));
    st64(sp0 + 32u, c.r[ra].d[0]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0, c.f[20]);
    c.r[s0].d[0] = c.r[a0].d[0];
    c.r[a0].d[0] = ld16(reg(c, v1));
    c.budget -= 9;
    { const bool t = c.r[a0].sd[0] < 0; li(c, a2, reg(c, a0) >> 1);
        if (!t) {
            c.f[0] = reg(c, a0);
            c.budget -= 3;
            c.f[0] = fp::cvt_s_w(c.f[0]);
        } else {
            c.r[a0].d[0] = c.r[a0].d[0] & 1ull;
            c.r[a2].d[0] = c.r[a2].d[0] | c.r[a0].d[0];
            c.f[0] = reg(c, a2);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
            c.budget -= 6;
        }
    }
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[0]));
    c.budget -= 3;
    if ((c.fcr31 & kFpuCondition) == 0) {
        li(c, a3, ld32(reg(c, a1) + 8u));
        li(c, a0, reg(c, a3) << 1);
        li(c, a0, reg(c, a0) + reg(c, v1));
        c.r[a0].d[0] = ld16(reg(c, a0) - 2u);
        c.budget -= 6;
        { const bool t = c.r[a0].sd[0] < 0; li(c, a2, reg(c, a0) >> 1);
            if (!t) {
                c.f[0] = reg(c, a0);
                c.budget -= 3;
                c.f[0] = fp::cvt_s_w(c.f[0]);
            } else {
                c.r[a0].d[0] = c.r[a0].d[0] & 1ull;
                c.r[a2].d[0] = c.r[a2].d[0] | c.r[a0].d[0];
                c.f[0] = reg(c, a2);
                c.f[0] = fp::cvt_s_w(c.f[0]);
                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                c.budget -= 6;
            }
        }
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[12]));
        c.budget -= 3;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; li(c, t1, reg(c, a3) - 1u);
            if (t) {
                li(c, v1, ld32(reg(c, a1)));
                li(c, a0, reg(c, a3) - 1u);
                li(c, a0, reg(c, a0) << 4);
                li(c, v1, reg(c, v1) + reg(c, a0));
                ld128(align16(reg(c, v1)), c.r[v1]);
                st128(align16(reg(c, s0)), c.r[v1]);
                c.budget -= 6;
                c.r[ra].d[0] = ld64(sp0 + 32u);
                c.f[20] = ld32(sp0);
                ld128(align16(sp0 + 16u), c.r[s0]);
                c.budget -= 5;
                RETURN_FRAME(96);
            }
        }
        c.r[at].d[0] = c.r[t1].sd[0] < 0ll ? 1ull : 0ull;
        c.budget -= 3;
        { const bool t = c.r[at].d[0] != 0ull; c.r[t2].d[0] = 0ull;
            if (!t) {
                li(c, t0, ld32(reg(c, a1) + 4u));
                li(c, v0, reg(c, t2) + reg(c, t1));
                c.budget -= 2;
                { bool again;
                do {
                    li(c, v0, u32(sx(reg(c, v0)) >> 1));
                    li(c, a3, reg(c, v0) << 1);
                    li(c, a0, reg(c, t0) + reg(c, a3));
                    c.r[a0].d[0] = ld16(reg(c, a0));
                    c.budget -= 6;
                    { const bool t = c.r[a0].sd[0] < 0; li(c, a2, reg(c, a0) >> 1);
                        if (!t) {
                            c.f[0] = reg(c, a0);
                            c.budget -= 3;
                            c.f[0] = fp::cvt_s_w(c.f[0]);
                        } else {
                            c.r[a0].d[0] = c.r[a0].d[0] & 1ull;
                            c.r[a2].d[0] = c.r[a2].d[0] | c.r[a0].d[0];
                            c.f[0] = reg(c, a2);
                            c.f[0] = fp::cvt_s_w(c.f[0]);
                            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                            c.budget -= 6;
                        }
                    }
                    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
                    c.budget -= 3;
                    { const bool t = (c.fcr31 & kFpuCondition) != 0; li(c, a0, reg(c, t0) + reg(c, a3));
                        if (!t) {
                            li(c, a0, reg(c, t0) + reg(c, a3));
                            c.r[a0].d[0] = ld16(reg(c, a0) + 2u);
                            c.budget -= 4;
                            { const bool t = c.r[a0].sd[0] < 0; li(c, a2, reg(c, a0) >> 1);
                                if (!t) {
                                    c.f[0] = reg(c, a0);
                                    c.budget -= 3;
                                    c.f[0] = fp::cvt_s_w(c.f[0]);
                                } else {
                                    c.r[a0].d[0] = c.r[a0].d[0] & 1ull;
                                    c.r[a2].d[0] = c.r[a2].d[0] | c.r[a0].d[0];
                                    c.f[0] = reg(c, a2);
                                    c.f[0] = fp::cvt_s_w(c.f[0]);
                                    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                                    c.budget -= 6;
                                }
                            }
                            fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[0]));
                            c.budget -= 3;
                            if (!(!(c.fcr31 & kFpuCondition))) {
                                c.budget -= 2;
                                { const bool t = 0ull == 0ull; li(c, a0, reg(c, v0) << 1);  if (t) { goto L_00328D78; } }
                            }
                            li(c, a0, reg(c, t0) + reg(c, a3));
                            c.budget -= 1;
                        }
                    }
                    c.r[a0].d[0] = ld16(reg(c, a0));
                    c.budget -= 3;
                    { const bool t = c.r[a0].sd[0] < 0; li(c, a2, reg(c, a0) >> 1);
                        if (!t) {
                            c.f[0] = reg(c, a0);
                            c.budget -= 3;
                            c.f[0] = fp::cvt_s_w(c.f[0]);
                        } else {
                            c.r[a0].d[0] = c.r[a0].d[0] & 1ull;
                            c.r[a2].d[0] = c.r[a2].d[0] | c.r[a0].d[0];
                            c.f[0] = reg(c, a2);
                            c.f[0] = fp::cvt_s_w(c.f[0]);
                            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                            c.budget -= 6;
                        }
                    }
                    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
                    c.budget -= 3;
                    if (!(!(c.fcr31 & kFpuCondition))) {
                        c.budget -= 2;
                        c.r[t1].d[0] = c.r[v0].d[0];
                    } else {
                        c.r[t2].d[0] = c.r[v0].d[0];
                        c.budget -= 2;
                    }
                    c.r[at].d[0] = c.r[t1].sd[0] < c.r[t2].sd[0] ? 1ull : 0ull;
                    c.budget -= 3;
                    again = c.r[at].d[0] == 0ull; li(c, v0, reg(c, t2) + reg(c, t1));
                    if (again) { YIELD_AT(0x00328C80u); }
                } while (again); }
                c.budget -= 1;
            }
        }
        li(c, v0, 0u - 1u);
        li(c, a0, reg(c, v0) << 1);
        c.budget -= 2;
L_00328D78:;
        li(c, v1, reg(c, v1) + reg(c, a0));
        c.r[a2].d[0] = ld16(reg(c, v1));
        c.r[v1].d[0] = ld16(reg(c, v1) + 2u);
        li(c, v1, reg(c, v1) - reg(c, a2));
        c.f[0] = reg(c, v1);
        c.budget -= 7;
        { const bool t = c.r[a2].sd[0] < 0; c.f[1] = fp::cvt_s_w(c.f[0]);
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
        c.f[0] = fp::ee::sub(c.fcr31, c.f[12], c.f[0]);
        li(c, v1, reg(c, v0) << 4);
        li(c, a1, ld32(reg(c, a1)));
        li(c, v0, reg(c, v0) + 1u);
        li(c, v0, reg(c, v0) << 4);
        li(c, a0, sp0 + 48u);
        li(c, a2, sp0 + 80u);
        c.f[20] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
        li(c, v1, reg(c, a1) + reg(c, v1));
        li(c, a1, reg(c, a1) + reg(c, v0));
        ld128(align16(reg(c, v1)), c.r[v0]);
        c.budget -= 13;
        st128(align16(sp0 + 80u), c.r[v0]); CALL(fn::vec4_subtract_00323B80, 0x00328DF0u);
        c.f[12] = c.f[20];
        li(c, a0, sp0 + 64u);
        c.budget -= 4;
        li(c, a1, sp0 + 48u); CALL(fn::vec4_scale_00323B10, 0x00328E00u);
        li(c, a0, sp0 + 80u);
        c.budget -= 3;
        li(c, a1, sp0 + 64u); CALL(fn::vec4_add_in_place_00323BE0, 0x00328E0Cu);
        ld128(align16(sp0 + 80u), c.r[v1]);
        c.budget -= 3;
        st128(align16(reg(c, s0)), c.r[v1]);
        c.r[ra].d[0] = ld64(sp0 + 32u);
        c.f[20] = ld32(sp0);
        ld128(align16(sp0 + 16u), c.r[s0]);
        c.budget -= 5;
        RETURN_FRAME(96);
    }
    li(c, v1, ld32(reg(c, a1)));
    ld128(align16(reg(c, v1)), c.r[v1]);
    c.budget -= 4;
    st128(align16(reg(c, s0)), c.r[v1]);
    c.r[ra].d[0] = ld64(sp0 + 32u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 5;
    RETURN_FRAME(96);
}

// FUN_00328E60: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 3232C0. Evidencia: traduccion. Confianza: baja.
bool quaternion_keyframe_track_sample_at_time_00328E60(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    li(c, v1, ld32(reg(c, a1) + 4u));
    st64(sp0, c.r[ra].d[0]);
    c.r[a2].d[0] = ld16(reg(c, v1));
    c.budget -= 6;
    { const bool t = c.r[a2].sd[0] < 0; li(c, a3, reg(c, a2) >> 1);
        if (!t) {
            c.f[0] = reg(c, a2);
            c.budget -= 3;
            c.f[0] = fp::cvt_s_w(c.f[0]);
        } else {
            c.r[a2].d[0] = c.r[a2].d[0] & 1ull;
            c.r[a3].d[0] = c.r[a3].d[0] | c.r[a2].d[0];
            c.f[0] = reg(c, a3);
            c.f[0] = fp::cvt_s_w(c.f[0]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
            c.budget -= 6;
        }
    }
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[0]));
    c.budget -= 3;
    if ((c.fcr31 & kFpuCondition) == 0) {
        li(c, t0, ld32(reg(c, a1) + 8u));
        li(c, a2, reg(c, t0) << 1);
        li(c, a2, reg(c, a2) + reg(c, v1));
        c.r[a2].d[0] = ld16(reg(c, a2) - 2u);
        c.budget -= 6;
        { const bool t = c.r[a2].sd[0] < 0; li(c, a3, reg(c, a2) >> 1);
            if (!t) {
                c.f[0] = reg(c, a2);
                c.budget -= 3;
                c.f[0] = fp::cvt_s_w(c.f[0]);
            } else {
                c.r[a2].d[0] = c.r[a2].d[0] & 1ull;
                c.r[a3].d[0] = c.r[a3].d[0] | c.r[a2].d[0];
                c.f[0] = reg(c, a3);
                c.f[0] = fp::cvt_s_w(c.f[0]);
                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                c.budget -= 6;
            }
        }
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[12]));
        c.budget -= 3;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; li(c, t2, reg(c, t0) - 1u);
            if (t) {
                li(c, a1, ld32(reg(c, a1)));
                li(c, v1, reg(c, t0) - 1u);
                li(c, a2, reg(c, v1) << 4);
                st32(reg(c, a0), 0u);
                c.r[v1].sd[0] = sx(f32(1.0f));
                st32(reg(c, a0) + 4u, 0u);
                st32(reg(c, a0) + 12u, reg(c, v1));
                st32(reg(c, a0) + 8u, 0u);
                li(c, v1, reg(c, a1) + reg(c, a2));
                ld128(align16(reg(c, v1)), c.r[v1]);
                st128(align16(reg(c, a0)), c.r[v1]);
                c.budget -= 11;
                c.r[ra].d[0] = ld64(sp0);
                c.budget -= 1;
                c.budget -= 2;
                RETURN_FRAME(48);
            }
        }
        c.r[at].d[0] = c.r[t2].sd[0] < 0ll ? 1ull : 0ull;
        c.budget -= 3;
        { const bool t = c.r[at].d[0] != 0ull; c.r[t3].d[0] = 0ull;
            if (!t) {
                li(c, t1, ld32(reg(c, a1) + 4u));
                li(c, v0, reg(c, t3) + reg(c, t2));
                c.budget -= 2;
                { bool again;
                do {
                    li(c, v0, u32(sx(reg(c, v0)) >> 1));
                    li(c, t0, reg(c, v0) << 1);
                    li(c, a2, reg(c, t1) + reg(c, t0));
                    c.r[a2].d[0] = ld16(reg(c, a2));
                    c.budget -= 6;
                    { const bool t = c.r[a2].sd[0] < 0; li(c, a3, reg(c, a2) >> 1);
                        if (!t) {
                            c.f[0] = reg(c, a2);
                            c.budget -= 3;
                            c.f[0] = fp::cvt_s_w(c.f[0]);
                        } else {
                            c.r[a2].d[0] = c.r[a2].d[0] & 1ull;
                            c.r[a3].d[0] = c.r[a3].d[0] | c.r[a2].d[0];
                            c.f[0] = reg(c, a3);
                            c.f[0] = fp::cvt_s_w(c.f[0]);
                            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                            c.budget -= 6;
                        }
                    }
                    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
                    c.budget -= 3;
                    { const bool t = (c.fcr31 & kFpuCondition) != 0; li(c, a2, reg(c, t1) + reg(c, t0));
                        if (!t) {
                            li(c, a2, reg(c, t1) + reg(c, t0));
                            c.r[a2].d[0] = ld16(reg(c, a2) + 2u);
                            c.budget -= 4;
                            { const bool t = c.r[a2].sd[0] < 0; li(c, a3, reg(c, a2) >> 1);
                                if (!t) {
                                    c.f[0] = reg(c, a2);
                                    c.budget -= 3;
                                    c.f[0] = fp::cvt_s_w(c.f[0]);
                                } else {
                                    c.r[a2].d[0] = c.r[a2].d[0] & 1ull;
                                    c.r[a3].d[0] = c.r[a3].d[0] | c.r[a2].d[0];
                                    c.f[0] = reg(c, a3);
                                    c.f[0] = fp::cvt_s_w(c.f[0]);
                                    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                                    c.budget -= 6;
                                }
                            }
                            fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[0]));
                            c.budget -= 3;
                            if (!(!(c.fcr31 & kFpuCondition))) {
                                c.budget -= 2;
                                { const bool t = 0ull == 0ull; li(c, a2, reg(c, v0) << 1);  if (t) { goto L_00329000; } }
                            }
                            li(c, a2, reg(c, t1) + reg(c, t0));
                            c.budget -= 1;
                        }
                    }
                    c.r[a2].d[0] = ld16(reg(c, a2));
                    c.budget -= 3;
                    { const bool t = c.r[a2].sd[0] < 0; li(c, a3, reg(c, a2) >> 1);
                        if (!t) {
                            c.f[0] = reg(c, a2);
                            c.budget -= 3;
                            c.f[0] = fp::cvt_s_w(c.f[0]);
                        } else {
                            c.r[a2].d[0] = c.r[a2].d[0] & 1ull;
                            c.r[a3].d[0] = c.r[a3].d[0] | c.r[a2].d[0];
                            c.f[0] = reg(c, a3);
                            c.f[0] = fp::cvt_s_w(c.f[0]);
                            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                            c.budget -= 6;
                        }
                    }
                    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
                    c.budget -= 3;
                    if (!(!(c.fcr31 & kFpuCondition))) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[t2].d[0] = c.r[v0].d[0];  if (t) { goto L_00328FE8; } }
                    }
                    c.r[t3].d[0] = c.r[v0].d[0];
                    c.budget -= 2;
L_00328FE8:;
                    c.r[at].d[0] = c.r[t2].sd[0] < c.r[t3].sd[0] ? 1ull : 0ull;
                    c.budget -= 3;
                    again = c.r[at].d[0] == 0ull; li(c, v0, reg(c, t3) + reg(c, t2));
                    if (again) { YIELD_AT(0x00328F04u); }
                } while (again); }
                c.budget -= 1;
            }
        }
        li(c, v0, 0u - 1u);
        li(c, a2, reg(c, v0) << 1);
        c.budget -= 2;
L_00329000:;
        li(c, v1, reg(c, v1) + reg(c, a2));
        c.r[a3].d[0] = ld16(reg(c, v1));
        c.r[v1].d[0] = ld16(reg(c, v1) + 2u);
        li(c, v1, reg(c, v1) - reg(c, a3));
        c.f[0] = reg(c, v1);
        c.budget -= 7;
        { const bool t = c.r[a3].sd[0] < 0; c.f[1] = fp::cvt_s_w(c.f[0]);
            if (!t) {
                c.f[0] = reg(c, a3);
                c.budget -= 3;
                c.f[0] = fp::cvt_s_w(c.f[0]);
            } else {
                li(c, a2, reg(c, a3) >> 1);
                c.r[v1].d[0] = c.r[a3].d[0] & 1ull;
                c.r[a2].d[0] = c.r[a2].d[0] | c.r[v1].d[0];
                c.f[0] = reg(c, a2);
                c.f[0] = fp::cvt_s_w(c.f[0]);
                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                c.budget -= 7;
            }
        }
        c.f[0] = fp::ee::sub(c.fcr31, c.f[12], c.f[0]);
        li(c, v1, reg(c, v0) + 1u);
        c.r[a3].sd[0] = sx(f32(1.0f));
        li(c, a1, ld32(reg(c, a1)));
        li(c, v1, reg(c, v1) << 4);
        li(c, v0, reg(c, v0) << 4);
        st32(sp0 + 16u, 0u);
        li(c, a2, sp0 + 16u);
        c.f[12] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
        st32(sp0 + 20u, 0u);
        st32(sp0 + 24u, 0u);
        st32(sp0 + 28u, reg(c, a3));
        li(c, v1, reg(c, a1) + reg(c, v1));
        li(c, v0, reg(c, a1) + reg(c, v0));
        ld128(align16(reg(c, v1)), c.r[v1]);
        li(c, a1, sp0 + 32u);
        st128(align16(sp0 + 16u), c.r[v1]);
        st32(sp0 + 44u, reg(c, a3));
        st32(sp0 + 32u, 0u);
        st32(sp0 + 36u, 0u);
        st32(sp0 + 40u, 0u);
        ld128(align16(reg(c, v0)), c.r[v0]);
        c.budget -= 24;
        st128(align16(sp0 + 32u), c.r[v0]); CALL(fn::object_normalize_pair_and_chain_003232C0, 0x003290A4u);
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0);
        c.budget -= 2;
        RETURN_FRAME(48);
    }
    li(c, a1, ld32(reg(c, a1)));
    c.r[v1].sd[0] = sx(f32(1.0f));
    st32(reg(c, a0) + 12u, reg(c, v1));
    st32(reg(c, a0), 0u);
    st32(reg(c, a0) + 4u, 0u);
    st32(reg(c, a0) + 8u, 0u);
    ld128(align16(reg(c, a1)), c.r[v1]);
    c.budget -= 9;
    st128(align16(reg(c, a0)), c.r[v1]);
    c.r[ra].d[0] = ld64(sp0);
    c.budget -= 1;
    c.budget -= 2;
    RETURN_FRAME(48);
}

// FUN_00329B50: llama a construct_00329C10(a0, a1, a2...), despues pone +32 = 0x4CCA60 (direccion en el ejecutable), +16 = 1 y
// copia *a2 a +48; devuelve a0. Confianza: baja.
bool object_init_with_vec4_329B50(Cpu &c, std::uint32_t depth) {
    enter(c, 48, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    move(c, s1, a0);
    c.budget -= 7;
    move(c, s0, a2);
    CALL(fn::construct_00329C10, 0x00329B6Cu);
    ld128(align16(reg(c, s0)), c.r[v1]);
    li(c, v0, 0x004D0000u);
    li(c, v0, reg(c, v0) - 13728u);
    st32(reg(c, s1) + objeto_con_vector::tabla_virtual, reg(c, v0));
    li(c, v0, 1u);
    st32(reg(c, s1) + objeto_con_vector::marca_de_constructor, reg(c, v0));
    move(c, v0, s1);
    st128(align16(reg(c, s1) + objeto_con_vector::vector_inicial), c.r[v1]);
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 13;
    return leave(c, 48);
}

// FUN_00329CA0: *a0 = *a1; +16 = -1; +32 = 0x4C2090 (direccion en el ejecutable); devuelve a0. Confianza: baja.
bool object_init_from_vec4_329CA0(Cpu &c, std::uint32_t) {
    ld128(align16(reg(c, a1)), c.r[a1]);
    c.r[v0].sd[0] = i32(0x004C0000u);
    li(c, v0, reg(c, v0) + 8336u);
    li(c, v1, 0u - 1u);
    st32(reg(c, a0) + 32u, reg(c, v0));
    move(c, v0, a0);
    st32(reg(c, a0) + 16u, reg(c, v1));
    c.budget -= 9;
    const std::uint32_t back = reg(c, ra);
    st128(align16(reg(c, a0)), c.r[a1]);
    c.pc = back;
    return true;
}

// FUN_0032CD68: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 3256D0, 325720. Evidencia: traduccion. Confianza: baja.
bool quad_append_shared_epilogue_return_0032CD68(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    for (;;) {
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 64u);
        ld128(align16(sp0 + 48u), c.r[s3]);
        ld128(align16(sp0 + 32u), c.r[s2]);
        ld128(align16(sp0 + 16u), c.r[s1]);
        ld128(align16(sp0), c.r[s0]);
        c.budget -= 6;
        RETURN_FRAME(80);
    }
    c.r[ra].d[0] = ld64(sp0 + 64u);
    c.budget -= 1;
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(80);
}

// ---- bloque 36 ---------------------------------------------------------------------------------------------------------

// FUN_0032E370: tres pasos segun las mascaras de *(a0+140): 0x1 -> node_build_rotation_matrix_quat_angles_00318F30(a0) y *(a0+140) &= ~1; 0x2 -> mat4_multiply_00322740(sp+64, a0), copia 64 bytes
// de sp+64 a a0+64 y tambien a a0+240 (filas +64/+240, +80/+256, +96/+272, +112/+288) y *(a0+140) &= ~2; 0x40 -> call_each_reverse_0031C270(*(a0+304)), y si no
// esta esa mascara guarda a2 en *(a0+304). Luego recorre i = n-1..0 (n = *(**(a0+132)+16), si *(a0+132) != 0) llamando
// get_array_entry_wrapping_negative_index_003219E0(**(a0+132), i) = r y *(*(r+144)+16)(r, a0+64, *(a0+304)). Evidencia: traduccion. Confianza: baja.
bool object_flush_flags_and_call_children_b(Cpu &c, std::uint32_t depth) {
    enter(c, 128, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    move(c, s2, a0);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a1);
    li(c, v1, ld32(reg(c, a0) + 140u));
    c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
    c.budget -= 11;
    move(c, s0, a2);
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        CALL(fn::node_build_rotation_matrix_quat_angles_00318F30, 0x0032E420u);
        li(c, a0, ld32(reg(c, s2) + 140u));
        li(c, v1, 0u - 2u);
        c.r[v1].d[0] = c.r[a0].d[0] & c.r[v1].d[0];
        c.budget -= 5;
        st32(reg(c, s2) + 140u, reg(c, v1));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0032E39Cu | kUnwind;
            return true;
        }
    }
    li(c, v1, ld32(reg(c, s2) + 140u));
    c.r[v1].d[0] = c.r[v1].d[0] & 2ull;
    c.budget -= 4;
    move(c, a2, s1);
    if (c.r[v1].d[0] != 0ull) {
        li(c, a0, t + 64u);
        c.budget -= 3;
        move(c, a1, s2);
        CALL(fn::mat4_multiply_00322740, 0x0032E440u);
        li(c, a0, ld32(reg(c, s2) + 140u));
        li(c, v1, 0u - 3u);
        ld128(align16(t + 64u), c.r[t0]);
        ld128(align16(t + 80u), c.r[a3]);
        ld128(align16(t + 96u), c.r[a2]);
        ld128(align16(t + 112u), c.r[a1]);
        c.r[v1].d[0] = c.r[a0].d[0] & c.r[v1].d[0];
        st128(align16(reg(c, s2) + 64u), c.r[t0]);
        st128(align16(reg(c, s2) + 240u), c.r[t0]);
        st128(align16(reg(c, s2) + 80u), c.r[a3]);
        st128(align16(reg(c, s2) + 256u), c.r[a3]);
        st128(align16(reg(c, s2) + 96u), c.r[a2]);
        st128(align16(reg(c, s2) + 272u), c.r[a2]);
        st32(reg(c, s2) + 140u, reg(c, v1));
        st128(align16(reg(c, s2) + 112u), c.r[a1]);
        c.budget -= 17;
        st128(align16(reg(c, s2) + 288u), c.r[a1]);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0032E3ACu | kUnwind;
            return true;
        }
    }
    li(c, v1, ld32(reg(c, s2) + 140u));
    c.r[v1].d[0] = c.r[v1].d[0] & 64ull;
    c.budget -= 4;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, ld32(reg(c, s2) + 304u));
        CALL(fn::call_each_reverse_0031C270, 0x0032E48Cu);
        c.budget -= 2;
        li(c, v1, ld32(reg(c, s2) + 132u));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0032E3C4u | kUnwind;
            return true;
        }
    } else {
        st32(reg(c, s2) + 304u, reg(c, s0));
        li(c, v1, ld32(reg(c, s2) + 132u));
        c.budget -= 2;
    }
    c.budget -= 2;
    bool run = c.r[v1].d[0] != 0ull;
    if (run) {
        li(c, v1, ld32(reg(c, v1)));
        li(c, v1, ld32(reg(c, v1) + 16u));
        c.budget -= 4;
        run = !(c.r[v1].sd[0] <= 0);
        li(c, s0, reg(c, v1) - 1u);
    }
    while (run) {
        li(c, v0, ld32(reg(c, s2) + 132u));
        li(c, a0, ld32(reg(c, v0)));
        c.budget -= 4;
        move(c, a1, s0);
        CALL(fn::get_array_entry_wrapping_negative_index_003219E0, 0x0032E3ECu);
        li(c, t9, ld32(reg(c, v0) + 144u));
        move(c, a0, v0);
        li(c, a2, ld32(reg(c, s2) + 304u));
        li(c, t9, ld32(reg(c, t9) + 16u));
        c.budget -= 6;
        li(c, a1, reg(c, s2) + 64u);
        if (!jalv(c, 0x0032E404u, depth)) return true;
        move(c, v1, s0);
        c.budget -= 3;
        const bool again = c.r[v1].sd[0] > 0;
        li(c, s0, reg(c, s0) - 1u);
        if (again) {
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x0032E3DCu | kUnwind;
                return true;
            }
            continue;
        }
        break;
    }
    c.budget -= 2;
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 128);
}

// FUN_0032E6C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool op_vec4_at_offset_256_set_w_component_0032E6C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 16u); sp0 = reg(c, sp);
    ld128(align16(reg(c, a0) + 256u), c.r[v1]);
    st32(sp0, 0u);
    li(c, a1, sp0 + 12u);
    st32(sp0 + 4u, 0u);
    st32(sp0 + 8u, 0u);
    st128(align16(sp0), c.r[v1]);
    st32(reg(c, a1), c.f[12]);
    ld128(align16(sp0), c.r[v1]);
    st128(align16(reg(c, a0) + 256u), c.r[v1]);
    c.budget -= 12;
    RETURN_FRAME(16);
}

// FUN_0032EA20: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 319500, 32E520. Evidencia: traduccion. Confianza: baja.
bool random_parts_effect_init_child_and_scale_0032EA20(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    st64(sp0 + 32u, c.r[ra].d[0]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s1].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.budget -= 7;
    li(c, a0, 48u); CALL(fn::operator_new_00100590, 0x0032EA3Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (!t) {
            c.r[a0].d[0] = c.r[s0].d[0];
            c.budget -= 3;
            c.r[a1].d[0] = 0ull; CALL(fn::construct_00319500, 0x0032EA50u);
        }
    }
    st32(reg(c, s1) + efecto_partes_aleatorias::objeto_hijo, reg(c, s0));
    li(c, a1, ld32(reg(c, s1) + efecto_partes_aleatorias::objeto_hijo));
    c.budget -= 4;
    li(c, a0, reg(c, s1) + efecto_partes_aleatorias::nodo_escena); CALL(fn::set_or_release_member_308_0032E520, 0x0032EA60u);
    c.r[v1].sd[0] = sx(f32(1.0f));
    li(c, a0, reg(c, s1) + efecto_partes_aleatorias::escala);
    st32(sp0 + 48u, reg(c, v1));
    st32(sp0 + 52u, reg(c, v1));
    st32(sp0 + 56u, reg(c, v1));
    st32(sp0 + 60u, reg(c, v1));
    ld128(align16(sp0 + 48u), c.r[v1]);
    st128(align16(reg(c, s1) + efecto_partes_aleatorias::escala), c.r[v1]);
    st32(reg(c, s1) + 624u, 0u);
    li(c, v1, ld32(reg(c, s1) + efecto_partes_aleatorias::objeto_hijo));
    st32(reg(c, v1) + 32u, reg(c, a0));
    st32(reg(c, s1) + 676u, 0u);
    c.r[ra].d[0] = ld64(sp0 + 32u);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 17;
    RETURN_FRAME(64);
}

// ---- bloque 18 ---------------------------------------------------------------------------------------------------------

// FUN_0032F300: a0 apunta a una estructura con u16 en +4, +8, +10, puntero en +16. Si los bits (int16>>1 & 1) de +8 y +10
// son IGUALES, alterna el valor 2 de +10 y llama a libc_memcpy_00124C08(destino, origen, ancho(+4) << 4); en cualquier caso copia un Vec4
// desde a2 al destino calculado (+16 + (bit de +10) * ancho(+4) * 16 + a1 * 16). Evidencia: traduccion (mult de la unidad
// entera). Confianza: baja; el significado (doble buffer) es solo una lectura posible, no probada.
bool object_toggle_bit_and_copy_vec4(Cpu &c, std::uint32_t depth) {
    enter(c, 64, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    move(c, s2, a0);
    save(c, s0, 0);
    move(c, s1, a1);
    c.r[v1].d[0] = ld16(reg(c, a0) + 10u);
    c.r[a1].d[0] = ld16(reg(c, a0) + 8u);
    li(c, v1, u32(i32(reg(c, v1)) >> 1));
    li(c, a0, u32(i32(reg(c, a1)) >> 1));
    c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
    c.r[a0].d[0] = c.r[a0].d[0] & 1ull;
    c.budget -= 15;
    const bool same = c.r[a0].d[0] == c.r[v1].d[0];
    move(c, s0, a2);
    if (!same) {
        c.r[a0].d[0] = ld16(reg(c, s2) + 10u);
        c.budget -= 1;
    }
    {
        if (same) {
            c.r[v0].d[0] = ld16(reg(c, s2) + 10u);
            c.r[v0].d[0] = c.r[v0].d[0] ^ 2ull;
            st16(reg(c, s2) + 10u, u16(reg(c, v0)));
            c.r[v0].d[0] = ld16(reg(c, s2) + 10u);
            c.r[a2].d[0] = ld16(reg(c, s2) + 4u);
            li(c, a1, ld32(reg(c, s2) + 16u));
            li(c, v0, u32(i32(reg(c, v0)) >> 1));
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            mmi::mult(c, 0, c.r[v0].w[0], c.r[a2].w[0]);
            c.r[v1].d[0] = c.lo.d[0];
            c.r[v0].d[0] = ld16(reg(c, s2) + 8u);
            li(c, v1, reg(c, v1) << 4);
            li(c, a0, reg(c, a1) + reg(c, v1));
            li(c, v0, u32(i32(reg(c, v0)) >> 1));
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            mmi::mult(c, 1, c.r[v0].w[0], c.r[a2].w[0]);
            c.r[v0].d[0] = c.lo.d[1];
            li(c, v0, reg(c, v0) << 4);
            li(c, a2, reg(c, a2) << 4);
            c.budget -= 19;
            li(c, a1, reg(c, a1) + reg(c, v0));
            CALL(fn::libc_memcpy_00124C08, 0x0032F3BCu);
            c.budget -= 2;
            c.r[a0].d[0] = ld16(reg(c, s2) + 10u);
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x0032F340u | kUnwind;
                return true;
            }
        }
        c.r[v1].d[0] = ld16(reg(c, s2) + 4u);
        ld128(align16(reg(c, s0)), c.r[a2]);
        li(c, a0, u32(i32(reg(c, a0)) >> 1));
        c.r[a0].d[0] = c.r[a0].d[0] & 1ull;
        mmi::mult(c, 0, c.r[a0].w[0], c.r[v1].w[0]);
        c.r[a1].d[0] = c.lo.d[0];
        li(c, a0, ld32(reg(c, s2) + 16u));
        li(c, a1, reg(c, a1) << 4);
        li(c, v1, reg(c, s1) << 4);
        li(c, a0, reg(c, a0) + reg(c, a1));
        li(c, v1, reg(c, a0) + reg(c, v1));
        c.budget -= 12;
        st128(align16(reg(c, v1)), c.r[a2]);
    }
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 6;
    return leave(c, 64);
}

// FUN_003C37D0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool copy_assign_vec4_scalars_and_vec4_003C37D0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    ld128(align16(reg(c, a1)), c.r[a3]);
    c.f[2] = ld32(reg(c, a1) + 20u);
    li(c, a2, ld32(reg(c, a1) + 16u));
    c.f[1] = ld32(reg(c, a1) + 24u);
    c.f[0] = ld32(reg(c, a1) + 28u);
    ld128(align16(reg(c, a1) + 48u), c.r[v1]);
    c.r[v0].d[0] = c.r[a0].d[0];
    st128(align16(reg(c, a0)), c.r[a3]);
    st32(reg(c, a0) + 16u, reg(c, a2));
    st32(reg(c, a0) + 20u, c.f[2]);
    st32(reg(c, a0) + 24u, c.f[1]);
    st32(reg(c, a0) + 28u, c.f[0]);
    c.budget -= 14;
    { const std::uint32_t to = reg(c, ra); st128(align16(reg(c, a0) + 48u), c.r[v1]);  c.pc = to; return true; }
}

// FUN_003C3810: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool copy_construct_vec4_scalars_and_vtable_003C3810(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    ld128(align16(reg(c, a1)), c.r[a3]);
    c.r[v0].sd[0] = sx(0x004C0000u);
    li(c, a2, ld32(reg(c, a1) + 16u));
    li(c, v0, reg(c, v0) + 8336u);
    c.f[2] = ld32(reg(c, a1) + 20u);
    st32(reg(c, a0) + 32u, reg(c, v0));
    c.f[1] = ld32(reg(c, a1) + 24u);
    c.r[v1].sd[0] = sx(0x004C0000u);
    c.f[0] = ld32(reg(c, a1) + 28u);
    li(c, v1, reg(c, v1) - 10288u);
    c.r[v0].d[0] = c.r[a0].d[0];
    st128(align16(reg(c, a0)), c.r[a3]);
    st32(reg(c, a0) + 16u, reg(c, a2));
    st32(reg(c, a0) + 20u, c.f[2]);
    st32(reg(c, a0) + 24u, c.f[1]);
    st32(reg(c, a0) + 28u, c.f[0]);
    c.budget -= 18;
    { const std::uint32_t to = reg(c, ra); st32(reg(c, a0) + 32u, reg(c, v1));  c.pc = to; return true; }
}
