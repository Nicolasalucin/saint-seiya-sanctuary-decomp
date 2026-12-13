// Modulo dialogue: funciones a mano. Lo incluye overrides_manual.cpp; rango de direcciones y evidencia en config/modules.csv.

// ---- bloque 40 ---------------------------------------------------------------------------------------------------------

// FUN_00142660(a0, a1, a2, a3, t0): limpia campos de a0 (u8 +505, u32 +632/+636/+764, u16 +532/604/606/542/808, u16 +540 = 20, u16 +810 = 0xFFFF),
// r = FUN_00100590(8) (si r != 0 pone u32 *r = 0 y u16 *(r+4) = 0), *(a0+508) = r, copia *(a0+512) a **(a0+508), llama FUN_001448D0(a0+16, sp+112,
// sp+96, t0) con la Vec4 *a1 en sp+112 y los cuatro floats de *a2 en sp+96, u16 *(a0+604) = 50; si a3 != 0 guarda a3 en *(a0+512) y en **(a0+508)
// y llama (*(*(a0+768)+180))(a0, 0); luego FUN_00100590(16) -> *(a0+608) (si no es 0 pone cuatro u32 en 0); cuatro veces (i = 0..3) pone
// *(a0+776+4i) = 0 y *(a0+792+4i) = FUN_00100480(16); finalmente *(a0+644) = 0 y u8 *(a0+772) = *(a0+773) = 1. Evidencia: traduccion.
// Confianza: baja.
bool object_init_fields_and_allocate_slots(Cpu &c, std::uint32_t depth) {
    enter(c, 128, 80);
    li(c, v1, 20u);
    li(c, v0, 0u - 1u);
    save(c, s4, 64);
    save(c, s3, 48);
    move(c, s4, a0);
    save(c, s2, 32);
    move(c, s3, a1);
    save(c, s1, 16);
    move(c, s2, a2);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a3);
    const std::uint32_t o = reg(c, s4);
    st8(o + 505u, static_cast<std::uint8_t>(0u));
    move(c, s0, t0);
    st32(o + 636u, 0u);
    st32(o + 632u, 0u);
    st16(o + 532u, static_cast<std::uint16_t>(0u));
    st16(o + 604u, static_cast<std::uint16_t>(0u));
    st16(o + 606u, static_cast<std::uint16_t>(0u));
    st16(o + 540u, static_cast<std::uint16_t>(reg(c, v1)));
    st16(o + 542u, static_cast<std::uint16_t>(0u));
    st16(o + 808u, static_cast<std::uint16_t>(0u));
    st32(o + 764u, 0u);
    st16(o + 810u, static_cast<std::uint16_t>(reg(c, v0)));
    c.budget -= 27;
    li(c, a0, 8u);
    CALL(0x00100590u, 0x001426CCu);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        st32(reg(c, v0), 0u);
        c.budget -= 3;
        st16(reg(c, v0) + 4u, static_cast<std::uint16_t>(0u));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x001426D4u | kUnwind;
            return true;
        }
    }
    // 0x1426D4
    st32(o + 508u, reg(c, v0));
    c.f[3] = ld32(reg(c, s2) + 12u);
    li(c, t1, ld32(o + 512u));
    c.f[2] = ld32(reg(c, s2) + 8u);
    li(c, t0, ld32(o + 508u));
    c.f[1] = ld32(reg(c, s2) + 4u);
    ld128(reg(c, s3) & ~15u, c.r[v0]);
    c.f[0] = ld32(reg(c, s2));
    li(c, v1, 0x3F800000u);
    move(c, a3, s0);
    li(c, a0, o + 16u);
    li(c, a1, t + 112u);
    li(c, a2, t + 96u);
    st32(reg(c, t0), reg(c, t1));
    st32(t + 124u, reg(c, v1));
    st32(t + 96u, c.f[0]);
    st32(t + 112u, 0u);
    st32(t + 100u, c.f[1]);
    st32(t + 116u, 0u);
    st32(t + 104u, c.f[2]);
    st32(t + 120u, 0u);
    st32(t + 108u, c.f[3]);
    c.budget -= 24;
    st128((t + 112u) & ~15u, c.r[v0]);
    CALL(0x001448D0u, 0x00142734u);
    li(c, v0, 50u);
    c.budget -= 3;
    st16(o + 604u, static_cast<std::uint16_t>(reg(c, v0)));
    if (c.r[s1].d[0] != 0ull) {
        st32(o + 512u, reg(c, s1));
        move(c, a0, s4);
        li(c, v0, ld32(o + 508u));
        st32(reg(c, v0), reg(c, s1));
        li(c, t9, ld32(o + 768u));
        li(c, t9, ld32(reg(c, t9) + 180u));
        c.budget -= 8;
        li(c, a1, 0u);
        if (!jalv(c, 0x00142760u, depth)) return true;
    }
    c.budget -= 2;
    li(c, a0, 16u);
    CALL(0x00100590u, 0x00142768u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        st32(reg(c, v0), 0u);
        st32(reg(c, v0) + 4u, 0u);
        st32(reg(c, v0) + 8u, 0u);
        c.budget -= 5;
        st32(reg(c, v0) + 12u, 0u);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x00142770u | kUnwind;
            return true;
        }
    }
    // 0x142770
    st32(o + 608u, reg(c, v0));
    li(c, s1, 0u);
    move(c, s0, s4);
    c.budget -= 3;
    for (;;) {
        li(c, a0, 16u);
        c.budget -= 3;
        st32(reg(c, s0) + 776u, 0u);
        CALL(0x00100480u, 0x00142788u);
        li(c, s1, reg(c, s1) + 1u);
        st32(reg(c, s0) + 792u, reg(c, v0));
        c.r[v1].d[0] = c.r[s1].sd[0] < 4ll ? 1ull : 0ull;
        c.budget -= 5;
        li(c, s0, reg(c, s0) + 4u);
        if (c.r[v1].d[0] != 0ull) {
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x0014277Cu | kUnwind;
                return true;
            }
            continue;
        }
        break;
    }
    st32(o + 644u, 0u);
    li(c, v1, 1u);
    st8(o + 772u, static_cast<std::uint8_t>(reg(c, v1)));
    c.budget -= 5;
    st8(o + 773u, static_cast<std::uint8_t>(reg(c, v1)));
    restore_ra(c, 80);
    restore(c, s4, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 8;
    return leave(c, 128);
}

// ---- bloque 59 ---------------------------------------------------------------------------------------------------------

// FUN_00142E40(a0, a1, a2, a3): guarda los 16 bytes de *a2 en a0+432. Si a3 == 0: n = *(gp-29128); si n == 0, p = FUN_00100590(16) y, si p != 0, FUN_0014D940(p);
// luego FUN_0014D7B0(p, 128, 128, 0, 1) con *(gp-29132) = p (puesto antes de la llamada); *(gp-29128) = n + 1 (n releido tras esa llamada). Si a3 != 0: *(a0+420) = a3.
// Despues: w = *(a0+420) o, si es 0, *(gp-29132); FUN_0014CD50(a0+356, a1, w, a1, 0); *(a0+424) = 0; FUN_0014BFF0(a0); *(a0+160) = (a0 != 0 ? a0+356 : a0);
// *(*(a0+12)+8) = 1 (byte); FUN_0014C5C0(a0, a0+432); k = u16(trunc(*(a0+424) / 0.25)) (si el cociente es >= 2^31, como trunc(x - 2^31) | 0x80000000); con el indice 8*k:
// *(a0+172) = *(0x410000-10944+8k), *(a0+176) = *(0x410000-10940+8k), *(a0+180) = 24.0 + *(a0+172), *(a0+184) = 24.0 + *(a0+176), *(a0+164) = *(a0+168) = 24.0;
// (*(*(a0+8)+36))(a0). Sin valor de retorno propio. Evidencia: traduccion. Confianza: baja.
bool object_store_vec4_and_setup_slot(Cpu &c, std::uint32_t depth) {
    enter(c, 64, 48);
    ld128(reg(c, a2) & ~15u, c.r[v0]);
    save(c, s2, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    move(c, s1, a0);
    move(c, s0, a1);
    c.budget -= 10;
    st128((reg(c, s1) + 432u) & ~15u, c.r[v0]);
    bool from_path_a = false;
    if (c.r[a3].d[0] == 0ull) {
        from_path_a = true;
    } else {
        st32(reg(c, s1) + 420u, reg(c, a3));
        c.budget -= 1;
    }
    for (;;) {
        if (from_path_a) {
            li(c, v0, ld32(reg(c, gp) - 29128u));
            c.budget -= 3;
            if (reg(c, v0) == 0) {
                c.budget -= 2;
                li(c, a0, 16u);
                CALL(0x00100590u, 0x00142FBCu);
                c.budget -= 2;
                move(c, s2, v0);
                if (c.r[v0].d[0] != 0ull) {
                    c.budget -= 2;
                    move(c, a0, s2);
                    CALL(0x0014D940u, 0x00142FCCu);
                }
                li(c, a1, 128u);
                move(c, a0, s2);
                li(c, a3, 0u);
                move(c, a2, a1);
                li(c, t0, 1u);
                c.budget -= 7;
                st32(reg(c, gp) - 29132u, reg(c, s2));
                CALL(0x0014D7B0u, 0x00142FE8u);
                c.budget -= 2;
                li(c, v0, ld32(reg(c, gp) - 29128u));
                if (c.budget < 0 && preempt(c)) {
                    c.pc = 0x00142FA8u | kUnwind;
                    return true;
                }
            } else {
                li(c, v0, ld32(reg(c, gp) - 29128u));
                c.budget -= 1;
            }
            // 0x142FA8
            li(c, v0, reg(c, v0) + 1u);
            c.budget -= 3;
            st32(reg(c, gp) - 29128u, reg(c, v0));
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x00142E6Cu | kUnwind;
                return true;
            }
        }
        break;
    }
    // 0x142E6C
    li(c, a2, ld32(reg(c, s1) + 420u));
    c.budget -= 3;
    if (c.r[a2].d[0] == 0ull) {
        li(c, a2, ld32(reg(c, gp) - 29132u));
        li(c, a0, reg(c, s1) + 356u);
        c.budget -= 2;
    } else {
        c.budget -= 2;
        li(c, a0, reg(c, s1) + 356u);
    }
    move(c, a1, s0);
    move(c, a3, s0);
    c.budget -= 4;
    li(c, t0, 0u);
    CALL(0x0014CD50u, 0x00142E98u);
    move(c, a0, s1);
    c.budget -= 3;
    st32(reg(c, s1) + 424u, 0u);
    CALL(0x0014BFF0u, 0x00142EA4u);
    c.budget -= 2;
    move(c, v0, s1);
    if (c.r[s1].d[0] != 0ull) {
        li(c, v0, reg(c, s1) + 356u);
        c.budget -= 1;
    }
    st32(reg(c, s1) + 160u, reg(c, v0));
    li(c, v1, 1u);
    li(c, v0, ld32(reg(c, s1) + 12u));
    move(c, a0, s1);
    li(c, a1, reg(c, s1) + 432u);
    c.budget -= 7;
    st8(reg(c, v0) + 8u, static_cast<std::uint8_t>(reg(c, v1)));
    CALL(0x0014C5C0u, 0x00142ECCu);
    c.f[1] = ld32(reg(c, s1) + 424u);
    li(c, v1, 0x3E800000u);
    c.f[2] = reg(c, v1);
    li(c, v0, 0x4F000000u);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[2]);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 12;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        li(c, v0, 0x80000000u);
        c.f[0] = fp::cvt_w_s(c.f[0]);
        li(c, v1, c.f[0]);
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
        c.budget -= 7;
    } else {
        c.f[0] = fp::cvt_w_s(c.f[1]);
        li(c, v1, c.f[0]);
        c.budget -= 4;
        c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
    }
    // 0x142F28
    c.r[v0].d[0] = c.r[v1].d[0] & 65535ull;
    li(c, v1, 0x00410000u);
    li(c, a1, reg(c, v0) << 3);
    li(c, v1, reg(c, v1) - 10944u);
    li(c, v0, 0x00410000u);
    li(c, a0, reg(c, v1) + reg(c, a1));
    li(c, v0, reg(c, v0) - 10940u);
    li(c, v1, reg(c, v0) + reg(c, a1));
    c.f[2] = ld32(reg(c, a0));
    li(c, v0, 0x41C00000u);
    c.f[0] = ld32(reg(c, v1));
    c.f[1] = reg(c, v0);
    st32(reg(c, s1) + 172u, c.f[2]);
    st32(reg(c, s1) + 176u, c.f[0]);
    c.f[0] = ld32(reg(c, s1) + 172u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, s1) + 180u, c.f[0]);
    c.f[0] = ld32(reg(c, s1) + 176u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, s1) + 184u, c.f[0]);
    st32(reg(c, s1) + 164u, reg(c, v0));
    st32(reg(c, s1) + 168u, reg(c, v0));
    li(c, t9, ld32(reg(c, s1) + 8u));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 26;
    move(c, a0, s1);
    if (!jalv(c, 0x00142F90u, depth)) return true;
    c.budget -= 2;
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 64);
}

