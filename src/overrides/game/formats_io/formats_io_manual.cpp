// Modulo formats_io: funciones a mano. Lo incluye overrides_manual.cpp; rango de direcciones y evidencia en config/modules.csv.

// ---- bloque 11 ---------------------------------------------------------------------------------------------------------

// ---- bloque 50 ---------------------------------------------------------------------------------------------------------


// ---- bloque 9 ----------------------------------------------------------------------------------------------------------

// ---- bloque 75 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// ---- bloque 58 ---------------------------------------------------------------------------------------------------------

// ---- bloque 79 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// ---- bloque 71 ---------------------------------------------------------------------------------------------------------

// ---- bloque 54 ---------------------------------------------------------------------------------------------------------

// ---- bloque 22 ---------------------------------------------------------------------------------------------------------

// ---- bloque 23 ---------------------------------------------------------------------------------------------------------

// ---- bloque 48 ---------------------------------------------------------------------------------------------------------

// ---- bloque 42 ---------------------------------------------------------------------------------------------------------

// ---- bloque 34 ---------------------------------------------------------------------------------------------------------

// ---- bloque 84 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// ---- bloque 6 ----------------------------------------------------------------------------------------------------------

// ---- bloque 87 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// ---- bloque 52 ---------------------------------------------------------------------------------------------------------

// ---- bloque 24 ---------------------------------------------------------------------------------------------------------

// ---- bloque 38 ---------------------------------------------------------------------------------------------------------

// ---- bloque 10 ---------------------------------------------------------------------------------------------------------


// ---- bloque 30 ---------------------------------------------------------------------------------------------------------

// FUN_00155110: si u8(a0+1680) != (a1 & 255) y a1 == 0: escribe en a0+1664 la Vec4 (0, 0, 0, 1.0), llama map_code_0034C0F0(u16(a0+1544)) (x),
// guarda x & 255 como u16 en sp+94 y llama file_table_binary_search_u16_key_0034B6C0(a0+916, sp+94) para *(a0+952) (si da 0 y *(a0+948) != 0, lo repite); si
// sigue en 0 llama file_table_binary_search_u16_key_0034B6C0(a0+916, gp-32588). Con y = ((x & 0xFFFF) >> 8) & 255 en sp+92: si y < 9 guarda en *(a0+956) el
// resultado de find_entry_0034B5A0(a0+916, sp+92); si no, con *(a0+948) != 0 y w = *(*(a0+948)+28) guarda en *(a0+956): 0 si w == 0, si no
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
        li(c, v0, f32(1.0f));
        st32(t + 64u, 0u);
        st32(t + 76u, reg(c, v0));
        st32(t + 68u, 0u);
        st32(t + 72u, 0u);
        ld128(align16(t + 64u), c.r[v0]);
        st128(align16(reg(c, s2) + 1664u), c.r[v0]);
        c.budget -= 9;
        c.r[a0].d[0] = ld16(reg(c, s2) + 1544u);
        CALL(fn::map_code_0034C0F0, 0x00155168u);
        c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
        li(c, a0, reg(c, s2) + 916u);
        c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
        li(c, a1, t + 94u);
        c.budget -= 6;
        st16(t + 94u, u16(reg(c, v0)));
        CALL(fn::file_table_binary_search_u16_key_0034B6C0, 0x00155180u);
        st32(reg(c, s2) + 952u, reg(c, v0));
        li(c, v1, ld32(reg(c, s2) + 952u));
        c.budget -= 4;
        if (c.r[v1].d[0] == 0ull) {
            li(c, a0, ld32(reg(c, s2) + 948u));
            c.budget -= 3;
            if (c.r[a0].d[0] != 0ull) {
                c.budget -= 2;
                li(c, a1, t + 94u);
                CALL(fn::file_table_binary_search_u16_key_0034B6C0, 0x001551A4u);
                st32(reg(c, s2) + 952u, reg(c, v0));
                c.budget -= 1;
            }
        }
        li(c, v1, ld32(reg(c, s2) + 952u));
        c.budget -= 3;
        if (c.r[v1].d[0] == 0ull) {
            li(c, a0, reg(c, s2) + 916u);
            c.budget -= 3;
            li(c, a1, reg(c, gp) - gp_::clave_cero_busqueda_archivos);
            CALL(fn::file_table_binary_search_u16_key_0034B6C0, 0x0015521Cu);
            c.budget -= 2;
            st32(reg(c, s2) + 952u, reg(c, v0));
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x001551B4u | kUnwind;
                return true;
            }
        }
        // 0x1551B4
        li(c, v1, u32(i32(c.r[s0].w[0]) >> 8));
        c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
        st16(t + 92u, u16(reg(c, v1)));
        c.r[a0].d[0] = ld16(t + 92u);
        c.r[v1].d[0] = c.r[a0].sd[0] < 9ll ? 1ull : 0ull;
        c.budget -= 7;
        if (c.r[v1].d[0] != 0ull) {
            li(c, a0, reg(c, s2) + 916u);
            c.budget -= 3;
            li(c, a1, t + 92u);
            CALL(fn::find_entry_0034B5A0, 0x00155230u);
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
    st8(reg(c, s2) + 1680u, u8(reg(c, s1)));
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 6;
    return leave(c, 96);
}

// FUN_00155250: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CF48, 11F118, 11F898, 11FCD0, 137CA0, 137DB0, 144E40, 1450F0, 145890, 14F060, 155710, 3189D0, 3225F0, 322CE0, 3239D0, 323E30, 323F00, 34B5A0. Evidencia: traduccion. Confianza: baja.
bool model_aim_bone_at_target_with_limits_00155250(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 688u); sp0 = reg(c, sp);
    st64(sp0 + 128u, c.r[ra].d[0]);
    st128(align16(sp0 + 112u), c.r[s6]);
    st128(align16(sp0 + 96u), c.r[s5]);
    st128(align16(sp0 + 80u), c.r[s4]);
    st128(align16(sp0 + 64u), c.r[s3]);
    st128(align16(sp0 + 48u), c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0 + 8u, c.f[22]);
    st32(sp0 + 4u, c.f[21]);
    st32(sp0, c.f[20]);
    c.r[a1].d[0] = ld16(reg(c, a0) + modelo_acoplado_base::indice_parte_giro);
    c.budget -= 16;
    c.r[s4].d[0] = c.r[a0].d[0]; CALL(fn::get_272_byte_element_at_868_0014F060, 0x00155290u);
    c.r[s2].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 224u); CALL(fn::mat4_set_identity_00322CE0, 0x0015529Cu);
    ld128(align16(reg(c, s2) + 64u), c.r[v0]);
    li(c, a0, sp0 + 224u);
    st128(align16(reg(c, a0)), c.r[v0]);
    ld128(align16(reg(c, s2) + 80u), c.r[v0]);
    st128(align16(reg(c, a0) + 16u), c.r[v0]);
    ld128(align16(reg(c, s2) + 96u), c.r[v0]);
    st128(align16(reg(c, a0) + 32u), c.r[v0]);
    ld128(align16(reg(c, s2) + 112u), c.r[v0]);
    c.budget -= 10;
    st128(align16(reg(c, a0) + 48u), c.r[v0]); CALL(fn::mat4_invert_rigid_003225F0, 0x001552C4u);
    c.r[s0].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 608u); CALL(fn::mat4_set_identity_00322CE0, 0x001552D0u);
    ld128(align16(reg(c, s0)), c.r[v0]);
    li(c, a2, sp0 + 608u);
    li(c, a0, sp0 + 512u);
    li(c, a1, reg(c, s4) + 1648u);
    st128(align16(reg(c, a2)), c.r[v0]);
    ld128(align16(reg(c, s0) + matriz_rigida::fila_segunda), c.r[v0]);
    st128(align16(reg(c, a2) + 16u), c.r[v0]);
    ld128(align16(reg(c, s0) + matriz_rigida::fila_tercera), c.r[v0]);
    st128(align16(reg(c, a2) + 32u), c.r[v0]);
    ld128(align16(reg(c, s0) + matriz_rigida::fila_traslacion), c.r[v0]);
    c.budget -= 12;
    st128(align16(reg(c, a2) + 48u), c.r[v0]); CALL(fn::vec4_transform_mat4_003239D0, 0x00155300u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, s6, sp0 + 596u);
    st32(sp0 + 604u, reg(c, v0));
    li(c, s1, sp0 + 600u);
    st32(sp0 + 492u, reg(c, v0));
    li(c, a0, sp0 + 496u);
    ld128(align16(sp0 + 512u), c.r[v0]);
    li(c, a1, sp0 + 480u);
    st32(sp0 + 592u, 0u);
    li(c, a2, sp0 + 608u);
    st32(reg(c, s6), 0u);
    st32(reg(c, s1), 0u);
    st32(sp0 + 480u, 0u);
    st32(sp0 + 484u, 0u);
    st32(sp0 + 488u, 0u);
    st128(align16(sp0 + 592u), c.r[v0]);
    ld128(align16(reg(c, s2) + 112u), c.r[v0]);
    c.budget -= 19;
    st128(align16(sp0 + 480u), c.r[v0]); CALL(fn::vec4_transform_mat4_003239D0, 0x0015534Cu);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.r[s5].d[0] = c.r[s6].d[0];
    c.f[21] = reg(c, v0);
    c.r[s0].d[0] = c.r[s1].d[0];
    st32(sp0 + 588u, reg(c, v0));
    c.f[2] = ld32(reg(c, s5));
    st32(sp0 + 572u, reg(c, v0));
    c.f[0] = ld32(reg(c, s0));
    ld128(align16(sp0 + 496u), c.r[v0]);
    c.f[4] = ld32(sp0 + 592u);
    st32(sp0 + 576u, 0u);
    li(c, a0, sp0 + 560u);
    st32(sp0 + 580u, 0u);
    st32(sp0 + 584u, 0u);
    st128(align16(sp0 + 576u), c.r[v0]);
    c.f[5] = ld32(sp0 + 576u);
    c.f[3] = ld32(sp0 + 580u);
    c.f[1] = ld32(sp0 + 584u);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 560u, c.f[4]);
    st32(sp0 + 564u, c.f[2]);
    c.budget -= 25;
    st32(sp0 + 568u, c.f[0]); CALL(fn::vec3_normalize_00323F00, 0x001553B0u);
    c.budget -= 2;
    li(c, a0, sp0 + 560u); CALL(fn::vec3_length_00323E30, 0x001553B8u);
    c.r[v0].sd[0] = sx(0x3A830000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4719ull;  // = 0.001f
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
    c.budget -= 7;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_001554A0; } }
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 208u, 0u);
    st32(sp0 + 220u, reg(c, v0));
    st32(sp0 + 212u, 0u);
    st32(sp0 + 216u, 0u);
    ld128(align16(sp0 + 208u), c.r[v0]);
    st128(align16(sp0 + 592u), c.r[v0]);
    c.budget -= 7;
L_001553F0:;
    c.f[1] = ld32(reg(c, s4) + modelo_acoplado_base::giro_hueso_x);
    c.f[0] = ld32(sp0 + 592u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, s4) + modelo_acoplado_base::giro_hueso_x, c.f[0]);
    c.f[0] = ld32(reg(c, s5));
    c.f[1] = ld32(reg(c, s4) + modelo_acoplado_base::giro_hueso_y);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, s4) + modelo_acoplado_base::giro_hueso_y, c.f[0]);
    c.f[0] = ld32(reg(c, s0));
    c.f[1] = ld32(reg(c, s4) + modelo_acoplado_base::giro_hueso_z);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, s4) + modelo_acoplado_base::giro_hueso_z, c.f[0]);
    c.r[v0].d[0] = ld16(reg(c, s4) + 920u);
    c.r[at].d[0] = c.r[v0].sd[0] < 3ll ? 1ull : 0ull;
    c.budget -= 16;
    { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_001555FC; } }
    c.f[1] = ld32(reg(c, s4) + modelo_acoplado_base::giro_hueso_x);
    c.r[v0].sd[0] = sx(0x3F860000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 2706ull;  // = 1.0471976f
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 8;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_001555E4; } }
    c.r[v0].sd[0] = sx(0xBF860000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 2706ull;  // = -1.0471976f
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 7;
    if (!(!(c.fcr31 & kFpuCondition))) {
        li(c, v0, 2u);
        li(c, a0, reg(c, s4) + modelo_acoplado_base::tabla_archivos);
        st16(sp0 + 684u, u16(reg(c, v0)));
        c.budget -= 5;
        li(c, a1, sp0 + 684u); CALL(fn::find_entry_0034B5A0, 0x00155480u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull; st32(reg(c, s4) + 956u, reg(c, v0));  if (t) { goto L_001555FC; } }
    }
    li(c, a0, reg(c, s4) + modelo_acoplado_base::tabla_archivos);
    li(c, a1, sp0 + 682u);
    c.budget -= 4;
    st16(sp0 + 682u, u16(0u)); CALL(fn::find_entry_0034B5A0, 0x00155498u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32(reg(c, s4) + 956u, reg(c, v0));  if (t) { goto L_001555FC; } }
L_001554A0:;
    c.f[12] = ld32(sp0 + 568u);
    c.r[v0].sd[0] = sx(0x3FC90000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 1.5707964f
    c.f[1] = reg(c, v0);
    c.f[0] = ld32(reg(c, gp) - 32580u);
    c.f[20] = ld32(sp0 + 560u);
    c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[12]);
    st32(reg(c, s6), c.f[0]);
    c.budget -= 10;
    st32(sp0 + 592u, c.f[1]); CALL(fn::libm_fabsf_0011CF48, 0x001554C8u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a0, reg(c, s4) + modelo_acoplado_base::giro_hueso_x);
    c.f[2] = reg(c, v0);
    c.f[1] = ld32(reg(c, s3));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]);
    c.r[v0].sd[0] = sx(0xBF860000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 2706ull;  // = -1.0471976f
    c.r[v0].sd[0] = sx(0x3EA00000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 55676ull;  // = 0.31415927f
    c.f[3] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
    c.f[2] = reg(c, v1);
    c.f[0] = reg(c, v0);
    c.f[2] = fp::ee::mul(c.fcr31, c.f[2], c.f[3]);
    c.f[20] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 16;
    st32(reg(c, s1), c.f[2]); CALL(fn::vec3_length_00323E30, 0x00155508u);
    c.f[22] = c.f[0];
    c.budget -= 3;
    li(c, a0, sp0 + 592u); CALL(fn::vec3_length_00323E30, 0x00155514u);
    c.budget -= 2;
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[22]); CALL(fn::convert_float_to_double_0011F118, 0x0015551Cu);
    c.r[a0].sd[0] = sx(0x40120000u);
    c.r[v1].d[0] = 0ull | 34816ull;
    c.r[a0].d[0] = c.r[a0].d[0] | 55676ull;  // = 2.2945242f
    c.r[v1].d[0] = c.r[v1].d[0] << 16;
    c.r[a1].d[0] = c.r[a0].d[0] << 32;
    c.r[a0].d[0] = c.r[v0].d[0];
    c.budget -= 8;
    c.r[a1].d[0] = c.r[v1].d[0] | c.r[a1].d[0]; CALL(fn::soft_float_double_divide_0011F898, 0x0015553Cu);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::math_convert_double_to_float_0011FCD0, 0x00155544u);
    c.f[21] = fp::ee::sub(c.fcr31, c.f[21], c.f[0]);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 476u, reg(c, v0));
    c.f[0] = ld32(sp0 + 592u);
    c.f[1] = ld32(reg(c, s4) + modelo_acoplado_base::giro_hueso_x);
    c.f[5] = ld32(reg(c, s0));
    c.f[4] = ld32(reg(c, s4) + modelo_acoplado_base::giro_hueso_z);
    c.f[3] = ld32(reg(c, s5));
    c.f[2] = ld32(reg(c, s4) + modelo_acoplado_base::giro_hueso_y);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    st32(sp0 + 472u, c.f[4]);
    st32(sp0 + 468u, c.f[2]);
    st32(sp0 + 464u, c.f[0]);
    ld128(align16(sp0 + 464u), c.r[v0]);
    st128(align16(sp0 + 592u), c.r[v0]);
    c.f[0] = ld32(sp0 + 592u);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[20]));
    c.budget -= 21;
    { const bool t = !(c.fcr31 & kFpuCondition); c.f[1] = ld32(sp0 + 592u);
        if (t) {
            c.budget -= 2;
            st32(sp0 + 592u, c.f[20]);
            YIELD_AT(0x001555ACu);
        } else {
            c.f[0] = c.f[20] ^ fp::kSign;
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 4;
            if (!(!(c.fcr31 & kFpuCondition))) {
                st32(sp0 + 592u, c.f[0]);
                c.budget -= 1;
            }
        }
    }
    c.f[1] = ld32(reg(c, s0));
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[20]));
    c.budget -= 4;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        { const bool t = 0ull == 0ull; st32(reg(c, s1), c.f[20]);  if (t) { YIELD_AT(0x001553F0u); goto L_001553F0; } }
    }
    c.f[0] = c.f[20] ^ fp::kSign;
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 4;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { YIELD_AT(0x001553F0u); goto L_001553F0; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32(reg(c, s1), c.f[0]);  if (t) { YIELD_AT(0x001553F0u); goto L_001553F0; } }
L_001555E4:;
    li(c, v0, 1u);
    li(c, a0, reg(c, s4) + modelo_acoplado_base::tabla_archivos);
    st16(sp0 + 686u, u16(reg(c, v0)));
    c.budget -= 5;
    li(c, a1, sp0 + 686u); CALL(fn::find_entry_0034B5A0, 0x001555F8u);
    st32(reg(c, s4) + 956u, reg(c, v0));
    c.budget -= 1;
L_001555FC:;
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a0, sp0 + 144u);
    st32(sp0 + 556u, reg(c, v0));
    st32(sp0 + 540u, reg(c, v0));
    st32(sp0 + 544u, 0u);
    st32(sp0 + 548u, 0u);
    st32(sp0 + 552u, 0u);
    st32(sp0 + 528u, 0u);
    st32(sp0 + 532u, 0u);
    c.budget -= 11;
    st32(sp0 + 536u, 0u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00155628u);
    li(c, a1, reg(c, s4) + modelo_acoplado_base::giro_hueso_x);
    c.budget -= 3;
    li(c, a0, sp0 + 144u); CALL(fn::mat4_pre_multiply_by_built_00155710, 0x00155634u);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 384u); CALL(fn::mat4_copy_00137CA0, 0x00155640u);
    li(c, a0, sp0 + 448u);
    c.budget -= 3;
    li(c, a1, sp0 + 384u); CALL(fn::math_matrix_to_quaternion_like_vec4_00145890, 0x0015564Cu);
    ld128(align16(sp0 + 448u), c.r[v0]);
    li(c, a0, sp0 + 368u);
    c.r[a1].d[0] = c.r[s2].d[0];
    c.budget -= 5;
    st128(align16(sp0 + 544u), c.r[v0]); CALL(fn::math_matrix_to_quaternion_like_vec4_00145890, 0x00155660u);
    ld128(align16(sp0 + 368u), c.r[v0]);
    c.f[12] = c.f[21];
    li(c, a0, sp0 + 288u);
    li(c, a1, sp0 + 544u);
    li(c, a2, sp0 + 528u);
    c.budget -= 7;
    st128(align16(sp0 + 528u), c.r[v0]); CALL(fn::quaternion_slerp_00144E40, 0x0015567Cu);
    li(c, a0, sp0 + 304u);
    c.budget -= 3;
    li(c, a1, sp0 + 288u); CALL(fn::mat4_from_quaternion_001450F0, 0x00155688u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00155690u);
    c.f[0] = ld32(sp0 + 304u);
    st32(reg(c, s2), c.f[0]);
    c.f[0] = ld32(sp0 + 320u);
    st32(reg(c, s2) + 16u, c.f[0]);
    c.f[0] = ld32(sp0 + 336u);
    st32(reg(c, s2) + 32u, c.f[0]);
    c.f[0] = ld32(sp0 + 308u);
    st32(reg(c, s2) + 4u, c.f[0]);
    c.f[0] = ld32(sp0 + 324u);
    st32(reg(c, s2) + 20u, c.f[0]);
    c.f[0] = ld32(sp0 + 340u);
    st32(reg(c, s2) + 36u, c.f[0]);
    c.f[0] = ld32(sp0 + 312u);
    st32(reg(c, s2) + 8u, c.f[0]);
    c.f[0] = ld32(sp0 + 328u);
    st32(reg(c, s2) + 24u, c.f[0]);
    c.f[0] = ld32(sp0 + 344u);
    st32(reg(c, s2) + 40u, c.f[0]);
    c.r[ra].d[0] = ld64(sp0 + 128u);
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
    c.budget -= 31;
    RETURN_FRAME(688);
}

