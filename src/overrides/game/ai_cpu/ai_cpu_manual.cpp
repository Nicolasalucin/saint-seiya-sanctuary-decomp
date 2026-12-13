// Modulo ai_cpu: funciones a mano. Lo incluye overrides_manual.cpp; rango de direcciones y evidencia en config/modules.csv.

// FUN_00338890: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 28B1F0, 2B0C00, 2B0C30, 323E30; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00338890(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 288u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st64((sp0 + 160u), c.r[ra].d[0]);
    c.f[1] = reg(c, v0);
    st128((sp0 + 144u) & ~15u, c.r[s8]);
    st128((sp0 + 128u) & ~15u, c.r[s7]);
    st128((sp0 + 112u) & ~15u, c.r[s6]);
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    c.r[s5].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    c.f[0] = ld32((reg(c, gp) - 30112u));
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 20;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; li(c, s2, reg(c, s4) + 32u);
        if (!t) {
            c.budget -= 2;
            c.r[v0].sd[0] = sx(0x3F800000u);
        } else {
            c.f[1] = 0u;
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 5;
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[1] = c.f[0];
                c.budget -= 1;
            }
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.budget -= 1;
        }
    }
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 5;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        c.f[1] = c.f[0];
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0033892Cu | kUnwind; return true; }
    } else {
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 5;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.budget -= 2;
            c.f[1] = c.f[0];
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0033892Cu | kUnwind; return true; }
        }
    }
    st32((reg(c, s2)), c.f[1]);
    li(c, s6, sp0 + 276u);
    li(c, v0, ld32((reg(c, s5) + 80u)));
    li(c, s7, sp0 + 280u);
    c.r[s3].d[0] = 0ull + 0ull;
    li(c, s1, sp0 + 260u);
    li(c, s0, sp0 + 264u);
    li(c, s8, sp0 + 268u);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((sp0 + 272u) & ~15u, c.r[v0]);
    c.budget -= 10;
L_00338954:;
    c.r[v0].d[0] = c.r[s3].d[0] & 65535ull;
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, s4) + reg(c, v0));
    li(c, a0, ld32((reg(c, v0) + 4u)));
    c.budget -= 6;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_00338A40; } }
    c.budget -= 2;
    CALL(0x002B0C30u, 0x00338974u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00338A40; } }
    c.r[a1].d[0] = ld16((reg(c, v0) + 16816u));
    c.r[a0].sd[0] = sx(0x00480000u);
    li(c, a0, reg(c, a0) - 27296u);
    c.r[v1].d[0] = ld8((reg(c, v0) + 17621u));
    c.f[1] = 0u;
    li(c, a1, reg(c, a1) << 2);
    li(c, a0, reg(c, a0) + reg(c, a1));
    c.f[0] = ld32((reg(c, a0)));
    c.budget -= 10;
    { const bool t = c.r[v1].d[0] == 0ull; c.f[20] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);  if (t) { goto L_00338BF0; } }
    c.r[a0].d[0] = ld16((reg(c, v0) + 16820u));
    c.r[v1].sd[0] = sx(0x00480000u);
    li(c, v1, reg(c, v1) - 27248u);
    li(c, a0, reg(c, a0) << 2);
    li(c, v1, reg(c, v1) + reg(c, a0));
    c.f[0] = ld32((reg(c, v1)));
    c.budget -= 8;
    { const bool t = 0ull == 0ull; c.f[20] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);  if (t) { goto L_00338BF0; } }
L_003389C8:;
    c.f[1] = c.f[0];
    c.budget -= 2;
L_003389D0:;
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[2] = fp::ee::mul(c.fcr31, c.f[20], c.f[1]);
    c.f[1] = ld32((reg(c, s2)));
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 9;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        c.f[1] = c.f[0];
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00338A08u | kUnwind; return true; }
    } else {
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 5;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.budget -= 2;
            c.f[1] = c.f[0];
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00338A08u | kUnwind; return true; }
        }
    }
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 6;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        c.f[1] = c.f[0];
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00338A38u | kUnwind; return true; }
    } else {
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 5;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.budget -= 2;
            c.f[1] = c.f[0];
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00338A38u | kUnwind; return true; }
        } else {
            c.budget -= 1;
        }
    }
    st32((reg(c, s2)), c.f[1]);
    c.budget -= 2;