// FUN_001433B0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14C5C0, 15F010; 3 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_001433B0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
    c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
    st64((sp0 + 48u), c.r[ra].d[0]);
    li(c, v0, reg(c, v1) << 1);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    li(c, v0, reg(c, v0) + reg(c, v1));
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    li(c, a1, reg(c, v0) << 4);
    st128((sp0) & ~15u, c.r[s0]);
    li(c, a3, reg(c, v0) << 7);
    li(c, v1, ld32((reg(c, a0) + 484u)));
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    li(c, a2, ld32((reg(c, a0) + 480u)));
    li(c, v0, ld32((reg(c, a0) + 468u)));
    li(c, s0, reg(c, v1) + reg(c, a1));
    c.r[v1].d[0] = ld16((reg(c, s0) + 32u));
    li(c, v1, reg(c, v1) << 4);
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.r[v1].d[0] = ld16((reg(c, v0) + 8u));
    c.budget -= 21;
    { const bool t = c.r[v1].sd[0] < 0; li(c, s1, reg(c, a2) + reg(c, a3));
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
    c.r[v1].sd[0] = sx(0x3F000000u);
    c.f[0] = reg(c, v1);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    st32((reg(c, s1) + 172u), c.f[0]);
    c.r[v1].d[0] = ld16((reg(c, v0) + 10u));
    c.budget -= 8;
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
    c.r[v1].sd[0] = sx(0x3F000000u);
    c.f[0] = reg(c, v1);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    st32((reg(c, s1) + 176u), c.f[0]);
    c.r[v1].d[0] = ld16((reg(c, v0) + 12u));
    c.budget -= 8;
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
    c.r[v1].sd[0] = sx(0x3F000000u);
    c.f[0] = reg(c, v1);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    st32((reg(c, s1) + 180u), c.f[0]);
    c.r[v1].d[0] = ld16((reg(c, v0) + 14u));
    c.budget -= 8;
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
    c.r[v1].sd[0] = sx(0x3F000000u);
    c.f[0] = reg(c, v1);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    st32((reg(c, s1) + 184u), c.f[0]);
    c.r[v1].d[0] = ld16((reg(c, v0) + 4u));
    c.budget -= 8;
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
    st32((reg(c, s1) + 164u), c.f[0]);
    c.r[v1].d[0] = ld16((reg(c, v0) + 6u));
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
    st32((reg(c, s1) + 168u), c.f[0]);
    c.r[a0].sd[0] = sx(0x3F800000u);
    ld128((reg(c, s2) + 32u) & ~15u, c.r[v1]);
    c.f[3] = ld32((reg(c, s0) + 20u));
    st32((sp0 + 80u), 0u);
    c.f[5] = ld32((reg(c, s0) + 24u));
    c.f[1] = ld32((reg(c, s0) + 16u));
    st32((sp0 + 84u), 0u);
    st32((sp0 + 88u), 0u);
    li(c, a2, sp0 + 100u);
    st32((sp0 + 92u), reg(c, a0));
    c.f[6] = 0u;
    st32((sp0 + 76u), reg(c, a0));
    st128((sp0 + 80u) & ~15u, c.r[v1]);
    c.f[2] = ld32((sp0 + 84u));
    c.f[4] = ld32((sp0 + 88u));
    st32((sp0 + 108u), reg(c, a0));
    c.f[0] = ld32((sp0 + 80u));
    c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[3]);
    c.f[4] = fp::ee::add(c.fcr31, c.f[4], c.f[5]);
    c.f[3] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[4], c.f[6]);
    st32((sp0 + 104u), c.f[4]);
    st32((sp0 + 96u), c.f[3]);
    st32((reg(c, a2)), c.f[2]);
    c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v0) + 2u)));
    st32((sp0 + 72u), c.f[0]);
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, v0))));
    c.f[0] = ld32((reg(c, a2)));
    c.f[2] = reg(c, a0);
    c.f[1] = reg(c, v1);
    c.f[2] = fp::cvt_s_w(c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
    st32((sp0 + 68u), c.f[0]);
    c.f[0] = fp::cvt_s_w(c.f[1]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[3], c.f[0]);
    st32((sp0 + 64u), c.f[0]);
    ld128((sp0 + 64u) & ~15u, c.r[v1]);
    st128((sp0 + 96u) & ~15u, c.r[v1]);
    c.r[v0].d[0] = ld16((reg(c, v0) + 6u));
    c.budget -= 42;
    { const bool t = c.r[v0].sd[0] < 0; c.f[1] = ld32((reg(c, a2)));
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
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
    li(c, a1, sp0 + 96u);
    c.budget -= 5;
    st32((reg(c, a2)), c.f[0]); CALL(0x0014C5C0u, 0x00143668u);
    c.f[12] = ld32((reg(c, s2) + 204u));
    c.budget -= 3;
    li(c, a0, reg(c, s1) + 192u); CALL(0x0015F010u, 0x00143674u);
    li(c, t9, ld32((reg(c, s1) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x00143684u);
    li(c, v0, ld32((reg(c, s2) + 12u)));
    c.r[v0].d[0] = ld8((reg(c, v0) + 8u));
    c.budget -= 4;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].d[0] = ld8((reg(c, s0)));
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            li(c, a0, ld32((reg(c, s1) + 12u)));
            li(c, t9, ld32((reg(c, a0) + 16u)));
            li(c, t9, ld32((reg(c, t9) + 28u)));
            c.budget -= 5;
            c.r[a1].d[0] = 0ull + 0ull; VCALL(0x001436B4u);
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 48u));
            ld128((sp0 + 32u) & ~15u, c.r[s2]);
            ld128((sp0 + 16u) & ~15u, c.r[s1]);
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 5;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 112u);  c.pc = to; return true; }
        }
    }
    li(c, a0, ld32((reg(c, s1) + 12u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 5;
    li(c, a1, 0u + 1u); VCALL(0x001436D0u);
    c.budget -= 2;
    if (c.budget < 0 && preempt(c)) { c.pc = 0x001436B4u | kUnwind; return true; }
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 112u);  c.pc = to; return true; }
}

// FUN_00143960: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 14C5C0, 14CD50, 14D5C0, 1538E0; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00143960(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 192u); sp0 = reg(c, sp);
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
    c.r[s1].d[0] = c.r[a1].d[0] + 0ull;
    st16((reg(c, a0) + 472u), static_cast<std::uint16_t>(reg(c, a3)));
    st32((reg(c, a0) + 468u), reg(c, a2));
    c.budget -= 17;
    li(c, a0, 0u + 64u); CALL(0x00100590u, 0x001439A4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0014D5C0u, 0x001439B4u);
        }
    }
    c.r[a0].d[0] = c.r[s5].d[0] + 0ull;
    c.budget -= 3;
    st32((reg(c, s5) + 476u), reg(c, s0)); CALL(0x001538E0u, 0x001439C0u);
    li(c, a0, ld32((reg(c, s5) + 476u)));
    c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
    c.r[a2].d[0] = c.r[v0].d[0] + 0ull;
    li(c, a3, 0u - 1u);
    c.budget -= 6;
    c.r[t0].d[0] = 0ull + 0ull; CALL(0x0014CD50u, 0x001439D8u);
    c.r[s0].d[0] = ld16((reg(c, s5) + 472u));
    c.r[s1].d[0] = 0ull + 0ull;
    li(c, v0, reg(c, s0) << 1);
    li(c, v0, reg(c, v0) + reg(c, s0));
    li(c, v0, reg(c, v0) << 7);
    c.budget -= 7;
    li(c, a0, reg(c, v0) + 16u); CALL(0x00100480u, 0x001439F4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[a2].sd[0] = sx(0x00150000u);
            c.r[t0].d[0] = c.r[s0].d[0] + 0ull;
            li(c, s1, 0u + 1u);
            c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
            li(c, a1, reg(c, a1) - 15808u);
            li(c, a2, reg(c, a2) - 16208u);
            c.budget -= 9;
            li(c, a3, 0u + 384u); CALL(0x001022A0u, 0x00143A20u);
            c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 1;
        }
    }
    st32((reg(c, s5) + 480u), reg(c, s3));
    c.r[s1].d[0] = 0ull + 0ull;
    c.r[s0].d[0] = ld16((reg(c, s5) + 472u));
    li(c, v0, reg(c, s0) << 1);
    li(c, v0, reg(c, v0) + reg(c, s0));
    li(c, v0, reg(c, v0) << 4);
    c.budget -= 8;
    li(c, a0, reg(c, v0) + 16u); CALL(0x00100480u, 0x00143A44u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[a1].sd[0] = sx(0x00140000u);
            c.r[t0].d[0] = c.r[s0].d[0] + 0ull;
            li(c, s1, 0u + 1u);
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            li(c, a1, reg(c, a1) + 15248u);
            c.r[a2].d[0] = 0ull + 0ull;
            c.budget -= 8;
            li(c, a3, 0u + 48u); CALL(0x001022A0u, 0x00143A8Cu);
            c.budget -= 2;
            c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00143A4Cu | kUnwind; return true; }
        }
    }
    st32((reg(c, s5) + 484u), reg(c, s2));
    c.r[v1].d[0] = ld16((reg(c, s5) + 472u));
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s4].d[0] = 0ull + 0ull;
        if (t) {
            c.r[s2].d[0] = 0ull + 0ull;
            c.r[s1].d[0] = 0ull + 0ull;
            li(c, s0, sp0 + 180u);
            li(c, s6, sp0 + 184u);
            li(c, s7, sp0 + 188u);
            li(c, s8, sp0 + 164u);
            c.budget -= 6;
            { bool again;
            do {
                li(c, v0, ld32((reg(c, s5) + 480u)));
                li(c, s3, reg(c, v0) + reg(c, s2));
                li(c, t9, ld32((reg(c, s3) + 8u)));
                li(c, t9, ld32((reg(c, t9) + 20u)));
                c.budget -= 6;
                c.r[a0].d[0] = c.r[s3].d[0] + 0ull; VCALL(0x00143AC4u);
                li(c, v1, ld32((reg(c, s5) + 476u)));
                c.r[v0].sd[0] = sx(0x3F800000u);
                c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
                li(c, a1, sp0 + 176u);
                st32((reg(c, s3) + 160u), reg(c, v1));
                st32((reg(c, s3) + 172u), 0u);
                st32((reg(c, s3) + 180u), reg(c, v0));
                st32((reg(c, s3) + 176u), 0u);
                st32((reg(c, s3) + 184u), reg(c, v0));
                st32((reg(c, s7)), reg(c, v0));
                st32((sp0 + 176u), 0u);
                st32((reg(c, s0)), 0u);
                c.budget -= 14;
                st32((reg(c, s6)), 0u); CALL(0x0014C5C0u, 0x00143AFCu);
                li(c, t9, ld32((reg(c, s3) + 8u)));
                li(c, t9, ld32((reg(c, t9) + 36u)));
                c.budget -= 4;
                c.r[a0].d[0] = c.r[s3].d[0] + 0ull; VCALL(0x00143B0Cu);
                c.r[a0].sd[0] = sx(0x3F800000u);
                li(c, v1, sp0 + 168u);
                st32((reg(c, v1)), reg(c, a0));
                li(c, s4, reg(c, s4) + 1u);
                li(c, v1, sp0 + 172u);
                st32((sp0 + 160u), 0u);
                st32((reg(c, v1)), reg(c, a0));
                li(c, s2, reg(c, s2) + 384u);
                li(c, a0, ld32((reg(c, s5) + 484u)));
                st32((reg(c, s8)), 0u);
                ld128((sp0 + 160u) & ~15u, c.r[v1]);
                li(c, a0, reg(c, a0) + reg(c, s1));
                st8((reg(c, a0)), static_cast<std::uint8_t>(0u));
                st128((reg(c, a0) + 16u) & ~15u, c.r[v1]);
                st16((reg(c, a0) + 32u), static_cast<std::uint16_t>(0u));
                c.r[v1].d[0] = ld16((reg(c, s5) + 472u));
                c.r[v1].d[0] = c.r[s4].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                c.budget -= 19;
                again = c.r[v1].d[0] != 0ull; li(c, s1, reg(c, s1) + 48u);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00143AACu | kUnwind; return true; } }
            } while (again); }
            c.budget -= 2;
            li(c, v1, 0u + 1u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00143A64u | kUnwind; return true; }
        } else {
            li(c, v1, 0u + 1u);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    st8((reg(c, s5) + 464u), static_cast<std::uint8_t>(reg(c, v1)));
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 192u);  c.pc = to; return true; }
}

// FUN_001448D0: pone en el objeto a0 floats y bytes fijos (+408 = 0, +416, +420 = 0, +432 = 0, +436 = 36.0f, +440..+452 = 8.0f,
// +456, +460 = 0), arma en la pila los Vec4 (a2[0..3]) y (*a1) y llama a FUN_00153490(a0, sp + 32, sp + 16). Confianza: baja.
bool object_init_floats_and_call(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 48u);
    const std::uint32_t t = reg(c, sp);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x41000000u);
    st64(t, c.r[ra].d[0]);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x42100000u);
    st8(reg(c, a0) + 408u, 0);
    c.f[3] = ld32(reg(c, a2) + 12u);
    st32(reg(c, a0) + 416u, 0u);
    c.f[2] = ld32(reg(c, a2) + 8u);
    st32(reg(c, a0) + 420u, 0u);
    c.f[1] = ld32(reg(c, a2) + 4u);
    st32(reg(c, a0) + 440u, reg(c, v0));
    c.f[0] = ld32(reg(c, a2));
    st32(reg(c, a0) + 444u, reg(c, v0));
    st32(reg(c, a0) + 448u, reg(c, v0));
    st32(reg(c, a0) + 452u, reg(c, v0));
    st32(reg(c, a0) + 432u, 0u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x3F800000u);
    st32(reg(c, a0) + 436u, reg(c, v1));
    st32(reg(c, a0) + 456u, 0u);
    li(c, a2, t + 16u);
    st32(reg(c, a0) + 460u, 0u);
    st32(t + 44u, reg(c, v0));
    st32(t + 20u, c.f[1]);
    ld128(reg(c, a1) & ~15u, c.r[v0]);
    st32(t + 16u, c.f[0]);
    st32(t + 32u, 0u);
    st32(t + 24u, c.f[2]);
    st32(t + 36u, 0u);
    st32(t + 28u, c.f[3]);
    st32(t + 40u, 0u);
    st128((t + 32u) & ~15u, c.r[v0]);
    c.budget -= 33;
    li(c, a1, t + 32u);
    CALL(0x00153490u, 0x00144954u);
    restore_ra(c, 0);
    c.budget -= 3;
    return leave(c, 48);
}

// FUN_00144E40: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11D110, 11D270. Evidencia: traduccion. Confianza: baja.
bool vec_func_00144E40(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st64((sp0 + 64u), c.r[ra].d[0]);
    c.f[1] = reg(c, v1);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0] + 0ull;
    st32((sp0 + 12u), c.f[23]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    c.f[20] = c.f[12];
    fpu_compare(c, fp::key(c.f[20]) < fp::key(c.f[1]));
    c.budget -= 17;
    { const bool t = !(c.fcr31 & kFpuCondition); c.r[s0].d[0] = c.r[a2].d[0] + 0ull;
        if (t) {
            ld128((reg(c, s0)) & ~15u, c.r[v1]);
            st32((reg(c, s2)), 0u);
            st32((reg(c, s2) + 4u), 0u);
            st32((reg(c, s2) + 8u), 0u);
            st32((reg(c, s2) + 12u), c.f[1]);
            c.budget -= 7;
            st128((reg(c, s2)) & ~15u, c.r[v1]);
        } else {
            c.f[0] = 0u;
            fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[0]));
            c.budget -= 5;
            if ((c.fcr31 & kFpuCondition) != 0) {
                ld128((reg(c, s1)) & ~15u, c.r[v1]);
                st32((reg(c, s2)), c.f[0]);
                st32((reg(c, s2) + 4u), c.f[0]);
                st32((reg(c, s2) + 8u), c.f[0]);
                st32((reg(c, s2) + 12u), c.f[1]);
                c.budget -= 7;
                st128((reg(c, s2)) & ~15u, c.r[v1]);
            } else {
                c.f[1] = ld32((reg(c, s0) + 12u));
                c.f[0] = ld32((reg(c, s1) + 12u));
                fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
                c.budget -= 5;
                { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00144FDC; } }
                c.r[v1].d[0] = 0ull + 0ull;
                c.budget -= 1;
L_00144EB0:;
                c.budget -= 2;
                { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_00145038; } }
                c.r[v1].sd[0] = sx(0x3F800000u);
                st32((sp0 + 80u), 0u);
                c.f[21] = reg(c, v1);
                st32((sp0 + 92u), reg(c, v1));
                st32((sp0 + 84u), 0u);
                c.f[1] = ld32((reg(c, s1) + 4u));
                ld128((reg(c, s0)) & ~15u, c.r[v1]);
                c.f[3] = ld32((reg(c, s1)));
                st32((sp0 + 88u), 0u);
                c.f[5] = ld32((reg(c, s1) + 8u));
                c.f[7] = ld32((reg(c, s1) + 12u));
                c.f[8] = 0u;
                st128((sp0 + 80u) & ~15u, c.r[v1]);
                c.f[0] = ld32((sp0 + 84u));
                c.f[2] = ld32((sp0 + 80u));
                c.f[4] = ld32((sp0 + 88u));
                c.f[6] = ld32((sp0 + 92u));
                c.facc = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
                c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[2]);
                c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[4]);
                c.f[12] = fp::ee::madd(c.fcr31, c.facc, c.f[7], c.f[6]);
                fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[8]));
                c.budget -= 24;
                if (!(!(c.fcr31 & kFpuCondition))) {
                    c.f[12] = c.f[12] ^ fp::kSign;
                    c.f[21] = c.f[21] ^ fp::kSign;
                    c.budget -= 2;
                }
                c.r[v1].sd[0] = sx(0x3F7F0000u);
                c.r[v1].d[0] = c.r[v1].d[0] | 63858ull;
                c.f[0] = reg(c, v1);
                fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[0]));
                c.budget -= 7;
                if ((c.fcr31 & kFpuCondition) != 0) {
                    c.budget -= 2;
                    CALL(0x0011D270u, 0x00145060u);
                    c.f[23] = c.f[0];
                    c.budget -= 3;
                    c.f[12] = c.f[23]; CALL(0x0011D110u, 0x0014506Cu);
                    c.f[22] = c.f[0];
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    c.f[0] = reg(c, v0);
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
                    c.budget -= 7;
                    c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[23]); CALL(0x0011D110u, 0x00145088u);
                    c.f[12] = fp::ee::mul(c.fcr31, c.f[20], c.f[23]);
                    c.f[20] = fp::ee::div(c.fcr31, c.f[0], c.f[22]);
                    c.budget -= 7;
                    CALL(0x0011D110u, 0x001450A4u);
                    c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[22]);
                    c.budget -= 7;
                    c.f[21] = fp::ee::mul(c.fcr31, c.f[21], c.f[0]);
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x00144F50u | kUnwind; return true; }
                } else {
                    c.f[21] = fp::ee::mul(c.fcr31, c.f[21], c.f[20]);
                    c.r[v1].sd[0] = sx(0x3F800000u);
                    c.f[0] = reg(c, v1);
                    c.f[20] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
                    c.budget -= 5;
                }
                c.f[5] = ld32((reg(c, s0) + 12u));
                c.f[6] = ld32((reg(c, s1) + 12u));
                c.f[0] = ld32((reg(c, s0) + 8u));
                c.f[4] = ld32((reg(c, s1) + 8u));
                c.f[2] = ld32((reg(c, s0) + 4u));
                c.f[3] = ld32((reg(c, s1) + 4u));
                c.facc = fp::ee::mul(c.fcr31, c.f[21], c.f[5]);
                c.f[5] = fp::ee::madd(c.fcr31, c.facc, c.f[20], c.f[6]);
                c.facc = fp::ee::mul(c.fcr31, c.f[21], c.f[0]);
                c.f[0] = ld32((reg(c, s0)));
                c.f[1] = ld32((reg(c, s1)));
                c.f[4] = fp::ee::madd(c.fcr31, c.facc, c.f[20], c.f[4]);
                c.facc = fp::ee::mul(c.fcr31, c.f[21], c.f[2]);
                c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[20], c.f[3]);
                c.facc = fp::ee::mul(c.fcr31, c.f[21], c.f[0]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[20], c.f[1]);
                st32((reg(c, s2)), c.f[0]);
                st32((reg(c, s2) + 4u), c.f[2]);
                st32((reg(c, s2) + 8u), c.f[4]);
                c.budget -= 21;
                st32((reg(c, s2) + 12u), c.f[5]);
                c.r[ra].d[0] = ld64((sp0 + 64u));
                c.f[23] = ld32((sp0 + 12u));
                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                c.f[22] = ld32((sp0 + 8u));
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                c.f[21] = ld32((sp0 + 4u));
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.f[20] = ld32((sp0));
                c.budget -= 10;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