// FUN_00155810: llama object_flush_flags_and_call_children_b_0032E370(a0+288) y mat4_set_identity_00322CE0(sp+64). Si u16(a0+1580) == 0xFFFF y p = *(a0+1576) != 0 copia 64 bytes
// de p a sp+64; si u16(a0+1580) != 0xFFFF copia 64 bytes de get_272_byte_element_at_868_0014F060(a0)+64 a sp+64; si p == 0 llama de nuevo mat4_set_identity_00322CE0(sp+64).
// Despues: con q = *(a0+952) != 0 llama *(*(*(q+4)+144)+16)(*(q+4), sp+64, a2) y node_tree_mark_dirty_bit_recursive_003189D0(*(*(a0+952)+4)); con r = *(a0+968) != 0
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
    CALL(fn::object_flush_flags_and_call_children_b_0032E370, 0x00155838u);
    c.budget -= 2;
    li(c, a0, t + 64u);
    CALL(fn::mat4_set_identity_00322CE0, 0x00155840u);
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
        CALL(fn::get_272_byte_element_at_868_0014F060, 0x00155900u);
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
            CALL(fn::mat4_set_identity_00322CE0, 0x0015592Cu);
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
        CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001558ACu);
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
bool model_attached_update_transforms_00155CF0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 240u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st64(sp0 + 48u, c.r[ra].d[0]);
    li(c, a1, sp0 + 224u);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    st32(sp0 + 76u, c.f[12]);
    st32(sp0 + 236u, reg(c, v0));
    st32(sp0 + 224u, 0u);
    st32(sp0 + 228u, 0u);
    c.budget -= 14;
    st32(sp0 + 232u, 0u); CALL(fn::model_instance_update_motion_matrices_0014F130, 0x00155D28u);
    c.r[s1].d[0] = c.r[v0].d[0] & 255ull;
    c.r[v0].d[0] = ld8(reg(c, s2) + 1568u);
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        li(c, s0, ld32(reg(c, s2) + modelo_acoplado_base::matriz_padre));
        c.budget -= 3;
        li(c, a0, sp0 + 160u); CALL(fn::mat4_set_identity_00322CE0, 0x00155DCCu);
        ld128(align16(reg(c, s0)), c.r[v1]);
        li(c, a2, sp0 + 160u);
        c.r[v0].sd[0] = sx(f32(1.0f));
        st32(sp0 + 112u, 0u);
        st32(sp0 + 116u, 0u);
        li(c, a0, sp0 + 80u);
        st32(sp0 + 124u, reg(c, v0));
        li(c, a1, sp0 + 224u);
        st32(sp0 + 120u, 0u);
        ld128(align16(sp0 + 112u), c.r[v0]);
        st128(align16(reg(c, a2)), c.r[v1]);
        ld128(align16(reg(c, s0) + 16u), c.r[v1]);
        st128(align16(reg(c, a2) + 16u), c.r[v1]);
        ld128(align16(reg(c, s0) + 32u), c.r[v1]);
        st128(align16(reg(c, a2) + 32u), c.r[v1]);
        ld128(align16(reg(c, s0) + 48u), c.r[v1]);
        st128(align16(reg(c, a2) + 48u), c.r[v1]);
        c.budget -= 19;
        st128(align16(sp0 + 208u), c.r[v0]); CALL(fn::vec4_transform_mat4_003239D0, 0x00155E18u);
        ld128(align16(sp0 + 80u), c.r[v0]);
        st128(align16(sp0 + 224u), c.r[v0]);
        li(c, v0, ld32(reg(c, s2) + modelo_acoplado_base::matriz_padre));
        c.f[0] = ld32(sp0 + 224u);
        c.f[1] = ld32(reg(c, v0) + 48u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        st32(reg(c, v0) + 48u, c.f[0]);
        li(c, v0, ld32(reg(c, s2) + modelo_acoplado_base::matriz_padre));
        c.f[0] = ld32(sp0 + 232u);
        c.f[1] = ld32(reg(c, v0) + 56u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        st32(reg(c, v0) + 56u, c.f[0]);
        c.r[a1].d[0] = ld16(reg(c, s2) + modelo_acoplado_base::indice_parte_principal);
        c.budget -= 15;
        c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::get_272_byte_element_at_868_0014F060, 0x00155E54u);
        ld128(align16(reg(c, v0) + 48u), c.r[v0]);
        c.f[1] = ld32(reg(c, gp) - 32604u);
        c.f[0] = ld32(reg(c, gp) - 32600u);
        c.r[a1].d[0] = ld16(reg(c, s2) + modelo_acoplado_base::indice_parte_principal);
        li(c, v1, sp0 + 152u);
        c.r[a0].d[0] = c.r[s2].d[0];
        st128(align16(sp0 + 144u), c.r[v0]);
        st32(sp0 + 144u, c.f[1]);
        c.budget -= 10;
        st32(reg(c, v1), c.f[0]); CALL(fn::get_272_byte_element_at_868_0014F060, 0x00155E7Cu);
        c.r[s0].d[0] = c.r[v0].d[0];
        c.budget -= 3;
        c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00155E88u);
        ld128(align16(sp0 + 144u), c.r[v0]);
        c.budget -= 3;
        st128(align16(reg(c, s0) + 48u), c.r[v0]);
        YIELD_AT(0x00155D8Cu);
    } else {
        c.r[v0].d[0] = ld8(reg(c, s2) + 1569u);
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            c.r[a1].d[0] = ld16(reg(c, s2) + modelo_acoplado_base::indice_parte_principal);
            c.budget -= 3;
            c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::get_272_byte_element_at_868_0014F060, 0x00155D50u);
            ld128(align16(reg(c, v0) + 48u), c.r[v0]);
            c.f[1] = ld32(reg(c, gp) - 32596u);
            c.f[0] = ld32(reg(c, gp) - 32592u);
            c.r[a1].d[0] = ld16(reg(c, s2) + modelo_acoplado_base::indice_parte_principal);
            li(c, v1, sp0 + 136u);
            c.r[a0].d[0] = c.r[s2].d[0];
            st128(align16(sp0 + 128u), c.r[v0]);
            st32(sp0 + 128u, c.f[1]);
            c.budget -= 10;
            st32(reg(c, v1), c.f[0]); CALL(fn::get_272_byte_element_at_868_0014F060, 0x00155D78u);
            c.r[s0].d[0] = c.r[v0].d[0];
            c.budget -= 3;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00155D84u);
            ld128(align16(sp0 + 128u), c.r[v0]);
            st128(align16(reg(c, s0) + 48u), c.r[v0]);
            c.budget -= 2;
        }
    }
    c.r[v0].d[0] = ld8(reg(c, s2) + 888u);
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v1, ld32(reg(c, s2) + modelo_acoplado_base::matriz_padre));
        li(c, a0, reg(c, s2) + modelo_acoplado_base::matriz_mundo);
        ld128(align16(reg(c, v1)), c.r[v0]);
        st128(align16(reg(c, s2) + modelo_acoplado_base::matriz_mundo), c.r[v0]);
        ld128(align16(reg(c, v1) + 16u), c.r[v0]);
        st128(align16(reg(c, s2) + modelo_acoplado_base::matriz_mundo + 16u), c.r[v0]);
        ld128(align16(reg(c, v1) + 32u), c.r[v0]);
        st128(align16(reg(c, s2) + modelo_acoplado_base::matriz_mundo + 32u), c.r[v0]);
        ld128(align16(reg(c, v1) + 48u), c.r[v0]);
        c.budget -= 11;
        st128(align16(reg(c, s2) + modelo_acoplado_base::matriz_mundo + 48u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00155EC0u);
        c.budget -= 2;
        li(c, a0, ld32(reg(c, s2) + modelo_acoplado_base::modelo_adjunto_secundario));
        YIELD_AT(0x00155D9Cu);
    } else {
        li(c, a0, ld32(reg(c, s2) + modelo_acoplado_base::modelo_adjunto_secundario));
        c.budget -= 1;
    }
    c.budget -= 2;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        c.f[12] = ld32(sp0 + 76u); CALL(fn::parts_wrap_entry_floats_by_180_00263410, 0x00155DACu);
    }
    c.r[v0].d[0] = ld8(reg(c, s2) + 1680u);
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = c.r[s2].d[0];
        c.budget -= 3;
        li(c, a1, sp0 + 76u); CALL(fn::model_aim_bone_at_target_with_limits_00155250, 0x00155ED4u);
        c.budget -= 2;
        YIELD_AT(0x00155DB8u);
    }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s1].d[0];
    c.r[ra].d[0] = ld64(sp0 + 48u);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(240);
}

// FUN_00155F30: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14F060, 1523F0, 318610, 34B5A0, 34B6C0, 34C0F0. Evidencia: traduccion. Confianza: baja.
bool model_start_motion_with_blend_tracks_00155F30(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 144u); sp0 = reg(c, sp);
    c.r[v0].d[0] = 0ull;
    st64(sp0 + 80u, c.r[ra].d[0]);
    st128(align16(sp0 + 64u), c.r[s3]);
    st128(align16(sp0 + 48u), c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 32u), c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 16u), c.r[s0]);
    c.r[s1].d[0] = c.r[a2].d[0];
    st32(sp0 + 8u, c.f[22]);
    st32(sp0 + 4u, c.f[21]);
    st32(sp0, c.f[20]);
    c.r[a3].d[0] = ld16(reg(c, a0) + 1540u);
    c.f[22] = c.f[12];
    c.r[at].d[0] = 0ll < c.r[a3].sd[0] ? 1ull : 0ull;
    c.budget -= 18;
    { const bool t = c.r[at].d[0] == 0ull; c.r[a0].d[0] = c.r[a3].d[0];
        if (!t) {
            li(c, a2, ld32(reg(c, s3) + modelo_con_mezcla::lista_codigos_mezcla));
            c.r[a1].d[0] = c.r[s2].d[0] & 65535ull;
            c.budget -= 2;
            { bool again;
            do {
                c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
                li(c, v1, reg(c, a0) + reg(c, v1));
                li(c, v1, u32(sx(reg(c, v1)) >> 1));
                c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                li(c, v1, reg(c, a0) << 1);
                li(c, v1, reg(c, a2) + reg(c, v1));
                c.r[v1].d[0] = ld16(reg(c, v1));
                c.r[at].d[0] = c.r[v1].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
                c.budget -= 10;
                if (c.r[at].d[0] != 0ull) {
                    li(c, v0, reg(c, a0) + 1u);
                    c.budget -= 3;
                    { const bool t = 0ull == 0ull; c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;  if (t) { goto L_00155FC0; } }
                }
                c.r[a3].d[0] = c.r[a0].d[0];
                c.budget -= 2;
L_00155FC0:;
                c.r[a0].d[0] = c.r[a3].d[0] & 65535ull;
                c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[v1].d[0] = c.r[v1].sd[0] < c.r[a0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull;
                if (again) { YIELD_AT(0x00155F80u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    li(c, v1, ld32(reg(c, s3) + modelo_con_mezcla::lista_codigos_mezcla));
    c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[a1].d[0] = c.r[s2].d[0] & 65535ull;
    li(c, a0, reg(c, a0) << 1);
    li(c, v1, reg(c, v1) + reg(c, a0));
    c.r[v1].d[0] = ld16(reg(c, v1));
    c.budget -= 8;
    if (c.r[a1].d[0] == c.r[v1].d[0]) {
        c.budget -= 2;
        c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
    } else {
        c.r[v0].d[0] = 0ull;
        c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
        c.budget -= 2;
    }
    c.r[v0].d[0] = ld8(reg(c, s3) + 1572u);
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = c.r[s3].d[0];
        c.budget -= 3;
        li(c, a1, 1u); CALL(fn::get_272_byte_element_at_868_0014F060, 0x0015611Cu);
        c.f[21] = ld32(reg(c, v0) + 116u);
        li(c, a1, ld32(reg(c, s3) + modelo_con_mezcla::matriz_padre));
        c.r[v1].d[0] = c.r[s0].d[0] & 65535ull;
        li(c, a0, sp0 + 112u);
        li(c, v1, reg(c, v1) << 6);
        c.f[12] = 0u;
        li(c, v0, ld32(reg(c, s3) + modelo_con_mezcla::tabla_entradas_mezcla));
        c.f[20] = ld32(reg(c, a1) + 52u);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, ld32(reg(c, v0) + 52u));
        c.budget -= 12;
        li(c, a1, reg(c, v0) + 16u); CALL(fn::vec4_from_object_4_or_origin_00318610, 0x0015614Cu);
        li(c, v0, ld32(reg(c, s3) + modelo_con_mezcla::matriz_padre));
        li(c, v1, sp0 + 112u);
        c.f[1] = ld32(reg(c, v1) + 4u);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[21], c.f[20]);
        c.f[0] = ld32(reg(c, v0) + 52u);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 9;
        st32(reg(c, v0) + 52u, c.f[0]);
        YIELD_AT(0x0015601Cu);
    } else {
        li(c, v0, 1u);
        st8(reg(c, s3) + 1572u, u8(reg(c, v0)));
        c.budget -= 2;
    }
    li(c, v0, ld32(reg(c, s3) + modelo_con_mezcla::tabla_entradas_mezcla));
    c.r[v1].d[0] = c.r[s0].d[0] & 65535ull;
    li(c, v1, reg(c, v1) << 6);
    c.r[a2].d[0] = c.r[s1].d[0];
    c.f[12] = c.f[22];
    li(c, a0, reg(c, s3) + modelo_con_mezcla::pistas_mezcla);
    c.budget -= 8;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::motion_play_with_crossfade_001523F0, 0x0015603Cu);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 96u, 0u);
    st32(sp0 + 108u, reg(c, v0));
    st32(sp0 + 100u, 0u);
    st32(sp0 + 104u, 0u);
    ld128(align16(sp0 + 96u), c.r[v0]);
    st128(align16(reg(c, s3) + 848u), c.r[v0]);
    st16(reg(c, s3) + modelo_con_mezcla::indice_movimiento, u16(reg(c, s0)));
    st16(reg(c, s3) + modelo_con_mezcla::codigo_movimiento, u16(reg(c, s2)));
    c.budget -= 11;
    c.r[a0].d[0] = ld16(reg(c, s3) + modelo_con_mezcla::codigo_movimiento); CALL(fn::map_code_0034C0F0, 0x00156068u);
    c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, a0, reg(c, s3) + modelo_con_mezcla::tabla_movimientos);
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    li(c, a1, sp0 + 142u);
    c.budget -= 6;
    st16(sp0 + 142u, u16(reg(c, v0))); CALL(fn::file_table_binary_search_u16_key_0034B6C0, 0x00156080u);
    st32(reg(c, s3) + modelo_con_mezcla::entrada_movimiento, reg(c, v0));
    li(c, v1, ld32(reg(c, s3) + modelo_con_mezcla::entrada_movimiento));
    c.budget -= 4;
    if (c.r[v1].d[0] == 0ull) {
        li(c, a0, ld32(reg(c, s3) + 948u));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            li(c, a1, sp0 + 142u); CALL(fn::file_table_binary_search_u16_key_0034B6C0, 0x001560A4u);
            st32(reg(c, s3) + modelo_con_mezcla::entrada_movimiento, reg(c, v0));
            c.budget -= 1;
        }
    }
    li(c, v1, ld32(reg(c, s3) + modelo_con_mezcla::entrada_movimiento));
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        li(c, a0, reg(c, s3) + modelo_con_mezcla::tabla_movimientos);
        c.budget -= 3;
        li(c, a1, reg(c, gp) - gp_::clave_cero_busqueda_archivos); CALL(fn::file_table_binary_search_u16_key_0034B6C0, 0x0015617Cu);
        c.budget -= 2;
        st32(reg(c, s3) + modelo_con_mezcla::entrada_movimiento, reg(c, v0));
        YIELD_AT(0x001560B4u);
    }
    li(c, v1, u32(sx(reg(c, s0)) >> 8));
    c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    st16(sp0 + 140u, u16(reg(c, v1)));
    c.r[a0].d[0] = ld16(sp0 + 140u);
    c.r[v1].d[0] = c.r[a0].sd[0] < 9ll ? 1ull : 0ull;
    c.budget -= 7;
    if (c.r[v1].d[0] != 0ull) {
        li(c, a0, reg(c, s3) + modelo_con_mezcla::tabla_movimientos);
        c.budget -= 3;
        li(c, a1, sp0 + 140u); CALL(fn::find_entry_0034B5A0, 0x00156190u);
        c.budget -= 2;
        st32(reg(c, s3) + modelo_con_mezcla::datos_movimiento, reg(c, v0));
        YIELD_AT(0x00156108u);
    } else {
        li(c, v1, ld32(reg(c, s3) + 948u));
        c.budget -= 3;
        if (c.r[v1].d[0] == 0ull) {
            c.r[ra].d[0] = ld64(sp0 + 80u);
            c.budget -= 1;
            c.f[22] = ld32(sp0 + 8u);
            ld128(align16(sp0 + 64u), c.r[s3]);
            c.f[21] = ld32(sp0 + 4u);
            ld128(align16(sp0 + 48u), c.r[s2]);
            c.f[20] = ld32(sp0);
            ld128(align16(sp0 + 32u), c.r[s1]);
            ld128(align16(sp0 + 16u), c.r[s0]);
            c.budget -= 9;
            RETURN_FRAME(144);
        }
        li(c, v1, ld32(reg(c, v1) + 28u));
        li(c, a0, reg(c, a0) - 9u);
        c.budget -= 4;
        { const bool t = c.r[v1].d[0] == 0ull; c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
            if (!t) {
                li(c, v1, ld32(reg(c, v1) + 12u));
                c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
                li(c, a0, reg(c, a0) << 6);
                c.budget -= 5;
                li(c, v1, reg(c, v1) + reg(c, a0));
            } else {
                c.r[v1].d[0] = 0ull;
                c.budget -= 1;
            }
        }
        st32(reg(c, s3) + modelo_con_mezcla::datos_movimiento, reg(c, v1));
        c.budget -= 1;
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 80u);
    c.f[22] = ld32(sp0 + 8u);
    ld128(align16(sp0 + 64u), c.r[s3]);
    c.f[21] = ld32(sp0 + 4u);
    ld128(align16(sp0 + 48u), c.r[s2]);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 9;
    RETURN_FRAME(144);
}