L_00338A40:;
    li(c, v0, reg(c, s3) + 1u);
    c.r[s3].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[s3].sd[0] < 3ll ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00338954u | kUnwind; return true; } goto L_00338954; } }
    c.r[v1].d[0] = ld16((reg(c, s5) + 16818u));
    li(c, v0, 0u + 273u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.f[2] = ld32((reg(c, gp) - 30108u));
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[1] = ld32((reg(c, s2)));
        c.f[0] = reg(c, v0);
        c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 9;
        if (!(c.fcr31 & kFpuCondition)) {
            c.budget -= 2;
            c.f[1] = c.f[0];
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00338A9Cu | kUnwind; return true; }
        } else {
            c.f[0] = 0u;
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 5;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.budget -= 2;
                c.f[1] = c.f[0];
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00338A9Cu | kUnwind; return true; }
            }
        }
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 6;
        if (!(c.fcr31 & kFpuCondition)) {
            c.budget -= 2;
            c.f[1] = c.f[0];
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00338AC8u | kUnwind; return true; }
        } else {
            c.f[0] = 0u;
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 5;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.budget -= 2;
                c.f[1] = c.f[0];
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00338AC8u | kUnwind; return true; }
            }
        }
        st32((reg(c, s2)), c.f[1]);
        c.budget -= 1;
    }
    c.f[0] = ld32((reg(c, s5) + 16872u));
    c.f[3] = 0u;
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[3]));
    c.budget -= 6;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[2] = ld32((reg(c, gp) - 30104u));
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[1] = ld32((reg(c, s2)));
        c.f[0] = reg(c, v0);
        c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 9;
        if (!(c.fcr31 & kFpuCondition)) {
            c.budget -= 2;
            c.f[1] = c.f[0];
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00338B14u | kUnwind; return true; }
        } else {
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[3]));
            c.budget -= 3;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.budget -= 2;
                c.f[1] = c.f[3];
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00338B14u | kUnwind; return true; }
            }
        }
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 6;
        if (!(c.fcr31 & kFpuCondition)) {
            c.budget -= 2;
            c.f[1] = c.f[0];
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00338B40u | kUnwind; return true; }
        } else {
            c.f[0] = 0u;
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 5;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.budget -= 2;
                c.f[1] = c.f[0];
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00338B40u | kUnwind; return true; }
            }
        }
        st32((reg(c, s2)), c.f[1]);
        c.budget -= 1;
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x002B0C00u, 0x00338B4Cu);
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    c.r[a1].d[0] = ld16((reg(c, v0) + 60u));
    c.budget -= 4;
    li(c, a0, reg(c, v1) + 1164u); CALL(0x0028B1F0u, 0x00338B5Cu);
    c.r[a0].d[0] = c.r[v0].d[0] << 48;
    li(c, v1, 0u - 1u);
    c.r[a0].d[0] = static_cast<std::uint64_t>(c.r[a0].sd[0] >> 48);
    c.budget -= 5;
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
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
    c.f[2] = ld32((reg(c, gp) - 30100u));
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[1] = ld32((reg(c, s2)));
    c.f[0] = reg(c, v1);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 9;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        c.f[1] = c.f[0];
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00338BA8u | kUnwind; return true; }
    } else {
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 5;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.budget -= 2;
            c.f[1] = c.f[0];
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00338BA8u | kUnwind; return true; }
        }
    }
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[0] = reg(c, v1);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 6;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        c.f[1] = c.f[0];
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00338BD4u | kUnwind; return true; }
    } else {
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 5;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.budget -= 2;
            c.f[1] = c.f[0];
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00338BD4u | kUnwind; return true; }
        }
    }
    st32((reg(c, s2)), c.f[1]);
    c.budget -= 3;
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
L_00338BF0:;
    li(c, t9, ld32((reg(c, v0) + 12u)));
    li(c, a0, sp0 + 192u);
    li(c, t9, ld32((reg(c, t9) + 60u)));
    c.budget -= 5;
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull; VCALL(0x00338C04u);
    li(c, v0, sp0 + 192u);
    c.r[a1].sd[0] = sx(0x3F800000u);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v1]);
    c.f[3] = ld32((reg(c, s6)));
    st32((sp0 + 256u), 0u);
    c.f[1] = ld32((reg(c, s7)));
    st32((reg(c, s1)), 0u);
    c.f[5] = ld32((sp0 + 272u));
    st32((reg(c, s0)), 0u);
    li(c, a0, sp0 + 176u);
    st32((reg(c, s8)), reg(c, a1));
    st128((sp0 + 256u) & ~15u, c.r[v1]);
    li(c, v0, sp0 + 188u);
    c.f[2] = ld32((reg(c, s1)));
    st32((reg(c, v0)), reg(c, a1));
    c.f[4] = ld32((sp0 + 256u));
    li(c, v0, sp0 + 180u);
    c.f[0] = ld32((reg(c, s0)));
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    st32((reg(c, v0)), c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    li(c, v0, sp0 + 184u);
    st32((sp0 + 176u), c.f[4]);
    c.budget -= 26;
    st32((reg(c, v0)), c.f[0]); CALL(0x00323E30u, 0x00338C6Cu);
    c.r[v0].sd[0] = sx(0x42F00000u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[2] = reg(c, v0);
    c.f[1] = reg(c, v1);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[2]);
    c.r[v0].sd[0] = sx(0x3F000000u);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 13;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003389D0u | kUnwind; return true; } goto L_003389D0; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x003389C8u | kUnwind; return true; } goto L_003389C8; } }
}