L_00144FDC:;
                c.f[1] = ld32((reg(c, s0)));
                c.f[0] = ld32((reg(c, s1)));
                fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
                c.budget -= 5;
                if ((c.fcr31 & kFpuCondition) == 0) {
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; c.r[v1].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00144EB0u | kUnwind; return true; } goto L_00144EB0; } }
                }
                c.f[1] = ld32((reg(c, s0) + 4u));
                c.f[0] = ld32((reg(c, s1) + 4u));
                fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
                c.budget -= 5;
                if ((c.fcr31 & kFpuCondition) == 0) {
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; c.r[v1].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00144EB0u | kUnwind; return true; } goto L_00144EB0; } }
                }
                c.f[1] = ld32((reg(c, s0) + 8u));
                c.f[0] = ld32((reg(c, s1) + 8u));
                fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
                c.budget -= 5;
                if ((c.fcr31 & kFpuCondition) == 0) {
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; c.r[v1].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00144EB0u | kUnwind; return true; } goto L_00144EB0; } }
                }
                c.budget -= 2;
                { const bool t = 0ull == 0ull; c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00144EB0u | kUnwind; return true; } goto L_00144EB0; } }
L_00145038:;
                ld128((reg(c, s1)) & ~15u, c.r[v1]);
                c.r[a0].sd[0] = sx(0x3F800000u);
                st32((reg(c, s2)), 0u);
                st32((reg(c, s2) + 4u), 0u);
                st32((reg(c, s2) + 8u), 0u);
                st32((reg(c, s2) + 12u), reg(c, a0));
                c.budget -= 8;
                st128((reg(c, s2)) & ~15u, c.r[v1]);
            }
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.f[20] = ld32((sp0));
    c.budget -= 10;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
}

// FUN_001450F0: *out = rotacion del cuaternion *q (a0 = out, a1 = q): la arma en una Mat4 de la pila con FUN_00323440,
// deja `out` en identidad (FUN_00322CE0) y copia la de la pila encima.
// Evidencia: traduccion de 0x1450F0. Confianza: media.
bool mat4_from_quaternion(Cpu &c, std::uint32_t depth) {
    enter(c, 96, 16);
    save(c, s0, 0);
    move(c, s0, a0);
    c.budget -= 6;
    li(c, a0, reg(c, sp) + 32u);
    CALL(0x00323440u, 0x00145108u);
    c.budget -= 2;
    move(c, a0, s0);
    CALL(0x00322CE0u, 0x00145110u);
    li(c, a0, reg(c, sp) + 32u);
    const Mat4 from{reg(c, a0)}, to{reg(c, s0)};
    for (unsigned i = 0; i < 4; ++i) {
        ld128(from.row(i).at & ~15u, c.r[v1]);
        st128(to.row(i).at & ~15u, c.r[v1]);
    }
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 13;
    return leave(c, 96);
}

// FUN_0015B7D0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 1363C0, 14AD90, 14C5F0, 14D7B0, 14D940, 15E640, 15E9E0, 15EA90, 15EB10, 25CAA0, 31A180, 31A290, 31C550, 321C40, 321E50, 3526C0, 3526F0; 3 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0015B7D0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.budget -= 7;
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull; CALL(0x003526C0u, 0x0015B7ECu);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, s1, c.f[0]);
    c.budget -= 4;
    CALL(0x003526F0u, 0x0015B7FCu);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, a0, 0u + 176u);
    st32((sp0 + 108u), reg(c, s1));
    st32((sp0 + 96u), 0u);
    st32((sp0 + 100u), 0u);
    li(c, v0, c.f[0]);
    c.budget -= 8;
    st32((sp0 + 104u), reg(c, v0)); CALL(0x00100590u, 0x0015B81Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            li(c, a1, ld32((reg(c, gp) - 28672u)));
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 4;
            li(c, a2, 0u + 256u); CALL(0x0015EB10u, 0x0015B834u);
        }
    }
    st32((reg(c, s0) + 24u), reg(c, s1));
    li(c, a0, ld32((reg(c, s0) + 24u)));
    c.budget -= 4;
    li(c, a1, sp0 + 96u); CALL(0x0015EA90u, 0x0015B844u);
    c.budget -= 2;
    li(c, a0, 0u + 176u); CALL(0x00100590u, 0x0015B84Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            li(c, a1, ld32((reg(c, gp) - 28672u)));
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 4;
            li(c, a2, 0u + 256u); CALL(0x0015EB10u, 0x0015B864u);
        }
    }
    st32((reg(c, s0) + 28u), reg(c, s1));
    li(c, a0, ld32((reg(c, s0) + 28u)));
    c.budget -= 4;
    li(c, a1, sp0 + 96u); CALL(0x0015EA90u, 0x0015B874u);
    c.budget -= 2;
    li(c, a0, 0u + 928u); CALL(0x00100590u, 0x0015B87Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            li(c, a1, ld32((reg(c, gp) - 28672u)));
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 4;
            c.r[a2].d[0] = 0ull | 57344ull; CALL(0x0015E9E0u, 0x0015B894u);
        }
    }
    st32((reg(c, s0) + 16u), reg(c, s1));
    li(c, a0, ld32((reg(c, s0) + 16u)));
    c.budget -= 4;
    li(c, a1, sp0 + 96u); CALL(0x0015E640u, 0x0015B8A4u);
    c.budget -= 2;
    li(c, a0, 0u + 304u); CALL(0x00100590u, 0x0015B8ACu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 1u); CALL(0x0014AD90u, 0x0015B8C0u);
        }
    }
    st32((reg(c, s0) + 20u), reg(c, s1));
    li(c, a0, ld32((reg(c, s0) + 20u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 20u)));
    c.budget -= 6;
    VCALL(0x0015B8D8u);
    li(c, v0, ld32((reg(c, s0) + 20u)));
    c.f[12] = 0u;
    st32((reg(c, v0) + 32u), 0u);
    li(c, v0, ld32((reg(c, s0) + 20u)));
    st32((reg(c, v0) + 36u), 0u);
    c.budget -= 7;
    li(c, a0, ld32((reg(c, s0) + 20u))); CALL(0x0014C5F0u, 0x0015B8F4u);
    st32((sp0 + 64u), 0u);
    st32((sp0 + 68u), 0u);
    st32((sp0 + 72u), 0u);
    st32((sp0 + 76u), 0u);
    ld128((sp0 + 64u) & ~15u, c.r[v1]);
    li(c, v0, ld32((reg(c, s0) + 20u)));
    st128((reg(c, v0) + 256u) & ~15u, c.r[v1]);
    c.f[0] = ld32((sp0 + 104u));
    li(c, v0, ld32((reg(c, s0) + 20u)));
    c.f[0] = fp::cvt_s_w(c.f[0]);
    st32((reg(c, v0) + 240u), c.f[0]);
    c.f[0] = ld32((sp0 + 108u));
    li(c, v0, ld32((reg(c, s0) + 20u)));
    c.f[0] = fp::cvt_s_w(c.f[0]);
    st32((reg(c, v0) + 244u), c.f[0]);
    li(c, a0, ld32((reg(c, s0) + 20u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 20;
    VCALL(0x0015B944u);
    li(c, a1, ld32((reg(c, s0) + 16u)));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 672u);
        c.budget -= 1;
    }
    li(c, a0, ld32((reg(c, s0) + 20u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 112u)));
    c.budget -= 5;
    VCALL(0x0015B968u);
    c.budget -= 2;
    li(c, a0, 0u + 496u); CALL(0x00100590u, 0x0015B970u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            li(c, a1, 0u + 64u);
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            li(c, a2, 0u + 128u);
            c.budget -= 5;
            c.r[a3].d[0] = c.r[a1].d[0] + 0ull; CALL(0x0031A290u, 0x0015BA20u);
            li(c, s1, reg(c, s2) + 240u);
            li(c, a1, 0u + 16u);
            li(c, a0, reg(c, s1) + 4u);
            c.r[a2].d[0] = 0ull + 0ull;
            c.budget -= 6;
            st32((reg(c, s2) + 240u), reg(c, a0)); CALL(0x00321E50u, 0x0015BA38u);
            c.budget -= 2;
            li(c, a0, reg(c, s1) + 32u); CALL(0x0031C550u, 0x0015BA40u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            st32((reg(c, s1) + 240u), reg(c, s1));
            li(c, v0, reg(c, v0) - 27056u);
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            st32((reg(c, s2) + 144u), reg(c, v0));
            c.budget -= 7;
            li(c, a1, reg(c, s2) + 272u); CALL(0x0031A180u, 0x0015BA5Cu);
            c.budget -= 2;
            li(c, a0, 0u + 496u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0015B97Cu | kUnwind; return true; }
        } else {
            li(c, a0, 0u + 496u);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    st32((reg(c, s0) + 8u), reg(c, s2)); CALL(0x00100590u, 0x0015B984u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            li(c, a1, 0u + 64u);
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
            c.budget -= 5;
            c.r[a3].d[0] = c.r[a1].d[0] + 0ull; CALL(0x0031A290u, 0x0015BA78u);
            li(c, s1, reg(c, s2) + 240u);
            li(c, a1, 0u + 16u);
            li(c, a0, reg(c, s1) + 4u);
            c.r[a2].d[0] = 0ull + 0ull;
            c.budget -= 6;
            st32((reg(c, s2) + 240u), reg(c, a0)); CALL(0x00321E50u, 0x0015BA90u);
            c.budget -= 2;
            li(c, a0, reg(c, s1) + 32u); CALL(0x0031C550u, 0x0015BA98u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            st32((reg(c, s1) + 240u), reg(c, s1));
            li(c, v0, reg(c, v0) - 27056u);
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
            st32((reg(c, s2) + 144u), reg(c, v0));
            c.budget -= 7;
            li(c, a1, reg(c, s2) + 272u); CALL(0x0031A180u, 0x0015BAB4u);
            c.budget -= 2;
            st32((reg(c, s0) + 12u), reg(c, s2));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0015B990u | kUnwind; return true; }
        } else {
            st32((reg(c, s0) + 12u), reg(c, s2));
            c.budget -= 1;
        }
    }
    li(c, v0, ld32((reg(c, s0) + 16u)));
    li(c, a0, ld32((reg(c, v0) + 560u)));
    li(c, a2, ld32((reg(c, a0) + 16u)));
    c.budget -= 5;
    li(c, a1, ld32((reg(c, s0) + 12u))); CALL(0x00321C40u, 0x0015B9A4u);
    li(c, v0, ld32((reg(c, s0) + 16u)));
    li(c, a0, ld32((reg(c, v0) + 560u)));
    li(c, a2, ld32((reg(c, a0) + 16u)));
    c.budget -= 5;
    li(c, a1, ld32((reg(c, s0) + 8u))); CALL(0x00321C40u, 0x0015B9B8u);
    c.budget -= 2;
    li(c, a0, 0u + 16u); CALL(0x00100590u, 0x0015B9C0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; CALL(0x0014D940u, 0x0015B9D0u);
        }
    }
    st32((reg(c, s0) + 36u), reg(c, s1));
    li(c, a1, 0u + 512u);
    li(c, a0, ld32((reg(c, s0) + 36u)));
    c.r[a2].d[0] = c.r[a1].d[0] + 0ull;
    c.r[a3].d[0] = 0ull + 0ull;
    c.budget -= 7;
    li(c, t0, 0u + 1u); CALL(0x0014D7B0u, 0x0015B9ECu);
    li(c, v0, ld32((reg(c, s0) + 16u)));
    c.budget -= 3;
    st32((reg(c, gp) - 29108u), reg(c, v0)); CALL(0x001363C0u, 0x0015B9F8u);
    li(c, a0, ld32((reg(c, v0))));
    c.budget -= 3;
    li(c, a1, ld32((reg(c, s0) + 36u))); CALL(0x0025CAA0u, 0x0015BA04u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 112u);  c.pc = to; return true; }
}