// FUN_001561C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1523F0, 34B5A0, 34B6C0, 34C0F0. Evidencia: traduccion. Confianza: baja.
bool model_set_motion_code_with_blend_tracks_001561C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    c.r[v0].d[0] = 0ull;
    st64(sp0 + 48u, c.r[ra].d[0]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    c.r[t0].d[0] = ld16(reg(c, a0) + 1540u);
    c.r[at].d[0] = 0ll < c.r[t0].sd[0] ? 1ull : 0ull;
    c.budget -= 12;
    { const bool t = c.r[at].d[0] == 0ull; c.r[a0].d[0] = c.r[t0].d[0];
        if (!t) {
            li(c, a3, ld32(reg(c, s2) + modelo_seleccion_mezcla::lista_codigos_mezcla));
            c.r[a1].d[0] = c.r[s1].d[0] & 65535ull;
            c.budget -= 2;
            { bool again;
            do {
                c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
                li(c, v1, reg(c, a0) + reg(c, v1));
                li(c, v1, u32(sx(reg(c, v1)) >> 1));
                c.r[a0].d[0] = c.r[v1].d[0] & 65535ull;
                li(c, v1, reg(c, a0) << 1);
                li(c, v1, reg(c, a3) + reg(c, v1));
                c.r[v1].d[0] = ld16(reg(c, v1));
                c.r[at].d[0] = c.r[v1].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
                c.budget -= 10;
                if (c.r[at].d[0] != 0ull) {
                    li(c, v0, reg(c, a0) + 1u);
                    c.budget -= 3;
                    { const bool t = 0ull == 0ull; c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;  if (t) { goto L_00156238; } }
                }
                c.r[t0].d[0] = c.r[a0].d[0];
                c.budget -= 2;
L_00156238:;
                c.r[a0].d[0] = c.r[t0].d[0] & 65535ull;
                c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[v1].d[0] = c.r[v1].sd[0] < c.r[a0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull;
                if (again) { YIELD_AT(0x001561F8u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    li(c, v1, ld32(reg(c, s2) + modelo_seleccion_mezcla::lista_codigos_mezcla));
    c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[a1].d[0] = c.r[s1].d[0] & 65535ull;
    li(c, a0, reg(c, a0) << 1);
    li(c, v1, reg(c, v1) + reg(c, a0));
    c.r[v1].d[0] = ld16(reg(c, v1));
    c.budget -= 8;
    if (c.r[a1].d[0] == c.r[v1].d[0]) {
        c.budget -= 2;
        c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
    } else {
        c.r[v0].d[0] = 0ull;
        c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
        c.budget -= 2;
    }
    li(c, a0, reg(c, s2) + modelo_seleccion_mezcla::pistas_mezcla);
    li(c, v0, ld32(reg(c, s2) + modelo_seleccion_mezcla::tabla_entradas_mezcla));
    li(c, v1, reg(c, s0) << 6);
    c.budget -= 5;
    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::motion_play_with_crossfade_001523F0, 0x00156294u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 64u, 0u);
    st32(sp0 + 76u, reg(c, v0));
    st32(sp0 + 68u, 0u);
    st32(sp0 + 72u, 0u);
    ld128(align16(sp0 + 64u), c.r[v0]);
    st128(align16(reg(c, s2) + 848u), c.r[v0]);
    st16(reg(c, s2) + modelo_seleccion_mezcla::indice_entrada_mezcla, u16(reg(c, s0)));
    st16(reg(c, s2) + modelo_seleccion_mezcla::codigo_movimiento, u16(reg(c, s1)));
    c.budget -= 11;
    c.r[a0].d[0] = ld16(reg(c, s2) + modelo_seleccion_mezcla::codigo_movimiento); CALL(fn::map_code_0034C0F0, 0x001562C0u);
    c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, a0, reg(c, s2) + modelo_seleccion_mezcla::tabla_movimientos);
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    li(c, a1, sp0 + 94u);
    c.budget -= 6;
    st16(sp0 + 94u, u16(reg(c, v0))); CALL(fn::file_table_binary_search_u16_key_0034B6C0, 0x001562D8u);
    st32(reg(c, s2) + modelo_seleccion_mezcla::entrada_movimiento, reg(c, v0));
    li(c, v1, ld32(reg(c, s2) + modelo_seleccion_mezcla::entrada_movimiento));
    c.budget -= 4;
    if (c.r[v1].d[0] == 0ull) {
        li(c, a0, ld32(reg(c, s2) + 948u));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            li(c, a1, sp0 + 94u); CALL(fn::file_table_binary_search_u16_key_0034B6C0, 0x001562FCu);
            st32(reg(c, s2) + modelo_seleccion_mezcla::entrada_movimiento, reg(c, v0));
            c.budget -= 1;
        }
    }
    li(c, v1, ld32(reg(c, s2) + modelo_seleccion_mezcla::entrada_movimiento));
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        li(c, a0, reg(c, s2) + modelo_seleccion_mezcla::tabla_movimientos);
        c.budget -= 3;
        li(c, a1, reg(c, gp) - gp_::clave_cero_busqueda_archivos); CALL(fn::file_table_binary_search_u16_key_0034B6C0, 0x00156374u);
        c.budget -= 2;
        st32(reg(c, s2) + modelo_seleccion_mezcla::entrada_movimiento, reg(c, v0));
        YIELD_AT(0x0015630Cu);
    }
    li(c, v1, u32(sx(reg(c, s0)) >> 8));
    c.r[v1].d[0] = c.r[v1].d[0] & 255ull;
    st16(sp0 + 92u, u16(reg(c, v1)));
    c.r[a0].d[0] = ld16(sp0 + 92u);
    c.r[v1].d[0] = c.r[a0].sd[0] < 9ll ? 1ull : 0ull;
    c.budget -= 7;
    if (c.r[v1].d[0] != 0ull) {
        li(c, a0, reg(c, s2) + modelo_seleccion_mezcla::tabla_movimientos);
        c.budget -= 3;
        li(c, a1, sp0 + 92u); CALL(fn::find_entry_0034B5A0, 0x00156388u);
        c.budget -= 2;
        st32(reg(c, s2) + modelo_seleccion_mezcla::datos_movimiento, reg(c, v0));
        YIELD_AT(0x00156360u);
    } else {
        li(c, v1, ld32(reg(c, s2) + 948u));
        c.budget -= 3;
        if (c.r[v1].d[0] == 0ull) {
            c.r[ra].d[0] = ld64(sp0 + 48u);
            c.budget -= 1;
            ld128(align16(sp0 + 32u), c.r[s2]);
            ld128(align16(sp0 + 16u), c.r[s1]);
            ld128(align16(sp0), c.r[s0]);
            c.budget -= 5;
            RETURN_FRAME(96);
        }
        li(c, v1, ld32(reg(c, v1) + 28u));
        li(c, a0, reg(c, a0) - 9u);
        c.budget -= 4;
        { const bool t = c.r[v1].d[0] == 0ull; c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
            if (!t) {
                li(c, v1, ld32(reg(c, v1) + 12u));
                c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
                li(c, a0, reg(c, a0) << 6);
                c.budget -= 5;
                li(c, v1, reg(c, v1) + reg(c, a0));
            } else {
                c.r[v1].d[0] = 0ull;
                c.budget -= 1;
            }
        }
        st32(reg(c, s2) + modelo_seleccion_mezcla::datos_movimiento, reg(c, v1));
        c.budget -= 1;
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 48u);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 5;
    RETURN_FRAME(96);
}

// FUN_001564D0: guarda el float +12 de a1 en la pila y llama a model_parts_apply_alpha_value_001502A0(a0, &float); copia *a1 a +512 de a0 y llama a
// entries_apply_float_0034B4E0(a0 + 916, a1) y, si +948 no es 0, a entries_apply_float_0034B4E0(*(a0 + 948), a1). Confianza: baja.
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
    CALL(fn::model_parts_apply_alpha_value_001502A0, 0x001564F8u);
    ld128(align16(reg(c, s0)), c.r[v0]);
    li(c, a0, reg(c, s1) + 916u);
    move(c, a1, s0);
    c.budget -= 5;
    st128(align16(reg(c, s1) + 512u), c.r[v0]);
    CALL(fn::entries_apply_float_0034B4E0, 0x0015650Cu);
    li(c, a0, ld32(reg(c, s1) + 948u));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        move(c, a1, s0);
        CALL(fn::entries_apply_float_0034B4E0, 0x00156520u);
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
    CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00156574u);
    restore_ra(c, 0);
    c.budget -= 3;
    return leave(c, 16);
}

// FUN_00157730: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100270, 100480, 137320, 137920, 1D86A0, 1D8740; 12 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool model_start_character_file_loads_00157730(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
    st64(sp0 + 80u, c.r[ra].d[0]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a2].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    st16(reg(c, a0) + modelo_de_personaje::numero_modelo, u16(reg(c, a1)));
    c.r[a0].d[0] = ld16(reg(c, a0) + modelo_de_personaje::numero_modelo);
    c.r[v0].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
    c.budget -= 14;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = 0ull;
        if (t) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull;
            YIELD_AT(0x00157780u);
        } else {
            c.r[at].d[0] = c.r[a0].sd[0] < 38ll ? 1ull : 0ull;
            c.budget -= 3;
            if (c.r[at].d[0] != 0ull) {
                c.budget -= 2;
                c.r[v0].d[0] = 1ull;
            } else {
                c.r[v0].d[0] = 2ull;
                c.budget -= 1;
            }
        }
    }
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, a2, 2u);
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
        li(c, v1, ld32(reg(c, s4) + 892u));
        li(c, v0, 3u);
        c.budget -= 4;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            c.budget -= 2;
            if (c.r[v1].d[0] != c.r[a2].d[0]) {
                li(c, v0, 1u);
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
        c.r[v0].d[0] = 0ull;
        YIELD_AT(0x0015787Cu);
    } else {
        c.r[at].d[0] = c.r[a0].sd[0] < 38ll ? 1ull : 0ull;
        c.budget -= 3;
        if (c.r[at].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 1ull;
        } else {
            c.r[v0].d[0] = 2ull;
            c.budget -= 1;
        }
    }
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, v0, 2u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00157A50; } }
    c.r[a1].d[0] = c.r[a0].d[0] & 65535ull;
    c.r[v1].sd[0] = sx(0x00460000u);
    li(c, v1, reg(c, v1) - 16880u);
    li(c, a0, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) + reg(c, a0));
    li(c, v0, ld32(reg(c, s4) + 892u));
    c.budget -= 8;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s2, ld32(reg(c, v1)));
        if (!t) {
            li(c, v0, 7003u);
            c.budget -= 3;
            if (c.r[s2].d[0] == c.r[v0].d[0]) {
                li(c, s2, 7079u);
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
    c.r[a1].d[0] = c.r[s2].d[0];
    st32(reg(c, s4) + modelo_de_personaje::destino_carga_primera, reg(c, v0));
    li(c, t9, ld32(reg(c, s4) + modelo_de_personaje::metodos_carga_primera));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 7;
    li(c, a0, reg(c, s4) + modelo_de_personaje::peticion_carga_primera); VCALL(0x001578E8u);
    c.budget -= 2;
    CALL(fn::maybe_task_get_current_global_pointer_00137920, 0x001578F0u);
    li(c, a0, ld32(reg(c, v0) + 8u));
    c.budget -= 3;
    li(c, a1, reg(c, s4) + modelo_de_personaje::tarea_carga_primera); CALL(fn::task_add_child_00137320, 0x001578FCu);
    li(c, t9, ld32(reg(c, s4) + modelo_de_personaje::metodos_carga_primera));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 4;
    li(c, a0, reg(c, s4) + modelo_de_personaje::peticion_carga_primera); VCALL(0x0015790Cu);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::memory_alloc_from_global_heap_00100270, 0x00157914u);
    li(c, a2, ld32(reg(c, s4) + modelo_de_personaje::destino_carga_primera));
    li(c, a1, 1u);
    li(c, v1, reg(c, s4) + 904u);
    st32(reg(c, a2), reg(c, v0));
    st8(reg(c, s4) + modelo_de_personaje::carga_primera_marca, u8(0u));
    st8(reg(c, s4) + modelo_de_personaje::carga_primera_activa, u8(reg(c, a1)));
    li(c, a1, ld32(reg(c, s0)));
    st32(reg(c, s4) + modelo_de_personaje::destino_carga_segunda, reg(c, v1));
    li(c, t9, ld32(reg(c, s4) + modelo_de_personaje::metodos_carga_segunda));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 12;
    li(c, a0, reg(c, s4) + modelo_de_personaje::peticion_carga_segunda); VCALL(0x00157944u);
    c.budget -= 2;
    CALL(fn::maybe_task_get_current_global_pointer_00137920, 0x0015794Cu);
    li(c, a0, ld32(reg(c, v0) + 8u));
    c.budget -= 3;
    li(c, a1, reg(c, s4) + modelo_de_personaje::tarea_carga_segunda); CALL(fn::task_add_child_00137320, 0x00157958u);
    li(c, t9, ld32(reg(c, s4) + modelo_de_personaje::metodos_carga_segunda));
    li(c, t9, ld32(reg(c, t9) + 32u));
    c.budget -= 4;
    li(c, a0, reg(c, s4) + modelo_de_personaje::peticion_carga_segunda); VCALL(0x00157968u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::operator_new_array_00100480, 0x00157970u);
    li(c, a0, ld32(reg(c, s4) + modelo_de_personaje::destino_carga_segunda));
    li(c, v1, 1u);
    st32(reg(c, a0), reg(c, v0));
    st8(reg(c, s4) + modelo_de_personaje::carga_segunda_marca, u8(0u));
    st8(reg(c, s4) + modelo_de_personaje::carga_segunda_activa, u8(reg(c, v1)));
    li(c, a1, ld32(reg(c, s0) + 4u));
    c.budget -= 8;
    if (c.r[a1].d[0] != 0ull) {
        li(c, v0, reg(c, s4) + 928u);
        st32(reg(c, s4) + modelo_de_personaje::destino_carga_tercera, reg(c, v0));
        li(c, t9, ld32(reg(c, s4) + modelo_de_personaje::metodos_carga_tercera));
        li(c, t9, ld32(reg(c, t9) + 12u));
        c.budget -= 6;
        li(c, a0, reg(c, s4) + modelo_de_personaje::peticion_carga_tercera); VCALL(0x00157AECu);
        c.budget -= 2;
        CALL(fn::maybe_task_get_current_global_pointer_00137920, 0x00157AF4u);
        li(c, a0, ld32(reg(c, v0) + 8u));
        c.budget -= 3;
        li(c, a1, reg(c, s4) + modelo_de_personaje::tarea_carga_tercera); CALL(fn::task_add_child_00137320, 0x00157B00u);
        li(c, t9, ld32(reg(c, s4) + modelo_de_personaje::metodos_carga_tercera));
        li(c, t9, ld32(reg(c, t9) + 32u));
        c.budget -= 4;
        li(c, a0, reg(c, s4) + modelo_de_personaje::peticion_carga_tercera); VCALL(0x00157B10u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::memory_alloc_from_global_heap_00100270, 0x00157B18u);
        li(c, a0, ld32(reg(c, s4) + modelo_de_personaje::destino_carga_tercera));
        li(c, v1, 1u);
        st32(reg(c, a0), reg(c, v0));
        st8(reg(c, s4) + modelo_de_personaje::carga_tercera_marca, u8(0u));
        c.budget -= 6;
        st8(reg(c, s4) + modelo_de_personaje::carga_tercera_activa, u8(reg(c, v1)));
        YIELD_AT(0x00157990u);
    }
    li(c, a1, ld32(reg(c, s0) + 8u));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, v0, reg(c, s4) + 932u);
        st32(reg(c, s4) + modelo_de_personaje::destino_carga_cuarta, reg(c, v0));
        li(c, t9, ld32(reg(c, s4) + modelo_de_personaje::metodos_carga_cuarta));
        li(c, t9, ld32(reg(c, t9) + 12u));
        c.budget -= 6;
        li(c, a0, reg(c, s4) + modelo_de_personaje::peticion_carga_cuarta); VCALL(0x00157B48u);
        c.budget -= 2;
        CALL(fn::maybe_task_get_current_global_pointer_00137920, 0x00157B50u);
        li(c, a0, ld32(reg(c, v0) + 8u));
        c.budget -= 3;
        li(c, a1, reg(c, s4) + modelo_de_personaje::tarea_carga_cuarta); CALL(fn::task_add_child_00137320, 0x00157B5Cu);
        li(c, t9, ld32(reg(c, s4) + modelo_de_personaje::metodos_carga_cuarta));
        li(c, t9, ld32(reg(c, t9) + 32u));
        c.budget -= 4;
        li(c, a0, reg(c, s4) + modelo_de_personaje::peticion_carga_cuarta); VCALL(0x00157B6Cu);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::operator_new_array_00100480, 0x00157B74u);
        li(c, a0, ld32(reg(c, s4) + modelo_de_personaje::destino_carga_cuarta));
        li(c, v1, 1u);
        st32(reg(c, a0), reg(c, v0));
        st8(reg(c, s4) + modelo_de_personaje::carga_cuarta_marca, u8(0u));
        c.budget -= 6;
        st8(reg(c, s4) + modelo_de_personaje::carga_cuarta_activa, u8(reg(c, v1)));
        YIELD_AT(0x0015799Cu);
    }
    c.budget -= 2;
    if (c.r[s1].d[0] != 0ull) {
        c.budget -= 2;
        if (c.r[s3].d[0] != 0ull) {
            li(c, a1, ld32(reg(c, s1)));
            li(c, v0, reg(c, s4) + modelo_de_personaje::datos_carga_quinta);
            st32(reg(c, s4) + modelo_de_personaje::destino_carga_quinta, reg(c, v0));
            li(c, t9, ld32(reg(c, s4) + modelo_de_personaje::metodos_carga_quinta));
            li(c, t9, ld32(reg(c, t9) + 12u));
            c.budget -= 7;
            li(c, a0, reg(c, s4) + modelo_de_personaje::peticion_carga_quinta); VCALL(0x00157BA8u);
            c.budget -= 2;
            CALL(fn::maybe_task_get_current_global_pointer_00137920, 0x00157BB0u);
            li(c, a0, ld32(reg(c, v0) + 8u));
            c.budget -= 3;
            li(c, a1, reg(c, s4) + modelo_de_personaje::tarea_carga_quinta); CALL(fn::task_add_child_00137320, 0x00157BBCu);
            li(c, t9, ld32(reg(c, s4) + modelo_de_personaje::metodos_carga_quinta));
            li(c, t9, ld32(reg(c, t9) + 32u));
            c.budget -= 4;
            li(c, a0, reg(c, s4) + modelo_de_personaje::peticion_carga_quinta); VCALL(0x00157BCCu);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::operator_new_array_00100480, 0x00157BD4u);
            li(c, a0, ld32(reg(c, s4) + modelo_de_personaje::destino_carga_quinta));
            li(c, v1, 1u);
            st32(reg(c, a0), reg(c, v0));
            st8(reg(c, s4) + modelo_de_personaje::carga_quinta_marca, u8(0u));
            c.budget -= 6;
            st8(reg(c, s4) + modelo_de_personaje::carga_quinta_activa, u8(reg(c, v1)));
            YIELD_AT(0x001579ACu);
        }
        c.r[v1].d[0] = ld8(reg(c, s4) + 898u);
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            li(c, a1, ld32(reg(c, s1) + 4u));
            c.budget -= 3;
            if (c.r[a1].d[0] != 0ull) {
                li(c, v0, reg(c, s4) + modelo_de_personaje::datos_carga_sexta);
                st32(reg(c, s4) + modelo_de_personaje::destino_carga_sexta, reg(c, v0));
                li(c, t9, ld32(reg(c, s4) + modelo_de_personaje::metodos_carga_sexta));
                li(c, t9, ld32(reg(c, t9) + 12u));
                c.budget -= 6;
                li(c, a0, reg(c, s4) + modelo_de_personaje::peticion_carga_sexta); VCALL(0x001579DCu);
                c.budget -= 2;
                CALL(fn::maybe_task_get_current_global_pointer_00137920, 0x001579E4u);
                li(c, a0, ld32(reg(c, v0) + 8u));
                c.budget -= 3;
                li(c, a1, reg(c, s4) + modelo_de_personaje::tarea_carga_sexta); CALL(fn::task_add_child_00137320, 0x001579F0u);
                li(c, t9, ld32(reg(c, s4) + modelo_de_personaje::metodos_carga_sexta));
                li(c, t9, ld32(reg(c, t9) + 32u));
                c.budget -= 4;
                li(c, a0, reg(c, s4) + modelo_de_personaje::peticion_carga_sexta); VCALL(0x00157A00u);
                c.budget -= 2;
                c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::operator_new_array_00100480, 0x00157A08u);
                li(c, a0, ld32(reg(c, s4) + modelo_de_personaje::destino_carga_sexta));
                li(c, v1, 1u);
                st32(reg(c, a0), reg(c, v0));
                st8(reg(c, s4) + modelo_de_personaje::carga_sexta_marca, u8(0u));
                st8(reg(c, s4) + modelo_de_personaje::carga_sexta_activa, u8(reg(c, v1)));
                c.budget -= 5;
            }
        }
    }
    c.r[v1].sd[0] = sx(f32(1.0f));
    st32(sp0 + 96u, 0u);
    st32(sp0 + 108u, reg(c, v1));
    st32(sp0 + 100u, 0u);
    st32(sp0 + 104u, 0u);
    ld128(align16(sp0 + 96u), c.r[v1]);
    st128(align16(reg(c, s4) + 1552u), c.r[v1]);
    c.budget -= 9;
    st8(reg(c, s4) + 884u, u8(0u));
    c.r[ra].d[0] = ld64(sp0 + 80u);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 8;
    RETURN_FRAME(112);