// ---- bloque 82 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// FUN_00338D60: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 28B1F0, 2B0C00, 2B0C30, 323E30; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00338D60(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 288u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st64((sp0 + 160u), c.r[ra].d[0]);
    c.f[1] = reg(c, v0);
    st128((sp0 + 144u) & ~15u, c.r[s8]);
    st128((sp0 + 128u) & ~15u, c.r[s7]);
    st128((sp0 + 112u) & ~15u, c.r[s6]);
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    c.r[s5].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    c.f[0] = ld32((reg(c, gp) - 30128u));
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 20;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; li(c, s2, reg(c, s4) + 28u);
        if (!t) {
            c.budget -= 2;
            c.r[v0].sd[0] = sx(0x3F800000u);
        } else {
            c.f[1] = 0u;
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 5;
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[1] = c.f[0];
                c.budget -= 1;
            }
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.budget -= 1;
        }
    }
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 5;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        c.f[1] = c.f[0];
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00338DFCu | kUnwind; return true; }
    } else {
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 5;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.budget -= 2;
            c.f[1] = c.f[0];
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00338DFCu | kUnwind; return true; }
        }
    }
    st32((reg(c, s2)), c.f[1]);
    li(c, s6, sp0 + 276u);
    li(c, v0, ld32((reg(c, s5) + 80u)));
    li(c, s7, sp0 + 280u);
    c.r[s3].d[0] = 0ull + 0ull;
    li(c, s1, sp0 + 260u);
    li(c, s0, sp0 + 264u);
    li(c, s8, sp0 + 268u);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    st128((sp0 + 272u) & ~15u, c.r[v0]);
    c.budget -= 10;
L_00338E24:;
    c.r[v0].d[0] = c.r[s3].d[0] & 65535ull;
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, s4) + reg(c, v0));
    li(c, a0, ld32((reg(c, v0) + 4u)));
    c.budget -= 6;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_00338F10; } }
    c.budget -= 2;
    CALL(0x002B0C30u, 0x00338E44u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00338F10; } }
    c.r[a1].d[0] = ld16((reg(c, v0) + 16816u));
    c.r[a0].sd[0] = sx(0x00480000u);
    li(c, a0, reg(c, a0) - 27376u);
    c.r[v1].d[0] = ld8((reg(c, v0) + 17621u));
    c.f[1] = 0u;
    li(c, a1, reg(c, a1) << 2);
    li(c, a0, reg(c, a0) + reg(c, a1));
    c.f[0] = ld32((reg(c, a0)));
    c.budget -= 10;
    { const bool t = c.r[v1].d[0] == 0ull; c.f[20] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);  if (t) { goto L_003390C0; } }
    c.r[a0].d[0] = ld16((reg(c, v0) + 16820u));
    c.r[v1].sd[0] = sx(0x00480000u);
    li(c, v1, reg(c, v1) - 27328u);
    li(c, a0, reg(c, a0) << 2);
    li(c, v1, reg(c, v1) + reg(c, a0));
    c.f[0] = ld32((reg(c, v1)));
    c.budget -= 8;
    { const bool t = 0ull == 0ull; c.f[20] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);  if (t) { goto L_003390C0; } }