// FUN_0015C250: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 15F010; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0015C250(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    li(c, v0, ld32((reg(c, gp) - 32556u)));
    li(c, s1, ld32((reg(c, a0) + 100u)));
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 11;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s0].d[0] = 0ull + 0ull;
        if (!t) {
            { bool again;
            do {
                c.r[v0].d[0] = c.r[s0].d[0] & 65535ull;
                ld128((reg(c, s2) + 64u) & ~15u, c.r[a1]);
                li(c, v1, reg(c, v0) << 4);
                li(c, v0, ld32((reg(c, s2) + 96u)));
                li(c, v0, ld32((reg(c, v0) + 164u)));
                li(c, v0, reg(c, v0) + reg(c, v1));
                st128((reg(c, v0)) & ~15u, c.r[a1]);
                ld128((reg(c, s2) + 48u) & ~15u, c.r[v1]);
                li(c, v0, ld32((reg(c, s1) + 164u)));
                st128((reg(c, v0)) & ~15u, c.r[v1]);
                ld128((reg(c, s2) + 48u) & ~15u, c.r[v1]);
                li(c, v0, ld32((reg(c, s1) + 164u)));
                st128((reg(c, v0) + 16u) & ~15u, c.r[v1]);
                ld128((reg(c, s2) + 48u) & ~15u, c.r[v1]);
                li(c, v0, ld32((reg(c, s1) + 164u)));
                st128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
                ld128((reg(c, s2) + 48u) & ~15u, c.r[v1]);
                li(c, v0, ld32((reg(c, s1) + 164u)));
                st128((reg(c, v0) + 48u) & ~15u, c.r[v1]);
                li(c, t9, ld32((reg(c, s1) + 8u)));
                li(c, t9, ld32((reg(c, t9) + 36u)));
                c.budget -= 23;
                c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x0015C2D8u);
                li(c, v0, ld32((reg(c, gp) - 32556u)));
                li(c, s0, reg(c, s0) + 1u);
                c.r[v0].d[0] = c.r[s0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 208u);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0015C27Cu | kUnwind; return true; } }
            } while (again); }
            c.budget -= 1;
        }
    }
    li(c, a0, ld32((reg(c, s2) + 96u)));
    li(c, t9, ld32((reg(c, a0) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 36u)));
    c.budget -= 5;
    VCALL(0x0015C304u);
    c.f[12] = ld32((reg(c, s2) + 76u));
    c.budget -= 3;
    li(c, a0, reg(c, s2) + 48u); CALL(0x0015F010u, 0x0015C310u);
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
}

// FUN_0015C3C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 149420, 14A0B0, 14A380; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0015C3C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 128u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 80u), 0u);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 84u), 0u);
    st32((sp0 + 88u), 0u);
    li(c, a0, 0u + 224u);
    st32((sp0 + 92u), reg(c, v0));
    ld128((sp0 + 80u) & ~15u, c.r[v1]);
    st32((sp0 + 96u), reg(c, v0));
    st32((sp0 + 100u), reg(c, v0));
    st32((sp0 + 104u), reg(c, v0));
    st32((sp0 + 108u), 0u);
    ld128((sp0 + 96u) & ~15u, c.r[v0]);
    st128((reg(c, s0) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 64u) & ~15u, c.r[v0]);
    c.budget -= 23;
    st128((reg(c, s0) + 48u) & ~15u, c.r[v0]); CALL(0x00100590u, 0x0015C41Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        if (!t) {
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, 0u + 1u); CALL(0x0014A380u, 0x0015C430u);
        }
    }
    st32((reg(c, s0) + 96u), reg(c, s1));
    li(c, a0, ld32((reg(c, s0) + 96u)));
    c.budget -= 4;
    c.r[a1].d[0] = ld16((reg(c, gp) - 32556u)); CALL(0x0014A0B0u, 0x0015C440u);
    li(c, s1, ld32((reg(c, gp) - 32556u)));
    c.r[s2].d[0] = 0ull + 0ull;
    li(c, v0, reg(c, s1) << 1);
    li(c, v0, reg(c, v0) + reg(c, s1));
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, v0) + reg(c, s1));
    li(c, v0, reg(c, v0) << 4);
    c.budget -= 9;
    li(c, a0, reg(c, v0) + 16u); CALL(0x00100480u, 0x0015C464u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
        if (t) {
            c.r[a1].sd[0] = sx(0x00150000u);
            c.r[a2].sd[0] = sx(0x00150000u);
            c.r[t0].d[0] = c.r[s1].d[0] + 0ull;
            li(c, s2, 0u + 1u);
            c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
            li(c, a1, reg(c, a1) - 26912u);
            li(c, a2, reg(c, a2) - 27264u);
            c.budget -= 9;
            li(c, a3, 0u + 208u); CALL(0x001022A0u, 0x0015C4D4u);
            c.budget -= 2;
            c.r[s3].d[0] = c.r[v0].d[0] + 0ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0015C46Cu | kUnwind; return true; }
        }
    }
    st32((reg(c, s0) + 100u), reg(c, s3));
    li(c, v0, ld32((reg(c, gp) - 32556u)));
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull + 0ull;
        if (!t) {
            c.r[s1].d[0] = 0ull + 0ull;
            c.budget -= 1;
            { bool again;
            do {
                li(c, v0, ld32((reg(c, s0) + 100u)));
                li(c, a1, 0u + 4u);
                c.budget -= 4;
                li(c, a0, reg(c, v0) + reg(c, s1)); CALL(0x00149420u, 0x0015C494u);
                li(c, v0, ld32((reg(c, gp) - 32556u)));
                li(c, s2, reg(c, s2) + 1u);
                c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 208u);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0015C484u | kUnwind; return true; } }
            } while (again); }
            c.budget -= 2;
            c.r[v0].sd[0] = sx(0x3F800000u);
        } else {
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.budget -= 1;
        }
    }
    st32((sp0 + 112u), 0u);
    st32((sp0 + 124u), reg(c, v0));
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    st32((sp0 + 116u), 0u);
    st32((sp0 + 120u), 0u);
    li(c, t9, ld32((reg(c, s0) + 80u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 9;
    li(c, a1, sp0 + 112u); VCALL(0x0015C504u);
    c.r[ra].d[0] = ld64((sp0 + 64u));
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 128u);  c.pc = to; return true; }
}

// FUN_0015CB20: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_0015CB20(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 32u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0), 0u);
    st32((sp0 + 4u), 0u);
    st32((sp0 + 8u), 0u);
    st32((sp0 + 12u), reg(c, v1));
    ld128((sp0) & ~15u, c.r[a1]);
    st32((sp0 + 16u), reg(c, v1));
    st32((sp0 + 20u), reg(c, v1));
    st32((sp0 + 24u), reg(c, v1));
    st32((sp0 + 28u), 0u);
    ld128((sp0 + 16u) & ~15u, c.r[v1]);
    st128((reg(c, a0) + 32u) & ~15u, c.r[a1]);
    st128((reg(c, a0) + 64u) & ~15u, c.r[v1]);
    st128((reg(c, a0) + 48u) & ~15u, c.r[v1]);
    c.budget -= 17;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 32u);  c.pc = to; return true; }
}

// FUN_0015CBA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_0015CBA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 16u); sp0 = reg(c, sp);
    li(c, v1, ld32((reg(c, a1) + 96u)));
    c.r[a2].sd[0] = sx(0x3F800000u);
    st32((sp0), 0u);
    st32((sp0 + 4u), 0u);
    c.f[1] = ld32((reg(c, a1) + 32u));
    st32((sp0 + 8u), 0u);
    c.f[3] = ld32((reg(c, a1) + 36u));
    st32((sp0 + 12u), reg(c, a2));
    c.f[5] = ld32((reg(c, a1) + 40u));
    ld128((reg(c, v1) + 32u) & ~15u, c.r[v1]);
    st128((sp0) & ~15u, c.r[v1]);
    c.f[0] = ld32((sp0));
    c.f[2] = ld32((sp0 + 4u));
    c.f[4] = ld32((sp0 + 8u));
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[3]);
    st32((reg(c, a0)), c.f[0]);
    c.f[4] = fp::ee::add(c.fcr31, c.f[4], c.f[5]);
    st32((reg(c, a0) + 4u), c.f[2]);
    st32((reg(c, a0) + 8u), c.f[4]);
    st32((reg(c, a0) + 12u), reg(c, a2));
    c.budget -= 24;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 16u);  c.pc = to; return true; }
}

// FUN_0016B410: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 15B510, 15C3C0, 15C840, 15C950, 15CA70, 15F010, 15F020, 15F030, 15F040; 3 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0016B410(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    li(c, v0, ld32((reg(c, a0) + 240u)));
    c.budget -= 9;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[a1].d[0] + 0ull;
        if (!t) {
            c.budget -= 2;
            li(c, a0, 0u + 112u); CALL(0x00100590u, 0x0016B43Cu);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                if (!t) {
                    c.budget -= 2;
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x0015CA70u, 0x0016B44Cu);
                }
            }
            st32((reg(c, s2) + 240u), reg(c, s0));
            li(c, a0, ld32((reg(c, s2) + 240u)));
            c.budget -= 4;
            c.r[a1].d[0] = ld16((reg(c, s1) + 2u)); CALL(0x0015C3C0u, 0x0016B45Cu);
        }
    }
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1) + 14u)));
    st32((sp0 + 92u), reg(c, v0));
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1) + 12u)));
    st32((sp0 + 88u), 0u);
    c.f[1] = reg(c, v1);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::cvt_s_w(c.f[1]);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    st32((sp0 + 84u), c.f[1]);
    st32((sp0 + 80u), c.f[0]);
    li(c, a0, ld32((reg(c, s2) + 240u)));
    li(c, t9, ld32((reg(c, a0) + 80u)));
    li(c, t9, ld32((reg(c, t9) + 48u)));
    c.budget -= 17;
    li(c, a1, sp0 + 80u); VCALL(0x0016B4A0u);
    li(c, a2, ld32((reg(c, s1) + 28u)));
    c.budget -= 3;
    if (c.r[a2].d[0] == 0ull) {
        li(c, a1, ld32((reg(c, s1) + 20u)));
        li(c, a2, ld32((reg(c, s1) + 24u)));
        c.budget -= 4;
        li(c, a0, ld32((reg(c, s2) + 240u))); CALL(0x0015C840u, 0x0016B698u);
        c.budget -= 2;
        c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1) + 16u)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0016B4BCu | kUnwind; return true; }
    } else {
        li(c, a1, ld32((reg(c, s1) + 20u)));
        c.budget -= 3;
        li(c, a0, ld32((reg(c, s2) + 240u))); CALL(0x0015C950u, 0x0016B4B8u);
        c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1) + 16u)));
        c.budget -= 1;
    }
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1) + 12u)));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != c.r[a0].d[0];  if (t) { goto L_0016B6A0; } }
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1) + 14u)));
    c.r[v0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1) + 18u)));
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_0016B6A0; } }
L_0016B4D8:;
    li(c, a0, ld32((reg(c, s2) + 240u)));
    c.r[v0].d[0] = ld16((reg(c, s1)));
    li(c, t9, ld32((reg(c, a0) + 80u)));
    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
    li(c, t9, ld32((reg(c, t9) + 68u)));
    c.budget -= 7;
    c.r[a1].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull; VCALL(0x0016B4F4u);
    c.r[v0].d[0] = ld8((reg(c, s1) + 4u));
    c.budget -= 3;
    { const bool t = c.r[v0].sd[0] < 0; li(c, s0, ld32((reg(c, s2) + 240u)));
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
    c.r[v0].sd[0] = sx(0x43000000u);
    li(c, a0, reg(c, s0) + 48u);
    c.f[0] = reg(c, v0);
    c.f[12] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 9;
    CALL(0x0015F040u, 0x0016B54Cu);
    c.r[v0].d[0] = ld8((reg(c, s1) + 5u));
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
    c.r[v0].sd[0] = sx(0x43000000u);
    li(c, a0, reg(c, s0) + 48u);
    c.f[0] = reg(c, v0);
    c.f[12] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 9;
    CALL(0x0015F030u, 0x0016B5A4u);
    c.r[v0].d[0] = ld8((reg(c, s1) + 6u));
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
    c.r[v0].sd[0] = sx(0x43000000u);
    li(c, a0, reg(c, s0) + 48u);
    c.f[0] = reg(c, v0);
    c.f[12] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 9;
    CALL(0x0015F020u, 0x0016B5FCu);
    c.r[v0].d[0] = ld8((reg(c, s1) + 7u));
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
    c.r[v0].sd[0] = sx(0x43000000u);
    li(c, a0, reg(c, s0) + 48u);
    c.f[0] = reg(c, v0);
    c.f[12] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.budget -= 9;
    CALL(0x0015F010u, 0x0016B654u);
    li(c, t9, ld32((reg(c, s0) + 80u)));
    li(c, t9, ld32((reg(c, t9) + 44u)));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; VCALL(0x0016B664u);
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
    c.budget -= 3;
    li(c, a1, reg(c, s1) + 8u); CALL(0x0015B510u, 0x0016B670u);
    li(c, a0, ld32((reg(c, s2) + 240u)));
    c.r[v1].d[0] = ld16((reg(c, s1)));
    st32((reg(c, s2)), reg(c, a0));
    st16((reg(c, s2) + 278u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 6;
    st16((reg(c, s2) + 276u), static_cast<std::uint16_t>(0u));
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 96u);  c.pc = to; return true; }
L_0016B6A0:;
    c.f[0] = reg(c, a0);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 76u), reg(c, v0));
    c.f[0] = fp::cvt_s_w(c.f[0]);
    c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, s1) + 18u)));
    st32((sp0 + 72u), 0u);
    li(c, v0, 0u + 1u);
    li(c, a0, ld32((reg(c, s2) + 240u)));
    st32((sp0 + 64u), c.f[0]);
    c.f[0] = reg(c, v1);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    st32((sp0 + 68u), c.f[0]);
    ld128((sp0 + 64u) & ~15u, c.r[v1]);
    st128((reg(c, a0) + 16u) & ~15u, c.r[v1]);
    st8((reg(c, a0) + 1u), static_cast<std::uint8_t>(reg(c, v0)));
    c.budget -= 18;
    { const bool t = 0ull == 0ull; st32((reg(c, a0) + 4u), 0u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x0016B4D8u | kUnwind; return true; } goto L_0016B4D8; } }
}

// FUN_001BF340: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 13EE30, 1D9460; 9 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_001BF340(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0), c.f[20]);
    li(c, v0, ld32((reg(c, a0) + 28u)));
    li(c, a0, ld32((reg(c, v0) + 12u)));
    c.budget -= 10;
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull; CALL(0x0013EE30u, 0x001BF368u);
    li(c, v1, 0u + 1u);
    c.budget -= 3;
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        c.r[v1].d[0] = ld8((reg(c, s1) + 384u));
        c.budget -= 3;
        if (c.r[v1].d[0] == 0ull) {
            c.r[v0].d[0] = ld8((reg(c, s1) + 380u));
            c.budget -= 3;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001BF58C; } }
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                c.r[v1].d[0] = ld16((reg(c, s1) + 382u));
                c.r[v0].d[0] = ld16((reg(c, s1) + 34u));
                c.budget -= 4;
                { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_001BF58C; } }
            }
L_001BF3A4:;
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x001D9460u, 0x001BF3ACu);
            c.r[a0].sd[0] = sx(0x447A0000u);
            c.r[v1].d[0] = ld8((reg(c, s1) + 256u));
            c.f[1] = reg(c, a0);
            c.f[20] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 9;
            { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_001BF870; } }
            c.f[3] = ld32((reg(c, s1) + 240u));
            c.f[0] = ld32((reg(c, s1) + 204u));
            fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[3]));
            c.budget -= 5;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.f[1] = ld32((reg(c, s1) + 208u));
                c.f[0] = ld32((reg(c, s1) + 244u));
                fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
                c.budget -= 5;
                { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001BF3E4u | kUnwind; return true; } goto L_001BF3E4; } }
                c.budget -= 2;
                { const bool t = 0ull == 0ull; st8((reg(c, s1) + 256u), static_cast<std::uint8_t>(0u));  if (t) { goto L_001BF870; } }
            }