L_00157A50:;
    c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, v1, reg(c, v1) - 100u);
    li(c, v0, reg(c, v0) - 16560u);
    c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.budget -= 9;
    li(c, s2, ld32(reg(c, v0))); CALL(fn::model_map_part_code_to_small_index_001D86A0, 0x00157A74u);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[v1].sd[0] < 29ll ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull;
        YIELD_AT(0x00157A9Cu);
    } else {
        c.r[at].d[0] = c.r[v1].sd[0] < 38ll ? 1ull : 0ull;
        c.budget -= 3;
        if (c.r[at].d[0] != 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 1ull;
        } else {
            c.r[v0].d[0] = 2ull;
            c.budget -= 1;
        }
    }
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, v0, 2u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { YIELD_AT(0x001578CCu); goto L_001578CC; } }
    c.budget -= 2;
    c.r[a0].d[0] = ld16(reg(c, s4) + modelo_de_personaje::numero_modelo); CALL(fn::map_variant_character_id_to_base_001D8740, 0x00157AB4u);
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, v1, reg(c, v1) << 3);
    li(c, v0, reg(c, v0) - 19088u);
    c.budget -= 6;
    { const bool t = 0ull == 0ull; li(c, s1, reg(c, v0) + reg(c, v1));  if (t) { YIELD_AT(0x001578CCu); goto L_001578CC; } }
}

// FUN_00157FB0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 34C0C0. Evidencia: traduccion. Confianza: baja.
bool model_stream_reset_fields_00157FB0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    li(c, v0, 255u);
    st64(sp0 + 16u, c.r[ra].d[0]);
    st128(align16(sp0), c.r[s0]);
    st8(reg(c, a0) + 884u, u8(0u));
    c.r[s0].d[0] = c.r[a0].d[0];
    st8(reg(c, a0) + 885u, u8(0u));
    st16(reg(c, a0) + modelo_cargado_por_flujo::numero_modelo, u16(reg(c, v0)));
    st32(reg(c, a0) + 892u, 0u);
    st16(reg(c, a0) + 896u, u16(0u));
    st8(reg(c, a0) + 898u, u8(0u));
    st32(reg(c, a0) + 900u, 0u);
    st32(reg(c, a0) + 904u, 0u);
    st32(reg(c, a0) + 908u, 0u);
    st32(reg(c, a0) + 912u, 0u);
    c.budget -= 17;
    li(c, a0, reg(c, s0) + modelo_cargado_por_flujo::tabla_movimientos); CALL(fn::file_table_clear_header_fields_0034C0C0, 0x00157FF4u);
    st32(reg(c, s0) + modelo_cargado_por_flujo::tabla_movimientos_extra, 0u);
    c.r[v1].sd[0] = sx(f32(1.0f));
    st32(reg(c, s0) + modelo_cargado_por_flujo::entrada_movimiento, 0u);
    c.budget -= 3;
    c.r[a0].d[0] = 0ull | 65535ull;
    st32(reg(c, s0) + modelo_cargado_por_flujo::datos_movimiento, 0u);
    st32(reg(c, s0) + modelo_cargado_por_flujo::arreglo_propio_primero, 0u);
    st32(reg(c, s0) + modelo_cargado_por_flujo::arreglo_propio_segundo, 0u);
    st8(reg(c, s0) + modelo_cargado_por_flujo::carga_primera_activa, u8(0u));
    st8(reg(c, s0) + modelo_cargado_por_flujo::carga_segunda_activa, u8(0u));
    st8(reg(c, s0) + modelo_cargado_por_flujo::carga_tercera_activa, u8(0u));
    st8(reg(c, s0) + modelo_cargado_por_flujo::carga_cuarta_activa, u8(0u));
    st8(reg(c, s0) + modelo_cargado_por_flujo::carga_quinta_activa, u8(0u));
    st8(reg(c, s0) + modelo_cargado_por_flujo::carga_sexta_activa, u8(0u));
    st8(reg(c, s0) + 1512u, u8(0u));
    st8(reg(c, s0) + 1513u, u8(0u));
    st8(reg(c, s0) + 1516u, u8(0u));
    st32(reg(c, s0) + 1520u, 0u);
    st32(reg(c, s0) + 1524u, 0u);
    st32(reg(c, s0) + 1528u, 0u);
    st16(reg(c, s0) + modelo_cargado_por_flujo::cantidad_entradas, u16(0u));
    st32(reg(c, s0) + modelo_cargado_por_flujo::tabla_entradas_mezcla, 0u);
    st32(reg(c, s0) + modelo_cargado_por_flujo::codigos_entradas_mezcla, 0u);
    st16(reg(c, s0) + 1542u, u16(reg(c, a0)));
    st16(reg(c, s0) + 1544u, u16(reg(c, a0)));
    st8(reg(c, s0) + 1568u, u8(0u));
    st8(reg(c, s0) + 1569u, u8(0u));
    st16(reg(c, s0) + 1570u, u16(0u));
    st16(reg(c, s0) + modelo_cargado_por_flujo::banderas_paquete_textura, u16(0u));
    st32(reg(c, s0) + modelo_cargado_por_flujo::modelo_adjunto, 0u);
    st32(reg(c, s0) + modelo_cargado_por_flujo::modelo_adjunto_secundario, 0u);
    st32(sp0 + 44u, reg(c, v1));
    st32(sp0 + 32u, 0u);
    st32(sp0 + 36u, 0u);
    st32(sp0 + 40u, 0u);
    ld128(align16(sp0 + 32u), c.r[v1]);
    c.budget -= 32;
    st8(reg(c, s0) + 1680u, u8(0u));
    st128(align16(reg(c, s0) + 1664u), c.r[v1]);
    st32(reg(c, s0) + 1576u, 0u);
    st8(reg(c, s0) + 1572u, u8(0u));
    c.r[ra].d[0] = ld64(sp0 + 16u);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 8;
    RETURN_FRAME(48);
}

// FUN_00158230: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 13EF40, 14F080, 14FAC0, 1500E0, 152CC0, 34B1D0, 34B5A0, 34B6C0; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool model_clone_from_loaded_model_00158230(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    st64(sp0 + 80u, c.r[ra].d[0]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    c.r[v0].d[0] = ld16(reg(c, a1) + 886u);
    c.r[s0].d[0] = c.r[a1].d[0];
    st16(reg(c, a0) + modelo_de_personaje::numero_modelo, u16(reg(c, v0)));
    li(c, v0, ld32(reg(c, a1) + 892u));
    st32(reg(c, a0) + 892u, reg(c, v0));
    c.r[v0].d[0] = ld16(reg(c, a1) + 896u);
    st16(reg(c, a0) + 896u, u16(reg(c, v0)));
    c.r[v0].d[0] = ld8(reg(c, a1) + 898u);
    st8(reg(c, a0) + 898u, u8(reg(c, v0)));
    li(c, v0, ld32(reg(c, a1) + 900u));
    st32(reg(c, a0) + 900u, reg(c, v0));
    li(c, v0, ld32(reg(c, a1) + 904u));
    st32(reg(c, a0) + 904u, reg(c, v0));
    li(c, v0, ld32(reg(c, a1) + 908u));
    st32(reg(c, a0) + 908u, reg(c, v0));
    li(c, v0, ld32(reg(c, a1) + 912u));
    st32(reg(c, a0) + 912u, reg(c, v0));
    li(c, a1, reg(c, s0) + 916u);
    c.budget -= 28;
    li(c, a0, reg(c, s1) + modelo_de_personaje::tabla_archivos); CALL(fn::copy_table_0034B1D0, 0x001582A0u);
    li(c, a0, reg(c, s1) + modelo_de_personaje::tabla_archivos);
    li(c, a1, sp0 + 158u);
    c.budget -= 4;
    st16(sp0 + 158u, u16(0u)); CALL(fn::file_table_binary_search_u16_key_0034B6C0, 0x001582B0u);
    st32(reg(c, s1) + modelo_de_personaje::entrada_archivo_principal, reg(c, v0));
    li(c, v0, ld32(reg(c, s1) + modelo_de_personaje::entrada_archivo_principal));
    c.budget -= 4;
    if (c.r[v0].d[0] == 0ull) {
        li(c, a0, ld32(reg(c, s1) + modelo_de_personaje::tabla_archivos_extra));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            li(c, a1, sp0 + 158u); CALL(fn::file_table_binary_search_u16_key_0034B6C0, 0x001582D4u);
            st32(reg(c, s1) + modelo_de_personaje::entrada_archivo_principal, reg(c, v0));
            c.budget -= 1;
        }
    }
    li(c, v0, ld32(reg(c, s1) + modelo_de_personaje::entrada_archivo_principal));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        li(c, a0, reg(c, s1) + modelo_de_personaje::tabla_archivos);
        c.budget -= 3;
        li(c, a1, reg(c, gp) - gp_::clave_cero_busqueda_archivos); CALL(fn::file_table_binary_search_u16_key_0034B6C0, 0x0015850Cu);
        c.budget -= 2;
        st32(reg(c, s1) + modelo_de_personaje::entrada_archivo_principal, reg(c, v0));
        YIELD_AT(0x001582E4u);
    }
    li(c, a0, reg(c, s1) + modelo_de_personaje::tabla_archivos);
    li(c, a1, sp0 + 156u);
    c.budget -= 4;
    st16(sp0 + 156u, u16(0u)); CALL(fn::find_entry_0034B5A0, 0x001582F4u);
    st32(reg(c, s1) + modelo_de_personaje::textura_elegida, reg(c, v0));
    li(c, v1, ld32(reg(c, s0) + 960u));
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 140u, reg(c, v0));
    st32(sp0 + 128u, 0u);
    st32(sp0 + 132u, 0u);
    st32(sp0 + 136u, 0u);
    ld128(align16(sp0 + 128u), c.r[v0]);
    st32(reg(c, s1) + modelo_de_personaje::datos_carga_quinta, reg(c, v1));
    li(c, v1, ld32(reg(c, s0) + 964u));
    st32(reg(c, s1) + modelo_de_personaje::datos_carga_sexta, reg(c, v1));
    c.r[v1].d[0] = ld8(reg(c, s0) + 976u);
    st8(reg(c, s1) + modelo_de_personaje::carga_primera_activa, u8(reg(c, v1)));
    c.r[v1].d[0] = ld8(reg(c, s0) + 977u);
    st8(reg(c, s1) + modelo_de_personaje::carga_segunda_activa, u8(reg(c, v1)));
    c.r[v1].d[0] = ld8(reg(c, s0) + 978u);
    st8(reg(c, s1) + modelo_de_personaje::carga_tercera_activa, u8(reg(c, v1)));
    c.r[v1].d[0] = ld8(reg(c, s0) + 979u);
    st8(reg(c, s1) + modelo_de_personaje::carga_cuarta_activa, u8(reg(c, v1)));
    c.r[v1].d[0] = ld8(reg(c, s0) + 980u);
    st8(reg(c, s1) + modelo_de_personaje::carga_quinta_activa, u8(reg(c, v1)));
    c.r[v1].d[0] = ld8(reg(c, s0) + 981u);
    st8(reg(c, s1) + modelo_de_personaje::carga_sexta_activa, u8(reg(c, v1)));
    c.r[v1].d[0] = ld8(reg(c, s0) + 1512u);
    st8(reg(c, s1) + 1512u, u8(reg(c, v1)));
    c.r[v1].d[0] = ld8(reg(c, s0) + 1513u);
    st8(reg(c, s1) + 1513u, u8(reg(c, v1)));
    c.r[v1].d[0] = ld8(reg(c, s0) + 1516u);
    st8(reg(c, s1) + 1516u, u8(reg(c, v1)));
    li(c, v1, ld32(reg(c, s0) + 1520u));
    st32(reg(c, s1) + 1520u, reg(c, v1));
    li(c, v1, ld32(reg(c, s0) + 1524u));
    st32(reg(c, s1) + 1524u, reg(c, v1));
    li(c, v1, ld32(reg(c, s0) + 1528u));
    st32(reg(c, s1) + 1528u, reg(c, v1));
    li(c, v1, ld32(reg(c, s0) + 1536u));
    st32(reg(c, s1) + modelo_de_personaje::claves_movimientos, reg(c, v1));
    c.r[v1].d[0] = ld16(reg(c, s0) + 1542u);
    st16(reg(c, s1) + 1542u, u16(reg(c, v1)));
    c.r[v1].d[0] = ld16(reg(c, s0) + 1540u);
    st16(reg(c, s1) + modelo_de_personaje::cantidad_movimientos, u16(reg(c, v1)));
    c.r[v1].d[0] = ld16(reg(c, s0) + 1544u);
    st16(reg(c, s1) + 1544u, u16(reg(c, v1)));
    c.r[v1].d[0] = ld8(reg(c, s0) + 1568u);
    st8(reg(c, s1) + 1568u, u8(reg(c, v1)));
    c.r[v1].d[0] = ld8(reg(c, s0) + 1569u);
    st8(reg(c, s1) + 1569u, u8(reg(c, v1)));
    st128(align16(reg(c, s1) + 1552u), c.r[v0]);
    li(c, v0, ld32(reg(c, s0) + 1532u));
    c.budget -= 51;
    if (c.r[v0].d[0] != 0ull) {
        c.r[s3].d[0] = ld16(reg(c, s1) + modelo_de_personaje::cantidad_movimientos);
        c.r[s4].d[0] = 0ull;
        li(c, v0, reg(c, s3) << 6);
        c.budget -= 5;
        li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x001583D4u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0];
            if (t) {
                c.r[a1].sd[0] = sx(0x00150000u);
                c.r[a2].sd[0] = sx(0x00150000u);
                c.r[t0].d[0] = c.r[s3].d[0];
                li(c, s4, 1u);
                c.r[a0].d[0] = c.r[s2].d[0];
                li(c, a1, reg(c, a1) + 11744u);
                li(c, a2, reg(c, a2) + 11344u);
                c.budget -= 9;
                li(c, a3, 64u); CALL(fn::construct_new_array_001022A0, 0x00158538u);
                c.budget -= 2;
                c.r[s2].d[0] = c.r[v0].d[0];
                YIELD_AT(0x001583DCu);
            }
        }
        st32(reg(c, s1) + modelo_de_personaje::lista_movimientos, reg(c, s2));
        c.r[v0].d[0] = ld16(reg(c, s1) + modelo_de_personaje::cantidad_movimientos);
        c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 5;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = 0ull;
            if (t) {
                { bool again;
                do {
                    c.r[v0].d[0] = c.r[s2].d[0] & 65535ull;
                    li(c, v1, ld32(reg(c, s1) + modelo_de_personaje::lista_movimientos));
                    li(c, a1, reg(c, v0) << 6);
                    li(c, v0, ld32(reg(c, s0) + 1532u));
                    li(c, a0, reg(c, v1) + reg(c, a1));
                    c.budget -= 7;
                    li(c, a1, reg(c, v0) + reg(c, a1)); CALL(fn::motion_data_copy_and_bind_blocks_00152CC0, 0x0015855Cu);
                    c.r[v0].d[0] = ld16(reg(c, s1) + modelo_de_personaje::cantidad_movimientos);
                    li(c, v1, reg(c, s2) + 1u);
                    c.r[s2].d[0] = c.r[v1].d[0] & 65535ull;
                    c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 6;
                    again = c.r[v0].d[0] != 0ull;
                    if (again) { YIELD_AT(0x00158540u); }
                } while (again); }
                c.budget -= 2;
                li(c, v0, 1u);
                YIELD_AT(0x001583F4u);
            } else {
                li(c, v0, 1u);
                c.budget -= 1;
            }
        }
        st8(reg(c, s1) + 1513u, u8(reg(c, v0)));
        c.budget -= 1;
    }
    c.r[a0].d[0] = c.r[s1].d[0];
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s0].d[0]; CALL(fn::model_instance_clone_nodes_and_parts_0014FAC0, 0x00158404u);
    c.r[v0].sd[0] = sx(0x003E0000u);
    li(c, a1, ld32(reg(c, v0) - 92u));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::model_find_part_by_32_bytes_0014F080, 0x00158414u);
    st16(reg(c, s1) + modelo_de_personaje::indice_parte_principal, u16(reg(c, v0)));
    c.r[v0].sd[0] = sx(0x003E0000u);
    li(c, a1, ld32(reg(c, v0) - 80u));
    c.budget -= 5;
    c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::model_find_part_by_32_bytes_0014F080, 0x00158428u);
    st16(reg(c, s1) + modelo_de_personaje::indice_parte_giro, u16(reg(c, v0)));
    c.r[s3].d[0] = 0ull;
    c.budget -= 2;
    { bool again;
    do {
        c.r[a2].sd[0] = sx(0x003E0000u);
        li(c, a1, sp0 + 96u);
        li(c, a2, reg(c, a2) - 912u);
        li(c, a0, 5u);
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
            if (again) { YIELD_AT(0x00158440u); }
        } while (again); }
        c.r[v1].d[0] = c.r[s3].d[0] & 65535ull;
        c.r[v0].sd[0] = sx(0x003E0000u);
        li(c, s2, reg(c, v1) << 1);
        li(c, v0, reg(c, v0) - 96u);
        li(c, v1, reg(c, s2) + sp0);
        c.r[v1].d[0] = ld16(reg(c, v1) + 96u);
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a1, ld32(reg(c, v0)));
        c.budget -= 11;
        c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::model_find_part_by_32_bytes_0014F080, 0x0015848Cu);
        li(c, a0, reg(c, s1) + reg(c, s2));
        li(c, v1, reg(c, s3) + 1u);
        st16(reg(c, a0) + 1582u, u16(reg(c, v0)));
        c.r[s3].d[0] = c.r[v1].d[0] & 65535ull;
        c.r[v0].d[0] = c.r[s3].sd[0] < 10ll ? 1ull : 0ull;
        c.budget -= 7;
        again = c.r[v0].d[0] != 0ull;
        if (again) { YIELD_AT(0x00158430u); }
    } while (again); }
    c.r[s3].d[0] = 0ull;
    c.budget -= 1;
    { bool again;
    do {
        c.r[s2].d[0] = c.r[s3].d[0] & 65535ull;
        c.r[v0].sd[0] = sx(0x003E0000u);
        li(c, v0, reg(c, v0) - 96u);
        li(c, v1, reg(c, s2) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a1, ld32(reg(c, v0)));
        c.budget -= 8;
        c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::model_find_part_by_32_bytes_0014F080, 0x001584CCu);
        li(c, v1, reg(c, s3) + 1u);
        li(c, a0, reg(c, s2) << 1);
        c.r[s3].d[0] = c.r[v1].d[0] & 65535ull;
        li(c, a0, reg(c, s1) + reg(c, a0));
        c.r[v1].d[0] = c.r[s3].sd[0] < 23ll ? 1ull : 0ull;
        c.budget -= 7;
        again = c.r[v1].d[0] != 0ull; st16(reg(c, a0) + 1602u, u16(reg(c, v0)));
        if (again) { YIELD_AT(0x001584ACu); }
    } while (again); }
    li(c, v1, ld32(reg(c, s0) + 968u));
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        li(c, v1, 1u);
        c.budget -= 1;
        c.budget -= 2;
        st8(reg(c, s1) + 885u, u8(reg(c, v1)));
        c.r[ra].d[0] = ld64(sp0 + 80u);
        ld128(align16(sp0 + 64u), c.r[s4]);
        ld128(align16(sp0 + 48u), c.r[s3]);
        ld128(align16(sp0 + 32u), c.r[s2]);
        ld128(align16(sp0 + 16u), c.r[s1]);
        ld128(align16(sp0), c.r[s0]);
        c.budget -= 8;
        RETURN_FRAME(160);
    }
    c.budget -= 2;
    li(c, a0, 960u); CALL(fn::operator_new_00100590, 0x00158584u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (!t) {
            li(c, a0, reg(c, s2) + 892u);
            li(c, s3, 1u);
            c.budget -= 4;
            st32(reg(c, s2) + 256u, reg(c, a0)); CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x0015859Cu);
            c.r[a0].d[0] = c.r[s2].d[0];
            c.budget -= 3;
            c.r[a1].d[0] = 0ull; CALL(fn::model_full_construct_with_motion_slot_001500E0, 0x001585A8u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            c.r[a2].sd[0] = sx(0x004D0000u);
            li(c, v0, reg(c, v0) - 24992u);
            c.r[a0].sd[0] = sx(0x004D0000u);
            st32(reg(c, s2) + modelo_con_movimiento::tabla_virtual, reg(c, v0));
            c.r[v1].sd[0] = sx(0x004D0000u);
            li(c, a1, ld32(reg(c, s2) + modelo_con_movimiento::puntero_base_virtual));
            li(c, a2, reg(c, a2) - 24852u);
            li(c, a0, reg(c, a0) - 24920u);
            li(c, v1, reg(c, v1) - 24888u);
            li(c, v0, reg(c, s2) + modelo_con_movimiento::base_virtual);
            st32(reg(c, a1) + 16u, reg(c, a2));
            st32(reg(c, s2) + modelo_con_movimiento::tabla_virtual_nodo, reg(c, a0));
            st32(reg(c, s2) + modelo_con_movimiento::tabla_virtual_movimiento, reg(c, v1));
            li(c, v1, ld32(reg(c, s2) + modelo_con_movimiento::puntero_base_virtual));
            li(c, v0, reg(c, v0) - reg(c, v1));
            st32(reg(c, v1) + 20u, reg(c, v0));
            st32(reg(c, s2) + 880u, 0u);
            st32(reg(c, s2) + 884u, 0u);
            st32(reg(c, s2) + 888u, 0u);
            c.budget -= 20;
        }
    }
    st32(reg(c, s1) + modelo_de_personaje::modelo_adjunto, reg(c, s2));
    li(c, a0, ld32(reg(c, s1) + modelo_de_personaje::modelo_adjunto));
    li(c, a1, ld32(reg(c, s0) + 968u));
    li(c, t9, ld32(reg(c, a0) + modelo_con_movimiento::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 136u));
    c.budget -= 7;
    c.r[a2].d[0] = c.r[s1].d[0]; VCALL(0x00158614u);
    c.budget -= 2;
    li(c, v1, 1u);
    YIELD_AT(0x001584F8u);
    c.budget -= 2;
    st8(reg(c, s1) + 885u, u8(reg(c, v1)));
    c.r[ra].d[0] = ld64(sp0 + 80u);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 8;
    RETURN_FRAME(160);
}