L_00338E98:;
    c.f[1] = c.f[0];
    c.budget -= 2;
L_00338EA0:;
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[2] = fp::ee::mul(c.fcr31, c.f[20], c.f[1]);
    c.f[1] = ld32((reg(c, s2)));
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 9;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        c.f[1] = c.f[0];
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00338ED8u | kUnwind; return true; }
    } else {
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 5;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.budget -= 2;
            c.f[1] = c.f[0];
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00338ED8u | kUnwind; return true; }
        }
    }
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 6;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        c.f[1] = c.f[0];
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00338F08u | kUnwind; return true; }
    } else {
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 5;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.budget -= 2;
            c.f[1] = c.f[0];
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00338F08u | kUnwind; return true; }
        } else {
            c.budget -= 1;
        }
    }
    st32((reg(c, s2)), c.f[1]);
    c.budget -= 2;
L_00338F10:;
    li(c, v0, reg(c, s3) + 1u);
    c.r[s3].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[s3].sd[0] < 3ll ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00338E24u | kUnwind; return true; } goto L_00338E24; } }
    c.r[v1].d[0] = ld16((reg(c, s5) + 16818u));
    li(c, v0, 0u + 273u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.f[2] = ld32((reg(c, gp) - 30124u));
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[1] = ld32((reg(c, s2)));
        c.f[0] = reg(c, v0);
        c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 9;
        if (!(c.fcr31 & kFpuCondition)) {
            c.budget -= 2;
            c.f[1] = c.f[0];
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00338F6Cu | kUnwind; return true; }
        } else {
            c.f[0] = 0u;
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 5;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.budget -= 2;
                c.f[1] = c.f[0];
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00338F6Cu | kUnwind; return true; }
            }
        }
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 6;
        if (!(c.fcr31 & kFpuCondition)) {
            c.budget -= 2;
            c.f[1] = c.f[0];
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00338F98u | kUnwind; return true; }
        } else {
            c.f[0] = 0u;
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 5;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.budget -= 2;
                c.f[1] = c.f[0];
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00338F98u | kUnwind; return true; }
            }
        }
        st32((reg(c, s2)), c.f[1]);
        c.budget -= 1;
    }
    c.f[0] = ld32((reg(c, s5) + 16872u));
    c.f[3] = 0u;
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[3]));
    c.budget -= 6;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[2] = ld32((reg(c, gp) - 30120u));
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[1] = ld32((reg(c, s2)));
        c.f[0] = reg(c, v0);
        c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 9;
        if (!(c.fcr31 & kFpuCondition)) {
            c.budget -= 2;
            c.f[1] = c.f[0];
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00338FE4u | kUnwind; return true; }
        } else {
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[3]));
            c.budget -= 3;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.budget -= 2;
                c.f[1] = c.f[3];
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00338FE4u | kUnwind; return true; }
            }
        }
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 6;
        if (!(c.fcr31 & kFpuCondition)) {
            c.budget -= 2;
            c.f[1] = c.f[0];
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00339010u | kUnwind; return true; }
        } else {
            c.f[0] = 0u;
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 5;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.budget -= 2;
                c.f[1] = c.f[0];
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00339010u | kUnwind; return true; }
            }
        }
        st32((reg(c, s2)), c.f[1]);
        c.budget -= 1;
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull; CALL(0x002B0C00u, 0x0033901Cu);
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    c.r[a1].d[0] = ld16((reg(c, v0) + 60u));
    c.budget -= 4;
    li(c, a0, reg(c, v1) + 1164u); CALL(0x0028B1F0u, 0x0033902Cu);
    c.r[a0].d[0] = c.r[v0].d[0] << 48;
    li(c, v1, 0u - 1u);
    c.r[a0].d[0] = static_cast<std::uint64_t>(c.r[a0].sd[0] >> 48);
    c.budget -= 5;
    if (c.r[a0].d[0] == c.r[v1].d[0]) {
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
    c.f[2] = ld32((reg(c, gp) - 30116u));
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[1] = ld32((reg(c, s2)));
    c.f[0] = reg(c, v1);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 9;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        c.f[1] = c.f[0];
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00339078u | kUnwind; return true; }
    } else {
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 5;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.budget -= 2;
            c.f[1] = c.f[0];
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00339078u | kUnwind; return true; }
        }
    }
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[0] = reg(c, v1);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 6;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        c.f[1] = c.f[0];
        if (c.budget < 0 && preempt(c)) { c.pc = 0x003390A4u | kUnwind; return true; }
    } else {
        c.f[0] = 0u;
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 5;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.budget -= 2;
            c.f[1] = c.f[0];
            if (c.budget < 0 && preempt(c)) { c.pc = 0x003390A4u | kUnwind; return true; }
        }
    }
    st32((reg(c, s2)), c.f[1]);
    c.budget -= 3;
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
L_003390C0:;
    li(c, t9, ld32((reg(c, v0) + 12u)));
    li(c, a0, sp0 + 192u);
    li(c, t9, ld32((reg(c, t9) + 60u)));
    c.budget -= 5;
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull; VCALL(0x003390D4u);
    li(c, v0, sp0 + 192u);
    c.r[a1].sd[0] = sx(0x3F800000u);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v1]);
    c.f[3] = ld32((reg(c, s6)));
    st32((sp0 + 256u), 0u);
    c.f[1] = ld32((reg(c, s7)));
    st32((reg(c, s1)), 0u);
    c.f[5] = ld32((sp0 + 272u));
    st32((reg(c, s0)), 0u);
    li(c, a0, sp0 + 176u);
    st32((reg(c, s8)), reg(c, a1));
    st128((sp0 + 256u) & ~15u, c.r[v1]);
    li(c, v0, sp0 + 188u);
    c.f[2] = ld32((reg(c, s1)));
    st32((reg(c, v0)), reg(c, a1));
    c.f[4] = ld32((sp0 + 256u));
    li(c, v0, sp0 + 180u);
    c.f[0] = ld32((reg(c, s0)));
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    st32((reg(c, v0)), c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    li(c, v0, sp0 + 184u);
    st32((sp0 + 176u), c.f[4]);
    c.budget -= 26;
    st32((reg(c, v0)), c.f[0]); CALL(0x00323E30u, 0x0033913Cu);
    c.r[v0].sd[0] = sx(0x42B40000u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[2] = reg(c, v0);
    c.f[1] = reg(c, v1);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[2]);
    c.r[v0].sd[0] = sx(0x3F000000u);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 13;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00338EA0u | kUnwind; return true; } goto L_00338EA0; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00338E98u | kUnwind; return true; } goto L_00338E98; } }
}