L_001BF3E4:;
            c.f[2] = ld32((reg(c, s1) + 264u));
            c.r[v0].sd[0] = sx(0x41200000u);
            c.f[0] = ld32((reg(c, s1) + 268u));
            c.f[1] = reg(c, v0);
            c.f[2] = fp::ee::sub(c.fcr31, c.f[20], c.f[2]);
            c.f[0] = fp::ee::div(c.fcr31, c.f[2], c.f[0]);
            c.f[6] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
            fpu_compare(c, fp::key(c.f[6]) < fp::key(c.f[1]));
            c.budget -= 11;
            { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_001BF7B0; } }
            c.f[4] = ld32((reg(c, s1) + 260u));
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.f[0] = 0u;
            c.f[5] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[4]));
            c.budget -= 8;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.f[6] = fp::ee::div(c.fcr31, c.f[6], c.f[1]);
                st32((sp0 + 124u), c.f[5]);
                c.f[7] = ld32((reg(c, s1) + 232u));
                c.f[5] = ld32((reg(c, s1) + 248u));
                c.f[4] = ld32((reg(c, s1) + 228u));
                c.f[3] = ld32((reg(c, s1) + 244u));
                c.f[2] = ld32((reg(c, s1) + 224u));
                c.f[1] = ld32((reg(c, s1) + 240u));
                c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[7]);
                c.f[5] = fp::ee::sub(c.fcr31, c.f[5], c.f[7]);
                c.f[5] = fp::ee::madd(c.fcr31, c.facc, c.f[6], c.f[5]);
                c.f[3] = fp::ee::sub(c.fcr31, c.f[3], c.f[4]);
                c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[4]);
                c.f[3] = fp::ee::madd(c.fcr31, c.facc, c.f[6], c.f[3]);
                c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[2]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[6], c.f[0]);
                st32((sp0 + 120u), c.f[5]);
                st32((sp0 + 116u), c.f[3]);
                st32((sp0 + 112u), c.f[0]);
                ld128((sp0 + 112u) & ~15u, c.r[v0]);
                c.budget -= 25;
                st128((sp0 + 144u) & ~15u, c.r[v0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x001BF4C4u | kUnwind; return true; }
            } else {
                c.r[v0].sd[0] = sx(0x3F000000u);
                c.f[2] = reg(c, v0);
                c.f[3] = ld32((reg(c, s1) + 272u));
                c.f[2] = fp::ee::mul(c.fcr31, c.f[2], c.f[4]);
                c.r[v0].sd[0] = sx(0x42C80000u);
                c.f[2] = fp::ee::mul(c.fcr31, c.f[2], c.f[6]);
                c.f[2] = fp::ee::mul(c.fcr31, c.f[6], c.f[2]);
                c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
                c.f[1] = reg(c, v0);
                c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[6]);
                c.f[7] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
                fpu_compare(c, fp::key(c.f[7]) < fp::key(c.f[5]));
                c.budget -= 16;
                if (!(c.fcr31 & kFpuCondition)) {
                    ld128((reg(c, s1) + 240u) & ~15u, c.r[v0]);
                    st128((sp0 + 144u) & ~15u, c.r[v0]);
                    c.budget -= 4;
                    st8((reg(c, s1) + 256u), static_cast<std::uint8_t>(0u));
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x001BF4C4u | kUnwind; return true; }
                } else {
                    st32((sp0 + 108u), c.f[5]);
                    c.f[6] = ld32((reg(c, s1) + 232u));
                    c.f[5] = ld32((reg(c, s1) + 248u));
                    c.f[4] = ld32((reg(c, s1) + 228u));
                    c.f[3] = ld32((reg(c, s1) + 244u));
                    c.f[2] = ld32((reg(c, s1) + 224u));
                    c.f[1] = ld32((reg(c, s1) + 240u));
                    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[6]);
                    c.f[5] = fp::ee::sub(c.fcr31, c.f[5], c.f[6]);
                    c.f[5] = fp::ee::madd(c.fcr31, c.facc, c.f[7], c.f[5]);
                    c.f[3] = fp::ee::sub(c.fcr31, c.f[3], c.f[4]);
                    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[4]);
                    c.f[3] = fp::ee::madd(c.fcr31, c.facc, c.f[7], c.f[3]);
                    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[2]);
                    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[7], c.f[0]);
                    st32((sp0 + 104u), c.f[5]);
                    st32((sp0 + 100u), c.f[3]);
                    st32((sp0 + 96u), c.f[0]);
                    ld128((sp0 + 96u) & ~15u, c.r[v0]);
                    st128((sp0 + 144u) & ~15u, c.r[v0]);
                    c.budget -= 21;
                }
            }
            c.f[0] = ld32((sp0 + 144u));
            st32((reg(c, s1) + 220u), 0u);
            c.f[1] = ld32((sp0 + 148u));
            st32((reg(c, s1) + 204u), c.f[0]);
            st32((reg(c, s1) + 208u), c.f[1]);
            li(c, v0, ld32((reg(c, s1) + 28u)));
            st32((reg(c, v0) + 192u), c.f[0]);
            li(c, v0, ld32((reg(c, s1) + 28u)));
            st32((reg(c, v0) + 196u), c.f[1]);
            c.r[v0].d[0] = ld16((reg(c, s1) + 370u));
            c.budget -= 12;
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
            c.f[0] = ld32((reg(c, s1) + 276u));
            li(c, v0, ld32((reg(c, s1) + 28u)));
            c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
            st32((reg(c, v0) + 204u), c.f[0]);
            c.r[v0].d[0] = ld16((reg(c, s1) + 372u));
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
            c.f[0] = ld32((reg(c, s1) + 280u));
            li(c, v0, ld32((reg(c, s1) + 28u)));
            c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
            st32((reg(c, v0) + 208u), c.f[0]);
            li(c, a0, ld32((reg(c, s1) + 28u)));
            li(c, t9, ld32((reg(c, a0) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 36u)));
            c.budget -= 9;
            VCALL(0x001BF584u);
            c.budget -= 2;
            { const bool t = 0ull == 0ull; c.r[v1].d[0] = ld8((reg(c, s1) + 320u));  if (t) { goto L_001BF874; } }
L_001BF58C:;
            c.r[v0].d[0] = ld8((reg(c, s1) + 379u));
            c.budget -= 3;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001BF3A4u | kUnwind; return true; } goto L_001BF3A4; } }
            c.budget -= 2;
            li(c, a0, ld32((reg(c, s1)))); CALL(0x001D9460u, 0x001BF5A0u);
            c.f[1] = ld32((reg(c, s1) + 168u));
            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
            c.budget -= 4;
            { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001BF3A4u | kUnwind; return true; } goto L_001BF3A4; } }
            c.r[v0].d[0] = ld16((reg(c, s1) + 34u));
            li(c, v0, reg(c, v0) + 1u);
            st16((reg(c, s1) + 34u), static_cast<std::uint16_t>(reg(c, v0)));
            c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[v0].d[0] = ld16((reg(c, s1) + 36u));
            c.r[at].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 8;
            if (c.r[at].d[0] == 0ull) {
                c.budget -= 2;
                st16((reg(c, s1) + 34u), static_cast<std::uint16_t>(0u));
                if (c.budget < 0 && preempt(c)) { c.pc = 0x001BF5D0u | kUnwind; return true; }
            }
            c.r[v0].d[0] = ld8((reg(c, s1) + 379u));
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                c.r[v0].d[0] = ld16((reg(c, s1) + 34u));
                li(c, v0, reg(c, v0) << 2);
                li(c, v0, reg(c, v0) + reg(c, s1));
                c.f[20] = ld32((reg(c, v0) + 40u));
                c.budget -= 6;
                li(c, a0, ld32((reg(c, s1)))); CALL(0x001D9460u, 0x001BF714u);
                c.f[0] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
                c.budget -= 3;
                st32((reg(c, s1) + 168u), c.f[0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x001BF5DCu | kUnwind; return true; }
            }
            c.r[a2].d[0] = ld16((reg(c, s1) + 370u));
            c.r[v0].d[0] = ld16((reg(c, s1) + 374u));
            c.r[v1].d[0] = ld16((reg(c, s1) + 34u));
            mmi::div(c, 0, reg(c, v0), reg(c, a2));
            c.r[v0].d[0] = ld16((reg(c, s1) + 32u));
            c.r[a0].d[0] = c.lo.d[0];
            c.r[a1].d[0] = c.r[a0].d[0] & 65535ull;
            li(c, v0, reg(c, v1) + reg(c, v0));
            c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
            mmi::div(c, 0, reg(c, v1), reg(c, a1));
            c.r[v0].d[0] = c.hi.d[0];
            mmi::mult(c, 0, reg(c, a2), reg(c, v0));
            c.r[v0].d[0] = c.lo.d[0];
            c.r[a0].d[0] = ld16((reg(c, s1) + 372u));
            mmi::div(c, 0, reg(c, v1), reg(c, a1));
            c.f[0] = reg(c, v0);
            c.f[1] = fp::cvt_s_w(c.f[0]);
            c.r[v0].d[0] = c.lo.d[0];
            mmi::mult(c, 0, reg(c, a0), reg(c, v0));
            c.r[v1].d[0] = c.lo.d[0];
            li(c, v0, ld32((reg(c, s1) + 28u)));
            c.f[0] = reg(c, v1);
            c.f[2] = fp::cvt_s_w(c.f[0]);
            st32((reg(c, v0) + 244u), c.f[1]);
            li(c, v0, ld32((reg(c, s1) + 28u)));
            c.budget -= 28;
            { const bool t = c.r[a2].sd[0] < 0; st32((reg(c, v0) + 252u), c.f[2]);
                if (!t) {
                    c.f[0] = reg(c, a2);
                    c.budget -= 3;
                    c.f[0] = fp::cvt_s_w(c.f[0]);
                } else {
                    li(c, v1, reg(c, a2) >> 1);
                    c.r[v0].d[0] = c.r[a2].d[0] & 1ull;
                    c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                    c.f[0] = reg(c, v1);
                    c.f[0] = fp::cvt_s_w(c.f[0]);
                    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                    c.budget -= 7;
                }
            }
            c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            c.r[v1].sd[0] = sx(0x3F800000u);
            li(c, v0, ld32((reg(c, s1) + 28u)));
            c.f[0] = reg(c, v1);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 8;
            { const bool t = c.r[a0].sd[0] < 0; st32((reg(c, v0) + 248u), c.f[0]);
                if (!t) {
                    c.f[0] = reg(c, a0);
                    c.budget -= 3;
                    c.f[0] = fp::cvt_s_w(c.f[0]);
                } else {
                    li(c, v1, reg(c, a0) >> 1);
                    c.r[v0].d[0] = c.r[a0].d[0] & 1ull;
                    c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                    c.f[0] = reg(c, v1);
                    c.f[0] = fp::cvt_s_w(c.f[0]);
                    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                    c.budget -= 7;
                }
            }
            c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
            c.r[v1].sd[0] = sx(0x3F800000u);
            li(c, v0, ld32((reg(c, s1) + 28u)));
            c.f[0] = reg(c, v1);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            st32((reg(c, v0) + 256u), c.f[0]);
            li(c, a0, ld32((reg(c, s1) + 28u)));
            li(c, t9, ld32((reg(c, a0) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 36u)));
            c.budget -= 12;
            VCALL(0x001BF6ECu);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001BF3A4u | kUnwind; return true; } goto L_001BF3A4; } }
L_001BF7B0:;
            c.f[0] = ld32((reg(c, s1) + 244u));
            st32((reg(c, s1) + 220u), 0u);
            st32((reg(c, s1) + 204u), c.f[3]);
            st32((reg(c, s1) + 208u), c.f[0]);
            li(c, v0, ld32((reg(c, s1) + 28u)));
            st32((reg(c, v0) + 192u), c.f[3]);
            li(c, v0, ld32((reg(c, s1) + 28u)));
            st32((reg(c, v0) + 196u), c.f[0]);
            c.r[v0].d[0] = ld16((reg(c, s1) + 370u));
            c.budget -= 11;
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
            c.f[0] = ld32((reg(c, s1) + 276u));
            li(c, v0, ld32((reg(c, s1) + 28u)));
            c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
            st32((reg(c, v0) + 204u), c.f[0]);
            c.r[v0].d[0] = ld16((reg(c, s1) + 372u));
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
            c.f[0] = ld32((reg(c, s1) + 280u));
            li(c, v0, ld32((reg(c, s1) + 28u)));
            c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
            st32((reg(c, v0) + 208u), c.f[0]);
            li(c, a0, ld32((reg(c, s1) + 28u)));
            li(c, t9, ld32((reg(c, a0) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 36u)));
            c.budget -= 9;
            VCALL(0x001BF86Cu);
            st8((reg(c, s1) + 256u), static_cast<std::uint8_t>(0u));
            c.budget -= 1;
L_001BF870:;
            c.r[v1].d[0] = ld8((reg(c, s1) + 320u));
            c.budget -= 1;
L_001BF874:;
            c.budget -= 2;
            if (c.r[v1].d[0] != 0ull) {
                c.f[3] = ld32((reg(c, s1) + 304u));
                c.f[0] = ld32((reg(c, s1) + 276u));
                fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[3]));
                c.budget -= 5;
                if ((c.fcr31 & kFpuCondition) != 0) {
                    c.f[1] = ld32((reg(c, s1) + 280u));
                    c.f[0] = ld32((reg(c, s1) + 308u));
                    fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
                    c.budget -= 5;
                    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001BF890u | kUnwind; return true; } goto L_001BF890; } }
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; st8((reg(c, s1) + 320u), static_cast<std::uint8_t>(0u));  if (t) { goto L_001BFB90; } }
                }
