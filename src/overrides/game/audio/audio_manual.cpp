// Modulo audio: funciones a mano. Lo incluye overrides_manual.cpp; rango de direcciones y evidencia en config/modules.csv.

// ---- bloque 82 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// ---- bloque 20 ---------------------------------------------------------------------------------------------------------

// ---- bloque 89 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// FUN_002B85F8: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 110310. Evidencia: traduccion. Confianza: baja.
bool sound_on_block_transfer_complete_002B85F8(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    st64(sp0 + 8u, c.r[s1].d[0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    st64(sp0, c.r[s0].d[0]);
    li(c, a0, 0u - 9u);
    st64(sp0 + 16u, c.r[s2].d[0]);
    li(c, a1, reg(c, s1) + bufer_sonido::cabecera_bloque);
    st64(sp0 + 24u, c.r[s3].d[0]);
    st64(sp0 + 32u, c.r[ra].d[0]);
    li(c, v0, ld32(reg(c, s1)));
    li(c, v1, ld32(reg(c, s1) + bufer_sonido::puntero_bloque_origen));
    c.r[v0].d[0] = c.r[v0].d[0] & c.r[a0].d[0];
    st32(reg(c, s1), reg(c, v0));
    ldl(c.r[v0], (reg(c, v1) + 7u));
    ldr(c.r[v0], (reg(c, v1)));
    ldl(c.r[a0], (reg(c, v1) + 15u));
    ldr(c.r[a0], (reg(c, v1) + 8u));
    ldl(c.r[a2], (reg(c, v1) + 23u));
    ldr(c.r[a2], (reg(c, v1) + 16u));
    ldl(c.r[t0], (reg(c, v1) + 31u));
    ldr(c.r[t0], (reg(c, v1) + 24u));
    sdl(c.r[v0], (reg(c, a1) + 7u));
    sdr(c.r[v0], (reg(c, a1)));
    sdl(c.r[a0], (reg(c, a1) + 15u));
    sdr(c.r[a0], (reg(c, a1) + 8u));
    sdl(c.r[a2], (reg(c, a1) + 23u));
    sdr(c.r[a2], (reg(c, a1) + 16u));
    sdl(c.r[t0], (reg(c, a1) + 31u));
    sdr(c.r[t0], (reg(c, a1) + 24u));
    c.r[v0].sd[0] = i8(ld8(reg(c, s1) + bufer_sonido::cabecera_bloque_marca));
    c.budget -= 32;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, a3, 0u - 1u);
        if (!t) {
            li(c, v0, ld32(reg(c, s1)));
            li(c, v0, u32(sx(reg(c, v0)) >> 5));
            c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
            c.r[a3].d[0] = c.r[v0].d[0] & 1ull;
            c.budget -= 4;
        }
    }
    c.r[s3].sd[0] = sx(0x003E0000u);
    li(c, s2, reg(c, s3) + 640u);
    li(c, s0, ld32(reg(c, s2) + 252u));
    li(c, v0, ld32(reg(c, s0) + 4u));
    c.budget -= 6;
    if (c.r[v0].d[0] == 0ull) { li(c, v0, ld32(reg(c, s0) + 48u));  goto L_002B86B0; }
    li(c, a2, ld32(reg(c, s0) + 8u));
    c.budget -= 3;
    { const std::uint32_t tt = reg(c, v0); c.r[a0].d[0] = c.r[a3].d[0]; if (!jal(c, tt, 0x002B86ACu, depth)) return true; }
    li(c, v0, ld32(reg(c, s0) + 48u));
    c.budget -= 1;
L_002B86B0:;
    st8(reg(c, s0), u8(0u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull; st32(reg(c, s2) + 252u, reg(c, v0));
        if (!t) {
            c.budget -= 2;
            li(c, a0, ld32(reg(c, s1) + bufer_sonido::hilo_a_despertar)); CALL(fn::ee_interrupt_wake_thread_or_queue_self_00110310, 0x002B86C4u);
            c.budget -= 2;
            set_interrupts(c, true);
            c.r[s0].d[0] = ld64(sp0);
            c.r[s1].d[0] = ld64(sp0 + 8u);
            c.r[s2].d[0] = ld64(sp0 + 16u);
            c.r[s3].d[0] = ld64(sp0 + 24u);
            c.r[ra].d[0] = ld64(sp0 + 32u);
            c.budget -= 9;
            RETURN_FRAME(48);
        }
    }
    li(c, s0, ld32(reg(c, s2) + 260u));
    c.budget -= 3;
    { const bool t = c.r[s0].d[0] == 0ull; li(c, v0, reg(c, s3) + 640u);
        if (!t) {
            c.budget -= 1;
            { bool again;
            do {
                c.budget -= 2;
                li(c, a0, ld32(reg(c, s0))); CALL(fn::ee_interrupt_wake_thread_or_queue_self_00110310, 0x002B86E8u);
                li(c, s0, ld32(reg(c, s0) + 4u));
                c.budget -= 3;
                again = c.r[s0].d[0] != 0ull; li(c, v0, reg(c, s3) + 640u);
                if (again) { YIELD_AT(0x002B86E0u); }
            } while (again); }
        }
    }
    st32(reg(c, v0) + 260u, 0u);
    c.budget -= 1;
    set_interrupts(c, true);
    c.r[s0].d[0] = ld64(sp0);
    c.r[s1].d[0] = ld64(sp0 + 8u);
    c.r[s2].d[0] = ld64(sp0 + 16u);
    c.r[s3].d[0] = ld64(sp0 + 24u);
    c.r[ra].d[0] = ld64(sp0 + 32u);
    c.budget -= 9;
    RETURN_FRAME(48);
}