// FUN_00339240: a1->+80 tiene un Vec4 en +48 que se guarda en la pila (w = 0 antes); pone +4..+12 de a0 en 0, llama a
// FUN_002B0C00(a1) y FUN_0027FF80(global, pila, u16 +60, a0 + 4, 3), a FUN_002B0C20(a1) y de nuevo FUN_0027FF80 con a0 + 16
// (pone +16..+24 en 0 antes), y a FUN_00338D60 y FUN_00338890 con (a0, a1, a2). Evidencia: traduccion. Confianza: baja.
bool object_fill_from_source_and_run(Cpu &c, std::uint32_t depth) {
    enter(c, 80, 48);
    li(c, v0, 0x3F800000u);
    save(c, s2, 32);
    save(c, s1, 16);
    move(c, s2, a0);
    save(c, s0, 0);
    move(c, s1, a1);
    const std::uint32_t t = reg(c, sp);
    li(c, v1, ld32(reg(c, a1) + 80u));
    move(c, s0, a2);
    st32(t + 76u, reg(c, v0));
    st32(t + 64u, 0u);
    st32(t + 68u, 0u);
    st32(t + 72u, 0u);
    ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
    st128((t + 64u) & ~15u, c.r[v0]);
    st32(reg(c, a0) + 4u, 0u);
    st32(reg(c, a0) + 8u, 0u);
    st32(reg(c, a0) + 12u, 0u);
    c.budget -= 21;
    move(c, a0, s1);
    CALL(0x002B0C00u, 0x00339294u);
    c.r[a2].d[0] = ld16(reg(c, v0) + 60u);
    li(c, a1, t + 64u);
    li(c, a0, ld32(reg(c, gp) - 28968u));
    li(c, a3, reg(c, s2) + 4u);
    c.budget -= 6;
    li(c, t0, 3u);
    CALL(0x0027FF80u, 0x003392ACu);
    st32(reg(c, s2) + 16u, 0u);
    move(c, a0, s1);
    st32(reg(c, s2) + 20u, 0u);
    c.budget -= 5;
    st32(reg(c, s2) + 24u, 0u);
    CALL(0x002B0C20u, 0x003392C0u);
    c.r[a2].d[0] = ld16(reg(c, v0) + 60u);
    li(c, a1, reg(c, sp) + 64u);
    li(c, a0, ld32(reg(c, gp) - 28968u));
    li(c, a3, reg(c, s2) + 16u);
    c.budget -= 6;
    li(c, t0, 3u);
    CALL(0x0027FF80u, 0x003392D8u);
    move(c, a0, s2);
    move(c, a1, s1);
    c.budget -= 4;
    move(c, a2, s0);
    CALL(0x00338D60u, 0x003392E8u);
    move(c, a0, s2);
    move(c, a1, s1);
    c.budget -= 4;
    move(c, a2, s0);
    CALL(0x00338890u, 0x003392F8u);
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 6;
    return leave(c, 80);
}