L_001BF890:;
                c.f[2] = ld32((reg(c, s1) + 328u));
                c.r[v0].sd[0] = sx(0x41200000u);
                c.f[0] = ld32((reg(c, s1) + 332u));
                c.f[1] = reg(c, v0);
                c.f[2] = fp::ee::sub(c.fcr31, c.f[20], c.f[2]);
                c.f[0] = fp::ee::div(c.fcr31, c.f[2], c.f[0]);
                c.f[6] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
                fpu_compare(c, fp::key(c.f[6]) < fp::key(c.f[1]));
                c.budget -= 11;
                if (!(!(c.fcr31 & kFpuCondition))) {
                    c.f[4] = ld32((reg(c, s1) + 324u));
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    c.f[0] = 0u;
                    c.f[5] = reg(c, v0);
                    fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[4]));
                    c.budget -= 8;
                    if ((c.fcr31 & kFpuCondition) != 0) {
                        c.f[6] = fp::ee::div(c.fcr31, c.f[6], c.f[1]);
                        st32((sp0 + 92u), c.f[5]);
                        c.f[7] = ld32((reg(c, s1) + 296u));
                        c.f[5] = ld32((reg(c, s1) + 312u));
                        c.f[4] = ld32((reg(c, s1) + 292u));
                        c.f[3] = ld32((reg(c, s1) + 308u));
                        c.f[2] = ld32((reg(c, s1) + 288u));
                        c.f[1] = ld32((reg(c, s1) + 304u));
                        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[7]);
                        c.f[5] = fp::ee::sub(c.fcr31, c.f[5], c.f[7]);
                        c.f[5] = fp::ee::madd(c.fcr31, c.facc, c.f[6], c.f[5]);
                        c.f[3] = fp::ee::sub(c.fcr31, c.f[3], c.f[4]);
                        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[4]);
                        c.f[3] = fp::ee::madd(c.fcr31, c.facc, c.f[6], c.f[3]);
                        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
                        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[2]);
                        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[6], c.f[0]);
                        st32((sp0 + 88u), c.f[5]);
                        st32((sp0 + 84u), c.f[3]);
                        st32((sp0 + 80u), c.f[0]);
                        ld128((sp0 + 80u) & ~15u, c.r[v0]);
                        c.budget -= 25;
                        st128((sp0 + 128u) & ~15u, c.r[v0]);
                        if (c.budget < 0 && preempt(c)) { c.pc = 0x001BF970u | kUnwind; return true; }
                    } else {
                        c.r[v0].sd[0] = sx(0x3F000000u);
                        c.f[2] = reg(c, v0);
                        c.f[3] = ld32((reg(c, s1) + 336u));
                        c.f[2] = fp::ee::mul(c.fcr31, c.f[2], c.f[4]);
                        c.r[v0].sd[0] = sx(0x42C80000u);
                        c.f[2] = fp::ee::mul(c.fcr31, c.f[2], c.f[6]);
                        c.f[2] = fp::ee::mul(c.fcr31, c.f[6], c.f[2]);
                        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
                        c.f[1] = reg(c, v0);
                        c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[6]);
                        c.f[7] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
                        fpu_compare(c, fp::key(c.f[7]) < fp::key(c.f[5]));
                        c.budget -= 16;
                        if (!(c.fcr31 & kFpuCondition)) {
                            ld128((reg(c, s1) + 304u) & ~15u, c.r[v0]);
                            st128((sp0 + 128u) & ~15u, c.r[v0]);
                            c.budget -= 4;
                            st8((reg(c, s1) + 320u), static_cast<std::uint8_t>(0u));
                            if (c.budget < 0 && preempt(c)) { c.pc = 0x001BF970u | kUnwind; return true; }
                        } else {
                            st32((sp0 + 76u), c.f[5]);
                            c.f[6] = ld32((reg(c, s1) + 296u));
                            c.f[5] = ld32((reg(c, s1) + 312u));
                            c.f[4] = ld32((reg(c, s1) + 292u));
                            c.f[3] = ld32((reg(c, s1) + 308u));
                            c.f[2] = ld32((reg(c, s1) + 288u));
                            c.f[1] = ld32((reg(c, s1) + 304u));
                            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[6]);
                            c.f[5] = fp::ee::sub(c.fcr31, c.f[5], c.f[6]);
                            c.f[5] = fp::ee::madd(c.fcr31, c.facc, c.f[7], c.f[5]);
                            c.f[3] = fp::ee::sub(c.fcr31, c.f[3], c.f[4]);
                            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[4]);
                            c.f[3] = fp::ee::madd(c.fcr31, c.facc, c.f[7], c.f[3]);
                            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
                            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[2]);
                            c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[7], c.f[0]);
                            st32((sp0 + 72u), c.f[5]);
                            st32((sp0 + 68u), c.f[3]);
                            st32((sp0 + 64u), c.f[0]);
                            ld128((sp0 + 64u) & ~15u, c.r[v0]);
                            st128((sp0 + 128u) & ~15u, c.r[v0]);
                            c.budget -= 21;
                        }
                    }
                    c.f[0] = ld32((sp0 + 128u));
                    c.f[1] = ld32((sp0 + 132u));
                    st32((reg(c, s1) + 276u), c.f[0]);
                    st32((reg(c, s1) + 280u), c.f[1]);
                    c.f[1] = ld32((reg(c, s1) + 208u));
                    li(c, v0, ld32((reg(c, s1) + 28u)));
                    c.f[0] = ld32((reg(c, s1) + 204u));
                    st32((reg(c, v0) + 192u), c.f[0]);
                    li(c, v0, ld32((reg(c, s1) + 28u)));
                    st32((reg(c, v0) + 196u), c.f[1]);
                    c.r[v0].d[0] = ld16((reg(c, s1) + 370u));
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
                    c.f[0] = ld32((reg(c, s1) + 276u));
                    li(c, v0, ld32((reg(c, s1) + 28u)));
                    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
                    st32((reg(c, v0) + 204u), c.f[0]);
                    c.r[v0].d[0] = ld16((reg(c, s1) + 372u));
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
                    c.f[0] = ld32((reg(c, s1) + 280u));
                    li(c, v0, ld32((reg(c, s1) + 28u)));
                    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
                    st32((reg(c, v0) + 208u), c.f[0]);
                    li(c, a0, ld32((reg(c, s1) + 28u)));
                    li(c, t9, ld32((reg(c, a0) + 8u)));
                    li(c, t9, ld32((reg(c, t9) + 36u)));
                    c.budget -= 9;
                    VCALL(0x001BFA34u);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; c.f[0] = ld32((reg(c, s1) + 192u));  if (t) { goto L_001BFB94; } }
                }
                c.f[0] = ld32((reg(c, s1) + 308u));
                st32((reg(c, s1) + 276u), c.f[3]);
                st32((reg(c, s1) + 280u), c.f[0]);
                c.f[1] = ld32((reg(c, s1) + 208u));
                li(c, v0, ld32((reg(c, s1) + 28u)));
                c.f[0] = ld32((reg(c, s1) + 204u));
                st32((reg(c, v0) + 192u), c.f[0]);
                li(c, v0, ld32((reg(c, s1) + 28u)));
                st32((reg(c, v0) + 196u), c.f[1]);
                c.r[v0].d[0] = ld16((reg(c, s1) + 370u));
                c.budget -= 12;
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
                c.f[0] = ld32((reg(c, s1) + 276u));
                li(c, v0, ld32((reg(c, s1) + 28u)));
                c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
                st32((reg(c, v0) + 204u), c.f[0]);
                c.r[v0].d[0] = ld16((reg(c, s1) + 372u));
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
                c.f[0] = ld32((reg(c, s1) + 280u));
                li(c, v0, ld32((reg(c, s1) + 28u)));
                c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
                st32((reg(c, v0) + 208u), c.f[0]);
                li(c, a0, ld32((reg(c, s1) + 28u)));
                li(c, t9, ld32((reg(c, a0) + 8u)));
                li(c, t9, ld32((reg(c, t9) + 36u)));
                c.budget -= 9;
                VCALL(0x001BFB8Cu);
                st8((reg(c, s1) + 320u), static_cast<std::uint8_t>(0u));
                c.budget -= 1;
            }
L_001BFB90:;
            c.f[0] = ld32((reg(c, s1) + 192u));
            c.budget -= 1;
L_001BFB94:;
            c.f[5] = 0u;
            fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[5]));
            c.budget -= 5;
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.f[4] = ld32((reg(c, s1) + 188u));
                c.f[0] = ld32((reg(c, s1) + 172u));
                fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[4]));
                c.budget -= 5;
                if ((c.fcr31 & kFpuCondition) == 0) {
                    c.f[2] = ld32((reg(c, s1) + 196u));
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    c.f[1] = ld32((reg(c, s1) + 200u));
                    c.f[0] = reg(c, v0);
                    c.f[2] = fp::ee::sub(c.fcr31, c.f[20], c.f[2]);
                    c.f[3] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
                    fpu_compare(c, fp::key(c.f[3]) < fp::key(c.f[0]));
                    c.budget -= 11;
                    if (!(!(c.fcr31 & kFpuCondition))) {
                        c.f[2] = ld32((reg(c, s1) + 184u));
                        c.f[1] = ld32((reg(c, s1) + 180u));
                        c.f[0] = ld32((reg(c, s1) + 176u));
                        c.facc = fp::ee::add(c.fcr31, c.f[5], c.f[2]);
                        c.f[2] = fp::ee::sub(c.fcr31, c.f[4], c.f[2]);
                        c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[2]);
                        st32((reg(c, s1) + 172u), c.f[2]);
                        st32((reg(c, s1) + 176u), c.f[0]);
                        st32((reg(c, s1) + 180u), c.f[1]);
                        li(c, v0, ld32((reg(c, s1) + 28u)));
                        st32((reg(c, v0) + 212u), c.f[2]);
                        li(c, a0, ld32((reg(c, s1) + 28u)));
                        li(c, t9, ld32((reg(c, a0) + 8u)));
                        li(c, t9, ld32((reg(c, t9) + 36u)));
                        c.budget -= 16;
                        VCALL(0x001BFC28u);
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[v1].d[0] = ld8((reg(c, s1) + 368u));  if (t) { goto L_001BFC70; } }
                    }
                    c.f[1] = ld32((reg(c, s1) + 180u));
                    c.f[0] = ld32((reg(c, s1) + 176u));
                    st32((reg(c, s1) + 172u), c.f[4]);
                    st32((reg(c, s1) + 176u), c.f[0]);
                    st32((reg(c, s1) + 180u), c.f[1]);
                    li(c, v0, ld32((reg(c, s1) + 28u)));
                    st32((reg(c, v0) + 212u), c.f[4]);
                    li(c, a0, ld32((reg(c, s1) + 28u)));
                    li(c, t9, ld32((reg(c, a0) + 8u)));
                    li(c, t9, ld32((reg(c, t9) + 36u)));
                    c.budget -= 12;
                    VCALL(0x001BFC60u);
                    c.budget -= 2;
                    st32((reg(c, s1) + 192u), 0u);
                } else {
                    st32((reg(c, s1) + 192u), c.f[5]);
                    c.budget -= 1;
                }
            }
            c.r[v1].d[0] = ld8((reg(c, s1) + 368u));
            c.budget -= 1;
L_001BFC70:;
            c.budget -= 2;
            if (c.r[v1].d[0] != 0ull) {
                c.f[3] = ld32((reg(c, s1) + 356u));
                c.f[0] = ld32((reg(c, s1) + 348u));
                fpu_compare(c, fp::key(c.f[3]) == fp::key(c.f[0]));
                c.budget -= 5;
                if ((c.fcr31 & kFpuCondition) == 0) {
                    c.f[2] = ld32((reg(c, s1) + 360u));
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    c.f[1] = ld32((reg(c, s1) + 364u));
                    c.f[0] = reg(c, v0);
                    c.f[2] = fp::ee::sub(c.fcr31, c.f[20], c.f[2]);
                    c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
                    fpu_compare(c, fp::key(c.f[2]) < fp::key(c.f[0]));
                    c.budget -= 11;
                    if (!(!(c.fcr31 & kFpuCondition))) {
                        c.f[1] = ld32((reg(c, s1) + 352u));
                        c.f[0] = 0u;
                        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                        c.f[0] = fp::ee::sub(c.fcr31, c.f[3], c.f[1]);
                        c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[0]);
                        st32((reg(c, s1) + 348u), c.f[1]);
                        c.f[0] = ld32((reg(c, gp) - 32240u));
                        li(c, v0, ld32((reg(c, s1) + 28u)));
                        st32((reg(c, v0) + 260u), c.f[0]);
                        c.f[0] = ld32((reg(c, gp) - 32236u));
                        li(c, v0, ld32((reg(c, s1) + 28u)));
                        st32((reg(c, v0) + 264u), c.f[0]);
                        c.f[0] = ld32((reg(c, gp) - 32232u));
                        li(c, v0, ld32((reg(c, s1) + 28u)));
                        st32((reg(c, v0) + 268u), c.f[0]);
                        li(c, v0, ld32((reg(c, s1) + 28u)));
                        st32((reg(c, v0) + 272u), c.f[1]);
                        li(c, a0, ld32((reg(c, s1) + 28u)));
                        li(c, t9, ld32((reg(c, a0) + 8u)));
                        li(c, t9, ld32((reg(c, t9) + 36u)));
                        c.budget -= 23;
                        VCALL(0x001BFD14u);
                        c.budget -= 2;
                        c.r[ra].d[0] = ld64((sp0 + 48u));
                        c.f[20] = ld32((sp0));
                        ld128((sp0 + 32u) & ~15u, c.r[s1]);
                        ld128((sp0 + 16u) & ~15u, c.r[s0]);
                        c.budget -= 5;
                        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 160u);  c.pc = to; return true; }
                    }
                    st32((reg(c, s1) + 348u), c.f[3]);
                    c.f[0] = ld32((reg(c, gp) - 32240u));
                    li(c, v0, ld32((reg(c, s1) + 28u)));
                    st32((reg(c, v0) + 260u), c.f[0]);
                    c.f[0] = ld32((reg(c, gp) - 32236u));
                    li(c, v0, ld32((reg(c, s1) + 28u)));
                    st32((reg(c, v0) + 264u), c.f[0]);
                    c.f[0] = ld32((reg(c, gp) - 32232u));
                    li(c, v0, ld32((reg(c, s1) + 28u)));
                    st32((reg(c, v0) + 268u), c.f[0]);
                    li(c, v0, ld32((reg(c, s1) + 28u)));
                    st32((reg(c, v0) + 272u), c.f[3]);
                    li(c, a0, ld32((reg(c, s1) + 28u)));
                    li(c, t9, ld32((reg(c, a0) + 8u)));
                    li(c, t9, ld32((reg(c, t9) + 36u)));
                    c.budget -= 17;
                    VCALL(0x001BFD60u);
                    c.budget -= 2;
                    st8((reg(c, s1) + 368u), static_cast<std::uint8_t>(0u));
                } else {
                    st8((reg(c, s1) + 368u), static_cast<std::uint8_t>(0u));
                    c.budget -= 1;
                }
            }
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.budget -= 1;
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 160u);  c.pc = to; return true; }
}

// FUN_001BFEB0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_001BFEB0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 32u); sp0 = reg(c, sp);
    st32((reg(c, a0) + 220u), reg(c, a1));
    c.f[4] = ld32((reg(c, a0) + 208u));
    c.r[a2].sd[0] = sx(0x3F800000u);
    c.r[v1].sd[0] = sx(0x3F000000u);
    c.r[a1].sd[0] = sx(0x42C80000u);
    c.f[0] = reg(c, v1);
    st32((sp0 + 24u), 0u);
    c.f[2] = reg(c, a1);
    st32((sp0 + 28u), reg(c, a2));
    c.f[1] = fp::ee::mul(c.fcr31, c.f[0], c.f[16]);
    st32((sp0 + 12u), reg(c, a2));
    c.r[a1].sd[0] = sx(0x41200000u);
    st32((sp0 + 8u), 0u);
    li(c, v1, 0u + 1u);
    st32((sp0 + 20u), c.f[4]);
    c.f[4] = 0u;
    c.f[0] = reg(c, a1);
    c.facc = fp::ee::add(c.fcr31, c.f[4], c.f[2]);
    c.f[1] = fp::ee::msub(c.fcr31, c.facc, c.f[2], c.f[1]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.f[5] = ld32((reg(c, a0) + 204u));
    st32((sp0), c.f[12]);
    st32((sp0 + 4u), c.f[13]);
    ld128((sp0) & ~15u, c.r[a2]);
    c.f[3] = fp::ee::sub(c.fcr31, c.f[15], c.f[14]);
    st32((sp0 + 16u), c.f[5]);
    ld128((sp0 + 16u) & ~15u, c.r[a1]);
    st128((reg(c, a0) + 224u) & ~15u, c.r[a1]);
    st128((reg(c, a0) + 240u) & ~15u, c.r[a2]);
    st32((reg(c, a0) + 264u), c.f[14]);
    st32((reg(c, a0) + 268u), c.f[3]);
    st32((reg(c, a0) + 260u), c.f[16]);
    st32((reg(c, a0) + 272u), c.f[0]);
    st8((reg(c, a0) + 256u), static_cast<std::uint8_t>(reg(c, v1)));
    c.budget -= 37;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 32u);  c.pc = to; return true; }
}