// ---- bloque 26 ---------------------------------------------------------------------------------------------------------

// FUN_00189300: llama libc_memset_00124DC0(0x70001000, 0, 4113) y despues recorre a2 bytes de salida: lee de a0 un byte de control (se carga con
// |0xFF00 y se desplaza a la derecha, un bit por paso); con el bit 0 en 1 copia un byte de a0 a a1 y a la zona 0x70001000+s0; con el
// bit 0 en 0 lee dos bytes (x, y), con desplazamiento = x | ((y & 0xF0) << 4) y cuenta (y & 0xF) + 2, y copia cuenta+1 bytes
// (o hasta agotar a2) desde 0x70001000 + ((desplazamiento + i) & 4095) a a1 y a la misma zona en s0 (s0 es un indice que se
// incrementa modulo 4096, parte de 4078). Evidencia: traduccion. Confianza: baja.
// MOD-HOOK: descompresor LZSS: a0 = entrada, a1 = salida, a2 = bytes de salida. Ventana 4096 en 0x70001000, inicio 4078,
// MOD-HOOK: copias de 3 a 18 bytes, bit de control 1 = literal. Un recompresor de mods tiene que respetar esto.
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
    CALL(fn::libc_memset_00124DC0, 0x00189344u);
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
            st8(reg(c, s3), u8(reg(c, a1)));
            li(c, s4, reg(c, s4) + 1u);
            c.r[a0].d[0] = ld8(reg(c, s3));
            st8(reg(c, v1) + 4096u, u8(reg(c, a0)));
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
                st8(reg(c, s3), u8(reg(c, a1)));
                li(c, a0, reg(c, s0) + 1u);
                c.r[s0].d[0] = c.r[a0].d[0] & 4095ull;
                st8(reg(c, v1) + 4096u, u8(reg(c, a1)));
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

// FUN_0025CE00: toma el puntero global *(gp-29108) (si es 0, lo pide con get_game_001363C0 y call_0014e190_001363c0_0014E190), copia sus 4 filas a una
// Mat4 en la pila (mat4_set_identity_00322CE0), llama transpose_matrix_rotation_part_003225B0 y vec4_transform_mat4_003239D0 con un Vec4 (0, 0, 0, 1), guarda un float global (gp-31020)
// y pasa el resultado a vec3_normalize_00323F00, lo guarda en *(a0+888)+48 y llama object_flush_flags_and_call_children_b_0032E370(a0+288, a1, a2). Evidencia: traduccion.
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
    li(c, s0, ld32(reg(c, gp) - gp_::puntero_camara));
    c.budget -= 11;
    const bool none = c.r[s0].d[0] == 0ull;
    move(c, s1, a2);
    if (none) {
        c.budget -= 2;
        CALL(fn::get_game_001363C0, 0x0025CEE4u);
        c.budget -= 2;
        CALL(fn::call_0014e190_001363c0_0014E190, 0x0025CEECu);
        c.budget -= 2;
        move(c, s0, v0);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0025CE2Cu | kUnwind;
            return true;
        }
    }
    c.budget -= 2;
    li(c, a0, t + 128u);
    CALL(fn::mat4_set_identity_00322CE0, 0x0025CE34u);
    ld128(align16(reg(c, s0)), c.r[v1]);
    li(c, a0, t + 128u);
    li(c, v0, f32(1.0f));
    st32(t + 96u, 0u);
    st32(t + 100u, 0u);
    st32(t + 108u, reg(c, v0));
    st32(t + 104u, 0u);
    ld128(align16(t + 96u), c.r[v0]);
    st128(align16(reg(c, a0)), c.r[v1]);
    ld128(align16(reg(c, s0) + 16u), c.r[v1]);
    st128(align16(reg(c, a0) + 16u), c.r[v1]);
    ld128(align16(reg(c, s0) + 32u), c.r[v1]);
    st128(align16(reg(c, a0) + 32u), c.r[v1]);
    ld128(align16(reg(c, s0) + 48u), c.r[v1]);
    st128(align16(reg(c, a0) + 48u), c.r[v1]);
    c.budget -= 17;
    st128(align16(t + 176u), c.r[v0]);
    CALL(fn::transpose_matrix_rotation_part_003225B0, 0x0025CE78u);
    li(c, v0, f32(1.0f));
    li(c, s0, t + 116u);
    st32(t + 120u, reg(c, v0));
    li(c, a0, t + 80u);
    st32(t + 124u, reg(c, v0));
    li(c, a1, t + 112u);
    li(c, a2, t + 128u);
    st32(t + 112u, 0u);
    c.budget -= 10;
    st32(reg(c, s0), 0u);
    CALL(fn::vec4_transform_mat4_003239D0, 0x0025CEA0u);
    ld128(align16(t + 80u), c.r[v0]);
    c.f[0] = ld32(reg(c, gp) - 31020u);
    li(c, a0, t + 112u);
    st128(align16(t + 112u), c.r[v0]);
    c.budget -= 6;
    st32(reg(c, s0), c.f[0]);
    CALL(fn::vec3_normalize_00323F00, 0x0025CEB8u);
    ld128(align16(t + 112u), c.r[v1]);
    move(c, a1, s2);
    li(c, v0, ld32(reg(c, s3) + 888u));
    move(c, a2, s1);
    li(c, a0, reg(c, s3) + 288u);
    c.budget -= 7;
    st128(align16(reg(c, v0) + 48u), c.r[v1]);
    CALL(fn::object_flush_flags_and_call_children_b_0032E370, 0x0025CED4u);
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
bool sprite_parts_project_and_transform_quads_00262A50(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 1056u); sp0 = reg(c, sp);
    st64(sp0 + 160u, c.r[ra].d[0]);
    st128(align16(sp0 + 144u), c.r[s8]);
    st128(align16(sp0 + 128u), c.r[s7]);
    c.r[s8].d[0] = c.r[a1].d[0];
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
    li(c, v1, ld32(reg(c, a0) + efecto_partes_aleatorias::modelo_origen));
    li(c, v0, ld32(reg(c, gp) - gp_::puntero_camara));
    li(c, a0, ld32(reg(c, gp) - gp_::puntero_matrices_camara_activa));
    li(c, s1, ld32(reg(c, v1) + 868u));
    ld128(align16(reg(c, a0) + 128u), c.r[v1]);
    c.budget -= 24;
    { const bool t = c.r[v0].d[0] == 0ull; st128(align16(sp0 + 976u), c.r[v1]);
        if (t) {
            c.budget -= 2;
            CALL(fn::get_game_001363C0, 0x00262BC0u);
            c.budget -= 2;
            CALL(fn::call_0014e190_001363c0_0014E190, 0x00262BC8u);
            c.budget -= 2;
            c.f[2] = ld32(reg(c, v0) + camara::medio_fov);
            YIELD_AT(0x00262AB4u);
        } else {
            c.f[2] = ld32(reg(c, v0) + camara::medio_fov);
            c.budget -= 1;
        }
    }
    c.r[v0].sd[0] = sx(0x00460000u);
    c.f[1] = ld32(reg(c, v0) - 15984u);
    c.f[21] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[21]) <= fp::key(c.f[0]));
    c.budget -= 10;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[21] = c.f[0];
        c.budget -= 1;
    }
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 960u, 0u);
    st32(sp0 + 972u, reg(c, v0));
    c.f[0] = ld32(reg(c, gp) - 31012u);
    li(c, v0, ld32(reg(c, gp) - gp_::puntero_matrices_camara_activa));
    c.f[22] = 0u;
    st32(sp0 + 964u, 0u);
    st32(sp0 + 968u, 0u);
    ld128(align16(reg(c, v0) + 160u), c.r[v0]);
    st128(align16(sp0 + 960u), c.r[v0]);
    c.f[23] = ld32(sp0 + 960u);
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[23]));
    c.budget -= 14;
    { const bool t = !(c.fcr31 & kFpuCondition); c.f[2] = ld32(sp0 + 968u);  if (t) { goto L_00262BD0; } }
    c.f[0] = ld32(reg(c, gp) - 31008u);
    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[2]));
    c.budget -= 4;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_00262BD0; } }
L_00262B28:;
    c.r[v1].sd[0] = sx(0x004C0000u);
    c.r[v0].sd[0] = sx(0x3FC90000u);
    li(c, v1, reg(c, v1) - 26720u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 1.5707964f
    st32(sp0 + 1028u, reg(c, v1));
    li(c, a0, sp0 + 1024u);
    li(c, t9, ld32(reg(c, a0) + 4u));
    c.f[0] = reg(c, v0);
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 11;
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[22]); VCALL(0x00262B54u);
    li(c, a0, sp0 + 1024u);
    li(c, t9, ld32(reg(c, a0) + 4u));
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 5;
    VCALL(0x00262B68u);
    c.f[1] = ld32(reg(c, gp) - 31004u);
    c.r[v0].sd[0] = sx(0x004C0000u);
    li(c, v0, reg(c, v0) - 26720u);
    li(c, a0, sp0 + 1032u);
    st32(sp0 + 1036u, reg(c, v0));
    li(c, t9, ld32(reg(c, a0) + 4u));
    c.f[12] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 12;
    VCALL(0x00262B98u);
    c.f[0] = ld32(sp0 + 1032u);
    st32(sp0 + 1052u, c.f[0]);
    c.r[v1].d[0] = ld16(reg(c, s4) + efecto_partes_aleatorias::cantidad_sprites);
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s3].d[0] = 0ull;  if (t) { goto L_00262C90; } }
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
    RETURN_FRAME(1056);
L_00262BD0:;
    c.f[1] = ld32(reg(c, gp) - 31012u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[0] = ld32(reg(c, gp) - 31008u);
    li(c, a0, sp0 + 384u);
    c.f[15] = reg(c, v0);
    c.f[14] = 0u;
    c.f[12] = fp::ee::sub(c.fcr31, c.f[23], c.f[1]);
    c.budget -= 9;
    c.f[13] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]); CALL(fn::op_set_vec4_components_from_floats_0013B800, 0x00262BF4u);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 400u); CALL(fn::vec4_normalized_copy_0013B7A0, 0x00262C00u);
    c.r[v0].sd[0] = sx(f32(-1.0f));
    li(c, a0, sp0 + 368u);
    c.f[13] = reg(c, v0);
    c.f[12] = 0u;
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[15] = reg(c, v0);
    c.budget -= 8;
    c.f[14] = c.f[12]; CALL(fn::op_set_vec4_components_from_floats_0013B800, 0x00262C20u);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 400u); CALL(fn::call_vec3_dot_0013B780, 0x00262C2Cu);
    st32(sp0 + 1044u, c.f[0]);
    li(c, a0, sp0 + 1044u);
    li(c, a1, reg(c, gp) - 30980u);
    c.budget -= 5;
    li(c, a2, reg(c, gp) - 30984u); CALL(fn::float_clamp_pointed_value_to_range_0013B740, 0x00262C40u);
    st32(sp0 + 1044u, c.f[0]);
    c.budget -= 3;
    c.f[12] = c.f[0]; CALL(fn::maybe_forward_angle_double_math_call_0011D270, 0x00262C4Cu);
    c.f[20] = c.f[0];
    c.budget -= 3;
    c.f[12] = c.f[20]; CALL(fn::convert_float_to_double_0011F118, 0x00262C58u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::double_is_nan_0011CB60, 0x00262C60u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { YIELD_AT(0x00262B28u); goto L_00262B28; } }
    c.f[0] = ld32(reg(c, gp) - 31012u);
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
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x00262B28u); goto L_00262B28; } }
L_00262C90:;
    c.r[s2].d[0] = 0ull;
    li(c, s6, sp0 + 948u);
    li(c, s7, sp0 + 952u);
    c.budget -= 3;
L_00262C9C:;
    li(c, v0, ld32(reg(c, s4) + efecto_partes_aleatorias::buffer_sprites));
    c.r[a1].d[0] = c.r[s3].d[0];
    li(c, a2, reg(c, gp) - 31000u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x00262CB0u);
    li(c, a0, ld32(reg(c, s4) + efecto_partes_aleatorias::arreglo_entradas_partes));
    c.r[v1].sd[0] = sx(f32(30.0f));
    c.f[0] = reg(c, v1);
    li(c, v1, reg(c, a0) + reg(c, s2));
    c.f[1] = ld32(reg(c, v1) + 72u);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 8;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00262CEC; } }
L_00262CD0:;
    c.r[v1].d[0] = ld16(reg(c, s4) + efecto_partes_aleatorias::cantidad_sprites);
    li(c, s3, reg(c, s3) + 1u);
    c.r[v1].d[0] = c.r[s3].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull; li(c, s2, reg(c, s2) + 80u);  if (t) { YIELD_AT(0x00262C9Cu); goto L_00262C9C; } }
    c.budget -= 2;
    YIELD_AT(0x00262BB0u);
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
    RETURN_FRAME(1056);