// FUN_0033E630: llama FUN_002B15F0(a0) y, si *(r+96) == 0 y s0 = *(a0+84) != 0, toma la Vec4 en *(*(s0+80)+48) y la Vec4 en
// *(*(FUN_002B15F0(a0)+80)+48) y compara con la FPU (mul, sub, madd) una suma de cuadrados (de (gp-30000) y dos diferencias de
// floats) con el cuadrado del float de 0x470000; si es menor llama FUN_001AF5B0 y, si su resultado % 100 < 10 (sin signo), llama
// FUN_002B15F0(a0), FUN_002B0A80(r, s0), FUN_002B15F0(a0) y FUN_0029CFF0(r) y devuelve 1; en los demas casos devuelve 0.
// Evidencia: traduccion. Confianza: baja.
bool ai_control_try_walk_0033E630(Cpu &c, std::uint32_t depth) {
    enter(c, 112, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    move(c, s2, a0);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    c.budget -= 8;
    li(c, s1, 0u);
    CALL(0x002B15F0u, 0x0033E650u);
    li(c, v0, ld32(reg(c, v0) + 96u));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        bool pre = true;
        li(c, s0, ld32(reg(c, s2) + ia_luchador::objetivo));
        c.budget -= 3;
        if (c.r[s0].d[0] != 0ull) {
            li(c, v0, ld32(reg(c, s0) + luchador::puntero_nodo));
            move(c, a0, s2);
            ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
            c.budget -= 5;
            st128((t + 80u) & ~15u, c.r[v0]);
            CALL(0x002B15F0u, 0x0033E684u);
            li(c, a1, ld32(reg(c, v0) + 80u));
            li(c, a0, 0x3F800000u);
            c.f[1] = ld32(reg(c, gp) - 30000u);
            li(c, v1, t + 68u);
            st32(t + 96u, 0u);
            c.f[4] = ld32(t + 80u);
            st32(t + 100u, 0u);
            c.f[2] = ld32(t + 88u);
            st32(t + 104u, 0u);
            st32(t + 108u, c.r[a0].w[0]);
            li(c, v0, 0x00470000u);
            st32(t + 76u, c.r[a0].w[0]);
            c.f[0] = ld32(reg(c, v0));
            st32(reg(c, v1), c.f[1]);
            c.f[1] = ld32(t + 68u);
            ld128((reg(c, a1) + 48u) & ~15u, c.r[v0]);
            c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[0]);
            c.facc = fp::ee::mul(c.fcr31, c.f[1], c.f[1]);
            st128((t + 96u) & ~15u, c.r[v0]);
            c.f[5] = ld32(t + 96u);
            c.f[3] = ld32(t + 104u);
            c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
            c.f[1] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
            c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[4]);
            st32(t + 72u, c.f[1]);
            c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[1]);
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 29;
            st32(t + 64u, c.f[4]);
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.budget -= 2;
                CALL(0x001AF5B0u, 0x0033E700u);
                li(c, v1, 100u);
                mmi::divu(c, 0, c.r[v0].w[0], c.r[v1].w[0]);
                c.r[v0].d[0] = c.hi.d[0];
                c.r[at].d[0] = c.r[v0].d[0] < 10ull ? 1ull : 0ull;
                c.budget -= 6;
                if (c.r[at].d[0] != 0ull) {
                    c.budget -= 2;
                    move(c, a0, s2);
                    CALL(0x002B15F0u, 0x0033E720u);
                    move(c, a0, v0);
                    c.budget -= 3;
                    move(c, a1, s0);
                    CALL(0x002B0A80u, 0x0033E72Cu);
                    c.budget -= 2;
                    move(c, a0, s2);
                    CALL(0x002B15F0u, 0x0033E734u);
                    c.budget -= 2;
                    move(c, a0, v0);
                    CALL(0x0029CFF0u, 0x0033E73Cu);
                    c.budget -= 2;
                    li(c, s1, 1u);
                }
            }
        }
        if (pre && c.budget < 0 && preempt(c)) {
            c.pc = 0x0033E65Cu | kUnwind;
            return true;
        }
    }
    c.budget -= 2;
    move(c, v0, s1);
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 6;
    return leave(c, 112);
}