// FUN_001C0020: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool vec_func_001C0020(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 32u); sp0 = reg(c, sp);
    st32((reg(c, a0) + 220u), reg(c, a1));
    c.budget -= 2;
    c.f[4] = ld32((reg(c, a0) + 280u));
    c.budget -= 1;
    c.r[a2].sd[0] = sx(0x3F800000u);
    c.r[v1].sd[0] = sx(0x3F000000u);
    c.r[a1].sd[0] = sx(0x42C80000u);
    c.f[0] = reg(c, v1);
    c.budget -= 4;
    st32((sp0 + 24u), 0u);
    c.f[2] = reg(c, a1);
    st32((sp0 + 28u), reg(c, a2));
    c.f[1] = fp::ee::mul(c.fcr31, c.f[0], c.f[16]);
    st32((sp0 + 12u), reg(c, a2));
    c.budget -= 5;
    c.r[a1].sd[0] = sx(0x41200000u);
    st32((sp0 + 8u), 0u);
    li(c, v1, 0u + 1u);
    st32((sp0 + 20u), c.f[4]);
    c.f[4] = 0u;
    c.f[0] = reg(c, a1);
    c.facc = fp::ee::add(c.fcr31, c.f[4], c.f[2]);
    c.f[1] = fp::ee::msub(c.fcr31, c.facc, c.f[2], c.f[1]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.f[5] = ld32((reg(c, a0) + 276u));
    st32((sp0), c.f[12]);
    st32((sp0 + 4u), c.f[13]);
    ld128((sp0) & ~15u, c.r[a2]);
    c.f[3] = fp::ee::sub(c.fcr31, c.f[15], c.f[14]);
    st32((sp0 + 16u), c.f[5]);
    ld128((sp0 + 16u) & ~15u, c.r[a1]);
    st128((reg(c, a0) + 288u) & ~15u, c.r[a1]);
    st128((reg(c, a0) + 304u) & ~15u, c.r[a2]);
    st32((reg(c, a0) + 328u), c.f[14]);
    st32((reg(c, a0) + 332u), c.f[3]);
    st32((reg(c, a0) + 324u), c.f[16]);
    st32((reg(c, a0) + 336u), c.f[0]);
    st8((reg(c, a0) + 320u), static_cast<std::uint8_t>(reg(c, v1)));
    c.budget -= 25;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 32u);  c.pc = to; return true; }
}

// FUN_001C1DB0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna; 5 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool scene_command_1C_001C1DB0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 272u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0] + 0ull;
    st32((sp0 + 12u), c.f[23]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    li(c, t9, ld32((reg(c, a1) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 15;
    c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x001C1DECu);
    li(c, s1, ld32((reg(c, s1) + 4u)));
    c.f[20] = 0u;
    c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 5;
    { const bool t = c.r[s1].d[0] == 0ull; c.f[21] = c.f[20];
        if (!t) {
            li(c, t9, ld32((reg(c, s1) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 16u)));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x001C1E10u);
            li(c, s1, ld32((reg(c, s1) + 4u)));
            c.f[23] = c.f[0];
            c.budget -= 2;
        }
    }
    c.budget -= 2;
    if (c.r[s1].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s1) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 16u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x001C1E30u);
        li(c, s1, ld32((reg(c, s1) + 4u)));
        c.f[22] = c.f[0];
        c.budget -= 2;
    }
    c.budget -= 2;
    if (c.r[s1].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s1) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 16u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x001C1E50u);
        li(c, s1, ld32((reg(c, s1) + 4u)));
        c.f[21] = c.f[0];
        c.budget -= 2;
    }
    c.budget -= 2;
    if (c.r[s1].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s1) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 16u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s1].d[0] + 0ull; VCALL(0x001C1E70u);
        c.f[20] = c.f[0];
        c.budget -= 1;
    }
    li(c, v0, reg(c, s0) << 2);
    li(c, v1, reg(c, v0) + reg(c, s2));
    li(c, v0, reg(c, v1) + 1616u);
    li(c, v1, ld32((reg(c, v1) + 1616u)));
    c.budget -= 6;
    if (c.r[v1].d[0] != 0ull) {
        c.r[a0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 264u), 0u);
        st32((reg(c, v1) + 244u), c.f[23]);
        st32((sp0 + 268u), reg(c, a0));
        st32((sp0 + 252u), reg(c, a0));
        c.f[0] = fp::ee::sub(c.fcr31, c.f[22], c.f[23]);
        st32((sp0 + 236u), reg(c, a0));
        li(c, v1, 0u + 1u);
        st32((sp0 + 220u), reg(c, a0));
        st32((sp0 + 204u), reg(c, a0));
        st32((sp0 + 188u), reg(c, a0));
        st32((sp0 + 80u), c.f[21]);
        st32((sp0 + 172u), reg(c, a0));
        st32((sp0 + 84u), c.f[20]);
        st32((sp0 + 156u), reg(c, a0));
        st32((sp0 + 140u), reg(c, a0));
        st32((sp0 + 124u), reg(c, a0));
        st32((sp0 + 108u), reg(c, a0));
        st32((sp0 + 92u), reg(c, a0));
        li(c, a0, ld32((reg(c, v0))));
        st32((sp0 + 88u), 0u);
        st32((sp0 + 248u), 0u);
        st32((sp0 + 232u), 0u);
        st32((sp0 + 216u), 0u);
        st32((sp0 + 184u), 0u);
        st32((reg(c, a0) + 248u), c.f[0]);
        st32((sp0 + 168u), 0u);
        li(c, a3, ld32((reg(c, v0))));
        st32((sp0 + 152u), 0u);
        st32((sp0 + 136u), 0u);
        st32((sp0 + 120u), 0u);
        ld128((sp0 + 80u) & ~15u, c.r[a1]);
        c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 78u)));
        c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 76u)));
        c.f[0] = reg(c, a2);
        c.f[1] = reg(c, a0);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        st32((sp0 + 260u), c.f[0]);
        c.f[0] = fp::cvt_s_w(c.f[1]);
        st32((sp0 + 256u), c.f[0]);
        ld128((sp0 + 256u) & ~15u, c.r[a0]);
        st128((reg(c, a3) + 256u) & ~15u, c.r[a0]);
        li(c, a3, ld32((reg(c, v0))));
        c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 82u)));
        c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 80u)));
        c.f[0] = reg(c, a2);
        c.f[1] = reg(c, a0);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        st32((sp0 + 244u), c.f[0]);
        c.f[0] = fp::cvt_s_w(c.f[1]);
        st32((sp0 + 240u), c.f[0]);
        ld128((sp0 + 240u) & ~15u, c.r[a0]);
        st128((reg(c, a3) + 272u) & ~15u, c.r[a0]);
        li(c, a3, ld32((reg(c, v0))));
        c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 86u)));
        c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 84u)));
        c.f[0] = reg(c, a2);
        c.f[1] = reg(c, a0);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        st32((sp0 + 228u), c.f[0]);
        c.f[0] = fp::cvt_s_w(c.f[1]);
        st32((sp0 + 224u), c.f[0]);
        ld128((sp0 + 224u) & ~15u, c.r[a0]);
        st128((reg(c, a3) + 288u) & ~15u, c.r[a0]);
        li(c, a3, ld32((reg(c, v0))));
        c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 90u)));
        c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 88u)));
        c.f[0] = reg(c, a2);
        c.f[1] = reg(c, a0);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        st32((sp0 + 212u), c.f[0]);
        c.f[0] = fp::cvt_s_w(c.f[1]);
        st32((sp0 + 208u), c.f[0]);
        ld128((sp0 + 208u) & ~15u, c.r[a0]);
        st128((reg(c, a3) + 304u) & ~15u, c.r[a0]);
        li(c, a3, ld32((reg(c, v0))));
        c.f[0] = ld32((reg(c, a3) + 96u));
        c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 94u)));
        c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 92u)));
        st32((sp0 + 200u), c.f[0]);
        c.f[1] = reg(c, a2);
        c.f[0] = reg(c, a0);
        c.f[1] = fp::cvt_s_w(c.f[1]);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        st32((sp0 + 196u), c.f[1]);
        st32((sp0 + 192u), c.f[0]);
        ld128((sp0 + 192u) & ~15u, c.r[a0]);
        st128((reg(c, a3) + 384u) & ~15u, c.r[a0]);
        li(c, a2, ld32((reg(c, v0))));
        c.f[1] = ld32((reg(c, a2) + 220u));
        c.f[0] = ld32((reg(c, a2) + 216u));
        st32((sp0 + 180u), c.f[1]);
        st32((sp0 + 176u), c.f[0]);
        ld128((sp0 + 176u) & ~15u, c.r[a0]);
        st128((reg(c, a2) + 464u) & ~15u, c.r[a0]);
        li(c, a3, ld32((reg(c, v0))));
        c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 78u)));
        c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 76u)));
        c.f[0] = reg(c, a2);
        c.f[1] = reg(c, a0);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        st32((sp0 + 164u), c.f[0]);
        c.f[0] = fp::cvt_s_w(c.f[1]);
        st32((sp0 + 160u), c.f[0]);
        ld128((sp0 + 160u) & ~15u, c.r[a0]);
        st128((reg(c, a3) + 320u) & ~15u, c.r[a0]);
        li(c, a3, ld32((reg(c, v0))));
        c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 82u)));
        c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 80u)));
        c.f[0] = reg(c, a2);
        c.f[1] = reg(c, a0);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        st32((sp0 + 148u), c.f[0]);
        c.f[0] = fp::cvt_s_w(c.f[1]);
        st32((sp0 + 144u), c.f[0]);
        ld128((sp0 + 144u) & ~15u, c.r[a0]);
        st128((reg(c, a3) + 336u) & ~15u, c.r[a0]);
        li(c, a3, ld32((reg(c, v0))));
        c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 86u)));
        c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 84u)));
        c.f[0] = reg(c, a2);
        c.f[1] = reg(c, a0);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        st32((sp0 + 132u), c.f[0]);
        c.f[0] = fp::cvt_s_w(c.f[1]);
        st32((sp0 + 128u), c.f[0]);
        ld128((sp0 + 128u) & ~15u, c.r[a0]);
        st128((reg(c, a3) + 352u) & ~15u, c.r[a0]);
        li(c, a3, ld32((reg(c, v0))));
        c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 90u)));
        c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 88u)));
        c.f[0] = reg(c, a2);
        c.f[1] = reg(c, a0);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        st32((sp0 + 116u), c.f[0]);
        c.f[0] = fp::cvt_s_w(c.f[1]);
        st32((sp0 + 112u), c.f[0]);
        ld128((sp0 + 112u) & ~15u, c.r[a0]);
        st128((reg(c, a3) + 368u) & ~15u, c.r[a0]);
        li(c, a3, ld32((reg(c, v0))));
        c.f[0] = ld32((reg(c, a3) + 96u));
        c.r[a2].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 94u)));
        c.r[a0].sd[0] = static_cast<std::int16_t>(ld16((reg(c, a3) + 92u)));
        st32((sp0 + 104u), c.f[0]);
        c.f[1] = reg(c, a2);
        c.f[0] = reg(c, a0);
        c.f[1] = fp::cvt_s_w(c.f[1]);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        st32((sp0 + 100u), c.f[1]);
        st32((sp0 + 96u), c.f[0]);
        ld128((sp0 + 96u) & ~15u, c.r[a0]);
        st128((reg(c, a3) + 400u) & ~15u, c.r[a0]);
        li(c, a0, ld32((reg(c, v0))));
        st128((reg(c, a0) + 480u) & ~15u, c.r[a1]);
        li(c, v0, ld32((reg(c, v0))));
        st8((reg(c, v0) + 242u), static_cast<std::uint8_t>(reg(c, v1)));
        c.budget -= 166;
    }
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[23] = ld32((sp0 + 12u));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.f[20] = ld32((sp0));
    c.r[v0].d[0] = 0ull + 0ull;
    c.budget -= 11;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 272u);  c.pc = to; return true; }
}