L_00262CEC:;
    c.r[a0].sd[0] = sx(f32(1.0f));
    li(c, v0, sp0 + 956u);
    st32(reg(c, v0), reg(c, a0));
    c.f[0] = reg(c, a0);
    li(c, v0, sp0 + 940u);
    st32(sp0 + 944u, 0u);
    st32(reg(c, v0), reg(c, a0));
    li(c, v1, 255u);
    li(c, v0, sp0 + 932u);
    st32(reg(c, s6), 0u);
    st32(reg(c, v0), 0u);
    li(c, v0, sp0 + 936u);
    st32(reg(c, s7), 0u);
    st32(sp0 + 928u, 0u);
    st32(reg(c, v0), 0u);
    li(c, v0, ld32(reg(c, s4) + efecto_partes_aleatorias::arreglo_entradas_partes));
    li(c, s0, reg(c, v0) + reg(c, s2));
    c.r[s5].d[0] = ld16(reg(c, s0) + 66u);
    c.budget -= 20;
    if (c.r[s5].d[0] == c.r[v1].d[0]) {
        c.r[v1].d[0] = ld16(reg(c, s0) + 64u);
        c.r[a1].d[0] = c.r[s0].d[0];
        li(c, a0, sp0 + 544u);
        li(c, v0, reg(c, v1) << 4);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 4);
        li(c, v0, reg(c, s1) + reg(c, v0));
        c.budget -= 9;
        li(c, a2, reg(c, v0) + 64u); CALL(fn::vec4_transform_mat4_003239D0, 0x002631A4u);
        ld128(align16(sp0 + 544u), c.r[v0]);
        li(c, a0, sp0 + 176u);
        st128(align16(sp0 + 944u), c.r[v0]);
        li(c, v0, ld32(reg(c, s4) + efecto_partes_aleatorias::arreglo_entradas_partes));
        li(c, v0, reg(c, v0) + reg(c, s2));
        c.r[v1].d[0] = ld16(reg(c, v0) + 64u);
        li(c, v0, reg(c, v1) << 4);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 4);
        li(c, v0, reg(c, s1) + reg(c, v0));
        c.budget -= 12;
        li(c, a1, reg(c, v0) + 64u); CALL(fn::mat4_copy_00137CA0, 0x002631D4u);
        c.budget -= 2;
        li(c, a0, sp0 + 176u); CALL(fn::get_address_at_offset_48_00145530, 0x002631DCu);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::vec4_set_origin_00145500, 0x002631E4u);
        li(c, a0, sp0 + 448u);
        c.budget -= 3;
        li(c, a1, sp0 + 176u); CALL(fn::mat4_copy_00137CA0, 0x002631F0u);
        li(c, v0, ld32(reg(c, s4) + efecto_partes_aleatorias::arreglo_entradas_partes));
        li(c, a0, sp0 + 512u);
        li(c, a2, sp0 + 448u);
        li(c, v0, reg(c, v0) + reg(c, s2));
        c.budget -= 6;
        li(c, a1, reg(c, v0) + 32u); CALL(fn::vec4_transform_mat4_003239D0, 0x00263208u);
        ld128(align16(sp0 + 512u), c.r[v0]);
        c.budget -= 3;
        st128(align16(sp0 + 928u), c.r[v0]);
        YIELD_AT(0x00262EB8u);
    } else {
        c.r[a1].d[0] = ld16(reg(c, s0) + 64u);
        c.f[20] = ld32(reg(c, s0) + 68u);
        li(c, v0, ld32(reg(c, s4) + efecto_partes_aleatorias::arreglo_entradas_partes));
        li(c, a0, sp0 + 832u);
        li(c, v1, reg(c, a1) << 4);
        li(c, v1, reg(c, v1) + reg(c, a1));
        li(c, a1, reg(c, v0) + reg(c, s2));
        li(c, v0, reg(c, v1) << 4);
        li(c, v0, reg(c, s1) + reg(c, v0));
        c.f[22] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
        c.budget -= 12;
        li(c, a2, reg(c, v0) + 64u); CALL(fn::vec4_transform_mat4_003239D0, 0x00262D6Cu);
        c.f[12] = c.f[20];
        li(c, a0, sp0 + 848u);
        c.budget -= 4;
        li(c, a1, sp0 + 832u); CALL(fn::vec4_scale_00323B10, 0x00262D7Cu);
        c.r[v1].d[0] = c.r[s5].d[0] & 65535ull;
        li(c, a1, reg(c, s0) + 16u);
        li(c, v0, reg(c, v1) << 4);
        li(c, a0, sp0 + 800u);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 4);
        li(c, v0, reg(c, s1) + reg(c, v0));
        c.budget -= 9;
        li(c, a2, reg(c, v0) + 64u); CALL(fn::vec4_transform_mat4_003239D0, 0x00262DA0u);
        li(c, a0, sp0 + 816u);
        li(c, a1, sp0 + 800u);
        c.budget -= 4;
        c.f[12] = c.f[22]; CALL(fn::vec4_scale_00323B10, 0x00262DB0u);
        li(c, a0, sp0 + 864u);
        li(c, a1, sp0 + 848u);
        c.budget -= 4;
        li(c, a2, sp0 + 816u); CALL(fn::vec4_add_00323C30, 0x00262DC0u);
        ld128(align16(sp0 + 864u), c.r[v0]);
        li(c, a0, sp0 + 240u);
        st128(align16(sp0 + 944u), c.r[v0]);
        li(c, v0, ld32(reg(c, s4) + efecto_partes_aleatorias::arreglo_entradas_partes));
        li(c, v0, reg(c, v0) + reg(c, s2));
        c.r[v1].d[0] = ld16(reg(c, v0) + 66u);
        li(c, v0, reg(c, v1) << 4);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 4);
        li(c, v0, reg(c, s1) + reg(c, v0));
        c.budget -= 12;
        li(c, a1, reg(c, v0) + 64u); CALL(fn::mat4_copy_00137CA0, 0x00262DF0u);
        c.budget -= 2;
        li(c, a0, sp0 + 240u); CALL(fn::get_address_at_offset_48_00145530, 0x00262DF8u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::vec4_set_origin_00145500, 0x00262E00u);
        li(c, a0, sp0 + 576u);
        c.budget -= 3;
        li(c, a1, sp0 + 240u); CALL(fn::mat4_copy_00137CA0, 0x00262E0Cu);
        li(c, v0, ld32(reg(c, s4) + efecto_partes_aleatorias::arreglo_entradas_partes));
        li(c, a0, sp0 + 304u);
        li(c, v0, reg(c, v0) + reg(c, s2));
        c.r[v1].d[0] = ld16(reg(c, v0) + 64u);
        li(c, v0, reg(c, v1) << 4);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 4);
        li(c, v0, reg(c, s1) + reg(c, v0));
        c.budget -= 10;
        li(c, a1, reg(c, v0) + 64u); CALL(fn::mat4_copy_00137CA0, 0x00262E34u);
        c.budget -= 2;
        li(c, a0, sp0 + 304u); CALL(fn::get_address_at_offset_48_00145530, 0x00262E3Cu);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::vec4_set_origin_00145500, 0x00262E44u);
        li(c, a0, sp0 + 672u);
        c.budget -= 3;
        li(c, a1, sp0 + 304u); CALL(fn::mat4_copy_00137CA0, 0x00262E50u);
        li(c, v0, ld32(reg(c, s4) + efecto_partes_aleatorias::arreglo_entradas_partes));
        li(c, a0, sp0 + 736u);
        li(c, a2, sp0 + 672u);
        li(c, v0, reg(c, v0) + reg(c, s2));
        c.budget -= 6;
        li(c, a1, reg(c, v0) + 32u); CALL(fn::vec4_transform_mat4_003239D0, 0x00262E68u);
        c.f[12] = c.f[20];
        li(c, a0, sp0 + 752u);
        c.budget -= 4;
        li(c, a1, sp0 + 736u); CALL(fn::vec4_scale_00323B10, 0x00262E78u);
        li(c, v0, ld32(reg(c, s4) + efecto_partes_aleatorias::arreglo_entradas_partes));
        li(c, a0, sp0 + 640u);
        li(c, a2, sp0 + 576u);
        li(c, v0, reg(c, v0) + reg(c, s2));
        c.budget -= 6;
        li(c, a1, reg(c, v0) + 48u); CALL(fn::vec4_transform_mat4_003239D0, 0x00262E90u);
        c.f[12] = c.f[22];
        li(c, a0, sp0 + 656u);
        c.budget -= 4;
        li(c, a1, sp0 + 640u); CALL(fn::vec4_scale_00323B10, 0x00262EA0u);
        li(c, a0, sp0 + 768u);
        li(c, a1, sp0 + 752u);
        c.budget -= 4;
        li(c, a2, sp0 + 656u); CALL(fn::vec4_add_00323C30, 0x00262EB0u);
        ld128(align16(sp0 + 768u), c.r[v0]);
        st128(align16(sp0 + 928u), c.r[v0]);
        c.budget -= 2;
    }
    li(c, v0, sp0 + 956u);
    c.f[1] = ld32(reg(c, gp) - 30996u);
    li(c, a0, sp0 + 928u);
    c.f[0] = ld32(reg(c, gp) - 30992u);
    st32(reg(c, v0), c.f[1]);
    li(c, v0, sp0 + 940u);
    c.budget -= 8;
    st32(reg(c, v0), c.f[0]); CALL(fn::vec3_normalize_00323F00, 0x00262ED8u);
    li(c, v0, sp0 + 980u);
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.f[3] = ld32(reg(c, v0));
    li(c, a0, sp0 + 432u);
    c.f[2] = ld32(reg(c, s6));
    c.f[5] = ld32(sp0 + 976u);
    c.f[4] = ld32(sp0 + 944u);
    c.f[0] = ld32(reg(c, s7));
    li(c, v0, sp0 + 984u);
    c.f[1] = ld32(reg(c, v0));
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    li(c, v0, sp0 + 444u);
    st32(reg(c, v0), reg(c, v1));
    li(c, v0, sp0 + 436u);
    st32(reg(c, v0), c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    li(c, v0, sp0 + 440u);
    st32(sp0 + 432u, c.f[4]);
    c.budget -= 21;
    st32(reg(c, v0), c.f[0]); CALL(fn::vec3_normalize_00323F00, 0x00262F2Cu);
    li(c, v0, sp0 + 916u);
    c.r[v1].sd[0] = sx(f32(1.0f));
    st32(reg(c, v0), 0u);
    c.f[1] = ld32(sp0 + 944u);
    li(c, v0, sp0 + 924u);
    st32(sp0 + 912u, 0u);
    st32(reg(c, v0), reg(c, v1));
    c.f[6] = 0u;
    c.r[v0].sd[0] = sx(f32(0.5f));
    li(c, a0, sp0 + 960u);
    c.f[5] = reg(c, v0);
    li(c, a1, sp0 + 928u);
    c.f[2] = ld32(reg(c, s6));
    li(c, v0, sp0 + 920u);
    st32(reg(c, v0), 0u);
    c.f[0] = ld32(reg(c, s7));
    ld128(align16(sp0 + 432u), c.r[v0]);
    c.facc = fp::ee::add(c.fcr31, c.f[6], c.f[1]);
    st128(align16(sp0 + 912u), c.r[v0]);
    li(c, v0, sp0 + 916u);
    c.f[3] = ld32(reg(c, v0));
    c.f[4] = ld32(sp0 + 912u);
    li(c, v0, sp0 + 920u);
    c.f[1] = ld32(reg(c, v0));
    c.f[4] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[4]);
    c.facc = fp::ee::add(c.fcr31, c.f[6], c.f[2]);
    c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[3]);
    c.facc = fp::ee::add(c.fcr31, c.f[6], c.f[0]);
    st32(sp0 + 944u, c.f[4]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[1]);
    st32(reg(c, s6), c.f[2]);
    c.budget -= 33;
    st32(reg(c, s7), c.f[0]); CALL(fn::vec3_dot_00323DD0, 0x00262FB0u);
    c.f[1] = c.f[0] ^ fp::kSign;
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 6;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { YIELD_AT(0x00262CD0u); goto L_00262CD0; } }
    li(c, a0, ld32(reg(c, s4) + efecto_partes_aleatorias::arreglo_entradas_partes));
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[1]);
    c.r[v1].sd[0] = sx(f32(30.0f));
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[2] = reg(c, v1);
    c.f[23] = fp::ee::mul(c.fcr31, c.f[0], c.f[0]);
    li(c, v1, reg(c, a0) + reg(c, s2));
    c.f[1] = ld32(reg(c, v1) + 72u);
    c.f[0] = reg(c, v0);
    c.f[20] = c.f[23];
    c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[2]);
    c.budget -= 16;
    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]); CALL(fn::libm_sinf_0011D110, 0x00263008u);
    c.f[20] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
    li(c, a0, sp0 + 416u);
    li(c, a1, sp0 + 944u);
    c.budget -= 5;
    c.r[a2].d[0] = c.r[s8].d[0]; CALL(fn::vec4_transform_mat4_003239D0, 0x0026301Cu);
    li(c, v1, sp0 + 900u);
    c.r[a0].sd[0] = sx(f32(1.0f));
    st32(reg(c, v1), 0u);
    c.f[0] = 0u;
    li(c, v1, sp0 + 908u);
    st32(sp0 + 896u, 0u);
    st32(reg(c, v1), reg(c, a0));
    li(c, v1, sp0 + 904u);
    st32(reg(c, v1), 0u);
    ld128(align16(sp0 + 416u), c.r[v1]);
    st128(align16(sp0 + 896u), c.r[v1]);
    li(c, v1, sp0 + 908u);
    c.f[1] = ld32(reg(c, v1));
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 16;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { YIELD_AT(0x00262CD0u); goto L_00262CD0; } }
    c.r[v0].sd[0] = sx(f32(20.0f));
    c.r[v1].sd[0] = sx(f32(3.0f));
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
    c.f[22] = fp::ee::mul(c.fcr31, c.f[0], c.f[21]); CALL(fn::copy_three_words_from_source_001E0AA0, 0x0026309Cu);
    li(c, v0, ld32(reg(c, s4) + efecto_partes_aleatorias::buffer_sprites));
    c.r[a1].d[0] = c.r[s3].d[0];
    li(c, a2, sp0 + 1008u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_write_vec3_swapping_bank_0032F6A0, 0x002630B0u);
    li(c, v0, sp0 + 1004u);
    c.r[a1].d[0] = c.r[s3].d[0];
    st32(sp0 + 1000u, c.f[22]);
    li(c, a2, sp0 + 1000u);
    st32(reg(c, v0), c.f[22]);
    li(c, v0, ld32(reg(c, s4) + efecto_partes_aleatorias::buffer_sprites));
    c.budget -= 8;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_write_half_extents_0032F3E0, 0x002630D0u);
    c.r[v0].sd[0] = sx(f32(128.0f));
    li(c, a0, 255u);
    c.f[0] = reg(c, v0);
    c.r[v1].sd[0] = sx(0x4F000000u);
    st8(sp0 + 1048u, u8(reg(c, a0)));
    c.f[1] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]);
    li(c, v0, sp0 + 1049u);
    st8(reg(c, v0), u8(reg(c, a0)));
    li(c, v0, sp0 + 1050u);
    c.f[0] = reg(c, v1);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 14;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st8(reg(c, v0), u8(reg(c, a0)));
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
    c.r[a1].d[0] = c.r[s3].d[0];
    st8(reg(c, v0), u8(reg(c, v1)));
    li(c, a2, sp0 + 1048u);
    li(c, v0, ld32(reg(c, s4) + efecto_partes_aleatorias::buffer_sprites));
    c.budget -= 7;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_write_word_swapping_bank_0032F580, 0x00263150u);
    li(c, v0, ld32(reg(c, s4) + efecto_partes_aleatorias::buffer_sprites));
    c.r[a1].d[0] = c.r[s3].d[0];
    li(c, a2, reg(c, gp) - 30988u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x00263164u);
    li(c, v0, ld32(reg(c, s4) + efecto_partes_aleatorias::buffer_sprites));
    c.r[a1].d[0] = c.r[s3].d[0];
    li(c, a2, sp0 + 1052u);
    c.budget -= 5;
    li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_write_rotation_matrix_0032F0B0, 0x00263178u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x00262CD0u); goto L_00262CD0; } }
}