// FUN_0033E9D0 ("distancia" es interpretacion): calcula en la pila (xyz) la diferencia entre el Vec4 +48 del objeto de +80 de a1... y otra posicion, y llama a
// vec3_length_00323E30 sobre ella. Evidencia: traduccion de 0x33E9D0 (llama a FUN_002B15F0 y a 0x323E30). Confianza: baja.
bool ai_control_distance_to_0033E9D0(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 64u);
    li(c, v0, ld32(reg(c, a1) + 80u));
    st64(reg(c, sp), c.r[ra].d[0]);
    ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
    c.budget -= 6;
    st128((reg(c, sp) + 32u) & ~15u, c.r[v0]);
    CALL(0x002B15F0u, 0x0033E9E8u);
    li(c, v1, ld32(reg(c, v0) + 80u));
    li(c, a1, 0x3F800000u);
    c.f[0] = ld32(reg(c, gp) - 30004u);
    st32(reg(c, sp) + 48u, 0u);
    st32(reg(c, sp) + 52u, 0u);
    c.f[2] = ld32(reg(c, sp) + 32u);
    st32(reg(c, sp) + 56u, 0u);
    c.f[1] = ld32(reg(c, sp) + 40u);
    st32(reg(c, sp) + 60u, reg(c, a1));
    li(c, a0, reg(c, sp) + 16u);
    ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
    li(c, v0, reg(c, sp) + 20u);
    st128((reg(c, sp) + 48u) & ~15u, c.r[v1]);
    st32(reg(c, v0), c.f[0]);
    c.f[3] = ld32(reg(c, sp) + 48u);
    st32(reg(c, sp) + 28u, reg(c, a1));
    c.f[0] = ld32(reg(c, sp) + 56u);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
    st32(reg(c, sp) + 16u, c.f[2]);
    c.budget -= 22;
    st32(reg(c, sp) + 24u, c.f[0]);
    CALL(0x00323E30u, 0x0033EA40u);
    restore_ra(c, 0);
    c.budget -= 3;
    return leave(c, 64);
}