// FUN_001C2800: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna; 17 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool scene_command_1A_001C2800(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 368u); sp0 = reg(c, sp);
    st64((sp0 + 112u), c.r[ra].d[0]);
    st128((sp0 + 96u) & ~15u, c.r[s3]);
    st128((sp0 + 80u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 64u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0] + 0ull;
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
    li(c, t9, ld32((reg(c, a1) + 8u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 24;
    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001C2860u);
    li(c, s2, ld32((reg(c, s2) + 4u)));
    c.f[23] = 0u;
    c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
    li(c, s0, 0u + 1u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[20] = reg(c, v0);
    c.f[24] = c.f[23];
    c.f[25] = c.f[23];
    c.f[26] = c.f[23];
    c.f[27] = c.f[23];
    c.f[28] = c.f[23];
    c.f[29] = c.f[23];
    c.f[30] = c.f[23];
    c.f[21] = c.f[23];
    c.f[22] = c.f[23];
    st32((sp0 + 132u), c.f[23]);
    c.budget -= 18;
    { const bool t = c.r[s2].d[0] == 0ull; st32((sp0 + 136u), c.f[23]);
        if (!t) {
            li(c, t9, ld32((reg(c, s2) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 16u)));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001C28B8u);
            li(c, s2, ld32((reg(c, s2) + 4u)));
            c.f[31] = c.f[0];
            c.budget -= 2;
        }
    }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 16u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001C28D8u);
        li(c, s2, ld32((reg(c, s2) + 4u)));
        st32((sp0 + 140u), c.f[0]);
        c.budget -= 2;
    }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 16u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001C28F8u);
        li(c, s2, ld32((reg(c, s2) + 4u)));
        c.f[30] = c.f[0];
        c.budget -= 2;
    }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 16u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001C2918u);
        li(c, s2, ld32((reg(c, s2) + 4u)));
        c.f[29] = c.f[0];
        c.budget -= 2;
    }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 16u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001C2938u);
        li(c, s2, ld32((reg(c, s2) + 4u)));
        c.f[28] = c.f[0];
        c.budget -= 2;
    }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 16u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001C2958u);
        li(c, s2, ld32((reg(c, s2) + 4u)));
        c.f[27] = c.f[0];
        c.budget -= 2;
    }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 16u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001C2978u);
        li(c, s2, ld32((reg(c, s2) + 4u)));
        c.f[26] = c.f[0];
        c.budget -= 2;
    }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 16u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001C2998u);
        li(c, s2, ld32((reg(c, s2) + 4u)));
        c.f[25] = c.f[0];
        c.budget -= 2;
    }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 16u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001C29B8u);
        li(c, s2, ld32((reg(c, s2) + 4u)));
        c.f[24] = c.f[0];
        c.budget -= 2;
    }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 16u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001C29D8u);
        li(c, s2, ld32((reg(c, s2) + 4u)));
        c.f[23] = c.f[0];
        c.budget -= 2;
    }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 16u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001C29F8u);
        li(c, s2, ld32((reg(c, s2) + 4u)));
        c.f[22] = c.f[0];
        c.budget -= 2;
    }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 16u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001C2A18u);
        li(c, s2, ld32((reg(c, s2) + 4u)));
        c.f[21] = c.f[0];
        c.budget -= 2;
    }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 16u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001C2A38u);
        li(c, s2, ld32((reg(c, s2) + 4u)));
        c.f[20] = c.f[0];
        c.budget -= 2;
    }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 12u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001C2A58u);
        li(c, s2, ld32((reg(c, s2) + 4u)));
        c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 2;
    }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 16u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001C2A78u);
        li(c, s2, ld32((reg(c, s2) + 4u)));
        st32((sp0 + 136u), c.f[0]);
        c.budget -= 2;
    }
    c.budget -= 2;
    if (c.r[s2].d[0] != 0ull) {
        li(c, t9, ld32((reg(c, s2) + 8u)));
        li(c, t9, ld32((reg(c, t9) + 16u)));
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x001C2A98u);
        st32((sp0 + 132u), c.f[0]);
        c.budget -= 1;
    }
    li(c, v0, reg(c, s1) << 2);
    li(c, v1, reg(c, v0) + reg(c, s3));
    li(c, v0, reg(c, v1) + 1616u);
    li(c, v1, ld32((reg(c, v1) + 1616u)));
    c.budget -= 6;
    if (c.r[v1].d[0] != 0ull) {
        c.f[0] = ld32((sp0 + 140u));
        st32((reg(c, v1) + 244u), c.f[31]);
        li(c, v1, ld32((reg(c, v0))));
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[31]);
        st32((reg(c, v1) + 248u), c.f[0]);
        li(c, a0, ld32((reg(c, v0))));
        c.r[v1].d[0] = ld8((reg(c, a0) + 242u));
        c.budget -= 9;
        if (c.r[v1].d[0] != 0ull) {
            c.f[0] = ld32((reg(c, a0) + 320u));
            c.f[0] = fp::cvt_w_s(c.f[0]);
            li(c, v1, c.f[0]);
            st16((reg(c, a0) + 76u), static_cast<std::uint16_t>(reg(c, v1)));
            li(c, a0, ld32((reg(c, v0))));
            c.f[0] = ld32((reg(c, a0) + 324u));
            c.f[0] = fp::cvt_w_s(c.f[0]);
            li(c, v1, c.f[0]);
            st16((reg(c, a0) + 78u), static_cast<std::uint16_t>(reg(c, v1)));
            li(c, a0, ld32((reg(c, v0))));
            c.f[0] = ld32((reg(c, a0) + 336u));
            c.f[0] = fp::cvt_w_s(c.f[0]);
            li(c, v1, c.f[0]);
            st16((reg(c, a0) + 80u), static_cast<std::uint16_t>(reg(c, v1)));
            li(c, a0, ld32((reg(c, v0))));
            c.f[0] = ld32((reg(c, a0) + 340u));
            c.f[0] = fp::cvt_w_s(c.f[0]);
            li(c, v1, c.f[0]);
            st16((reg(c, a0) + 82u), static_cast<std::uint16_t>(reg(c, v1)));
            li(c, a0, ld32((reg(c, v0))));
            c.f[0] = ld32((reg(c, a0) + 352u));
            c.f[0] = fp::cvt_w_s(c.f[0]);
            li(c, v1, c.f[0]);
            st16((reg(c, a0) + 84u), static_cast<std::uint16_t>(reg(c, v1)));
            li(c, a0, ld32((reg(c, v0))));
            c.f[0] = ld32((reg(c, a0) + 356u));
            c.f[0] = fp::cvt_w_s(c.f[0]);
            li(c, v1, c.f[0]);
            st16((reg(c, a0) + 86u), static_cast<std::uint16_t>(reg(c, v1)));
            li(c, a0, ld32((reg(c, v0))));
            c.f[0] = ld32((reg(c, a0) + 368u));
            c.f[0] = fp::cvt_w_s(c.f[0]);
            li(c, v1, c.f[0]);
            st16((reg(c, a0) + 88u), static_cast<std::uint16_t>(reg(c, v1)));
            li(c, a0, ld32((reg(c, v0))));
            c.f[0] = ld32((reg(c, a0) + 372u));
            c.f[0] = fp::cvt_w_s(c.f[0]);
            li(c, v1, c.f[0]);
            st16((reg(c, a0) + 90u), static_cast<std::uint16_t>(reg(c, v1)));
            li(c, v1, ld32((reg(c, v0))));
            c.f[0] = ld32((reg(c, v1) + 448u));
            st32((reg(c, v1) + 416u), c.f[0]);
            li(c, v1, ld32((reg(c, v0))));
            c.f[0] = ld32((reg(c, v1) + 452u));
            st32((reg(c, v1) + 420u), c.f[0]);
            li(c, a0, ld32((reg(c, v0))));
            c.f[0] = ld32((reg(c, a0) + 400u));
            c.f[0] = fp::cvt_w_s(c.f[0]);
            li(c, v1, c.f[0]);
            st16((reg(c, a0) + 92u), static_cast<std::uint16_t>(reg(c, v1)));
            li(c, a0, ld32((reg(c, v0))));
            c.f[0] = ld32((reg(c, a0) + 404u));
            c.f[0] = fp::cvt_w_s(c.f[0]);
            li(c, v1, c.f[0]);
            st16((reg(c, a0) + 94u), static_cast<std::uint16_t>(reg(c, v1)));
            li(c, v1, ld32((reg(c, v0))));
            c.f[0] = ld32((reg(c, v1) + 408u));
            st32((reg(c, v1) + 96u), c.f[0]);
            li(c, v1, ld32((reg(c, v0))));
            c.f[0] = ld32((reg(c, v1) + 480u));
            st32((reg(c, v1) + 216u), c.f[0]);
            li(c, v1, ld32((reg(c, v0))));
            c.f[0] = ld32((reg(c, v1) + 484u));
            c.budget -= 75;
            st32((reg(c, v1) + 220u), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x001C2AD8u | kUnwind; return true; }
        }
        c.f[0] = ld32((sp0 + 136u));
        c.r[a2].sd[0] = sx(0x3F800000u);
        c.r[v1].d[0] = c.r[s0].d[0] ^ 1ull;
        li(c, t5, ld32((reg(c, v0))));
        c.r[a1].d[0] = c.r[v1].d[0] < static_cast<std::uint64_t>(1ll) ? 1ull : 0ull;
        st32((sp0 + 360u), 0u);
        c.f[1] = fp::ee::add(c.fcr31, c.f[30], c.f[28]);
        c.r[v1].sd[0] = sx(0x40800000u);
        st32((sp0 + 364u), reg(c, a2));
        li(c, a0, 0u + 1u);
        st32((sp0 + 344u), 0u);
        st32((sp0 + 348u), reg(c, a2));
        st32((sp0 + 144u), c.f[0]);
        st32((sp0 + 328u), 0u);
        c.f[0] = ld32((sp0 + 132u));
        st32((sp0 + 332u), reg(c, a2));
        st32((sp0 + 312u), 0u);
        st32((sp0 + 160u), c.f[22]);
        st32((sp0 + 316u), reg(c, a2));
        st32((sp0 + 164u), c.f[21]);
        st32((sp0 + 296u), 0u);
        st32((sp0 + 168u), c.f[20]);
        st32((sp0 + 172u), reg(c, a2));
        st32((sp0 + 300u), reg(c, a2));
        st32((sp0 + 148u), c.f[0]);
        st32((sp0 + 284u), reg(c, a2));
        c.f[0] = fp::ee::add(c.fcr31, c.f[26], c.f[1]);
        st32((sp0 + 264u), 0u);
        st32((sp0 + 268u), reg(c, a2));
        st32((sp0 + 248u), 0u);
        st32((sp0 + 252u), reg(c, a2));
        c.f[2] = fp::ee::add(c.fcr31, c.f[24], c.f[0]);
        st32((sp0 + 232u), 0u);
        st32((sp0 + 236u), reg(c, a2));
        st32((sp0 + 216u), 0u);
        st32((sp0 + 220u), reg(c, a2));
        c.f[1] = reg(c, v1);
        st32((sp0 + 200u), 0u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[29], c.f[27]);
        st32((sp0 + 204u), reg(c, a2));
        st32((sp0 + 184u), 0u);
        st32((sp0 + 188u), reg(c, a2));
        ld128((sp0 + 160u) & ~15u, c.r[a3]);
        c.f[3] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
        st32((sp0 + 156u), reg(c, a2));
        st32((sp0 + 152u), 0u);
        ld128((sp0 + 144u) & ~15u, c.r[a2]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[25], c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[23], c.f[0]);
        c.f[2] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[30], c.f[3]);
        st32((sp0 + 224u), c.f[0]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[29], c.f[2]);
        st32((sp0 + 228u), c.f[0]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[28], c.f[3]);
        ld128((sp0 + 224u) & ~15u, c.r[t3]);
        st32((sp0 + 208u), c.f[0]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[27], c.f[2]);
        st32((sp0 + 212u), c.f[0]);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[26], c.f[3]);
        ld128((sp0 + 208u) & ~15u, c.r[t2]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[24], c.f[3]);
        st32((sp0 + 192u), c.f[1]);
        st32((sp0 + 176u), c.f[0]);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[25], c.f[2]);
        st32((sp0 + 196u), c.f[1]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[23], c.f[2]);
        ld128((sp0 + 192u) & ~15u, c.r[t1]);
        st32((sp0 + 180u), c.f[0]);
        c.f[1] = ld32((reg(c, t5) + 420u));
        ld128((sp0 + 176u) & ~15u, c.r[t0]);
        c.f[0] = ld32((reg(c, t5) + 416u));
        st32((sp0 + 240u), c.f[3]);
        st32((sp0 + 244u), c.f[2]);
        ld128((sp0 + 240u) & ~15u, c.r[t4]);
        st32((sp0 + 356u), c.f[1]);
        st32((sp0 + 352u), c.f[0]);
        ld128((sp0 + 352u) & ~15u, c.r[v1]);
        st128((reg(c, t5) + 432u) & ~15u, c.r[v1]);
        li(c, t6, ld32((reg(c, v0))));
        c.r[t5].sd[0] = static_cast<std::int16_t>(ld16((reg(c, t6) + 78u)));
        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, t6) + 76u)));
        c.f[0] = reg(c, t5);
        c.f[1] = reg(c, v1);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        st32((sp0 + 340u), c.f[0]);
        c.f[0] = fp::cvt_s_w(c.f[1]);
        st32((sp0 + 336u), c.f[0]);
        ld128((sp0 + 336u) & ~15u, c.r[v1]);
        st128((reg(c, t6) + 256u) & ~15u, c.r[v1]);
        li(c, t6, ld32((reg(c, v0))));
        c.r[t5].sd[0] = static_cast<std::int16_t>(ld16((reg(c, t6) + 82u)));
        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, t6) + 80u)));
        c.f[0] = reg(c, t5);
        c.f[1] = reg(c, v1);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        st32((sp0 + 324u), c.f[0]);
        c.f[0] = fp::cvt_s_w(c.f[1]);
        st32((sp0 + 320u), c.f[0]);
        ld128((sp0 + 320u) & ~15u, c.r[v1]);
        st128((reg(c, t6) + 272u) & ~15u, c.r[v1]);
        li(c, t6, ld32((reg(c, v0))));
        c.r[t5].sd[0] = static_cast<std::int16_t>(ld16((reg(c, t6) + 86u)));
        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, t6) + 84u)));
        c.f[0] = reg(c, t5);
        c.f[1] = reg(c, v1);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        st32((sp0 + 308u), c.f[0]);
        c.f[0] = fp::cvt_s_w(c.f[1]);
        st32((sp0 + 304u), c.f[0]);
        ld128((sp0 + 304u) & ~15u, c.r[v1]);
        st128((reg(c, t6) + 288u) & ~15u, c.r[v1]);
        li(c, t6, ld32((reg(c, v0))));
        c.r[t5].sd[0] = static_cast<std::int16_t>(ld16((reg(c, t6) + 90u)));
        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, t6) + 88u)));
        c.f[0] = reg(c, t5);
        c.f[1] = reg(c, v1);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        st32((sp0 + 292u), c.f[0]);
        c.f[0] = fp::cvt_s_w(c.f[1]);
        st32((sp0 + 288u), c.f[0]);
        ld128((sp0 + 288u) & ~15u, c.r[v1]);
        st128((reg(c, t6) + 304u) & ~15u, c.r[v1]);
        li(c, t6, ld32((reg(c, v0))));
        c.f[0] = ld32((reg(c, t6) + 96u));
        c.r[t5].sd[0] = static_cast<std::int16_t>(ld16((reg(c, t6) + 94u)));
        c.r[v1].sd[0] = static_cast<std::int16_t>(ld16((reg(c, t6) + 92u)));
        st32((sp0 + 280u), c.f[0]);
        c.f[1] = reg(c, t5);
        c.f[0] = reg(c, v1);
        c.f[1] = fp::cvt_s_w(c.f[1]);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        st32((sp0 + 276u), c.f[1]);
        st32((sp0 + 272u), c.f[0]);
        ld128((sp0 + 272u) & ~15u, c.r[v1]);
        st128((reg(c, t6) + 384u) & ~15u, c.r[v1]);
        li(c, t5, ld32((reg(c, v0))));
        c.f[1] = ld32((reg(c, t5) + 220u));
        c.f[0] = ld32((reg(c, t5) + 216u));
        st32((sp0 + 260u), c.f[1]);
        st32((sp0 + 256u), c.f[0]);
        ld128((sp0 + 256u) & ~15u, c.r[v1]);
        st128((reg(c, t5) + 464u) & ~15u, c.r[v1]);
        li(c, v1, ld32((reg(c, v0))));
        st128((reg(c, v1) + 448u) & ~15u, c.r[t4]);
        li(c, v1, ld32((reg(c, v0))));
        st128((reg(c, v1) + 320u) & ~15u, c.r[t3]);
        li(c, v1, ld32((reg(c, v0))));
        st128((reg(c, v1) + 336u) & ~15u, c.r[t2]);
        li(c, v1, ld32((reg(c, v0))));
        st128((reg(c, v1) + 352u) & ~15u, c.r[t1]);
        li(c, v1, ld32((reg(c, v0))));
        st128((reg(c, v1) + 368u) & ~15u, c.r[t0]);
        li(c, v1, ld32((reg(c, v0))));
        st128((reg(c, v1) + 400u) & ~15u, c.r[a3]);
        li(c, v1, ld32((reg(c, v0))));
        st128((reg(c, v1) + 480u) & ~15u, c.r[a2]);
        li(c, v1, ld32((reg(c, v0))));
        st32((reg(c, v1) + 232u), 0u);
        li(c, v1, ld32((reg(c, v0))));
        st32((reg(c, v1) + 236u), 0u);
        li(c, v1, ld32((reg(c, v0))));
        st8((reg(c, v1) + 240u), static_cast<std::uint8_t>(reg(c, a1)));
        li(c, v1, ld32((reg(c, v0))));
        st8((reg(c, v1) + 241u), static_cast<std::uint8_t>(reg(c, a0)));
        li(c, v0, ld32((reg(c, v0))));
        st8((reg(c, v0) + 242u), static_cast<std::uint8_t>(reg(c, a0)));
        c.budget -= 172;
    }
    c.budget -= 2;
    c.r[v0].d[0] = 0ull + 0ull;
    c.r[ra].d[0] = ld64((sp0 + 112u));
    c.f[31] = ld32((sp0 + 44u));
    ld128((sp0 + 96u) & ~15u, c.r[s3]);
    c.f[30] = ld32((sp0 + 40u));
    ld128((sp0 + 80u) & ~15u, c.r[s2]);
    c.f[29] = ld32((sp0 + 36u));
    ld128((sp0 + 64u) & ~15u, c.r[s1]);
    c.f[28] = ld32((sp0 + 32u));
    ld128((sp0 + 48u) & ~15u, c.r[s0]);
    c.f[27] = ld32((sp0 + 28u));
    c.f[26] = ld32((sp0 + 24u));
    c.f[25] = ld32((sp0 + 20u));
    c.f[24] = ld32((sp0 + 16u));
    c.f[23] = ld32((sp0 + 12u));
    c.f[22] = ld32((sp0 + 8u));
    c.f[21] = ld32((sp0 + 4u));
    c.f[20] = ld32((sp0));
    c.budget -= 19;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 368u);  c.pc = to; return true; }
}