// FUN_002636E0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100380, 100480, 1022A0, 13D090, 13F910, 14F080, 153D10, 1AF5B0, 322CE0, 3239D0, 323F00. Evidencia: traduccion. Confianza: baja.
bool parts_build_sprites_from_model_triangles_002636E0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 816u); sp0 = reg(c, sp);
    st64(sp0 + 160u, c.r[ra].d[0]);
    st128(align16(sp0 + 144u), c.r[s8]);
    st128(align16(sp0 + 128u), c.r[s7]);
    st128(align16(sp0 + 112u), c.r[s6]);
    st128(align16(sp0 + 96u), c.r[s5]);
    c.r[v0].d[0] = ld16(sp0 + 814u);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 80u), c.r[s4]);
    c.r[a0].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 64u), c.r[s3]);
    st128(align16(sp0 + 48u), c.r[s2]);
    c.r[s3].d[0] = c.r[a2].d[0];
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    c.r[s8].d[0] = ld16(sp0 + 812u);
    st32(sp0, c.f[20]);
    st8(sp0 + 399u, u8(reg(c, a3)));
    c.budget -= 20;
    st16(sp0 + 304u, u16(reg(c, v0))); CALL(fn::model_get_node_array_at_8_0013D090, 0x00263730u);
    c.r[s2].d[0] = ld16(reg(c, v0) + 2u);
    c.r[a2].d[0] = 0ull;
    st32(sp0 + 392u, reg(c, v0));
    c.r[at].d[0] = 0ll < c.r[s2].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[at].d[0] == 0ull; c.r[a1].d[0] = 0ull;
        if (!t) {
            li(c, a0, ld32(reg(c, v0) + 8u));
            c.budget -= 1;
            { bool again;
            do {
                c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
                li(c, v0, reg(c, v1) << 1);
                li(c, v0, reg(c, v0) + reg(c, v1));
                li(c, v0, reg(c, v0) << 4);
                li(c, v0, reg(c, a0) + reg(c, v0));
                c.r[v0].d[0] = ld16(reg(c, v0) + 8u);
                c.r[v0].d[0] = c.r[v0].d[0] & 8ull;
                c.budget -= 9;
                if (c.r[v0].d[0] != 0ull) {
                    li(c, v0, reg(c, a2) + 1u);
                    c.r[a2].d[0] = c.r[v0].d[0] & 65535ull;
                    c.budget -= 2;
                }
                li(c, v0, reg(c, a1) + 1u);
                c.r[a1].d[0] = c.r[v0].d[0] & 65535ull;
                li(c, v0, ld32(sp0 + 392u));
                c.r[v0].d[0] = ld16(reg(c, v0) + 2u);
                c.r[v0].d[0] = c.r[a1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 7;
                again = c.r[v0].d[0] != 0ull;
                if (again) { YIELD_AT(0x0026374Cu); }
            } while (again); }
            c.budget -= 1;
        }
    }
    c.r[v0].d[0] = ld8(sp0 + 399u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[a2].d[0] & 65535ull;
        if (t) {
            c.r[v0].sd[0] = sx(0x003E0000u);
            li(c, a1, ld32(reg(c, v0) - 64u));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::model_find_part_by_32_bytes_0014F080, 0x00263A2Cu);
            c.r[s8].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v0].sd[0] = sx(0x003E0000u);
            li(c, a1, ld32(reg(c, v0) - 76u));
            c.budget -= 5;
            c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::model_find_part_by_32_bytes_0014F080, 0x00263A40u);
            c.budget -= 2;
            st16(sp0 + 304u, u16(reg(c, v0)));
            YIELD_AT(0x002637A4u);
        }
    }
    li(c, v0, ld32(sp0 + 392u));
    c.r[v1].d[0] = ld16(reg(c, v0) + 12u);
    li(c, v0, 3u);
    c.budget -= 5;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull;
    } else {
        c.budget -= 2;
        if (c.r[s1].d[0] == 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull;
        } else {
            c.r[v0].d[0] = c.r[s2].d[0] & 65535ull;
            st32(reg(c, s5) + efecto_partes_aleatorias::modelo_origen, reg(c, s3));
            c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            st32(sp0 + 256u, reg(c, v0));
            c.r[s2].d[0] = 0ull;
            c.budget -= 7;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s1].d[0] = 0ull;
                if (!t) {
                    { bool again;
                    do {
                        li(c, v0, ld32(sp0 + 392u));
                        c.r[a0].d[0] = c.r[s1].d[0] & 65535ull;
                        li(c, v1, reg(c, a0) << 1);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, v1, reg(c, v1) << 4);
                        li(c, v0, ld32(reg(c, v0) + 8u));
                        li(c, a0, reg(c, v0) + reg(c, v1));
                        c.r[v0].d[0] = ld16(reg(c, a0) + 8u);
                        c.r[v0].d[0] = c.r[v0].d[0] & 8ull;
                        c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                        c.budget -= 12;
                        if (c.r[v0].d[0] != 0ull) {
                            c.budget -= 2;
                            CALL(fn::get_triangle_count_by_primitive_type_00153D10, 0x00263A60u);
                            c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
                            c.budget -= 3;
                            { const bool t = 0ull == 0ull; li(c, s2, reg(c, s2) + reg(c, v0));  if (t) { YIELD_AT(0x0026380Cu); goto L_0026380C; } }
                        }
L_0026380C:;
                        li(c, v0, reg(c, s1) + 1u);
                        c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
                        li(c, v0, ld32(sp0 + 256u));
                        c.r[v0].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                        c.budget -= 6;
                        again = c.r[v0].d[0] != 0ull;
                        if (again) { YIELD_AT(0x002637DCu); }
                    } while (again); }
                }
            }
            c.r[v1].d[0] = ld16(reg(c, s5) + efecto_partes_aleatorias::maximo_sprites);
            c.r[at].d[0] = c.r[s2].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
            c.budget -= 4;
            if (c.r[at].d[0] != 0ull) {
                li(c, v0, 1u);
                st16(reg(c, s5) + efecto_partes_aleatorias::cantidad_sprites, u16(reg(c, s2)));
                c.budget -= 4;
                st32(sp0 + 368u, reg(c, v0));
            } else {
                mmi::divu(c, 0, reg(c, s2), reg(c, v1));
                st16(reg(c, s5) + efecto_partes_aleatorias::cantidad_sprites, u16(reg(c, v1)));
                c.r[v0].d[0] = c.lo.d[0];
                li(c, v0, reg(c, v0) + 1u);
                st32(sp0 + 368u, reg(c, v0));
                c.budget -= 6;
            }
            c.r[s1].d[0] = ld16(reg(c, s5) + efecto_partes_aleatorias::cantidad_sprites);
            c.r[s2].d[0] = 0ull;
            li(c, v0, reg(c, s1) << 2);
            li(c, v0, reg(c, v0) + reg(c, s1));
            li(c, v0, reg(c, v0) << 4);
            c.budget -= 7;
            li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x00263878u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];
                if (!t) {
                    c.r[a1].sd[0] = sx(0x00260000u);
                    c.r[t0].d[0] = c.r[s1].d[0];
                    li(c, s2, 1u);
                    c.r[a0].d[0] = c.r[s0].d[0];
                    li(c, a1, reg(c, a1) + 16448u);
                    c.r[a2].d[0] = 0ull;
                    c.budget -= 8;
                    li(c, a3, 80u); CALL(fn::construct_new_array_001022A0, 0x002638A0u);
                    c.r[s0].d[0] = c.r[v0].d[0];
                    c.budget -= 1;
                }
            }
            st32(reg(c, s5) + efecto_partes_aleatorias::arreglo_entradas_partes, reg(c, s0));
            c.r[s1].d[0] = 0ull;
            li(c, v0, ld32(reg(c, s5) + efecto_partes_aleatorias::modelo_origen));
            li(c, s3, ld32(reg(c, v0) + 868u));
            c.r[s0].d[0] = ld16(reg(c, v0) + 866u);
            li(c, v0, reg(c, s0) << 6);
            c.budget -= 8;
            li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x002638C4u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; st32(sp0 + 364u, reg(c, v0));
                if (t) {
                    c.r[a1].sd[0] = sx(0x00180000u);
                    c.r[t0].d[0] = c.r[s0].d[0];
                    li(c, s1, 1u);
                    c.r[a0].d[0] = c.r[v0].d[0];
                    li(c, a1, reg(c, a1) - 17008u);
                    c.r[a2].d[0] = 0ull;
                    c.budget -= 8;
                    li(c, a3, 64u); CALL(fn::construct_new_array_001022A0, 0x00263A8Cu);
                    c.budget -= 2;
                    st32(sp0 + 364u, reg(c, v0));
                    YIELD_AT(0x002638CCu);
                }
            }
            li(c, v0, ld32(reg(c, s5) + efecto_partes_aleatorias::modelo_origen));
            c.r[v0].d[0] = ld16(reg(c, v0) + 866u);
            c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 5;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s4].d[0] = 0ull;
                if (t) {
                    li(c, s2, ld32(sp0 + 364u));
                    li(c, s0, sp0 + 560u);
                    li(c, s6, sp0 + 576u);
                    li(c, s7, sp0 + 592u);
                    c.r[s1].d[0] = c.r[s2].d[0];
                    c.budget -= 5;
                    { bool again;
                    do {
                        li(c, a0, sp0 + 544u);
                        c.budget -= 3;
                        c.r[a1].d[0] = c.r[s3].d[0]; CALL(fn::node_compute_inverse_matrix_208_through_parents_0013F910, 0x00263AB4u);
                        ld128(align16(sp0 + 544u), c.r[v0]);
                        li(c, s4, reg(c, s4) + 1u);
                        li(c, s3, reg(c, s3) + 272u);
                        st128(align16(reg(c, s2)), c.r[v0]);
                        ld128(align16(reg(c, s0)), c.r[v0]);
                        li(c, s2, reg(c, s2) + 64u);
                        st128(align16(reg(c, s1) + 16u), c.r[v0]);
                        ld128(align16(reg(c, s6)), c.r[v0]);
                        st128(align16(reg(c, s1) + 32u), c.r[v0]);
                        ld128(align16(reg(c, s7)), c.r[v0]);
                        st128(align16(reg(c, s1) + 48u), c.r[v0]);
                        li(c, v0, ld32(reg(c, s5) + efecto_partes_aleatorias::modelo_origen));
                        c.r[v0].d[0] = ld16(reg(c, v0) + 866u);
                        c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                        c.budget -= 16;
                        again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 64u);
                        if (again) { YIELD_AT(0x00263AA8u); }
                    } while (again); }
                    c.budget -= 2;
                    li(c, v0, ld32(sp0 + 256u));
                    YIELD_AT(0x002638E4u);
                } else {
                    li(c, v0, ld32(sp0 + 256u));
                    c.budget -= 1;
                }
            }
            c.r[s6].d[0] = 0ull;
            st32(sp0 + 336u, 0u);
            c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 5;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s7].d[0] = 0ull;  if (t) { goto L_002639F8; } }
            c.r[v0].d[0] = c.r[s8].d[0] & 65535ull;
            c.r[s4].d[0] = 0ull;
            st128(align16(sp0 + 240u), c.r[v0]);
            c.r[v0].d[0] = ld16(sp0 + 304u);
            c.r[v0].d[0] = c.r[v0].d[0];
            st128(align16(sp0 + 224u), c.r[v0]);
            c.budget -= 6;
L_00263910:;
            li(c, v0, ld32(sp0 + 392u));
            c.r[a0].d[0] = c.r[s7].d[0] & 65535ull;
            li(c, v1, reg(c, a0) << 1);
            li(c, v1, reg(c, v1) + reg(c, a0));
            li(c, v1, reg(c, v1) << 4);
            li(c, v0, ld32(reg(c, v0) + 8u));
            li(c, v0, reg(c, v0) + reg(c, v1));
            st32(sp0 + 320u, reg(c, v0));
            c.r[v0].d[0] = ld16(reg(c, v0) + 8u);
            c.r[v0].d[0] = c.r[v0].d[0] & 8ull;
            c.budget -= 12;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_002639E0; } }
            li(c, v0, ld32(sp0 + 320u));
            li(c, s2, ld32(reg(c, v0) + 12u));
            li(c, s0, reg(c, v0) + 36u);
            li(c, s1, ld32(reg(c, v0) + 16u));
            li(c, s3, ld32(reg(c, v0) + 28u));
            li(c, v0, ld32(reg(c, v0) + 32u));
            st128(align16(sp0 + 208u), c.r[v0]);
            li(c, v0, ld32(sp0 + 320u));
            c.r[v0].d[0] = ld16(reg(c, v0) + 2u);
            c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 12;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s8].d[0] = 0ull;  if (t) { goto L_002639E0; } }
            ld128(align16(sp0 + 208u), c.r[v0]);
            st32(sp0 + 288u, 0u);
            st32(sp0 + 272u, reg(c, v0));
            c.budget -= 4;
L_00263980:;
            li(c, v0, ld32(sp0 + 320u));
            li(c, v1, ld32(reg(c, v0) + 12u));
            c.r[v0].sd[0] = sx(f32(1.0f));
            c.f[0] = reg(c, v0);
            li(c, v0, ld32(sp0 + 288u));
            li(c, v0, reg(c, v1) + reg(c, v0));
            c.f[1] = ld32(reg(c, v0) + 12u);
            fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
            c.budget -= 10;
            { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00263AFC; } }
L_002639A8:;
            li(c, v0, ld32(sp0 + 288u));
            li(c, s8, reg(c, s8) + 1u);
            li(c, s3, reg(c, s3) + 4u);
            li(c, s2, reg(c, s2) + 16u);
            li(c, v0, reg(c, v0) + 16u);
            st32(sp0 + 288u, reg(c, v0));
            li(c, v0, ld32(sp0 + 272u));
            li(c, v0, reg(c, v0) + 8u);
            st32(sp0 + 272u, reg(c, v0));
            li(c, v0, ld32(sp0 + 320u));
            c.r[v0].d[0] = ld16(reg(c, v0) + 2u);
            c.r[v0].d[0] = c.r[s8].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 14;
            { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 8u);  if (t) { YIELD_AT(0x00263980u); goto L_00263980; } }
L_002639E0:;
            li(c, v0, reg(c, s7) + 1u);
            c.r[s7].d[0] = c.r[v0].d[0] & 65535ull;
            li(c, v0, ld32(sp0 + 256u));
            c.r[v0].d[0] = c.r[s7].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 6;
            { const bool t = c.r[v0].d[0] != 0ull;  if (t) { YIELD_AT(0x00263910u); goto L_00263910; } }
L_002639F8:;
            li(c, v0, ld32(sp0 + 336u));
            st16(reg(c, s5) + efecto_partes_aleatorias::cantidad_sprites, u16(reg(c, v0)));
            li(c, v0, ld32(sp0 + 364u));
            c.budget -= 5;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                li(c, a0, reg(c, v0) - 16u); CALL(fn::operator_delete_array_00100380, 0x00263A14u);
            }
            c.budget -= 2;
            li(c, v0, 1u);
            c.r[ra].d[0] = ld64(sp0 + 160u);
            ld128(align16(sp0 + 144u), c.r[s8]);
            c.f[20] = ld32(sp0);
            ld128(align16(sp0 + 128u), c.r[s7]);
            ld128(align16(sp0 + 112u), c.r[s6]);
            ld128(align16(sp0 + 96u), c.r[s5]);
            ld128(align16(sp0 + 80u), c.r[s4]);
            ld128(align16(sp0 + 64u), c.r[s3]);
            ld128(align16(sp0 + 48u), c.r[s2]);
            ld128(align16(sp0 + 32u), c.r[s1]);
            ld128(align16(sp0 + 16u), c.r[s0]);
            c.budget -= 13;
            RETURN_FRAME(816);
L_00263AFC:;
            c.budget -= 2;
            { const bool t = c.r[s6].d[0] != 0ull;  if (t) { goto L_00263EE0; } }
            c.r[v0].d[0] = ld8(sp0 + 399u);
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                c.r[v0].d[0] = ld8(reg(c, s3));
                li(c, v0, reg(c, s0) + reg(c, v0));
                c.r[v1].d[0] = ld8(reg(c, v0));
                ld128(align16(sp0 + 240u), c.r[v0]);
                c.budget -= 6;
                { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_00263EE0; } }
                ld128(align16(sp0 + 224u), c.r[v0]);
                c.budget -= 3;
                { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_00263EE0; } }
                c.r[v0].d[0] = ld8(reg(c, s3) + 1u);
                li(c, v0, reg(c, s0) + reg(c, v0));
                c.r[v1].d[0] = ld8(reg(c, v0));
                ld128(align16(sp0 + 240u), c.r[v0]);
                c.budget -= 6;
                { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_00263EE0; } }
                ld128(align16(sp0 + 224u), c.r[v0]);
                c.budget -= 3;
                { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_00263EE0; } }
            }
            ld128(align16(sp0 + 208u), c.r[v0]);
            c.budget -= 3;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00263EF8; } }
            c.r[v1].d[0] = ld8(reg(c, s3) + 1u);
            li(c, v0, 255u);
            c.budget -= 4;
            { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00263EF8; } }
            li(c, v0, reg(c, s0) + reg(c, v1));
            c.r[a1].d[0] = ld8(reg(c, s3));
            c.r[v0].d[0] = ld8(reg(c, v0));
            c.r[v1].sd[0] = sx(f32(1.0f));
            st128(align16(sp0 + 176u), c.r[v0]);
            c.r[v0].sd[0] = sx(f32(4096.0f));
            c.f[4] = reg(c, v0);
            li(c, v0, reg(c, s0) + reg(c, a1));
            c.r[v0].d[0] = ld8(reg(c, v0));
            st128(align16(sp0 + 192u), c.r[v0]);
            li(c, v0, sp0 + 788u);
            st32(sp0 + 784u, 0u);
            st32(reg(c, v0), 0u);
            li(c, v0, sp0 + 792u);
            st32(reg(c, v0), 0u);
            li(c, v0, sp0 + 796u);
            st32(reg(c, v0), reg(c, v1));
            ld128(align16(reg(c, s2)), c.r[v0]);
            st128(align16(sp0 + 784u), c.r[v0]);
            li(c, v0, sp0 + 780u);
            st32(sp0 + 768u, 0u);
            st32(reg(c, v0), reg(c, v1));
            li(c, v0, sp0 + 772u);
            st32(reg(c, v0), 0u);
            li(c, v0, sp0 + 776u);
            st32(reg(c, v0), 0u);
            ld128(align16(reg(c, s2)), c.r[v0]);
            st128(align16(sp0 + 768u), c.r[v0]);
            c.r[a2].sd[0] = i16(ld16(reg(c, s1) + 6u));
            c.r[a1].sd[0] = i16(ld16(reg(c, s1) + 4u));
            c.r[v1].sd[0] = i16(ld16(reg(c, s1) + 2u));
            c.r[v0].sd[0] = i16(ld16(reg(c, s1)));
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
            st32(reg(c, v0), c.f[3]);
            c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[4]);
            li(c, v0, sp0 + 760u);
            st32(reg(c, v0), c.f[2]);
            c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[4]);
            li(c, v0, sp0 + 756u);
            st32(reg(c, v0), c.f[1]);
            st32(sp0 + 752u, c.f[0]);
            c.r[a2].sd[0] = i16(ld16(reg(c, s1) + 6u));
            c.r[a1].sd[0] = i16(ld16(reg(c, s1) + 4u));
            c.r[v1].sd[0] = i16(ld16(reg(c, s1) + 2u));
            c.r[v0].sd[0] = i16(ld16(reg(c, s1)));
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
            st32(reg(c, v0), c.f[3]);
            c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[4]);
            li(c, v0, sp0 + 744u);
            st32(reg(c, v0), c.f[2]);
            c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[4]);
            li(c, v0, sp0 + 740u);
            st32(reg(c, v0), c.f[1]);
            li(c, v0, ld32(sp0 + 272u));
            st32(sp0 + 736u, c.f[0]);
            c.f[20] = ld32(reg(c, v0));
            c.budget -= 80;
            li(c, a0, sp0 + 672u); CALL(fn::mat4_set_identity_00322CE0, 0x00263CB4u);
            ld128(align16(sp0 + 192u), c.r[v0]);
            li(c, v1, sp0 + 672u);
            li(c, a0, sp0 + 608u);
            c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
            li(c, a1, reg(c, v0) << 6);
            li(c, v0, ld32(sp0 + 364u));
            li(c, a1, reg(c, v0) + reg(c, a1));
            ld128(align16(reg(c, a1)), c.r[v0]);
            st128(align16(reg(c, v1)), c.r[v0]);
            ld128(align16(reg(c, a1) + 16u), c.r[v0]);
            st128(align16(reg(c, v1) + 16u), c.r[v0]);
            ld128(align16(reg(c, a1) + 32u), c.r[v0]);
            st128(align16(reg(c, v1) + 32u), c.r[v0]);
            ld128(align16(reg(c, a1) + 48u), c.r[v0]);
            c.budget -= 16;
            st128(align16(reg(c, v1) + 48u), c.r[v0]); CALL(fn::mat4_set_identity_00322CE0, 0x00263CF4u);
            ld128(align16(sp0 + 176u), c.r[v0]);
            li(c, v1, sp0 + 608u);
            li(c, a0, sp0 + 480u);
            li(c, a2, sp0 + 672u);
            c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
            li(c, a1, reg(c, v0) << 6);
            li(c, v0, ld32(sp0 + 364u));
            li(c, a3, reg(c, v0) + reg(c, a1));
            ld128(align16(reg(c, a3)), c.r[v0]);
            li(c, a1, sp0 + 784u);
            st128(align16(reg(c, v1)), c.r[v0]);
            ld128(align16(reg(c, a3) + 16u), c.r[v0]);
            st128(align16(reg(c, v1) + 16u), c.r[v0]);
            ld128(align16(reg(c, a3) + 32u), c.r[v0]);
            st128(align16(reg(c, v1) + 32u), c.r[v0]);
            ld128(align16(reg(c, a3) + 48u), c.r[v0]);
            c.budget -= 18;
            st128(align16(reg(c, v1) + 48u), c.r[v0]); CALL(fn::vec4_transform_mat4_003239D0, 0x00263D3Cu);
            ld128(align16(sp0 + 480u), c.r[v0]);
            li(c, a0, sp0 + 464u);
            li(c, a1, sp0 + 768u);
            li(c, a2, sp0 + 608u);
            c.budget -= 6;
            st128(align16(sp0 + 784u), c.r[v0]); CALL(fn::vec4_transform_mat4_003239D0, 0x00263D54u);
            li(c, v0, sp0 + 452u);
            c.r[v1].sd[0] = sx(f32(1.0f));
            st32(reg(c, v0), 0u);
            li(c, a0, sp0 + 416u);
            li(c, v0, sp0 + 456u);
            st32(sp0 + 448u, 0u);
            st32(reg(c, v0), 0u);
            li(c, a1, sp0 + 752u);
            li(c, v0, sp0 + 460u);
            st32(sp0 + 432u, 0u);
            st32(reg(c, v0), reg(c, v1));
            li(c, a2, sp0 + 672u);
            li(c, v0, sp0 + 444u);
            ld128(align16(sp0 + 448u), c.r[a3]);
            st32(reg(c, v0), reg(c, v1));
            li(c, v0, sp0 + 436u);
            st32(reg(c, v0), 0u);
            li(c, v0, sp0 + 440u);
            st32(reg(c, v0), 0u);
            ld128(align16(sp0 + 464u), c.r[v0]);
            ld128(align16(sp0 + 432u), c.r[v1]);
            st128(align16(sp0 + 768u), c.r[v0]);
            li(c, v0, sp0 + 720u);
            st128(align16(reg(c, v0)), c.r[a3]);
            li(c, v0, sp0 + 656u);
            c.budget -= 27;
            st128(align16(reg(c, v0)), c.r[v1]); CALL(fn::vec4_transform_mat4_003239D0, 0x00263DC0u);
            ld128(align16(sp0 + 416u), c.r[v0]);
            li(c, a0, sp0 + 400u);
            li(c, a1, sp0 + 736u);
            li(c, a2, sp0 + 608u);
            c.budget -= 6;
            st128(align16(sp0 + 752u), c.r[v0]); CALL(fn::vec4_transform_mat4_003239D0, 0x00263DD8u);
            ld128(align16(sp0 + 400u), c.r[v0]);
            li(c, a0, sp0 + 752u);
            c.budget -= 4;
            st128(align16(sp0 + 736u), c.r[v0]); CALL(fn::vec3_normalize_00323F00, 0x00263DE8u);
            c.budget -= 2;
            li(c, a0, sp0 + 736u); CALL(fn::vec3_normalize_00323F00, 0x00263DF0u);
            ld128(align16(sp0 + 192u), c.r[v0]);
            ld128(align16(sp0 + 784u), c.r[a1]);
            c.r[a0].d[0] = c.r[v0].d[0] & 255ull;
            ld128(align16(sp0 + 176u), c.r[v0]);
            c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
            li(c, v0, ld32(reg(c, s5) + efecto_partes_aleatorias::arreglo_entradas_partes));
            li(c, v0, reg(c, v0) + reg(c, s4));
            st128(align16(reg(c, v0)), c.r[a1]);
            li(c, v0, ld32(reg(c, s5) + efecto_partes_aleatorias::arreglo_entradas_partes));
            ld128(align16(sp0 + 752u), c.r[a1]);
            li(c, v0, reg(c, v0) + reg(c, s4));
            st128(align16(reg(c, v0) + 32u), c.r[a1]);
            li(c, v0, ld32(reg(c, s5) + efecto_partes_aleatorias::arreglo_entradas_partes));
            li(c, v0, reg(c, v0) + reg(c, s4));
            st16(reg(c, v0) + 64u, u16(reg(c, a0)));
            li(c, v0, ld32(reg(c, s5) + efecto_partes_aleatorias::arreglo_entradas_partes));
            ld128(align16(sp0 + 768u), c.r[a0]);
            li(c, v0, reg(c, v0) + reg(c, s4));
            st128(align16(reg(c, v0) + 16u), c.r[a0]);
            li(c, v0, ld32(reg(c, s5) + efecto_partes_aleatorias::arreglo_entradas_partes));
            ld128(align16(sp0 + 736u), c.r[a0]);
            li(c, v0, reg(c, v0) + reg(c, s4));
            st128(align16(reg(c, v0) + 48u), c.r[a0]);
            li(c, v0, ld32(reg(c, s5) + efecto_partes_aleatorias::arreglo_entradas_partes));
            li(c, v0, reg(c, v0) + reg(c, s4));
            st16(reg(c, v0) + 66u, u16(reg(c, v1)));
            li(c, v0, ld32(reg(c, s5) + efecto_partes_aleatorias::arreglo_entradas_partes));
            li(c, v0, reg(c, v0) + reg(c, s4));
            st32(reg(c, v0) + 68u, c.f[20]);
            c.budget -= 30;