// ---- bloque 20 ---------------------------------------------------------------------------------------------------------

// FUN_0033EA50: pide con FUN_002B15F0(a0) un objeto; si *(obj+96) == 0 y el u16 de obj + 16818 no es 3328..3331 y *(a0+84) != 0,
// vuelve a pedir ese objeto (obj2), copia a la pila el Vec4 de *(obj2+80)+48, arma tres vectores en la pila (sp+48 y sp+32 con
// las componentes x y z de dos Vec4 y sp+80 = (0, -1, 0, 1)) y llama FUN_00145610(*(obj2+80), sp+48, sp+32, sp+80); despues
// escribe en *(obj2+80)+52 el float leido de sp+68. Evidencia: traduccion. Confianza: baja.
bool object_update_from_pointer_chain(Cpu &c, std::uint32_t depth) {
    enter(c, 112, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    c.budget -= 5;
    move(c, s0, a0);
    CALL(0x002B15F0u, 0x0033EA64u);
    li(c, v1, ld32(reg(c, v0) + 96u));
    c.budget -= 3;
    unsigned extra_after = 0;
    if (c.r[v1].d[0] != 0ull) {
        extra_after = 2;
    } else {
        c.budget -= 2;
        move(c, a0, s0);
        CALL(0x002B15F0u, 0x0033EA80u);
        c.r[a0].d[0] = ld16(reg(c, v0) + 16818u);
        li(c, v1, 3331u);
        c.budget -= 4;
        bool skip = c.r[a0].d[0] == c.r[v1].d[0];
        for (std::uint32_t k = 3330u; !skip && k >= 3328u; --k) {
            li(c, v1, k);
            c.budget -= 3;
            skip = c.r[a0].d[0] == c.r[v1].d[0];
        }
        if (!skip) {
            li(c, v1, ld32(reg(c, s0) + 84u));
            c.budget -= 3;
            skip = c.r[v1].d[0] == 0ull;
        }
        if (skip) {
            extra_after = 1;
        } else {
            li(c, v0, ld32(reg(c, v1) + 80u));
            move(c, a0, s0);
            ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
            c.budget -= 5;
            st128((t + 96u) & ~15u, c.r[v0]);
            CALL(0x002B15F0u, 0x0033EAD4u);
            li(c, s0, ld32(reg(c, v0) + 80u));
            li(c, v1, 0x3F800000u);
            c.r[a0].sd[0] = static_cast<std::int32_t>(0xBF800000u);
            st32(t + 64u, 0u);
            c.f[1] = ld32(t + 96u);
            st32(t + 68u, 0u);
            c.f[0] = ld32(t + 104u);
            st32(t + 72u, 0u);
            st32(t + 76u, reg(c, v1));
            li(c, a1, t + 48u);
            li(c, a2, t + 32u);
            li(c, a3, t + 80u);
            st32(t + 84u, reg(c, a0));
            st32(t + 80u, 0u);
            move(c, a0, s0);
            st32(t + 88u, 0u);
            st32(t + 92u, reg(c, v1));
            ld128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
            st128((t + 64u) & ~15u, c.r[v0]);
            st32(t + 32u, c.f[1]);
            st32(t + 40u, c.f[0]);
            st32(t + 44u, reg(c, v1));
            c.f[1] = ld32(t + 64u);
            st32(t + 60u, reg(c, v1));
            c.f[0] = ld32(t + 72u);
            st32(t + 36u, 0u);
            st32(t + 52u, 0u);
            st32(t + 48u, c.f[1]);
            c.budget -= 30;
            st32(t + 56u, c.f[0]);
            CALL(0x00145610u, 0x0033EB4Cu);
            c.f[0] = ld32(t + 68u);
            c.budget -= 3;
            st32(reg(c, s0) + 52u, c.f[0]);
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x0033EA70u | kUnwind;
                return true;
            }
            extra_after = 2;
        }
    }
    c.budget -= extra_after;
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 3;
    return leave(c, 112);
}