L_00263E68:;
            c.budget -= 2;
            CALL(fn::random_next_mt19937_001AF5B0, 0x00263E70u);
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
            li(c, v1, ld32(reg(c, s5) + efecto_partes_aleatorias::arreglo_entradas_partes));
            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
            c.f[0] = fp::ee::div(c.fcr31, c.f[3], c.f[2]);
            c.r[v0].sd[0] = sx(f32(180.0f));
            c.f[1] = reg(c, v0);
            li(c, v0, ld32(sp0 + 336u));
            c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[0]);
            li(c, v0, reg(c, v0) + 1u);
            st32(sp0 + 336u, reg(c, v0));
            li(c, v0, reg(c, v1) + reg(c, s4));
            li(c, s4, reg(c, s4) + 80u);
            st32(reg(c, v0) + 72u, c.f[0]);
            c.budget -= 16;
L_00263EE0:;
            li(c, v0, ld32(sp0 + 368u));
            li(c, s6, reg(c, s6) + 1u);
            c.budget -= 4;
            { const bool t = c.r[s6].d[0] != c.r[v0].d[0];  if (t) { YIELD_AT(0x002639A8u); goto L_002639A8; } }
            c.budget -= 2;
            { const bool t = 0ull == 0ull; c.r[s6].d[0] = 0ull;  if (t) { YIELD_AT(0x002639A8u); goto L_002639A8; } }
L_00263EF8:;
            li(c, v0, sp0 + 516u);
            st32(reg(c, v0), 0u);
            li(c, v1, 255u);
            c.r[v0].sd[0] = sx(f32(4096.0f));
            ld128(align16(reg(c, s2)), c.r[a2]);
            c.f[4] = reg(c, v0);
            st32(sp0 + 512u, 0u);
            st32(sp0 + 496u, 0u);
            li(c, v0, sp0 + 520u);
            st32(reg(c, v0), 0u);
            li(c, v0, sp0 + 524u);
            st32(reg(c, v0), 0u);
            li(c, v0, sp0 + 500u);
            ld128(align16(sp0 + 512u), c.r[a1]);
            st32(reg(c, v0), 0u);
            li(c, v0, sp0 + 504u);
            st32(reg(c, v0), 0u);
            li(c, v0, sp0 + 508u);
            st32(reg(c, v0), 0u);
            li(c, v0, ld32(reg(c, s5) + efecto_partes_aleatorias::arreglo_entradas_partes));
            ld128(align16(sp0 + 496u), c.r[a0]);
            li(c, v0, reg(c, v0) + reg(c, s4));
            st128(align16(reg(c, v0)), c.r[a2]);
            c.r[t1].sd[0] = i16(ld16(reg(c, s1) + 6u));
            c.r[t0].sd[0] = i16(ld16(reg(c, s1) + 4u));
            c.r[a3].sd[0] = i16(ld16(reg(c, s1) + 2u));
            c.r[a2].sd[0] = i16(ld16(reg(c, s1)));
            li(c, v0, ld32(reg(c, s5) + efecto_partes_aleatorias::arreglo_entradas_partes));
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
            st32(reg(c, v0), c.f[3]);
            c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[4]);
            li(c, v0, sp0 + 536u);
            st32(reg(c, v0), c.f[2]);
            c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[4]);
            li(c, v0, sp0 + 532u);
            st32(reg(c, v0), c.f[1]);
            st32(sp0 + 528u, c.f[0]);
            ld128(align16(sp0 + 528u), c.r[v0]);
            st128(align16(reg(c, a2) + 32u), c.r[v0]);
            c.r[a2].d[0] = ld8(reg(c, s3));
            li(c, v0, ld32(reg(c, s5) + efecto_partes_aleatorias::arreglo_entradas_partes));
            li(c, a2, reg(c, s0) + reg(c, a2));
            c.r[a2].d[0] = ld8(reg(c, a2));
            li(c, v0, reg(c, v0) + reg(c, s4));
            st16(reg(c, v0) + 64u, u16(reg(c, a2)));
            li(c, v0, ld32(reg(c, s5) + efecto_partes_aleatorias::arreglo_entradas_partes));
            li(c, v0, reg(c, v0) + reg(c, s4));
            st128(align16(reg(c, v0) + 16u), c.r[a1]);
            li(c, v0, ld32(reg(c, s5) + efecto_partes_aleatorias::arreglo_entradas_partes));
            li(c, v0, reg(c, v0) + reg(c, s4));
            st128(align16(reg(c, v0) + 48u), c.r[a0]);
            li(c, v0, ld32(reg(c, s5) + efecto_partes_aleatorias::arreglo_entradas_partes));
            li(c, v0, reg(c, v0) + reg(c, s4));
            c.budget -= 67;
            { const bool t = 0ull == 0ull; st16(reg(c, v0) + 66u, u16(reg(c, v1)));  if (t) { YIELD_AT(0x00263E68u); goto L_00263E68; } }
        }
    }
    c.r[ra].d[0] = ld64(sp0 + 160u);
    ld128(align16(sp0 + 144u), c.r[s8]);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 128u), c.r[s7]);
    ld128(align16(sp0 + 112u), c.r[s6]);
    ld128(align16(sp0 + 96u), c.r[s5]);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 13;
    RETURN_FRAME(816);
}

// FUN_0034BC20: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100270, 100380, 100480, 1022A0, 13D030, 13D0A0, 153FE0, 154110, 154CD0, 154D40, 159920, 159950, 1599B0, 1892C0, 3189D0, 322740, 322B90, 322C50, 322CE0; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool model_load_file_build_node_matrices_0034BC20(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 656u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    c.r[s6].d[0] = c.r[a2].d[0];
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    li(c, s0, ld32(reg(c, a0) + 12u));
    c.budget -= 17;
    li(c, a0, sp0 + 608u); CALL(fn::file_request_construct_00154D40, 0x0034BC64u);
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, s7, sp0 + 628u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, v0, sp0 + 624u);
    st32(reg(c, v0), reg(c, v1));
    li(c, s8, sp0 + 632u);
    li(c, v0, sp0 + 636u);
    st16(sp0 + 640u, u16(0u));
    st32(reg(c, v0), 0u);
    st16(sp0 + 642u, u16(0u));
    li(c, v0, 67u);
    st32(reg(c, s7), 0u);
    st32(reg(c, s8), 0u);
    c.r[v1].sd[0] = i8(ld8(reg(c, s0)));
    c.budget -= 16;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0]; c.r[s2].d[0] = 0ull;  if (t) { goto L_0034BF40; } }
    c.r[v1].sd[0] = i8(ld8(reg(c, s0) + 1u));
    li(c, v0, 77u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0034BF40; } }
    c.r[v1].sd[0] = i8(ld8(reg(c, s0) + 2u));
    li(c, v0, 80u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0034BF40; } }
    c.r[v1].sd[0] = i8(ld8(reg(c, s0) + 3u));
    li(c, v0, 83u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0034BF40; } }
    c.r[v0].d[0] = 1ull;
    c.budget -= 1;
L_0034BCD8:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, ld32(reg(c, s0) + 8u)); CALL(fn::memory_alloc_from_global_heap_00100270, 0x0034BCE8u);
        c.r[s2].d[0] = c.r[v0].d[0];
        c.r[a0].d[0] = c.r[s0].d[0];
        c.budget -= 4;
        c.r[a1].d[0] = c.r[s2].d[0]; CALL(fn::decompress_then_10f6e0_001892C0, 0x0034BCF8u);
        li(c, a0, sp0 + 608u);
        c.budget -= 3;
        c.r[a1].d[0] = c.r[s2].d[0]; CALL(fn::request_bind_header_00153FE0, 0x0034BD04u);
        c.budget -= 2;
        c.r[v0].d[0] = ld16(sp0 + 640u);
    } else {
        li(c, a1, ld32(reg(c, s4) + modelo_nodos_archivo::datos_archivo));
        c.budget -= 3;
        li(c, a0, sp0 + 608u); CALL(fn::request_bind_header_00153FE0, 0x0034BD18u);
        c.r[v0].d[0] = ld16(sp0 + 640u);
        c.budget -= 1;
    }
    st16(reg(c, s4) + modelo_nodos_archivo::cantidad_nodos, u16(reg(c, v0)));
    c.r[v0].d[0] = ld16(reg(c, s4) + modelo_nodos_archivo::cantidad_nodos);
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[s5].d[0] = 0ull;
        li(c, v0, reg(c, s0) << 1);
        li(c, v0, reg(c, v0) + reg(c, s0));
        li(c, v0, reg(c, v0) << 8);
        c.budget -= 7;
        li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x0034BD48u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0];
            if (!t) {
                c.r[a1].sd[0] = sx(0x00150000u);
                c.r[a2].sd[0] = sx(0x00150000u);
                c.r[t0].d[0] = c.r[s0].d[0];
                li(c, s5, 1u);
                c.r[a0].d[0] = c.r[s1].d[0];
                li(c, a1, reg(c, a1) - 6016u);
                li(c, a2, reg(c, a2) - 5744u);
                c.budget -= 9;
                li(c, a3, 768u); CALL(fn::construct_new_array_001022A0, 0x0034BD74u);
                c.r[s1].d[0] = c.r[v0].d[0];
                c.budget -= 1;
            }
        }
        st32(reg(c, s4) + modelo_nodos_archivo::lista_nodos, reg(c, s1));
        c.r[v0].d[0] = ld16(reg(c, s4) + modelo_nodos_archivo::cantidad_nodos);
        c.budget -= 4;
        li(c, a0, reg(c, v0) << 1); CALL(fn::operator_new_array_00100480, 0x0034BD88u);
        st32(reg(c, s4) + modelo_nodos_archivo::tabla_indices_nodos, reg(c, v0));
        c.budget -= 3;
        li(c, a0, sp0 + 544u); CALL(fn::mat4_set_identity_00322CE0, 0x0034BD94u);
        c.budget -= 2;
        li(c, a0, sp0 + 544u); CALL(fn::mat4_set_identity_00322CE0, 0x0034BD9Cu);
        c.budget -= 2;
        li(c, a0, sp0 + 352u); CALL(fn::identity_return_self_001599B0, 0x0034BDA4u);
        c.f[12] = ld32(reg(c, gp) - 29956u);
        c.budget -= 3;
        c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::rotation_matrix_about_x_00322C50, 0x0034BDB0u);
        c.r[a1].d[0] = c.r[v0].d[0];
        li(c, a0, sp0 + 416u);
        c.budget -= 4;
        li(c, a2, sp0 + 544u); CALL(fn::mat4_multiply_00322740, 0x0034BDC0u);
        li(c, a0, sp0 + 480u);
        c.budget -= 3;
        li(c, a1, sp0 + 416u); CALL(fn::mat4_copy_b_00159950, 0x0034BDCCu);
        c.r[a1].d[0] = c.r[v0].d[0];
        c.budget -= 3;
        li(c, a0, sp0 + 544u); CALL(fn::mat4_copy_plain_00159920, 0x0034BDD8u);
        c.budget -= 2;
        li(c, a0, sp0 + 160u); CALL(fn::identity_return_self_001599B0, 0x0034BDE0u);
        c.f[12] = ld32(reg(c, gp) - 29952u);
        c.budget -= 3;
        c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::rotation_matrix_about_z_00322B90, 0x0034BDECu);
        c.r[a1].d[0] = c.r[v0].d[0];
        li(c, a0, sp0 + 224u);
        c.budget -= 4;
        li(c, a2, sp0 + 544u); CALL(fn::mat4_multiply_00322740, 0x0034BDFCu);
        li(c, a0, sp0 + 288u);
        c.budget -= 3;
        li(c, a1, sp0 + 224u); CALL(fn::mat4_copy_b_00159950, 0x0034BE08u);
        c.r[a1].d[0] = c.r[v0].d[0];
        c.budget -= 3;
        li(c, a0, sp0 + 544u); CALL(fn::mat4_copy_plain_00159920, 0x0034BE14u);
        c.r[v0].d[0] = ld16(reg(c, s4) + modelo_nodos_archivo::cantidad_nodos);
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 4;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s5].d[0] = 0ull;
            if (!t) {
                { bool again;
                do {
                    li(c, v0, sp0 + 636u);
                    c.r[s0].d[0] = c.r[s5].d[0] & 65535ull;
                    li(c, v1, ld32(reg(c, v0)));
                    li(c, a0, reg(c, s0) << 1);
                    li(c, a2, ld32(reg(c, s7)));
                    li(c, a3, reg(c, s0) << 2);
                    li(c, a1, ld32(reg(c, s8)));
                    li(c, v0, ld32(reg(c, s4) + modelo_nodos_archivo::tabla_indices_nodos));
                    li(c, v1, reg(c, v1) + reg(c, a0));
                    li(c, a2, reg(c, a2) + reg(c, a3));
                    c.r[v1].d[0] = ld16(reg(c, v1));
                    li(c, a2, ld32(reg(c, a2)));
                    li(c, v0, reg(c, v0) + reg(c, a0));
                    li(c, s1, reg(c, a1) + reg(c, a2));
                    st16(reg(c, v0), u16(reg(c, v1)));
                    li(c, v0, ld32(reg(c, s1) + 12u));
                    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                    c.budget -= 19;
                    if (c.r[v0].d[0] == 0ull) {
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::lazy_start_0013D0A0, 0x0034BF50u);
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[a1].d[0] = ld16(reg(c, s3));  if (t) { YIELD_AT(0x0034BE74u); goto L_0034BE74; } }
                    }
                    c.r[a1].d[0] = ld16(reg(c, s3));
                    c.budget -= 1;
L_0034BE74:;
                    c.budget -= 2;
                    if (c.r[a1].d[0] != 0ull) {
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::set_entry_table_low_flag_bits_0013D030, 0x0034BE84u);
                    }
                    li(c, v0, reg(c, s0) << 1);
                    li(c, a2, 1u);
                    li(c, v1, reg(c, v0) + reg(c, s0));
                    c.r[a1].d[0] = c.r[s1].d[0];
                    li(c, v0, ld32(reg(c, s4) + modelo_nodos_archivo::lista_nodos));
                    li(c, s0, reg(c, v1) << 8);
                    li(c, a0, reg(c, v0) + reg(c, s0));
                    li(c, t9, ld32(reg(c, a0) + 12u));
                    li(c, t9, ld32(reg(c, t9) + 12u));
                    c.budget -= 11;
                    c.r[a3].d[0] = c.r[a2].d[0]; VCALL(0x0034BEB0u);
                    li(c, v0, ld32(reg(c, s4) + modelo_nodos_archivo::lista_nodos));
                    c.r[a1].d[0] = c.r[s6].d[0];
                    li(c, v0, reg(c, v0) + reg(c, s0));
                    li(c, a0, ld32(reg(c, v0)));
                    li(c, t9, ld32(reg(c, a0) + 276u));
                    li(c, t9, ld32(reg(c, t9) + 32u));
                    c.budget -= 8;
                    c.r[a2].d[0] = 0ull; VCALL(0x0034BED0u);
                    li(c, v1, ld32(reg(c, s4) + modelo_nodos_archivo::lista_nodos));
                    ld128(align16(sp0 + 544u), c.r[v0]);
                    li(c, v1, reg(c, v1) + reg(c, s0));
                    li(c, a0, ld32(reg(c, v1) + 4u));
                    st128(align16(reg(c, a0)), c.r[v0]);
                    li(c, v0, sp0 + 560u);
                    ld128(align16(reg(c, v0)), c.r[v0]);
                    st128(align16(reg(c, a0) + 16u), c.r[v0]);
                    li(c, v0, sp0 + 576u);
                    ld128(align16(reg(c, v0)), c.r[v0]);
                    st128(align16(reg(c, a0) + 32u), c.r[v0]);
                    li(c, v0, sp0 + 592u);
                    ld128(align16(reg(c, v0)), c.r[v0]);
                    c.budget -= 15;
                    st128(align16(reg(c, a0) + 48u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0034BF0Cu);
                    c.r[v0].d[0] = ld16(reg(c, s4) + modelo_nodos_archivo::cantidad_nodos);
                    li(c, v1, reg(c, s5) + 1u);
                    c.r[s5].d[0] = c.r[v1].d[0] & 65535ull;
                    c.r[v0].d[0] = c.r[s5].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 6;
                    again = c.r[v0].d[0] != 0ull;
                    if (again) { YIELD_AT(0x0034BE24u); }
                } while (again); }
            }
        }
        st8(reg(c, s4) + 20u, u8(0u));
        c.budget -= 1;
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::operator_delete_array_00100380, 0x0034BF30u);
    c.budget -= 2;
    c.r[v1].sd[0] = sx(0x004C0000u);
    li(c, v0, sp0 + 624u);
    li(c, v1, reg(c, v1) - 22960u);
    li(c, a0, sp0 + 608u);
    c.budget -= 5;
    st32(reg(c, v0), reg(c, v1)); CALL(fn::clear_fields_then_154ca0_00154110, 0x0034BF6Cu);
    li(c, a0, sp0 + 608u);
    c.budget -= 3;
    c.r[a1].d[0] = 0ull; CALL(fn::file_request_destruct_00154CD0, 0x0034BF78u);
    c.budget -= 2;
    YIELD_AT(0x0034BF38u);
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
    RETURN_FRAME(656);
L_0034BF40:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull;  if (t) { YIELD_AT(0x0034BCD8u); goto L_0034BCD8; } }
}
